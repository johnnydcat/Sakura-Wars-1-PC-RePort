#!/usr/bin/env python3
"""The installer in windows: tools/install.py's steps, one at a time.

    python tools/install_gui.py        (or run install.ps1; on Linux install.sh)

1. checks what installing needs; 2. asks whether the game comes from its DVD or from a folder it is installed in;
3. asks where, and checks every file of the game against config/files.txt; 4. if the program there is the
copy-protected one, asks for the xdelta3 patch that unprotects it (and says which); 5. says how the port's program
is come by: built here (tools/portbuild.py; the installer's packages bring the compiler), for which Microsoft's
headers and libraries are downloaded once the player has ticked that Microsoft's licence is accepted, or are taken
from a folder; 6. says whether Windows lacks anything the port needs, with links; 7. builds and installs.
Standard library only (tkinter).
"""
import hashlib
import os
import queue
import subprocess
import sys
import threading
import tkinter as tk
import webbrowser
from pathlib import Path
from tkinter import filedialog, messagebox, ttk

sys.path.insert(0, str(Path(__file__).resolve().parent))
import install  # noqa: E402
import licences  # noqa: E402
import portbuild  # noqa: E402

STEPS = ("Checks", "Source", "Files", "Program", "Build", "Requirements", "Install")
BUILD, READY, LAST = 4, 5, 6   # the pages that are asked about by number
OK, BAD, NOTE = "OK", "No", "-"   # the marks of the first page's rows (plain letters: every font has them)
WRAP = 500


class Cancelled(BaseException):
    pass


class Feed:
    """What install.py's steps report to, on the worker's thread: passed to the window through a queue."""

    def __init__(self, messages: queue.Queue, cancel: threading.Event):
        self.messages, self.cancel, self.last = messages, cancel, -1

    def say(self, text: str) -> None:
        self.messages.put(("say", text))

    def phase(self, text: str) -> None:
        self.messages.put(("phase", text))

    def progress(self, done: int, total: int, unit: str = "MB") -> None:
        if self.cancel.is_set():
            raise Cancelled
        step = done * 400 // max(total, 1)
        if step != self.last:
            self.last = step
            self.messages.put(("progress", done, total, unit))


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Sakura Wars (PC) port: install")
        self.geometry("760x520")
        self.minsize(720, 480)
        self.protocol("WM_DELETE_WINDOW", self.cancel)
        self.messages: queue.Queue = queue.Queue()
        self.stop = threading.Event()
        self.busy = False
        self.on_done = self.on_say = self.on_progress = self.on_phase = None
        # what the steps find out
        self.kind = tk.StringVar(value="dvd")
        self.source = tk.StringVar()
        self.dest = tk.StringVar(value=str(Path.home() / "Games" / "Sakura1"))
        self.in_place = tk.BooleanVar(value=True)
        self.patch = tk.StringVar()
        self.checked = False        # the files of source are confirmed
        self.program = None         # (path, bytes, "unprotected" | "protected" | "unknown")
        self.unprotected = None     # the unprotected program's bytes, once there are
        self.installed = False
        self.page = 0
        for var in (self.source, self.dest, self.in_place):
            var.trace_add("write", lambda *_: self.forget_check())
        # how the port's program is come by: "prebuilt" (a checkout's build/bin/ADVcore.exe), "build" (built here,
        # in the last step) or "none" (no compiler: the game's files only)
        self.can_build, self.compiler = portbuild.can_build()
        self.plan = ("prebuilt" if install.PORT.exists() and portbuild.package() is None else
                     "build" if self.can_build else "none")
        self.sdk_from = tk.StringVar(value="download" if portbuild.has_xwin() else "folder")
        self.accepted = tk.BooleanVar(value=False)   # Microsoft's licence: the player's tick, never set here
        self.sdk_folder = tk.StringVar()
        for var in (self.sdk_from, self.accepted, self.sdk_folder):
            var.trace_add("write", lambda *_: self.build_changed())

        style = ttk.Style(self)
        base = ("Segoe UI", 10) if os.name == "nt" else ("TkDefaultFont", 10)
        style.configure(".", font=base)
        style.configure("TButton", padding=(10, 3))
        style.configure("Title.TLabel", font=(base[0], 15))
        style.configure("Step.TLabel", foreground="#666666", padding=(14, 5))
        style.configure("Now.TLabel", font=(base[0], 10, "bold"), padding=(14, 5))
        style.configure("Good.TLabel", foreground="#18794e")
        style.configure("Bad.TLabel", foreground="#b42318")
        style.configure("Link.TLabel", foreground="#0b57d0", font=(base[0], 10, "underline"))
        self.mono = ("Consolas", 9) if os.name == "nt" else ("TkFixedFont", 9)

        side = ttk.Frame(self, padding=(0, 16))
        side.pack(side="left", fill="y")
        self.step_labels = [ttk.Label(side, text=f"{n + 1}. {name}", style="Step.TLabel") for n, name in enumerate(STEPS)]
        for label in self.step_labels:
            label.pack(anchor="w")
        ttk.Separator(self, orient="vertical").pack(side="left", fill="y")
        bar = ttk.Frame(self, padding=12)
        bar.pack(side="bottom", fill="x")
        self.cancel_button = ttk.Button(bar, text="Cancel", command=self.cancel)
        self.cancel_button.pack(side="right")
        self.next_button = ttk.Button(bar, text="Next", command=self.next)
        self.next_button.pack(side="right", padx=8)
        self.back_button = ttk.Button(bar, text="Back", command=self.back)
        self.back_button.pack(side="right")
        ttk.Button(bar, text="Licenses", command=self.licences).pack(side="left")
        self.licences_window = None
        ttk.Separator(self, orient="horizontal").pack(side="bottom", fill="x")
        self.body = ttk.Frame(self, padding=(22, 16))
        self.body.pack(side="left", fill="both", expand=True)
        self.show(0)
        self.after(50, self.poll)

    # ---- the frame around the pages

    def show(self, page: int) -> None:
        self.page = page
        for child in self.body.winfo_children():
            child.destroy()
        for n, label in enumerate(self.step_labels):
            label.configure(style="Now.TLabel" if n == page else "Step.TLabel")
        self.next_button.configure(text="Install" if page == READY else "Close" if page == LAST else "Next", state="normal")
        self.back_button.configure(state="normal" if 0 < page < LAST else "disabled")
        self.cancel_button.configure(state="normal")
        (self.page_checks, self.page_source, self.page_files, self.page_program, self.page_build,
         self.page_requirements, self.page_install)[page]()
        self.fit()

    def fit(self) -> None:
        """Makes the window as high as its page needs, if it is not: a long folder name makes a page's texts
        longer than the window was measured for, and its last lines would be cut off. Never higher than the
        screen, and never smaller than it is."""
        self.update_idletasks()
        need = min(self.winfo_reqheight(), self.winfo_screenheight() - 80)
        if need > self.winfo_height():
            self.geometry(f"{self.winfo_width()}x{need}")

    def heading(self, title: str, text: str = "") -> None:
        ttk.Label(self.body, text=title, style="Title.TLabel").pack(anchor="w", pady=(0, 10))
        if text:
            self.text(text)

    def text(self, text: str, style: str = "TLabel", pady=(0, 8)) -> ttk.Label:
        label = ttk.Label(self.body, text=text, wraplength=WRAP, justify="left", style=style)
        label.pack(anchor="w", pady=pady)
        return label

    def copyable(self, text: str, height: int) -> tk.Text:
        box = tk.Text(self.body, height=height, width=74, font=self.mono, relief="solid", borderwidth=1, wrap="char",
                      padx=6, pady=4)
        box.insert("1.0", text)
        box.configure(state="disabled")
        box.pack(anchor="w", fill="x", pady=(0, 8))
        return box

    def folder_row(self, parent, var: tk.StringVar, title: str) -> ttk.Entry:
        row = ttk.Frame(parent)
        row.pack(fill="x", pady=(0, 8))
        entry = ttk.Entry(row, textvariable=var)
        entry.pack(side="left", fill="x", expand=True)

        def browse():
            chosen = filedialog.askdirectory(parent=self, title=title, initialdir=var.get() or None)
            if chosen:
                var.set(str(Path(chosen)))
        ttk.Button(row, text="Browse...", command=browse).pack(side="left", padx=(8, 0))
        return entry

    def next(self) -> None:
        if self.busy:
            return
        if self.page == LAST:
            self.destroy()
        else:
            self.show(self.page + 1)

    def back(self) -> None:
        if not self.busy and self.page > 0:
            self.show(self.page - 1)

    def cancel(self) -> None:
        if self.busy:
            if messagebox.askyesno("Install", "Stop what is running?", parent=self):
                self.stop.set()
        elif self.installed or self.page == 0 or messagebox.askyesno("Install", "Leave the installer?", parent=self):
            self.destroy()

    def licences(self) -> None:
        """The Licenses button: a window with what the package carries of others, and every licence's text
        (tools/licences.py reads them from the package)."""
        if self.licences_window is not None and self.licences_window.winfo_exists():
            self.licences_window.lift()
            return
        sections = [(title, licences.plain(text)) for title, text in licences.sections()]
        window = self.licences_window = tk.Toplevel(self)
        window.title("Licenses")
        window.geometry("900x560")
        window.minsize(640, 360)
        bar = ttk.Frame(window, padding=8)
        bar.pack(side="bottom", fill="x")
        ttk.Button(bar, text="Close", command=window.destroy).pack(side="right")
        left = ttk.Frame(window, padding=(8, 8, 0, 0))
        left.pack(side="left", fill="y")
        names = tk.Listbox(left, width=max(len(title) for title, _ in sections) + 2, exportselection=False,
                           activestyle="none", relief="solid", borderwidth=1, highlightthickness=0)
        names_scroll = ttk.Scrollbar(left, orient="vertical", command=names.yview)
        names.configure(yscrollcommand=names_scroll.set)
        names_scroll.pack(side="right", fill="y")
        names.pack(side="left", fill="y")
        for title, _ in sections:
            names.insert("end", title)
        right = ttk.Frame(window, padding=(8, 8, 8, 0))
        right.pack(side="left", fill="both", expand=True)
        scroll = ttk.Scrollbar(right, orient="vertical")
        scroll.pack(side="right", fill="y")
        box = tk.Text(right, font=self.mono, relief="solid", borderwidth=1, wrap="word", padx=8, pady=6,
                      yscrollcommand=scroll.set, state="disabled")
        box.pack(side="left", fill="both", expand=True)
        scroll.configure(command=box.yview)

        def choose(number: int) -> None:
            names.selection_clear(0, "end")
            names.selection_set(number)
            names.see(number)
            box.configure(state="normal")
            box.delete("1.0", "end")
            box.insert("1.0", sections[number][1])
            box.configure(state="disabled")
        names.bind("<<ListboxSelect>>", lambda _: names.curselection() and choose(names.curselection()[0]))
        window.choose = choose   # (and for a test to turn the pages by)
        choose(0)

    # ---- work off the window's thread

    def work(self, job, on_done, on_say=None, on_progress=None, on_phase=None) -> None:
        """Runs job(feed) on a thread; on_done(result, error) is called here when it ends."""
        self.busy, self.on_done, self.on_say, self.on_progress, self.on_phase = True, on_done, on_say, on_progress, on_phase
        self.stop.clear()
        self.next_button.configure(state="disabled")
        self.back_button.configure(state="disabled")

        def run():
            try:
                self.messages.put(("done", job(Feed(self.messages, self.stop)), None))
            except (Cancelled, portbuild.Stopped):
                self.messages.put(("done", None, "Stopped."))
            except (install.InstallError, portbuild.BuildError, OSError) as e:
                self.messages.put(("done", None, str(e)))
            except Exception as e:   # (shown, not lost with the thread)
                self.messages.put(("done", None, f"{type(e).__name__}: {e}"))
        threading.Thread(target=run, daemon=True).start()

    def poll(self) -> None:
        try:
            while True:
                message = self.messages.get_nowait()
                if message[0] == "say" and self.on_say:
                    self.on_say(message[1])
                elif message[0] == "progress" and self.on_progress:
                    self.on_progress(*message[1:])
                elif message[0] == "phase" and self.on_phase:
                    self.on_phase(message[1])
                elif message[0] == "done":
                    self.busy = False
                    self.back_button.configure(state="normal" if 0 < self.page < LAST else "disabled")
                    self.on_done(message[1], message[2])
        except queue.Empty:
            pass
        self.after(50, self.poll)

    # ---- 1: what installing needs

    def page_checks(self) -> None:
        self.heading("Before installing", "This sets the game up for the port from your own copy of it: the DVD, or a "
                     "folder the game is installed in. Nothing is written to the registry.")
        rows = []
        version = sys.version_info
        rows.append((version >= (3, 10), f"Python {version.major}.{version.minor}.{version.micro}", "3.10 or newer is needed."))
        try:
            import lzma  # noqa: F401
            rows.append((True, "Can read xdelta3 patches", ""))
        except ImportError:
            rows.append((False, "Can't read xdelta3 patches", "This Python has no lzma module."))
        try:
            count = len(install.manifest())
            rows.append((True, f"The game's file list: {count:,} files", ""))
        except (OSError, ValueError):
            rows.append((False, "The game's file list is missing", f"{install.MANIFEST} can't be read."))
        if self.plan == "prebuilt":
            rows.append((True, "The port is built", str(install.PORT)))
        elif self.plan == "build":
            rows.append((True, "The port's program is built on this computer, as part of installing",
                         f"With {self.compiler}."))
        else:
            rows.append((None, "The port isn't built yet, and there is no compiler here to build it with",
                         "You can go on: this sets the game's files up and writes the original program the build "
                         "needs (ADVcore.original.exe). Build the port, then run this again to put it in. "
                         f"(To have it built here: {self.compiler}. The installer's packages bring a compiler.)"))
        for good, title, detail in rows:
            row = ttk.Frame(self.body)
            row.pack(anchor="w", fill="x", pady=3)
            ttk.Label(row, text=OK if good else NOTE if good is None else BAD, width=3,
                      style="Good.TLabel" if good else "TLabel" if good is None else "Bad.TLabel").pack(side="left", anchor="n")
            column = ttk.Frame(row)
            column.pack(side="left")
            ttk.Label(column, text=title).pack(anchor="w")
            if detail:
                ttk.Label(column, text=detail, wraplength=WRAP - 30, foreground="#666666", justify="left").pack(anchor="w")
        if any(good is False for good, _, _ in rows):
            self.next_button.configure(state="disabled")
        if portbuild.package() is not None:   # what a package carries of others: said here, shown by the button
            ms = licences.microsoft(licences.carried())
            self.text("This installer carries programs of others, each under its own licence."
                      + (f" With Python comes a runtime library of Microsoft's ({', '.join(ms[0])}): by using this "
                         "installer you agree to Microsoft's terms for it." if ms else "")
                      + " The Licenses button below shows them all.", pady=(14, 0)).configure(foreground="#666666")

    # ---- 2: from where

    def page_source(self) -> None:
        self.heading("Where is your copy of the game?")
        self.dvds = install.find_dvds()
        found = f"Found in drive {self.dvds[0]}" if self.dvds else "No drive holds it at the moment."
        for value, title, detail in (
                ("dvd", "On its DVD", f"The game's files are read from the disc (or a copy of the disc's files). {found}"),
                ("installed", "In a folder it is installed in",
                 "The port is added to that folder, or the game is copied to a new one, with your saves.")):
            ttk.Radiobutton(self.body, text=title, variable=self.kind, value=value, command=self.forget_check).pack(anchor="w", pady=(8, 0))
            ttk.Label(self.body, text=detail, wraplength=WRAP - 30, foreground="#666666", justify="left").pack(anchor="w", padx=(22, 0))

    # ---- 3: which folders, and the files confirmed

    def forget_check(self) -> None:
        self.checked, self.program, self.unprotected = False, None, None
        if self.page == 2 and not self.busy:
            self.next_button.configure(state="disabled")
            if getattr(self, "check_result", None) is not None and self.check_result.winfo_exists():
                self.check_result.configure(text="", style="TLabel")

    def page_files(self) -> None:
        dvd = self.kind.get() == "dvd"
        if dvd and install.kind_of(Path(self.source.get() or ".")) != "dvd":
            self.source.set(str(self.dvds[0]) if getattr(self, "dvds", None) else "")
        if not dvd and install.kind_of(Path(self.source.get() or ".")) != "installed":
            self.source.set("")
        self.heading("The game's files")
        if dvd:
            self.text("The DVD (its drive, or a folder with a copy of its files):", pady=(0, 2))
            self.folder_row(self.body, self.source, "The game's DVD")
            self.text("Install the game to:", pady=(4, 2))
            self.folder_row(self.body, self.dest, "Install to")
        else:
            self.text("The folder the game is installed in (the one with ADVcore.exe and SAKURA1):", pady=(0, 2))
            self.folder_row(self.body, self.source, "The installed game")
            ttk.Radiobutton(self.body, text="Add the port to this folder", variable=self.in_place, value=True,
                            command=self.place_changed).pack(anchor="w")
            ttk.Radiobutton(self.body, text="Copy the game to another folder, and leave this one as it is:",
                            variable=self.in_place, value=False, command=self.place_changed).pack(anchor="w", pady=(2, 2))
            self.dest_entry = self.folder_row(self.body, self.dest, "Copy to")
            self.place_changed()
        row = ttk.Frame(self.body)
        row.pack(fill="x", pady=(8, 6))
        self.check_button = ttk.Button(row, text="Check the files", command=self.check_files)
        self.check_button.pack(side="left")
        self.check_bar = ttk.Progressbar(row, maximum=1000)
        self.check_bar.pack(side="left", fill="x", expand=True, padx=(10, 0))
        self.check_result = self.text("")
        self.next_button.configure(state="normal" if self.checked else "disabled")
        if self.checked:
            self.check_result.configure(text=self.check_text, style="Good.TLabel")

    def place_changed(self) -> None:
        if getattr(self, "dest_entry", None) is not None and self.dest_entry.winfo_exists():
            self.dest_entry.configure(state="disabled" if self.in_place.get() else "normal")

    def folders(self) -> tuple[Path, Path]:
        """The source and the game's folder as the pages have them."""
        source = Path(self.source.get().strip()).resolve()
        if self.kind.get() == "installed" and self.in_place.get():
            return source, source
        return source, Path(self.dest.get().strip()).resolve()

    def check_files(self) -> None:
        if self.busy:
            return
        kind = self.kind.get()
        if not self.source.get().strip() or (not self.dest.get().strip() and not (kind == "installed" and self.in_place.get())):
            self.check_result.configure(text="Name the folders first.", style="Bad.TLabel")
            return
        source, dest = self.folders()
        self.check_button.configure(state="disabled")
        self.check_result.configure(text="Checking...", style="TLabel")

        def job(feed):
            found = install.kind_of(source)
            if found != kind:
                raise install.InstallError(
                    f"{source} isn't a folder (is the disc in?)" if not source.is_dir() else
                    f"{source} is not the game's DVD: it has no data1.hdr." if kind == "dvd" else
                    f"{source} is not an installed game: it has no SAKURA1 folder.")
            if dest != source and (source in dest.parents or dest in source.parents):
                raise install.InstallError("The folder to install to can't be inside the source, nor the source inside it.")
            if dest.exists() and not dest.is_dir():
                raise install.InstallError(f"{dest} is a file, not a folder.")
            program = install.original(install.programs(source, kind))
            if kind == "dvd":
                missing, differ = install.check_dvd(source)
            else:
                missing, differ = install.check_installed(source, feed, deep=True)
            wanted = install.manifest()
            to_write = 0
            if dest != source:
                for name, (size, _) in wanted.items():
                    out = dest / Path(*name.split("\\"))
                    if not out.exists() or out.stat().st_size != size:
                        to_write += size
                install.room(dest, to_write)
            return program, missing, differ, len(wanted), to_write

        def done(result, error):
            self.check_button.configure(state="normal")
            self.check_bar.configure(value=0)
            if error:
                self.check_result.configure(text=error, style="Bad.TLabel")
                return
            program, missing, differ, count, to_write = result
            if missing:
                self.check_result.configure(
                    style="Bad.TLabel",
                    text=f"{len(missing):,} of the game's {count:,} files are missing, so it can't be installed from here:\n"
                         + "\n".join(missing[:6]) + ("\n..." if len(missing) > 6 else ""))
                return
            self.program, self.checked = program, True
            self.unprotected = program[1] if program[2] == "unprotected" else None
            text = f"All {count:,} files of the game are there"
            if differ:
                text += (f"; {len(differ):,} are not as the DVD has them (changed, or damaged) and will be taken as they are:\n"
                         + "\n".join(differ[:5]) + ("\n..." if len(differ) > 5 else ""))
            else:
                text += " and are the DVD's own." if kind == "installed" else ", as the list has them. What is in them is checked as they are read."
            text += f"\n{to_write / (1 << 20):,.0f} MB to write to {dest}." if dest != source else "\nThe port goes into this folder; the game's files stay as they are."
            self.check_text = text
            self.check_result.configure(text=text, style="Good.TLabel" if not differ else "TLabel")
            if self.page == 2:
                self.next_button.configure(state="normal")

        self.work(job, done, on_progress=lambda a, b, _unit: self.check_bar.configure(value=a * 1000 // max(b, 1)))

    # ---- 4: the original program, and its patch

    def page_program(self) -> None:
        path, data, what = self.program
        self.heading("The original program")
        if what == "unprotected":
            self.text(f"{path} is the unprotected ADVcore.exe the port is built from. No patch is needed.", "Good.TLabel")
            return
        self.text((f"{path} is the DVD's copy-protected program ({len(data):,} bytes)." if what == "protected" else
                   f"{path} is not a program this knows ({len(data):,} bytes, SHA-256 {install.sha256(data)[:16]}...).")
                  + " The port is built from the unprotected one, which an xdelta3 patch makes from it. "
                    "The patch is yours to provide; this is the one it is known to work with:")
        self.copyable(f"Name     {install.PATCH_NAME}\nSize     {install.PATCH_SIZE:,} bytes\n"
                      f"MD5      {install.PATCH_MD5}\nSHA-256  {install.PATCH_SHA256}", 4)
        self.text("The patch file:", pady=(0, 2))
        row = ttk.Frame(self.body)
        row.pack(fill="x", pady=(0, 8))
        ttk.Entry(row, textvariable=self.patch).pack(side="left", fill="x", expand=True)
        ttk.Button(row, text="Browse...", command=self.browse_patch).pack(side="left", padx=(8, 0))
        self.patch_button = ttk.Button(row, text="Apply", command=self.use_patch)
        self.patch_button.pack(side="left", padx=(8, 0))
        self.patch_result = self.text("")
        if self.unprotected is None:
            self.next_button.configure(state="disabled")
        else:
            self.patch_result.configure(text=self.patch_text, style="Good.TLabel")

    def browse_patch(self) -> None:
        chosen = filedialog.askopenfilename(parent=self, title=f"The xdelta3 patch ({install.PATCH_NAME})",
                                            filetypes=[("xdelta3 patches", "*.xdelta *.xdelta3 *.vcdiff"), ("All files", "*.*")])
        if chosen:
            self.patch.set(str(Path(chosen)))
            self.use_patch()

    def use_patch(self) -> None:
        if self.busy or not self.patch.get().strip():
            return
        patch = Path(self.patch.get().strip())
        path, data, _ = self.program
        self.unprotected = None
        self.patch_button.configure(state="disabled")
        self.patch_result.configure(text="Applying...", style="TLabel")

        def job(feed):
            try:
                delta = patch.read_bytes()
            except OSError as e:
                raise install.InstallError(f"{patch} can't be read: {e.strerror}") from None
            known = hashlib.sha256(delta).hexdigest() == install.PATCH_SHA256
            note = ("It is the known patch (its MD5 and SHA-256 are the ones above)." if known else
                    f"It is not the known patch (its MD5 is {hashlib.md5(delta).hexdigest()}).")
            try:
                return install.patched(path, data, patch), note
            except install.InstallError as e:
                raise install.InstallError(f"{e}\n{note}") from None

        def done(result, error):
            self.patch_button.configure(state="normal")
            if error:
                self.patch_result.configure(text=error, style="Bad.TLabel")
                return
            self.unprotected, note = result
            self.patch_text = f"Patched, it is the unprotected program the port is built from. {note}"
            self.patch_result.configure(text=self.patch_text, style="Good.TLabel")
            if self.page == 3:
                self.next_button.configure(state="normal")

        self.work(job, done)

    # ---- 5: the port's program, which is built here

    def page_build(self) -> None:
        if self.plan == "prebuilt":
            self.heading("The port's program")
            self.text(f"It is built already, and is installed as it is: {install.PORT}", "Good.TLabel")
            return
        if self.plan == "none":
            self.heading("The port's program")
            self.text("It isn't built yet, and there is no compiler here to build it with "
                      f"({self.compiler}). You can go on: the game's files are set up, with the original program "
                      "the build needs. Build the port (see the README), then run this again to put it in.")
            return
        self.heading("Building the port's program")
        self.text("The port's program is not part of this installer. It is built now, on this computer, from the "
                  "port's source and your own ADVcore.exe, which takes a few minutes. "
                  f"The compiler is {self.compiler}.")
        work = portbuild.work_dir()
        if not portbuild.sdk_lacks(portbuild.sdk_default()):
            self.sdk_here = True
            self.text(f"Microsoft's headers and libraries, which the build needs, are here from an earlier "
                      f"run ({portbuild.sdk_default()}). Nothing is downloaded.", "Good.TLabel")
        else:
            self.sdk_here = False
            self.text("The build also needs the headers and libraries of Microsoft's Visual C++ runtime and Windows "
                      "SDK. They are Microsoft's, are not part of this installer, and come under Microsoft's licence:",
                      pady=(0, 2))
            link = ttk.Label(self.body, text=portbuild.LICENCE_NAME, style="Link.TLabel", cursor="hand2")
            link.pack(anchor="w")
            link.bind("<Button-1>", lambda _: webbrowser.open(portbuild.LICENCE_URL))
            self.copyable(portbuild.LICENCE_URL, 1)
            if portbuild.has_xwin():
                ttk.Radiobutton(self.body, text="Download them from Microsoft now (about 350 MB, 800 MB on the disk)",
                                variable=self.sdk_from, value="download").pack(anchor="w")
                self.accept_box = ttk.Checkbutton(self.body, text="I have read Microsoft's licence terms and accept them",
                                                  variable=self.accepted)
                self.accept_box.pack(anchor="w", padx=(22, 0), pady=(0, 4))
            else:
                self.accept_box = None
                self.text("xwin, which downloads them, isn't installed here (https://github.com/Jake-Shadle/xwin).")
            ttk.Radiobutton(self.body, text="Use a folder that has them already (laid out as xwin does):",
                            variable=self.sdk_from, value="folder").pack(anchor="w")
            self.sdk_entry = self.folder_row(self.body, self.sdk_folder, "Microsoft's headers and libraries")
            self.sdk_result = self.text("", pady=(0, 4))
        self.text(f"It is built in {work} (about 1 GB with Microsoft's files; you can delete the folder afterwards).",
                  pady=(4, 0)).configure(foreground="#666666")
        self.build_changed()

    def build_changed(self) -> None:
        """The Build page's choices have changed: whether it can go on."""
        if self.page != BUILD or self.plan != "build" or self.busy:
            return
        ready, note = True, ""
        if not self.sdk_here:
            download = self.sdk_from.get() == "download"
            if self.accept_box is not None:
                self.accept_box.configure(state="normal" if download else "disabled")
            if download:
                ready = self.accepted.get()
            else:
                folder = self.sdk_folder.get().strip()
                lacks = portbuild.sdk_lacks(Path(folder)) if folder else ["a folder"]
                ready = not lacks
                note = "" if not folder else "It has them." if ready else "It has no " + ", ".join(lacks[:3]) + "."
            if self.sdk_result.winfo_exists():
                self.sdk_result.configure(text=note, style="Good.TLabel" if ready else "Bad.TLabel")
                self.fit()
        self.next_button.configure(state="normal" if ready else "disabled")

    # ---- 6: what the port needs of Windows

    def page_requirements(self) -> None:
        self.heading("What the port needs")
        needs = install.requirements(install.PORT)
        lacking = [(name, link) for name, there, link in needs if not there]
        if not lacking and os.name != "nt":
            self.text("Nothing to install. Here the port is played with Wine, and its text is drawn with a "
                      "Japanese font of the system; both are there:", "Good.TLabel")
            self.text(", ".join(name for name, _, _ in needs), pady=(0, 14)).configure(foreground="#666666")
        elif not lacking:
            self.text("Nothing to install. The port has its C++ runtime, its DirectDraw, its DirectInput and its "
                      "movie decoder built in; the rest is what Windows comes with, and it is all here:", "Good.TLabel")
            self.text(", ".join(name for name, _, _ in needs), pady=(0, 14)).configure(foreground="#666666")
        else:
            self.text(("Windows lacks some of what the port's program loads." if os.name == "nt" else
                       "The port is a Windows program: here it is played with Wine, and its text needs a Japanese font.")
                      + " Install these, then go on (or go on and install them before you play):", "Bad.TLabel")
            shown = set()
            for name, link in lacking:
                row = ttk.Frame(self.body)
                row.pack(anchor="w", pady=2)
                ttk.Label(row, text=name, style="Bad.TLabel", width=18).pack(side="left")
                if link and link not in shown:
                    shown.add(link)
                    label = ttk.Label(row, text=link[0], style="Link.TLabel", cursor="hand2")
                    label.pack(side="left")
                    label.bind("<Button-1>", lambda _, url=link[1]: webbrowser.open(url))
                elif not link:
                    ttk.Label(row, text="(part of Windows: no download known)").pack(side="left")
            ttk.Frame(self.body, height=10).pack()
        source, dest = self.folders()
        self.heading("Ready to install")
        lines = [f"From  {source}  ({'the DVD' if self.kind.get() == 'dvd' else 'an installed game'})", f"To    {dest}"]
        self.copyable("\n".join(lines), 2 + sum(len(line) > 70 for line in lines))
        does = ["the game's files: " + ("already there" if dest == source else "written if they aren't there yet"),
                f"{install.ORIGINAL}: the unprotected original program (what the build wants)"]
        if self.plan == "build":
            does.insert(0, "the port's program is built first" + (
                "" if self.sdk_here or self.sdk_from.get() == "folder" else
                ", after Microsoft's headers and libraries are downloaded (you have accepted their licence)"))
        does.append("ADVcore.exe: the port" + (" (the copy-protected one there is kept as " + install.PROTECTED_NAME + ")"
                                                if dest == source and self.program[2] == "protected" else "")
                    if self.plan != "none" else "the port is not built yet: ADVcore.exe is left out for now")
        self.text("\n".join(f"{NOTE} {line}" for line in does))

    # ---- 7: building and installing

    def page_install(self) -> None:
        source, dest = self.folders()
        kind = self.kind.get()
        plan = self.plan
        accepted = plan == "build" and not self.sdk_here and self.sdk_from.get() == "download" and self.accepted.get()
        sdk = Path(self.sdk_folder.get().strip()).resolve() if plan == "build" and not self.sdk_here and self.sdk_from.get() == "folder" else None
        self.heading("Building and installing" if plan == "build" else "Installing")
        self.install_bar = ttk.Progressbar(self.body, maximum=1000)
        self.install_bar.pack(fill="x", pady=(0, 4))
        self.install_status = self.text("", pady=(0, 6))
        self.log = tk.Text(self.body, height=11 if plan == "build" else 7, width=74, font=self.mono, relief="solid",
                           borderwidth=1, wrap="word", padx=6, pady=4, state="disabled")
        self.log.pack(anchor="w", fill="x", pady=(0, 8))
        self.after_install = ttk.Frame(self.body)
        self.after_install.pack(anchor="w", fill="x")

        def say(text):
            self.log.configure(state="normal")
            self.log.insert("end", text + "\n")
            self.log.see("end")
            self.log.configure(state="disabled")

        def phase(text):
            self.phase_text = text
            self.install_bar.configure(value=0)
            self.install_status.configure(text=text)
            say(text)

        def progress(done, total, unit):
            self.install_bar.configure(value=done * 1000 // max(total, 1))
            self.install_status.configure(text=self.phase_text + (
                f": {done / (1 << 20):,.0f} of {total / (1 << 20):,.0f} MB" if unit == "MB" else f": step {done} of {total}"))

        def job(feed):
            port = install.PORT
            install.writable(dest)   # (before the minutes a build takes)
            if plan == "build":
                port = portbuild.build(self.unprotected, feed, accepted, sdk)
            feed.phase("Installing the game's files")
            dest.mkdir(parents=True, exist_ok=True)
            if kind == "dvd":
                install.copy_dvd(source, dest, False, feed)
            elif dest != source:
                install.copy_installed(source, dest, False, feed)
            else:
                feed.say("Data: already here")
            return install.finish(dest, self.unprotected, port, feed)

        def done(result, error):
            self.cancel_button.configure(state="disabled" if not error else "normal")
            if error:
                self.install_status.configure(text=f"{error}\nWhat was written stays; go back and install again to go on from there.",
                                              style="Bad.TLabel")
                self.back_button.configure(state="normal", command=lambda: (self.back_button.configure(command=self.back), self.show(READY)))
                self.next_button.configure(state="normal")
                return
            self.installed = True
            self.install_bar.configure(value=1000)
            self.next_button.configure(state="normal")
            buttons = ttk.Frame(self.after_install)
            if result:
                self.install_status.configure(text=f"Installed. The game is ready in {dest}.", style="Good.TLabel")
                play = [str(dest / "ADVcore.exe")] if os.name == "nt" else [str(dest / install.LAUNCHER)]
                ttk.Button(buttons, text="Play", command=lambda: subprocess.Popen(play, cwd=dest)).pack(side="left", padx=(0, 8))
            else:
                self.install_status.configure(
                    text=f"The game's files are in {dest}. The port isn't built yet: build it with the original "
                         "program this wrote, then run this installer again (the files are left as they are).", style="TLabel")
                box = tk.Text(self.after_install, height=2, width=74, font=self.mono, relief="solid", borderwidth=1, wrap="none", padx=6, pady=4)
                box.insert("1.0", f"python tools/configure.py --orig \"{dest / install.ORIGINAL}\"\nninja")
                box.configure(state="disabled")
                box.pack(anchor="w", pady=(0, 8))
            if os.name == "nt":
                ttk.Button(buttons, text="Open the folder", command=lambda: os.startfile(dest)).pack(side="left")
            else:
                ttk.Button(buttons, text="Open the folder", command=lambda: subprocess.Popen(["xdg-open", str(dest)])).pack(side="left")
            buttons.pack(anchor="w")
            if plan == "build":
                work = portbuild.work_dir()
                note = ttk.Label(self.after_install, wraplength=WRAP, justify="left", foreground="#666666",
                                 text=f"The compiler's and the build's files are kept in {work} (about 1 GB), so that "
                                      "installing again is quick. They are not needed to play.")
                note.pack(anchor="w", pady=(8, 2))

                def delete():
                    import shutil
                    remove.configure(state="disabled")
                    self.update_idletasks()
                    shutil.rmtree(work, ignore_errors=True)
                    note.configure(text=f"Deleted {work}." if not work.exists() else f"Not all of {work} could be deleted.")
                remove = ttk.Button(self.after_install, text="Delete them", command=delete)
                remove.pack(anchor="w")
            self.fit()

        self.phase_text = ""
        self.work(job, done, on_say=say, on_progress=progress, on_phase=phase)


def main() -> int:
    if os.name == "nt":
        try:
            import ctypes
            ctypes.windll.shcore.SetProcessDpiAwareness(1)
        except (OSError, AttributeError):
            pass
    App().mainloop()
    return 0


if __name__ == "__main__":
    sys.exit(main())

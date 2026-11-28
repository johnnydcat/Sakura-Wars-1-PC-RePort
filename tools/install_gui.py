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

Where this source has tools/english.py, a page after the Build step offers the English resources
(tools/install_english.py: made here from the player's own Saturn discs and files, after the game and the
program), and the Source step has a third choice: adding English to a game the port is installed in already.
For that the game's files are not copied, and the Program and Build steps are skipped if the program there
reads English already; if it doesn't, the port is built from this source and replaces it.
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
import install_english  # noqa: E402
import licences  # noqa: E402
import portbuild  # noqa: E402

STEPS = ("Checks", "Source", "Files", "Program", "Build") + (("English",) if install_english.AVAILABLE else ()) + (
    "Requirements", "Install")
FILES, PROGRAM, BUILD = 2, 3, 4   # the pages that are asked about by number
ENGLISH = STEPS.index("English") if "English" in STEPS else None
READY, LAST = len(STEPS) - 2, len(STEPS) - 1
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
        # the English (tools/install_english.py): whether it is installed, and from what
        self.english = tk.BooleanVar(value=False)
        self.en_japanese, self.en_translated = tk.StringVar(), tk.StringVar()
        self.en_extra, self.en_strings = tk.StringVar(), tk.StringVar()
        self.en_subtitles, self.en_pictures = tk.StringVar(), tk.StringVar()
        self.en_start = tk.BooleanVar(value=True)
        self.english_ok = False      # what the English page names is confirmed
        for var in (self.english, self.en_japanese, self.en_translated, self.en_extra, self.en_strings,
                    self.en_subtitles, self.en_pictures):
            var.trace_add("write", lambda *_: self.english_changed())
        # adding English to a game the port is installed in ("add"): what its folder has
        self.add_reads = False       # its ADVcore.exe reads English already
        self.add_has = False         # it has an ENGLISH folder already
        self.prebuilt_english = install.PORT.exists() and install_english.reads_english(install.PORT)

        style = ttk.Style(self)
        base = ("Segoe UI", 10) if os.name == "nt" else ("TkDefaultFont", 10)
        style.configure(".", font=base)
        style.configure("TButton", padding=(10, 3))
        style.configure("Title.TLabel", font=(base[0], 15))
        style.configure("Step.TLabel", foreground="#666666", padding=(14, 5))
        style.configure("Skipped.TLabel", foreground="#b0b0b0", padding=(14, 5))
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
            label.configure(style="Now.TLabel" if n == page else "Skipped.TLabel" if self.skipped(n) else "Step.TLabel")
        self.next_button.configure(text="Install" if page == READY else "Close" if page == LAST else "Next", state="normal")
        self.back_button.configure(state="normal" if 0 < page < LAST else "disabled")
        self.cancel_button.configure(state="normal")
        pages = {"Checks": self.page_checks, "Source": self.page_source, "Files": self.page_files,
                 "Program": self.page_program, "Build": self.page_build, "English": self.page_english,
                 "Requirements": self.page_requirements, "Install": self.page_install}
        pages[STEPS[page]]()
        self.fit()

    def skipped(self, page: int) -> bool:
        """Whether a step doesn't apply: adding English to a port that reads it needs no program and no build."""
        return self.kind.get() == "add" and self.checked and self.add_reads and page in (PROGRAM, BUILD)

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
        elif self.page == ENGLISH and self.english.get() and not self.english_ok:
            self.check_english()   # (it goes on when all is well)
        else:
            self.show(self.following(self.page))

    def following(self, page: int) -> int:
        page += 1
        while self.skipped(page):
            page += 1
        return page

    def back(self) -> None:
        if not self.busy and self.page > 0:
            page = self.page - 1
            while page > 0 and self.skipped(page):
                page -= 1
            self.show(page)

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
            except (install.InstallError, install_english.EnglishError, portbuild.BuildError, OSError) as e:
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
        choices = [("dvd", "On its DVD", f"The game's files are read from the disc (or a copy of the disc's files). {found}"),
                   ("installed", "In a folder it is installed in",
                    "The port is added to that folder, or the game is copied to a new one, with your saves.")]
        if install_english.AVAILABLE:
            choices.append(("add", "Add English to a game the port is installed in",
                            "Only the English resources are added (and the port's program built again if the one "
                            "there can't read English). The game's files and your saves stay as they are."))
        for value, title, detail in choices:
            ttk.Radiobutton(self.body, text=title, variable=self.kind, value=value, command=self.forget_check).pack(anchor="w", pady=(8, 0))
            ttk.Label(self.body, text=detail, wraplength=WRAP - 30, foreground="#666666", justify="left").pack(anchor="w", padx=(22, 0))

    # ---- 3: which folders, and the files confirmed

    def forget_check(self) -> None:
        self.checked, self.program, self.unprotected = False, None, None
        self.add_reads = self.add_has = False
        if self.page == FILES and not self.busy:
            self.next_button.configure(state="disabled")
            if getattr(self, "check_result", None) is not None and self.check_result.winfo_exists():
                self.check_result.configure(text="", style="TLabel")

    def page_files(self) -> None:
        dvd = self.kind.get() == "dvd"
        if dvd and install.kind_of(Path(self.source.get() or ".")) != "dvd":
            self.source.set(str(self.dvds[0]) if getattr(self, "dvds", None) else "")
        if not dvd and install.kind_of(Path(self.source.get() or ".")) != "installed":
            self.source.set("")
        add = self.kind.get() == "add"
        self.heading("The game's folder" if add else "The game's files")
        if add:
            self.text("The folder of the game the port is installed in (the one with ADVcore.exe and SAKURA1). The "
                      "English is added to it; its game files, saves and settings stay as they are.", pady=(0, 2))
            self.folder_row(self.body, self.source, "The game the port is installed in")
        elif dvd:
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
        self.check_button = ttk.Button(row, text="Check the folder" if add else "Check the files", command=self.check_files)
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
        if self.kind.get() == "add" or (self.kind.get() == "installed" and self.in_place.get()):
            return source, source
        return source, Path(self.dest.get().strip()).resolve()

    def check_files(self) -> None:
        if self.busy:
            return
        kind = self.kind.get()
        if kind == "add":
            self.check_port_folder()
            return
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
            if self.page == FILES:
                self.next_button.configure(state="normal")

        self.work(job, done, on_progress=lambda a, b, _unit: self.check_bar.configure(value=a * 1000 // max(b, 1)))

    def making(self) -> str:
        """How the port's program is come by: "prebuilt", "build", "none" (as self.plan), or "keep" when English
        is added to a port that reads it already. Adding English to one that doesn't builds it (or takes a
        checkout's build, if that one reads English)."""
        if self.kind.get() != "add":
            return self.plan
        if self.add_reads:
            return "keep"
        if self.plan == "prebuilt" and self.prebuilt_english:
            return "prebuilt"
        return "build" if self.can_build else "none"

    def check_port_folder(self) -> None:
        """The Files page when English is added: the folder is a game with the port, and what its program is."""
        if not self.source.get().strip():
            self.check_result.configure(text="Name the folder first.", style="Bad.TLabel")
            return
        folder, _ = self.folders()
        self.check_button.configure(state="disabled")
        self.check_result.configure(text="Checking...", style="TLabel")

        def job(feed):
            reads, before, has = install.port_folder(folder)
            if not reads:
                if not (self.plan == "prebuilt" and self.prebuilt_english) and not self.can_build:
                    raise install.InstallError(
                        f"The port's program there was built without English, and there is no compiler here to "
                        f"build one that can ({self.compiler}). The installer's packages bring one.")
                if before is None:
                    raise install.InstallError(
                        f"The port's program there was built without English. To build one that can, the original "
                        f"program is needed, and {folder} has no {install.ORIGINAL}.")
            return reads, before, has

        def done(result, error):
            self.check_button.configure(state="normal")
            if error:
                self.check_result.configure(text=error, style="Bad.TLabel")
                return
            reads, before, has = result
            self.add_reads, self.add_has, self.checked = reads, has, True
            self.program = before
            self.unprotected = before[1] if before and before[2] == "unprotected" else None
            if reads:
                text = "The port is installed here, and its program reads English: it stays as it is."
            else:
                text = ("The port is installed here, but its program was built without English. The port is built "
                        "again from this installer's source and replaces ADVcore.exe; " + install.ORIGINAL +
                        ", your saves and the settings stay." if self.making() == "build" else
                        f"The port is installed here, but its program was built without English: it is replaced "
                        f"by {install.PORT}, which reads English.")
            if has:
                text += ("\nIt has English already: the English text is made again. Files you put in its ENGLISH "
                         "folder yourself stay, unless one of the same name is made.")
            self.check_text = text
            self.check_result.configure(text=text, style="Good.TLabel")
            self.english.set(True)
            for n, label in enumerate(self.step_labels):
                label.configure(style="Now.TLabel" if n == self.page else "Skipped.TLabel" if self.skipped(n) else "Step.TLabel")
            if self.page == FILES:
                self.next_button.configure(state="normal")
            self.fit()

        self.work(job, done)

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
            if self.page == PROGRAM:
                self.next_button.configure(state="normal")

        self.work(job, done)

    # ---- 5: the port's program, which is built here

    def page_build(self) -> None:
        if self.making() == "prebuilt":
            self.heading("The port's program")
            self.text(f"It is built already, and is installed as it is: {install.PORT}", "Good.TLabel")
            return
        if self.making() == "none":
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
        if self.page != BUILD or self.making() != "build" or self.busy:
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

    # ---- the English (where this source has tools/english.py)

    def page_english(self) -> None:
        add = self.kind.get() == "add"
        self.english_widgets = []
        self.heading("English")
        self.text("The port can show the game in English. The English is not part of this installer: it is made "
                  "now, on this computer, from your own copy of the Saturn version's fan translation (its discs, and "
                  "the Japanese discs it was made from) and the game's own files. It goes into the folder ENGLISH "
                  "in the game's folder.")
        box = ttk.Checkbutton(self.body, text="Install the English resources", variable=self.english)
        box.pack(anchor="w", pady=(0, 6))
        if add:
            self.english.set(True)
            box.configure(state="disabled")
        grid = ttk.Frame(self.body)
        grid.pack(fill="x")
        grid.columnconfigure(1, weight=1)

        def row(n, title, var, buttons):
            label = ttk.Label(grid, text=title)
            label.grid(row=n, column=0, sticky="w", padx=(0, 8), pady=2)
            entry = ttk.Entry(grid, textvariable=var)
            entry.grid(row=n, column=1, sticky="ew", pady=2)
            self.english_widgets += [label, entry]
            for column, (text, command) in enumerate(buttons):
                button = ttk.Button(grid, text=text, command=command, width=8)
                button.grid(row=n, column=2 + column, padx=(6, 0), pady=2)
                self.english_widgets.append(button)

        def folder(var, title):
            def browse():
                chosen = filedialog.askdirectory(parent=self, title=title, initialdir=var.get().split(";")[0].strip() or None)
                if chosen:
                    var.set(str(Path(chosen)))
            return browse

        def image(var, title):
            def browse():
                chosen = filedialog.askopenfilename(parent=self, title=title, filetypes=[
                    ("Disc images", "*.iso *.bin *.img"), ("All files", "*.*")])
                if chosen:
                    var.set(str(Path(chosen)))
            return browse

        def files(var, title):
            def browse():
                chosen = filedialog.askopenfilenames(parent=self, title=title, filetypes=[
                    ("Text files", "*.txt"), ("All files", "*.*")])
                if chosen:
                    have = [str(p) for p in install_english.split_files(var.get())]
                    var.set("; ".join(have + [str(Path(p)) for p in chosen if str(Path(p)) not in have]))
            return browse

        heading = ttk.Label(grid, text="Needed:", foreground="#666666")
        heading.grid(row=0, column=0, columnspan=4, sticky="w")
        row(1, "Japanese discs", self.en_japanese, [("Folder...", folder(self.en_japanese, "The Japanese Saturn discs")),
                                                    ("Image...", image(self.en_japanese, "A Japanese Saturn disc"))])
        row(2, "Translated discs", self.en_translated, [("Folder...", folder(self.en_translated, "The translated Saturn discs")),
                                                        ("Image...", image(self.en_translated, "A translated Saturn disc"))])
        optional = ttk.Label(grid, text="If you have them:", foreground="#666666")
        optional.grid(row=3, column=0, columnspan=4, sticky="w", pady=(6, 0))
        row(4, "Translations", self.en_extra, [("Add...", files(self.en_extra, "Translation files of your own"))])
        row(5, "String lists", self.en_strings, [("Add...", files(self.en_strings, "STRINGS.TXT files of your own"))])
        row(6, "Subtitles", self.en_subtitles, [("Folder...", folder(self.en_subtitles, "A folder of subtitles (.srt)"))])
        row(7, "Pictures", self.en_pictures, [("Folder...", folder(self.en_pictures, "A folder of redrawn pictures"))])
        self.english_widgets += [heading, optional]
        note = self.text("The discs: a folder that has their images (each disc's data track, .iso), or one image. "
                         "Translations: files of lines of your own, in the format tools/english.py takes with "
                         "--extra; string lists: STRINGS.TXT files (--strings); several of each, separated by ;. "
                         "Subtitles: .srt files named as the movies (MOVIE000.srt). Pictures: a folder that "
                         "tools/spr.py decode wrote, with your redrawn PNGs; only those you changed are used. The "
                         "port's docs/english.md and docs/english-assets.md say more.", pady=(6, 4))
        note.configure(foreground="#666666")
        start = ttk.Checkbutton(self.body, text="Start the game in English (language = english in SAVE\\port.ini)",
                                variable=self.en_start)
        start.pack(anchor="w")
        self.english_widgets += [note, start]
        self.english_result = self.text("", pady=(6, 0))
        self.english_shown()
        if self.english.get() and self.english_ok:
            self.english_result.configure(text="\n".join(self.english_found), style="Good.TLabel")

    def english_changed(self) -> None:
        """The English page's choices have changed: they are to be checked again."""
        self.english_ok = False
        self.english_shown()

    def english_shown(self) -> None:
        """The English page's boxes usable or not, as the first box says."""
        if self.page != ENGLISH or self.busy or not getattr(self, "english_widgets", None):
            return
        on = self.english.get()
        for widget in self.english_widgets:
            if widget.winfo_exists():
                widget.configure(state="normal" if on else "disabled")
        if self.english_result.winfo_exists():
            self.english_result.configure(text="", style="TLabel")
        if on and not self.prebuilt_english and self.making() == "prebuilt":
            self.english_result.configure(
                style="Bad.TLabel", text=f"Note: the port's program that is installed ({install.PORT}) was built "
                                         "without English and won't read it. Build it again from this source first.")

    def english_choice(self) -> install_english.Choice:
        def path(var):
            text = var.get().strip().strip('"')
            return Path(text).expanduser().resolve() if text else None
        return install_english.Choice(
            path(self.en_japanese), path(self.en_translated),
            [p.expanduser().resolve() for p in install_english.split_files(self.en_extra.get())],
            [p.expanduser().resolve() for p in install_english.split_files(self.en_strings.get())],
            path(self.en_subtitles), path(self.en_pictures), self.en_start.get())

    def check_english(self) -> None:
        """Next on the English page: what it names is checked (the discs opened and read), then the next page."""
        choice = self.english_choice()
        self.english_result.configure(text="Checking...", style="TLabel")

        def job(feed):
            return install_english.check(choice)

        def done(result, error):
            if self.page != ENGLISH:
                return
            self.next_button.configure(state="normal")
            if error:
                self.english_result.configure(text=error, style="Bad.TLabel")
                return
            problems, found = result
            if problems:
                self.english_result.configure(text="\n".join(problems), style="Bad.TLabel")
                self.fit()
                return
            self.english_found = found
            self.english_ok = True
            self.show(self.following(self.page))

        self.work(job, done)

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
        making = self.making()
        if self.kind.get() == "add":
            self.heading("Ready to add English")
            lines = [f"To    {dest}  (a game the port is installed in)"]
            self.copyable("\n".join(lines), 1 + sum(len(line) > 70 for line in lines))
            does = ["the game's files, your saves and the settings: they stay as they are"]
            if making == "keep":
                does.append("ADVcore.exe: it stays (it reads English already)")
            else:
                if making == "build":
                    does.insert(0, "the port's program is built first" + (
                        "" if self.sdk_here or self.sdk_from.get() == "folder" else
                        ", after Microsoft's headers and libraries are downloaded (you have accepted their licence)"))
                does.append(f"ADVcore.exe: replaced by the port that reads English ({install.ORIGINAL} stays)")
        else:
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
        if self.english.get():
            choice = self.english_choice()
            own = len(choice.extra) + len(choice.strings)
            does.append("ENGLISH: the English text, made from the Saturn discs" + (
                f" and {own} file{'s' if own != 1 else ''} of yours" if own else "")
                + (" (made again: what is there of yours stays)" if self.add_has else ""))
            if choice.subtitles is not None:
                count = len(install_english.subtitle_files(choice.subtitles))
                does.append(f"ENGLISH\\MOVIE: the subtitles ({count} file{'s' if count != 1 else ''})")
            if choice.pictures is not None:
                does.append("ENGLISH: the pictures you redrew (those whose PNG differs from the game's)")
            if choice.start:
                does.append("SAVE\\port.ini: language = english, so the game starts in English")
        self.text("\n".join(f"{NOTE} {line}" for line in does))

    # ---- 7: building and installing

    def page_install(self) -> None:
        source, dest = self.folders()
        kind = self.kind.get()
        plan = self.making()
        english = self.english_choice() if self.english.get() else None
        accepted = plan == "build" and not self.sdk_here and self.sdk_from.get() == "download" and self.accepted.get()
        sdk = Path(self.sdk_folder.get().strip()).resolve() if plan == "build" and not self.sdk_here and self.sdk_from.get() == "folder" else None
        self.heading(("Building the port and adding English" if plan == "build" else "Adding English") if kind == "add" else
                     "Building and installing" if plan == "build" else "Installing")
        self.install_bar = ttk.Progressbar(self.body, maximum=1000)
        self.install_bar.pack(fill="x", pady=(0, 4))
        self.install_status = self.text("", pady=(0, 6))
        self.log = tk.Text(self.body, height=11 if plan == "build" or english else 7, width=74, font=self.mono, relief="solid",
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
            if kind == "add":   # (the game is there: only the program, if it can't read English)
                built = True
                if plan != "keep":
                    install.finish(dest, self.unprotected, port, feed)
            else:
                feed.phase("Installing the game's files")
                dest.mkdir(parents=True, exist_ok=True)
                if kind == "dvd":
                    install.copy_dvd(source, dest, False, feed)
                elif dest != source:
                    install.copy_installed(source, dest, False, feed)
                else:
                    feed.say("Data: already here")
                built = install.finish(dest, self.unprotected, port, feed)
            failed = []
            if english is not None:   # (after the rest, which stays whatever happens here)
                try:
                    failed = install_english.make(dest, english, feed)
                except (Cancelled, portbuild.Stopped):
                    raise
                except Exception as e:
                    failed = [f"{type(e).__name__}: {e}"]
            return built, failed

        def done(result, error):
            self.cancel_button.configure(state="disabled" if not error else "normal")
            if error:
                self.install_status.configure(text=f"{error}\nWhat was written stays; go back and install again to go on from there.",
                                              style="Bad.TLabel")
                self.back_button.configure(state="normal", command=lambda: (self.back_button.configure(command=self.back), self.show(READY)))
                self.next_button.configure(state="normal")
                return
            result, failed = result
            self.installed = True
            self.install_bar.configure(value=1000)
            self.next_button.configure(state="normal")
            buttons = ttk.Frame(self.after_install)
            if failed:   # (the rest is installed: it is said, and the English can be tried again)
                self.install_status.configure(
                    text=("The port is installed" if kind != "add" else "The port is there") + f" in {dest}, but "
                         "the English could not all be made:\n" + "\n".join(failed) + "\nThe rest is done. Go back "
                         "and install again to try once more (what was made stays).", style="Bad.TLabel")
                self.back_button.configure(state="normal", command=lambda: (self.back_button.configure(command=self.back), self.show(READY)))
                self.cancel_button.configure(state="normal")
            if result:
                if not failed:
                    self.install_status.configure(
                        text=(f"English added. The game is ready in {dest}." if kind == "add" else
                              f"Installed. The game is ready in {dest}.") + (
                            "" if english is None or english.start else " Start it with -english, or choose English "
                            "in its settings, to play it in English."), style="Good.TLabel")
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

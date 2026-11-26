#!/usr/bin/env python3
"""Make the set of pictures to redraw for the English patch: every .SPR of the PC game known to have text drawn
in it, as a PNG with its sidecar (tools/spr.py), the Saturn game's version of the same picture where it is known
(Japanese, and the English translation's), and an index.

    python tools/english_set.py GAME_FOLDER OUT_FOLDER [--saturn-jp DISC1.iso --saturn-en DISC1.iso]
                                [--saturn-jp2 DISC2.iso --saturn-en2 DISC2.iso] [--keep]

OUT_FOLDER gets:

    pc\\<the file's path in the game>\\NAME.png, NAME.json (and NAME.guide.png for a sheet of several pictures)
    saturn_jp\\..., saturn_en\\...     the Saturn pictures that can be drawn: the full screens (the chapters' title
                                       cards, the loading screen) here, the others by tools/saturn_pic.py (the
                                       cautions, the staff screens, the menus' words, the playbill, the trust
                                       plates, the battles' names and panels, the minigames' words)
    index.csv, index.html              each PC file, what it is, its Saturn counterpart (or why there is none),
                                       what an edit must keep

A PNG already there is left alone unless it is still the original's (so the set can be made again without losing
work); --keep leaves every existing PNG alone. The pictures are the game's: OUT_FOLDER must be outside any
repository. Afterwards:

    python tools/spr.py build OUT_FOLDER\\pc GAME_FOLDER\\ENGLISH        (then run the port with -english)

The list below was made by looking at every picture of the folders that hold the game's screens and menus
(SAKURA1\\SYSTEM, TITLE, ICATCH, MAP, ITEM, WALL, ENDING; SAKURA2\\SYSTEM, BG; SAKURA3\\CG), not the backgrounds,
characters and battle units. "sure": text seen in it; "look": small or unclear at the size it was looked at.
Standard library only.
"""
import argparse
import csv
import html
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import saturn_iso               # noqa: E402
import saturn_pic               # noqa: E402
import spr                      # noqa: E402

# (folder, names, what it is, the Saturn disc's file that holds its counterpart, sure/look,
#  the Saturn pictures drawn beside it (tools/saturn_pic.py's names; "{game}": the minigame's own),
#  why there is none, or what to know about the ones there are)
T, L = "sure", "look"
NOT_CHANGED = "the translation changed no picture that goes with this one (nothing to show beside it)"
FONT = "the Saturn game writes this with its font, not with a picture: the words are in the message text"
GUESSED = ("the minigame's program, where the translation changed it, drawn at guessed widths: the menu's words every "
           "minigame has, the timers' units, the game's name and the words of its own pictures can be read; a text the "
           "Saturn writes with the minigame's font (the explanations) shows as that font's letters; parts are cut, "
           "sheared or noise")
BATTLE = "every battle's set, each picture once (from all the WKLnn.BIN of the discs given)"
ASSETS = [
    ("SAKURA1/TITLE", [f"TITLE{n}" for n in range(1, 11)], "chapter title card", "SAKURA1/TITLE{n}.BIN", T, [], ""),
    ("SAKURA1/SYSTEM", ["TITLE"], "title screen: logo pieces, menu entries, copyright line", "SAKURA1/LOGO.SH2", T,
     ["title_menu"], "the menu's words only; the logo's pieces are in a packed strip of pictures of several widths "
     "(LOGO.SH2 at 0x25410) that has no table this tool reads"),
    ("SAKURA1/SYSTEM", ["TL_ROGO0"], "title screen: the logo", "SAKURA1/LOGO.SH2", T, [],
     "in LOGO.SH2's packed strip of pictures of several widths (at 0x25410), which has no table this tool reads: not drawn"),
    ("SAKURA1/SYSTEM", ["MINISAKU"], "small logo screen", "SAKURA1/LOGO.SH2", T, ["staff2"], ""),
    ("SAKURA1/SYSTEM", ["NOWLOAD"], "\"now loading\" screen", "SAKURA1/LOAD.BIN, SAKURA1/LOADBGR.DAT", T, ["loading"], ""),
    ("SAKURA1/SYSTEM", ["CAUTION"], "caution marks", "SAKURA1/LOGO.SH2", T, [f"caution{n}" for n in range(1, 8)],
     "the Saturn's seven cautions are about its memory and discs: the frame and the layout are the same, the words are others"),
    ("SAKURA1/SYSTEM", ["MSTAFF"], "staff credits shown with the opening", "SAKURA1/LOGO.SH2", T, ["staff1", "staff2"], ""),
    ("SAKURA1/SYSTEM", ["KARAOKE"], "the opening song's karaoke lines", "SAKURA4 (the movies)", T, [],
     "drawn into the opening movie by the translation: see the subtitles of MOVIE000 (tools/saturn_film.py)"),
    ("SAKURA1/SYSTEM", ["OPTION"], "options and key configuration: frames and labels", "SAKURA (program)", T,
     ["system_words"], "the Saturn writes these labels with glyphs: the words, not a picture of the window"),
    ("SAKURA1/SYSTEM", ["SISTEM"], "system menu (save, load, options): frames, buttons, labels", "SAKURA (program)", T,
     ["system_windows", "system_words"], "two of the frames and the words (glyphs); the other frames are in a packed "
     "strip of pictures of several widths (SAKURA at 0x5AE38) that has no table this tool reads"),
    ("SAKURA1/SYSTEM", ["SIS_ICON"], "system menu's icons", "", L, [], NOT_CHANGED),
    ("SAKURA1/SYSTEM", ["OP_WIN"], "the playbill window (programme)", "SAKURA1/LOGO.SH2", T, ["playbill"], ""),
    ("SAKURA1/SYSTEM", ["OMKMOV_W", "OMKSND_W"], "extras: movie and sound lists' windows", "SAKURA1/OMALL.DAT", T, [],
     FONT + " (the two pieces of OMALL.DAT the translation changed are fonts)"),
    ("SAKURA1/SYSTEM", ["BURO_W"], "bromide album window (tabs)", "", T, [], NOT_CHANGED),
    ("SAKURA1/SYSTEM", ["TUIKA_W", "EXIT_W"], "small windows (added item, exit)", "", L, [], NOT_CHANGED),
    ("SAKURA1/SYSTEM", ["JYOUKI"], "steam gauge pieces", "", L, [], NOT_CHANGED),
    ("SAKURA1/ICATCH", ["IC01"], "eye-catch stamp", "SAKURA1/ICATALL.DAT", T, ["eyecatch_words"],
     "the eye-catch's menu words (glyphs) only: the stamp's picture is not changed by the translation"),
    ("SAKURA1/ICATCH", ["IC0100", "IC0200", "IC0300", "IC0400", "IC0501", "IC0502", "IC0600", "IC0700", "IC0800",
                        "IC0900", "IC1001", "IC1002", "IC1003", "IC1004", "IC1005", "IC1006"],
     "eye-catch (the logo is drawn in it)", "SAKURA1/ICATALL.DAT", T, [],
     "the translation left the eye-catches' pictures as they are (of ICATALL.DAT it changed the words and the trust plates)"),
    ("SAKURA1/ICATCH", ["LOAD"], "\"now loading\" (eye-catch)", "SAKURA1/LOAD.BIN", T, ["loading"], ""),
    ("SAKURA1/ICATCH", ["SHINRIAD"], "trust display's name plates", "SAKURA1/ICATALL.DAT", T,
     ["trust_plates", "trust_words"], "the Saturn's plates are empty and the names are written on them with glyphs"),
    ("SAKURA1/MAP", ["TMAP2"], "theatre map: characters' icons and the rooms' name labels", "SAKURA1/TMAPSP.BIN", T, [],
     "TMAPSP.BIN: the icons are plain rows of 4 bits a pixel, the labels' part (from 0x4EB4, the part the translation "
     "changed) is in a form not worked out: not drawn"),
    ("SAKURA1/MAP", ["FUKAGAWA"], "Fukagawa map: icons and name labels", "SAKURA1/FUKAGAWA.BIN", T, [],
     "FUKAGAWA.BIN: as TMAPSP.BIN, the labels' part (from 0x2F83) is in a form not worked out: not drawn"),
    ("SAKURA1/BG", ["BG1211", "BG1212", "BG1213"], "background with writing", "SAKURA1/BG121{n}.BIN", T, [],
     "BG121n.BIN: 8x8 cells of 8 bits a pixel from 0x40 with the writing in them, but their order on the screen and "
     "their colours are not in the file: not drawn"),
    ("SAKURA1/ENDING", ["STAFF_AI", "STAFF_KA", "STAFF_KO", "STAFF_MA", "STAFF_SA", "STAFF_SU"],
     "ending's staff roll", "", T, [], "no staff roll among the pictures the translation changed (of the endings' "
     "xx_CG.BIN it changed one small text picture: saturn_en/ending_text.png)"),
    ("SAKURA2/SYSTEM", ["NAMECHR", "NAMESP", "NAMEUNIT"], "battle: name plates (characters, special attacks, units)",
     "SAKURA2/WKLnn.BIN", T, ["battle_names"], BATTLE),
    ("SAKURA2/SYSTEM", ["SLGSYS00", "SLGSYS02", "SLGSYS03"], "battle: command icons, windows, status panel",
     "SAKURA2/WKLnn.BIN", T, ["battle_panels"], BATTLE),
    ("SAKURA2/SYSTEM", ["START", "CONTINUE", "YES_NO"], "battle: start, continue, yes/no", "SAKURA2/WKLnn.BIN", T,
     ["battle_panels"], BATTLE),
    ("SAKURA2/SYSTEM", ["BS_KIAI", "BS_LIFE", "BS_GAUGE", "ALLMAP"], "battle: gauges and the whole-map view",
     "SAKURA2/WKLnn.BIN", L, ["battle_panels"], BATTLE),
    ("SAKURA2/SYSTEM", ["BS_MOJIB", "BSDAMAGE"], "battle: digits and signs", "", L, [], NOT_CHANGED),
    ("SAKURA2/BG", ["GO_JINBU", "GO_KOUBU"], "battle: game over pictures", "", L, [], NOT_CHANGED),
    ("SAKURA3/CG/SYSTEM", ["CMDHANA", "CMDMAIGO", "CMDRYORI", "CMDSETSU", "CMDSHOT", "CMDSLOT", "CMDSOUJI", "CMDSWIM"],
     "minigames: the menu's command line", "SAKURA3/MINI*.BIN", T, ["{game}"], GUESSED),
    ("SAKURA3/CG/SYSTEM", ["J_HANA0", "J_HANA1", "J_MAIGO0", "J_MAIGO1", "J_RYORI0", "J_RYORI1", "J_SHOT0", "J_SHOT1",
                           "J_SLOT0", "J_SLOT1", "J_SOUJI0", "J_SWIM0", "J_SWIM1"],
     "minigames: the three-line explanation", "SAKURA3/MINI*.BIN", T, ["{game}"], GUESSED),
    ("SAKURA3/CG/SYSTEM", ["MMHAN_JI", "MMMAI_JI", "MMPL_JI", "MMRYO_JI", "MMSHA_JI", "MMSLT_JI", "MMSOJ_JI"],
     "minigames: the game's name", "SAKURA3/MINI*.BIN", T, ["{game}"], GUESSED),
    ("SAKURA3/CG/SYSTEM", ["MM_FONTA", "MM_PLAY", "MM_TIME", "MM_TIME2", "MM_TIME3"],
     "minigames: letters, \"practising\", the timers' digits and units", "SAKURA3/MINI*.BIN", T, ["{game}"], GUESSED),
    ("SAKURA3/CG/SYSTEM", ["MM_WIN", "MM_DEV"], "minigames: windows and the pad's buttons", "", L, [], NOT_CHANGED),
    ("SAKURA3/CG/COOK", ["COUNT"], "cooking: 3 2 1 GO", "SAKURA3/MINICOOK.BIN", T, ["MINICOOK"], GUESSED),
    ("SAKURA3/CG/HANA", ["MC_MOJI1", "MC_MOJI2", "MM_BUN", "MM_YAKU", "YAKU"],
     "hanafuda: round numbers, calls, texts, the hands' table", "SAKURA3/MINIHANA.BIN, HANAMAIN.BIN", T,
     ["MINIHANA", "HANAMAIN"], GUESSED),
    ("SAKURA3/CG/KOIKOI", ["CLICK", "CONTINUE", "MC_BACK", "MC_MENU", "MC_NAME", "MC_SHOUB", "MCCONFIG", "TSTTITLE",
                           "YAKU"],
     "koi-koi: prompts, menu, the players' name plates, title, the hands' table", "SAKURA3/HANAMAIN.BIN", T,
     ["HANAMAIN"], GUESSED),
    ("SAKURA3/CG/MAIGO", [f"NAME/NAME{n:02}" for n in range(1, 16)], "lost children: a child's name",
     "SAKURA3/MINIMAIG.BIN", T, [], FONT + " (MINIMAIG.BIN's font)"),
    ("SAKURA3/CG/MAIGO", ["MAIGO", "OKURI"], "lost children: the board and prompt", "SAKURA3/MINIMAIG.BIN", L,
     ["MINIMAIG"], GUESSED),
    ("SAKURA3/CG/SLOT", ["MC_SUJI", "MCSAITEN"], "slot: digits and score", "SAKURA3/MINISLOT.BIN", L, ["MINISLOT"], GUESSED),
]

# a PC minigame picture's name -> the Saturn minigame's program ("{game}" above); the ones for all games: the
# shooting gallery's, whose first pictures are the words every minigame's menu has
GAMES = (("HAN", "MINIHANA"), ("MAI", "MINIMAIG"), ("RYO", "MINICOOK"), ("SHOT", "MINISHOT"), ("SHA", "MINISHOT"),
         ("SLOT", "MINISLOT"), ("SLT", "MINISLOT"), ("SOUJI", "MINISOJI"), ("SOJ", "MINISOJI"), ("SWIM", "MINISWIM"))


def game_of(name: str) -> str:
    return next((game for mark, game in GAMES if mark in name[1:]), "MINISHOT")


SCREENS = ("TITLE", "LOAD.BIN")      # the Saturn files saturn_screen draws
SATURN_NOTE = ("The Saturn picture is a reference only: its screen is 320x224 (the PC's 640x480), its pictures are "
               "cut and coloured otherwise. It can't be dropped in. The full screens are in their colours; the "
               "others are drawn in greys (their colours are set by the Saturn programs and were not looked for).")
RULES = ("Keep the PNG's size and every picture's place on a sheet (NAME.guide.png shows the frames; the sidecar "
         "lists them). RGBA, 8 bits a channel, not interlaced. Colours: any, kept to 5 bits a channel (32 levels). "
         "Transparency: on or off, alpha under 128 is transparent. Pure cyan (0,255,255) is the game's colour key "
         "and shows transparent: don't paint with it.")


def saturn_screen(data: bytes) -> tuple[int, int, bytes]:
    """A full-screen picture of the Saturn game (SAKURA1/TITLEn.BIN, LOAD.BIN): 256 colours (15 bits,
    blue highest), then at 0x200 a map of 40x28 cells (32 bits each: twice the cell's number), then from 0x1380
    the cells (8x8, a byte a pixel; a title card's first is empty)."""
    colours = []
    for i in range(256):
        w = struct.unpack(">H", data[i * 2:i * 2 + 2])[0]
        colours.append(bytes(((w & 31) << 3 | (w & 31) >> 2, (w >> 5 & 31) << 3 | (w >> 5 & 31) >> 2,
                              (w >> 10 & 31) << 3 | (w >> 10 & 31) >> 2, 255)))
    columns, rows = 40, 28
    out = bytearray(columns * 8 * rows * 8 * 4)
    for i in range(columns * rows):
        cell = (struct.unpack(">I", data[0x200 + i * 4:0x204 + i * 4])[0] & 0xFFFF) // 2
        pixels = data[0x1380 + cell * 64:0x1380 + cell * 64 + 64]
        if len(pixels) < 64:
            continue
        for y in range(8):
            at = (((i // columns) * 8 + y) * columns * 8 + (i % columns) * 8) * 4
            out[at:at + 32] = b"".join(colours[v] for v in pixels[y * 8:y * 8 + 8])
    return columns * 8, rows * 8, bytes(out)


def find(folder: Path, name: str) -> Path | None:
    """The file whatever the case of its name."""
    wanted = (name + ".SPR").upper()
    for path in folder.iterdir() if folder.is_dir() else []:
        if path.name.upper() == wanted:
            return path
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("game"); parser.add_argument("out")
    parser.add_argument("--saturn-jp"); parser.add_argument("--saturn-en")
    parser.add_argument("--saturn-jp2", help="disc 2 of the original: its battles' names are drawn too")
    parser.add_argument("--saturn-en2", help="disc 2 of the translation")
    parser.add_argument("--keep", action="store_true")
    args = parser.parse_args()
    try:
        return run(args)
    except (spr.InputError, saturn_iso.InputError, OSError) as error:   # an input that is not what was expected
        print(spr.said(error))
        return 1


def run(args) -> int:
    game, out = Path(args.game), Path(args.out)
    folders = sorted({folder.split("/")[0] for folder, *_ in ASSETS})
    if not game.is_dir() or not all((game / name).is_dir() for name in folders):
        print(f"ERROR {game}: not the game's folder: give the folder that has {', '.join(folders)} in it")
        return 1
    if out.exists() and not out.is_dir():
        print(f"ERROR {out}: not a folder: give the folder the set is written to")
        return 1
    discs = {}
    if args.saturn_jp and args.saturn_en:
        discs = {"saturn_jp": saturn_iso.Iso(args.saturn_jp), "saturn_en": saturn_iso.Iso(args.saturn_en)}
    elif args.saturn_jp or args.saturn_en:
        print("ERROR give both --saturn-jp and --saturn-en (the same disc of the original and of the translation), or neither")
        return 1
    if bool(args.saturn_jp2) != bool(args.saturn_en2) or (args.saturn_jp2 and not discs):
        print("ERROR give --saturn-jp2 and --saturn-en2 together, with --saturn-jp and --saturn-en (disc 2 beside disc 1)")
        return 1
    drawn = {}      # tools/saturn_pic.py's pictures: name -> {"saturn_en": path, "saturn_jp": path}
    if discs:
        originals, translateds = [discs["saturn_jp"]], [discs["saturn_en"]]
        if args.saturn_jp2:
            originals.append(saturn_iso.Iso(args.saturn_jp2)); translateds.append(saturn_iso.Iso(args.saturn_en2))
        drawn = saturn_pic.write_set(originals, translateds, out)
    rows = []
    for folder, names, what, saturn, sure, wanted, why in ASSETS:
        for name in names:
            sub = Path(folder) / Path(name).parent
            source = find(game / sub, Path(name).name)
            if not source:
                print(f"not found: {folder}/{name}.SPR")
                continue
            target = out / "pc" / sub
            png = target / (source.stem + ".png")
            sidecar_path = target / (source.stem + ".json")
            edited = False
            if png.exists() and not sidecar_path.exists():
                # (without its .json there is no telling whether the picture was edited: it is not written over)
                print(f"left alone: {png} has no {sidecar_path.name} beside it; remove the picture to have it made again")
                continue
            if png.exists() and sidecar_path.exists() and not args.keep:
                try:
                    _, changed, _ = spr.encode(sidecar_path)
                    edited = bool(changed)
                except spr.InputError:      # (a PNG build can't use: it is the user's work all the same)
                    edited = True
            if edited or (args.keep and png.exists()):
                try:
                    sidecar, _ = spr.read_sidecar(sidecar_path)
                except spr.InputError as error:
                    print(f"left alone: {png} ({error})")
                    continue
            else:
                sidecar = spr.decode(source, target, game)
            if not sidecar:
                print(f"no picture that can be read: {source}")
                continue
            n = "".join(c for c in source.stem if c.isdigit())
            saturn_file = saturn.replace("{n}", n[-1:] if "BG121" in saturn else n)
            refs = {}
            first = saturn_file.split(",")[0]
            if discs and first in discs["saturn_jp"].files and first.rsplit("/", 1)[1].startswith(SCREENS):
                for which, disc in discs.items():
                    width, height, rgba = saturn_screen(disc.read(first))
                    ref = out / which / "SAKURA1" / (source.stem + ".png")
                    ref.parent.mkdir(parents=True, exist_ok=True)
                    spr.png_write(ref, width, height, rgba)
                    refs[which] = ref.relative_to(out).as_posix()
            for wanted_name in wanted:
                for which, path in drawn.get(wanted_name.replace("{game}", game_of(source.stem)), {}).items():
                    refs[which] = (refs[which] + ";" if which in refs else "") + path
            if not discs:
                reason = "no Saturn disc was given"
            elif not refs:
                reason = why or "not drawn"
            else:
                reason = why
            rows.append({
                "pc file": sidecar["file"],
                "png": png.relative_to(out).as_posix(),
                "what": what,
                "text": sure,
                "edited": "yes" if edited else "",
                "pictures": len(sidecar["pictures"]),
                "png size": f"{sidecar['png_size'][0]}x{sidecar['png_size'][1]}",
                "saturn file": saturn_file,
                "saturn_jp": refs.get("saturn_jp", ""),
                "saturn_en": refs.get("saturn_en", ""),
                "saturn reference": ("yes: " if refs.get("saturn_en") else "none: ") + reason if reason or not refs.get("saturn_en") else "yes",
                "rules": RULES,
                "saturn note": SATURN_NOTE if saturn_file else "",
            })
    if not rows:
        print(f"ERROR {game}: none of the game's pictures with text is in it: give the game's folder")
        return 1
    with open(out / "index.csv", "w", newline="", encoding="utf-8-sig") as file:
        writer = csv.DictWriter(file, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    page = ["<!doctype html><meta charset='utf-8'><title>Pictures with text</title>",
            "<style>body{font:14px sans-serif;background:#445;color:#eee;margin:16px}"
            "table{border-collapse:collapse}td,th{border:1px solid #667;padding:6px;vertical-align:top;text-align:left}"
            "img{max-width:420px;max-height:320px;background:repeating-conic-gradient(#777 0 25%,#999 0 50%) 0 0/16px 16px;"
            "image-rendering:pixelated}small{color:#bbc}a{color:#9cf}</style>",
            f"<h1>Pictures with text: {len(rows)} PC files</h1>",
            f"<p>{html.escape(RULES)}</p><p>{html.escape(SATURN_NOTE)}</p>",
            "<p>Rebuild: <code>python tools/spr.py build &lt;this folder&gt;\\pc &lt;game folder&gt;\\ENGLISH</code>, "
            "then start the port with <code>-english</code>. Only the files whose PNG changed are written.</p>",
            "<table><tr><th>PC file</th><th>PC picture (edit this)</th><th>Saturn, English</th><th>Saturn, Japanese</th></tr>"]
    for row in rows:
        def picture(paths):
            return "<br>".join(f"<a href='{html.escape(path)}'><img loading='lazy' src='{html.escape(path)}'></a>"
                               f"<br><small>{html.escape(path)}</small>" for path in paths.split(";") if path)
        page.append(
            f"<tr><td><b>{html.escape(row['pc file'])}</b><br>{html.escape(row['what'])}<br>"
            f"<small>{row['pictures']} picture(s), PNG {row['png size']}; text: {row['text']}"
            f"{'; EDITED' if row['edited'] else ''}<br>Saturn: {html.escape(row['saturn file']) or 'not known'}"
            f"<br>Saturn reference: {html.escape(row['saturn reference'])}</small></td>"
            f"<td>{picture(row['png'])}</td><td>{picture(row['saturn_en'])}</td><td>{picture(row['saturn_jp'])}</td></tr>")
    page.append("</table>")
    (out / "index.html").write_text("\n".join(page), encoding="utf-8")
    print(f"{len(rows)} files in {out}: index.csv, index.html")
    return 0


if __name__ == "__main__":
    sys.exit(main())

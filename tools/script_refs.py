"""Which scripts use which messages: reads the scenes' scripts (MACRO\\SSSS.BIN) as the game's interpreter does.

    python tools/script_refs.py --pc GAME                      every scene: its messages used and unused, counted
    python tools/script_refs.py --pc GAME --scene 0805         one scene's uses: address, command, message
    python tools/script_refs.py --pc GAME --message 60123      who uses a message's number (every scene, or --scene)
    python tools/script_refs.py --pc GAME --scene 0805 --dis   the scene's script, a command a line
    python tools/script_refs.py --pc GAME --links              which scene a script goes on to (SCENE, EYECATCH ...)
    python tools/script_refs.py --pc GAME --scene 0805 --why 60123
                                                               the branches the script takes to come to each use

A script is big-endian 16-bit words (game/src/text_00424140.cpp, DecodeMacro): a word whose high byte is 0 is
a command, one whose high byte is 0x10 or 0x20 starts an assignment to a variable (A[n] the scene's own, P[n]
the story's, kept in the save). An argument is one word (0x10nn: A[n], 0x20nn: P[n], 0x8000: the number in
the next word, anything else: the number itself). Addresses are in words.

A message is used by PRINT n, SELECT n, LIPS n, and SPECIAL 24 (a PRINT that does not wait: its message is
A[0], often set by the caller of a subroutine that prints). Where the argument is a variable, the script is
followed backwards from the command, into the callers, up to each assignment of that variable: the use is
listed at the address of the assignment ("through A[0] at ...": where the command is). An assignment that is
not a plain number (a sum, a choice's answer) is listed as "?".

"reached" says the command can be come to from the script's start by following every branch both ways (IF,
ON GOTO, GOSUB, a click on any area the script sets); it says nothing about whether the conditions can be true.

--why gives one shortest way from the script's start to a use, calls and returns matched, and of the branches
on it those that matter: the ones whose other side can come to the script's end (MACROEND, FIGHT, SCENE,
EYECATCH) without passing the use. A use with none is on every way through the script. Under a condition
stands what gives its variables their values (the commands found by going back from it). The conditions are
not evaluated: a way listed can be one no game takes.

Nothing here holds any of the game's text.
"""
import argparse
import os
import struct
import sys

# name, arguments (v: a value; w: a raw word, an address)
COMMANDS = {
    0x01: ("BEGINCDREAD", ""), 0x02: ("ENDCDREAD", ""), 0x03: ("CLICKWAIT", ""), 0x04: ("ITEMUNSET", "v"),
    0x05: ("SCENE", "v"), 0x06: ("MACROEND", ""), 0x07: ("BGEFFECT", ""), 0x08: ("CLICKCLEAR", "v"),
    0x09: ("EYECATCH", "v"), 0x0A: ("NOP0A", ""), 0x0B: ("NOP0B", ""), 0x0C: ("MINIGAME", "v"),
    0x0D: ("TEFFECT", "vv"), 0x0E: ("DISPMAP", "vv"), 0x0F: ("NOP0F", ""), 0x10: ("SPANIME", "vv"),
    0x11: ("SPECIAL", "v"), 0x12: ("BGTRANS", "vv"), 0x13: ("CDREAD", "vv"), 0x14: ("NOP14", ""),
    0x15: ("RETURN", ""), 0x16: ("SCROLL", "vvvvvv"), 0x17: ("SELECT", "v"), 0x18: ("NOP18", ""),
    0x19: ("MOVIE", "v"), 0x1A: ("CHARA", "vvvv"), 0x1B: ("CLICKAREA", "vwv"), 0x1C: ("NOP1C", ""),
    0x1D: ("NOP1D", ""), 0x1E: ("ENDIF", ""), 0x1F: ("FIGHT", "v"), 0x20: ("GOSUB", "w"),
    0x21: ("MUSIC", "v"), 0x22: ("PRINT", "v"), 0x23: ("TITLE", ""), 0x24: ("MAPROUTE", "vv"),
    0x25: ("BGPRI", "vv"), 0x26: ("BGOFF", ""), 0x27: ("COPYVAR", "vv"), 0x28: ("BGON", ""),
    0x2A: ("WALL", "v"), 0x2B: ("FACE", "v"), 0x2C: ("JUMP", "w"), 0x2D: ("ITEM", "vv"),
    0x2E: ("LIPS", "vv"), 0x2F: ("MOVE", "vv"), 0x30: ("NOP30", ""), 0x31: ("WAIT", "v"),
    0x32: ("PCM", "vv"), 0x33: ("BG", "vvvv"), 0x34: ("ED", ""), 0x35: ("GO", "vv"),
    0x37: ("NOP37", ""), 0x38: ("SE", "vvv"),
}
OPERATORS = {0: "==", 5: "<=", 6: ">=", 7: "!=", 8: "<", 9: ">"}
ARITHMETIC = {1: "+", 2: "-", 3: "/", 4: "*"}
# the commands after which this script does not go on (the game goes to a battle, another script, or the next)
LAST = ("MACROEND", "BGEFFECT", "ED", "FIGHT", "SCENE", "EYECATCH", "BAD")
# the commands that leave an answer in A[0]
SETS_A0 = ("SELECT", "LIPS", "MOVE", "DISPMAP", "MAPROUTE", "MINIGAME", "CLICKWAIT")


class Value:
    """An argument: a number, or a variable ("A" or "P", and which)."""

    def __init__(self, kind, n):
        self.kind, self.n = kind, n

    def __str__(self):
        return str(self.n) if self.kind == "#" else "%s[%d]" % (self.kind, self.n)


class Command:
    def __init__(self, at):
        self.at = at          # its address, in words
        self.name = ""
        self.values = []      # its arguments (Value)
        self.words = []       # its addresses
        self.next = at        # the word after it
        self.dest = None      # ASSIGN: the variable; its value in .expr (a list of Values and operators)
        self.expr = []
        self.table = []       # ON's addresses
        self.condition = None  # IF's and ELSE IF's: (a, operator, b)

    def number(self):
        """An ASSIGN's number, if it gives its variable a plain one."""
        if len(self.expr) == 1 and isinstance(self.expr[0], Value) and self.expr[0].kind == "#":
            return self.expr[0].n
        return None

    def test(self):
        a, op, b = self.condition
        return "%s %s %s" % (a, OPERATORS.get(op, "?%d" % op), b)

    def variables(self):
        """The variables a command reads."""
        values = list(self.values) + [e for e in self.expr if isinstance(e, Value)]
        if self.condition:
            values += [self.condition[0], self.condition[2]]
        return [str(v) for v in values if v.kind != "#"]

    def text(self):
        if self.name == "ASSIGN":
            return "%s = %s" % (self.dest, " ".join(str(e) for e in self.expr))
        if self.name in ("ONGOTO", "ONGOSUB"):
            return "%s %s -> %s" % (self.name, self.values[0], " ".join("%04X" % a for a in self.table))
        if self.name in ("IF", "ELSEIF"):
            return "%s %s  (else %04X)" % (self.name, self.test(), self.words[0])
        if self.name == "ELSE":
            return "ELSE  (to %04X after a true IF)" % self.words[0]
        parts = [str(v) for v in self.values] + ["%04X" % w for w in self.words]
        return (self.name + " " + ", ".join(parts)).strip()


class Script:
    """A scene's script, decoded from every address the script itself leads to.

    A place in it is an address; an ELSE or ELSE IF come to by the jump of an IF that did not hold is the
    negative of its address (the game goes on into it then; come to from above, after an IF that held, it jumps
    over). `steps` has where a place goes on without a call, `calls` the subroutines a place calls (GOSUB, ON
    GOSUB, and CLICKWAIT: any clicked area's address), coming back at the command's end."""

    def __init__(self, data):
        self.words = struct.unpack(">%dH" % (len(data) // 2), data[:len(data) // 2 * 2])
        self.commands = {}     # by address
        self.steps = {}        # place -> [(place, why)]
        self.calls = {}        # place -> [(subroutine's address, why)]
        self.returning = set()  # the subroutines that come to a RETURN
        self.reached = set()   # the addresses come to from the start
        self.places = set()
        self._back = None
        self._clicks = None
        self._walk()

    def _word(self, at):
        return self.words[at] if at < len(self.words) else 0xFFFF

    def _value(self, at):
        word = self._word(at)
        high = word >> 8
        if high == 0x10:
            return Value("A", word & 255), at + 1
        if high == 0x20:
            return Value("P", word & 255), at + 1
        if high == 0x80:
            return Value("#", self._word(at + 1)), at + 2
        return Value("#", word), at + 1

    def decode(self, at):
        """The command at an address (as DecodeMacro reads it)."""
        c = Command(at)
        word = self._word(at)
        high, low = word >> 8, word & 255
        p = at + 1
        if high in (0x10, 0x20):
            # an assignment: the variable, then operands and operators up to 0xFFFF (DecodeShiki)
            c.name = "ASSIGN"
            c.dest = Value("A" if high == 0x10 else "P", low)
            while p < len(self.words):
                token = self._word(p)
                p += 1
                if token == 0xFFFF:
                    break
                kind = token >> 8
                if kind == 0x10:
                    c.expr.append(Value("A", token & 255))
                elif kind == 0x20:
                    c.expr.append(Value("P", token & 255))
                elif kind == 0x40:
                    if token & 255:    # (0x4000 is the "=")
                        c.expr.append(ARITHMETIC.get(token & 255, "?%d" % (token & 255)))
                elif kind == 0x80:
                    c.expr.append(Value("#", self._word(p)))
                    p += 1
        elif high:
            c.name = "BAD"
        elif low == 0x00:
            token = self._word(p)
            p += 1
            c.name = {0x2C: "ONGOTO", 0x20: "ONGOSUB"}.get(token, "BAD")
            if c.name != "BAD":
                value, p = self._value(p)
                c.values.append(value)
                while p < len(self.words) and self._word(p) != 0xFFFF:
                    c.table.append(self._word(p))
                    p += 1
                p += 1
        elif low == 0x36:
            c.name = "IF"
            c.words.append(self._word(p))
            a, p = self._value(p + 1)
            op = self._word(p) & 255
            b, p = self._value(p + 1)
            c.condition = (a, op, b)
            p += 1    # (a word the game steps over when the condition holds)
        elif low == 0x29:
            c.name = "ELSE"
            c.words.append(self._word(p))
            p += 1
            if self._word(p) == 0x36:
                c.name = "ELSEIF"
                a, p = self._value(p + 1)
                op = self._word(p) & 255
                b, p = self._value(p + 1)
                c.condition = (a, op, b)
            p += 1
        elif low in COMMANDS:
            c.name, shape = COMMANDS[low]
            for kind in shape:
                if kind == "v":
                    value, p = self._value(p)
                    c.values.append(value)
                else:
                    c.words.append(self._word(p))
                    p += 1
        else:
            c.name = "BAD"
        c.next = p
        return c

    def command(self, at):
        at = abs(at)
        if at not in self.commands:
            self.commands[at] = self.decode(at)
        return self.commands[at]

    def _unless(self, dest):
        """The place an IF that does not hold jumps to: an ELSE there is gone into."""
        if 0 < dest < len(self.words) and self.command(dest).name in ("ELSE", "ELSEIF"):
            return -dest
        return dest

    def _clicked(self):
        """The addresses the script's CLICKAREAs give (a CLICKWAIT calls the one of the area clicked)."""
        if self._clicks is None:
            self._clicks = []
            at = 0
            while at < len(self.words):     # (in the file's order: the walk needs them before it is done)
                c = self.decode(at)
                if c.name == "CLICKAREA" and (c.values[0].kind != "#" or c.values[0].n) and c.words[0] < len(self.words):
                    if all(a != c.words[0] or n != str(c.values[0]) for a, n in self._clicks):
                        self._clicks.append((c.words[0], str(c.values[0])))
                at = max(c.next, at + 1)
        return self._clicks

    def _follow(self, place):
        """(steps, calls) of a place."""
        c = self.command(place)
        if place < 0:
            if c.name == "ELSE":
                return [(c.next, "else")], []
            return [(c.next, "else, " + c.test()), (self._unless(c.words[0]), "else, not (%s)" % c.test())], []
        if c.name in LAST or c.name == "RETURN":
            return [], []
        if c.name == "JUMP":
            return [(c.words[0], "")], []
        if c.name == "ONGOTO":
            return [(a, "%s is %d" % (c.values[0], i)) for i, a in enumerate(c.table)], []
        if c.name == "ONGOSUB":
            return [], [(a, "%s is %d" % (c.values[0], i)) for i, a in enumerate(c.table)]
        if c.name == "GOSUB":
            return [], [(c.words[0], "")]
        if c.name == "CLICKWAIT":
            return [], [(a, "a click on area %s" % n) for a, n in self._clicked()]
        if c.name == "IF":
            return [(c.next, c.test()), (self._unless(c.words[0]), "not (%s)" % c.test())], []
        if c.name in ("ELSE", "ELSEIF"):
            return [(c.words[0], "")], []     # (after an IF that held)
        return [(c.next, "")], []

    def _walk(self):
        """The places come to from the start, and which subroutines return (found together: a call is gone
        past only if its subroutine returns)."""
        while True:
            seen, todo = set(), [0]
            while todo:
                place = todo.pop()
                if place in seen or abs(place) >= len(self.words):
                    continue
                seen.add(place)
                if place not in self.steps:
                    self.steps[place], self.calls[place] = self._follow(place)
                todo.extend(p for p, _ in self.steps[place])
                todo.extend(p for p, _ in self.calls[place])
                if any(p in self.returning for p, _ in self.calls[place]):
                    todo.append(self.command(place).next)
            more = set()
            for entry in {p for place in seen for p, _ in self.calls[place]} - self.returning:
                if any(self.command(p).name == "RETURN" for p in self.inside(entry)):
                    more.add(entry)
            if not more:
                break
            self.returning |= more
        self.places = seen
        self.reached = {abs(p) for p in seen}

    def onward(self, place, passable=None):
        """Where a place goes on inside its subroutine: its steps, and past its call if a subroutine it calls is
        in `passable` (those that return, if not given)."""
        if passable is None:
            passable = self.returning
        out = list(self.steps.get(place, ()))
        if any(p in passable for p, _ in self.calls.get(place, ())):
            out.append((self.command(place).next, ""))
        return out

    def inside(self, start, passable=None, without=None):
        """The places come to from one without leaving its subroutine."""
        seen, todo = set(), [start]
        while todo:
            place = todo.pop()
            if place in seen or place == without or place not in self.steps:
                continue
            seen.add(place)
            todo.extend(p for p, _ in self.onward(place, passable))
        return seen

    def sweep(self):
        """Every command by going through the file from its start, reached or not (the parts the walk did not
        come to can be decoded wrongly: data, or a command read from its middle)."""
        out = []
        at = 0
        while at < len(self.words):
            c = self.commands.get(at) or self.decode(at)
            out.append(c)
            at = max(c.next, at + 1)
        return out

    def uses(self):
        """The commands that show a message: (address, command, Value, reached) in the file's order. SPECIAL 24's
        message is A[0]."""
        out = []
        for c in self.sweep():
            reached = c.at in self.reached
            if c.name in ("PRINT", "SELECT", "LIPS"):
                out.append((c.at, c.name, c.values[0], reached))
            elif c.name == "SPECIAL" and c.values[0].kind == "#" and c.values[0].n == 24:
                out.append((c.at, "NOWAITPRINT", Value("A", 0), reached))
        return out

    def _before(self):
        """place -> the places the script can come from, a subroutine entered from each of its calls and each of
        its RETURNs followed by the end of each of its calls (more ways than the game has: no matching)."""
        if self._back is None:
            back = {}
            for place in self.places:
                for p, _ in self.steps[place]:
                    back.setdefault(p, set()).add(place)
                for entry, _ in self.calls[place]:
                    back.setdefault(entry, set()).add(place)
                    if entry in self.returning:
                        for r in self.inside(entry):
                            if self.command(r).name == "RETURN":
                                back.setdefault(self.command(place).next, set()).add(r)
            self._back = back
        return self._back

    def resolve(self, place, variable):
        """What a variable can hold at a place: [(number, the address of the assignment)], found by going back
        from it along every way to it up to an assignment of the variable. The number is None where the
        variable is given something that is not a plain number (a sum, another variable, a choice's answer)."""
        back = self._before()
        out, seen = set(), set()
        todo = list(back.get(place, ()))
        while todo:
            p = todo.pop()
            if p in seen:
                continue
            seen.add(p)
            c = self.command(p)
            if p > 0:
                if c.name == "ASSIGN" and str(c.dest) == variable:
                    out.add((c.number(), p))
                    continue
                if variable == "A[0]" and (c.name in SETS_A0 or (c.name == "SPECIAL" and c.values[0].kind == "#"
                                                                and c.values[0].n in (25, 91))):
                    out.add((None, p))
                    continue
                if variable == "A[1]" and c.name == "SCROLL":
                    out.add((None, p))
                    continue
                if c.name == "COPYVAR" and "A[%s]" % c.values[1] == variable:
                    out.add((None, p))
                    continue
            todo.extend(back.get(p, ()))
        return sorted(out, key=lambda e: (e[1], e[0] or 0))

    # -- the way to a command ----------------------------------------------------------------------------------

    def _avoiding(self, target):
        """The subroutines that can return, and those that can come to the script's end, without passing a
        place: (returning, ending); the script itself is subroutine 0."""
        entries = {0} | {p for place in self.places for p, _ in self.calls[place]}
        returning, ending = set(), set()
        changed = True
        while changed:
            changed = False
            for entry in entries:
                if entry in returning and entry in ending:
                    continue
                for place in self.inside(entry, returning, target):
                    name = self.command(place).name
                    if place > 0 and name == "RETURN" and entry not in returning:
                        returning.add(entry)
                        changed = True
                    if ((place > 0 and name in LAST) or any(p in ending for p, _ in self.calls[place])) \
                            and entry not in ending:
                        ending.add(entry)
                        changed = True
        return returning, ending

    def _holding(self, target):
        """The subroutines a place is in, or in a subroutine they call."""
        entries = {0} | {p for place in self.places for p, _ in self.calls[place]}
        holding = set()
        changed = True
        while changed:
            changed = False
            for entry in entries - holding:
                places = self.inside(entry)
                if target in places or any(p in holding for place in places for p, _ in self.calls[place]):
                    holding.add(entry)
                    changed = True
        return holding

    def why(self, target):
        """One shortest way from the script's start to a command, calls and returns matched: (always, branches).
        `always`: no way through the script to its end avoids the command. `branches`: [(address, the command's
        text, the side taken, what sets its variables)] for the branches on the way whose other side can come
        to the script's end without the command. None if the command is not reached."""
        if target not in self.places:
            return None
        returning, ending = self._avoiding(target)
        holding = self._holding(target)
        memo = {}

        def ends(place, stack):
            """Whether the script can end from a place without the target, the calls' ends in `stack`."""
            key = (place, len(stack))
            if key in memo:
                return memo[key]
            memo[key] = False
            result = False
            for p in self.inside(place, returning, target):
                name = self.command(p).name
                if p > 0 and name in LAST or any(e in ending for e, _ in self.calls[p]):
                    result = True
                    break
                if p > 0 and name == "RETURN" and stack and ends(stack[-1], stack[:-1]):
                    result = True
                    break
            memo[key] = result
            return result

        branches = []
        start, stack, depth = 0, (), 0
        while depth < 50:
            depth += 1
            # the nearest place of this subroutine that is the target, or calls a subroutine holding it
            came = {start: None}
            queue, goal = [start], None
            while queue and goal is None:
                more = []
                for place in queue:
                    if place == target or any(e in holding for e, _ in self.calls[place]):
                        goal = place
                        break
                    for p, why in self.onward(place):
                        if p not in came and p in self.steps:
                            came[p] = (place, why)
                            more.append(p)
                queue = more
            if goal is None:
                return None
            path, place = [], goal
            while came[place] is not None:
                previous, why = came[place]
                path.append((previous, place, why))
                place = previous
            for previous, place, why in reversed(path):
                others = [p for p, _ in self.onward(previous, returning) if p != place]
                if others and any(ends(p, stack) for p in others):
                    branches.append((abs(previous), self.command(previous).text(), why or "goes on", self._sets(previous)))
            if goal == target:
                break
            # of the subroutines called there, the one the target is in itself, the nearest before it
            entry, why = min(((e, w) for e, w in self.calls[goal] if e in holding),
                             key=lambda c: (target not in self.inside(c[0]), c[0] > target, abs(target - c[0])))
            site = self.command(goal).next
            others = [e for e, _ in self.calls[goal] if e != entry]
            if any(e in ending or (e in returning and ends(site, stack)) for e in others):
                branches.append((abs(goal), self.command(goal).text(), why, self._sets(goal)))
            start, stack = entry, stack + (site,)
        return 0 not in ending, branches

    def _sets(self, place):
        """What gives the variables of a place's command their values: "A[0]: SELECT 20001 at 0123; ..."."""
        out = []
        for variable in dict.fromkeys(self.command(place).variables()):
            found = self.resolve(place, variable)
            texts = []
            for _, where in found[:6]:
                c = self.command(where)
                texts.append("%s at %04X" % (c.text() if c.name != "CLICKWAIT" else "the area clicked", where))
            if len(found) > 6:
                texts.append("and %d more" % (len(found) - 6))
            out.append("%s: %s" % (variable, "; ".join(texts) if texts else "not set in this script"))
        return " | ".join(out)


def table_numbers(data):
    """A message table's numbers, in its order (MACRO\\SSSSTBL.BIN: big-endian words; the pairs' length in
    words, the lip timings' offset, then (number, position) pairs). The game takes the first pair of a number."""
    count = struct.unpack_from(">H", data, 0)[0]
    return [struct.unpack_from(">H", data, 4 * i)[0] for i in range(1, count // 2)]


def scenes(folder):
    macro = os.path.join(folder, "MACRO")
    out = []
    for name in sorted(os.listdir(macro)):
        upper = name.upper()
        if len(upper) == 8 and upper.endswith(".BIN") and upper[:4].isdigit():
            out.append(upper[:4])
    return out


def load(folder, scene):
    macro = os.path.join(folder, "MACRO")
    with open(os.path.join(macro, scene + ".BIN"), "rb") as f:
        script = Script(f.read())
    with open(os.path.join(macro, scene + "TBL.BIN"), "rb") as f:
        numbers = table_numbers(f.read())
    return script, numbers


def used_numbers(script):
    """{number: [(address, command, reached, how)]}: how is "direct", or the variable the number comes through
    and where its command is; the address is then that of the assignment that gives the variable the number. A
    use whose variable is given something else than a number is under the number None."""
    out = {}
    for at, name, value, reached in script.uses():
        if value.kind == "#":
            out.setdefault(value.n, []).append((at, name, reached, "direct"))
        elif reached:
            for n, where in script.resolve(at, str(value)):
                out.setdefault(n, []).append((where, name, True, "%s at %04X" % (value, at)))
        else:
            out.setdefault(None, []).append((at, name, False, str(value)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--pc", required=True, help="the PC game's folder (the one with MACRO in it)")
    ap.add_argument("--scene", help="one scene, as its files are named (0805)")
    ap.add_argument("--message", type=int, help="a message's number: who uses it")
    ap.add_argument("--why", type=int, help="a message's number: the branches on the way to each use")
    ap.add_argument("--dis", action="store_true", help="the script, a command a line (with --scene)")
    ap.add_argument("--links", action="store_true", help="the scenes each script goes on to")
    args = ap.parse_args()
    names = [args.scene] if args.scene else scenes(args.pc)

    if args.dis:
        script, _ = load(args.pc, names[0])
        for c in script.sweep():
            print("%04X %s %s" % (c.at, " " if c.at in script.reached else "-", c.text()))
        return 0
    if args.links:
        for scene in names:
            script, _ = load(args.pc, scene)
            for c in script.sweep():
                if c.name in ("SCENE", "EYECATCH", "FIGHT", "MINIGAME", "MACROEND"):
                    print("%s %04X %s %s %s" % (scene, c.at, "reached" if c.at in script.reached else "not reached",
                                                c.name, ", ".join(str(v) for v in c.values)))
        return 0
    if args.why is not None:
        for scene in names:
            script, _ = load(args.pc, scene)
            for at, name, reached, how in used_numbers(script).get(args.why, []):
                print("%s %04X %s%s" % (scene, at, name, "" if how == "direct" else " through " + how))
                found = script.why(at)
                if found is None:
                    print("    not reached")
                    continue
                always, branches = found
                if always:
                    print("    on every way through the script")
                for where, text, side, sets in branches:
                    print("    %04X %s: %s" % (where, text, side))
                    if sets:
                        print("         %s" % sets)
        return 0
    if args.message is not None:
        for scene in names:
            script, numbers = load(args.pc, scene)
            found = used_numbers(script).get(args.message, [])
            if args.message in numbers or found:
                where = ", ".join("%04X %s%s%s" % (at, name, "" if how == "direct" else " through " + how,
                                                   "" if reached else " (not reached)") for at, name, reached, how in found)
                print("%s: %s; %s" % (scene, "in the table" if args.message in numbers else "NOT in the table",
                                      where or "no use"))
        return 0
    if args.scene:
        script, numbers = load(args.pc, names[0])
        for n, found in sorted(used_numbers(script).items(), key=lambda e: (e[0] is None, e[0] or 0)):
            for at, name, reached, how in found:
                note = "" if how == "direct" else "  (through %s)" % how
                note += "" if reached else "  (not reached)"
                if n is not None and n not in numbers:
                    note += "  (not in the table)"
                print("%04X %-11s %s%s" % (at, name, "?" if n is None else n, note))
        return 0
    print("scene  messages  used directly  through a variable only  unused  uses not resolved  bad commands reached")
    for scene in names:
        script, numbers = load(args.pc, scene)
        used = used_numbers(script)
        direct = {n for n, uses in used.items() if any(how == "direct" for _, _, _, how in uses)}
        table = set(numbers)
        bad = sum(1 for at in script.reached if script.commands[at].name == "BAD")
        print("%s  %7d  %5d  %7d  %6d  %7d  %d" % (scene, len(table), len(table & direct),
                                                  len((table & set(used)) - direct), len(table - set(used)),
                                                  len(used.get(None, ())), bad))
    return 0


if __name__ == "__main__":
    sys.exit(main())

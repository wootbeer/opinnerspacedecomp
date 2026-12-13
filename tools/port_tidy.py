#!/usr/bin/env python3
"""Warning clean-up of the generated port code (after tools/port_int16.py).

The generated files must compile without warnings under the port's flags
(-Wall -Wextra -pedantic, GCC and clang).  The warnings come from the
decomp's shape, not from the port, and each class is handled by a rule
that leaves the C semantics unchanged:

  unused local        a frame filler nothing reads or writes: the
                      declaration is dropped.
  set, never read     a local only stored to: `v = f(...);` becomes
                      `f(...);` and a store without side effects is
                      dropped, then the declaration; where a store is not a
                      statement of its own, `(void)v;` follows the
                      declarations instead.
  unused parameter    `(void)p;` after the declarations (fixed signatures:
                      callbacks, slots of function pointer tables).
  unused label        dropped (no goto names it).
  char subscript      `a[(int)c]`: the index is the signed char value, as
                      in 1994 (plain char is signed in the port).
  precedence          explicit parentheses where GCC or clang ask for them:
                      `&&` within `||`, + or - inside a shift or in an
                      operand of & | ^, a comparison in an operand of
                      & | ^, & or ^ in an operand of |, & in ^, and an
                      assignment used as a condition.  They spell the
                      grouping C already gives the expression.
  empty body          `;` as the body of if/while/do/for becomes `{ }`.
  packed by pointer   `&g` of a DGROUP global (a packed T_u view at an
                      even offset of the aligned dgroup) for a T *
                      parameter: `(T *)&g`.
  read before set     a local the compilers see read on a path that never
                      set it (-Wmaybe-uninitialized, -Wsometimes-
                      uninitialized) gets `= 0` (`= {0}`): every HPALETTE local
                      (the saved palette of a DC, set by SelectPalette and
                      restored under the same game_palette test; the
                      port's SelectPalette(dc, 0) does nothing) and the
                      locals of the table ZERO_INIT below.  Most are never
                      read unset (the compiler cannot see the invariant);
                      the ones 1994 reads as stack garbage are marked
                      REAL there and in NOTES-port.md.

Used by tools/port_translate.py (counts go to port/translate-notes.txt).
Run alone on the generated files it must find nothing left to do:
    python3 -I tools/port_tidy.py [segNN.c ...]
"""
import os
import re
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import port_int16 as pi  # noqa: E402
from port_int16 import c_ast, S8  # noqa: E402

CHAR = ('i', S8)        # plain char, told apart from signed char by identity
UNKNOWN_T = pi.UNKNOWN

SHIFT = {'<<', '>>'}
BITOP = {'&', '|', '^'}
ADD = {'+', '-'}
CMP = {'==', '!=', '<', '>', '<=', '>='}


def needs_parens(parent, child):
    """GCC's -Wparentheses and clang's -Wlogical-op/-Wshift-op/
    -Wbitwise-op-parentheses: child is an operand of parent."""
    if parent == '||':
        return child == '&&'
    if parent in SHIFT:
        return child in ADD
    if parent in BITOP:
        if child in ADD or child in CMP:
            return True
        if parent == '|':
            return child in ('&', '^')
        if parent == '^':
            return child == '&'
    return False


def fn_macros():
    """Names of the function-like macros of game.h and win16api.h (their
    uses parse as calls but have no side effects of their own)."""
    names = set()
    for h in ('win16api.h', 'game.h'):
        with open(os.path.join(pi.GAME, h)) as f:
            names.update(re.findall(r'^#define\s+(\w+)\(', f.read(), re.M))
    return names


MACROS = fn_macros()


def dgroup_views():
    """name -> (view type, is an array, DGROUP offset) of the globals."""
    with open(os.path.join(pi.GAME, 'game.h')) as f:
        t = f.read()
    return {m.group(1): (m.group(2), bool(m.group(3)), int(m.group(4), 16)) for m in re.finditer(
        r'^#define\s+(\w+)\s+DGROUP_AT\((\w+) \(\*\)(\[\])?, 0x([0-9a-f]+)\)', t, re.M)}


VIEWS = dgroup_views()


def walk(n, parent=None):
    yield n, parent
    for _, c in n.children():
        yield from walk(c, n)


def has_effect(n):
    for x, _ in walk(n):
        if isinstance(x, c_ast.FuncCall) and not (
                isinstance(x.name, c_ast.ID) and x.name.name in MACROS):
            return True
        if isinstance(x, c_ast.Assignment):
            return True
        if isinstance(x, c_ast.UnaryOp) and x.op in ('++', '--', 'p++', 'p--'):
            return True
    return False

# --- read before set ---------------------------------------------------
# (file, function, local) -> reason.  The value is 0 (`{0}` for a
# struct).  FP: never read unset; the reason says why the compiler cannot
# see it.  REAL: 1994 reads stack garbage there on a reachable path; 0 is
# a provisional value (NOTES-port.md "Needs human judgement").
_FP = 'FP'
_REAL = 'REAL'
ZERO_INIT = {}


def _zi(file, func, names, kind, why):
    for n in names.split():
        ZERO_INIT[(file, func, n)] = (kind, why)


_zi('seg02.c', 'WinMain', 's', _FP, 'every WNDCLASS field is set before RegisterClass')
_zi('seg03.c', 'fn_03_06ec', 'tt tn', _FP, 'only message type 14 reaches the reads')
_zi('seg04.c', 'fn_04_4fc8', 'sel', _FP, 'read only after a match set it')
_zi('seg04.c', 'fn_04_59bc', 'btype bidx s9686 s9688 s968a', _FP,
    'the unset store to g_9686.. is overwritten by fn_04_8626 before any read')
_zi('seg04.c', 'fn_04_702e', 'age', _FP, 'the format section is skipped when nothing was found')
_zi('seg06d.c', 'fn_06_2dba', 'a b', _FP, 'modes 0-2 only')
_zi('seg07.c', 'fn_07_3bae', 'old', _FP, 'restored under the test that saved it')
_zi('seg07.c', 'fn_07_40c4', 'dci', _FP, 'f_44 is 120 or 200')
_zi('seg07.c', 'fn_07_5090', 'd', _FP, 'cnt is 1-3 at the switch')
_zi('seg07.c', 'fn_07_5b68', 'chance', _FP, 'detail_level 0-3')
_zi('seg07.c', 'fn_07_5d6a', 'pct', _FP, 'detail_level 0-3')
_zi('seg07b.c', 'fn_07_13b2', 'r', _FP, 'object types <= 14 and 20-25 only')
_zi('seg07b.c', 'fn_07_158e', 'n x y', _FP, 'object types <= 14 and 20-25 only')
_zi('seg08.c', 'fn_08_19b0', 'dir', _FP, 'the ranges cover every direction')
_zi('seg08.c', 'fn_08_1b54', 'saved', _FP, 'restored under the test that saved it')
_zi('seg08b.c', 'fn_08_3688', 'k', _FP, 'fn_08_6f3c sets k before use')
_zi('seg08b.c', 'fn_08_3aec', 'w', _FP, 'read only when set')
_zi('seg09.c', 'fn_09_6dec', 'r', _FP, 'read only when set')
_zi('seg09.c', 'fn_09_6fee', 'k3', _FP, 'g_9ea0 is 1, 5 or 10')
_zi('seg09.c', 'fn_09_6fee', 'strid', _FP, 'relations 0 and 3 are filtered out; 1-8 are cases')
_zi('seg09b.c', 'fn_09_2828', 'b', _FP, 'g_9ea0 is 1, 5 or 10')
_zi('seg09b.c', 'fn_09_2828', 'mode', _FP, 'g_964a is never negative')
_zi('seg09b.c', 'fn_09_4896', 't118', _FP, 'read only when t114 > 0, set with it')
_zi('seg09b.c', 'fn_09_3202', 'budget', _FP, 'read only when g_94b0 or g_094e (budget 0) is set')
_zi('seg10.c', 'fn_10_3a2e', 'bm1 dc1 ob1', _FP, 'used under the test that set them')
_zi('seg10.c', 'fn_10_5102', 'id n x y', _FP, 'read only when set')
_zi('seg10.c', 'fn_10_7b48', 'k', _FP, 'only a dead k++ reads it unset')
_zi('seg10.c', 'world_map', 'bm', _FP, 'the result is unused when unset')
_zi('seg10.c', 'draw_letters', 'l', _FP, 'alignment 0-2 only')
_zi('seg10b.c', 'fn_10_16ba', 'a b', _FP, 'read only when set')
_zi('seg10b.c', 'fn_10_38e0', 'hg', _FP, 'read only when set')
_zi('seg11.c', 'fn_11_170a', 'r', _FP, 'read only when set')
_zi('seg11.c', 'fn_11_2154', 'x0', _FP, 'alignment 0 or 2 only')
_zi('seg11.c', 'fn_11_238e', 'rel', _FP, 'read only when set')
_zi('seg11.c', 'fn_11_2ff6', 'src w sdc oldsrc', _FP, 'read only when set (if (src))')
_zi('seg11.c', 'fn_11_7c12', 'w', _FP, 'read only when set')
_zi('seg11.c', 'fn_11_947a', 'tn', _FP, 'read only when tt != -1, which sets it')
_zi('seg11.c', 'fn_11_9fdc', 'bn', _FP, 'read only when set')
_zi('seg12.c', 'fn_12_129e', 'k sx', _FP, 'object types 6 and 11 only')
_zi('seg12.c', 'fn_12_1776', 'w w2', _FP, 'both branches set them for the second ship read')
_zi('seg12.c', 'fn_12_274a', 'n', _FP, 'detail_level 0-3')
_zi('seg12.c', 'fn_12_2b20', 'n', _FP, 'detail_level 0-3')
_zi('seg12.c', 'fn_12_67e8', 'dir', _FP, 'callers pass mode 2 or 5')
_zi('seg13.c', 'fn_13_1076', 'ex ey ek', _FP, 'object types 6 and 14 only')
_zi('seg13.c', 'fn_13_2206', 'bk', _FP, 'restored under the test that saved it')
_zi('seg13.c', 'fn_13_24aa', 's k', _FP, 'w is 0-2')
_zi('seg13.c', 'fn_13_5c22', 'bmi t u', _FP, 'types filtered by fn_03_0000; 12 returns early')
_zi('seg13.c', 'steer_toward_direction', 'd', _FP, 'modes 2-5 and 0x1e only')
_zi('seg13b.c', 'fn_13_6900', 'bi dist', _FP, 'read only when set')
_zi('seg13b.c', 'fn_13_8570', 'bestj', _FP, 'read only when set')
_zi('seg13b.c', 'fn_13_ae68', 'cls st', _FP, 'callers pass b 3, 4, 0x13-0x16')
_zi('seg14.c', 'fn_14_0000', 'c2a c32 n s1c', _FP, 'set and read under the same arg/g_9320 tests')
_zi('seg14.c', 'fn_14_3274', 'r', _FP, 'never -888 when left over from an earlier pass')
_zi('seg14.c', 'fn_14_421c', 'flag', _FP, 'the block that reads it unset does nothing')
_zi('seg15.c', 'fn_15_5e22', 'color', _FP, 'read only when set')
_zi('seg15b.c', 'fn_15_1a42', 'a step div', _FP, 'detail_level 0-3')
_zi('seg16.c', 'fn_16_0b4e', 'bk', _FP, 'g_9318 >= 1 and every map distance is below 20000')
_zi('seg16.c', 'fn_16_64fa', 'org', _FP, 'restored under the game_state test that saved it')
_zi('seg16.c', 'fn_16_3784', 'saved', _FP, 'restored under the test that saved it')
_zi('seg17.c', 'fn_17_1b3e', 'base frames limit spr', _FP, 'kinds 3, 7, 8 and 9 only')
_zi('seg17.c', 'fn_17_7c2a', 'fh', _FP, 'closed under the test that opened it')
_zi('seg17.c', 'fn_17_8270', 'fh', _FP, 'closed under the test that opened it')
_zi('seg17.c', 'fn_17_8910', 'count', _FP, 'read only when set')
_zi('seg17.c', 'pilot_panel_header', 'mood oldtc', _FP, 'mood is 0-2')
_zi('seg18.c', 'fn_18_0d94', 'color dist', _FP, 'a runs 0-3 from 0')
# 1994 reads stack garbage (reachable):
_zi('seg04.c', 'fn_04_5654', 'r', _REAL, 'compared with f_05f when not aligned')
_zi('seg04.c', 'fn_04_8d3a', 'found', _REAL, 'no racer qualifies')
_zi('seg06b.c', 'fn_06_62b6', 'y', _REAL, 'client height below 47')
_zi('seg06b.c', 'fn_06_99b6', 'rank', _REAL, 'value 114 or more has no rank band')
_zi('seg07.c', 'fn_07_2768', 'found', _REAL, 'g_92ec[1] == 0')
_zi('seg08b.c', 'fn_08_5df2', 'oidx', _REAL, 'damage from a type above g_9324: fn_04_7636 stores it')
_zi('seg08b.c', 'fn_08_6f3c', 'wrap', _REAL, 'never set; 1994 read 29ea\'s abs32 argument left in the slot by the world_to_screen loop before each call from 8:3688, nonzero unless the last point is on the view\'s centre row: 1')
_zi('seg09b.c', 'fn_09_2828', 'rank', _REAL, 'value 114 or more has no rank band')
_zi('seg10.c', 'fn_10_80a8', 'r', _REAL, 'after 20 calls (g_921e never goes down); 1994 read the DS play_sound (10:7453) saved in the slot just before at 11:79e3 (nonzero: the R key then ran the copy check); kept 0 so it does not')
_zi('seg11.c', 'fn_11_63b4', 'p s', _REAL, 'a == 1 sets the ship\'s f_2f from them')
_zi('seg13.c', 'fn_13_498e', 'bi', _REAL, 'no candidate found')
_zi('seg13b.c', 'fn_13_a6bc', 'k', _REAL, 'no candidate found')
_zi('seg13b.c', 'fn_13_ae68', 'lvl', _REAL, 'b 0x13 when the player is in class 7')
_zi('seg13b.c', 'report_crime', 'msg', _REAL, 'crime types 0 and 7 (the cheat rand() % 10)')
_zi('seg14.c', 'fn_14_0000', 't2', _REAL, 'arg >= 0 not the player\'s class: passed to fn_14_0dd6')
_zi('seg14.c', 'fn_14_2300', 'u10', _REAL, 'never set: g_95b6 == 4 && u10 < 2 adds 300')
_zi('seg15.c', 'fn_15_5d14', 'result', _REAL, 'demogame.sav read fails')
_zi('seg15.c', 'fn_15_5e22', 'n', _REAL, 'BitBlt source column when g_95cc == 2')
_zi('seg15b.c', 'fn_15_2a08', 'off', _REAL, 'cached bitmap (g_92b0[0] set) with be: PatBlt width')
_zi('seg16.c', 'fn_16_0cfe', 's', _REAL, '"WELL DONE" ends with "." or "!"')
_zi('seg16.c', 'fn_16_6afe', 'r', _REAL, 'money 0 selects the message')
_zi('seg17.c', 'fn_17_0600', 'x y', _REAL, 'sound pan of an unplaced source')
_zi('seg17.c', 'fn_17_76e4', 'j', _REAL, 'race text: g_4ed4[j] for g_4ed4[0]')
_zi('seg17.c', 'fn_17_7c2a', 'oldtext', _REAL, 'restored text colour was never saved')
_zi('seg17.c', 'help_search_dlg_proc', 'idx', _REAL, 'never set')
_zi('seg18.c', 'fn_18_5350', 'sx sy', _REAL, 'y == -1 encoding')
ZERO_VALUE = {('seg02.c', 'WinMain', 's'): '{0}', ('seg07.c', 'fn_07_5090', 'd'): '{0}',
              ('seg08b.c', 'fn_08_6f3c', 'wrap'): '1',
              ('seg04.c', 'fn_04_8d3a', 'found'): '-1'}


def _named(table):
    """Key the table by the name the code has when tidied (port_merge's
    apply_names runs first): fn_SS_OOOO becomes its confirmed name, so
    entries survive a naming pass."""
    import port_merge as pm
    return {(f, pm.confirmed_name(fn) or fn, n): v for (f, fn, n), v in table.items()}


ZERO_INIT = _named(ZERO_INIT)
ZERO_VALUE = _named(ZERO_VALUE)


class Tidy(pi.Pass):

    def ctype(self, node):
        if isinstance(node, c_ast.IdentifierType) and \
                [x for x in node.names if x not in ('const', 'volatile')] == ['char']:
            return CHAR
        return super().ctype(node)

    def macro_value(self, name, text):
        # globals are views of the DGROUP image: their type is needed to
        # tell a char subscript (the int16 pass leaves them untyped)
        m = re.match(r'DGROUP_AT\((.*), 0x[0-9a-f]+\)', text or '')
        if m:
            key = ('global', name)
            if key not in self.macro_cache:
                self.macro_cache[key] = self.of_type(self.deref(self.parse_type(m.group(1))))
            return self.macro_cache[key]
        return super().macro_value(name, text)

    def render(self):
        # the typing above was for the char subscripts only: no int16 casts
        self.edits = []
        self.counts = Counter()
        for fd in self.funcdefs:
            self.tidy(fd)
        for m in pi.COMMENT.finditer(self.text):
            if m.group(1) and m.group(1).startswith('/*'):
                for k in re.finditer(r'/\*', m.group(1)[2:]):
                    self.edits.append((m.start(1) + 2 + k.start(), 0, -2, '/ *'))
                    self.counts['"/*" inside a comment: "/ *"'] += 1
        return super().render()

    # --- text helpers ---------------------------------------------------

    def off(self, coord):
        return self.line_start[coord.line - 1] + coord.column - 1

    def line_of(self, pos):
        a = self.text.rfind('\n', 0, pos) + 1
        b = self.text.find('\n', pos) + 1
        return a, b

    def stmt_end(self, i):
        """Token index of the ';' ending the declaration or statement
        that contains token i."""
        while self.toks[i][1] != ';':
            if self.toks[i][1] in '([{' and self.toks[i][0] == 'op':
                i = self.match[i]
            i += 1
        return i

    def delete_line(self, a, b, what):
        self.edits.append((a, 0, -(b - a), ''))
        self.counts[what] += 1

    def lone(self, s, e):
        """Text offsets of the lines of tokens s..e if nothing else is on
        them (comments aside), else None."""
        a, _ = self.line_of(self.toks[s][2])
        _, b = self.line_of(self.toks[e][3] - 1)
        rest = pi.strip_pp(self.text[a:self.toks[s][2]] + self.text[self.toks[e][3]:b])
        return (a, b) if not rest.strip() else None

    # --- per function ---------------------------------------------------

    def tidy(self, fd):
        nodes = list(walk(fd.body, fd))
        parent = {id(n): p for n, p in nodes}
        self.voids = {}         # id(Compound) -> (Compound, [name])
        refs = {}               # id(Decl) -> uses (IDs that name it)
        gotos = set()
        decls = []
        params = [p for p in (fd.decl.type.args.params if fd.decl.type.args else [])
                  if isinstance(p, c_ast.Decl) and p.name]
        self.resolve(fd.body, fd, [{p.name: p for p in params}], refs)
        for n, p in nodes:
            if isinstance(n, c_ast.Goto):
                gotos.add(n.name)
            elif isinstance(n, c_ast.Decl) and n.name and not isinstance(n.type, c_ast.FuncDecl) \
                    and isinstance(p, c_ast.Compound):
                decls.append((n, p))
        # locals
        stmts = {}              # declaration statement -> its declarators
        drop = set()
        for d, blk in decls:
            stmts.setdefault(self.decl_stmt(d), []).append(d)
        for d, blk in decls:
            if 'static' in d.storage or 'extern' in d.storage:
                continue
            if d.init is not None and has_effect(d.init):
                continue
            uses = refs.get(id(d), [])
            if not uses:
                drop.add(id(d))
                self.counts['unused local dropped'] += 1
                continue
            stores = [self.store_of(u, parent) for u in uses]
            if all(stores) and all(self.stmt_pos(x, parent) for x in stores):
                # (a store whose value is used reads as a use)
                if all(self.removable(x, parent) for x in stores):
                    for x in stores:
                        self.drop_store(x, parent)
                    drop.add(id(d))
                    self.counts['local set, never read: stores dropped'] += 1
                else:
                    self.voids.setdefault(id(blk), (blk, []))[1].append(d.name)
                    self.counts['local set, never read: (void)'] += 1
        redone = set()
        for (s, e), ds in stmts.items():
            if any(id(d) in drop for d in ds):
                self.drop_decls(s, e, ds, drop)
                redone.update(id(d) for d in ds)
        for d, blk in decls:
            # (a declaration rewritten above gets it on the next pass)
            if d.init is None and id(d) not in redone and not d.storage and \
                    ((self.fn, fd.decl.name, d.name) in ZERO_INIT or self.palette(d)):
                _, y = self.declarator(d)
                v = ZERO_VALUE.get((self.fn, fd.decl.name, d.name), '0')
                if isinstance(d.type, c_ast.ArrayDecl):
                    v = '{0}'
                self.edits.append((self.toks[y][3], 0, 0, ' = ' + v))
                self.counts['read before set: = 0'] += 1
        # parameters
        for p in params:
            if id(p) not in refs:
                self.voids.setdefault(id(fd.body), (fd.body, []))[1].append(p.name)
                self.counts['unused parameter: (void)'] += 1
        for blk, names in self.voids.values():
            self.add_voids(blk, names)
        # labels, subscripts, parentheses, empty bodies
        for n, p in nodes:
            if isinstance(n, c_ast.Label) and n.name not in gotos:
                self.drop_label(n)
            elif isinstance(n, c_ast.ArrayRef):
                x = self.info.get(id(n.subscript))
                if x is not None and x.ct is CHAR:
                    s, _ = self.span(n.subscript)
                    self.edits.append((self.toks[s][2], 50, 0, '(int)'))
                    self.counts['char subscript: (int)'] += 1
            elif isinstance(n, c_ast.FuncCall):
                self.call_pointers(n)
                self.packed_args(n)
                if isinstance(n.name, c_ast.Cast):
                    self.call_cast(n, p)
            elif isinstance(n, c_ast.Cast):
                self.fn_cast(n)
            elif isinstance(n, c_ast.Assignment):
                self.const_store(n)
            elif isinstance(n, c_ast.Compound):
                for i, it in enumerate(n.block_items or []):
                    if self.no_effect(it):
                        self.drop_stmt(it)
                    elif isinstance(it, c_ast.If) and i + 1 < len(n.block_items):
                        self.misleading(it, n.block_items[i + 1], n)
            if isinstance(n, c_ast.Switch) and isinstance(n.stmt, c_ast.Compound):
                self.fallthrough(n.stmt.block_items or [])
            if isinstance(n, c_ast.If) and n.iffalse is None and self.dangling(n.iftrue):
                self.brace(n)
            if isinstance(n, c_ast.BinaryOp) and n.op in CMP:
                self.sign_compare(n)
            if isinstance(n, c_ast.BinaryOp):
                for c in (n.left, n.right):
                    if isinstance(c, c_ast.BinaryOp) and needs_parens(n.op, c.op):
                        self.paren(c, 'parentheses: %s in %s' % (c.op, n.op))
            if isinstance(n, (c_ast.If, c_ast.While, c_ast.DoWhile, c_ast.For)):
                if isinstance(n.cond, c_ast.Assignment):
                    self.paren(n.cond, 'parentheses: assignment as condition')
                body = n.iftrue if isinstance(n, c_ast.If) else n.stmt
                if isinstance(body, c_ast.EmptyStatement) and not \
                        (isinstance(n, c_ast.If) and n.iffalse is not None):
                    i = self.tok_index(body.coord)
                    assert self.toks[i][1] == ';'
                    self.edits.append((self.toks[i][2], 0, -1, '{ }'))
                    self.counts['empty body: { }'] += 1

    @staticmethod
    def palette(d):
        t = d.type
        while isinstance(t, c_ast.ArrayDecl):
            t = t.type
        return isinstance(t, c_ast.TypeDecl) and isinstance(t.type, c_ast.IdentifierType) \
            and t.type.names == ['HPALETTE']

    def resolve(self, n, parent, scopes, refs):
        """Map each identifier of n to the local or parameter it names."""
        if isinstance(n, c_ast.ID):
            if not (isinstance(parent, c_ast.StructRef) and parent.field is n):
                for sc in reversed(scopes):
                    if n.name in sc:
                        refs.setdefault(id(sc[n.name]), []).append(n)
                        break
            return
        block = isinstance(n, (c_ast.Compound, c_ast.For))
        if block:
            scopes.append({})
        for _, c in n.children():
            self.resolve(c, n, scopes, refs)
        if isinstance(n, c_ast.Decl) and n.name and isinstance(parent, (c_ast.Compound, c_ast.DeclList)):
            scopes[-1][n.name] = n
        if block:
            scopes.pop()

    # --- types ----------------------------------------------------------

    def load_headers(self):
        super().load_headers()
        from pycparser import c_generator
        self.gen = c_generator.CGenerator()
        self.protos = {}
        ast = self.parser.parse(self.headers, 'headers')
        for d in ast.ext:
            if isinstance(d, c_ast.Decl) and isinstance(d.type, c_ast.FuncDecl):
                self.protos[d.name] = d.type

    def type_text(self, t):
        return self.gen._generate_type(t, emit_declname=False)

    def call_pointers(self, n):
        """A record pointer of another view's type passed for a pointer
        parameter: cast to the parameter's type (the merged model has one
        type per parameter; the 1994 callers passed other views of the
        same bytes)."""
        if not isinstance(n.name, c_ast.ID) or n.name.name not in self.protos or not n.args:
            return
        params = [p for p in self.protos[n.name.name].args.params
                  if isinstance(p, (c_ast.Decl, c_ast.Typename))] if self.protos[n.name.name].args else []
        for a, p in zip(n.args.exprs, params):
            pt = self.ctype(p.type)
            x = self.info.get(id(a))
            if pt[0] != 'p' or x is None or x.ct[0] not in ('p', 'a'):
                continue
            want, have = pt[1], x.ct[1]
            if UNKNOWN_T in (want, have) or want == ('v',) or have == ('v',) or want == have \
                    or want[0] == 'f' or have[0] == 'f':
                continue
            text = self.type_text(p.type)
            if isinstance(a, c_ast.Cast):
                s, _ = self.span(a)
                i = s if self.toks[s][1] == '(' and self.match[s] < self.span(a.expr)[0] else None
                if i is not None:
                    self.edits.append((self.toks[i][3], 0, -(self.toks[self.match[i]][2] - self.toks[i][3]), text))
                    self.counts['pointer argument: cast to the parameter type'] += 1
                    continue
            s, _ = self.span(a)
            self.edits.append((self.toks[s][2], 60, 0, '(%s)' % text))
            self.counts['pointer argument: cast to the parameter type'] += 1

    # alignment of the types the API and game functions take by pointer
    ALIGN2 = {'RECT', 'POINT', 'int16_t', 'uint16_t'}

    def packed_args(self, n):
        """`&g` or `&g[i]` of a DGROUP global, whose view type is the
        packed T_u, passed for a T * parameter: cast to T * (clang
        -Walign-mismatch).  The global is at an even offset of dgroup,
        which is 16-byte aligned (src/win/dgroup.c), so the pointer is."""
        if not isinstance(n.name, c_ast.ID) or n.name.name not in self.protos or not n.args \
                or not self.protos[n.name.name].args:
            return
        params = [p for p in self.protos[n.name.name].args.params
                  if isinstance(p, (c_ast.Decl, c_ast.Typename))]
        for a, p in zip(n.args.exprs, params):
            if not (isinstance(a, c_ast.UnaryOp) and a.op == '&'):
                continue
            e = a.expr
            arr = isinstance(e, c_ast.ArrayRef)
            if arr:
                e = e.name
            if not isinstance(e, c_ast.ID):
                continue
            v = VIEWS.get(e.name)
            if v is None or not v[0].endswith('_u') or v[1] != arr or v[2] % 2 \
                    or v[0][:-2] not in self.ALIGN2:
                continue
            text = self.type_text(p.type)
            if text.replace(' ', '') != v[0][:-2] + '*':
                continue
            s, _ = self.span(a)
            self.edits.append((self.toks[s][2], 60, 0, '(%s)' % text))
            self.counts['packed global by pointer: cast to the parameter type'] += 1

    def call_cast(self, n, parent):
        """A call through a cast to a function type that differs from the
        callee's only in integer parameter types (converted the same way
        by a direct call) or in a result that is not used: the cast is
        dropped (a call through an incompatible type is undefined)."""
        c = n.name
        t = self.ctype(c.to_type)
        x = self.info.get(id(c.expr))
        if t[0] != 'p' or t[1][0] != 'f' or x is None:
            return
        f = x.ct[1] if x.ct[0] == 'p' else x.ct
        to = t[1]
        if f[0] != 'f' or f[2] is None or to[2] is None or len(f[2]) != len(to[2]) or f[3] or to[3]:
            return
        for a, b in zip(f[2], to[2]):
            if a != b and not (a[0] == 'i' and b[0] == 'i'):
                return
        if f[1] != to[1] and not (to[1] == ('v',) and self.stmt_pos(n, {id(n): parent})):
            return
        s, e = self.span(c)
        es, ee = self.span(c.expr)
        self.edits.append((self.toks[s][2], 0, -(self.toks[e][3] - self.toks[s][2]),
                           self.text[self.toks[es][2]:self.toks[ee][3]]))
        self.counts['call through a cast to a compatible type: cast dropped'] += 1

    def fn_cast(self, n):
        """GetProcAddress's FARPROC cast to the procedure's type goes
        through void (*)(void), the type GCC lets match any function."""
        t = self.ctype(n.to_type)
        e = n.expr
        if t[0] == 'p' and t[1][0] == 'f' and t[1] != ('f', ('v',), [], False) and \
                isinstance(e, c_ast.FuncCall) and \
                isinstance(e.name, c_ast.ID) and e.name.name == 'GetProcAddress':
            s, _ = self.span(e)
            self.edits.append((self.toks[s][2], 0, 0, '(void (*)(void))'))
            self.counts['GetProcAddress: via void (*)(void)'] += 1

    def const_store(self, n):
        """A constant stored to a signed lvalue it does not fit natively
        (0xfe to a char): the conversion made explicit, same value."""
        if n.op != '=' or not isinstance(n.rvalue, c_ast.Constant) or n.rvalue.type == 'string':
            return
        x = self.info.get(id(n.lvalue))
        if x is None or x.ct[0] != 'i':
            return
        try:
            v = int(n.rvalue.value.rstrip('uUlL'), 0)
        except ValueError:
            return
        bits, sgn = x.ct[1]
        if sgn and v >= 1 << (bits - 1) and v < 1 << bits:
            s, _ = self.span(n.rvalue)
            self.edits.append((self.toks[s][2], 0, 0, '(%s)' % pi.CNAME[x.ct[1]]))
            self.counts['constant stored to a signed lvalue: cast'] += 1

    def sign_compare(self, n):
        """Signed compared with a native unsigned 32-bit value: the 1994
        comparison was unsigned as well (int and long convert to unsigned
        long); the conversion is made explicit."""
        a, b = self.info.get(id(n.left)), self.info.get(id(n.right))
        if a is None or b is None or a.t is None or b.t is None:
            return

        def uns(x):
            return x.t[0] == 32 and not x.ns

        def sig(x):
            return (x.t[0] < 32 or x.ns) and not (x.const and x.lo >= 0)
        for u, o, on in ((a, b, n.right), (b, a, n.left)):
            if uns(u) and sig(o):
                s, e = self.span(on)
                if isinstance(on, (c_ast.BinaryOp, c_ast.TernaryOp, c_ast.Assignment)) and \
                        (s, e) == self._span(on):
                    self.edits.append((self.toks[s][2], 70, 0, '(uint32_t)('))
                    self.edits.append((self.toks[e][3], -70, 0, ')'))
                else:
                    self.edits.append((self.toks[s][2], 70, 0, '(uint32_t)'))
                self.counts['signed compared with unsigned long: (uint32_t)'] += 1
                return

    # --- statements -----------------------------------------------------

    def no_effect(self, it):
        """An expression statement that computes nothing (a dead load)."""
        return isinstance(it, (c_ast.ArrayRef, c_ast.StructRef, c_ast.ID, c_ast.Constant)) \
            and not has_effect(it)

    def drop_stmt(self, it):
        s, e = self._span(it)
        if self.toks[e + 1][1] != ';':
            return
        ln = self.lone(s, e + 1) or (self.toks[s][2], self.toks[e + 1][3])
        self.delete_line(ln[0], ln[1], 'statement without effect dropped')

    def last_tok(self, n):
        """Token index of the last token of statement n."""
        if isinstance(n, c_ast.If):
            return self.last_tok(n.iffalse or n.iftrue)
        if isinstance(n, (c_ast.For, c_ast.While, c_ast.Label)):
            return self.last_tok(n.stmt)
        if isinstance(n, c_ast.Compound):
            i = self.tok_index(n.coord)
            while self.toks[i][1] != '{':
                i -= 1
            return self.match[i]
        if isinstance(n, (c_ast.Return, c_ast.Break, c_ast.Continue, c_ast.Goto)):
            return self.stmt_end(self.tok_index(n.coord))
        _, e = self._span(n)
        return e + 1

    def ends(self, n):
        """Statement n never completes normally."""
        if isinstance(n, (c_ast.Break, c_ast.Return, c_ast.Goto, c_ast.Continue)):
            return True
        if isinstance(n, c_ast.If):
            return n.iffalse is not None and self.ends(n.iftrue) and self.ends(n.iffalse)
        if isinstance(n, c_ast.Compound):
            return bool(n.block_items) and self.ends(n.block_items[-1])
        if isinstance(n, c_ast.FuncCall):
            return isinstance(n.name, c_ast.ID) and n.name.name in ('exit', 'abort')
        return False

    def fallthrough(self, items):
        """A case whose statements run on into the next label (GCC's
        -Wimplicit-fallthrough): marked with the comment GCC and clang
        accept."""
        for a, b in zip(items, items[1:]):
            if not isinstance(a, (c_ast.Case, c_ast.Default)) or not a.stmts or \
                    not isinstance(b, (c_ast.Case, c_ast.Default)) or self.ends(a.stmts[-1]):
                continue
            i = self.tok_index(b.coord)
            while self.toks[i][1] not in ('case', 'default'):
                i -= 1
            la, _ = self.line_of(self.toks[i][2])
            if re.search(r'fall ?through', self.text[self.line_of(la - 1)[0]:la], re.I):
                continue
            ref = a.stmts[-1]
            ra, _ = self.line_of(self.toks[self._stmt_first(ref)][2])
            ind = re.match(r'[ \t]*', self.text[ra:]).group()
            self.edits.append((la, 0, 0, '%s/* fall through */\n' % ind))
            self.counts['case falls through: comment'] += 1

    def dangling(self, n):
        """n (an if's body without braces) ends in an if with else."""
        while isinstance(n, (c_ast.For, c_ast.While)):
            n = n.stmt
        return isinstance(n, c_ast.If) and (n.iffalse is not None or self.dangling(n.iftrue))

    def brace(self, n):
        """Braces around an if's body that ends in if/else (GCC's
        -Wdangling-else): the else already belongs to the inner if."""
        _, ce = self.span(n.cond)
        e = self.last_tok(n.iftrue)
        a, _ = self.line_of(self.off(n.coord))
        ind = re.match(r'[ \t]*', self.text[a:]).group()
        self.edits.append((self.toks[ce + 1][3], 0, 0, ' {'))
        self.edits.append((self.toks[e][3], 0, 0, '\n%s}' % ind))
        self.counts['braces: body ending in if/else'] += 1

    def misleading(self, it, nxt, blk):
        """Statements after an unbraced if body, indented as if they were
        part of it (GCC's -Wmisleading-indentation): dedented to the if."""
        if it.iffalse is not None or isinstance(it.iftrue, c_ast.Compound):
            return
        ia = self.line_of(self.off(it.coord))[0]
        ind = len(re.match(r'[ \t]*', self.text[ia:]).group())
        na = self.line_of(self.toks[self._stmt_first(nxt)][2])[0]
        nind = len(re.match(r'[ \t]*', self.text[na:]).group())
        if nind <= ind:
            return
        i = self.tok_index(blk.coord)
        while self.toks[i][1] != '{':
            i -= 1
        end = self.line_of(self.toks[self.match[i]][2])[0]
        pos = na
        while pos < end:
            if self.text[pos:pos + nind].strip() == '':
                self.edits.append((pos, 0, -(nind - ind), ''))
            pos = self.text.find('\n', pos) + 1
        self.counts['dedented: misleading indentation'] += 1

    def _stmt_first(self, n):
        if isinstance(n, c_ast.Node) and not isinstance(n, (
                c_ast.If, c_ast.For, c_ast.While, c_ast.Return, c_ast.Compound, c_ast.Label,
                c_ast.Switch, c_ast.DoWhile, c_ast.Break, c_ast.Continue, c_ast.Goto,
                c_ast.EmptyStatement, c_ast.Decl)):
            return self._span(n)[0]
        return self.tok_index(n.coord)

    def paren(self, n, what):
        s, e = self.span(n)
        if (s, e) != self._span(n):
            return
        d = self.depth.get(id(n), 0)
        self.edits.append((self.toks[s][2], 10 + d, 0, '('))
        self.edits.append((self.toks[e][3], -10 - d, 0, ')'))
        self.counts[what] += 1

    # --- declarations ---------------------------------------------------

    def decl_stmt(self, d):
        """(first, last) token of the declaration statement of d."""
        i = self.tok_index(d.coord)
        e = self.stmt_end(i)
        s = i
        while s > 0 and self.toks[s - 1][1] not in (';', '{', '}'):
            s -= 1
        return s, e

    def declarator(self, d):
        """(first, last) token of d's declarator, initialiser included."""
        i = self.tok_index(d.coord)
        s = i
        while self.toks[s - 1][1] == '*':
            s -= 1
        e = i + 1
        while self.toks[e][1] not in (',', ';'):
            if self.toks[e][1] in '([{' and self.toks[e][0] == 'op':
                e = self.match[e]
            e += 1
        return s, e - 1

    def drop_decls(self, s, e, ds, drop):
        keep = [d for d in ds if id(d) not in drop]
        if not keep:
            ln = self.lone(s, e)
            if ln is not None:
                self.edits.append((ln[0], 0, -(ln[1] - ln[0]), ''))
            else:
                self.edits.append((self.toks[s][2], 0, -(self.toks[e][3] - self.toks[s][2]), ''))
            return
        a = self.toks[self.declarator(ds[0])[0]][2]
        parts = []
        for d in keep:
            x, y = self.declarator(d)
            parts.append(self.text[self.toks[x][2]:self.toks[y][3]])
        self.edits.append((a, 0, -(self.toks[e][2] - a), ', '.join(parts)))

    def paren_comma(self, s, e):
        """The commas of tokens s..e are all inside brackets."""
        i = s
        while i <= e:
            t = self.toks[i]
            if t[1] in '([{' and t[0] == 'op':
                i = self.match[i]
            elif t[1] == ',':
                return False
            i += 1
        return True

    def add_voids(self, blk, names):
        items = blk.block_items or []
        last = None
        for it in items:
            if not isinstance(it, c_ast.Decl):
                break
            last = it
        if last is not None:
            e = self.stmt_end(self.tok_index(last.coord))
            pos = self.line_of(self.toks[e][2])[1]
        else:
            i = self.tok_index(blk.coord)
            while self.toks[i][1] != '{':
                i -= 1
            pos = self.line_of(self.toks[i][2])[1]
        # indentation of the block's statements
        ref = items[0] if items else None
        if ref is not None:
            a, _ = self.line_of(self.off(ref.coord))
            ind = re.match(r'\s*', self.text[a:]).group()
        else:
            ind = '    '
        self.edits.append((pos, 5, 0, ''.join('%s(void)%s;\n' % (ind, n) for n in names)))

    # --- stores ---------------------------------------------------------

    @staticmethod
    def store_of(u, parent):
        """The plain assignment whose target is the use u (or an element or
        field of it), if u is only stored to there."""
        n = u
        p = parent[id(n)]
        while isinstance(p, c_ast.ArrayRef) and p.name is n or \
                isinstance(p, c_ast.StructRef) and p.name is n and p.type == '.':
            n = p
            p = parent[id(n)]
        if isinstance(p, c_ast.Assignment) and p.lvalue is n and p.op == '=' and \
                not has_effect(n):
            return p
        return None

    @staticmethod
    def stmt_pos(n, parent):
        """n is a statement of its own (its value is not used)."""
        p = parent[id(n)]
        if isinstance(p, (c_ast.Compound, c_ast.Case, c_ast.Default)):
            return True
        return isinstance(p, (c_ast.If, c_ast.While, c_ast.DoWhile, c_ast.For, c_ast.Label)) and \
            n is not getattr(p, 'cond', None) and n is not getattr(p, 'init', None) and \
            n is not getattr(p, 'next', None)

    def removable(self, n, parent):
        p = parent[id(n)]
        r = n.rvalue
        while isinstance(r, c_ast.Cast):
            r = r.expr
        call = isinstance(r, (c_ast.FuncCall, c_ast.Assignment)) and has_effect(r)
        if isinstance(p, (c_ast.Compound, c_ast.Case, c_ast.Default)):
            return call or not has_effect(n.rvalue)     # a statement of a list
        if isinstance(p, (c_ast.If, c_ast.While, c_ast.DoWhile, c_ast.For, c_ast.Label)) and \
                n is not getattr(p, 'cond', None) and n is not getattr(p, 'init', None) and \
                n is not getattr(p, 'next', None):
            return call     # the only statement of a body: the call stays
        return False

    def drop_store(self, n, parent):
        s, e = self._span(n)
        assert self.toks[e + 1][1] == ';'
        r = None if isinstance(n, c_ast.UnaryOp) else n.rvalue
        if r is not None and has_effect(r):
            while isinstance(r, c_ast.Cast):
                r = r.expr
            rs, _ = self.span(r)
            self.edits.append((self.toks[s][2], 0, -(self.toks[rs][2] - self.toks[s][2]), ''))
            self.counts['store dropped, call kept'] += 1
            return
        ln = self.lone(s, e + 1)
        if ln is None:
            ln = self.toks[s][2], self.toks[e + 1][3]
        self.delete_line(ln[0], ln[1], 'store without effect dropped')

    def drop_label(self, n):
        i = self.tok_index(n.coord)
        while self.toks[i][1] != n.name:
            i += 1
        assert self.toks[i + 1][1] == ':'
        ln = self.lone(i, i + 1)
        if ln is not None and not isinstance(n.stmt, c_ast.EmptyStatement):
            self.delete_line(ln[0], ln[1], 'unused label dropped')
        else:
            self.edits.append((self.toks[i][2], 0, -(self.toks[i + 2][2] - self.toks[i][2]), ''))
            self.counts['unused label dropped'] += 1


_TIDY = None


def process(fn, text):
    """Returns (new text, Counter of edits by kind)."""
    global _TIDY
    if _TIDY is None:
        h, macros = pi.header_text()
        _TIDY = Tidy(h)
        _TIDY.macros = macros
        _TIDY.load_headers()
    p = _TIDY
    counts = Counter()
    for _ in range(4):      # a dropped store can leave another one unread
        saved = dict(p.globals)
        try:
            new = p.run(fn, text)
        finally:
            p.globals = saved
        counts.update(p.counts)
        if new == text:
            return new, counts
        if os.environ.get('TIDY_DEBUG'):
            print(fn, dict(p.counts))
        text = new
    raise ValueError('%s: no fixed point: %r' % (fn, dict(p.counts)))


def main(argv):
    files = argv or sorted(f for f in os.listdir(pi.GAME) if f.startswith('seg') and f.endswith('.c'))
    total = Counter()
    for fn in files:
        with open(os.path.join(pi.GAME, fn)) as f:
            text = f.read()
        new, counts = process(fn, text)
        total.update(counts)
    for k, v in sorted(total.items()):
        print('%6d  %s' % (v, k))
    print('%6d  total' % sum(total.values()))


if __name__ == '__main__':
    main(sys.argv[1:])

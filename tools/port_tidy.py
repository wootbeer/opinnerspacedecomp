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
        for (s, e), ds in stmts.items():
            if any(id(d) in drop for d in ds):
                self.drop_decls(s, e, ds, drop)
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

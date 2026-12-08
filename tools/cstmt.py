"""Split C source text into top-level statements (shared by tools/ac1_types.py and tools/xport.py).

statements(text) yields (kind, text) in order, where text is the exact source slice (comments in front
of a statement belong to it) and kind is one of:
  'pp'     a preprocessor line (with its continuations)
  'type'   typedef, or a struct/union/enum definition with no declarator after the closing brace
  'fndef'  a function definition (ends at its closing brace)
  'decl'   any other declaration (ends at ';')
  'asm'    a file-scope __asm__(...) statement
  'blank'  trailing whitespace/comments
"""
import re


def _strip(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    s = re.sub(r"//[^\n]*", " ", s)
    return s.strip()


def classify(stmt, ends_brace):
    core = _strip(stmt)
    if not core:
        return "blank"
    if core.startswith("#"):
        return "pp"
    if core.startswith("__asm__") or core.startswith("asm("):
        return "asm"
    if ends_brace:
        return "fndef"
    if re.match(r"typedef\b", core):
        return "type"
    m = re.match(r"(struct|union|enum)\b[^{;=(]*\{", core)
    if m:
        # the text after the matching closing brace: empty means a pure type definition
        depth = 0
        for i in range(core.index("{"), len(core)):
            if core[i] == "{":
                depth += 1
            elif core[i] == "}":
                depth -= 1
                if depth == 0:
                    rest = core[i + 1:].strip().rstrip(";").strip()
                    return "type" if not rest else "decl"
    if re.match(r"(struct|union|enum)\s+\w+\s*;$", core):
        return "type"
    return "decl"


def statements(text):
    out = []
    i, n = 0, len(text)
    start = 0
    depth = 0          # braces
    pdepth = 0         # parentheses
    saw_paren_before_brace = False
    line_start = True
    while i < n:
        c = text[i]
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            line_start = False
            continue
        if c == "#" and depth == 0 and pdepth == 0 and _strip(text[start:i]) == "":
            # preprocessor line, with backslash continuations
            j = i
            while True:
                k = text.find("\n", j)
                if k < 0:
                    k = n
                    break
                if text[k - 1] == "\\" or (text[k - 1] == "\r" and text[k - 2] == "\\"):
                    j = k + 1
                    continue
                break
            out.append(("pp", text[start:k + 1]))
            i = start = k + 1
            continue
        if c == "(":
            pdepth += 1
            if depth == 0:
                saw_paren_before_brace = True
        elif c == ")":
            pdepth -= 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and pdepth == 0:
                core = _strip(text[start:i + 1])
                pre = core[:core.find("{")] if "{" in core else core
                is_fn = ("(" in pre and not re.match(r"(typedef|struct|union|enum)\b", pre)
                         and "=" not in pre)
                if is_fn:
                    j = i + 1
                    out.append((classify(text[start:j], True), text[start:j]))
                    i = start = j
                    saw_paren_before_brace = False
                    continue
        elif c == ";" and depth == 0 and pdepth == 0:
            j = i + 1
            # keep a trailing comment on the same line with the statement
            m = re.match(r"[ \t]*(/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n?", text[j:])
            if m:
                j += m.end()
            out.append((classify(text[start:j], False), text[start:j]))
            i = start = j
            saw_paren_before_brace = False
            continue
        i += 1
    if text[start:].strip():
        out.append((classify(text[start:], False), text[start:]))
    return out


IDENT = re.compile(r"[A-Za-z_]\w*")
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if
inline int long register return short signed sizeof static struct switch typedef union unsigned void
volatile while __asm__ __attribute__ __inline__ __volatile__ asm""".split())


def declared_names(stmt):
    """Identifiers a 'decl' or 'fndef' statement declares (best effort: the declarators' names)."""
    core = _strip(stmt)
    if "{" in core:
        core = core[:core.index("{")]
    core = core.rstrip(";").strip()
    names = []
    # split declarators at top-level commas
    parts, depth, cur = [], 0, ""
    for ch in core:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    for k, p in enumerate(parts):
        p = p.split("=")[0]
        # the declarator's name: the first identifier after any '(' '*' in the declarator part,
        # i.e. the last identifier before the first '(' or '[' that is not a parameter list
        # function pointer declarator: (*name)(...) or (*name[N])(...), only when it is the declarator's first
        # '(' (a function whose parameter is a function pointer, f(void (*cb)(void)), declares f, not cb)
        fp = re.match(r"^[^(]*\(\s*\*+\s*(?:const\s+|volatile\s+)*([A-Za-z_]\w*)\s*[)\[]", p)
        if fp:
            names.append(fp.group(1))
            continue
        cut = len(p)
        for ch in "([":
            j = p.find(ch)
            if j >= 0:
                cut = min(cut, j)
        ids = [x for x in IDENT.findall(p[:cut]) if x not in KEYWORDS]
        if ids:
            names.append(ids[-1])
    return names

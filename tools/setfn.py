"""setfn.py UNIT FUNC BODYFILE: make BODYFILE (one definition, optional leading comment) the only
definition of FUNC in src/UNIT/UNIT.c, replacing whatever is there now: an INCLUDE_ASM line, one
definition, or a run of pasted variant definitions separated by //--- lines (with their comments).
"""
import re
import sys

from retryio import open  # noqa: A001

unit, func, bodyf = sys.argv[1:4]
body = open(bodyf, encoding='utf-8').read().split('//---\n')[0].strip()
# (a draft that is just FUNC's INCLUDE_ASM line puts the function back to asm)
if not re.search(r'\b%s\s*\(' % re.escape(func), body) and \
        not re.fullmatch(r'INCLUDE_ASM\("[^"]+",\s*%s\);' % re.escape(func), body):
    sys.exit('%s: no definition of %s in the draft (empty?); nothing installed' % (bodyf, func))
# a draft with unbalanced braces would make the next install of FUNC swallow the rest of the unit
code = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', ' ', body, flags=re.S)
if code.count('{') != code.count('}'):
    sys.exit('%s: unbalanced braces in the draft (%d "{", %d "}"); nothing installed'
             % (bodyf, code.count('{'), code.count('}')))
sub = unit  # MOA: every unit's source and asm are named after the unit (main too)
p = 'src/%s/%s.c' % (unit, sub)
s = open(p, encoding='utf-8').read()
stub = 'INCLUDE_ASM("asm/USA/%s/nonmatchings/%s", %s);' % (unit, sub, func)
if stub in s:
    s = s.replace(stub, body, 1)
else:
    defs = [m for m in re.finditer(r'^(?![ \t/*])[^\n;{}#()=]*\b%s\([^;{]*\)(?:\n[ \t]+[^;{}()\n]*;)*\s*\{'
                                   % re.escape(func), s, re.M)]
    if not defs:
        sys.exit('no definition or INCLUDE_ASM for %s' % func)
    start = defs[0].start()
    # take a comment block directly above the first definition along
    k = s.rfind('/*', 0, start)
    if k != -1 and s[k:start].rstrip().endswith('*/') and s[k:start].count('*/') == 1 and '}' not in s[k:start]:
        start = k
    # the end: the closing brace of the last definition, plus any //--- separators in between
    last = defs[-1]
    i = s.index('{', last.end() - 1)
    depth = 0
    for j in range(i, len(s)):
        if s[j] == '{':
            depth += 1
        elif s[j] == '}':
            depth -= 1
            if depth == 0:
                break
    end = j + 1
    s = s[:start] + body + s[end:]
s = re.sub(r'\n//---\n', '\n', s)
open(p, 'w', encoding='utf-8', newline='\n').write(s)
# A one-line declaration of FUNC in the unit's header (an AC1 port's guess at its type) takes the ANSI
# definition's signature, so the two cannot conflict. K&R definitions keep the header's prototype.
m = re.search(r'^(?![ \t/*#])([^\n;{}#=]*\b%s\([^;{]*\))\s*\{' % re.escape(func), body, re.M)
hp = 'include/%s.h' % unit
if m and '\n' not in m.group(1).strip():
    proto = re.sub(r'\s+', ' ', m.group(1)).strip() + ';'
    try:
        h = open(hp, encoding='utf-8').read()
        old = re.search(r'^[^\n;{}#]*\b%s\([^;{}\n]*\);[ \t]*$' % re.escape(func), h, re.M)
        h2 = h
        if old and old.group(0).strip() != proto:
            # a type the new signature names may be defined only further down the header (types are appended):
            # then the declaration moves to the end, before the include guard's #endif
            later = [t for t in re.findall(r'\b([A-Za-z_]\w*)\b', proto)
                     if re.search(r'\}\s*%s\s*;' % re.escape(t), h[old.end():])
                     and not re.search(r'\}\s*%s\s*;' % re.escape(t), h[:old.start()])]
            if later:
                k = h.rindex('#endif')
                h2 = h[:old.start()] + h[old.end() + 1:k].rstrip('\n') + '\n' + proto + '\n\n' + h[k:]
            else:
                h2 = h[:old.start()] + proto + h[old.end():]
        if h2 != h:
            open(hp, 'w', encoding='utf-8', newline='\n').write(h2)
            print('  %s: declaration now %s' % (hp, proto))
    except OSError:
        pass
print('set', func)

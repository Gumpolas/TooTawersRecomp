#!/usr/bin/env python3
"""upgrades.txt -> ../../src/heroes_upgrades_i18n.inc (the texts in Latin-1, as octal escapes; CRLF)."""
import os
D = os.path.dirname(os.path.abspath(__file__))
KEY = {   # what each key stands for: the game's string (hash) and its English text
    'shot1': (0xCB8F4087, 'Dunedain Bow'), 'shot2': (0x3A0786A5, 'Rohan Bow'), 'shot3': (0xCEDAD8B0, 'Gondor Bow'),
    'use': (0x406CD62A, 'Fire with the A button'),
    'text2': (0x4A59663E, 'Fired like the Dunedain Bow, the barbed arrows of the Rohirrim do serious damage.'),
    'text3': (0xDAE09290, 'The iron arrows of Gondor do terrible damage.  (Requires Rohan Bow)'),
    'fury': (0xDF332280, 'Ranger Fury'), 'rage': (0x7D213CCE, 'Wilderness Rage'), 'wrath': (0x78BAB3BC, 'Wrath of Numenor'),
    'force1': (0xB8AB07B9, 'Strength of the Stewards'), 'force2': (0x8B17B5C5, 'Strength of Isildur'),
    'force3': (0xA28B29AA, 'Strength of Elendil'), 'force4': (0x3B0A3720, 'Strength of the Argonath'),
    'master': (0x006BF315, 'Master Swordsman'), 'parry': (0x5660E3B0, 'Sword Parry'), 'bane': (0x3BE146BB, 'Bane of Saruman')}
ORDER = ['text2', 'text3', 'use'] + [k for k in KEY if k not in ('text2', 'text3', 'use')]   # (the sentences hold the names: first)
def c(s):
    if s == '-': return 'NULL'
    return '"' + ''.join(chr(b) if 32 <= b < 127 and b not in (34, 92) else '\\%03o' % b for b in s.encode('latin1')) + '"'
rows, fam = [], None
for ln in open(os.path.join(D, 'upgrades.txt'), encoding='utf-8'):
    ln = ln.rstrip('\n')
    if not ln or ln[0] == '#': continue
    if ln[0] == '[': fam = ln.strip('[]'); continue
    f = ln.split('|')
    assert len(f) == 6 and f[0] in KEY, ln
    assert len(f[1]) <= len(KEY[f[0]][1]), 'too long: ' + f[1]
    rows.append((fam, f[0], f[1:]))
fams = list(dict.fromkeys(r[0] for r in rows))
rows.sort(key=lambda r: (fams.index(r[0]), ORDER.index(r[1])))
o = ['/* made by tools/mode_i18n/gen_upgrades.py from upgrades.txt: do not edit */',
     'static const struct { const char *fam; uint32_t hash; const char *from, *t[5]; } s_up_fam[] = {   /* t: en es fr de it */']
o += ['    { "%s", 0x%08Xu, %s, { %s } },' % (a, KEY[k][0], c(KEY[k][1]), ', '.join(map(c, t))) for a, k, t in rows]
o += ['};', '']
open(os.path.join(D, '..', '..', 'src', 'heroes_upgrades_i18n.inc'), 'wb').write('\r\n'.join(o).encode('ascii'))
print(len(rows), 'texts,', len(fams), 'families')

"""List the unique English strings passed to tt_mode_text() (first argument) in the SV/CQ sources -> out/mode_texts_en.txt"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "..", "..", "src") + "/"
FILES = ["versus_conquest.inc", "versus_survival.inc", "versus_sv_bloque3.inc", "versus_g8.inc", "twotowers_manual.c", "options.c", "menus.c", "versus_end10.inc"]
lit = r'"((?:[^"\\]|\\.)*)"'
pat = re.compile(r'tt_mode_text\(\s*' + lit + r'\s*,\s*' + lit + r'\s*\)')
seen = {}
for f in FILES:
    d = open(SRC + f, "rb").read().decode("latin-1")
    for m in pat.finditer(d):
        seen.setdefault(m.group(1), m.group(2))
    total = d.count("tt_mode_text(")
    print(f, total, "calls")
out = open(os.path.join(HERE, "mode_texts_en.txt"), "w", encoding="latin-1", newline="\n")
for en, es in seen.items():
    out.write(en + "\t" + es + "\n")
print(len(seen), "unique; chars", sum(len(k) for k in seen))

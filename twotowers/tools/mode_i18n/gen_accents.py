"""accents.tsv (language, our plain word, the word with its accents; UTF-8) -> src/accents_i18n.h (Latin-1 escapes), for
tt_accents16 (lang.c). Within a language: by first letter, longest first, so a phrase goes before its first word."""
import os
HERE = os.path.dirname(os.path.abspath(__file__))
rows = [r.rstrip("\n").split("\t") for r in open(os.path.join(HERE, "accents.tsv"), encoding="utf-8") if r.strip()]
order = {l: i for i, l in enumerate(("es", "de", "it", "fr"))}
rows.sort(key=lambda r: (order[r[0]], r[1][0], -len(r[1]), r[1]))
with open(os.path.join(HERE, "..", "..", "src", "accents_i18n.h"), "w", encoding="ascii", newline="\n") as h:
    h.write("/* the accents of our own words (they are written plain in the source): by tools/mode_i18n/gen_accents.py from\n"
            " * accents.tsv. Latin-1; within a language by first letter, longest first */\n"
            "static const struct { char lang[3]; const char *from, *to; } tt_accents[] = {\n")
    for l, a, b in rows:
        assert a.isascii() and a == a.lower()
        e = "".join(c if ord(c) < 128 else '\\%03o' % ord(c) for c in b)
        h.write('    { "%s", "%s", "%s" },\n' % (l, a, e))
    h.write("};\n")
print(len(rows), "words")

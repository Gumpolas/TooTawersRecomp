"""Conquest bot summary per case: P1 hp series, P1 hits taken, hunters, walkers, FIN lines, end state.
python -I -B twotowers/tools/testing/cqsum.py out/PREFIX_case ... < /dev/null"""
import re, sys, os
for d in sys.argv[1:]:
    f = os.path.join(d, "log.txt")
    if not os.path.exists(f):
        print("==", d, "no log"); continue
    hp, hunters, walk, fin, last, crash, asc, hits = [], 0, 0, [], "", 0, [], 0
    for line in open(f, errors="replace"):
        if line.startswith("[CQ] t "):
            m = re.search(r"P1 hp (\d+)", line)
            if m: hp.append(m.group(1))
            last = line.strip()[:150]
        elif "[C7D] hunters" in line: hunters += 1
        elif "[FIN10H]" in line or "[FIN10K]" in line: walk += 1
        elif "[FIN10F]" in line or "[FIN10D] P1" in line or "[FIN10C]" in line:
            if len(fin) < 4: fin.append(line.strip()[:90])
        elif "[C7ASC]" in line and len(asc) < 4: asc.append(line.strip()[:110])
        elif "[C7KPROBE] hit" in line and "victim" in line:
            m = re.search(r"victim (\w+) attacker (\w+) player (\w+)", line)
            if m and m.group(1) == m.group(3): hits += 1
        if "exception" in line.lower() or "crash" in line.lower(): crash += 1
    drops = sum(1 for a, b in zip(hp, hp[1:]) if int(b) < int(a))
    print("== %s hunters %d walkers %d P1 hits %d hp drops %d crash %d" % (os.path.basename(d), hunters, walk, hits, drops, crash))
    for x in fin: print("  ", x)
    for x in asc: print("  ", x)
    print("   hp", " ".join(hp)[:200])
    print("   end", last)

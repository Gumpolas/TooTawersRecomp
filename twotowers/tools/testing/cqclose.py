"""Conquest pressure per case: share of hunter picks with the nearest under 6 u / 15 u, mean soldiers in combat, P1 hits.
python -I -B twotowers/tools/testing/cqclose.py out/DIR ... < /dev/null"""
import re, sys, os
for d in sys.argv[1:]:
    f = os.path.join(d, "log.txt")
    if not os.path.exists(f):
        print("==", d, "no log"); continue
    near, n6, n15, act, hits = 0, 0, 0, [], 0
    for line in open(f, errors="replace"):
        m = re.search(r"\[C7D\] hunters .* nearest ([\d.]+)", line)
        if m:
            near += 1; v = float(m.group(1)); n6 += v < 6; n15 += v < 15
        m = re.search(r"\[CQ49\] soldier_combat t \d+ active (\d+)", line)
        if m: act.append(int(m.group(1)))
        if "[C7KPROBE] hit" in line:
            m = re.search(r"victim (\w+) attacker (\w+) player (\w+)", line)
            if m and m.group(1) == m.group(3): hits += 1
    print("== %-14s picks %3d  <6u %3d%%  <15u %3d%%  combat %.2f  P1 hits %d" % (os.path.basename(d), near,
          100 * n6 // max(near, 1), 100 * n15 // max(near, 1), sum(act) / max(len(act), 1), hits))

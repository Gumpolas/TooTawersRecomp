"""Fun metrics (F0). Usage: python -I -B twotowers/tools/testing/fun_metrics.py LOG [LOG ...]."""

import argparse
import glob
import re
import sys
from collections import defaultdict
from pathlib import Path
from statistics import mean


M49 = re.compile(
    r"^\[M49\] t (\d+) d_near (-?[\d.]+) golpes_dados (\d+) "
    r"golpes_recibidos (\d+) muertes (\d+) quieto ([01]) quieto_inactivo [01]"
)
OWNER = re.compile(r"^\[(CQ41)\] point t \d+ point \S+ from (-?\d+) to (-?\d+)|"
                   r"^\[(CQ44)\] capture t \d+ point \S+ from (-?\d+) to (-?\d+)")
ROUND = re.compile(r"^\[SV46\] wave (\d+) need \d+ duration_ms (\d+) kills \d+ .*?complete ([01])")
REACHED = re.compile(r"^\[SURV\] (?:the end: )?wave (\d+)|^\[SV45\] admit .*?\bwave (\d+)")
LEVEL = re.compile(r"^\[GAME\] ClMissionLoader: Loading worlds[\\/]([^ .]+)\.bf[ai]\b")

P1_UP = (
    "[COOPDEATH] P1 up from", "[COOPDEATH] P1 respawned",
    "[COOPDEATH] P1 back at", "[COOPDEATH] P1 getting up", "[SV46] wave",
)

ADMISSIONS = ("[SV45] admit", "[SV26] admit")
REINFORCEMENTS = ("[CQ44] reinforcement", "[CQ41] reinforcement")
UNMEASURED = (
    "[C7W] wave", "[C7H3] spawn", "[CQ] ally reinforcement", "[CQ] reinforcement",
)
LABELS = {
    "streak": "Longest stretch without combat (s)",
    "combat": "Time in combat (%)",
    "distance": "Mean d_near (u)",
    "deaths": "P1 deaths/min",
    "down": "Seconds with P1 down",
    "raw_streak": "Longest stretch without combat (raw)",
    "sv_still": "M49 with an enemy standing still (%)",
    "cq_still": "CQ48 samples standing still (%)",
    "bad_spawn": "Spawns in view or under 15 u",
    "spawn_sample": "Spawns with d1 and screen",
    "hidden_spawn": "Spawns in frame but behind a wall (F4E)",
    "captures": "Captures",
    "changes": "Owner changes",
    "captures_10m": "Captures / 10 min observed",
    "changes_10m": "Owner changes / 10 min observed",
    "wave": "Wave reached",
    "admits": "Survival admissions",
    "early": "Mean length of waves 1-5 (s)",
    "late": "Mean length of waves 6-15 (s)",
    "onscreen": "Enemies on screen",
}


def field(parts, key):
    return parts[parts.index(key) + 1]


def average(values):
    return mean(values) if values else None


def percent(count, total):
    return 100 * count / total if total else None


def combat_metrics(samples, down_samples, down_starts):
    if not samples:
        return {}
    streak = longest = combat = deaths = comparable = 0
    raw_streak = raw_longest = raw_comparable = 0
    previous = None
    for index, (tick, _, dealt, taken, death_count, _) in enumerate(samples):
        reset = previous is None or tick < previous[0]
        if reset:
            # Primera muestra del tramo: no hay segundo comparable.
            raw_streak = streak = 0
            deaths += death_count
        else:
            raw_comparable += 1
            _, old_dealt, old_taken, old_deaths = previous
            deaths += death_count - old_deaths if death_count >= old_deaths else death_count
            hit = dealt > old_dealt or taken > old_taken
            raw_streak = 0 if hit else raw_streak + 1
            raw_longest = max(raw_longest, raw_streak)
            if index in down_samples or index in down_starts:
                streak = 0
            if index not in down_samples:
                comparable += 1
                combat += hit
                streak = 0 if hit else streak + 1
                longest = max(longest, streak)
        previous = tick, dealt, taken, death_count

    return {
        "streak": longest if comparable else None,
        "combat": percent(combat, comparable),
        "down": len(down_samples),
        "raw_streak": raw_longest if raw_comparable else None,
        "distance": average([row[1] for row in samples if row[1] != -1]),
        "deaths": deaths * 60 / len(samples),
    }


def spawn_metrics(records, hidden=()):
    measured = bad = behind = 0
    missing = defaultdict(int)
    for tag, parts in records:
        try:
            distance, screen = float(field(parts, "d1")), int(field(parts, "screen"))
        except (ValueError, IndexError):
            missing[tag] += 1
            continue
        measured += 1
        if screen == 1 and distance >= 15 and hidden:
            try:
                i = parts.index("at"); x, y = float(parts[i + 1]), float(parts[i + 2])
            except (ValueError, IndexError):
                x = y = 1e9
            if any(abs(x - hx) < 0.2 and abs(y - hy) < 0.2 for hx, hy in hidden):
                behind += 1
                continue
        bad += distance < 15 or screen == 1
    return measured, bad, missing, behind


def unique_admissions(records):
    # Each instrumented admission writes SV45 first and SV26 second.
    # Consecutive admission records with the same actor are one event.
    admissions = []
    for tag, parts in records:
        if admissions and admissions[-1][0] == ADMISSIONS[0] and tag == ADMISSIONS[1]:
            try:
                same_actor = field(admissions[-1][1], "e") == field(parts, "e")
            except (ValueError, IndexError):
                same_actor = False
            if same_actor:
                admissions[-1] = tag, parts
                continue
        admissions.append((tag, parts))
    return admissions


def analyze(path):
    samples, rounds, levels = [], [], []
    down_samples, down_starts = set(), set()
    p1_down = False
    last_actor, stationary, owners = {}, defaultdict(list), defaultdict(list)
    admissions, reinforcements, unmeasured = [], [], defaultdict(int)
    hidden = []
    wave = 0
    has_sv = has_cq = False
    with path.open(encoding="utf-8", errors="replace") as log:
        for line in log:
            if line.startswith("[COOPDEATH] P1 down"):
                p1_down = True
                down_starts.add(len(samples))
            elif line.startswith(P1_UP):
                p1_down = False
            has_sv |= line.startswith(("[SURV] a new game", "[SURV] wave ", "[SV45] admit ", "[SV26] admit ", "[SV46] wave "))
            has_cq |= line.startswith(("[CQ]", "[CQ41]", "[CQ44]", "[CQ48]", "[C7W]", "[C7H3]"))
            if match := M49.match(line):
                tick, distance, *counts = match.groups()
                sample = (int(tick), float(distance), *map(int, counts))
                if p1_down and samples:
                    _, _, old_dealt, old_taken, *_ = samples[-1]
                    if sample[2] > old_dealt or sample[3] > old_taken:
                        p1_down = False
                if p1_down:
                    down_samples.add(len(samples))
                samples.append(sample)
            elif line.startswith("[CQ48] actor t "):
                parts = line.split()
                try:
                    # Misma identidad y desplazamiento XY que pm_moves.py.
                    actor, pm = parts[7], field(parts, "pm")
                    index = parts.index("at")
                    x, y = float(parts[index + 1]), float(parts[index + 2])
                except (ValueError, IndexError):
                    continue
                if actor in last_actor:
                    px, py = last_actor[actor]
                    stationary[pm].append((x - px) ** 2 + (y - py) ** 2 < 1)
                last_actor[actor] = x, y
            elif match := OWNER.match(line):
                old_tag, old_from, old_to, new_tag, new_from, new_to = match.groups()
                before, after = int(old_from or new_from), int(old_to or new_to)
                if before != after:
                    owners[old_tag or new_tag].append(after)
            elif match := ROUND.match(line):
                number, duration, complete = map(int, match.groups())
                wave = max(wave, number)
                if complete:
                    rounds.append((number, duration / 1000))
            elif match := LEVEL.match(line):
                level = match[1].upper()
                if level not in levels:
                    levels.append(level)
            if line.startswith("[F4E] hidden site "):
                parts = line.split()
                try:
                    i = parts.index("at"); hidden.append((float(parts[i + 1]), float(parts[i + 2])))
                except (ValueError, IndexError):
                    pass
            if match := REACHED.match(line):
                wave = max(wave, int(match[1] or match[2]))
            for tag in ADMISSIONS:
                if line.startswith(tag + " "):
                    admissions.append((tag, line.split()))
            for tag in REINFORCEMENTS:
                if line.startswith(tag + " "):
                    reinforcements.append((tag, line.split()))
            for tag in UNMEASURED:
                if line.startswith(tag + " "):
                    unmeasured[tag] += 1

    metrics = combat_metrics(samples, down_samples, down_starts)
    if has_sv:
        metrics["sv_still"] = percent(sum(row[-1] for row in samples), len(samples))
        metrics["wave"] = wave or None
        metrics["early"] = average([s for n, s in rounds if 1 <= n <= 5])
        metrics["late"] = average([s for n, s in rounds if 6 <= n <= 15])
    if has_cq:
        flags = [flag for per_pm in stationary.values() for flag in per_pm]
        metrics["cq_still"] = percent(sum(flags), len(flags))
        changes = owners["CQ41"] or owners["CQ44"]
        metrics.update(captures=None, changes=None, captures_10m=None, changes_10m=None)
        if changes:
            metrics["captures"] = sum(owner != 0 for owner in changes)
            metrics["changes"] = len(changes)
            if samples:
                for key in ("captures", "changes"):
                    metrics[key + "_10m"] = metrics[key] * 600 / len(samples)
    appearances = unique_admissions(admissions) if has_sv else reinforcements
    measured, bad, missing_spawn, behind = spawn_metrics(appearances, hidden)
    metrics["hidden_spawn"] = behind if has_sv else None
    if has_sv:
        metrics["admits"] = len(appearances)
    metrics["bad_spawn"] = bad if measured else None
    metrics["spawn_sample"] = measured if measured else None
    metrics["onscreen"] = None
    missing_spawn.update(unmeasured)
    return metrics, len(samples), levels, rounds, stationary, missing_spawn, has_sv


def group_name(path, survival, levels):
    name = path.parent.name.lower()
    if name.startswith("f0_ah"):
        return "Conquest Amon Hen"
    if name.startswith("f0_mu"):
        return "Conquest Deeping Wall"
    arena = {"13AMON1": "Amon Hen", "14FANG2": "Fangorn", "18HOLE1": "Breached Wall", "17TOP1": "Deeping Wall"}
    return ("Survival" if survival else "Conquest") + " " + (
        arena.get(levels[0], levels[0]) if levels else "no level found"
    )


def display(value):
    if value is None:
        return "N/D"
    return str(value) if isinstance(value, int) else f"{value:.2f}"


def table(headers, rows):
    print("| " + " | ".join(headers) + " |")
    print("|" + "---|" * len(headers))
    for row in rows:
        print("| " + " | ".join(row) + " |")
    print()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", nargs="+")
    args = parser.parse_args()
    groups = defaultdict(list)
    pm_groups = defaultdict(lambda: defaultdict(list))
    keys = tuple(LABELS)
    for arg in args.logs:
        for path in map(Path, sorted(glob.glob(arg)) or [arg]):
            print(f"### {path.as_posix()}\n")
            try:
                metrics, samples, levels, rounds, stationary, missing_spawn, survival = analyze(path)
            except OSError as error:
                print(f"Log not readable ({error}).\n")
                continue
            group = group_name(path, survival, levels)
            groups[group].append(metrics)
            level_text = ", ".join(levels) or "N/D"
            print(f"{group} - level {level_text} - {samples} M49 samples.\n")
            if not samples:
                print("No [M49].\n")
            rows = [(LABELS[key], display(metrics.get(key))) for key in keys
                    if key in metrics or key in keys[:4]]
            for pm, flags in sorted(stationary.items()):
                value = percent(sum(flags), len(flags))
                pm_groups[group][pm].append(value)
                rows.append((f"Standing still, pm {pm} (%)", f"{display(value)} ({sum(flags)}/{len(flags)})"))
            for tag, count in missing_spawn.items():
                rows.append((f"`{tag}` without distance or visibility ({count})", "N/D"))
            for wave, duration in rounds:
                rows.append((f"Wave {wave} cleared (s)", display(duration)))
            table(("Metric", "Value"), rows)

    print("### Summary by group (minimum / mean)\n")
    summary = []
    for group, logs in groups.items():
        for key in keys:
            values = [log[key] for log in logs if log.get(key) is not None]
            if values or any(key in log for log in logs) or key in keys[:4]:
                summary.append((group, LABELS[key], display(min(values, default=None)),
                                display(average(values)), f"{len(values)}/{len(logs)}"))
        for pm, values in sorted(pm_groups[group].items()):
            summary.append((group, f"Standing still, pm {pm} (%)", display(min(values)),
                            display(average(values)), f"{len(values)}/{len(logs)}"))
    table(("Group", "Metric", "Minimum", "Mean", "Logs with data"), summary)
    print("In Survival, quieto=1 (still) means at least one enemy has stood still "
          "for over 5 s within 30 u. The percentage is over M49 lines.")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()





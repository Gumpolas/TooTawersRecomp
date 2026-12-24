"""(C2) smoke runs in parallel, unseen and unheard: python -I -B smoke_par.py EXE PREFIX NWORKERS case [case ...]
Each worker is its own folder SMOKE_RUNS\\wN (the log goes beside the exe): the big read-only folders of the isolated
copy SMOKE_GAME linked in (junctions), the small writable ones copied, its own ini (windowed 640x360, not full screen).
The game starts hidden (SW_HIDE), with the light settings (30 fps, scale 1) and without sound (output=0, RECOMP_AUDIO_OUT=0; C2 builds also skip the waveOut fallback).
Never your real install: SMOKE_GAME must be a copy. Cases: smoke_c2_cases.CASES (same env), out/<prefix>_<case>/."""
import hashlib
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from smoke_c2_cases import CASES  # noqa: E402

exe, prefix, nw = Path(sys.argv[1]), sys.argv[2], int(sys.argv[3])
cases = sys.argv[4:] or list(CASES)
# Paths (set them as environment variables, or leave the defaults):
#   SMOKE_GAME  a COPY of a working game folder (twotowers_recomp.ini, game_files/, saves/ ...). Never your real install.
#   SMOKE_RUNS  where the worker folders w1..wN are made (each gets links to SMOKE_GAME and its own ini)
#   SMOKE_OUT   where each case writes out/<prefix>_<case>/ (log.txt, stdout.txt, result.json, screenshots)
_ROOT = Path(__file__).resolve().parents[3]
SRC = Path(os.environ.get("SMOKE_GAME", str(_ROOT / "_bots" / "game")))
RUNS = Path(os.environ.get("SMOKE_RUNS", str(_ROOT / "_bots" / "runs")))
OUT = Path(os.environ.get("SMOKE_OUT", str(_ROOT / "_bots" / "out")))
LINK = ["game_files", "heroes", "lang", "prompts", "dxvk", "e3hud", "hudammo", "upgitems", "upgpics"]
COPY_DIRS = ["saves", "shadercache", "versus"]
COPY_FILES = ["SDL2.dll", "achievements.txt", "troll_records.txt", "troll_combate.csv"]
RUNEXE = "twotowers_recomp_par.exe"
INI = {"fps": "30", "fullscreen": "0", "fs_resolution": "", "window_size": "", "ultra_textures": "0", "wide_scenes": "0", "render_scale": "1", "anisotropic": "1", "antialiasing": "off", "sharpening": "0", "movie_fill": "0", "output": "0"}   # (C7T: SMOKE_INI="fps=165;language=es" changes them) (light settings so 3 games at once run well; no sound)


INI.update(dict(kv.split("=", 1) for kv in os.environ.get("SMOKE_INI", "").split(";") if "=" in kv))


def setup(w):
    d = RUNS / ("%s%d" % (os.environ.get("SMOKE_W", "w"), w))
    # (a new worker copies saves/, ~5 GB of partition images: 15 of them once filled the user's disk -- reuse w1..w5)
    RUNS.mkdir(parents=True, exist_ok=True)
    if not d.exists() and shutil.disk_usage(RUNS).free < 20 * 2**30:
        sys.exit("not making %s: under 20 GB free on the disk" % d)
    d.mkdir(parents=True, exist_ok=True)
    for n in LINK:
        if (SRC / n).exists() and not (d / n).exists():
            subprocess.run(["cmd", "/c", "mklink", "/J", str(d / n), str(SRC / n)], check=True, capture_output=True)
    for n in COPY_DIRS:
        if (SRC / n).exists() and not (d / n).exists():
            shutil.copytree(SRC / n, d / n)
    for n in COPY_FILES:
        if (SRC / n).exists() and not (d / n).exists():
            shutil.copy2(SRC / n, d / n)
    lines = (SRC / "twotowers_recomp.ini").read_text(encoding="utf-8", errors="replace").splitlines()
    out = []
    for l in lines:
        k = l.split("=", 1)[0].strip()
        out.append("%s=%s" % (k, INI[k]) if "=" in l and not l.lstrip().startswith(";") and k in INI else l)
    (d / "twotowers_recomp.ini").write_text("\n".join(out) + "\n", encoding="utf-8")
    shutil.copy2(exe, d / RUNEXE)
    return d


def user_game():
    o = subprocess.run(["tasklist", "/FO", "CSV", "/NH"], capture_output=True, text=True).stdout.lower()
    return [l.split(",")[0] for l in o.splitlines() if ("twotowers" in l or "two towers" in l) and RUNEXE not in l]


if user_game():
    print("the user's game is running, not starting:", user_game(), flush=True)
    sys.exit(1)
h0 = hashlib.sha256(exe.read_bytes()).hexdigest()
dirs = [setup(w) for w in range(1, nw + 1)]
SI = subprocess.STARTUPINFO()
SI.dwFlags |= subprocess.STARTF_USESHOWWINDOW
SI.wShowWindow = 0   # SW_HIDE, (no window to see at all)
queue, live = list(cases), {}
while queue or live:
    free = [d for d in dirs if d not in live]
    while queue and free:
        case, d = queue.pop(0), free.pop(0)
        env_add, secs = CASES[case]
        secs = min(secs, int(os.environ.get("SMOKE_SECS", secs)))   # (RESTO) cap the case length, e.g. for WALKDUMP
        out = OUT / ("%s_%s" % (prefix, case))
        out.mkdir(parents=True, exist_ok=True)
        env = {k: v for k, v in os.environ.items() if not k.startswith("TT_")}
        env.update(env_add)
        env.update(dict(kv.split("=", 1) for kv in os.environ.get("SMOKE_EXTRA", "").split(";") if "=" in kv))   # (C2j: SMOKE_EXTRA="TT_VS_HEROPCT=gimli=40,..." for every case)
        env["RECOMP_AUDIO_OUT"] = "0"
        env["TT_SHOTS"] = ",".join("%d:%s/f_%03d.bmp" % (s * 1000, out, s) for s in range(int(os.environ.get("SMOKE_SHOT0", "20")), secs, int(os.environ.get("SMOKE_SHOTSTEP", "30"))))   # (C7T: SMOKE_SHOT0 / SMOKE_SHOTSTEP)
        log = d / "twotowers_log.txt"
        if log.exists():
            log.unlink()
        f = (out / "stdout.txt").open("wb")
        p = subprocess.Popen([str(d / RUNEXE)], cwd=d, env=env, stdout=f, stderr=subprocess.STDOUT, startupinfo=SI,
                             creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
        live[d] = (case, p, time.monotonic(), secs, out, f, env)
    time.sleep(0.5)
    for d, (case, p, t, secs, out, f, env) in list(live.items()):
        if p.poll() is None and time.monotonic() - t < secs:
            continue
        natural = p.poll() is not None
        if not natural:
            p.terminate()
        try:
            p.wait(timeout=15)
        except subprocess.TimeoutExpired:   # (C5) the usual exe once hung on terminate and stopped the whole batch: force it
            subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)], capture_output=True)
            try:
                p.wait(timeout=30)
            except subprocess.TimeoutExpired:
                print(case, d.name, "would not close", flush=True)
        f.close()
        time.sleep(1)
        if (d / "twotowers_log.txt").exists():
            shutil.copy2(d / "twotowers_log.txt", out / "log.txt")
        res = {"case": case, "worker": d.name, "exe_sha256": h0, "natural_exit": natural, "code": p.returncode,
               "elapsed_s": round(time.monotonic() - t, 1), "env": {k: v for k, v in env.items() if k.startswith(("TT_", "RECOMP_"))}}
        (out / "result.json").write_text(json.dumps(res, indent=2), encoding="utf-8")
        print(case, d.name, "natural_exit" if natural else "timeout", p.returncode, flush=True)
        del live[d]
print("done")

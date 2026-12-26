"""(C2) the smoke cases, used by smoke_par.py (parallel, hidden)."""
import os as _o0
_GAME = _o0.environ.get("SMOKE_GAME", _o0.path.join(_o0.path.dirname(_o0.path.abspath(__file__)), "..", "..", "..", "_bots", "game")).replace("\\", "/")
_LAUNCH = _o0.environ.get("SMOKE_LAUNCHERS", "")   # optional: a folder of numbered .bat launchers (1_xxx.bat ...) to replay as cases pb1..pb9
VS = {"TT_COOP": "clone", "TT_VERSUS": "1", "TT_VS_MENUSTART": "1", "TT_VS_ARENADIR": _GAME + "/versus/arenas",
      "TT_VS_GOAL": "99", "TT_VS_CPUSEED": "1414", "TT_VS_ARENASEED": "1414", "TT_COOP_COMBOLOG": "1"}
HEROES = ["aragorn", "legolas", "gimli", "boromir", "aragorn", "legolas", "gimli", "boromir"]


def vs(level, arena, n, secs, heroes=None, **kw):
    e = dict(VS, TT_TWEAKS="SKIPMAINMENU=1;LEVEL=" + level, TT_VS_ARENA=str(arena), TT_VS_N=str(n))
    for i, h in enumerate((heroes or HEROES)[:max(n, 4)], 1):
        e["TT_VS_HERO%d" % i] = h
        e["TT_VS_CPU%d" % i] = "3"
    e.update(kw)
    return e, secs


CASES = {
    # Solo: no co-op at all (2.0.1's own single player must stay as it was)
    "solo": ({"TT_TWEAKS": "SKIPMAINMENU=1;HERO=aragorn;LEVEL=04BALIN1"}, 90),
    # 2.0.1's co-op campaign, four players (its slot engine, untouched by our modes)
    "coop4": ({"TT_TWEAKS": "SKIPMAINMENU=1;HERO=aragorn;LEVEL=04BALIN1", "TT_COOP": "clone", "TT_COOP_PLAYERS": "4"}, 90),
    "vs1v1": vs("13AMON1", 4, 2, 120),
    "vs2v2": vs("13AMON1", 4, 4, 120, TT_VS_TEAMS="1", TT_VS_TDM="1", TT_VS4LOG="1"),
    "vsffa4": vs("13AMON1", 4, 4, 120, TT_VS_FFA="1", TT_VS4LOG="1"),
    "vs4v4": vs("13AMON1", 4, 8, 120, TT_VS_TEAMS="1", TT_VS_TDM="1", TT_VS4LOG="1"),
    "surv": vs("13AMON1", 4, 2, 150, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1"),   # (Balin, level 3: no enemies without TT_VS_SVBALIN -- ours, experimental)
    "survbalin": vs("04BALIN1", 3, 2, 120, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1"),
    "conq": vs("17TOP1", 9, 2, 180, heroes=["aragorn", "saruman", "aragorn", "saruman"], TT_VS_CONQUEST="1", TT_VS_CQLOG="1",
               TT_VS_KEEPTYPES="2,3", TT_VS_ENEMYANY="1"),
}
# (balance) the same pair with the sides swapped: a side or slot bias shows as the winner following the side, not the hero
CASES["vs1v1sw"] = vs("13AMON1", 4, 2, 120, heroes=["legolas", "aragorn", "gimli", "boromir"])
CASES["vs1v1gg"] = vs("13AMON1", 4, 2, 120, heroes=["gimli", "legolas", "aragorn", "boromir"])
# (long) do rounds end and the next one start? 2.0.1's Versus health is 2000 a fighter: a round takes minutes
for _k in ("vs1v1", "vs2v2", "vsffa4", "vs4v4", "vs1v1sw", "vs1v1gg"):
    CASES[_k + "L"] = (dict(CASES[_k][0]), 330)
CASES["survL"] = (dict(CASES["surv"][0]), 300)
# (bow) why Legolas' presses loose no arrow: the arrow and CPU logs on
CASES["bowP2"] = vs("13AMON1", 4, 2, 100, TT_VS_ARROWLOG4="1", TT_VS_B5LOG="1", TT_COOP_STLOG="1")
CASES["bowP1"] = vs("13AMON1", 4, 2, 100, heroes=["legolas", "aragorn", "gimli", "boromir"], TT_VS_ARROWLOG4="1", TT_VS_B5LOG="1")
# (C2j) every fighter's blows measured ([VSDMG]): one against one, every fighter once (the odd one against Aragorn)
FIGHTERS = ["aragorn", "legolas", "gimli", "isildur", "boromir", "gandalf", "frodo", "lurtz", "elrond", "sauron", "uruk", "troll",
            "urukcap", "saruman", "elvenwarrior", "nazgul", "orc", "eomer", "ent", "urukhai", "urukarcher", "rohanwarrior", "rohanarcher"]
_f = FIGHTERS + ["aragorn"]
for _i in range(0, len(_f), 2):
    CASES["dm_%s_%s" % (_f[_i], _f[_i + 1])] = vs("13AMON1", 4, 2, 240, heroes=[_f[_i], _f[_i + 1], "gimli", "boromir"], TT_VS_DMGLOG="1")
# (C2j) the balance check: the classic three in every pairing, both sides
for _a, _b in (("aragorn", "legolas"), ("legolas", "aragorn"), ("gimli", "legolas"), ("legolas", "gimli"), ("aragorn", "gimli"), ("gimli", "aragorn")):
    CASES["bal_%s_%s" % (_a, _b)] = vs("13AMON1", 4, 2, 330, heroes=[_a, _b, "gimli", "boromir"], TT_VS_DMGLOG="1")
# (C2j) the table's check beyond the classic three: the strongest and the weakest against the middle
for _a, _b in (("isildur", "aragorn"), ("frodo", "boromir"), ("lurtz", "sauron"), ("gimli", "isildur")):
    CASES["bal_%s_%s" % (_a, _b)] = vs("13AMON1", 4, 2, 330, heroes=[_a, _b, "gimli", "boromir"], TT_VS_DMGLOG="1")
for _a, _b in (("sauron", "aragorn"), ("troll", "eomer"), ("gandalf", "saruman"), ("nazgul", "urukcap"), ("ent", "elrond")):
    CASES["bal_%s_%s" % (_a, _b)] = vs("13AMON1", 4, 2, 330, heroes=[_a, _b, "gimli", "boromir"], TT_VS_DMGLOG="1")
# (C2j) any pairing, either side: bal_<p1>_<p2>
for _a in FIGHTERS:
    for _b in FIGHTERS:
        if _a != _b and "bal_%s_%s" % (_a, _b) not in CASES:
            CASES["bal_%s_%s" % (_a, _b)] = vs("13AMON1", 4, 2, 330, heroes=[_a, _b, "gimli", "boromir"], TT_VS_DMGLOG="1")
# (2b) five to eight players: three against three, everyone against everyone with 6 and 8
CASES["vs3v3L"] = vs("13AMON1", 4, 6, 330, TT_VS_TEAMS="1", TT_VS_TDM="1", TT_VS4LOG="1")
CASES["vsffa6L"] = vs("13AMON1", 4, 6, 330, TT_VS_FFA="1", TT_VS4LOG="1")
CASES["vsffa8L"] = vs("13AMON1", 4, 8, 330, TT_VS_FFA="1", TT_VS4LOG="1")
# (C5h) Survival weaker in C? the same survL with our changes off, one at a time and all at once (C3b/C3c stay: hang and speed)
CASES["survL_o2j"] = (dict(CASES["survL"][0], TT_VS_OLDC2J="1"), 300)
CASES["survL_o2g"] = (dict(CASES["survL"][0], TT_VS_OLDC2G="1", TT_VS_OLDC2I="1"), 300)
CASES["survL_oall"] = (dict(CASES["survL"][0], TT_VS_OLDC2G="1", TT_VS_OLDC2H="1", TT_VS_OLDC2I="1", TT_VS_OLDC2J="1",
                            TT_VS_OLDC2K="1", TT_VS_OLDC2K4="1", TT_VS_OLDC5R="1"), 300)
CASES["survL2"] = (dict(CASES["survL"][0]), 300)
# (C5h) which C2j path weighs in Survival: every scaled hit logged ([VSDMG]), with the table and without
CASES["survL_dmg"] = (dict(CASES["survL"][0], TT_VS_DMGLOG="1"), 300)
CASES["survL_dmgo"] = (dict(CASES["survL"][0], TT_VS_DMGLOG="1", TT_VS_OLDC2J="1"), 300)
CASES["survL3"] = (dict(CASES["survL"][0]), 300)
CASES["survL4"] = (dict(CASES["survL"][0]), 300)
# (C6 bots, 2026-11-16) Conquest four at once, the same case
CASES["conq2"] = (dict(CASES["conq"][0]), CASES["conq"][1])
CASES["conq3"] = (dict(CASES["conq"][0]), CASES["conq"][1])
CASES["conq4"] = (dict(CASES["conq"][0]), CASES["conq"][1])

# (C7C0) Game level table: versus.c, lvl[14], indices 6 through 11.
for _level, _bfa in ((6, "16ROHAN2"), (7, "16ROHAN1"), (8, "16ROHAN3"),
                     (9, "17TOP1"), (10, "18HOLE1"), (11, "20YARD1")):
    CASES["cen%d" % _level] = (dict(CASES["conq"][0], TT_VS_CQCENSUS="1",
        TT_TWEAKS="SKIPMAINMENU=1;LEVEL=" + _bfa, TT_VS_ARENA=str(_level)), 180)

# (C7C1) Same Conquest case, only the requested probe and two models differ.
CASES["k7probe"] = (dict(CASES["conq"][0], TT_VS_C7KPROBE="1",
    TT_VS_HERO1="rohanwarrior", TT_VS_HERO2="aragorn"), 120)

# (C7C2) X threshold 6.0 with swap, and the same stimulus without swap.
CASES["k7probe2"] = (dict(CASES["k7probe"][0], TT_VS_C7KXDIST="6"), 120)
CASES["k7noswap"] = (dict(CASES["k7probe2"][0], TT_VS_C7KNOSWAP="1"), 120)

# (C7C3) Real promotion: forced at 40 s with a 30 s hero, and earned by merit.
CASES["asc_time"] = (dict(CASES["conq"][0], TT_VS_CQASCEND="1", TT_VS_HERO1="rohanwarrior",
    TT_VS_HERO2="aragorn", TT_VS_CQASCENDAT="40", TT_VS_CQHEROSECS="30"), 150)
CASES["asc_merit"] = (dict(CASES["conq"][0], TT_VS_CQASCEND="1", TT_VS_HERO1="rohanwarrior",
    TT_VS_HERO2="aragorn"), 300)
# (C7C3) The hero's death: promoted at 10 s, the existing respawn pilot downs the player at 30 s.
CASES["asc_death"] = (dict(CASES["asc_time"][0], TT_VS_CQASCENDAT="10", TT_VS_CQHEROSECS="90",
    TT_VS_CQRESPAWNPILOT="1"), 120)
CASES["asc_death2"] = (dict(CASES["asc_death"][0]), 120)
# (C7C3) Baseline for the respawn timing: the same pilot without the promotion.
CASES["pilot_base"] = (dict(CASES["conq"][0], TT_VS_HERO1="rohanwarrior", TT_VS_HERO2="aragorn",
    TT_VS_CQRESPAWNPILOT="1"), 120)
CASES["pilot_base2"] = (dict(CASES["pilot_base"][0]), 120)
# (C7C3c) The co-op campaign's respawn wait: player 1 put down 30 s after player 2 joins.
CASES["coopdown"] = (dict(CASES["coop4"][0], TT_COOP_P1DOWNAT="30000", TT_COOP_RESPAWN="5000"), 90)
CASES["coopdown2"] = (dict(CASES["coopdown"][0]), 90)

# (C7L1) Clean level: the placement records the Conquest level makes (census before cutting).
CASES["conqrec"] = (dict(CASES["asc_time"][0], TT_RECLOG="1", TT_VS_CQCENSUS="1"), 60)

# (C7C0) Auxiliary measurement includes slow graphics initialization.
CASES["cen7extra"] = (dict(CASES["cen7"][0]), 210)

# (C7T) The Rohan soldier's T-pose: player 1 left standing (no CPU) in Conquest, in plain Versus, and with the promotion on.
CASES["tpose_cq"] = (dict(CASES["conq"][0], TT_VS_HERO1="rohanwarrior", TT_VS_HERO2="aragorn", TT_VS_CPU1="0"), 60)
CASES["tpose_vs"] = (dict(CASES["tpose_cq"][0], TT_VS_CONQUEST="0"), 60)
CASES["tpose_asc"] = (dict(CASES["tpose_cq"][0], TT_VS_CQASCEND="1"), 60)
CASES["tpose_run"] = (dict(CASES["conq"][0], TT_VS_HERO1="rohanwarrior", TT_VS_HERO2="aragorn"), 45)
CASES["tpose_run2"] = (dict(CASES["tpose_run"][0]), 45)
CASES["tbtn"] = (dict(CASES["tpose_run"][0], TT_VS_C7TBTN="1"), 70)
CASES["tbtn_ar"] = (dict(CASES["tbtn"][0], TT_VS_HERO1="aragorn"), 70)
CASES["survXL"] = (dict(CASES["survL"][0]), 540)   # (F4I) 9 min: rounds 1-5 and the first boss
# (U203M) the new maps from the menu: Conquest on Amon Hen, Survival on Westfold
CASES["conqah"] = vs("13AMON1", 4, 2, 180, heroes=["aragorn", "saruman", "aragorn", "saruman"], TT_VS_CONQUEST="1", TT_VS_CQLOG="1")
CASES["survwf"] = vs("16ROHAN2", 7, 2, 180, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")
# (FIN) the launchers in SMOKE_LAUNCHERS as they are, P1 a CPU too, Spanish, cut texts logged: pb1..pb8
import os as _os, re as _re
_PB = _LAUNCH
for _f in (sorted(_os.listdir(_PB)) if _os.path.isdir(_PB) else []):
    if not _f.endswith(".bat") or not _f[0].isdigit():
        continue
    _e = {}
    for _l in open(_PB + "/" + _f, encoding="latin-1"):
        _m = _re.match(r'set "([^=]+)=(.*)"', _l.strip())
        if _m:
            _e[_m.group(1)] = _m.group(2).replace("%~dp0", _PB + "/")
    _e.update(TT_VS_CPU1="3", TT_LANG="es", TT_HUDFITLOG="1", TT_VS_SVLOG="1", TT_VS_CQLOG="1", TT_VS_CPUSEED="1414")
    CASES["pb" + _f[0]] = (_e, 240)
# (FIN10) Conquest as the menu starts it (FIN9): P1 the side's soldier, his twin the hero, promotion on; Rohan r*, Isengard i*
for _lv, _name in ((9, "17TOP1"), (10, "18HOLE1"), (11, "20YARD1"), (4, "13AMON1")):
    for _s, _h in (("r", ["rohanwarrior", "aragorn", "aragorn", "saruman"]), ("i", ["urukhai", "lurtz", "lurtz", "aragorn"])):
        _e, _t = vs(_name, _lv, 2, 300, heroes=_h, TT_VS_CONQUEST="1", TT_VS_CQLOG="1", TT_VS_CQASCEND="1",
                    TT_VS_ARENADIR=_GAME + "/versus/arenas", TT_LANG="es")
        CASES["cq" + _s + str(_lv)] = (_e, _t)
# (FIN10) which records each Conquest map has (TT_RECLOG): is there a Rohan army to fight an Isengard player 1?
for _k in ("cqi9", "cqi10", "cqi11", "cqi4"):
    _e, _t = CASES[_k]
    CASES["rec" + _k[3:]] = (dict(_e, TT_RECLOG="1"), 45)
# (FIN10) short, for the T-pose shots (SMOKE_SHOT0=2 SMOKE_SHOTSTEP=2)
for _k in ("cqr9", "cqi9", "cqr11", "cqi11"):
    CASES["tp" + _k[2:]] = (dict(CASES[_k][0]), 50)
# (CQ12) the brief of 2026-11-28: damage after an ascension and a restart, the Patio as Isengard with the damage log,
# Aragorn ascended on the Breached Wall
CASES["cqrst11"] = (dict(CASES["cqr11"][0], TT_VS_TESTRESTART="120000", TT_VS_CQASCENDAT="20", TT_VS_DMGLOG="1", TT_VS_CQCENSUS="1"), 330)
CASES["cqdmg11i"] = (dict(CASES["cqi11"][0], TT_VS_DMGLOG="1", TT_VS_CQCENSUS="1"), 300)
CASES["cqasc10"] = (dict(CASES["cqr10"][0], TT_VS_CQASCENDAT="20", TT_VS_DMGLOG="1", TT_VS_CQCENSUS="1"), 300)

# (CQX) Amon Hen's Conquest from scratch: Rohan (copies) vs Isengard, 10 a side; P1 rohanwarrior / P1 aragorn
CASES["cqx_rw"] = (dict(CASES["conq"][0], TT_VS_HERO1="rohanwarrior", TT_VS_HERO2="aragorn", TT_VS_CQSIZE="10"), 200)
CASES["cqx_ar"] = (dict(CASES["conq"][0], TT_VS_HERO1="aragorn", TT_VS_HERO2="legolas", TT_VS_CQSIZE="10"), 200)

# (C33) 2026-12-01: CQX33 brief -- Amon Hen Conquest 10/15 a side (P1 a bot), real deaths at low health in both modes
_C33 = dict(VS, TT_TWEAKS="SKIPMAINMENU=1;LEVEL=13AMON1", TT_VS_ARENA="4", TT_VS_N="2", TT_VS_ARENADIR=_GAME + "/no_arena",
            TT_GAMELOG="1", TT_VS_STATELOG="1", TT_COOPPROBE="1")
_C33CQ = dict(_C33, TT_VS_HERO1="rohanwarrior", TT_VS_CPU1="3", TT_VS_HERO2="aragorn", TT_VS_CPU2="3", TT_VS_HERO3="aragorn",
              TT_VS_CPU3="3", TT_VS_HERO4="saruman", TT_VS_CPU4="3", TT_VS_CONQUEST="1", TT_VS_CQLOG="1", TT_VS_KEEPTYPES="2,3",
              TT_VS_ENEMYANY="1", TT_VS_CQSIZE="10")
_C33SV = dict(_C33, TT_VS_HERO1="aragorn", TT_VS_CPU1="3", TT_VS_HERO2="legolas", TT_VS_CPU2="3", TT_VS_HERO3="gimli",
              TT_VS_CPU3="3", TT_VS_HERO4="boromir", TT_VS_CPU4="3", TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")
CASES["x10"] = (dict(_C33CQ), 150)
CASES["x15"] = (dict(_C33CQ, TT_VS_CQSIZE="15"), 150)
CASES["xdie"] = (dict(_C33CQ, TT_VS_HP="150"), 200)                                  # bot P1 dies for real
CASES["xdieh"] = (dict(_C33CQ, TT_VS_HP="150", TT_VS_CPU1="0"), 200)                 # human P1 (idle): the spawn screen
CASES["xsvsolo"] = (dict(_C33SV, TT_VS_SVSOLO="1", TT_VS_HP="250", TT_VS_CPU1="0", TT_VS_OLD44="0"), 200)
CASES["xsvsolob"] = (dict(_C33SV, TT_VS_SVSOLO="1", TT_VS_HP="250"), 200)            # bot P1, solo, real deaths
CASES["xsvduo"] = (dict(_C33SV, TT_VS_HP="250"), 200)                                # two bots: the last one down
CASES["xsv"] = (dict(_C33SV), 200)
# (C33B) respawn menus driven by TT_VS_TESTRESPAWN_BUTTONS (one press each 0.5 s from 0.9 s after the fall)
CASES["svbuy"] = (dict(CASES["xsvsolo"][0], TT_VS_SVSTARTPTS="2000", TT_VS_SVLIVES="4", TT_VS_TESTRESPAWN_BUTTONS="DX"), 240)   # armour x3, the 4th: unavailable
CASES["svpoor"] = (dict(CASES["xsvsolo"][0], TT_VS_SVSTARTPTS="0", TT_VS_TESTRESPAWN_BUTTONS="DXX"), 200)                     # not enough points, then continue
CASES["svhero"] = (dict(CASES["xsvsolo"][0], TT_VS_SVSTARTPTS="2000", TT_VS_SVLIVES="3", TT_VS_TESTRESPAWN_BUTTONS="DDDX"), 240) # hero 600, then back free
CASES["cqarch"] = (dict(CASES["xdieh"][0], TT_VS_TESTRESPAWN_BUTTONS="DX"), 200)                                              # archer: 40 arrows
CASES["cqhero"] = (dict(CASES["xdieh"][0], TT_VS_CQASCEND="1", TT_VS_CQASCENDAT="20", TT_VS_TESTRESPAWN_BUTTONS="DDRX"), 200)                     # hero for merit 5, point B/A
CASES["xkill"] = (dict(_C33CQ, TT_VS_CQFOEKILL="4", TT_VS_HP="2000"), 200)                      # (C34T) an enemy felled every 4 s: their respawns
CASES["q2c"] = (dict(_C33CQ, TT_VS_CPU1="0", TT_VS_HP="5000", TT_VS_CQFOEKILL="4", TT_VS_P1TELE="525,-208,-39.5,22000"), 180)   # (CQ2) idle P1 put on C (by the Isengard base): the foes respawns
CASES["q2b"] = (dict(_C33CQ, TT_VS_CPU1="0", TT_VS_HP="5000", TT_VS_CQFOEKILL="4", TT_VS_P1TELE="342,-102,-14.9,22000"), 180)  # (CQ2) idle P1 put on B
CASES["q2k"] = (dict(_C33CQ, TT_VS_HP="3000", TT_VS_CQFOEKILL="5"), 180)                       # (CQ2) bot P1, foes felled every 5 s
CASES["q2c0"] = (dict(CASES["q2c"][0], TT_VS_OLDCQ2R="1", TT_VS_OLDCQ2G="1"), 180)   # (CQ2) as q2c, the old spawns (the watch still on)
CASES["q2b0"] = (dict(CASES["q2b"][0], TT_VS_OLDCQ2R="1", TT_VS_OLDCQ2G="1"), 180)
CASES["xasc"] = (dict(_C33CQ, TT_VS_CQASCENDAT="30", TT_VS_CQASCEND="1", TT_VS_HP="2000"), 150)   # (C34A) merit 5 at 30 s: Aragorn at once
CASES["xkill15"] = (dict(_C33CQ, TT_VS_CQSIZE="15", TT_VS_CQFOEKILL="3", TT_VS_HP="2000"), 200)
# (RESTO WALKDUMP) the three maps the brief names by file, Survival so the dump runs once the arena is up
CASES["wdfang"] = vs("14FANG2", 5, 2, 150, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")
CASES["wdroh1"] = vs("16ROHAN1", 7, 2, 150, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")
CASES["wdroh2"] = vs("16ROHAN2", 6, 2, 150, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")
CASES["svfang"] = vs("14FANG2", 5, 2, 420, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1")   # (RESTO SVSEEDS) Fangorn long enough for phase 2
# (RESTO SVROHAN) Survival on the Westfold crossroads (level 7) for 10 min: the five zones
CASES["svroh"] = (dict(CASES["survwf"][0]), 600)
# (RESTO SVLADDER probe) Survival on the Deeping Wall (9) and the yard (11): do the siege ladders' scripts climb in Survival?
CASES["svl9"] = vs("17TOP1", 9, 2, 300, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1", TT_SPAWNLOG="1")
CASES["svl11"] = vs("20YARD1", 11, 2, 300, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1", TT_SPAWNLOG="1")
# (RESTO COOPHUD) split screen in Versus: 2 side by side, 2 stacked, 3 and 4 views; RECOMP_SPLITVP_LOG for the rectangles
CASES["spl2"] = vs("13AMON1", 4, 2, 90, TT_SPLIT="2", RECOMP_SPLITVP_LOG="1", TT_SPLIT_DBG="128", TT_HUDFITLOG="1")
CASES["spl2h"] = vs("13AMON1", 4, 2, 90, TT_SPLIT="2", TT_SPLIT_LAYOUT="1", RECOMP_SPLITVP_LOG="1", TT_HUDFITLOG="1")
CASES["spl3"] = vs("13AMON1", 4, 3, 90, TT_VS_FFA="1", TT_SPLIT="3", RECOMP_SPLITVP_LOG="1", TT_HUDFITLOG="1")
CASES["spl4"] = vs("13AMON1", 4, 4, 90, TT_VS_FFA="1", TT_SPLIT="4", RECOMP_SPLITVP_LOG="1", TT_HUDFITLOG="1")
# (CQCUSTOMCOMBOS) the NPC1 extras' composed attacks: two extras a duel, each one's [CQCUSTOMCOMBOS] lines and combos
CASES["ccA"] = vs("13AMON1", 4, 2, 120, heroes=["orcmelee", "scout", "gimli", "boromir"], TT_COOP_COMBOLOG="1")
CASES["ccB"] = vs("13AMON1", 4, 2, 120, heroes=["goblin", "elfarcher", "gimli", "boromir"], TT_COOP_COMBOLOG="1")
CASES["ccC"] = vs("13AMON1", 4, 2, 120, heroes=["goblinshield", "orcarcher", "gimli", "boromir"], TT_COOP_COMBOLOG="1")
CASES["q3p"] = (dict(_C33CQ, TT_VS_HP="3000", TT_VS_CQCLASS="2"), 150)                        # (CQ3) the pikeman class (Rohan soldier, lunges)
CASES["q3a"] = (dict(_C33CQ, TT_VS_HERO1="rohanarcher", TT_VS_HP="3000", TT_VS_CQCLASS="1"), 150)   # (CQ3) the archer class
CASES["q2v"] = (dict(_C33CQ, TT_VS_HERO1="urukhai", TT_VS_HERO2="lurtz", TT_VS_HERO3="lurtz", TT_VS_HERO4="aragorn", TT_VS_HP="3000", TT_VS_CQFOEKILL="5"), 180)   # (CQ2W) Amon Hen as Isengard
CASES["q2t"] = (dict(CASES["conq"][0], TT_VS_HP="3000", TT_VS_CQFOEKILL="5"), 180)   # (CQ2W) the Deep's Conquest
CASES["q3s"] = (dict(_C33CQ, TT_VS_HP="3000", TT_VS_CQCLASS="0"), 150)   # (CQ3T) the sword

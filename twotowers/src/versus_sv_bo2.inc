/* (SVBO2, 2026-12-19) Survival after the a10a playtest (prueba_a10, Amon Hen, solo, Aragorn):
 *   "past round 3 now, but about the 5th it sticks again; the boss is one more orc with more health: knocked down and the
 *    R2 thrust kills him as an easy orc; they appear in your face, stand there doing nothing, a moment later some react;
 *    they should come from far off, as the zombies of Black Ops 2, from where the player cannot see".
 * What the log showed (twotowers_log_prev.txt, wave 6 CAPITANES, boss GARRA NEGRA 81DA2080, 1536 health):
 *   - the boss never moved: sv_hunt leaves him out on purpose (he was sv42's, and sv42 is off unless TT_VS_SV41PLAY), so he had
 *     no wake input, no walk order, no attack edge, no blow -- only SVTAIL1's chase every 5 s, which a recycled orc on another
 *     pathmap ignored; SVTAIL1 brings him only past 40 u (he stood ~35 u off), the last resort waits 150 s (the player quit at 144);
 *   - the kill move (the thrust at a foe on the ground: hit message 0x103, kind +0x18 = 6, damage +0x14 = 1030) took the boss as
 *     any orc: no cap on the boss at all;
 *   - sv45_pick took the NEAREST valid site 30 u or more off: the admissions sat at 29-36 u, "in your face";
 *   - an orc admitted far off was alerted at once but sent walking only after 1.5-4 s of not advancing ("still passive").
 * So:
 *   1. BO2 sites: sv45_pick picks at random among the valid sites 40-85 u off he can reach (then 34-120, then the nearest, as
 *      before); the horde ring 42-102 u (was 45-125), 40 tries (was 24); the fallbacks no nearer than 32/28 u (were 28/24);
 *   2. an orc's first engage also sends him walking at once; an orc passive 3 times running (12 s), out of sight and more than
 *      20 u off, is brought to a nearer hidden site; a passive orc joins the hero's pathmap when its spot lies on it;
 *   3. the boss is hunted as every orc (wake, walk, attack edge, blows) besides SVTAIL1's chase; brought (out of sight) past 30 u
 *      for 6 s, or when not 3 u nearer in 10 s and more than 12 u off; the bring uses the nearest site (svbo2_near), not a far one;
 *   4. the boss takes at most 7 % of his health a blow (the kill move too): 15 blows at least;
 *   5. the last resort at 75 s (was 150).
 * TT_VS_OLDSVBO2=1: all of it off.  Log tag [SVBO2]. */
static int sv_f4h_reach(const float *p, int who);
static int svbo2_near;   /* 1 while the boss / a tail orc is brought: the nearest site, the old way */
static unsigned svbo2_turn, svbo2_caps, svbo2_rebring, svbo2_walks;
static int svbo2_on(void)
{
    static int v = -1;
    if (v < 0) v = !getenv("TT_VS_OLDSVBO2");
    return v && !sv_old24();
}
/* (1) among sv45_pick's valid sites: a random one 40-85 u off he can reach, then 34-120; -1: none (the nearest stays) */
static int svbo2_choose(const float (*q)[3], const float *d, int n, int who)
{
    static const float lo[3] = { 40.0f, 34.0f, 34.0f }, hi[3] = { 85.0f, 120.0f, 120.0f };
    int pass, k, m, pick;
    if (!svbo2_on() || svbo2_near || n <= 0) return -1;
    for (pass = 0; pass < 3; ++pass) {
        int ok[64];
        for (k = 0, m = 0; k < n && k < 64; ++k) {
            if (d[k] < lo[pass] || d[k] > hi[pass]) continue;
            if (pass < 2 && sv_f4h_reach(q[k], who) == 0) continue;   /* (-1, unknown: kept) */
            ok[m++] = k;
        }
        if (!m) continue;
        pick = ok[((++svbo2_turn) * 2654435761u >> 9) % (unsigned)m];
        if (getenv("TT_VS_SVLOG")) { static unsigned lg; if (lg++ < 60u || lg % 200u == 0)
            tt_dbg("[SVBO2] site pass %d: %d of %d valid, chose %.1f %.1f d %.1f (n %u)\n", pass, m, n, q[pick][0], q[pick][1], d[pick], lg); }
        return pick;
    }
    return -1;
}
/* (4) the boss's cap */
static int svbo2_is_boss(uint32_t v)
{
    return svbo2_on() && v >= 0x10000u && sv_boss_required && sv_boss_e && v == sv_boss_e && tt_vs_survival() && sv_on() && !sv_over;
}
static int32_t svbo2_cap(uint32_t v)
{
    int32_t mx = sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(v + 0x300u), c;
    const char *s = getenv("TT_VS_SVBOSSCAP");
    c = (int32_t)((int64_t)mx * (s ? atoi(s) : getenv("TT_VS_OLDSVBOSSCAP10") ? 7 : 10) / 100);   /* (SVBOSSCAP10, jefes24) 10 %, was 7 */
    return c < 20 ? 20 : c;
}
/* the hit message (0x103) on its way in, as the Versus kill-move rule: +0x14 the damage, +0x18 the kind (6: the kill move) */
void tt_sv_boss_hit(uint32_t v, uint32_t msg)
{
    int32_t d, cap;
    if (!svbo2_is_boss(v) || !coop_va_ok(msg, 0x1Cu)) return;
    d = (int32_t)MEM32(msg + 0x14u);
    if (d <= 0) return;
    cap = svbo2_cap(v);
    if (MEM32(msg + 0x18u) == 6u && !getenv("TT_VS_OLDSVBOSSKILL")) {   /* (SVBO3) the kill move on him (down + R2): 3 % of his health, not
        * the 7 % of a blow -- "tirandolo al suelo y r2 lo matas como 1 enemigo normal" (a playtest); TT_VS_SVBOSSKILLCAP the percent */
        const char *k = getenv("TT_VS_SVBOSSKILLCAP");
        int32_t mx = sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(v + 0x300u), c2 = (int32_t)((int64_t)mx * (k ? atoi(k) : getenv("TT_VS_OLDSVBOSSCAP10") ? 3 : 5) / 100);   /* (SVBOSSCAP10) 5 %, was 3 */
        if (c2 < 10) c2 = 10;
        if (c2 < cap) cap = c2;
    }
    { float f = jf2_boss_hit(v, d, 0); if (f > 1.0f) cap = (int32_t)((float)cap * f + 0.5f); }   /* (JF2) the opening's cap */
    if (d <= cap) return;
    MEM32(msg + 0x14u) = (uint32_t)cap; ++svbo2_caps;
    if (svbo2_caps <= 40u || svbo2_caps % 100u == 0)
        tt_dbg("[SVBO2] boss %08X hit %d kind %u capped to %d, health %d of %d (n %u)\n", v, d, MEM32(msg + 0x18u), cap,
            (int32_t)MEM32(v + 0x2FCu), sv_boss_hp, svbo2_caps);
}
/* (SVBOSSEXEC, jf4l) after the hit message: the boss that lost more than a blow's cap in it gets the rest back. jefes7, Amon Hen
 * wave 6: Lurtz at 1140 of 1536 dead in one hit with no capped blow logged (the kill move on him lying kills another way, not by
 * its damage). He keeps all but one cap; with no more than a cap left the blow kills as it did. TT_VS_OLDSVBOSSEXEC=1: as before */
static unsigned svexec_n;
/* (SVBOSSCHIPLATE, J35 2026-12-21) the chip waits 150 ms: in Westfold the game takes the blow's damage AFTER the hit
 * message (the after-hook sees his health untouched), so every blow was chip + blow. J35 bots, Aragorn on Westfold: the
 * Uruk captain "blocked a blow of 40: 558 -> 527 anyway", the same blow then "hp 558 -> 518 damage 40" a few ms later.
 * The chip now goes in only if his health is still where the blow found it. TT_VS_OLDSVBOSSCHIPLATE=1: at once, as before.
 * Log [SVBOSSCHIPLATE] (a blow that landed late) and [SVBOSSCHIP] ... (late) */
static uint32_t svcl_v, svcl_t, svcl_killer, svcl_mkind; static int32_t svcl_hp0, svcl_dmg;
static int jf2_gb_stat(int which);   /* (JFGUARDBREAK) versus_jefes.inc: 0 his stuns, 1 blows on him */
static void jf2_counter(void);       /* (JFCOUNTER) versus_jefes.inc: his attack order soon after a blocked blow */
static void svcl_apply(uint32_t v, int32_t hp0, uint32_t killer, int32_t dmg, uint32_t kind)
{
    int32_t chip = svbo2_cap(v) / 2, kp; int k; static unsigned nc, nk;
    if (chip < 1) chip = 1;
    if (hp0 <= chip && !getenv("TT_VS_OLDSVBOSSCHIP2")) {   /* (SVBOSSCHIP2) the last chip kills */
        uint32_t args[2];
        args[0] = (uint32_t)(hp0 + 1); args[1] = 0;
        MEM32(v + 0x4BCu) = killer; MEM8(v + 0x526u) = 1; coop_lastdmg_note(v, killer == coop_first_char ? 1 : 2);
        tt_gcall(0x00084220u, v, 2, args);
        k = sv_find(v); if (k >= 0) sv_f[k].last_hp = (int32_t)MEM32(v + 0x2FCu);
        if (nk++ < 20u) tt_dbg("[SVBOSSCHIP2] boss %08X blocked a blow at %d (chip %d): the game's blow of %d by %08X, health now %d (late)\n",
            v, hp0, chip, hp0 + 1, killer, (int32_t)MEM32(v + 0x2FCu));
        return;
    }
    kp = hp0 - chip; if (kp < 1) kp = 1;
    MEM32(v + 0x2FCu) = (uint32_t)kp;
    k = sv_find(v); if (k >= 0) sv_f[k].last_hp = kp;
    ++nc;
    if (nc <= 40u || nc % 50u == 0) tt_dbg("[SVBOSSCHIP] boss %08X blocked a blow of %d (kind %u): %d -> %d anyway (n %u, late)\n", v, dmg, kind, hp0, kp, nc);
    /* (JFGUARDBREAK, J36 2026-12-21) a blocked blow counts toward his stun (5 blows in 5 s, versus_jefes.inc): the stun never came
     * in a real game -- J36 bots, all ~70 boss appearances "stuns 0"; Lurtz on Amon Hen (two heroes) blocked 14 of the 15 blows
     * that reached him, and jf2_boss_hit counted only the one that took health. A flurry on his guard now breaks it, as in any
     * brawler. TT_VS_OLDJFGUARDBREAK=1: as before. Log [JFGUARDBREAK] */
    if (!getenv("TT_VS_OLDJFGUARDBREAK") && dmg > 0) {
        static unsigned ng; int s0 = jf2_gb_stat(0);
        (void)jf2_boss_hit(v, dmg, 1);
        if (ng < 40u && (ng++ < 10u || jf2_gb_stat(0) != s0))
            tt_dbg("[JFGUARDBREAK] boss %08X: blocked blow %d counted (blows on him %d)%s\n", v, dmg, jf2_gb_stat(1), jf2_gb_stat(0) != s0 ? ": GUARD BROKEN, stunned" : "");
    }
    jf2_counter();   /* (JFCOUNTER) a stun just given (jf2_hold) leaves it out */
}
static void svcl_frame(uint32_t e, uint32_t now)
{
    int32_t h; static unsigned nd;
    if (!svcl_v) return;
    if (svcl_v != e || now - svcl_t > 2000u) { svcl_v = 0; return; }
    if (now - svcl_t < 150u) return;
    h = (int32_t)MEM32(e + 0x2FCu); svcl_v = 0;
    if (h <= 0 || (MEM32(e + 0x49Cu) & 0x40u)) return;
    if (h < svcl_hp0) {
        if (nd++ < 40u || nd % 50u == 0) tt_dbg("[SVBOSSCHIPLATE] boss %08X: the blow of %d landed late (%d -> %d), no chip (n %u)\n", e, svcl_dmg, svcl_hp0, h, nd);
        return;
    }
    svcl_apply(e, h, svcl_killer, svcl_dmg, svcl_mkind);
}
void tt_sv_boss_after(uint32_t v, uint32_t msg, int32_t hp0)
{
    int32_t h, cap, keep;
    if (getenv("TT_VS_OLDSVBOSSEXEC") || !svbo2_is_boss(v) || hp0 <= 0) return;
    h = (int32_t)MEM32(v + 0x2FCu); cap = svbo2_cap(v);
    if (h == hp0 && hp0 > (getenv("TT_VS_OLDSVBOSSCHIP2") ? 1 : 0) && !getenv("TT_VS_OLDSVBOSSCHIP") && coop_va_ok(msg, 0x1Cu) && (int32_t)MEM32(msg + 0x14u) > 0) {
        /* (SVBOSSCHIP, jefes24) a hero's blow that reached him and took nothing (his own guard: jefes23, Lurtz at 1306 through
         * hits 4-6, 1225 through 8-9, 921 through 13-19 -- "muchos golpes tuyos no le encajan"): half a cap off anyway, never
         * the last point (the next real blow kills), one every 200 ms at most. TT_VS_OLDSVBOSSCHIP=1: off. Log [SVBOSSCHIP] */
        static uint32_t lt; static unsigned nc; uint32_t src = MEM32(msg + 4u), own = 0, now = coop_now();
        if (coop_va_ok(src, 0x120u)) own = MEM32(src + 0x11Cu);
        if (src >= 0x10000u && (src == coop_first_char || (coop_p2 && src == coop_p2) || (own && (own == coop_first_char || own == coop_p2)))
            && now - lt >= 200u) {
            int32_t chip = cap / 2, kp; int k;
            if (chip < 1) chip = 1;
            if (!getenv("TT_VS_OLDSVBOSSCHIPLATE")) {   /* (SVBOSSCHIPLATE) decided 150 ms later, in svcl_frame */
                svcl_v = v; svcl_hp0 = hp0; svcl_t = now; svcl_dmg = (int32_t)MEM32(msg + 0x14u); svcl_mkind = MEM32(msg + 0x18u);
                svcl_killer = (own == coop_first_char || src == coop_first_char) ? coop_first_char : coop_p2;
                lt = now; return;
            }
            if (hp0 <= chip && !getenv("TT_VS_OLDSVBOSSCHIP2")) {   /* (SVBOSSCHIP2, J35 2026-12-21) the last chip kills, by the game's
                 * own damage call with the hero as the killer. The chip stopped at 1 point "for the next real blow", but the boss
                 * that blocks takes no real blow: J35 bots, Aragorn on Amon Hen, Lurtz chipped 44 -> 1 at the end of wave 3 (20 of
                 * his last 24 blows were blocked chips), then 1 point for 75 s, the wave given up with him alive, and he came
                 * back in waves 4-9 untouchable and never swinging (wave 6: 113 s within 4 u, 0 blows either way).
                 * TT_VS_OLDSVBOSSCHIP2=1: as before. Log [SVBOSSCHIP2] */
                uint32_t args[2], killer = (own == coop_first_char || src == coop_first_char) ? coop_first_char : coop_p2;
                static unsigned nk;
                lt = now; args[0] = (uint32_t)(hp0 + 1); args[1] = 0;
                MEM32(v + 0x4BCu) = killer; MEM8(v + 0x526u) = 1; coop_lastdmg_note(v, killer == coop_first_char ? 1 : 2);
                tt_gcall(0x00084220u, v, 2, args);
                k = sv_find(v); if (k >= 0) sv_f[k].last_hp = (int32_t)MEM32(v + 0x2FCu);
                if (nk++ < 20u) tt_dbg("[SVBOSSCHIP2] boss %08X blocked a blow at %d (chip %d): the game's blow of %d by %08X, health now %d\n",
                    v, hp0, chip, hp0 + 1, killer, (int32_t)MEM32(v + 0x2FCu));
                return;
            }
            kp = hp0 - chip; if (kp < 1) kp = 1;
            lt = now; MEM32(v + 0x2FCu) = (uint32_t)kp;
            k = sv_find(v); if (k >= 0) sv_f[k].last_hp = kp;
            ++nc;
            if (nc <= 40u || nc % 50u == 0) tt_dbg("[SVBOSSCHIP] boss %08X blocked a blow of %d (kind %u): %d -> %d anyway (n %u)\n", v,
                (int32_t)MEM32(msg + 0x14u), MEM32(msg + 0x18u), hp0, kp, nc);
        }
        return;
    }
    if (hp0 - h <= cap || hp0 <= cap) return;
    keep = hp0 - cap;
    MEM32(v + 0x2FCu) = (uint32_t)keep;
    { int k = sv_find(v); if (k >= 0) sv_f[k].last_hp = keep; }
    ++svexec_n;
    if (svexec_n <= 40u || svexec_n % 50u == 0)
        tt_dbg("[SVBOSSEXEC] boss %08X hit kind %u: %d -> %d in the hit, kept %d (state %u, +49C %08X, n %u)\n", v,
               coop_va_ok(msg, 0x1Cu) ? MEM32(msg + 0x18u) : 0u, hp0, h, keep, MEM32(v + 0x3E0u), MEM32(v + 0x49Cu), svexec_n);
}
/* the same cap on the damage call itself (0x84220), for blows that come another way */
static int32_t svbo2_dmg(uint32_t v, int32_t d)
{
    int32_t cap;
    if (d <= 0 || !svbo2_is_boss(v)) return d;
    if (svbd_nocap) return d;   /* (SVBOSSDROP2) his wave given up: the blow that ends him, whole */
    cap = svbo2_cap(v);
    {   float f = jf2_boss_hit(v, d, 1);   /* (JF2) an opening of his: 1.5x, its cap too */
        if (f != 1.0f) { d = (int32_t)((float)d * f + 0.5f); cap = (int32_t)((float)cap * f + 0.5f); } }
    if (d <= cap) return d;
    ++svbo2_caps;
    if (svbo2_caps <= 40u || svbo2_caps % 100u == 0)
        tt_dbg("[SVBO2] boss %08X damage %d capped to %d, health %d (n %u)\n", v, d, cap, (int32_t)MEM32(v + 0x2FCu), svbo2_caps);
    return cap;
}
/* (SVPMFLOOR, J36 2026-12-21) a pathmap is a flat grid: x/y only. jefes36's bots (Gimli, Amon Hen, wave 7: 3
 * kills in 221 s, wave 6 352 s): the hero up on the rock at 100 -103 (z 11, pathmap 11) and the orcs at its foot, 10 u lower,
 * inside the rock's grid on the map. SVBO2's join (and SVPMX's (a)) gave them the rock's map every 1.7 s; the engine cannot
 * walk them from there, they stood "still passive" 11-16 u off, wandering (maps 17 -> 11 -> 10 -> 9 -> 11 ...), and SVPMX's
 * seam could be a cell under the rock (on both grids). Now the join asks the floor too: more than 3 u of height between orc
 * and hero and either steeper than 45 degrees, or stone across the line chest to chest, or stone over the orc's head (the
 * hero above) -> another floor, no join (the seam walk, or SVTAIL's bring, then). A seam cell with stone over it is skipped.
 * TT_VS_OLDSVPMFLOOR=1: x/y only, as before. Log [SVPMFLOOR] */
static unsigned svpmf_n, svpmf_seam;
static int svpmf_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVPMFLOOR"); tt_dbg("[SVPMFLOOR] pathmap joins check the floor: %s\n", v ? "on" : "off"); } return v; }
static int svpmf_roof(float x, float y, float z)   /* stone within 23 u over his head */
{
    float f = vs_ray(x, y, z + 2.2f, x, y, z + 25.0f);
    return f >= 0.0f && f < 1.0f;
}
static int svpmf_other_floor(uint32_t e, uint32_t h)   /* 1: the orc is not on the hero's floor, whatever the grid says */
{
    float x, y, z, hx, hy, hz, dz, d, f;
    if (!svpmf_on() || e < 0x10000u || h < 0x10000u) return 0;
    x = MEMF(e + 0xF0u); y = MEMF(e + 0xF4u); z = MEMF(e + 0xF8u); hx = MEMF(h + 0xF0u); hy = MEMF(h + 0xF4u); hz = MEMF(h + 0xF8u);
    if (!(x == x && y == y && z == z && hx == hx && hy == hy && hz == hz)) return 0;
    dz = hz - z; if (fabsf(dz) <= 3.0f) return 0;
    d = sqrtf((x - hx) * (x - hx) + (y - hy) * (y - hy));
    if (fabsf(dz) > 3.0f + d) f = 2.0f;   /* a cliff */
    else { f = vs_ray(x, y, z + 1.2f, hx, hy, hz + 1.2f); if (!(f >= 0.0f && f < 1.0f) && dz > 0.0f && svpmf_roof(x, y, z)) f = 3.0f; }
    if (!(f >= 0.0f && f < 1.0f) && f < 2.0f) return 0;
    ++svpmf_n;
    if (getenv("TT_VS_SVLOG") && (svpmf_n <= 30u || svpmf_n % 50u == 0))
        tt_dbg("[SVPMFLOOR] e %08X at %.1f %.1f %.1f, hero %.1f u off and %.1f u %s: another floor (%s), no join (n %u)\n", e, x, y, z, d,
               fabsf(dz), dz > 0.0f ? "above" : "below", f >= 3.0f ? "stone over him" : f >= 2.0f ? "a cliff" : "stone between", svpmf_n);
    return 1;
}
/* (2) a passive orc's pathmap: the hero's, when the orc's spot lies on it (sv_pm_join25 without its research switch) */
static void svbo2_pm_join(uint32_t e, uint32_t h)
{
    uint32_t pe = MEM32(e + 0x2ECu), ph = MEM32(h + 0x2ECu);
    if (!svbo2_on() || pe == ph || ph >= 256u || (pe >= 256u && (pe != 0xFFFFFFFFu || getenv("TT_VS_OLDSVBOPM")))) return;
    /* (SVBOPM, jf4d) no pathmap at all (~0) joins too: the boss in L8 (Amon Hen coop) stood 35 checks so, passive, and nothing
     * here would give him the hero's map. TT_VS_OLDSVBOPM=1: as before */
    if (!sv_pm_walk25(ph, MEMF(e + 0xF0), MEMF(e + 0xF4))) return;
    if (svpmf_other_floor(e, h)) return;   /* (SVPMFLOOR) */
    MEM32(e + 0x2ECu) = ph;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SVBO2] passive e %08X pathmap %u -> %u (the hero's)\n", e, pe, ph);
}
/* (2) passive three times running, out of sight, past 20 u: a nearer hidden site */
static uint32_t svbo2_pe[SV_MAXF]; static int svbo2_pn[SV_MAXF];
static void svbo2_passive(int i, uint32_t e, uint32_t want, float bd, int passive)
{
    float q[3]; int who;
    if (!svbo2_on() || i < 0 || i >= SV_MAXF) return;
    if (svbo2_pe[i] != e) { svbo2_pe[i] = e; svbo2_pn[i] = 0; }
    if (!passive) { svbo2_pn[i] = 0; return; }
    if (++svbo2_pn[i] < 3 || bd <= 20.0f) return;
    q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
    if (sv26_seen(q)) return;
    who = want == sv_hero(1) ? 1 : 0;
    svbo2_near = 1;
    if (sv_tail_bring(e, who, "passive orc")) { svbo2_pn[i] = 0; ++svbo2_rebring; }
    svbo2_near = 0;
}
/* (SVBOPM, jf4d) the boss passive in sight on another pathmap than the hero's (or none), his spot not on the hero's: a step of
 * 2-8 u to the nearest cell of the hero's map with ground under it, then the chase. The long bot runs (L6-L8) had him so for
 * 50-160 s after a roar, 40-90 u off, the hero looking at him (no hidden bring). TT_VS_OLDSVBOPM=1: off */
/* Shared floor and connectivity test. Do not reuse the infantry's site cache. */
static int sv19_site(float *out, int who, int rescue)
{
    static const float radius[] = {32,27,38,22,43};
    float p[3], fallback[3], lo = rescue ? 20.f : 25.f, hi = rescue ? 45.f : 40.f;
    uint32_t h = sv_hero(who); int i, got = 0;
    if (!coop_va_ok(h,0x500u) || !sv26_on()) return 0;
    for (i=-1; i<(rescue ? 60 : 36); ++i) {
        float d;
        if (i<0) { if (!sv26_spot26(p,who)) continue; }
        else {
            float a = (float)i * .52359878f + (float)(coop_now()/500u % 8u)*.06545f;
            p[0]=MEMF(h+0xF0u)+radius[i/12]*cosf(a);
            p[1]=MEMF(h+0xF4u)+radius[i/12]*sinf(a); p[2]=MEMF(h+0xF8u);
        }
        if (!sv26_ground26(p,6.f,12.f) || !sv26_enemy_point26(p)) continue;
        d=sv26_distance(p,who);
        if (!(d>=lo && d<=hi && sv26_distance(p,1-who)>=lo) || sv_f4h_reach(p,who)!=1) continue;
        if (!sv26_seen(p)) { memcpy(out,p,sizeof p); return 1; }
        if (rescue && d>25.f && sv26_distance(p,1-who)>25.f && !got) { memcpy(fallback,p,sizeof p); got=1; }
    }
    if (got) memcpy(out,fallback,sizeof fallback);
    return got;
}
/* (SVBOSSIN2, Claude 19) review of SVBOSSIN by reading:
 *  - sv_boss_frame gave up the frame on every failed sv19_promote and sv26 maps have no "boss missing" timeout: no hidden
 *    reachable site at 25-40 u (a narrow map, the hero in a corner) = no boss ever and the wave waiting for him;
 *  - the candidate was an orc already standing, set down 25-40 u away even when he was in sight or trading blows;
 *  - the search (up to 37 ground and reach tests) ran again for each candidate and the "defer" line every 400 ms.
 * Now: one search per player each 400 ms, the line each 2 s; a candidate in sight or within 14 u is not moved (the next
 * one is tried); 4 s after the boss went missing (12 s where Lurtz is waited for) the first candidate is promoted where
 * he stands, as before Codex 19; Lurtz 5 s without a hidden site takes the ordinary sites (sv19_enter2).
 * TT_VS_OLDSVBOSSIN2=1: Codex 19's SVBOSSIN as it was. */
static int sv19_in2(void) { return !getenv("TT_VS_OLDSVBOSSIN2"); }
static int sv19_enter(uint32_t e, int who, float *p)
{
    static uint32_t last, last_e, last_w[2], last_log; uint32_t now=coop_now();
    if (sv19_in2()) {
        who=who!=0;
        if (last_w[who] && now-last_w[who]<400u) return 0;
        if (sv19_site(p,who,0)) { last_w[who]=0; return 1; }
        last_w[who]=now ? now : 1u;
        if (now-last_log<2000u) return 0;
        last_log=now;
        tt_dbg("[SVBOSSIN] defer %08X P%d no hidden reachable site 25-40\n",e,who+1);
        return 0;
    }
    if (last_e==e && now-last<400u) return 0;
    if (sv19_site(p,who,0)) { last_e=0; return 1; }
    last=now; last_e=e;
    tt_dbg("[SVBOSSIN] defer %08X P%d no hidden reachable site 25-40\n",e,who+1);
    return 0;
}
/* Lurtz's admission: 1 a hidden site in p, 0 wait, -1 (SVBOSSIN2) 5 s without one: the ledger's ordinary site */
static int sv19_enter2(uint32_t e, int who, float *p, uint32_t now)
{
    static uint32_t lg;
    if (sv19_enter(e,who,p)) return 1;
    if (!sv19_in2() || !sv_boss_missing || now-sv_boss_missing_t<5000u) return 0;
    if (now-lg>=2000u) { lg=now; tt_dbg("[SVBOSSIN2] Lurtz %08X no hidden site for %u ms: ordinary site\n",e,now-sv_boss_missing_t); }
    return -1;
}
/* 1 set down at a hidden site and sent in, 0 no site yet, -1 (SVBOSSIN2) in sight or in combat: not moved */
static int sv19_promote(uint32_t e)
{
    float p[3], d; int who=0; uint32_t h=sv_tail_hero(e,&d,&who);
    if (h && sv19_in2()) {
        float q[3]; q[0]=MEMF(e+0xF0u); q[1]=MEMF(e+0xF4u); q[2]=MEMF(e+0xF8u);
        if (d<14.f || sv26_seen(q)) return -1;
    }
    if (!h || !sv19_enter(e,who,p)) return 0;
    vs_set_position(e,p); MEM32(e+0x2ECu)=MEM32(h+0x2ECu); sv_tail_chase(e,h);
    tt_dbg("[SVBOSSIN] promote %08X P%d d %.1f reach 1 screen 0\n",e,who+1,sv26_distance(p,who));
    return 1;
}
static int svbopm_step(uint32_t e, uint32_t h)
{
    float x, y, z, best[3], bd = 1e9f; int r, a, got = 0; uint32_t pe, ph;
    static const float cs[8] = { 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f, 0.0f, 0.7071f };
    if (getenv("TT_VS_OLDSVBOPM") || h < 0x10000u || !coop_va_ok(h, 0x300u)) return 0;
    pe = MEM32(e + 0x2ECu); ph = MEM32(h + 0x2ECu);
    if (ph >= 256u || pe == ph) return 0;
    x = MEMF(e + 0xF0u); y = MEMF(e + 0xF4u); z = MEMF(e + 0xF8u);
    if (!(x == x && y == y && z == z)) return 0;
    if (sv_pm_walk25(ph, x, y)) { svbo2_pm_join(e, h); return MEM32(e + 0x2ECu) == ph; }
    for (r = 2; r <= (getenv("TT_VS_OLDSVBOSSPM") ? 8 : 20) && !got; r += 2)
        for (a = 0; a < 8; a++) {
            float p[3], dx, dy, dh;
            p[0] = x + (float)r * cs[a]; p[1] = y + (float)r * cs[(a + 2) & 7]; p[2] = z;
            if (!sv_pm_walk25(ph, p[0], p[1])) continue;
            if (sv26_on() ? !sv26_ground26(p, 3.0f, 6.0f) : !sv_ground25(p)) continue;
            dx = p[0] - MEMF(h + 0xF0u); dy = p[1] - MEMF(h + 0xF4u); dh = dx * dx + dy * dy;
            if (dh < bd) { bd = dh; best[0] = p[0]; best[1] = p[1]; best[2] = p[2]; got = 1; }
        }
    if (!got) { if (getenv("TT_VS_SVLOG")) tt_dbg("[SVBOPM] boss %08X pm %u (hero's %u) at %.1f %.1f: no cell of the hero's map within %d u\n", e, pe, ph, x, y, getenv("TT_VS_OLDSVBOSSPM") ? 8 : 20); return 0; }
    sv_put(e, best); MEM32(e + 0x2ECu) = ph; sv_tail_chase(e, h);
    tt_dbg("[SVBOPM] boss %08X pm %u -> %u (the hero's), stepped %.1f u from %.1f %.1f to %.1f %.1f\n", e, pe, ph,
           sqrtf((best[0] - x) * (best[0] - x) + (best[1] - y) * (best[1] - y)), x, y, best[0], best[1]);
    return 1;
}
/* (3) the boss passive: not 3 u nearer in 10 s, more than 12 u off, out of sight -> brought by the hero */
static void svbo2_boss(uint32_t e, uint32_t now, float d, int who)
{
    static uint32_t be, bt; static float bd0;
    int ok;
    if (!svbo2_on() || !e) return;
    if (!getenv("TT_VS_OLDSVBOSSPM") && sv26_on()) {
        static int wave, player; static uint32_t hero;
        uint32_t h=sv_hero(who);
        if (wave!=sv_wave || player!=who || hero!=h) { wave=sv_wave; player=who; hero=h; be=0; }
        if (be==e && d>12.f && bd0-d<3.f && now-bt>=6000u && coop_va_ok(h,0x500u)
            && MEM32(h+0x2ECu)<256u && MEM32(e+0x2ECu)!=MEM32(h+0x2ECu)) {
            float p[3]; uint32_t pm=MEM32(e+0x2ECu);
            if (sv19_in2() && now-bt<12000u) {   /* (SVBOSSIN2) in sight: the short seam step first, the far rescue only 12 s passive */
                static uint32_t try_t; float q[3];
                q[0]=MEMF(e+0xF0u); q[1]=MEMF(e+0xF4u); q[2]=MEMF(e+0xF8u);
                if (sv26_seen(q)) {
                    if (now-try_t<1000u) return;
                    try_t=now; ok=svbopm_step(e,h);
                    tt_dbg("[SVBOSSIN2] boss %08X in sight at %.1f u: seam step %d, far rescue held, passive_ms %u\n",e,d,ok,now-bt);
                    /* (SVBOSSSEAM, J36 2026-12-21) a seam step that only relabels his pathmap (the game puts the old one back
                     * next frame) reset this clock every second: j36_sv_le_ah's Uruk captain stood 150 s at 16.7 u on pathmap 9
                     * (hero 11), 'seam step 1' each second, until SVBOSSDROP gave him up. Now the clock runs on (getting 3 u
                     * nearer still resets it below), so the far rescue comes at 12 s. TT_VS_OLDSVBOSSSEAM=1: as before */
                    if (ok && getenv("TT_VS_OLDSVBOSSSEAM")) { bt=now; bd0=d; }
                    else if (ok) { static unsigned sn; if (sn++ < 40u || sn % 50u == 0u) tt_dbg("[SVBOSSSEAM] boss %08X seam step at %.1f u, clock kept (passive %u ms, n %u)\n", e, d, now-bt, sn); }
                    return;
                }
            }
            if (sv19_site(p,who,1)) {
                vs_set_position(e,p); MEM32(e+0x2ECu)=MEM32(h+0x2ECu); sv_tail_chase(e,h);
                tt_dbg("[SVBOSSPM] rescue %08X pm %u -> %u d %.1f screen %d passive_ms %u\n",e,pm,MEM32(e+0x2ECu),sv26_distance(p,who),sv26_seen(p),now-bt);
            } else {
                ok=svbopm_step(e,h);
                tt_dbg("[SVBOSSPM] no site %08X step20 %d\n",e,ok);
                /* (SVBOSSFARBRING, J36 2026-12-21) j36_sv_duo wave 6: Lurtz on pathmap 2 (the hero's 10) walked 9 min at 90-130 u,
                 * 'no site ... step20 0' 48 times, the wave 545 s; this branch never tried the tail's bring that the old path
                 * below uses (and that brought him at the very end). Now the bring (a nearer hidden spot) after both fail.
                 * TT_VS_OLDSVBOSSFARBRING=1: as before */
                if (!ok && !getenv("TT_VS_OLDSVBOSSFARBRING")) {
                    static unsigned fbn, fbok;
                    svbo2_near = 1; ok = sv_tail_bring(e, who, "boss (far, no site)"); svbo2_near = 0;
                    ++fbn; if (ok) ++fbok;
                    if (fbn <= 40u || fbn % 50u == 0u) tt_dbg("[SVBOSSFARBRING] boss %08X at %.1f u pm %u: tail bring %d (%u of %u)\n", e, d, pm, ok, fbok, fbn);
                }
            }
            bt=now; bd0=d; return;
        }
    }
    if (be != e) { be = e; bt = now; bd0 = d; return; }
    if (bd0 - d >= 3.0f || d <= 12.0f) { bt = now; bd0 = d; return; }
    if (sv42_boss_on()) return;
    if (now - bt < 10000u) return;
    svbo2_near = 1; ok = sv_tail_bring(e, who, "boss (passive)"); svbo2_near = 0;
    if (!ok) ok = svbopm_step(e, who ? coop_p2 : coop_first_char);   /* (SVBOPM) */
    bt = now; bd0 = d;
    if (!ok && getenv("TT_VS_SVLOG")) tt_dbg("[SVBO2] boss %08X passive at %.1f u, in sight or no site: left\n", e, d);
}
static void svbo2_near_set(int v) { svbo2_near = v; }

/* (SVBOSSARM, 2026-12-20) the boss's health, whatever the way of the blow: jefes7's playtest "mueren de 3 golpes". The cap above
 * holds the blow (83 of 1192), but Survival's own extras (fury, criticals, finishers, oil...) take their share straight off
 * his health after it: L8 coop Amon Hen, 268 lost to a blow capped at 83. A bank of 1.5 caps, refilled a cap every 350 ms:
 * more than that at once is given back. TT_VS_OLDSVBOSSARM=1: the old, open way. */
static uint32_t svarm_e, svarm_t; static int32_t svarm_hp; static float svarm_bank; static unsigned svarm_cut;
static void svarm_frame(uint32_t e, uint32_t now)
{
    int32_t h, cap, lost; float full;
    svcl_frame(e, now);   /* (SVBOSSCHIPLATE) */
    if (getenv("TT_VS_OLDSVBOSSARM") || !svbo2_is_boss(e)) { svarm_e = 0; return; }
    h = (int32_t)MEM32(e + 0x2FCu); cap = svbo2_cap(e); full = 1.5f * (float)cap;
    if (e != svarm_e || (now - svarm_t > 1000u && !getenv("TT_VS_OLDSVARMT"))   /* (SVARMT, jf4n) its own switch: was TT_VS_OLDJFLVL */) { svarm_e = e; svarm_hp = h; svarm_bank = full; svarm_t = now; return; }
    svarm_bank += (float)cap * (float)(now - svarm_t) / 350.0f; if (svarm_bank > full) svarm_bank = full; svarm_t = now;
    if (h <= 0 || (MEM32(e + 0x49C) & 0x40u)) return;
    if (h >= svarm_hp) { svarm_hp = h; return; }
    lost = svarm_hp - h;
    if ((float)lost > svarm_bank) {
        int32_t keep = svarm_hp - (int32_t)svarm_bank; int k;
        if (keep < 1) keep = 1;
        MEM32(e + 0x2FCu) = (uint32_t)keep;
        k = sv_find(e); if (k >= 0) sv_f[k].last_hp = keep;
        ++svarm_cut;
        if (getenv("TT_VS_SVLOG") && (svarm_cut <= 40u || svarm_cut % 50u == 0))
            tt_dbg("[SVBOSSARM] boss %08X lost %d at once, %d of it given back (health %d of %d, n %u)\n", e, lost, keep - h, keep, sv_boss_hp, svarm_cut);
        h = keep; svarm_bank = 0.0f;
    } else svarm_bank -= (float)lost;
    svarm_hp = h;
}

/* (SVWARG, 2026-12-22) a warg is not an orc. His brain (16ROHAN3's, 17 states: 2 pre-charge, 3 charge, 4 bite, 5 runs on past,
 * 6-7 stunned, 8 after the bite, 9 hit, 11 turns round, 16 guard) is a loop of its own: charge, bite, run on, turn, charge. The
 * hunt drove him as an uruk, whose state numbers mean other things: mode 3 put back 850 times in a wave, turns, lunges, walk
 * orders and 1,900 "he bites the air" in the middle of his pass; he ended 40-90 u off and round 26 closed with 2 kills of 26.
 * Now the hunt only gives him his hero and leaves the pass to him; if the run past goes on too long he turns back sooner, and
 * a warg idle or lost for some seconds is set on his hero again. TT_VS_OLDSVWARG=1: as before. Log [SVWARG]
 * (v2) t9's round 26: no charge at all, 40-178 s in the run past and 7 kills. From the graph: 5 ends only on inputs 0x16, 0x1E
 * or 0x24 (nobody sent them: his order was empty), and 11 -> 2 wants 4, 0x27/0x28 (whose hero), 6 (brain mode 3, not my 1) and
 * a distance band 0x0B-0x0E in the same frame. So: mode 3 kept, 0x1E ends the run past, the four inputs end a turn too long;
 * the run past is also his way to a hero far off or behind a wall (it follows its order), and no guard far from a hero.
 * (v3) t10: 53 bites but 5 kills of 26, the run past took them out of the map ("invalid_ground", 13 of 30). Now the floor 5 and
 * 9 u ahead is asked while he runs on (where he goes = how he moved in the last 0.1 s): none, he turns at once; shorter passes too */
static struct { uint32_t e, c, hero, st, st_t, eng_t, near_t, cut_t, go_t, way_t, at_t; float d0, x, y, vx, vy, dmin; } svwg[SV_MAXF];
static unsigned svwg_past, svwg_edge, svwg_go, svwg_way, svwg_mode, svwg_eng, svwg_cut, svwg_bites, svwg_charges, svwg_lost; static uint32_t svwg_say;
static int svwg_on(void) { static int v = -1; if (v < 0) { const char *s = getenv("TT_VS_OLDSVWARG"); v = !(s && atoi(s) == 1); } return v; }
static int svwg_is(uint32_t e)
{
    uint32_t k;
    if (!svwg_on() || !sv50_live() || !coop_va_ok(e, 0x500u)) return 0;
    k = MEM32(e + 0x2F0u);
    return k == 0xBu || k == 0x5Eu;
}
static void svwg_in(uint32_t c, uint32_t in) { tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
static void svwg_engage(uint32_t c, uint32_t e, uint32_t want)
{
    uint32_t a[4], k, m = MEM32(c + 0xACu);
    a[0] = want; a[1] = 0x42C80000u; a[2] = 3u; a[3] = 0x41200000u;
    sv_pm_join25(e, want); MEM32(c + 0x9Cu) = 0; tt_gcall(0x00054410u, c, 4, a);
    for (k = 0; k < 16u; k += 4u) MEM32(c + 0xB8u + k) = MEM32(want + 0xF0u + k);
    MEM32(c + 0xA0u) = want; tt_gcall(0x00053F20u, c, 1, &want); MEM32(c + 0xACu) = 3u; svwg_in(c, 6u); ++svwg_eng;
    if (svwg_eng <= 40u || svwg_eng % 25u == 0) tt_dbg("[SVWARG] wave %d %08X set on %08X (mode %u, state %u) n %u\n", sv_wave, e, want, m, MEM32(c + 0x58u), svwg_eng);
}
/* (WARGFLOOR) R50F round 26: put right now, but 15-120 s later one in three was 30-300 u under the floor at the map's edge (his
 * runs carry him with no pathmap) and was parked, his turn lost. His last two firm places a second apart are kept; 4 u under
 * the last one, or 0.7 s with no floor, he goes back to the older. TT_VS_OLDWARGFLOOR=1: as before */
static struct { uint32_t e, t, bad_t; float a[3], b[3]; int n; } svwg_fl[SV_MAXF]; static unsigned svwg_back;
static int svwg_floor(int i, uint32_t e, uint32_t now)
{
    extern float tt_vs_ground_below(float x, float y, float z, float depth);
    static int v = -1; float x = MEMF(e + 0xF0u), y = MEMF(e + 0xF4u), z = MEMF(e + 0xF8u), g; int ok;
    if (v < 0) v = getenv("TT_VS_OLDWARGFLOOR") == NULL;
    if (!v) return 0;
    if (svwg_fl[i].e != e) { memset(&svwg_fl[i], 0, sizeof svwg_fl[i]); svwg_fl[i].e = e; }
    g = tt_vs_ground_below(x, y, z + 1.5f, 5.0f); ok = g == g && fabsf(z - g) < 2.5f;
    if (ok && vs_union_walk(x, y) != 1) { svwg_fl[i].bad_t = 0; return 0; }   /* a floor with no path (a ruin's top): not a fall */
    if (ok) {
        svwg_fl[i].bad_t = 0;
        if (!svwg_fl[i].n || now - svwg_fl[i].t >= 1000u) {
            if (svwg_fl[i].n) memcpy(svwg_fl[i].b, svwg_fl[i].a, sizeof svwg_fl[i].b);
            svwg_fl[i].a[0] = x; svwg_fl[i].a[1] = y; svwg_fl[i].a[2] = g; svwg_fl[i].t = now; if (svwg_fl[i].n < 2) ++svwg_fl[i].n; }
        return 0;
    }
    if (!svwg_fl[i].bad_t) svwg_fl[i].bad_t = now | 1u;
    if (!svwg_fl[i].n || (z > svwg_fl[i].a[2] - 4.0f && now - svwg_fl[i].bad_t < 700u)) return 0;
    { float q[3]; memcpy(q, svwg_fl[i].n > 1 ? svwg_fl[i].b : svwg_fl[i].a, sizeof q); sv_put(e, q); svwg_fl[i].bad_t = 0; svwg_fl[i].n = 0;
      if (++svwg_back <= 40u || svwg_back % 25u == 0) tt_dbg("[WARGFLOOR] t %u %08X at %.1f %.1f %.1f (floor %.1f) back to %.1f %.1f %.1f, n %u\n", now, e, x, y, z, g, q[0], q[1], q[2], svwg_back); }
    return 1;
}
/* 1: he is a warg, the hunt's orc rules pass him by */
static unsigned svwg_blind;
static uint32_t *svwg_ptr(uint32_t a) { return (uint32_t *)XBOX_PTR(a); }
static int svwarg_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    {   /* testing (TT_SV50_HWJUMP=1): who moves the first warg more than 12 u at once */
        static int hj = -1;
        if (hj < 0) hj = getenv("TT_SV50_HWJUMP") != NULL;
        if (hj > 0) { extern void tt_hwatch_jump(void *, uint32_t *, uint32_t *(*)(uint32_t)); hj = 0; tt_dbg("[HWJUMP] watching %08X\n", e); tt_hwatch_jump(XBOX_PTR(e + 0xF0u), &g_esp, svwg_ptr); }
    }
    uint32_t st; int fresh, seen, log = getenv("TT_VS_SVLOG") != NULL;
    if (!svwg_is(e)) return 0;
    st = MEM32(c + 0x58u); fresh = svwg[i].e != e || svwg[i].c != c;
    if (fresh) { memset(&svwg[i], 0, sizeof svwg[i]); svwg[i].e = e; svwg[i].c = c; svwg[i].st = 99u; svwg[i].near_t = now; if (log) sv_gdump25(c); }
    if (st != svwg[i].st) {
        if (log) tt_dbg("[SVWARG] t %u %08X state %d -> %u after %u ms, %.1f -> %.1f u, mode %u order %08X pm %u target %d\n", now, e, (int)svwg[i].st, st,
            now - svwg[i].st_t, svwg[i].d0, bd, MEM32(c + 0xACu), MEM32(c + 8u), MEM32(e + 0x2ECu), MEM32(c + 0x98u) == want);
        if (st == 3u) ++svwg_charges; else if (st == 4u) ++svwg_bites;
        svwg[i].st = st; svwg[i].st_t = now; svwg[i].d0 = bd; svwg[i].dmin = bd; svwg[i].cut_t = 0;
    }
    if (bd < 14.0f) svwg[i].near_t = now;
    if (st == 10u) return 1;
    if (svwg_floor(i, e, now)) { svwg[i].hero = want; svwg[i].eng_t = svwg[i].near_t = now; svwg_engage(c, e, want); return 1; }
    /* his hero: given once; changed only out of the pass */
    if (fresh || ((MEM32(c + 0x98u) != want || svwg[i].hero != want) && st != 3u && st != 4u && now - svwg[i].eng_t >= 1500u)) {
        svwg[i].hero = want; svwg[i].eng_t = now; svwg_engage(c, e, want); return 1; }
    if (MEM32(c + 0x98u) == want && MEM32(c + 0xACu) != 3u) { MEM32(c + 0xACu) = 3u; ++svwg_mode; }
    if (bd > 10.0f) { MEM32(c + 0x30u) &= ~(1u << 10); MEM32(c + 0x38u) &= ~(1u << 10); }  /* no guard far from a hero: it bit the air at 74 u */
    seen = vs_ray(MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u) + 2.0f, MEMF(want + 0xF0u), MEMF(want + 0xF4u), MEMF(want + 0xF8u) + 2.0f) > 0.97f;
    /* (v4) the charge does not stop at the hero: measured, it ran on 80 u past him. Once he has gone by (2.5 u farther than his nearest)
     * or the floor ends ahead, he bites and turns */
    if (st == 3u) {
        float px = MEMF(e + 0xF0u), py = MEMF(e + 0xF4u); int edge;
        if (bd < svwg[i].dmin) svwg[i].dmin = bd;
        if (now - svwg[i].at_t >= 100u) { float vx = px - svwg[i].x, vy = py - svwg[i].y, v = sqrtf(vx * vx + vy * vy);
            if (now - svwg[i].at_t < 400u && v > 0.2f && v < 8.0f) { svwg[i].vx = vx / v; svwg[i].vy = vy / v; } else svwg[i].vx = svwg[i].vy = 0.0f;
            svwg[i].x = px; svwg[i].y = py; svwg[i].at_t = now; }
        edge = (svwg[i].vx != 0.0f || svwg[i].vy != 0.0f) && bd > 4.0f && vs_union_walk(px + 5.0f * svwg[i].vx, py + 5.0f * svwg[i].vy) != 1;
        if ((bd > svwg[i].dmin + 2.5f || edge) && now - svwg[i].cut_t >= 500u) {
            svwg[i].cut_t = now; ++svwg_past; svwg_in(c, 0x16u);
            if (log && (svwg_past <= 40u || svwg_past % 25u == 0)) tt_dbg("[SVWARG] t %u %08X charge over at %.1f u (nearest %.1f, edge %d): bites and turns, n %u\n", now, e, bd, svwg[i].dmin, edge, svwg_past); }
    }
    if ((st == 2u || st == 3u) && (!seen || bd > 45.0f) && now - svwg[i].st_t >= 300u && now - svwg[i].cut_t >= 700u) {   /* (v5) a charge at a hero he cannot see goes nowhere: back to the path */
        svwg[i].cut_t = now; ++svwg_blind; svwg_in(c, st == 2u ? 5u : 0x16u); }
    if (st == 5u) {
        uint32_t in = now - svwg[i].st_t; float px = MEMF(e + 0xF0u), py = MEMF(e + 0xF4u);
        if (now - svwg[i].at_t >= 100u) { float vx = px - svwg[i].x, vy = py - svwg[i].y, v = sqrtf(vx * vx + vy * vy);
            if (now - svwg[i].at_t < 400u && v > 0.2f && v < 8.0f) { svwg[i].vx = vx / v; svwg[i].vy = vy / v; } else svwg[i].vx = svwg[i].vy = 0.0f;
            svwg[i].x = px; svwg[i].y = py; svwg[i].at_t = now; }
        if ((svwg[i].vx != 0.0f || svwg[i].vy != 0.0f) && now - svwg[i].cut_t >= 600u && bd > 4.0f && seen
            && (vs_union_walk(px + 5.0f * svwg[i].vx, py + 5.0f * svwg[i].vy) != 1 || vs_union_walk(px + 9.0f * svwg[i].vx, py + 9.0f * svwg[i].vy) != 1)) {
            svwg[i].cut_t = now; ++svwg_edge; svwg_in(c, 0x1Eu);
            if (log && (svwg_edge <= 40u || svwg_edge % 25u == 0)) tt_dbg("[SVWARG] t %u %08X at %.1f %.1f, no floor ahead: turns at %.1f u (n %u)\n", now, e, px, py, bd, svwg_edge); }
        if (!seen || bd > 45.0f) {   /* too far, or a wall between: he runs to him by the path */
            if (now - svwg[i].way_t >= 1500u) { svwg[i].way_t = now; ++svwg_way; svai_walk(c, e, want); MEM32(c + 0xACu) = 3u; }
            if (in >= 9000u && now - svwg[i].cut_t >= 3000u) { svwg[i].cut_t = now; ++svwg_cut; svwg_in(c, 0x1Eu); }
        } else if ((bd > 11.0f || in >= 800u) && (bd > 4.0f || in >= 1500u) && now - svwg[i].cut_t >= 300u) {   /* (v5) 800 ms: he kept off 4.6 s a time, a bite each 10 s */
            svwg[i].cut_t = now; ++svwg_cut; svwg_in(c, 0x1Eu);
            if (log && (svwg_cut <= 40u || svwg_cut % 25u == 0)) tt_dbg("[SVWARG] t %u %08X ran on %u ms to %.1f u: turns (order %08X, n %u)\n", now, e, in, bd, MEM32(c + 8u), svwg_cut);
        }
    }
    /* turned round, or idle: he goes, if nothing sent him in 0.9 s */
    if ((st == 11u || st <= 1u) && now - svwg[i].st_t >= 900u && now - svwg[i].go_t >= 300u) {
        svwg[i].go_t = now; ++svwg_go;
        if (log && (svwg_go <= 30u || svwg_go % 50u == 0)) tt_dbg("[SVWARG] t %u %08X state %u waits %u ms at %.1f u (seen %d, inputs %08X:%08X, bands %.1f %.1f %.1f %.1f %.1f, side %u): sent, n %u\n", now, e, st,
            now - svwg[i].st_t, bd, seen, MEM32(c + 0x34u), MEM32(c + 0x30u), MEMF(e + 0x318u), MEMF(e + 0x320u), MEMF(e + 0x324u), MEMF(e + 0x328u), MEMF(e + 0x32Cu), MEM32(want + 0x114u), svwg_go);
        svwg_in(c, 4u); svwg_in(c, 0x27u); svwg_in(c, 6u); svwg_in(c, 0x0Du);
    }
    if (st == 3u && now - svwg[i].st_t >= 3500u && now - svwg[i].cut_t >= 1000u) { svwg[i].cut_t = now; svwg_in(c, 0x16u); }   /* a charge that never arrives */
    /* lost: nowhere near his hero for 6 s, or 3 s in a state that waits */
    if (now - svwg[i].eng_t >= 3000u && (now - svwg[i].near_t >= 12000u || ((st == 8u || st == 16u) && now - svwg[i].st_t >= 3000u))) {
        svwg[i].eng_t = now; ++svwg_lost; svwg_engage(c, e, want); }
    if (now - svwg_say >= 10000u) { svwg_say = now;
        tt_dbg("[SVWARG] wave %d charges %u bites %u, past him %u, turned back %u (edge %u), sent %u, by the path %u, mode %u, set on %u (lost %u), blind charges ended %u\n", sv_wave, svwg_charges, svwg_bites, svwg_past, svwg_cut, svwg_edge, svwg_go, svwg_way, svwg_mode, svwg_eng, svwg_lost, svwg_blind); }
    return 1;
}

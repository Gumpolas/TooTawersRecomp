/* (SPAWNSCORE, 2026-12-22) the horde's site was the FIRST one that passed. In the t5-t8 runs most of a wave came from the same few
 * places on one side of the hero. Now up to 8 that pass are gathered and the best is taken:
 *   side:     +25 if nobody came from that side (45 degrees each way) in 20 s, -20 for each that did in 15 s (at most -60)
 *   used:     -25 within 14 u of a site of the last 8 s
 *   death:    -40 within 10 u of an orc slain in the last 10 s
 *   company:  +10 for each live orc within 20 u, at most +20
 *   the walk: +30 if his way to the hero is under 65 u (some 10 s), -30 past 100 u, -60 if the flood does not get there
 * plus 0-12 of chance. The tests each site must pass do not change. TT_VS_OLDSPAWNSCORE=1: the first. Log [SPAWNSCORE] */
static struct { float x, y, a; uint32_t t; } svss_in[16], svss_dead[16];
static unsigned svss_nin, svss_ndead, svss_picks, svss_cands, svss_sec[8];
static int svss_on(void) { static int v = -1; if (v < 0) { const char *s = getenv("TT_VS_OLDSPAWNSCORE"); v = !(s && atoi(s) == 1); tt_dbg("[SPAWNSCORE] %s\n", v ? "on" : "off (TT_VS_OLDSPAWNSCORE)"); } return v; }
static void svss_death(uint32_t e)
{
    unsigned k; if (!coop_va_ok(e, 0x100u)) return;
    k = svss_ndead++ & 15u; svss_dead[k].x = MEMF(e + 0xF0); svss_dead[k].y = MEMF(e + 0xF4); svss_dead[k].t = coop_now() | 1u;
}
static void svss_note(const float *p, const float *hq)
{
    unsigned k = svss_nin++ & 15u; float a = atan2f(p[1] - hq[1], p[0] - hq[0]); int s = (int)((a + 3.14159265f) * 1.27323954f) & 7;
    svss_in[k].x = p[0]; svss_in[k].y = p[1]; svss_in[k].a = a; svss_in[k].t = coop_now() | 1u; ++svss_sec[s];
}
static float svss_way(const float *p, int who)   /* the walk from there to him in u over his flood; -1 none, -2 not known */
{
    int r = sv_f4h_reach(p, who), c, w; uint32_t q = who >= 0 && who < 2 ? sv_f4h[who].q : 0; float sz;
    if (r < 0 || !vs_pm_ok(q) || !sv_f4h[who].d) return -2.0f;
    if (r == 0) return -1.0f;
    sz = (float)(int32_t)MEM32(q + 0x68);
    c = (int)floorf((p[0] - MEMF(q + 0x48)) / sz); w = (int)floorf((p[1] - MEMF(q + 0x4C)) / sz);
    return 0.85f * sz * (float)sv_f4h[who].d[w * (int)MEM32(q + 0x70) + c];   /* (four-way steps: 0.85 of them) */
}
/* (WARGWAY, 2026-12-22) his 26th round: 5 kills of 26. A warg runs in a straight line, does not climb down a ledge nor go round a wall:
 * those put on a ledge 105-128 u off never came. In a round of wargs a site with open floor all the way to the hero is worth 40, one
 * without costs 30, and 40-75 u is his distance. And where the walk is not known (the hero on another pathmap: always, in that
 * run) the straight line says something: under 70 u +15, past 90 -30, 8 u over or under him -25, +20 if the other hero's
 * walk is known and short. TT_VS_OLDWARGWAY=1: as before */
static int sv50r_want(uint32_t now);
static unsigned svss_open, svss_shut;
static int svss_wway_on(void) { static int v = -1; if (v < 0) { const char *s = getenv("TT_VS_OLDWARGWAY"); v = !(s && atoi(s) == 1); } return v; }
static int svss_warg_turn(void) { return svss_wway_on() && sv50r_on() && sv50r_want(coop_now()) == 9; }
static int svss_line(const float *p, const float *hq)   /* open floor all along */
{
    float dx = hq[0] - p[0], dy = hq[1] - p[1], d = sqrtf(dx * dx + dy * dy); int i, n = (int)(d / 3.0f);
    if (fabsf(hq[2] - p[2]) > 5.0f) return 0;
    for (i = 1; i < n; i++) if (vs_union_walk(p[0] + dx * (float)i / (float)n, p[1] + dy * (float)i / (float)n) != 1) return 0;
    return vs_ray(p[0], p[1], p[2] + 2.0f, hq[0], hq[1], hq[2] + 2.0f) > 0.97f;
}
static float svss_score(const float *p, const float *hq, int who, float *way)
{
    uint32_t now = coop_now(); float s = (float)((svss_cands * 2654435761u) >> 22) * (12.0f / 1024.0f), a = atan2f(p[1] - hq[1], p[0] - hq[0]), dx, dy, d; int k, same = 0, late = 0, used = 0, dead = 0, near = 0;
    ++svss_cands;
    for (k = 0; k < 16; k++) {
        if (svss_in[k].t && now - svss_in[k].t < 20000u) {
            d = fabsf(a - svss_in[k].a); if (d > 3.14159265f) d = 6.2831853f - d;
            if (d < 0.785f) { late = 1; if (now - svss_in[k].t < 15000u) same++; }
            dx = p[0] - svss_in[k].x; dy = p[1] - svss_in[k].y;
            if (now - svss_in[k].t < 8000u && dx * dx + dy * dy < 196.0f) used = 1; }
        if (svss_dead[k].t && now - svss_dead[k].t < 10000u) { dx = p[0] - svss_dead[k].x; dy = p[1] - svss_dead[k].y; if (dx * dx + dy * dy < 100.0f) dead = 1; }
    }
    for (k = 0; k < sv_nf && near < 2; k++) { uint32_t e = sv_f[k].e; if (!coop_va_ok(e, 0x500u) || (int32_t)MEM32(e + 0x2FC) <= 0 || MEMF(e + 0xF8) < -100.0f) continue;
        dx = p[0] - MEMF(e + 0xF0); dy = p[1] - MEMF(e + 0xF4); if (dx * dx + dy * dy < 400.0f) near++; }
    s += late ? 0.0f : 25.0f; s -= same > 3 ? 60.0f : 20.0f * (float)same;
    if (used) s -= 25.0f; if (dead) s -= 40.0f; s += 10.0f * (float)near;
    *way = svss_way(p, who);
    if (*way == -1.0f) s -= 60.0f; else if (*way >= 0.0f && *way < 65.0f) s += 30.0f; else if (*way > 100.0f) s -= 30.0f;
    if (svll_now()) { if (*way >= 0.0f && *way < 55.0f) s += 30.0f; dx = p[0] - hq[0]; dy = p[1] - hq[1]; if (dx * dx + dy * dy < 3600.0f) s += 20.0f; }   /* (SVLULL) */
    if (svss_wway_on()) {
        dx = p[0] - hq[0]; dy = p[1] - hq[1]; d = sqrtf(dx * dx + dy * dy);
        if (*way == -2.0f) { float o = coop_va_ok(sv_hero(who ^ 1), 0x500u) ? svss_way(p, who ^ 1) : -2.0f;
            s += d < 70.0f ? 15.0f : d > 90.0f ? -30.0f : 0.0f; if (o >= 0.0f && o < 65.0f) s += 20.0f; if (fabsf(p[2] - hq[2]) > 8.0f) s -= 25.0f; }
        if (svss_warg_turn()) { if (svss_line(p, hq)) { s += 40.0f; ++svss_open; } else { s -= 30.0f; ++svss_shut; } if (d >= 40.0f && d <= 75.0f) s += 15.0f; }
    }
    return s;
}

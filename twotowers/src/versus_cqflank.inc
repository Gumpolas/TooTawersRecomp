/* (CQFLANK) Conquest on the walked-graph arenas (Deeping Wall 9, Breached Wall 10, Hornburg Courtyard 11): two routes
 * where the graph has them, and defenders for a threatened flag.
 *  - Plan, once per load after cq48_prepare: for each point and side, the primary route is the graph's own (cq48_next from
 *    the side's base); the second is a Dijkstra where the nodes within R of the primary's middle (more than 12 u from
 *    either end) cost x8, R tried 12, 14, 10, 8 u. Kept only if its true length is <= 135 % of the primary and >= 20 u
 *    of it stay >= 12 u from every primary node (cqflank_offline.py: Wall A/C, Breach B for Rohan, Courtyard A/C).
 *  - Marches: a soldier picks the second route only while >= 3 of his side march to that point by the first, never more
 *    than a third of them by the second (occupancy), never under player 1's CQ9U order to that point, not within 25 u
 *    of the point, and only if his own way by it is <= 135 % of the first. Kept 8 s (hysteresis), then picked again.
 *  - Defence: a point of the side with foes on it and no defender: up to 3 (1 per foe) of the nearest free soldiers
 *    (not fighting in the last 4 s, not held at base, not P1's party) walk to it, re-sent every 3 s, while the threat lasts,
 *    20 s at most; cq14ae_other_order keeps the planner from taking them back meanwhile.
 * TT_VS_OLDCQFLANK=1: off, the old single route and no reserve. Log [CQFLANK] (plan always; decisions with TT_VS_CQLOG
 * or the first 60; a stats line every 60 s). */
static int cqf_on(void)
{ static int v = -1; if (v < 0) v = getenv("TT_VS_OLDCQFLANK") == NULL; return v && cq48_graph != NULL; }
static int cqf_next[3][2][CQ48_MAXN];
static float cqf_dist[3][2][CQ48_MAXN];
static unsigned char cqf_pen[CQ48_MAXN], cqf_seen[CQ48_MAXN];
static int cqf_ok[3][2];
static float cqf_l1[3][2], cqf_l2[3][2];
static struct { uint32_t e, name, since, seen; int point, side, alt, switches; } cqf_act[COOP_MAXCHARS];
static struct { uint32_t e, name, until, sent; int point; } cqf_def[12];
static struct { uint32_t start, covered; int foes, reserved; } cqf_threat[2][CQ_MAXPTS];
static unsigned cqf_n_alt, cqf_n_prim, cqf_n_9u, cqf_n_near, cqf_n_cost, cqf_n_quota, cqf_n_switch, cqf_n_kept;
static unsigned cqf_n_threat, cqf_n_cover12, cqf_n_uncover, cqf_n_reserve;
static uint32_t cqf_stat_t;
static int cqf_log(void) { static int n; return getenv("TT_VS_CQLOG") || n++ < 60; }
static int cqr_post_pick(uint32_t e, int point, uint32_t now, const int **nx, const float **ds);   /* (CQROLES) versus_cqroles.inc */

static void cqf_dijkstra(int goal, float *dist, int *next)
{
    int i, j, n = cq48_graph->n;
    for (i = 0; i < n; ++i) { dist[i] = 1e30f; next[i] = -1; cqf_seen[i] = 0; }
    dist[goal] = 0.0f; next[goal] = goal;
    for (i = 0; i < n; ++i) {
        int u = -1; float best = 1e30f;
        for (j = 0; j < n; ++j) if (!cqf_seen[j] && dist[j] < best) { best = dist[j]; u = j; }
        if (u < 0) break;
        cqf_seen[u] = 1;
        for (j = 0; j < cq48_graph->nodes[u].count; ++j) {
            int v = cq48_graph->edges[cq48_graph->nodes[u].first + j];
            float d = best + sqrtf(cq29_d2(cq48_graph->nodes[u].p, cq48_graph->nodes[v].p)) * (cqf_pen[v] ? 8.0f : 1.0f);
            if (d < dist[v]) { dist[v] = d; next[v] = u; }
        }
    }
}
/* the true length from node a along a next table to goal; <0: no way (or a loop) */
static float cqf_walk(const int *next, int a, int goal, int *nodes, int max)
{
    float len = 0.0f; int k = 0, u = a;
    while (u != goal) {
        int v = next[u];
        if (v < 0 || v == u || k >= 600) return -1.0f;
        if (nodes && k < max) nodes[k] = u;
        len += sqrtf(cq29_d2(cq48_graph->nodes[u].p, cq48_graph->nodes[v].p)); u = v; ++k;
    }
    if (nodes && k < max) nodes[k] = goal;
    return len;
}
static void cqf_prepare(uint32_t now)
{
    static int prim[600], alt[600]; static float radius[4] = { 12.0f, 14.0f, 10.0f, 8.0f };
    int point, side, i, j, r;
    memset(cqf_ok, 0, sizeof cqf_ok); memset(cqf_act, 0, sizeof cqf_act); memset(cqf_def, 0, sizeof cqf_def);
    memset(cqf_threat, 0, sizeof cqf_threat);
    if (!cqf_on()) { if (cq48_graph) tt_dbg("[CQFLANK] off (TT_VS_OLDCQFLANK)\n"); return; }
    for (point = 0; point < cq45_npoints() && point < 3; ++point) for (side = 0; side < 2; ++side) {
        int goal = cq48_goal[point], start, np, na; float l1, l2 = -1.0f, sep = 0.0f, stretch = 0.0f, used = 0.0f;
        const float *base = cq29_bases[side ? 0 : 1];
        if (goal < 0) continue;
        start = cq48_nearest(base, cq48_component);
        if (start < 0 || cq48_distance[point][start] >= 1e29f) continue;
        memset(prim, 0xFF, sizeof prim);
        l1 = cqf_walk(cq48_next[point], start, goal, prim, 600);
        if (l1 <= 0.0f) continue;
        for (np = 0; np < 600 && prim[np] >= 0; ++np) {}
        for (r = 0; r < 4 && !cqf_ok[point][side]; ++r) {
            float best_run = 0.0f, run = 0.0f, maxsep = 0.0f, prevfar = 0.0f;
            for (i = 0; i < cq48_graph->n; ++i) {
                cqf_pen[i] = 0;
                for (j = 0; j < np; ++j) {
                    const float *m = cq48_graph->nodes[prim[j]].p;
                    if (cq29_d2(m, cq48_graph->nodes[start].p) <= 144.0f || cq29_d2(m, cq48_graph->nodes[goal].p) <= 144.0f) continue;
                    { float dx = cq48_graph->nodes[i].p[0] - m[0], dy = cq48_graph->nodes[i].p[1] - m[1], dz = cq48_graph->nodes[i].p[2] - m[2];
                      if (dx * dx + dy * dy + dz * dz < radius[r] * radius[r]) { cqf_pen[i] = 1; break; } }
                }
            }
            cqf_dijkstra(goal, cqf_dist[point][side], cqf_next[point][side]);
            memset(alt, 0xFF, sizeof alt);
            l2 = cqf_walk(cqf_next[point][side], start, goal, alt, 600);
            if (l2 <= 0.0f) continue;
            for (na = 0; na < 600 && alt[na] >= 0; ++na) {
                float far = 1e30f;
                for (j = 0; j < np; ++j) {
                    const float *a = cq48_graph->nodes[alt[na]].p, *b = cq48_graph->nodes[prim[j]].p;
                    float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2], d = dx * dx + dy * dy + dz * dz;
                    if (d < far) far = d;
                }
                far = sqrtf(far); if (far > maxsep) maxsep = far;
                if (na > 0) {
                    float seg = sqrtf(cq29_d2(cq48_graph->nodes[alt[na - 1]].p, cq48_graph->nodes[alt[na]].p));
                    run = far >= 12.0f && prevfar >= 12.0f ? run + seg : 0.0f;
                    if (run > best_run) best_run = run;
                }
                prevfar = far;
            }
            sep = maxsep; stretch = best_run; used = radius[r];
            if (l2 <= l1 * 1.35f && best_run >= 20.0f) cqf_ok[point][side] = 1;
        }
        cqf_l1[point][side] = l1; cqf_l2[point][side] = l2;
        tt_dbg("[CQFLANK] plan t %u arena %u point %c side %d primary %.1f u alt %.1f u (%+.0f%%) sep %.1f stretch %.1f radius %.0f -> %s\n",
            now, MEM32(0x1BB2A4u), 'A' + point, side, l1, l2, l2 > 0.0f ? 100.0f * (l2 / l1 - 1.0f) : 0.0f, sep, stretch, used,
            cqf_ok[point][side] ? "two routes" : "one route");
    }
}
static int cqf_side(uint32_t e) { return cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1; }
static int cqf_fighting(uint32_t e, uint32_t now)
{ int i; for (i = 0; i < 256; ++i) if (cq_orders[i].actor == e) return now - cq_orders[i].time < 4000u; return 0; }
/* cq48_route, for a soldier (not the CPU's P1 waypoint): the next-hop and distance tables of his route */
static void cqf_pick(uint32_t e, int point, uint32_t now, const int **nx, const float **ds)
{
    int i, slot = -1, side, node, alt = 0, prim_n = 0, alt_n = 0; const char *why = "quota";
    float here[3], d1, d2;
    if (cqr_post_pick(e, point, now, nx, ds)) return;   /* (CQROLES) an archer's post comes first */
    if (!cqf_on() || point < 0 || point >= 3 || (side = cqf_side(e)) < 0 || !cqf_ok[point][side]) return;
    for (i = 0; i < COOP_MAXCHARS; ++i) {
        if (cqf_act[i].e == e && cqf_act[i].name == MEM32(e + 0x18u)) { slot = i; break; }
        if (slot < 0 && (!cqf_act[i].e || now - cqf_act[i].seen > 15000u)) slot = i;
    }
    if (slot < 0) return;
    if (cqf_act[slot].e != e || cqf_act[slot].name != MEM32(e + 0x18u)) {
        memset(&cqf_act[slot], 0, sizeof cqf_act[slot]);
        cqf_act[slot].e = e; cqf_act[slot].name = MEM32(e + 0x18u); cqf_act[slot].point = -1;
    }
    cqf_act[slot].seen = now;
    if (cqf_act[slot].point == point && now - cqf_act[slot].since < 8000u) {   /* hysteresis */
        if (cqf_act[slot].alt) { *nx = cqf_next[point][side]; *ds = cqf_dist[point][side]; }
        return;
    }
    if (cqf_act[slot].point >= 0 && cqf_act[slot].point != point) { ++cqf_act[slot].switches; ++cqf_n_switch; }
    sv26_xyz26(e, here); node = cq48_nearest(here, cq48_component);
    for (i = 0; i < COOP_MAXCHARS; ++i)
        if (i != slot && cqf_act[i].e && cqf_act[i].point == point && cqf_act[i].side == side && now - cqf_act[i].seen < 6000u) {
            if (cqf_act[i].alt) ++alt_n; else ++prim_n;
        }
    d1 = node >= 0 ? cqf_walk(cq48_next[point], node, cq48_goal[point], NULL, 0) : -1.0f;
    d2 = node >= 0 ? cqf_walk(cqf_next[point][side], node, cq48_goal[point], NULL, 0) : -1.0f;
    if (cq9u_on() && cq9u_point == point && (int32_t)(now - cq9u_until) < 0 && side == (cq_player_villain() ? 0 : 1)) { why = "cq9u"; ++cqf_n_9u; }
    else if (node < 0 || d1 < 0.0f || d1 < 25.0f) { why = "near"; ++cqf_n_near; }
    else if (d2 < 0.0f || d2 > d1 * 1.35f) { why = "cost"; ++cqf_n_cost; }
    else if (prim_n >= 3 && 3 * (alt_n + 1) <= prim_n + alt_n + 1) { alt = 1; why = "congested"; }
    else ++cqf_n_quota;
    cqf_act[slot].point = point; cqf_act[slot].side = side; cqf_act[slot].alt = alt; cqf_act[slot].since = now;
    if (alt) { ++cqf_n_alt; *nx = cqf_next[point][side]; *ds = cqf_dist[point][side]; } else ++cqf_n_prim;
    if (cqf_log()) tt_dbg("[CQFLANK] t %u actor %08X point %c side %d route %s cost %.1f vs %.1f marching %d+%d reason %s\n",
        now, e, 'A' + point, side, alt ? "second" : "primary", alt ? d2 : d1, alt ? d1 : d2, prim_n, alt_n, why);
}
static int cqf_defending(uint32_t e, uint32_t now)
{
    int k; if (!cqf_on()) return 0;
    for (k = 0; k < 12; ++k) if (cqf_def[k].e == e && cqf_def[k].name == MEM32(e + 0x18u) && (int32_t)(now - cqf_def[k].until) < 0) return 1;
    return 0;
}
static void cqf_frame(uint32_t now)   /* cq33_frame, after the planner: the reserve for a threatened flag, and the stats */
{
    int side, point, i, k;
    if (!cqf_on() || !cq_on() || !cq29_enabled || cq29_winner) return;
    for (side = 0; side < 2; ++side) for (point = 0; point < cq45_npoints() && point < CQ_MAXPTS; ++point) {
        int own = side ? 1 : -1, foes = side ? cq29_points[point].v : cq29_points[point].h, mine = side ? cq29_points[point].h : cq29_points[point].v;
        int want, have = 0;
        if (cq29_points[point].owner != own || foes <= 0) {   /* no threat (any more) */
            if (cqf_threat[side][point].start) {
                for (k = 0; k < 12; ++k) if (cqf_def[k].e && cqf_def[k].point == point && cqf_side(cqf_def[k].e) == side) cqf_def[k].e = 0;
                if (cqf_log()) tt_dbg("[CQFLANK] t %u threat point %c side %d over after %u ms covered %s\n", now, 'A' + point, side,
                    now - cqf_threat[side][point].start, cqf_threat[side][point].covered ? "yes" : "no");
                if (!cqf_threat[side][point].covered) ++cqf_n_uncover;
            }
            cqf_threat[side][point].start = 0; continue;
        }
        if (!cqf_threat[side][point].start) {
            cqf_threat[side][point].start = now ? now : 1u; cqf_threat[side][point].covered = 0; cqf_threat[side][point].reserved = 0; ++cqf_n_threat;
            if (cqf_log()) tt_dbg("[CQFLANK] t %u threat point %c side %d foes %d defenders %d\n", now, 'A' + point, side, foes, mine);
        }
        if (mine > 0 && !cqf_threat[side][point].covered) {
            cqf_threat[side][point].covered = now - cqf_threat[side][point].start + 1u;
            if (cqf_threat[side][point].covered <= 12000u) ++cqf_n_cover12;
            if (cqf_log()) tt_dbg("[CQFLANK] t %u threat point %c side %d covered after %u ms (reserve %d)\n", now, 'A' + point, side,
                cqf_threat[side][point].covered - 1u, cqf_threat[side][point].reserved);
        }
        if (mine > 0 || now - cqf_threat[side][point].start > 20000u) continue;
        want = foes > 3 ? 3 : foes;
        for (k = 0; k < 12; ++k) if (cqf_def[k].e && cqf_def[k].point == point && (int32_t)(now - cqf_def[k].until) < 0 && cqf_side(cqf_def[k].e) == side) {
            uint32_t e = cqf_def[k].e; float p[3];
            if (!cq_alive(e) || cqf_def[k].name != MEM32(e + 0x18u)) { cqf_def[k].e = 0; continue; }
            ++have;
            if (now - cqf_def[k].sent >= 3000u && !cqf_fighting(e, now) && cq48_route(e, point, now, p, 0) && cq33_move(e, p)) cqf_def[k].sent = now;
        }
        while (have < want) {
            uint32_t best = 0; float bd = 1e30f, p[3];
            for (i = 0; i < coop_nchars; ++i) {
                uint32_t e = coop_chars[i]; float q[3], d;
                if (!cq_soldier(e, side) || !cq_alive(e) || cq_party_actor(e) || cqf_fighting(e, now) || cqw_held(e, now)
                    || cqf_defending(e, now) || cq29_in(e, point) || coop_boss_kind(e)) continue;
                sv26_xyz26(e, q); d = cq29_d2(q, cq29_points[point].p);
                if (d < bd && d < 120.0f * 120.0f) { bd = d; best = e; }
            }
            if (!best) break;
            for (k = 0; k < 12 && cqf_def[k].e && (int32_t)(now - cqf_def[k].until) < 0; ++k) {}
            if (k == 12) break;
            cqf_def[k].e = best; cqf_def[k].name = MEM32(best + 0x18u); cqf_def[k].point = point;
            cqf_def[k].until = cqf_threat[side][point].start + 20000u; cqf_def[k].sent = 0;
            if (cq48_route(best, point, now, p, 0) && cq33_move(best, p)) cqf_def[k].sent = now;
            ++have; ++cqf_threat[side][point].reserved; ++cqf_n_reserve;
            if (cqf_log()) tt_dbg("[CQFLANK] t %u reserve %08X side %d defends %c (%.0f u) sent %d\n", now, best, side, 'A' + point, sqrtf(bd), cqf_def[k].sent != 0);
        }
    }
    if (now - cqf_stat_t >= 60000u) {
        int actors = 0, sw = 0;
        cqf_stat_t = now;
        for (i = 0; i < COOP_MAXCHARS; ++i) if (cqf_act[i].e) { ++actors; sw += cqf_act[i].switches; }
        tt_dbg("[CQFLANK] stats t %u routes second %u primary %u (cq9u %u near %u cost %u quota %u) target_switches %d actors %d threats %u covered<=12s %u uncovered %u reserved %u\n",
            now, cqf_n_alt, cqf_n_prim, cqf_n_9u, cqf_n_near, cqf_n_cost, cqf_n_quota, sw, actors, cqf_n_threat, cqf_n_cover12, cqf_n_uncover, cqf_n_reserve);
    }
}

/* (CQROLES) Conquest roles on the walked-graph arenas (9, 10, 11; Amon Hen's director moves nobody through cq33_move):
 *  A  posts: per point and side, a graph node 12-22 u from the flag (XY), 1-4 u above it, in sight of it, on the side's
 *     approach; an archer marching to that flag walks there instead (2 at most per post) and IA4 shoots from it. Held up
 *     to 45 s, then the flag itself for 30 s. Log at release: time held, a rival in range seen, a blow landed (G3A).
 *  R  retreat: a soldier at <= 25 % health walks to a flag of his side with no foe on it (>= 15 u away), 8 s, then the
 *     planner again; never the last defender of a contested flag, nor one inside a disputed flag, at most 1/4 of his
 *     side alive, once per 30 s. Cancelled by a fight begun meanwhile, a counterattack/hunt order, or the haven contested.
 *  C  captain: CQ13H's hero of each side shares his rival (or his flag) with 2-3 free soldiers within 25 u for 12 s,
 *     renewed while he lives; above the flag march, below player 1's orders (CQ9U: off for that side meanwhile).
 * TT_VS_OLDCQROLES=1: all off; TT_VS_OLDCQROLESA / R / C: one part off. Log [CQROLES] (who wins the arbitration too). */
static int cqr_part(int k)
{
    static int v[3] = { -1, -1, -1 }; static const char *n[3] = { "TT_VS_OLDCQROLESA", "TT_VS_OLDCQROLESR", "TT_VS_OLDCQROLESC" };
    if (v[k] < 0) v[k] = !getenv("TT_VS_OLDCQROLES") && !getenv(n[k]);
    return v[k] && cq48_graph != NULL;
}
static int cqr_log(void) { static int n; return getenv("TT_VS_CQLOG") || n++ < 120; }
static int cqr_post[3][2];
static int cqr_pnext[3][2][CQ48_MAXN];
static float cqr_pdist[3][2][CQ48_MAXN];
static struct { uint32_t e, name, seen, arrived, h0, rest_until; int point, side, saw, hits_slot; } cqr_arch[48];
static struct { uint32_t e, name, start, until, sent, last; int point, side; } cqr_ret[64];
static struct { uint32_t e[3], name[3], until, rival, sent, cap, capname; int point; } cqr_cap[2];
static unsigned cqr_n_post, cqr_n_post_hit, cqr_n_post_seen, cqr_n_ret, cqr_n_ret_done, cqr_n_ret_cancel, cqr_n_cap, cqr_n_cap_end, cqr_n_cap_9u;
static uint32_t cqr_stat_t;

static void cqr_prepare(uint32_t now)
{
    int point, side, i, j;
    memset(cqr_post, 0xFF, sizeof cqr_post); memset(cqr_arch, 0, sizeof cqr_arch); memset(cqr_ret, 0, sizeof cqr_ret);
    memset(cqr_cap, 0, sizeof cqr_cap);
    if (!cqr_part(0)) return;
    for (point = 0; point < cq45_npoints() && point < 3; ++point) for (side = 0; side < 2; ++side) {
        const float *c = cq29_points[point].p, *base = cq29_bases[side ? 0 : 1];
        int best = -1, tried = 0; float bs = 1e30f, *dist = cqr_pdist[point][side]; int *next = cqr_pnext[point][side];
        if (cq48_goal[point] < 0) continue;
        for (i = 0; i < cq48_graph->n; ++i) {
            const float *q = cq48_graph->nodes[i].p; float dx = q[0] - c[0], dy = q[1] - c[1], xy = sqrtf(dx * dx + dy * dy), dz = q[2] - c[2], s, g[3];
            if (cq48_graph->nodes[i].component != cq48_component || xy < 12.0f || xy > 22.0f || dz < 1.0f || dz > 4.0f) continue;
            if (cq48_distance[point][i] >= 60.0f) continue;   /* walkable to the flag, no long way round */
            s = sqrtf(cq29_d2(base, q)) - sqrtf(cq29_d2(base, c)) + 2.0f * fabsf(xy - 16.0f) - 3.0f * (dz > 3.0f ? 3.0f : dz);
            if (s >= bs || tried >= 200) continue;
            ++tried;
            memcpy(g, q, sizeof g);
            if (!sv26_ground26(g, 1.5f, 2.5f) || fabsf(g[2] - q[2]) > 1.0f) continue;
            if (vs_ray(q[0], q[1], q[2] + 1.5f, c[0], c[1], c[2] + 1.2f) < 0.97f) continue;
            bs = s; best = i;
        }
        if (best < 0) { tt_dbg("[CQROLES] post point %c side %d none (tried %d)\n", 'A' + point, side, tried); continue; }
        /* the way to the post, 80 u of graph around it */
        for (i = 0; i < cq48_graph->n; ++i) { dist[i] = 1e30f; next[i] = -1; cqf_seen[i] = 0; }
        dist[best] = 0.0f; next[best] = best;
        for (;;) {
            int u = -1; float b = 80.0f;
            for (j = 0; j < cq48_graph->n; ++j) if (!cqf_seen[j] && dist[j] < b) { b = dist[j]; u = j; }
            if (u < 0) break;
            cqf_seen[u] = 1;
            for (j = 0; j < cq48_graph->nodes[u].count; ++j) {
                int v = cq48_graph->edges[cq48_graph->nodes[u].first + j];
                float d = b + sqrtf(cq29_d2(cq48_graph->nodes[u].p, cq48_graph->nodes[v].p));
                if (d < dist[v]) { dist[v] = d; next[v] = u; }
            }
        }
        for (i = 0; i < cq48_graph->n; ++i) if (dist[i] > 80.0f) { dist[i] = 1e30f; next[i] = -1; }
        cqr_post[point][side] = best;
        tt_dbg("[CQROLES] post t %u point %c side %d node %d at %.1f %.1f %.1f flag %.1f u above %.1f walk %.1f\n", now, 'A' + point, side, best,
            cq48_graph->nodes[best].p[0], cq48_graph->nodes[best].p[1], cq48_graph->nodes[best].p[2],
            sqrtf((cq48_graph->nodes[best].p[0] - c[0]) * (cq48_graph->nodes[best].p[0] - c[0]) + (cq48_graph->nodes[best].p[1] - c[1]) * (cq48_graph->nodes[best].p[1] - c[1])),
            cq48_graph->nodes[best].p[2] - c[2], cq48_distance[point][best]);
    }
}
static int cqr_retreating(uint32_t e, uint32_t now)
{ int k; for (k = 0; k < 64; ++k) if (cqr_ret[k].e == e && cqr_ret[k].name == MEM32(e + 0x18u) && (int32_t)(now - cqr_ret[k].until) < 0) return 1; return 0; }
static int cqr_following(uint32_t e, uint32_t now)
{
    int s, k;
    for (s = 0; s < 2; ++s) if ((int32_t)(now - cqr_cap[s].until) < 0)
        for (k = 0; k < 3; ++k) if (cqr_cap[s].e[k] == e && cqr_cap[s].name[k] == MEM32(e + 0x18u)) return 1;
    return 0;
}
static int cqr_busy(uint32_t e, uint32_t now) { return (cqr_part(1) && cqr_retreating(e, now)) || (cqr_part(2) && cqr_following(e, now)); }
static void cqr_release(int k, uint32_t now, const char *why)
{
    int s = cqr_arch[k].hits_slot, hit = 0;
    if (cqr_arch[k].arrived) {
        if (s >= 0 && s < G3_N && g3_tab[s].e == cqr_arch[k].e && g3_tab[s].hit && g3_tab[s].hit != cqr_arch[k].h0 && (int32_t)(g3_tab[s].hit - cqr_arch[k].arrived) > 0) hit = 1;
        if (now - cqr_arch[k].arrived >= 10000u && cqr_arch[k].saw) { ++cqr_n_post_seen; cqr_n_post_hit += hit; }
        if (cqr_log()) tt_dbg("[CQROLES] t %u post release %08X point %c side %d held %u ms rival_in_range %d hit %d why %s\n", now, cqr_arch[k].e,
            'A' + cqr_arch[k].point, cqr_arch[k].side, now - cqr_arch[k].arrived, cqr_arch[k].saw, hit, why);
    }
    cqr_arch[k].rest_until = now + 30000u; cqr_arch[k].arrived = 0; cqr_arch[k].point = -1;
}
/* cqf_pick, first: an archer marching to a flag takes its post's tables near it. 1: tables replaced. */
static int cqr_post_pick(uint32_t e, int point, uint32_t now, const int **nx, const float **ds)
{
    int k, slot = -1, side, node, used = 0; float here[3];
    if (!cqr_part(0) || point < 0 || point >= 3 || !ia4_archer(e) || cqr_busy(e, now)) return 0;
    side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
    if (side < 0 || cqr_post[point][side] < 0) return 0;
    for (k = 0; k < 48; ++k) {
        if (cqr_arch[k].e == e && cqr_arch[k].name == MEM32(e + 0x18u)) { slot = k; break; }
        if (slot < 0 && (!cqr_arch[k].e || now - cqr_arch[k].seen > 15000u)) slot = k;
    }
    if (slot < 0) return 0;
    if (cqr_arch[slot].e != e || cqr_arch[slot].name != MEM32(e + 0x18u)) {
        if (cqr_arch[slot].e && cqr_arch[slot].arrived) cqr_release(slot, now, "gone");
        memset(&cqr_arch[slot], 0, sizeof cqr_arch[slot]);
        cqr_arch[slot].e = e; cqr_arch[slot].name = MEM32(e + 0x18u); cqr_arch[slot].point = -1; cqr_arch[slot].hits_slot = -1;
    }
    cqr_arch[slot].seen = now;
    if ((int32_t)(now - cqr_arch[slot].rest_until) < 0 && cqr_arch[slot].point < 0) return 0;   /* back to the flag a while */
    if (cqr_arch[slot].point >= 0 && cqr_arch[slot].point != point) cqr_release(slot, now, "new_flag");
    if (cqr_arch[slot].arrived && now - cqr_arch[slot].arrived >= 45000u) { cqr_release(slot, now, "time"); return 0; }
    sv26_xyz26(e, here); node = cq48_nearest(here, cq48_component);
    if (node < 0 || cqr_pdist[point][side][node] >= 1e29f) return 0;
    if (cqr_arch[slot].point < 0) {
        for (k = 0; k < 48; ++k) if (k != slot && cqr_arch[k].e && cqr_arch[k].point == point && cqr_arch[k].side == side && now - cqr_arch[k].seen < 6000u) ++used;
        if (used >= 2) return 0;
        cqr_arch[slot].point = point; cqr_arch[slot].side = side; cqr_arch[slot].arrived = 0; cqr_arch[slot].saw = 0;
        if (cqr_log()) tt_dbg("[CQROLES] t %u post take %08X %s point %c side %d walk %.1f\n", now, e, coop_nm(e), 'A' + point, side, cqr_pdist[point][side][node]);
    }
    if (!cqr_arch[slot].arrived && cq29_d2(here, cq48_graph->nodes[cqr_post[point][side]].p) <= 6.25f) {
        cqr_arch[slot].arrived = now ? now : 1u; ++cqr_n_post;
        if (!getenv("TT_VS_OLDG3A")) { cqr_arch[slot].hits_slot = g3_slot(e); cqr_arch[slot].h0 = g3_tab[cqr_arch[slot].hits_slot].hit; }
        if (cqr_log()) tt_dbg("[CQROLES] t %u post held %08X point %c side %d\n", now, e, 'A' + point, side);
    }
    *nx = cqr_pnext[point][side]; *ds = cqr_pdist[point][side];
    return 1;
}
static int cqr_fight_since(uint32_t e, uint32_t t)
{ int i; for (i = 0; i < 256; ++i) if (cq_orders[i].actor == e) return (int32_t)(cq_orders[i].time - t) > 0; return 0; }
static void cqr_frame(uint32_t now)   /* cq33_frame, next to cqf_frame */
{
    static uint32_t last1, last3; int i, k, side;
    if (!cq_on() || !cq29_enabled || cq29_winner || cq48_graph == NULL) return;
    if (cqr_part(0) && now - last1 >= 1000u) {   /* A: a rival in range while at the post; the dead let go */
        for (k = 0; k < 48; ++k) if (cqr_arch[k].e && cqr_arch[k].arrived) {
            uint32_t e = cqr_arch[k].e, r; float d2;
            if (!cq_alive(e) || cqr_arch[k].name != MEM32(e + 0x18u)) { cqr_release(k, now, "dead"); cqr_arch[k].e = 0; continue; }
            r = cq_nearest(e, cqr_arch[k].side, &d2);
            if (r && ia4_in_range(e, r)) cqr_arch[k].saw = 1;
        }
    }
    if (cqr_part(1) && now - last1 >= 1000u) {   /* R */
        int alive[2] = { 0, 0 }, going[2] = { 0, 0 };
        for (i = 0; i < coop_nchars; ++i) { uint32_t e = coop_chars[i]; if (cq_soldier(e, 0)) ++alive[0]; else if (cq_soldier(e, 1)) ++alive[1]; }
        for (k = 0; k < 64; ++k) if (cqr_ret[k].e && (int32_t)(now - cqr_ret[k].until) < 0) {
            uint32_t e = cqr_ret[k].e; const char *why = NULL; int sd = cqr_ret[k].side, pt = cqr_ret[k].point;
            int foes = sd ? cq29_points[pt].v : cq29_points[pt].h;
            if (!cq_alive(e) || cqr_ret[k].name != MEM32(e + 0x18u)) why = "dead";
            else if (cqr_fight_since(e, cqr_ret[k].start + 1000u)) why = "fight";
            else if (cq10e_is(e, now) || cqd_hunting(e, now)) why = "counter";
            else if (foes > 0 || cq29_points[pt].owner != (sd ? 1 : -1)) why = "haven_contested";
            else if (cq29_in(e, pt)) why = "arrived";
            if (why) {
                if (strcmp(why, "arrived")) ++cqr_n_ret_cancel; else ++cqr_n_ret_done;
                if (cqr_log()) tt_dbg("[CQROLES] t %u retreat end %08X side %d to %c after %u ms why %s hp %d/%d\n", now, e, sd, 'A' + pt,
                    now - cqr_ret[k].start, why, (int32_t)MEM32(e + 0x2FCu), (int32_t)MEM32(e + 0x300u));
                cqr_ret[k].until = now; continue;
            }
            ++going[sd];
            if (now - cqr_ret[k].sent >= 2000u) { float p[3]; if (cq48_route(e, pt, now, p, 0) && cq33_move(e, p)) cqr_ret[k].sent = now; }
        }
        for (k = 0; k < 64; ++k)   /* 8 s over: the planner again */
            if (cqr_ret[k].e && cqr_ret[k].start && !((int32_t)(now - cqr_ret[k].until) < 0) && cqr_ret[k].until - cqr_ret[k].start >= 8000u
                && now - cqr_ret[k].until < 1100u && cqr_log()) {
                tt_dbg("[CQROLES] t %u retreat end %08X side %d to %c after 8000 ms why replan hp %d/%d\n", now, cqr_ret[k].e, cqr_ret[k].side,
                    'A' + cqr_ret[k].point, (int32_t)MEM32(cqr_ret[k].e + 0x2FCu), (int32_t)MEM32(cqr_ret[k].e + 0x300u));
                cqr_ret[k].start = 0; ++cqr_n_ret_done;
            }
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; int hp, mx, pt, best = -1, slot = -1, free_slot = -1, in_dispute = 0; float bd = 1e30f, here[3]; int node;
            side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
            if (side < 0 || 4 * (going[side] + 1) > alive[side]) continue;
            hp = (int32_t)MEM32(e + 0x2FCu); mx = (int32_t)MEM32(e + 0x300u);
            if (mx <= 0 || hp <= 0 || 4 * hp > mx) continue;
            if (cq_party_actor(e) || cqw_held(e, now) || cqf_defending(e, now) || cqr_following(e, now) || e == cq13h_e[0] || e == cq13h_e[1]
                || cq10e_is(e, now) || cqd_hunting(e, now)) continue;
            for (k = 0; k < 64; ++k) {
                if (cqr_ret[k].e == e && cqr_ret[k].name == MEM32(e + 0x18u)) { slot = k; break; }
                if (free_slot < 0 && (!cqr_ret[k].e || now - cqr_ret[k].until > 30000u)) free_slot = k;
            }
            if (slot >= 0 && now - cqr_ret[slot].until < 30000u) continue;   /* once per 30 s */
            if (slot < 0) slot = free_slot;
            if (slot < 0) continue;
            for (pt = 0; pt < cq45_npoints() && pt < 3; ++pt) {
                int foes = side ? cq29_points[pt].v : cq29_points[pt].h, mine = side ? cq29_points[pt].h : cq29_points[pt].v;
                if (cq29_in(e, pt) && foes > 0) { in_dispute = 1; if (mine <= 1 && cq29_points[pt].owner == (side ? 1 : -1)) in_dispute = 2; }
            }
            if (in_dispute) continue;   /* a disputed flag, or its last defender */
            sv26_xyz26(e, here); node = cq48_nearest(here, cq48_component);
            if (node < 0) continue;
            for (pt = 0; pt < cq45_npoints() && pt < 3; ++pt) {
                int foes = side ? cq29_points[pt].v : cq29_points[pt].h;
                if (cq29_points[pt].owner != (side ? 1 : -1) || foes > 0 || cq29_d2(here, cq29_points[pt].p) < 225.0f) continue;
                if (cq48_distance[pt][node] < bd) { bd = cq48_distance[pt][node]; best = pt; }
            }
            if (best < 0 || bd > 150.0f) continue;
            memset(&cqr_ret[slot], 0, sizeof cqr_ret[slot]);
            cqr_ret[slot].e = e; cqr_ret[slot].name = MEM32(e + 0x18u); cqr_ret[slot].start = now ? now : 1u; cqr_ret[slot].until = now + 8000u;
            cqr_ret[slot].point = best; cqr_ret[slot].side = side; ++going[side]; ++cqr_n_ret;
            { float p[3]; if (cq48_route(e, best, now, p, 0) && cq33_move(e, p)) cqr_ret[slot].sent = now; }
            if (cqr_log()) tt_dbg("[CQROLES] t %u retreat start %08X %s side %d hp %d/%d to %c walk %.1f going %d of %d\n", now, e, coop_nm(e), side,
                hp, mx, 'A' + best, bd, going[side], alive[side]);
        }
    }
    if (now - last1 >= 1000u) last1 = now;
    if (cqr_part(2) && now - last3 >= 3000u) {   /* C */
        last3 = now;
        for (side = 0; side < 2; ++side) {
            uint32_t cap = cq13h_e[side], rival = 0; int point = -1, n = 0;
            /* (A9ID, merge) the group lets go as the title does: the captain's actor reused for another record
             * (tt_actor_rec, his name at +0x18) or gone over to the other side */
            if ((int32_t)(now - cqr_cap[side].until) < 0 && (cqr_cap[side].cap != cap || !cap || !cq_alive(cap)
                || cqr_cap[side].capname != MEM32(cap + 0x18u) || !cq_soldier(cap, side))) {
                if (cqr_log()) tt_dbg("[CQROLES] t %u captain side %d group ends: captain %s\n", now, side,
                    !cap ? "gone" : cqr_cap[side].cap != cap ? "changed" : !cq_alive(cap) ? "dead" : cqr_cap[side].capname != MEM32(cap + 0x18u) ? "replaced" : "changed side");
                cqr_cap[side].until = now; ++cqr_n_cap_end;
            }
            if (!cap || !cq_alive(cap) || !cq_soldier(cap, side)) continue;
            if (cq9u_on() && cq9u_point >= 0 && (int32_t)(now - cq9u_until) < 0 && side == (cq_player_villain() ? 0 : 1)) {
                if ((int32_t)(now - cqr_cap[side].until) < 0) {
                    if (cqr_log()) tt_dbg("[CQROLES] t %u captain side %d group yields to CQ9U (player order to %c)\n", now, side, 'A' + cq9u_point);
                    cqr_cap[side].until = now; ++cqr_n_cap_9u;
                }
                continue;
            }
            for (k = 0; k < 256; ++k) if (cq_orders[k].actor == cap) { if (now - cq_orders[k].time < 4000u && cq_alive(cq_orders[k].target)) rival = cq_orders[k].target; break; }
            if (!rival) for (k = 0; k < COOP_MAXCHARS; ++k) if (cq46_duty[side][k].e == cap) { point = cq46_duty[side][k].point; break; }
            if (!rival && (point < 0 || point >= cq45_npoints())) continue;
            if ((int32_t)(now - cqr_cap[side].until) >= 0 || cqr_cap[side].cap != cap) {   /* a new shared target, 12 s */
                memset(&cqr_cap[side], 0, sizeof cqr_cap[side]);
                cqr_cap[side].cap = cap; cqr_cap[side].capname = MEM32(cap + 0x18u); cqr_cap[side].until = now + 12000u;
            }
            if (cqr_cap[side].rival != rival || cqr_cap[side].point != point) cqr_cap[side].until = now + 12000u;   /* renewed */
            cqr_cap[side].rival = rival; cqr_cap[side].point = point;
            for (k = 0; k < 3; ++k) {   /* the dead or the fighting leave the group */
                uint32_t f = cqr_cap[side].e[k];
                if (f && (!cq_alive(f) || cqr_cap[side].name[k] != MEM32(f + 0x18u) || cqr_retreating(f, now) || cqf_defending(f, now))) cqr_cap[side].e[k] = 0;
                if (cqr_cap[side].e[k]) ++n;
            }
            while (n < 3) {
                uint32_t best = 0; float bd = 625.0f, cp[3];
                sv26_xyz26(cap, cp);
                for (i = 0; i < coop_nchars; ++i) {
                    uint32_t f = coop_chars[i]; float q[3], d;
                    if (f == cap || !cq_soldier(f, side) || cq_party_actor(f) || cqw_held(f, now) || cqf_defending(f, now) || cqr_retreating(f, now)
                        || cqr_following(f, now) || cq10e_is(f, now) || cqd_hunting(f, now) || cq10b_follows(f, now) || ia4_archer(f)) continue;
                    sv26_xyz26(f, q); d = cq29_d2(q, cp);
                    if (d < bd) { bd = d; best = f; }
                }
                if (!best) break;
                for (k = 0; k < 3 && cqr_cap[side].e[k]; ++k) {}
                cqr_cap[side].e[k] = best; cqr_cap[side].name[k] = MEM32(best + 0x18u); ++n; ++cqr_n_cap;
                if (cqr_log()) tt_dbg("[CQROLES] t %u captain side %d %08X joins %08X (%.0f u) target %s %08X point %c\n", now, side, cap, best, sqrtf(bd),
                    rival ? "rival" : "flag", rival, point >= 0 ? 'A' + point : '-');
            }
            for (k = 0; k < 3; ++k) if (cqr_cap[side].e[k]) {
                uint32_t f = cqr_cap[side].e[k]; float p[3];
                if (rival) cq_engage(f, rival, now);
                else if (!cq29_in(f, point) && cq48_route(f, point, now, p, 0)) cq33_move(f, p);
            }
        }
    }
    if (now - cqr_stat_t >= 60000u) {
        cqr_stat_t = now;
        tt_dbg("[CQROLES] stats t %u posts_held %u held10s_with_rival %u with_hit %u retreats %u done %u cancelled %u captain_joins %u group_ends %u yields_cq9u %u\n",
            now, cqr_n_post, cqr_n_post_seen, cqr_n_post_hit, cqr_n_ret, cqr_n_ret_done, cqr_n_ret_cancel, cqr_n_cap, cqr_n_cap_end, cqr_n_cap_9u);
    }
}

/* B48 A2-A4. Paths consist exclusively of observed consecutive walking cells. */
#include "versus_conquest_b48_graph.inc"
#define CQ48_MAXN 4096
static const Cq48Graph *cq48_graph;
static float cq48_distance[CQ_MAXPTS][CQ48_MAXN];
static int cq48_next[CQ_MAXPTS][CQ48_MAXN], cq48_goal[CQ_MAXPTS], cq48_component;
static unsigned char cq48_done[CQ48_MAXN];
static struct {
    uint32_t e, name, at, order, recovered;
    float p[3], best_remaining;
    int failures, avoid, recovers, point;
} cq48_routes[COOP_MAXCHARS + 1];
static int cq29_front(int owner);
static float cq48_waypoint[3]; static int cq48_waynode=-1;
static struct { uint32_t e, at, name, order; int returned; float goal[3], from[2]; uint32_t sent; } cq48_move_diag[COOP_MAXCHARS];
static void cq48_move_record(uint32_t e, int returned) { int i, free_slot = -1; for(i=0;i<COOP_MAXCHARS;++i) { if(cq48_move_diag[i].e==e) { free_slot=i; break; } if(free_slot<0 && !cq48_move_diag[i].e) free_slot=i; } if(free_slot>=0) { cq48_move_diag[free_slot].e=e; cq48_move_diag[free_slot].at=coop_now(); cq48_move_diag[free_slot].returned=returned; } }

/* 0x53CC0 flags the previous move as canceled before queuing a replacement. */
static int cq14o_move_slot(uint32_t actor)
{
    int i;
    for (i = 0; i < COOP_MAXCHARS; ++i)
        if (cq48_move_diag[i].e == actor) return i;
    return -1;
}

static int cq14o_native_move(uint32_t actor, uint32_t brain, uint32_t order)
{
    return coop_va_ok(order, 0x1Cu) && (MEM32(order) & 0x7Fu) == 8u &&
        MEM32(order + 8u) == actor && MEM32(order + 0x18u) == brain;
}

static int cq14o_same_move(uint32_t actor, uint32_t brain, const float *goal, uint32_t now)
{
    int i = cq14o_move_slot(actor);
    uint32_t order = MEM32(brain + 8u);
    if (!getenv("TT_VS_OLDIA1")) {   /* (IA1) up to 6 s while it walks (1 u since the order, or younger than 1.5 s) */
        float dx, dy; uint32_t age;
        if (i < 0 || cq48_move_diag[i].order != order || cq48_move_diag[i].name != MEM32(actor + 0x18u)
            || !cq48_move_diag[i].returned || !cq48_move_diag[i].sent || cq29_d2(cq48_move_diag[i].goal, goal) >= 1.0f
            || !cq14o_native_move(actor, brain, order) || (MEM32(order) & 0x40u)) return 0;
        age = now - cq48_move_diag[i].sent;
        if (age >= 6000u) return 0;
        dx = MEMF(actor + 0xF0u) - cq48_move_diag[i].from[0]; dy = MEMF(actor + 0xF4u) - cq48_move_diag[i].from[1];
        return age < 1500u || dx * dx + dy * dy >= 1.0f;
    }
    return i >= 0 && cq48_move_diag[i].order == order && cq48_move_diag[i].name == MEM32(actor + 0x18u) &&
        cq48_move_diag[i].returned && now - cq48_move_diag[i].at < 2800u &&
        cq29_d2(cq48_move_diag[i].goal, goal) < 1.0f && cq14o_native_move(actor, brain, order);
}

static void cq14o_move_store(uint32_t actor, uint32_t order, const float *goal)
{
    int i = cq14o_move_slot(actor);
    if (i < 0) return;
    cq48_move_diag[i].name = MEM32(actor + 0x18u);
    cq48_move_diag[i].order = order;
    memcpy(cq48_move_diag[i].goal, goal, sizeof cq48_move_diag[i].goal);
    cq48_move_diag[i].from[0] = MEMF(actor + 0xF0u); cq48_move_diag[i].from[1] = MEMF(actor + 0xF4u);
    cq48_move_diag[i].sent = coop_now() | 1u;
}

/* (IA3) INFORME_IA_NATIVA: three capture centres sit on small one-way islands of the walking grid; a cell inside
 * the circle has a walk both ways. The march (cq33_move) and the route (Dijkstra root) aim there, not at the centre;
 * the capture still counts from the centre. TT_VS_OLDIA3=1: the centre. */
static float ia3_app[CQ_MAXPTS][3]; static int ia3_has[CQ_MAXPTS];
static const struct { unsigned level; float center[3], app[3]; } ia3_tab[] = {
    { 10u, { -0.21f, 20.34f, -4.02f }, { 0.0f, 19.0f, -4.5f } },        /* Breached Wall B */
    {  9u, { 63.3f, 95.6f, 23.5f }, { 63.0f, 100.0f, 23.5f } },         /* Deeping Wall B (also the C7P B at Y 103) */
    { 11u, { 39.342f, -63.994f, 13.815f }, { 39.0f, -65.0f, 12.917f } } /* Courtyard A, low */
};
static void ia3_point(uint32_t now, unsigned level, int g)
{
    int k;
    if (g < 0 || g >= CQ_MAXPTS) return;
    ia3_has[g] = 0;
    if (getenv("TT_VS_OLDIA3")) return;
    {
        for (k = 0; k < (int)(sizeof ia3_tab / sizeof ia3_tab[0]); ++k) {
            const float *c = cq29_points[g].p, *a = ia3_tab[k].app;
            float dx = c[0] - ia3_tab[k].center[0], dy = c[1] - ia3_tab[k].center[1], ax = a[0] - c[0], ay = a[1] - c[1];
            float r = cq29_radius > 1.0f ? cq29_radius : 5.0f, ground[3];
            if (ia3_tab[k].level != level || dx * dx + dy * dy > 64.0f || ax * ax + ay * ay > r * r * 0.81f
                || fabsf(a[2] - c[2]) > 2.5f) continue;
            memcpy(ground, a, sizeof ground);
            if (sv26_ground26(ground, 2.0f, 4.0f) && fabsf(ground[2] - a[2]) <= 2.0f) memcpy(ia3_app[g], ground, sizeof ground);
            else memcpy(ia3_app[g], a, sizeof ground);
            ia3_has[g] = 1;
            tt_dbg("[IA3] t %u arena %u point %c centre %.2f %.2f %.2f approach %.2f %.2f %.2f (radius %.1f)\n",
                now, level, 'A' + g, c[0], c[1], c[2], ia3_app[g][0], ia3_app[g][1], ia3_app[g][2], r);
            break;
        }
    }
}
/* The approach cell when p is a capture centre that has one. */
static const float *ia3_goal(const float *p)
{
    int g;
    if (getenv("TT_VS_OLDIA3")) return p;
    for (g = 0; g < cq45_npoints() && g < CQ_MAXPTS; ++g)
        if (ia3_has[g] && cq29_d2(p, cq29_points[g].p) < 0.25f) return ia3_app[g];
    return p;
}
/* Two bases whose grid has a walk out to the flags but none back (Amon Hen base 0, Deeping Wall west). */
static void ia3_bases(uint32_t now)
{
    static const float from[2][3] = { { 69.0f, -71.0f, 3.4f }, { -42.1f, 92.5f, 23.5f } };
    static const float to[2][3] = { { 82.0f, -71.0f, 3.4f }, { -40.0f, 94.0f, 23.5f } };
    int b, k;
    if (getenv("TT_VS_OLDIA3")) return;
    for (b = 0; b < 2; ++b)
        for (k = 0; k < 2; ++k) {
            float dx = cq29_bases[b][0] - from[k][0], dy = cq29_bases[b][1] - from[k][1], p[3];
            if (dx * dx + dy * dy > 36.0f || fabsf(cq29_bases[b][2] - from[k][2]) > 4.0f) continue;
            memcpy(p, to[k], sizeof p);
            if (!sv26_ground26(p, 3.0f, 6.0f) || fabsf(p[2] - to[k][2]) > 4.0f) memcpy(p, to[k], sizeof p);
            tt_dbg("[IA3] t %u base %d from %.1f %.1f %.1f to %.1f %.1f %.1f\n", now, b,
                cq29_bases[b][0], cq29_bases[b][1], cq29_bases[b][2], p[0], p[1], p[2]);
            memcpy(cq29_bases[b], p, sizeof p);
        }
}

/* (IA5) The last 20 u of a march to a flag: every soldier aimed at the same cell and the side piled up on it.
 * Each soldier now gets its own spot 1-2.8 u around the cell (fixed per actor, so the CQ14O dedupe still matches),
 * on ground, in sight of the cell and inside the circle. Not around an IA3 approach cell (the island is right there).
 * Breached Wall B: from the north the cell at (0, 22, -4.0), which has the walk back north that (0, 19, -4.5) lacks.
 * TT_VS_OLDIA5=1: off. */
static const float *ia5_spot(uint32_t e, const float *p)
{
    static float out[3];
    float here[3], base[3], r = cq29_radius > 1.0f ? cq29_radius : 5.0f;
    const float *c;
    int g, n = cq45_npoints(), k;
    uint32_t h;
    if (getenv("TT_VS_OLDIA5")) return p;
    for (g = 0; g < n && g < CQ_MAXPTS; ++g)
        if (cq29_d2(p, cq29_points[g].p) < 0.25f || (ia3_has[g] && cq29_d2(p, ia3_app[g]) < 0.25f)) break;
    if (g >= n || g >= CQ_MAXPTS) return p;
    c = cq29_points[g].p;
    sv26_xyz26(e, here);
    if (cq29_d2(here, c) > 400.0f) return p;   /* the route's end stays one cell until the last 20 u */
    memcpy(base, p, sizeof base);
    if (ia3_has[g]) {
        if (MEM32(0x1BB2A4u) == 10u && fabsf(c[0]) < 3.0f && fabsf(c[1] - 20.3f) < 3.0f && here[1] > c[1] + 1.5f) {
            float north[3] = { 0.0f, 22.0f, -4.0f };
            if (sv26_ground26(north, 2.0f, 4.0f) && fabsf(north[2] + 4.0f) <= 2.0f && cq29_d2(north, c) < r * r * 0.81f) {
                memcpy(out, north, sizeof out);
                return out;
            }
        }
        return p;
    }
    h = (e >> 4) * 2654435761u;
    for (k = 0; k < 4; ++k) {
        float ang = (float)((((h >> 8) & 1023u) + (uint32_t)k * 256u) & 1023u) * (6.2831853f / 1024.0f);
        float rad = 1.0f + (float)((h >> 20) & 3u) * 0.6f, q[3];
        if (rad > r * 0.5f) rad = r * 0.5f;
        q[0] = base[0] + cosf(ang) * rad; q[1] = base[1] + sinf(ang) * rad; q[2] = base[2];
        if (!sv26_ground26(q, 1.5f, 2.5f) || fabsf(q[2] - base[2]) > 1.2f || cq29_d2(q, c) > r * r * 0.81f) continue;
        if (vs_ray(base[0], base[1], base[2] + 1.0f, q[0], q[1], q[2] + 1.0f) < 0.97f) continue;
        memcpy(out, q, sizeof out);
        return out;
    }
    return p;
}

/* (IA7) The 62 Breached Wall bombers (urukHaiBomber*, profile 12) follow WaypointObj37 to the wall whatever the flags
 * say. Up to TT_VS_IA7MAX (12) live ones at a time get their own job: the leader becomes the nearest rival and
 * they chase it; the flag march leaves them alone. The rest keep the level's walk. TT_VS_OLDIA7=1: off. */
static uint32_t ia7_e[64], ia7_t[64]; static int ia7_n;
static int ia_side(uint32_t e) { return MEM32(e + 0x114u) == 3u ? 0 : 1; }
static int ia7_bomber(uint32_t e) { return !_strnicmp(coop_nm(e), "urukHaiBomber", 13); }

/* 1: cq33_move must not send this soldier to a flag now (a bomber on its job, or an archer that has a rival to shoot). */
static int ia_cq_hold(uint32_t e)
{
    int i; uint32_t now = coop_now();
    if (!getenv("TT_VS_OLDIA7"))
        for (i = 0; i < ia7_n; ++i) if (ia7_e[i] == e && now - ia7_t[i] < 3000u) return 1;
    if (ia4_archer(e)) {   /* (IA4) */
        int side = ia_side(e); float d2; uint32_t r;
        if (!cq_soldier(e, side)) return 0;
        r = cq_nearest(e, side, &d2);
        if (!getenv("TT_VS_OLDG3A") && !getenv("TT_VS_OLDA9AR")) {
            /* (A9AR) one clock per actor+generation+rival: reset on a recycled actor, a lost/changed rival, losing
             * line of sight or leaving the 3-8 u band; a real hit is cleared already in cq_class_damage1. After 6 s
             * continuously close with no hit, open an 8 s window (g3_window_open) where ia1_keep/ia1_chase (I) must
             * not re-hold the archer either; cq33_move's own march order becomes the single reposition attempt. */
            int s = g3_slot(e);
            uint32_t name = MEM32(e + 0x18u);
            int in38 = r != 0 && d2 >= 9.0f && d2 <= 64.0f && ia4_in_range(e, r);
            if (g3_tab[s].name != name) { g3_tab[s].hit = 0; g3_tab[s].close = 0; g3_tab[s].open = 0; g3_tab[s].name = name; }
            if (g3_tab[s].rival != r) {
                if (g3_tab[s].rival && (g3_tab[s].close || g3_tab[s].open) && (getenv("TT_VS_G3LOG") || getenv("TT_VS_CQLOG"))) {
                    static unsigned lg2;
                    if (lg2++ < 24) tt_dbg("[A9AR] t %u archer %s %08X: lost rival %08X (now %08X): clock reset\n", now, coop_nm(e), e, g3_tab[s].rival, r);
                }
                g3_tab[s].close = 0; g3_tab[s].open = 0; g3_tab[s].rival = r;
            }
            if (!in38) g3_tab[s].close = 0;
            else if (!g3_tab[s].close) g3_tab[s].close = now | 1u;
            if (g3_tab[s].open) {   /* (review) when the 8 s end, restart the 6 s count: without this .close was already
                                     * 14 s old and the window reopened on the next tick, so the archer was never held again */
                if (now - g3_tab[s].open >= 8000u) { g3_tab[s].open = 0; g3_tab[s].close = in38 ? now | 1u : 0; } }
            else if (g3_tab[s].close && now - g3_tab[s].close >= 6000u) {
                g3_tab[s].open = now | 1u;
                if (getenv("TT_VS_G3LOG") || getenv("TT_VS_CQLOG")) {
                    static unsigned lg;
                    if (lg++ < 24) tt_dbg("[A9AR] t %u archer %s %08X: rival %08X %.1f u for 6 s, no hit: movement window open 8 s\n", now, coop_nm(e), e, r, sqrtf(d2));
                }
            }
            if (d2 <= 64.0f && getenv("TT_VS_G3LOG")) {   /* (G3T, research) the close archer, each second: his and the rival's pathmap and height, his state, his target */
                static uint32_t tt_[128]; static unsigned nl;
                if (now - tt_[s & 127] >= 1000u && nl < 400) {
                    char hb[20]; float pe[3], pr[3]; tt_[s & 127] = now; nl++; f1a_pos(e, pe); f1a_pos(r, pr);
                    if (g3_tab[s].hit) snprintf(hb, sizeof hb, "%u ms", now - g3_tab[s].hit); else snprintf(hb, sizeof hb, "sin dato");   /* (A9AR) no longer confused with "0 ms ago" */
                    tt_dbg("[G3T] t %u %s %08X %.1f u: pm %u/%u dz %.1f state %u +494 %08X rival %08X +110 %08X hit %s ago\n", now, coop_nm(e), e, sqrtf(d2),
                        MEM32(e + 0x2ECu), MEM32(r + 0x2ECu), pr[2] - pe[2], MEM32(e + 0x408u), MEM32(e + 0x494u), r, MEM32(e + 0x110u), hb);
                }
            }
            if (r && d2 <= 625.0f && ia4_in_range(e, r)) {
                if (g3_tab[s].open) return 0;   /* (A9AR) window open: let cq33_move (and any ia1_chase call) move it */
                cq_engage(e, r, now); return 1;
            }
            return 0;
        }
        if (!getenv("TT_VS_OLDG3A")) {   /* TT_VS_OLDA9AR=1: g8s's original G3A, byte-for-byte (single clock, no generation/rival key, no shared window, ambiguous "0 ms") */
            if (r && d2 <= 625.0f && ia4_in_range(e, r)) {
                int s = g3_slot(e);
                if (d2 <= 64.0f && getenv("TT_VS_G3LOG")) {
                    static uint32_t tt_[128]; static unsigned nl;
                    if (now - tt_[s & 127] >= 1000u && nl < 400) { float pe[3], pr[3]; tt_[s & 127] = now; nl++; f1a_pos(e, pe); f1a_pos(r, pr);
                        tt_dbg("[G3T] t %u %s %08X %.1f u: pm %u/%u dz %.1f state %u +494 %08X rival %08X +110 %08X hit %u ms ago\n", now, coop_nm(e), e, sqrtf(d2),
                            MEM32(e + 0x2ECu), MEM32(r + 0x2ECu), pr[2] - pe[2], MEM32(e + 0x408u), MEM32(e + 0x494u), r, MEM32(e + 0x110u), g3_tab[s].hit ? now - g3_tab[s].hit : 0u); }
                }
                if (d2 > 64.0f) g3_tab[s].close = 0;
                else if (!g3_tab[s].close) g3_tab[s].close = now | 1u;
                else if (now - g3_tab[s].close >= 6000u) {
                    if (now - g3_tab[s].close < 14000u) {
                        static unsigned lg;
                        if (lg++ < 24) tt_dbg("[G3A] t %u archer %s %08X: rival %08X %.1f u for 6 s, no hit: let go\n", now, coop_nm(e), e, r, sqrtf(d2));
                        return 0;
                    }
                    g3_tab[s].close = now | 1u;
                }
                cq_engage(e, r, now); return 1;
            }
            return 0;
        }
        if (r && d2 <= 625.0f && ia4_in_range(e, r)) { cq_engage(e, r, now); return 1; }   /* TT_VS_OLDG3A=1: G3A off entirely */
    }
    return 0;
}

static void ia_cq_tick(uint32_t now)
{
    static uint32_t last7, last8;
    int i, k;
    if (!getenv("TT_VS_OLDIA8") && now - last8 >= 500u) {   /* (IA8) */
        last8 = now;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i], c, was, r; int side; float d2;
            if (e == coop_first_char || e == coop_p2 || cq_party_actor(e)) continue;
            side = ia_side(e);
            if (!cq_soldier(e, side)) continue;
            c = MEM32(e + 0x494u);
            if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || !ia8_bad_target(c, &was)) continue;
            r = cq_nearest(e, side, &d2);
            if (r) ia8_retarget(c, e, r, was, now);
        }
    }
    if (!getenv("TT_VS_OLDIA7") && now - last7 >= 1000u) {   /* (IA7) */
        const char *s = getenv("TT_VS_IA7MAX");
        int cap = s ? atoi(s) : 12, n = 0;
        static unsigned joined;
        if (cap < 0) cap = 0;
        if (cap > 64) cap = 64;
        last7 = now;
        for (k = 0; k < ia7_n; ++k)
            if (cq_soldier(ia7_e[k], ia_side(ia7_e[k]))) { ia7_e[n] = ia7_e[k]; ia7_t[n] = ia7_t[k]; ++n; }
        ia7_n = n;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i], c, r, leader; int side; float d2;
            if (e == coop_first_char || e == coop_p2 || cq_party_actor(e) || !coop_va_ok(e, 0x500u) || !ia7_bomber(e)) continue;
            side = ia_side(e);
            if (!cq_soldier(e, side)) continue;
            for (k = 0; k < ia7_n && ia7_e[k] != e; ++k) {}
            if (k == ia7_n) {
                if (ia7_n >= cap) continue;
                ia7_e[ia7_n] = e; ia7_t[ia7_n] = 0; ++ia7_n; ++joined;
                if (ia_log()) tt_dbg("[IA7] t %u bomber %s %08X on the job (%d live, %u so far)\n", now, coop_nm(e), e, ia7_n, joined);
            }
            r = cq_nearest(e, side, &d2);
            if (!r) continue;
            ia7_t[k] = now | 1u;
            c = MEM32(e + 0x494u);
            if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) continue;
            leader = MEM32(c + 0xB4u);
            if (!getenv("TT_VS_IA2NOLEAD") && leader != r && !ia_is_char(leader) && coop_va_ok(leader, 0x130u)) {
                uint32_t h = r; tt_gcall(0x00054C00u, c, 1, &h);
            }
            cq_engage(e, r, now);
        }
    }
}

static int cq48_nearest(const float *p, int component)
{
    int i, best = -1; float distance = 1e30f;
    if (!cq48_graph) return -1;
    for (i = 0; i < cq48_graph->n; ++i) {
        float d;
        if (component >= 0 && cq48_graph->nodes[i].component != component) continue;
        d = cq29_d2(p, cq48_graph->nodes[i].p);
        if (d < distance) { distance = d; best = i; }
    }
    return best;
}

/* B48 A3'/A5: one identity ledger survives replans and reinforcements. */
static struct { uint32_t e, name, recover, fallen; int count, idle, healthy; float last[3], walk[3]; } cq48_units[COOP_MAXCHARS];
static int cq48_unit(uint32_t e)
{
    int i, free_slot=-1;
    for(i=0;i<COOP_MAXCHARS;++i) {
        if(cq48_units[i].e==e) { free_slot=i; break; }
        if(free_slot<0 && !cq48_units[i].e) free_slot=i;
    }
    if(free_slot<0) return -1;
    if(cq48_units[free_slot].e!=e || cq48_units[free_slot].name!=MEM32(e+0x18u)) {
        memset(&cq48_units[free_slot],0,sizeof cq48_units[free_slot]);
        cq48_units[free_slot].e=e; cq48_units[free_slot].name=MEM32(e+0x18u);
        sv26_xyz26(e,cq48_units[free_slot].walk);
    }
    return free_slot;
}
static void cq48_retire(uint32_t e, const char *why)
{
    int i; uint32_t vt=MEM32(e),zero=0;
    /* Clear the capture death ledger before disabling: no kill/debit event. */
    for(i=0;i<COOP_MAXCHARS+2;++i) if(cq29_deaths[i].actor==e) cq29_deaths[i].alive=0;
    vs_show(e,0);
    if(coop_va_ok(vt,0x34u) && MEM32(vt+0x30u)) tt_gcall(MEM32(vt+0x30u),e,1,&zero);
    MEM32(e+0x2FCu)=0; MEM32(e+0x110u)&=~0x9000u;
    tt_dbg("[CQ48] retire t %u e %08X reason %s charge 0 visible 0\n",coop_now(),e,why);
}
static void cq48_wake(uint32_t e)
{
    uint32_t vt=MEM32(e),one=1;
    if(!(MEM32(e+0x110u)&0x1000u) && coop_va_ok(vt,0x34u) && MEM32(vt+0x30u))
        tt_gcall(MEM32(vt+0x30u),e,1,&one);
    MEM8(e+0x3B8u)=0; MEM32(e+0x110u)|=0x9000u; vs_show(e,1);
}
static int cq48_recover_allowed(uint32_t e,uint32_t now,int fall)
{
    int u=cq48_unit(e);
    if(u<0) return 0;
    if(cq48_units[u].count>=5 || cq48_units[u].idle>=3) { cq48_retire(e,"recover_limit");return 0; }
    if(cq48_units[u].recover && now-cq48_units[u].recover<60000u) {
        if(fall) cq48_retire(e,"repeat_fall");
        return 0;
    }
    return 1;
}
static void cq48_recovered(uint32_t e,uint32_t now,const float *p)
{
    int u=cq48_unit(e);if(u<0)return;
    cq48_units[u].recover=now;++cq48_units[u].count;++cq48_units[u].idle;
    memcpy(cq48_units[u].walk,p,sizeof(float)*3);
    if(cq48_units[u].idle>=3) cq48_retire(e,"three_without_walk4");
}
static int cq48_spawn(int owner, float *p);

static void cq48_safety(uint32_t now)
{
    int i;
    if(!cq44_simple() || !cq48_graph || cq29_winner)return;
    for(i=0;i<coop_nchars;++i) {
        uint32_t e=coop_chars[i];float p[3],q[3],view[3];int u,node;
        if(!cq_soldier(e,0)&&!cq_soldier(e,1))continue;
        u=cq48_unit(e);if(u<0)continue;
        sv26_xyz26(e,p);node=cq48_nearest(p,cq48_component);if(node<0)continue;
        if(p[2]>=cq48_graph->nodes[node].p[2]-15.0f) {
            cq48_units[u].fallen=0;cq48_units[u].healthy=1;memcpy(cq48_units[u].last,p,sizeof p);
            if(cq29_d2(p,cq48_units[u].walk)>=16.0f && fabsf(p[2]-cq48_units[u].walk[2])<4.0f) {
                cq48_units[u].idle=0;memcpy(cq48_units[u].walk,p,sizeof p);
            }
            continue;
        }
        if(!cq48_units[u].fallen)cq48_units[u].fallen=now;
        if(now-cq48_units[u].fallen<2000u)continue;
        if(!cq48_recover_allowed(e,now,1))continue;
        node=cq48_nearest(cq48_units[u].healthy?cq48_units[u].last:p,cq48_component);
        memcpy(q,cq48_graph->nodes[node].p,sizeof q);memcpy(view,q,sizeof q);view[2]+=.5f;
        if(!sv26_seen(view) && sv26_ground26(q,2.0f,4.0f) && fabsf(q[2]-cq48_graph->nodes[node].p[2])<=2.0f) {
            sv_put(e,q);cq48_wake(e);cq48_recovered(e,now,q);cq48_units[u].fallen=0;
            tt_dbg("[CQ48] fall_recover t %u e %08X side %u node %d from %.2f %.2f %.2f to %.2f %.2f %.2f seen 0\n",now,e,MEM32(e+0x114u)==3u?0u:1u,node,p[0],p[1],p[2],q[0],q[1],q[2]+.5f);
        } else {
            int side = cq_soldier(e, 0) ? -1 : 1;
            if (!getenv("TT_VS_CQNOREPLENISH") && cq48_spawn(side, q)) {
                sv_put(e, q);
                cq48_wake(e);
                cq48_recovered(e, now, q);
                cq48_units[u].fallen = 0;
                tt_dbg("[CQ48] fall_recover t %u e %08X side %u node -1 from %.2f %.2f %.2f to %.2f %.2f %.2f seen 0\n",
                    now, e, side < 0 ? 0u : 1u, p[0], p[1], p[2], q[0], q[1], q[2] + .5f);
            } else cq48_retire(e,"fall_no_hidden_node");
        }
    }
}
/* A6(a): +114 is the faction used by native actor filters and CQ's B33 roster. */
static void cq48_hole_allies(void)
{
    int i,k,n=0,quota,f10d=0,heroes=0;const char *s=getenv("TT_VS_CQHOLEALLY");
    /* (FIN10D) P1 of Isengard: every map had (almost) no Rohan left to fight him (Breached Wall 0, Amon Hen 2, the
     * Courtyard's 9 cut off on the wall); some orcs turn Rohan's men till Rohan is 2 of 5 of the soldiers; TT_VS_OLDFIN10D=1 */
    { extern int tt_cqx_soldier(uint32_t e);   /* (G5) Rohan's own men made: no orc turns */
      for(i=0;i<coop_nchars;++i) if(tt_cqx_soldier(coop_chars[i]) && !getenv("TT_VS_OLDG5")) { tt_dbg("[G5] Rohan has its men: no orcs turned\n"); return; } }
    if(cq_player_villain() && cq44_simple() && !getenv("TT_VS_OLDFIN10D") && !s) {
        for(i=0;i<coop_nchars;++i){ if(cq_soldier(coop_chars[i],0))++n; else if(cq_soldier(coop_chars[i],1))++heroes; }
        quota=getenv("TT_VS_OLDCQ12P")?(n+heroes)*2/5-heroes:(n-heroes)/2; if(quota>n/2)quota=n/2;   /* (CQ12P) even sides */
        tt_dbg("[FIN10D] P1 villain: orcs %d Rohan %d, %d orcs turn Rohan\n",n,heroes,quota>0?quota:0);
        if(quota<=0)return;
        f10d=1;
    } else {
    if(MEM32(0x1BB2A4u)!=10u || (s ? atoi(s)==0 : !getenv("TT_VS_CQOLDHOLEPARTY")))return;
    for(i=0;i<coop_nchars;++i)if(cq_soldier(coop_chars[i],0))++n;
    quota=n/3;
    }
    for(k=0;k<quota;++k) {
        uint32_t best=0;float distance=1e30f;
        for(i=0;i<coop_nchars;++i) {
            uint32_t e=coop_chars[i];float p[3],d;
            if(!cq_soldier(e,0)||coop_is_lurtz(e)||coop_boss_kind(e)||sv_variant_actor25(e)||sv_owner(e))continue;
            sv26_xyz26(e,p);d=cq29_d2(p,cq29_bases[0]);
            if(d<distance){distance=d;best=e;}
        }
        if(!best)break;
        MEM32(best+0x114u)=2u;cq48_wake(best);
        if(f10d) { uint32_t m=MEM32(best+0x3A4u),w=(m&~(4u|0x800000u))|8u|2u; MEM32(best+0x3A4u)=w;   /* (FIN10D) now he hates the orcs and P1, not Rohan */
            if(k<3) tt_dbg("[FIN10D] e %08X mask %08X -> %08X\n",best,m,w); }
        { uint32_t c=MEM32(best+0x494u),zero=0; if(coop_va_ok(c,0x240u)) tt_gcall(0x00053AE0u,c,1,&zero); }
        tt_dbg("[CQ48] hole_ally e %08X faction 3->2 base_distance %.2f\n",best,sqrtf(distance));
    }
    tt_dbg("[CQ48] hole_allies requested %d converted %d\n",quota,k);
}

static void cq48_prepare(uint32_t now)
{
    int i, j, goal, near; unsigned level = MEM32(0x1BB2A4u); float here[3];
    cq48_graph = NULL; memset(cq48_routes, 0, sizeof cq48_routes); memset(cq48_units, 0, sizeof cq48_units);
    memset(ia3_has, 0, sizeof ia3_has);
    for (i = 0; i < (int)(sizeof cq48_graphs / sizeof cq48_graphs[0]); ++i)
        if (cq48_graphs[i].level == level) cq48_graph = &cq48_graphs[i];
    if (!cq48_graph || cq48_graph->n > CQ48_MAXN) { cq48_graph = NULL; return; }
    /* The connected walking component occupied by the player, rather than
     * a disconnected spawn placement, is the playable battlefield. */
    sv26_xyz26(coop_first_char, here); near = cq48_nearest(here, -1);
    cq48_component = near >= 0 ? cq48_graph->nodes[near].component : 0;
    if (near >= 0 && cq48_graph->component_sizes[cq48_component] < 20) {
        int main = 0;
        for (i = 1; i < cq48_graph->nc; ++i)
            if (cq48_graph->component_sizes[i] > cq48_graph->component_sizes[main]) main = i;
        cq48_component = main;
    }
    /* O3 Q2: nearest graph cell actually visited continuously from both
     * ends; old B has no witnessed walk from the south. */
    if(level==10u && !getenv("TT_VS_CQNOHOLEPOINT")) {
        float shared[3]={-0.2100f,20.3400f,-4.0700f};int node=cq48_nearest(shared,cq48_component);
        if(node>=0) {
            float ground[3];memcpy(ground,cq48_graph->nodes[node].p,sizeof ground);
            if(sv26_ground26(ground,2.0f,4.0f) && fabsf(ground[2]-shared[2])<=2.0f) {
                tt_dbg("[CQ48] hole_B t %u from %.3f %.3f %.3f to %.3f %.3f %.3f node %d\n",now,cq29_points[1].p[0],cq29_points[1].p[1],cq29_points[1].p[2],ground[0],ground[1],ground[2],node);
                memcpy(cq29_points[1].p,ground,sizeof ground);
            }
        }
    }
    for (goal = 0; goal < cq45_npoints(); ++goal) {
        float old[3]; int any = cq48_nearest(cq29_points[goal].p, -1);
        memcpy(old, cq29_points[goal].p, sizeof old);
        near = cq48_nearest(old, cq48_component);
        cq48_goal[goal] = near;
        if (near < 0) continue;
        if (any < 0 || cq48_graph->nodes[any].component != cq48_component
            || cq29_d2(old, cq48_graph->nodes[near].p) > cq29_radius * cq29_radius
            || fabsf(old[2] - cq48_graph->nodes[near].p[2]) >= 4.0f) {
            float ground[3]; memcpy(ground, cq48_graph->nodes[near].p, sizeof ground);
            if (sv26_ground26(ground, 2.0f, 4.0f) && fabsf(ground[2] - old[2]) < 40.0f) {
                memcpy(cq29_points[goal].p, ground, sizeof ground);
                tt_dbg("[CQ48] point_relocate t %u point %c from %.3f %.3f %.3f to %.3f %.3f %.3f component %d\n",
                    now, 'A' + goal, old[0], old[1], old[2], ground[0], ground[1], ground[2], cq48_component);
            } else tt_dbg("[CQ48] point_unreachable t %u point %c ground_rejected 1\n", now, 'A' + goal);
        }
        ia3_point(now, level, goal);
        if (goal < CQ_MAXPTS && ia3_has[goal]) {   /* (IA3) the route ends at the two-way approach cell */
            int an = cq48_nearest(ia3_app[goal], cq48_component);
            if (an >= 0) { near = an; cq48_goal[goal] = an; }
        }
        for (i = 0; i < cq48_graph->n; ++i) {
            cq48_distance[goal][i] = 1e30f; cq48_next[goal][i] = -1; cq48_done[i] = 0;
        }
        cq48_distance[goal][near] = 0.0f; cq48_next[goal][near] = near;
        /* Dijkstra once per objective/load; actors only follow its next hop. */
        for (i = 0; i < cq48_graph->n; ++i) {
            int u = -1; float best = 1e30f;
            for (j = 0; j < cq48_graph->n; ++j)
                if (!cq48_done[j] && cq48_distance[goal][j] < best) { best = cq48_distance[goal][j]; u = j; }
            if (u < 0) break;
            cq48_done[u] = 1;
            for (j = 0; j < cq48_graph->nodes[u].count; ++j) {
                int v = cq48_graph->edges[cq48_graph->nodes[u].first + j];
                float d = best + sqrtf(cq29_d2(cq48_graph->nodes[u].p, cq48_graph->nodes[v].p));
                if (d < cq48_distance[goal][v]) { cq48_distance[goal][v] = d; cq48_next[goal][v] = u; }
            }
        }
        tt_dbg("[CQ48] graph t %u arena %u nodes %d edges %d point %c node %d component %d size %d\n",
            now, level, cq48_graph->n, cq48_graph->ne, 'A' + goal, near, cq48_component,
            cq48_graph->component_sizes[cq48_component]);
    }
    cqf_prepare(now); cqr_prepare(now);   /* (CQFLANK) the second routes, (CQROLES) archer posts, from the goals just made */
}

/* CQ14T: a move that ends inside the engine's 2 u arrival disc cannot
 * carry a soldier down a chain of short edges. Only join witnessed graph
 * nodes when the direct walk has floor and is clear at body height. */
static int cq14t_step_clear(const float *from, const float *to)
{
    float dx = to[0] - from[0], dy = to[1] - from[1], dz = to[2] - from[2];
    int i;
    if (dx * dx + dy * dy > 42.25f || fabsf(dz) > 2.0f) return 0;
    if (vs_ray(from[0], from[1], from[2] + 1.0f, to[0], to[1], to[2] + 1.0f) < 0.97f) return 0;
    for (i = 1; i <= 3; ++i) {
        float f = 0.25f * i, z = from[2] + dz * f;
        float p[3] = { from[0] + dx * f, from[1] + dy * f, z };
        if (!sv26_ground26(p, 1.6f, 1.6f) || fabsf(p[2] - z) > 0.9f) return 0;
    }
    return 1;
}

static int cq14t_short_step(const float *here, int next, const int *route)
{
    int hop, i;
    if (next < 0 || next >= cq48_graph->n || cq29_d2(here, cq48_graph->nodes[next].p) >= 6.25f) return next;
    for (hop = next, i = 0; i < 8; ++i) {
        const float *goal;
        int next_hop = route[hop];
        if (next_hop < 0 || next_hop >= cq48_graph->n || next_hop == hop) break;
        goal = cq48_graph->nodes[next_hop].p;
        if (!cq14t_step_clear(here, goal)) break;
        if (cq29_d2(here, goal) >= 9.0f) return next_hop;
        hop = next_hop;
    }
    return next;
}

static int cq48_route(uint32_t e, int point, uint32_t now, float *p, int cpu)
{
    int i, slot = cpu ? COOP_MAXCHARS : -1, node, next, alternative = -1;
    float here[3], distance, remaining; const int *nx; const float *ds;   /* (CQFLANK) this soldier's route tables */
    if (!cq48_graph || point < 0 || point >= cq45_npoints()) return 0;
    sv26_xyz26(e, here); node = cq48_nearest(here, cq48_component);
    if (node < 0 || cq48_distance[point][node] >= 1e29f) return 0;
    nx = cq48_next[point]; ds = cq48_distance[point];
    if (!cpu) cqf_pick(e, point, now, &nx, &ds);   /* (CQFLANK) the second route, or a defender's */
    next = nx[node];
    remaining = ds[node] + sqrtf(cq29_d2(here, cq48_graph->nodes[node].p));
    if (!cpu) for (i = 0; i < COOP_MAXCHARS; ++i) {
        if (cq48_routes[i].e == e && cq48_routes[i].name == MEM32(e + 0x18u)) { slot = i; break; }
        if (slot < 0 && (!cq48_routes[i].e)) slot = i;
    }
    if (slot < 0) return 0;
    if (cq48_routes[slot].e != e || cq48_routes[slot].name != MEM32(e + 0x18u)) {
        memset(&cq48_routes[slot], 0, sizeof cq48_routes[slot]);
        cq48_routes[slot].e = e; cq48_routes[slot].name = MEM32(e + 0x18u);
        cq48_routes[slot].at = now; cq48_routes[slot].avoid = -1;
        memcpy(cq48_routes[slot].p, here, sizeof here);
        cq48_routes[slot].point = -1;
    }
    if (cpu && cq48_routes[slot].point != point) {
        cq48_routes[slot].point = point;
        cq48_routes[slot].best_remaining = remaining;
        cq48_routes[slot].at = now;
        cq48_routes[slot].failures = 0;
        cq48_routes[slot].avoid = -1;
    }
    if (now - cq48_routes[slot].at >= 3000u) {
        float dx = here[0] - cq48_routes[slot].p[0], dy = here[1] - cq48_routes[slot].p[1];
        /* Falling vertically is not forward progress along a walking path. */
        int stalled = cpu && !getenv("TT_VS_CQOLDCPUPATH")
            ? remaining >= cq48_routes[slot].best_remaining - 1.0f
            : dx * dx + dy * dy < 1.0f;
        if (stalled) {
            ++cq48_routes[slot].failures; cq48_routes[slot].avoid = next;
        } else {
            cq48_routes[slot].failures = 0; cq48_routes[slot].avoid = -1;
            cq48_routes[slot].best_remaining = remaining;
        }
        cq48_routes[slot].at = now; memcpy(cq48_routes[slot].p, here, sizeof here);
    }
    if (cq29_d2(here, cq48_graph->nodes[node].p) > 4.0f) next = node;
    if (cq48_routes[slot].failures && (cq48_routes[slot].failures < 3 || cpu)) {
        float best = 1e30f;
        for (i = 0; i < cq48_graph->nodes[node].count; ++i) {
            int v = cq48_graph->edges[cq48_graph->nodes[node].first+i];
            if (v != cq48_routes[slot].avoid && ds[v] < best) {
                best = ds[v]; alternative = v;
            }
        }
        if(cpu && cq48_routes[slot].failures>=3) {
            int count=0,choose;
            for(i=0;i<cq48_graph->nodes[node].count;++i) {
                int v=cq48_graph->edges[cq48_graph->nodes[node].first+i];
                if(v!=cq48_routes[slot].avoid && ds[v]<1e29f)++count;
            }
            choose=count?(cq48_routes[slot].failures-3)%count:0;
            for(i=0;i<cq48_graph->nodes[node].count && count;++i) {
                int v=cq48_graph->edges[cq48_graph->nodes[node].first+i];
                if(v==cq48_routes[slot].avoid || ds[v]>=1e29f)continue;
                if(choose--==0){alternative=v;break;}
            }
        }
        if (alternative >= 0) next = alternative;
    }
    if (next < 0) return 0;
    if (!cpu && !getenv("TT_VS_OLDCQ14T")) {
        int longer = cq14t_short_step(here, next, nx);
        if (longer != next && longer != cq48_routes[slot].avoid) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14T] t %u soldier %08X point %c passes short node %d for %d\n",
                now, e, 'A' + point, next, longer);
            next = longer;
        }
    }
    if(cpu) {
        int hops;
        for(hops=0;hops<32;++hops) {
            const float *q=cq48_graph->nodes[next].p;
            float dx=q[0]-here[0],dy=q[1]-here[1];
            int hop=nx[next];
            if(dx*dx+dy*dy>=9.0f || cq48_routes[slot].failures || hop<0 || hop==next)break;
            next=hop;
        }
        memcpy(cq48_waypoint,cq48_graph->nodes[next].p,sizeof cq48_waypoint);cq48_waynode=next;
    }
    memcpy(p, cq48_graph->nodes[next].p, sizeof(float)*3);
    distance = sqrtf(cq29_d2(here, p));
    if (cq48_routes[slot].failures >= 3 && !sv26_seen(here)
        && (cpu ? (cq48_routes[slot].recovers<5 && (!cq48_routes[slot].recovered || now-cq48_routes[slot].recovered>=60000u)) : cq48_recover_allowed(e,now,0))) {
        float ground[3], view[3]; memcpy(ground, p, sizeof ground);
        if (sv26_ground26(ground, 2.0f, 4.0f) && fabsf(ground[2] - p[2]) <= 2.0f) {
            memcpy(view, ground, sizeof view); view[2] += cpu ? 0.0f : 0.5f;
            if (!sv26_seen(view)) {
                { uint32_t c = MEM32(e+0x494u), op = coop_va_ok(c,0x240u) ? MEM32(c+8u) : 0; int k, ret=-1; uint32_t age=0;
                  for(k=0;k<COOP_MAXCHARS;++k) if(cq48_move_diag[k].e==e) {ret=cq48_move_diag[k].returned;age=now-cq48_move_diag[k].at;break;}
                  tt_dbg("[CQ48] recover_diag t %u e %08X move_return %d move_age %u brain %u order %08X order_word %08X pathmap %08X anim %u flags %08X mask %08X\n", now,e,ret,age,coop_va_ok(c,0x240u)?MEM32(c+0x58u):0,op,coop_va_ok(op,0x50u)?MEM32(op):0,MEM32(e+0x2ECu),MEM32(e+0x408u),MEM32(e+0x110u),MEM32(e+0x428u)); }
                if (cpu) { vs_set_position(e, ground); memcpy(vs_safe[0], ground, sizeof ground); vs_safe_ok[0] = 1; cq48_routes[slot].recovered=now;++cq48_routes[slot].recovers; }
                else { sv_put(e, ground); cq48_wake(e); cq48_recovered(e,now,ground); }
                cq48_routes[slot].failures = 0; cq48_routes[slot].avoid = -1;
                tt_dbg("[CQ48] recover t %u e %08X point %c node %d from %.2f %.2f %.2f to %.2f %.2f %.2f source_seen 0 dest_seen 0\n",
                    now,e,'A'+point,next,here[0],here[1],here[2],view[0],view[1],view[2]);
            }
        }
    }
    cq48_routes[slot].order = now;
    if (!cpu && distance >= 15.0f) return 0;
    return 1;
}

static int cq48_cpu_waypoint(float *p, uint32_t now)
{
    int i, point = -1; float best = 1e30f, waypoint[3];
    for (i = 0; i < cq45_npoints(); ++i) {
        float d = cq29_d2(p, cq29_points[i].p);
        if (d < best) { best = d; point = i; }
    }
    if (point < 0 || cq29_in(coop_first_char, point)) return 0;
    if (!cq48_route(coop_first_char, point, now, waypoint, 1)) return 0;
    memcpy(p, waypoint, sizeof waypoint);
    return 1;
}

/* (CQFOEHALF, 2026-12-21) a reinforcement in the foe's base (J36 bots, the Breached Wall, L8 cq_r10f): Isengard's front is B,
 * its own flag; with a player at B, every node within 60 u of it was seen or too near, and FIN10B's last ring (the whole walk,
 * nearest to the front first) took node 471 at 26.7 -76.9, 100 u off, inside Rohan's base, 19 u from P1 (9 of 46 Isengard
 * reinforcements; once Rohan's man at Isengard's B, 117 u). They stood in a pocket there (CQVIA "still 8 s" at 26.7 -76.9).
 * Now the last ring takes no node nearer the foe's base than its own: none -> no reinforcement this time (the caller
 * tries again later), as a game does with a camped base. The rings within 60 u of the front stay as they were (a forward
 * flag). TT_VS_OLDCQFOEHALF=1: as before */
static int cqfh_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQFOEHALF"); tt_dbg("[CQFOEHALF] %s\n", v ? "on" : "off (TT_VS_OLDCQFOEHALF)"); } return v; }
static uint32_t cqfh_n, cqfh_none;
static int cqfh_foe_half(int owner, const float *q)
{
    const float *own = cq29_bases[owner > 0 ? 0 : 1], *foe = cq29_bases[owner > 0 ? 1 : 0];
    if ((own[0] == 0.0f && own[1] == 0.0f) || (foe[0] == 0.0f && foe[1] == 0.0f)) return 0;
    return cq29_d2(q, foe) < cq29_d2(q, own);
}

static int cq48_spawn(int owner, float *p)
{
    int front, i, best = -1, fh = 0; float score = 1e30f; const float *from;   /* fh: (CQFOEHALF) refused this time */
    if (cqx_base_spawn(owner, p)) return 1;   /* (CQXR) */
    if (!cq48_graph && cq7h_on() && cq44_simple() && !getenv("TT_VS_CQNOPOSTSPAWN")) return cq7h_spawn(owner, p);   /* (C7H3) */
    if (!cq44_simple() || !cq48_graph || getenv("TT_VS_CQNOPOSTSPAWN")) return 0;
    front = cq29_front(owner); from = front < 0 ? cq29_bases[owner > 0 ? 0 : 1] : cq29_points[front].p;
    { int ring, f1y = !getenv("TT_VS_OLDF1Y"), f10b = f1y && !getenv("TT_VS_OLDFIN10B");   /* (F1Y) 15 u from the heroes; a wider ring when the first has none */
    /* (FIN10B) two more rings, 24-60 u and then the whole walk: an army whose base and front had no hidden node close by
     * got no reinforcement at all and the match emptied; TT_VS_OLDFIN10B=1 */
    /* (CQ2N) 15 u was "in your face": L8_L_cq_r10 had 48 of 147 reinforcements 15-30 u from a player (postspawn ring 0 at
     * 14.6-15.1 u from a base player 1 stood by). 30 u first (the players' foe 50 u, as CQ2R);
     * 15 u only when no node anywhere passes. TT_VS_OLDCQ2N=1: 15 u */
    int pass2, npass = !getenv("TT_VS_OLDCQ2N") ? 2 : 1;
    for (pass2 = 0; pass2 < npass && best < 0; ++pass2) {
    float mind = pass2 == 0 && npass == 2 ? ((cq2_on() || (cq2w_on() && !getenv("TT_VS_OLDCQ2IN"))) && cq2_owner_hostile(owner) ? CQ2_SPAWN_MIN : 30.0f) : 15.0f;   /* the foe: CQ2R's 50 u (CQ2IN: playing Isengard too, no CQX there) */
    for (ring = 0; ring < (f10b ? 4 : f1y ? 2 : 1) && best < 0; ++ring) {
    float lo = ring == 0 ? 100.0f : ring == 1 ? 256.0f : ring == 2 ? 576.0f : 0.0f,
          hi = ring == 0 ? 256.0f : ring == 1 ? 576.0f : ring == 2 ? 3600.0f : 1e29f; score = 1e30f;
    for (i = 0; i < cq48_graph->n; ++i) {
        float d, q[3], view[3];
        if (cq48_graph->nodes[i].component != cq48_component) continue;
        d = cq29_d2(from,cq48_graph->nodes[i].p);
        if (d < lo || d > hi || d >= score) continue;
        if (ring == 3 && cqfh_on() && cqfh_foe_half(owner, cq48_graph->nodes[i].p)) { ++cqfh_n; ++fh; continue; }   /* (CQFOEHALF) */
        memcpy(q,cq48_graph->nodes[i].p,sizeof q);
        if (!sv26_ground26(q,2.0f,4.0f) || fabsf(q[2]-cq48_graph->nodes[i].p[2])>2.0f) continue;
        memcpy(view,q,sizeof view); view[2] += .5f;
        if (sv26_seen(view)) continue;
        if (f1y && (sv26_distance(view, 0) < mind || sv26_distance(view, 1) < mind)) continue;
        if (!rsok(1, "graph node", q)) continue;   /* (RESPAWNOK) */
        best=i;score=d;memcpy(p,q,sizeof q);
    }
    } } }
    if (best < 0 && fh) {   /* (CQFOEHALF) */
        static int lf; ++cqfh_none;
        if (lf++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQFOEHALF] t %u owner %d front %d: no node but in the foe's half (%u refused so far, %u times none)\n",
            coop_now(), owner, front, cqfh_n, cqfh_none);
    }
    if (best < 0) return 0;
    tt_dbg("[CQ48] postspawn t %u owner %d front %d node %d distance %.2f at %.2f %.2f %.2f seen 0\n",
        coop_now(),owner,front,best,sqrtf(score),p[0],p[1],p[2]+.5f);
    return 1;
}

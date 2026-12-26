/* (CQMARCH, jefes43) round the obstacle. Two 15-minute matches of jefes43_t20: the men who stood still on a march had their order
 * accepted, brain state 4/10 and the same body states (3, 5, 9, 10, 11) as the men who were walking: running against a rock or a
 * seam, 12-30 s till CQ2Z/CQXZ3 put them on a node. Now a man with a march order who has not moved 0.8 u in 1.2 s gets a path
 * over the open cells of the map (A*, 1.5 u grid, 60 u about him, one search a frame at most) and what his own run lacks of
 * 5 u/s along it is added every frame, on checked floor and with no wall between; a blocked step marks its cell and the path is
 * searched again (6 times, then 6 s for the older rescues). It ends when he runs by himself, arrives, or meets a foe. A man in
 * another body state (idle, taunt) is not touched. Both sides alike. TT_VS_OLDCQMARCH=1: off. Log [CQMARCH] */
#define CQMR_N 81
#define CQMR_H 40
#define CQMR_C 1.5f
#define CQMR_P 80
static struct { uint32_t e, gt, ord, at, lt, cool, start; float g[3], ax, ay, lx, ly, nat, ast, bx[8], by[8]; float path[CQMR_P][2]; unsigned char n, k, nb, free; } cqmr[COOP_MAXCHARS];
static unsigned cqmr_ad; static int cqwu_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQWALKUP"); return v; }
static unsigned cqmr_found, cqmr_none, cqmr_done, cqmr_self, cqmr_foe, cqmr_gave, cqmr_blk, cqmr_idle, cqmr_lg; static float cqmr_u[2];
static int cqmr_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQMARCH"); tt_dbg("[CQMARCH] %s\n", v ? "on: a stuck march goes round" : "off (TT_VS_OLDCQMARCH)"); } return v; }
static void cqmr_goal(uint32_t e, uint32_t c, const float *p, uint32_t now)   /* cq33_move took or keeps this march */
{
    int i;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (coop_chars[i] == e) break;
    if (i >= coop_nchars || i >= COOP_MAXCHARS) return;
    if (cqmr[i].e != e) { memset(&cqmr[i], 0, sizeof cqmr[i]); cqmr[i].e = e; }
    else if ((cqmr[i].g[0] - p[0]) * (cqmr[i].g[0] - p[0]) + (cqmr[i].g[1] - p[1]) * (cqmr[i].g[1] - p[1]) > 36.0f) cqmr[i].n = 0;
    memcpy(cqmr[i].g, p, 3u * sizeof(float)); cqmr[i].gt = now | 1u; cqmr[i].ord = MEM32(c + 8u);
}
static float cqmr_gs[CQMR_N * CQMR_N]; static short cqmr_from[CQMR_N * CQMR_N]; static signed char cqmr_w[CQMR_N * CQMR_N], cqmr_cl[CQMR_N * CQMR_N];
static int cqmr_open(int i, int x, int y, float ox, float oy)
{
    int q = y * CQMR_N + x, b;
    if (cqmr_w[q] < 0) {
        float wx = ox + (float)(x - CQMR_H) * CQMR_C, wy = oy + (float)(y - CQMR_H) * CQMR_C;
        cqmr_w[q] = (signed char)(vs_union_walk(wx, wy) == 1 && !zona_reject(wx, wy, MEMF(cqmr[i].e + 0xF8u)));
        for (b = 0; b < cqmr[i].nb && b < 8; ++b)
            if (fabsf(cqmr[i].bx[b] - wx) < 1.2f && fabsf(cqmr[i].by[b] - wy) < 1.2f) cqmr_w[q] = 0;
    }
    return cqmr_w[q];
}
static int cqmr_search(int i)
{
    static struct { float f; int q; } hp[CQMR_N * CQMR_N * 3]; static int rev[CQMR_N * CQMR_N];
    static const signed char dx[8] = { 1, -1, 0, 0, 1, 1, -1, -1 }, dy[8] = { 0, 0, 1, -1, 1, -1, 1, -1 };
    float ox = MEMF(cqmr[i].e + 0xF0u), oy = MEMF(cqmr[i].e + 0xF4u), gx = (cqmr[i].g[0] - ox) / CQMR_C + CQMR_H, gy = (cqmr[i].g[1] - oy) / CQMR_C + CQMR_H;
    int n = 0, q, s = CQMR_H * CQMR_N + CQMR_H, best = -1, exp = 0, k, m; float bh = 1e9f, h0;
    for (q = 0; q < CQMR_N * CQMR_N; ++q) { cqmr_gs[q] = 1e9f; cqmr_from[q] = -1; cqmr_w[q] = -1; cqmr_cl[q] = 0; }
    h0 = sqrtf((gx - CQMR_H) * (gx - CQMR_H) + (gy - CQMR_H) * (gy - CQMR_H));
    cqmr_gs[s] = 0.0f; cqmr_w[s] = 1; hp[n].f = h0; hp[n++].q = s;
    while (n > 0 && exp < 3000) {
        int x, y, a, b; float hh;
        q = hp[0].q; --n; hp[0] = hp[n];
        for (a = 0; (b = 2 * a + 1) < n; a = b) { if (b + 1 < n && hp[b + 1].f < hp[b].f) ++b; if (hp[a].f <= hp[b].f) break; { float tf = hp[a].f; int tq = hp[a].q; hp[a] = hp[b]; hp[b].f = tf; hp[b].q = tq; } }
        if (cqmr_cl[q]) continue;
        cqmr_cl[q] = 1; ++exp; x = q % CQMR_N; y = q / CQMR_N;
        hh = sqrtf((gx - x) * (gx - x) + (gy - y) * (gy - y));
        if (hh < bh) { bh = hh; best = q; }
        if (hh <= 1.5f) break;
        if (x == 0 || y == 0 || x == CQMR_N - 1 || y == CQMR_N - 1) { best = q; bh = hh; break; }   /* (past the window: on that way) */
        for (k = 0; k < 8; ++k) {
            int nx = x + dx[k], ny = y + dy[k], nq = ny * CQMR_N + nx; float g;
            if (cqmr_cl[nq] || !cqmr_open(i, nx, ny, ox, oy)) continue;
            if (k >= 4 && (!cqmr_open(i, nx, y, ox, oy) || !cqmr_open(i, x, ny, ox, oy))) continue;
            g = cqmr_gs[q] + (k >= 4 ? 1.414f : 1.0f);
            if (nx > 0 && ny > 0 && nx < CQMR_N - 1 && ny < CQMR_N - 1 && (!cqmr_open(i, nx + 1, ny, ox, oy) || !cqmr_open(i, nx - 1, ny, ox, oy)
                || !cqmr_open(i, nx, ny + 1, ox, oy) || !cqmr_open(i, nx, ny - 1, ox, oy))) g += 0.7f;   /* (not along the wall) */
            if (g >= cqmr_gs[nq] || n >= CQMR_N * CQMR_N * 3 - 1) continue;
            cqmr_gs[nq] = g; cqmr_from[nq] = (short)q;
            hh = g + sqrtf((gx - nx) * (gx - nx) + (gy - ny) * (gy - ny));
            for (a = n++; a > 0 && hp[(a - 1) / 2].f > hh; a = (a - 1) / 2) hp[a] = hp[(a - 1) / 2];
            hp[a].f = hh; hp[a].q = nq;
        }
    }
    if (best < 0 || best == s || (cqmr_gs[best] < 2.0f && bh > 1.5f)) return 0;
    if (bh > 1.5f && best % CQMR_N != 0 && best / CQMR_N != 0 && best % CQMR_N != CQMR_N - 1 && best / CQMR_N != CQMR_N - 1 && bh > h0 - 3.0f) return 0;   /* (closed in: no nearer) */
    for (m = 0, q = best; q >= 0 && q != s && m < CQMR_N * CQMR_N; q = cqmr_from[q]) rev[m++] = q;
    for (k = 0; k < CQMR_P && k < m; ++k) {
        q = rev[m - 1 - k];
        cqmr[i].path[k][0] = ox + (float)(q % CQMR_N - CQMR_H) * CQMR_C; cqmr[i].path[k][1] = oy + (float)(q / CQMR_N - CQMR_H) * CQMR_C;
    }
    cqmr[i].n = (unsigned char)k; cqmr[i].k = 0;
    return k > 0;
}
static int cqmr_step(uint32_t e, float ux, float uy, float st)
{
    float h[3], n[3], f0, f1, g0, g1;
    h[0] = MEMF(e + 0xF0u); h[1] = MEMF(e + 0xF4u); h[2] = MEMF(e + 0xF8u);
    n[0] = h[0] + ux * st; n[1] = h[1] + uy * st;
    if (zona_reject(n[0], n[1], h[2]) && !zona_reject(h[0], h[1], h[2])) return 0;
    f0 = vs_ray(h[0], h[1], h[2] + 1.5f, h[0], h[1], h[2] - 2.5f);
    f1 = vs_ray(n[0], n[1], h[2] + 1.5f, n[0], n[1], h[2] - 2.5f);
    if (!(f0 >= 0.0f && f0 < 1.0f && f1 >= 0.0f && f1 < 1.0f)) return 0;
    g0 = h[2] + 1.5f - 4.0f * f0; g1 = h[2] + 1.5f - 4.0f * f1;
    /* (the wall is looked for 0.6 u ahead of him, not at the step's 0.15 u) */
    if (fabsf(g1 - g0) > 0.5f || vs_ray(h[0], h[1], h[2] + 1.0f, h[0] + ux * (st + 0.45f), h[1] + uy * (st + 0.45f), h[2] + 1.0f) < 0.97f) return 0;
    n[2] = h[2] + (g1 - g0);
    MEMF(e + 0xF0u) = n[0]; MEMF(e + 0xF4u) = n[1]; MEMF(e + 0xF8u) = n[2];
    MEMF(e + 0x90u) = n[0]; MEMF(e + 0x94u) = n[1];
    return 1;
}
static void cqmr_frame(uint32_t now)
{
    static uint32_t last, lt; uint32_t dt = now - last; int i, searched = 0;
    if (!cqmr_on() || vs_state != 0 || cq29_winner) { last = now; return; }
    if (!dt) return;
    last = now; if (dt > 50u) dt = 50u;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], c, st, foe; int side; float x, y, d2, dg, nat, mx, my;
        if (!e || cqmr[i].e != e) { cqmr[i].e = 0; continue; }
        if (!cqmr[i].gt || now - cqmr[i].gt > 9000u) { cqmr[i].n = 0; cqmr[i].at = 0; continue; }
        side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1; c = MEM32(e + 0x494u);
        /* (CQWALKUP, jefes43) the hub's wake-up (W10HUB) gives the same march again and with it a new order: the one a second lost
         * the clock here, so a man who ran against a rock for 100 s never got his way round (82226AB0, jefes43_t26). The new order is taken as this march's
         * while the goal was given in the last 3.5 s and he has no foe. TT_VS_OLDCQWALKUP=1: as before */
        if (cqwu_on() && side >= 0 && coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e && MEM32(c + 8u) && MEM32(c + 8u) != cqmr[i].ord
            && now - cqmr[i].gt < 3500u && !MEM32(c + 0xA0u)) { cqmr[i].ord = MEM32(c + 8u); ++cqmr_ad; }
        if (side < 0 || !cq_alive(e) || cq_party_actor(e) || coop_boss_kind(e) || coop_is_lurtz(e) || cqw_held(e, now)
            || !coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || MEM32(c + 8u) != cqmr[i].ord
            || cqd25_owns(e) || ords_blow(e, c, 0, now)) { cqmr[i].n = 0; cqmr[i].at = 0; continue; }
        x = MEMF(e + 0xF0u); y = MEMF(e + 0xF4u); st = MEM32(e + 0x408u);
        dg = (cqmr[i].g[0] - x) * (cqmr[i].g[0] - x) + (cqmr[i].g[1] - y) * (cqmr[i].g[1] - y);
        if (dg < 16.0f) { if (cqmr[i].n) ++cqmr_done; cqmr[i].n = 0; cqmr[i].at = 0; cqmr[i].nb = 0; continue; }
        if (!cqmr[i].at || (x - cqmr[i].ax) * (x - cqmr[i].ax) + (y - cqmr[i].ay) * (y - cqmr[i].ay) > 0.64f) { cqmr[i].at = now | 1u; cqmr[i].ax = x; cqmr[i].ay = y; }
        if (!(st == 3u || st == 5u || st == 9u || st == 10u || st == 11u)) {   /* (not running: no glide) */
            if (now - cqmr[i].at > 3000u && now - cqmr[i].at < 3000u + dt) ++cqmr_idle;
            if (cqmr[i].n && now - cqmr[i].at > 1500u) cqmr[i].n = 0;
            cqmr[i].lt = 0; continue;
        }
        if (!cqmr[i].n) {
            if (now - cqmr[i].at < 1200u || now < cqmr[i].cool || searched) continue;
            foe = cq_nearest(e, side, &d2);
            if (foe && d2 < 36.0f && cq14n_clear_melee(e, foe)) continue;
            searched = 1; cqmr[i].lt = 0;
            if (!cqmr_search(i)) {
                ++cqmr_none; cqmr[i].cool = now + 4000u;
                if (cqmr_lg++ < 60u || getenv("TT_VS_CQDEBUG")) tt_dbg("[CQMARCH] t %u side %d %08X st %u at %.1f %.1f: no way round to %.1f %.1f\n", now, side, e, st, x, y, cqmr[i].g[0], cqmr[i].g[1]);
                continue;
            }
            ++cqmr_found; cqmr[i].start = now; cqmr[i].nat = cqmr[i].ast = 0.0f; cqmr[i].free = 0;
            if (cqmr_lg++ < 60u || getenv("TT_VS_CQDEBUG")) tt_dbg("[CQMARCH] t %u side %d %08X st %u brain %u at %.1f %.1f %.1f: %u cells round to %.1f %.1f (blocked %u)\n", now, side, e, st, MEM32(c + 0x58u), x, y, MEMF(e + 0xF8u), cqmr[i].n, cqmr[i].g[0], cqmr[i].g[1], cqmr[i].nb);
        }
        if (now - cqmr[i].start > 500u && ((now / 250u) + (uint32_t)i) % 4u == 0u) {   /* (a foe at hand: the fight has him) */
            foe = cq_nearest(e, side, &d2);
            if (foe && d2 < 36.0f && cq14n_clear_melee(e, foe)) { ++cqmr_foe; cqmr[i].n = 0; cqmr[i].at = 0; continue; }
        }
        mx = cqmr[i].lt ? x - cqmr[i].lx : 0.0f; my = cqmr[i].lt ? y - cqmr[i].ly : 0.0f;
        while (cqmr[i].k < cqmr[i].n && (cqmr[i].path[cqmr[i].k][0] - x) * (cqmr[i].path[cqmr[i].k][0] - x) + (cqmr[i].path[cqmr[i].k][1] - y) * (cqmr[i].path[cqmr[i].k][1] - y) < 0.8f) ++cqmr[i].k;
        if (cqmr[i].k >= cqmr[i].n) { ++cqmr_done; cqmr[i].n = 0; cqmr[i].at = 0; cqmr[i].nb = 0; continue; }
        {
            float tx = cqmr[i].path[cqmr[i].k][0] - x, ty = cqmr[i].path[cqmr[i].k][1] - y, d = sqrtf(tx * tx + ty * ty), a, full;
            tx /= d; ty /= d;
            nat = mx * tx + my * ty; full = sqrtf(mx * mx + my * my) * 1000.0f / (float)dt;
            if (full > 3.0f && full < 20.0f) { if (cqmr[i].free < 250u) ++cqmr[i].free; } else if (cqmr[i].free) --cqmr[i].free;
            if (cqmr[i].free >= 25u) { ++cqmr_self; cqmr[i].n = 0; cqmr[i].at = 0; cqmr[i].nb = 0; continue; }   /* (he runs by himself) */
            if (nat > 0.0f && nat < 1.0f) cqmr[i].nat += nat;
            a = 5.0f - nat * 1000.0f / (float)dt; if (a > 5.0f) a = 5.0f;
            aim_face(e, tx, ty);
            if (a > 0.05f) {
                float s = a * (float)dt / 1000.0f; if (s > d) s = d;
                if (cqmr_step(e, tx, ty, s)) { cqmr[i].ast += s; cqmr_u[side] += s; }
                else {
                    int b = cqmr[i].nb; ++cqmr_blk;
                    if (b >= 6) { ++cqmr_gave; cqmr[i].n = 0; cqmr[i].nb = 0; cqmr[i].cool = now + 6000u; cqmr[i].at = 0; continue; }
                    cqmr[i].bx[b] = cqmr[i].path[cqmr[i].k][0]; cqmr[i].by[b] = cqmr[i].path[cqmr[i].k][1]; cqmr[i].nb = (unsigned char)(b + 1);
                    cqmr[i].n = 0; cqmr[i].cool = 0; cqmr[i].at = now - 1200u; if (!cqmr[i].at) cqmr[i].at = 1u; cqmr[i].ax = x; cqmr[i].ay = y;
                    continue;
                }
            }
        }
        cqmr[i].lt = now; cqmr[i].lx = MEMF(e + 0xF0u); cqmr[i].ly = MEMF(e + 0xF4u);
    }
    if (now - lt >= 10000u) {
        lt = now;
        tt_dbg("[CQMARCH] t %u ways %u (none %u) ended: there %u, runs by himself %u, foe %u, gave up %u; blocked steps %u; not running 3 s %u; added u I/R %.0f/%.0f; orders renewed under way %u\n",
            now, cqmr_found, cqmr_none, cqmr_done, cqmr_self, cqmr_foe, cqmr_gave, cqmr_blk, cqmr_idle, cqmr_u[0], cqmr_u[1], cqmr_ad);
    }
}

/* GRAVBACK (2026-12-22): every character that moves is on one of the game's lists (the object at [0x49E8D8], run once a
 * frame by 0x000C79B0), and only the ones on it fall, land and follow the ground (0x000B9530). OnSpawn (0x80E50 ->
 * 0xB8E40) puts him there; when he dies the game takes him off. The new modes raise the dead themselves, without an
 * OnSpawn, so from his second life on a soldier kept one height for ever: he walked ten metres under a hill or slid
 * through the air (88 % of Isengard's steps in a match, 52 % of Rohan's: the side that dies more). Twice a second the
 * living who are not on the list are set on their floor and put back, with the mask of 0x80E50; a second entry of the
 * same one is retired. TT_VS_OLDGRAVBACK=1: off. Log: [GRAVBACK]. */
static int gvb_on(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDGRAVBACK") == NULL; return v; }
static float gvb_floor(float x, float y, float z)   /* the floor to stand on: just below, else the one he is buried under */
{
    static const float up[4] = { 1.0f, 4.0f, 9.0f, 16.0f };
    int k;
    for (k = 0; k < 4; k++) {
        float g = tt_vs_ground_below(x, y, z + up[k], up[k] + (k ? 0.0f : 6.0f));
        if (g == g) return g;
    }
    { float g = tt_vs_ground_below(x, y, z, 40.0f); return g; }
}
static void gravback_run(uint32_t list)
{
    static uint32_t next, logt, lvl, n_back, n_twice, n_lift, n_drop, n_none;
    uint32_t now = coop_now(), q; int i, k, guard;
    static uint32_t seen[COOP_MAXCHARS];
    if (!gvb_on() || !list || list != MEM32(0x49E8D8u) || !(tt_vs_survival() || tt_vs_conquest())) return;
    if (lvl != coop_level_n) { lvl = coop_level_n; next = 0; n_back = n_twice = n_lift = n_drop = n_none = 0; }
    if (next && (int32_t)(now - next) < 0) return;
    next = now + 500u;
    memset(seen, 0, sizeof seen);
    for (q = MEM32(list + 4), guard = 0; q >= 0x10000u && guard < 2000; q = MEM32(q + 4), guard++) {
        uint32_t a = MEM32(q + 8);
        if (MEM8(q) & 0x40u) continue;
        for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; i++) if (coop_chars[i] == a) {
            if (seen[i]) { MEM32(q) |= 0x40u; n_twice++; } else seen[i] = 1;
            break;
        }
    }
    for (i = 0, k = 0; i < coop_nchars && i < COOP_MAXCHARS; i++) {
        uint32_t e = coop_chars[i], args[3]; float x, y, z, g;
        if (seen[i] || !coop_va_ok(e, 0x540u) || (int32_t)MEM32(e + 0x2FC) <= 0) continue;
        if ((MEM32(e + 0x110) & 0x7000u) != 0x7000u || MEM8(e + 0x3B8)) continue;
        if (MEM32(e + 0x114) != 1u && MEM32(e + 0x114) != 2u && MEM32(e + 0x114) != 3u) continue;
        x = MEMF(e + 0xF0); y = MEMF(e + 0xF4); z = MEMF(e + 0xF8);
        if (z < -150.0f) continue;                       /* (parked under the map) */
        g = gvb_floor(x, y, z);
        if (g != g) { n_none++; continue; }              /* (no floor at all: the rescues have him) */
        if (g > z + 0.5f || g < z - 0.5f) {
            uint32_t b = MEM32(e + 0x494); float p[3];
            if (g > z) n_lift++; else n_drop++;
            p[0] = x; p[1] = y; p[2] = g + 0.1f;
            vs_set_position(e, p);
            MEMF(e + 0xF8) = MEMF(e + 0x98) = MEMF(e + 0x138) = MEMF(e + 0x148) = p[2];
            if (coop_va_ok(b, 0x100u)) MEMF(b + 0xF0) = p[2];
        }
        MEMF(e + 0x140) = x; MEMF(e + 0x144) = y; MEMF(e + 0x148) = MEMF(e + 0xF8);
        MEMF(e + 0x2B0) = 0.0f; MEMF(e + 0x2B4) = -0.1f;
        args[0] = e;
        args[1] = MEM32(e + 0x114) == 1u ? 0x81800086u + (MEM8(0x1B0C58u) ? 0u : 8u) : 0x80008Cu + (MEM8(0x1B0C58u) ? 0u : 2u);
        args[2] = 0;
        tt_gcall(0x000B8E40u, list, 3, args);
        n_back++; k++;
        if (n_back <= 40u) tt_dbg("[GRAVBACK] t %u %08X '%s' side %u back on the ground's list at %.1f %.1f z %.2f (floor %.2f)\n",
                                  now, e, coop_nm(e), MEM32(e + 0x114), x, y, z, g);
    }
    if ((int32_t)(now - logt) > 0 || !logt) { logt = now + 30000u;
        tt_dbg("[GRAVBACK] t %u: put back %u, raised %u, lowered %u, no floor %u, double %u; %d on the list\n", now, n_back, n_lift, n_drop, n_none, n_twice, guard); }
}
/* GRAVCATCH (2026-12-22): a soldier back on the list whose feet are a hair under the floor (carried up a slope with an old
 * height, or put down across a seam) starts the ball sweep of 0xB9530 beneath it, meets nothing and falls for ever: from 6
 * to 49 a match with GRAVBACK. Called after each step: the last place he stood is kept; once he falls 2.5 u below it with
 * no floor in the next 40 he is set on the floor over his head, or back on that last place. TT_VS_OLDGRAVCATCH=1: off.
 * Log: [GRAVCATCH]. */
static void gvc_set(uint32_t a, const float *q)
{
    uint32_t k, b = MEM32(a + 0x494);
    vs_set_position(a, (float *)q);
    for (k = 0; k < 3u; k++) MEMF(a + 0xF0 + 4 * k) = MEMF(a + 0x90 + 4 * k) = MEMF(a + 0x130 + 4 * k) = MEMF(a + 0x140 + 4 * k) = q[k];
    MEMF(a + 0x2B0) = 0.0f; MEMF(a + 0x2B4) = -0.1f;
    if (coop_va_ok(b, 0x100u)) for (k = 0; k < 3u; k++) MEMF(b + 0xE8 + 4 * k) = q[k];
}
/* GRAVHOLD (2026-12-22): in the i4 match of t25 the net brought one man (Gimli) back 1461 times in 9 minutes: the ball sweep never met
 * the floor for him, though it was there. Now the place kept as "where he stood" must have a floor under it, and after three falls in 6 s
 * he is held on the floor by us for 5 s (each 33 ms, from the ground under his feet). TT_VS_OLDGRAVHOLD=1: the net alone */
static void gvc_step(uint32_t a)
{
    static int on = -1, hold = -1;
    static struct { uint32_t a, t; float p[3]; uint32_t chk, ft, n, hu, ok; float good[3]; } g[512];
    static uint32_t n_hold, n_step;
    static uint32_t n_up, n_back, n_none, lvl, logt;
    uint32_t now, h, k; float v, x, y, z, f, q[3];
    if (on < 0) on = getenv("TT_VS_OLDGRAVCATCH") == NULL;
    if (hold < 0) hold = getenv("TT_VS_OLDGRAVHOLD") == NULL;
    if (!on || !gvb_on() || !(tt_vs_survival() || tt_vs_conquest())) return;
    if (a == coop_first_char || a == coop_p2 || (MEM32(a + 0x110) & 0x7000u) != 0x7000u || (int32_t)MEM32(a + 0x2FC) <= 0) return;
    if (MEM32(a + 0x114) != 2u && MEM32(a + 0x114) != 3u) return;
    if (lvl != coop_level_n) { lvl = coop_level_n; memset(g, 0, sizeof g); n_up = n_back = n_none = n_hold = n_step = 0; logt = 0; }
    for (h = (a >> 4) * 2654435761u >> 23, k = 0; k < 16u && g[h].a && g[h].a != a; k++) h = (h + 1u) & 511u;
    if (k >= 16u) return;
    now = coop_now(); v = MEMF(a + 0x2B4); x = MEMF(a + 0xF0); y = MEMF(a + 0xF4); z = MEMF(a + 0xF8);
    if (z < -150.0f) { g[h].a = 0; return; }
    if (g[h].a != a) { memset(&g[h], 0, sizeof g[h]); g[h].a = a; }
    if (hold && g[h].hu) {
        if ((int32_t)(now - g[h].hu) >= 0) g[h].hu = 0;
        else {
            if (v > -0.13f || (int32_t)(now - g[h].chk) < 0) return;
            g[h].chk = now + 33u;
            f = tt_vs_ground_below(x, y, z + 1.5f, 5.0f);
            if (f == f) { q[0] = x; q[1] = y; q[2] = f + 0.05f; }
            else if (g[h].ok) { q[0] = g[h].good[0]; q[1] = g[h].good[1]; q[2] = g[h].good[2]; }
            else return;
            gvc_set(a, q); n_step++; return;
        }
    }
    if (v > -0.16f) { g[h].p[0] = x; g[h].p[1] = y; g[h].p[2] = z; g[h].t = now | 1u;
        if (hold && (int32_t)(now - g[h].ok) > 400) { f = tt_vs_ground_below(x, y, z + 1.0f, 2.5f); g[h].ok = now | 1u;
            if (f == f) { g[h].good[0] = x; g[h].good[1] = y; g[h].good[2] = f + 0.1f; } else if (g[h].good[2] == 0.0f) g[h].ok = 0; }
        return; }
    if (!g[h].t || v > -0.45f || z > g[h].p[2] - 2.5f || (int32_t)(now - g[h].chk) < 0) return;
    g[h].chk = now + 100u;
    f = tt_vs_ground_below(x, y, z, 40.0f);
    if (f == f) return;                                   /* (a real drop, with its floor) */
    q[0] = x; q[1] = y;
    f = tt_vs_ground_below(x, y, g[h].p[2] + 3.0f, 9.0f);
    if (f != f) f = tt_vs_ground_below(x, y, g[h].p[2] + 10.0f, 20.0f);
    if (f == f) { q[2] = f + 0.15f; n_up++; }
    else {
        float dx = x - g[h].p[0], dy = y - g[h].p[1];
        if (dx * dx + dy * dy > 900.0f) { n_none++; return; }   /* (moved since: the rescues have him) */
        q[0] = g[h].p[0]; q[1] = g[h].p[1]; q[2] = g[h].p[2] + 0.15f; n_back++;
        dx = x - g[h].good[0]; dy = y - g[h].good[1];
        if (hold && g[h].ok && dx * dx + dy * dy < 900.0f) memcpy(q, g[h].good, sizeof q);
        f = tt_vs_ground_below(q[0], q[1], q[2] + 1.5f, 5.0f);
        if (f == f) q[2] = f + 0.15f;
    }
    if (n_up + n_back <= 60u)
        tt_dbg("[GRAVCATCH] t %u %08X '%s' side %u fell from %.1f %.1f %.2f to %.1f %.1f %.2f: %s %.2f (state %u)\n", now, a, coop_nm(a), MEM32(a + 0x114),
               g[h].p[0], g[h].p[1], g[h].p[2], x, y, z, q[0] == x && q[1] == y ? "floor over him" : "back where he stood", q[2], MEM32(a + 0x408));
    gvc_set(a, q);
    if (hold) {
        if (now - g[h].ft > 6000u) { g[h].ft = now; g[h].n = 0; }
        if (++g[h].n >= 3u) {
            uint32_t list = MEM32(0x49E8D8), e, mask = 0, w0 = 0, guard;
            g[h].n = 0; g[h].hu = (now + 5000u) | 1u; g[h].chk = 0; n_hold++;
            if (coop_va_ok(list, 0x14u)) for (e = MEM32(list + 4), guard = 0; e >= 0x10000u && guard < 2000u; e = MEM32(e + 4), guard++) if (MEM32(e + 8) == a) { mask = MEM32(e + 0x14); w0 = MEM32(e); break; }
            if (n_hold <= 30u) tt_dbg("[GRAVHOLD] t %u %08X '%s' side %u held at %.1f %.1f %.2f: radius %.2f mask %08X entry %08X 110 %08X 2A4 %08X kind %X\n", now, a, coop_nm(a), MEM32(a + 0x114),
                                     q[0], q[1], q[2], MEMF(a + 0x2AC), mask, w0, MEM32(a + 0x110), MEM32(a + 0x2A4), MEM32(a + 0x2F0));
        }
    }
    if (!logt || (int32_t)(now - logt) > 0) { logt = now + 30000u; tt_dbg("[GRAVCATCH] t %u: up to the floor %u, back %u, too far %u; held %u times, %u steps\n", now, n_up, n_back, n_none, n_hold, n_step); }
}

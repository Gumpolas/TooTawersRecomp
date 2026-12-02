/* ---- The128ReBits mod, block 6 (research): TT_VS_ARENAGRID=R -- the ground round the round's start, for an arena's file.
 * Once a level, in its first round's fight: a grid of 2 units over R (default 60) either way of the middle of players 1 and
 * 2, 40 cells a frame. Each cell: the ground by a ray down (12 over to 20 under their height), the pathmap there at that
 * height (vs_union_walk_z), the level's start test (vs_spot_ok), the room over it (a ray 4 up) and a wall to the next cell
 * east and north (rays 1.2 over the ground). [ARENAGRID] lines, read by arena_grid_b6.py; and the level's own points
 * ([ARENAPT]). Nothing is moved: no change to the game. */
/* (block 6) once: the TT_VS* variables set (TOGGLES_VS.md has them all, what each does and whether it is still needed) */
static void vs_toggles_log(void)
{
    static int done; char line[900]; int n = 0, len = 0;
#if defined(_WIN32)
    extern char *GetEnvironmentStringsA(void); extern int FreeEnvironmentStringsA(char *); char *env, *s;
    if (done) return; done = 1;
    if (!(env = GetEnvironmentStringsA())) return;
    line[0] = 0;
    for (s = env; *s; s += strlen(s) + 1) { size_t l = strlen(s);
        if (strncmp(s, "TT_VS", 5)) continue;
        n++; if (len + (int)l + 2 >= (int)sizeof line) { tt_dbg("[VS] TOGGLES%s\n", line); line[0] = 0; len = 0; }
        len += snprintf(line + len, sizeof line - (size_t)len, " %s", s); }
    FreeEnvironmentStringsA(env);
#else
    if (done) return; done = 1; line[0] = 0;
#endif
    tt_dbg("[VS] TOGGLES%s%s (%d set; TOGGLES_VS.md)\n", line, n ? "" : " none", n);
}
static void vs_arena_grid(void)
{
    static unsigned done = ~0u; static int on, n, i; static float cx, cy, cz, R;
    const char *e = getenv("TT_VS_ARENAGRID"); uint32_t a, b; int k;
    if (!e || done == coop_level_n) return;
    if (!on) {
        if (!tt_vs_round_live() || (a = coop_first_char) < 0x10000u || (b = coop_p2) < 0x10000u) return;
        R = (float)atof(e); if (R < 10.0f || R > 120.0f) R = 60.0f;
        cx = 0.5f * (MEMF(a + 0xF0) + MEMF(b + 0xF0)); cy = 0.5f * (MEMF(a + 0xF4) + MEMF(b + 0xF4)); cz = 0.5f * (MEMF(a + 0xF8) + MEMF(b + 0xF8));
        n = 2 * (int)(R / 2.0f) + 1; i = 0; on = 1;
        tt_dbg("[ARENAGRID] BEGIN level=%u code=%u center=%.3f,%.3f,%.3f step=2 n=%d P1=%.3f,%.3f,%.3f P2=%.3f,%.3f,%.3f\n", MEM32(0x1BB2A4u), coop_level_n, cx, cy, cz, n,
            MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8), MEMF(b + 0xF0), MEMF(b + 0xF4), MEMF(b + 0xF8));
        for (k = coop_reckey_lv0; k < coop_nreckey; k++) { uint32_t r = coop_reckey[k].rec; char nm[16]; int c; float x, y, z;
            if (r < 0x10000u || r >= 0x88000000u) continue;
            for (c = 0; c < 15 && MEM8(r + 8 + c) >= 32 && MEM8(r + 8 + c) < 127; c++) nm[c] = (char)MEM8(r + 8 + c); nm[c] = 0;
            if (!vs_point_name(nm)) continue;
            x = MEMF(r + 0x28); y = MEMF(r + 0x2C); z = MEMF(r + 0x30);
            if (!(x == x) || !(y == y) || !(z == z) || fabsf(x) > 5000.0f || fabsf(y) > 5000.0f || fabsf(z) > 5000.0f) continue;
            tt_dbg("[ARENAPT] %s %.3f %.3f %.3f walk=%d spot=%d\n", nm, x, y, z, vs_union_walk(x, y), vs_spot_ok(x, y, z)); }
        return;
    }
    for (k = 0; k < 40 && i < n * n; k++, i++) {
        float x = cx + 2.0f * (float)(i % n - n / 2), y = cy + 2.0f * (float)(i / n - n / 2), f, gz, hd, wx, wy;
        f = vs_ray(x, y, cz + 12.0f, x, y, cz - 20.0f); if (f >= 1.0f) continue;
        gz = cz + 12.0f - 32.0f * f;
        hd = vs_ray(x, y, gz + 0.3f, x, y, gz + 4.3f);
        wx = vs_ray(x, y, gz + 1.2f, x + 2.0f, y, gz + 1.2f);
        wy = vs_ray(x, y, gz + 1.2f, x, y + 2.0f, gz + 1.2f);
        tt_dbg("[ARENAGRID] %.1f %.1f %.3f walk=%d spot=%d head=%.2f wx=%.2f wy=%.2f\n", x, y, gz, vs_union_walk_z(x, y, gz), vs_spot_ok(x, y, gz + 0.5f), hd, wx, wy);
    }
    if (i >= n * n) { tt_dbg("[ARENAGRID] END level=%u cells=%d\n", MEM32(0x1BB2A4u), n * n); done = coop_level_n; on = 0; }
}

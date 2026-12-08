/* The128ReBits mod v2: arena data and placement (block 1).
 * Included after vs_safe/round-position storage. No data => existing code paths.
 * All lengths and coordinates use the game's world units; headings in degrees. */
typedef struct { float p[3], heading; } VsArenaPoint;
/* (C2e) every player in the match: vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4), but the arena -- ours --
 * places, frames and leashes them all */
static int vs_arena_n(void) { extern int tt_coop_nplayers(void); int n = vs_nslots();
    if (n <= 2 && tt_vs_on() && coop_mode() == 3) { n = tt_coop_nplayers(); if (n < 2) n = 2; if (n > 4) n = 4; }
    return n; }
typedef struct { float v[6]; int cylinder; } VsArenaOccluder;
typedef struct {
    int loaded, kill_ok, ceiling_ok, nb, ns[5], nr, camera_ok, volume_ok, no;
    float kill_z, ceiling_z, bounds[64][2];
    VsArenaPoint spawn[5][4], respawn[64];
    float min_dist, max_dist, min_height, max_height, heading[16], fallback[6], volume[6];
    int nh, fallback_ok;
    VsArenaOccluder occluder[128];
} VsArena;
static VsArena vs_arena;
static unsigned vs_arena_level = ~0u;
static int vs_arena_placed_round = -1;
static uint32_t vs_arena_actors[VS_MAXP], vs_arena_seen_at, vs_arena_placed_at;
static float vs_ray(float ax, float ay, float az, float bx, float by, float bz);
static int vs_union_walk(float x, float y);
static void vs_arena_grid(void); static void vs_toggles_log(void);   /* (block 6, versus_arena_grid.inc) */

static int vs_arena_old(void) { const char *v = getenv("TT_VS_OLD1"); return v && atoi(v) == 1; }
static int vs_arena_floats(char *s, float *out, int cap)
{
    int n = 0; char *end;
    while (*s && n < cap) {
        double v = strtod(s, &end);
        if (end == s || !isfinite(v) || fabs(v) > 100000.0) return 0;
        out[n++] = (float)v; s = end;
        while (*s == ' ' || *s == '\t') s++;
        if (*s != ',') break;
        s++;
    }
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
    return *s ? 0 : n;
}
static char *vs_arena_trim(char *s)
{
    char *e; while (*s == ' ' || *s == '\t') s++;
    e = s + strlen(s); while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}
static void vs_arena_load(void)
{
    static const char *const names[14] = { "mount_doom", "weathertop", "gates_of_moria", "balins_tomb", "amon_hen", "fangorn", "plains_of_rohan", "westfold", "road_to_helms_deep", "deeping_wall", "breached_wall", "hornburg_courtyard", "orthanc", "orthanc_summit" };
    /* The generated headers cannot include stdio.h: use the existing opaque CRT ABI. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
    TT_LIBC(void *fopen(const char *, const char *)) TT_LIBC(char *fgets(char *, int, void *)) TT_LIBC(int fclose(void *))
#pragma clang diagnostic pop
    unsigned lv = MEM32(0x1BB2A4u); char path[512], line[1024], section[40] = ""; void *fp;
    int bad[10] = { 0 }, row = 0, arena_level = -1, camera_keys = 0;
    if (vs_arena_level == coop_level_n) return;
    vs_arena_level = coop_level_n; memset(&vs_arena, 0, sizeof vs_arena);
    vs_arena_placed_round = -1; vs_arena_seen_at = vs_arena_placed_at = 0; memset(vs_arena_actors, 0, sizeof vs_arena_actors);
    vs_arena.min_dist = 16; vs_arena.max_dist = 45; vs_arena.min_height = 8; vs_arena.max_height = 22;
    if (vs_arena_old()) { tt_dbg("[ARENA] %u: TT_VS_OLD1=1, colocacion anterior\n", lv); return; }
    if (lv >= 14u) return;
    { extern int tt_vs_sv_whole(void); if (tt_vs_sv_whole()) { tt_dbg("[ARENA] %u: Supervivencia, mapa entero (sin perfil de arena)\n", lv); return; } }   /* (B22) */
    { extern int tt_vs_conquest(void);   /* (FIN10A) Amon Hen's Conquest: the whole river walk, not the duel ring (its fence pulled P1 back), as the old .bat's empty folder; TT_VS_OLDFIN10A=1 */
        if (lv == 4u && tt_vs_conquest() && !getenv("TT_VS_OLDFIN10A")) { tt_dbg("[ARENA] %u: Conquista, mapa entero (sin perfil de arena)\n", lv); return; } }
    if (getenv("TT_VS_OLD6") && atoi(getenv("TT_VS_OLD6")) == 1 && lv != 2u && lv != 5u && lv != 6u) { tt_dbg("[ARENA] %u: TT_VS_OLD6=1, sin perfil del bloque 6, heuristica completa\n", lv); return; }   /* (block 6) */
    { char dir[400] = "versus/arenas"; const char *custom = getenv("TT_VS_ARENADIR");
#if defined(_WIN32)
        if (!custom) { extern unsigned long GetModuleFileNameA(void *, char *, unsigned long); char exe[360] = ""; char *slash;
            unsigned long len = GetModuleFileNameA(NULL, exe, sizeof exe);
            if (len > 0 && len < sizeof exe && (slash = strrchr(exe, '\\'))) { *slash = 0; snprintf(dir, sizeof dir, "%s/versus/arenas", exe); }
        }
#endif
        snprintf(path, sizeof path, "%s/%02u_%s.ini", custom ? custom : dir, lv, names[lv]);
    }
    fp = fopen(path, "rb");
    if (!fp) { tt_dbg("[ARENA] %u: sin fichero %s, heuristica completa\n", lv, path); return; }
    while (fgets(line, sizeof line, fp)) {
        char *s, *eq, *comment; float v[16]; int n, idx = -1; row++;
        comment = strpbrk(line, ";#"); if (comment) *comment = 0;
        s = vs_arena_trim(line); if (!*s) continue;
        if (*s == '[') { char *e = strchr(s, ']'); if (!e || e[1] || (size_t)(e - s - 1) >= sizeof section) { section[0] = 0; continue; } *e = 0; snprintf(section, sizeof section, "%s", s + 1); continue; }
        eq = strchr(s, '='); if (!eq) continue; *eq++ = 0; s = vs_arena_trim(s); eq = vs_arena_trim(eq);
        if (!strcmp(section, "arena") && !strcmp(s, "name")) continue;
        n = vs_arena_floats(eq, v, 16);
        if (!strcmp(section, "arena")) {
            if (!strcmp(s, "level") && n == 1) arena_level = (int)v[0];
            else if (!strcmp(s, "kill_z") && n == 1) { vs_arena.kill_z = v[0]; vs_arena.kill_ok = 1; }
            else if (!strcmp(s, "ceiling_z") && n == 1) { vs_arena.ceiling_z = v[0]; vs_arena.ceiling_ok = 1; }
        } else if (!strcmp(section, "bounds")) {
            idx = 0; if (!strcmp(s, "p") && n == 2 && vs_arena.nb < 64) memcpy(vs_arena.bounds[vs_arena.nb++], v, 2 * sizeof(float)); else bad[idx] = 1;
        } else if (!strncmp(section, "spawns", 6) && strlen(section) == 7 && section[6] >= '2' && section[6] <= '4') {
            int k = section[6] - '0'; idx = k;
            if (!strcmp(s, "s") && n == 4 && vs_arena.ns[k] < k) { VsArenaPoint *p = &vs_arena.spawn[k][vs_arena.ns[k]++]; memcpy(p->p, v, 3 * sizeof(float)); p->heading = v[3]; } else bad[idx] = 1;
        } else if (!strcmp(section, "respawn")) {
            idx = 5; if (!strcmp(s, "r") && (n == 3 || n == 4) && vs_arena.nr < 64) { VsArenaPoint *p = &vs_arena.respawn[vs_arena.nr++]; memcpy(p->p, v, 3 * sizeof(float)); p->heading = n == 4 ? v[3] : 0; } else bad[idx] = 1;
        } else if (!strcmp(section, "camera")) {
            idx = 6;
            if (!strcmp(s, "min_dist") && n == 1) { vs_arena.min_dist = v[0]; camera_keys |= 1; }
            else if (!strcmp(s, "max_dist") && n == 1) { vs_arena.max_dist = v[0]; camera_keys |= 2; }
            else if (!strcmp(s, "min_height") && n == 1) vs_arena.min_height = v[0];
            else if (!strcmp(s, "max_height") && n == 1) vs_arena.max_height = v[0];
            else if (!strcmp(s, "pref_heading") && n > 0) { memcpy(vs_arena.heading, v, n * sizeof(float)); vs_arena.nh = n; }
            else if (!strcmp(s, "fallback") && n == 6) { memcpy(vs_arena.fallback, v, sizeof vs_arena.fallback); vs_arena.fallback_ok = 1; }
            else bad[idx] = 1;
        } else if (!strcmp(section, "camera_volume")) {
            idx = 7; if (!strcmp(s, "box") && n == 6 && !vs_arena.volume_ok) { memcpy(vs_arena.volume, v, sizeof vs_arena.volume); vs_arena.volume_ok = 1; } else bad[idx] = 1;
        } else if (!strcmp(section, "occluder")) {
            idx = 8; if (((!strcmp(s, "cyl") && n == 5 && v[3] > 0 && v[4] > 0) || (!strcmp(s, "box") && n == 6 && v[3] > v[0] && v[4] > v[1] && v[5] > v[2])) && vs_arena.no < 128) {
                VsArenaOccluder *o = &vs_arena.occluder[vs_arena.no++]; o->cylinder = n == 5; memcpy(o->v, v, n * sizeof(float));
            } else bad[idx] = 1;
        }
        if (idx >= 0 && bad[idx]) tt_dbg("[ARENA] %u: linea %d [%s] invalida, heuristica para la seccion\n", lv, row, section);
    }
    fclose(fp);
    if (arena_level != (int)lv) { memset(&vs_arena, 0, sizeof vs_arena); tt_dbg("[ARENA] %u: level ausente o distinto, heuristica completa\n", lv); return; }
    vs_arena.loaded = 1;
    if (bad[0] || vs_arena.nb < 3) vs_arena.nb = 0;
    { int k; for (k = 2; k <= 4; k++) if (bad[k] || vs_arena.ns[k] != k) vs_arena.ns[k] = 0; }
    if (bad[5]) vs_arena.nr = 0;
    vs_arena.camera_ok = !bad[6] && camera_keys == 3 && vs_arena.min_dist > 0 && vs_arena.max_dist >= vs_arena.min_dist && vs_arena.max_dist <= 45 && vs_arena.max_height >= vs_arena.min_height;
    if (bad[7] || vs_arena.volume[3] <= vs_arena.volume[0] || vs_arena.volume[4] <= vs_arena.volume[1] || vs_arena.volume[5] <= vs_arena.volume[2]) vs_arena.volume_ok = 0;
    if (bad[8]) vs_arena.no = 0;
    { extern int tt_vs_survival(void); const char *o = getenv("TT_VS_OLD20");   /* (B20) Survival: the start as the file says, then the whole level -- no fence nor camera box */
        if (tt_vs_survival() && vs_nslots() <= 2 && !getenv("TT_VS_SVARENA") && !(o && atoi(o) == 1)) { vs_arena.nb = 0; vs_arena.volume_ok = 0; tt_dbg("[ARENA] %u: Survival, the whole level: no fence nor camera box\n", lv); } }
    tt_dbg("[ARENA] %u: cargado %s bounds=%d spawns=%d/%d/%d respawn=%d occluder=%d\n", lv, path, vs_arena.nb, vs_arena.ns[2], vs_arena.ns[3], vs_arena.ns[4], vs_arena.nr, vs_arena.no);
    if (!vs_arena.kill_ok) tt_dbg("[ARENA] %u: [arena] kill_z sin datos, heuristica\n", lv);
    if (!vs_arena.ceiling_ok) tt_dbg("[ARENA] %u: [arena] ceiling_z sin datos, heuristica\n", lv);
    if (!vs_arena.nb) tt_dbg("[ARENA] %u: [bounds] sin datos, heuristica\n", lv);
    { int k; for (k = 2; k <= 4; k++) if (!vs_arena.ns[k]) tt_dbg("[ARENA] %u: [spawns%d] sin datos, heuristica\n", lv, k); }
    if (!vs_arena.nr) tt_dbg("[ARENA] %u: [respawn] sin datos, heuristica\n", lv);
    if (!vs_arena.camera_ok) tt_dbg("[ARENA] %u: [camera] sin datos, heuristica\n", lv);
    if (!vs_arena.volume_ok) tt_dbg("[ARENA] %u: [camera_volume] sin datos, heuristica\n", lv);
    if (!vs_arena.no) tt_dbg("[ARENA] %u: [occluder] sin datos, heuristica\n", lv);
}
static int vs_arena_inside(float x, float y)
{
    int i, j, inside = 0;
    if (!vs_arena.nb) return 1;
    for (i = 0, j = vs_arena.nb - 1; i < vs_arena.nb; j = i++) {
        float ax = vs_arena.bounds[j][0], ay = vs_arena.bounds[j][1], bx = vs_arena.bounds[i][0], by = vs_arena.bounds[i][1];
        float dx = bx - ax, dy = by - ay, t = ((x - ax) * dx + (y - ay) * dy) / fmaxf(dx * dx + dy * dy, 1e-6f);
        t = fmaxf(0, fminf(1, t)); if (hypotf(x - ax - t * dx, y - ay - t * dy) < 0.001f) return 1;
        if ((ay > y) != (by > y) && x < (bx - ax) * (y - ay) / (by - ay) + ax) inside = !inside;
    }
    return inside;
}
static int vs_arena_ground(const VsArenaPoint *c, float *p)
{
    float f, z;
    if (!vs_arena_inside(c->p[0], c->p[1])) return 0;
    f = vs_ray(c->p[0], c->p[1], c->p[2] + 2, c->p[0], c->p[1], c->p[2] - 3);
    if (f >= 1) return 0;
    z = c->p[2] + 2 - 5 * f;
    if (fabsf(z - c->p[2]) > 2.5f || (vs_arena.kill_ok && z <= vs_arena.kill_z) || (vs_arena.ceiling_ok && z + 2 >= vs_arena.ceiling_z)) return 0;
    p[0] = c->p[0]; p[1] = c->p[1]; p[2] = z + 0.05f;
    return 1;
}
static int vs_arena_spawns(void) { return vs_arena_n() <= 4 && vs_arena.loaded && vs_arena.ns[vs_arena_n()] == vs_arena_n(); }   /* (B12: 5-8, no spawn table yet) */
static int vs_arena_defer_revive(void) { return tt_vs_on() && vs_arena_level == coop_level_n && vs_arena_spawns(); }
static int vs_arena_spawn_index(int w)
{
    unsigned seed = getenv("TT_VS_ARENASEED") ? (unsigned)strtoul(getenv("TT_VS_ARENASEED"), 0, 10) : coop_level_n;
    int order[8] = { 0, 1, 2, 3, 4, 5, 6, 7 }, i;
    seed ^= (unsigned)vs_round * 2654435761u;
    for (i = vs_arena_n() - 1; i > 0; i--) { int j, t; seed = seed * 1664525u + 1013904223u; j = (int)((seed >> 8) % (unsigned)(i + 1)); t = order[i]; order[i] = order[j]; order[j] = t; }
    return order[w];
}
/* Separate low-level SetPosition from the single policy entry point vs_place(slot, reason). */
static int vs_place(int w, const char *reason)
{
    uint32_t a = vs_actor(w); VsArenaPoint *c = NULL; float p[3], best = 1e30f; int i, chosen = -1, round = !strcmp(reason, "ronda") || !strcmp(reason, "tardio");
    if (a < 0x10000u) return 0;
    if (round && vs_arena_spawns()) { chosen = vs_arena_spawn_index(w); c = &vs_arena.spawn[vs_arena_n()][chosen]; if (!vs_arena_ground(c, p)) c = NULL; }
    else if (vs_arena.nr) {
        float *ref = vs_safe_ok[w] ? vs_safe[w] : vs_rs_pos[w];
        for (i = 0; i < vs_arena.nr; i++) { float q[3], d; int j, free = 1;
            if (!vs_arena_ground(&vs_arena.respawn[i], q)) continue;
            for (j = 0; j < vs_arena_n(); j++) { uint32_t o = vs_actor(j); if (j != w && o >= 0x10000u && !vs_down_abs(j) && hypotf(q[0] - MEMF(o + 0xF0), q[1] - MEMF(o + 0xF4)) < 3) free = 0; }
            if (!free) continue;
            d = (q[0] - ref[0]) * (q[0] - ref[0]) + (q[1] - ref[1]) * (q[1] - ref[1]) + (q[2] - ref[2]) * (q[2] - ref[2]);
            if (d < best) { best = d; chosen = i; c = &vs_arena.respawn[i]; memcpy(p, q, sizeof p); }
        }
    }
    if (!c) { tt_dbg("[PLACE] P%d %s rechazado: ningun punto curado con suelo libre\n", w + 1, reason); return 0; }
    vs_set_position(a, p);
    MEMF(a + 0x90) = p[0]; MEMF(a + 0x94) = p[1]; MEMF(a + 0x98) = p[2];
    MEMF(a + 0x2B0) = MEMF(a + 0x2B4) = 0;
    if (round) { float h = c->heading * 0.01745329252f; MEMF(a + 0x70) = cosf(h); MEMF(a + 0x74) = sinf(h); MEMF(a + 0x60) = sinf(h); MEMF(a + 0x64) = -cosf(h); memcpy(vs_rs_pos[w], p, sizeof p); }
    if (round && w < 2) memcpy(vs_spot[w], p, sizeof p);
    memcpy(vs_safe[w], p, sizeof p); vs_safe_ok[w] = 1; memset(vs_wt[w], 0, sizeof vs_wt[w]); vs_back_t[w] = coop_now() | 1u; vs4_tgt_n[w] = -1;
    tt_dbg("[PLACE] P%d %s -> %s#%d (%.3f,%.3f,%.3f) curated=(%.3f,%.3f,%.3f) delta=%.3f inside=%d ground=1\n", w + 1, reason, round ? "spawn" : "respawn", chosen, MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8), c->p[0], c->p[1], c->p[2], sqrtf((MEMF(a + 0xF0) - c->p[0]) * (MEMF(a + 0xF0) - c->p[0]) + (MEMF(a + 0xF4) - c->p[1]) * (MEMF(a + 0xF4) - c->p[1]) + (MEMF(a + 0xF8) - c->p[2]) * (MEMF(a + 0xF8) - c->p[2])), vs_arena_inside(MEMF(a + 0xF0), MEMF(a + 0xF4)));
    return 1;
}
static int vs_arena_ready(uint32_t now)
{
    int w, changed = 0, n = vs_arena_n();
    /* The existing readiness routine initializes late slots' health and ammo.
     * On data-driven arenas vs4_round_start does not choose their positions. */
    if (!vs4_ready(now)) return 0;
    for (w = 0; w < n; w++) { uint32_t a = vs_actor(w); if (a < 0x10000u) return 0; if (vs_arena_actors[w] != a) { vs_arena_actors[w] = a; changed = 1; } }
    if (changed || !vs_arena_seen_at) { vs_arena_seen_at = now ? now : 1u; vs_arena_placed_round = -1; }
    if (now - vs_arena_seen_at < 500u) return 0;
    if (getenv("TT_VS_ARENASURVEY")) { static unsigned done = ~0u;
        if (done != coop_level_n) { done = coop_level_n;
            if (vs_arena.nb) { float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f, x, y, z = vs_arena.spawn[n][0].p[2]; int k, rays = 0;
                for (k = 0; k < vs_arena.nb; k++) { x0 = fminf(x0, vs_arena.bounds[k][0]); y0 = fminf(y0, vs_arena.bounds[k][1]); x1 = fmaxf(x1, vs_arena.bounds[k][0]); y1 = fmaxf(y1, vs_arena.bounds[k][1]); }
                for (x = x0 + 4; x <= x1 - 4 && rays < 256; x += 8) for (y = y0 + 4; y <= y1 - 4 && rays < 256; y += 8) {
                    float f; if (!vs_arena_inside(x, y)) continue; rays++;
                    f = vs_ray(x, y, z + 30, x, y, z - 30);
                    if (f < 1) tt_dbg("[ARENASURVEY] level=%u s = %.3f,%.3f,%.3f,0.000 (rayo, validar transito)\n", MEM32(0x1BB2A4u), x, y, z + 30 - 60 * f);
                }
            }
            for (w = 0; w < n; w++) { VsArenaPoint *c = &vs_arena.spawn[n][w];
                float f = vs_ray(c->p[0], c->p[1], c->p[2] + 30, c->p[0], c->p[1], c->p[2] - 30);
                tt_dbg("[ARENASURVEY] spawn#%d x=%.3f y=%.3f authored_z=%.3f ground_z=%.3f hit=%d (solo rayo, no colocacion)\n", w, c->p[0], c->p[1], c->p[2], c->p[2] + 30 - 60 * f, f < 1);
            }
        }
    }
    { extern int tt_vs_survival(void); const char *o = getenv("TT_VS_OLD20");   /* (B20) Survival: the arena's start for the first wave only -- the next where the wave moved them */
        if (tt_vs_survival() && vs_round > 1 && n <= 2 && !(o && atoi(o) == 1)) { if (vs_arena_placed_round != vs_round) { vs_arena_placed_round = vs_round; tt_dbg("[ARENA] READY round=%d: Survival, where the wave set them\n", vs_round); } return 1; } }
    if (vs_arena_placed_round != vs_round) {
        for (w = 0; w < n; w++) { float p[3]; int j; VsArenaPoint *c = &vs_arena.spawn[n][vs_arena_spawn_index(w)];
            if (!vs_arena_ground(c, p)) { static uint32_t tl; if (now - tl > 2000u) { tl = now; tt_dbg("[ARENA] esperando: spawn de P%d sin suelo validado\n", w + 1); } return 0; }
            for (j = 0; j < w; j++) { VsArenaPoint *o = &vs_arena.spawn[n][vs_arena_spawn_index(j)]; if (hypotf(c->p[0] - o->p[0], c->p[1] - o->p[1]) < 6) return 0; }
        }
        for (w = 0; w < n; w++) if (!vs_place(w, "ronda")) return 0;
        vs_arena_placed_round = vs_round; vs_arena_placed_at = now; return 0;
    }
    if (now - vs_arena_placed_at < 250u) return 0;
    for (w = 0; w < n; w++) { uint32_t a = vs_actor(w); float d = hypotf(MEMF(a + 0xF0) - vs_rs_pos[w][0], MEMF(a + 0xF4) - vs_rs_pos[w][1]);
        { extern int tt_vs_survival(void), tt_vs_sv_solo(void); if (w == 1 && tt_vs_survival() && tt_vs_sv_solo()) continue; }   /* (B20) alone: the benched P2 sent away */
        if (!vs_arena_inside(MEMF(a + 0xF0), MEMF(a + 0xF4)) || d > 2 || fabsf(MEMF(a + 0xF8) - vs_rs_pos[w][2]) > 1) { tt_dbg("[ARENA] esperando: P%d no estable (delta %.2f)\n", w + 1, d); return 0; } }
    tt_dbg("[ARENA] READY round=%d players=%d todos colocados antes de FIGHT\n", vs_round, n); return 1;
}
static void vs_arena_soft_leash(int first, int end)
{
    static uint32_t last[VS_MAXP], tl[VS_MAXP]; int w; uint32_t now = coop_now();
    for (w = first; w < end; w++) {
        uint32_t a = vs_actor(w); float x, y, bx = 0, by = 0, best = 1e30f, dt; int i;
        dt = last[w] ? fminf((now - last[w]) / 1000.0f, 0.05f) : 0; last[w] = now;
        if (a < 0x10000u || vs_down_abs(w) || vs_state != 0) continue;
        x = MEMF(a + 0xF0); y = MEMF(a + 0xF4);
        for (i = 0; i < vs_arena.nb; i++) { int j = (i + 1) % vs_arena.nb;
            float ax = vs_arena.bounds[i][0], ay = vs_arena.bounds[i][1], dx = vs_arena.bounds[j][0] - ax, dy = vs_arena.bounds[j][1] - ay;
            float t = fmaxf(0, fminf(1, ((x - ax) * dx + (y - ay) * dy) / fmaxf(dx * dx + dy * dy, 1e-6f))), qx = ax + t * dx, qy = ay + t * dy, d = hypotf(x - qx, y - qy);
            if (d < best) { best = d; bx = qx; by = qy; }
        }
        {   /* (C5r) outside the arena and no nearer for 4 s: held behind something, the pull below undone each frame -- back to a
             * curated point (FFA8 on Amon Hen: a CPU a minute or more at one spot past the edge). TT_VS_OLDC5R=1: never */
            static uint32_t t0[VS_MAXP]; static float d0[VS_MAXP]; static int old = -1;
            if (old < 0) old = getenv("TT_VS_OLDC5R") != NULL;
            if (old || vs_arena_inside(x, y) || best < 0.75f) t0[w] = 0;
            else if (!t0[w] || best < d0[w] - 0.5f) { t0[w] = now | 1u; d0[w] = best; }
            else if (now - t0[w] > 4000u) { t0[w] = 0;
                tt_dbg("[C5R] P%d %.1f u outside the arena for 4 s at %.2f %.2f: put back\n", w + 1, best, x, y);
                if (vs_place(w, "fuera")) continue; }
        }
        if (best < 1e-4f) continue;
        { int inside = vs_arena_inside(x, y); float sign = inside ? -1 : 1, step = fminf(8 * dt, inside ? fmaxf(0, 2 - best) * dt * 4 : best);
            if (step > 0) { MEMF(a + 0xF0) = x + sign * (bx - x) / best * step; MEMF(a + 0xF4) = y + sign * (by - y) / best * step;
                MEMF(a + 0x90) = MEMF(a + 0xF0); MEMF(a + 0x94) = MEMF(a + 0xF4);
                if (now - tl[w] > 1000u) { tl[w] = now; tt_dbg("[ARENA] LEASH P%d soft step=%.3f inside=%d\n", w + 1, step, inside); }
            }
        }
    }
}
static void vs_arena_edit(void)
{
    static int held; extern int xbox_InputKeyDown(int vk); int down; uint32_t a = coop_first_char, cm = MEM32(0x43B164u);
    if (vs_arena_old()) return;
    if (vs_arena.loaded) {
        static uint32_t tl; int w;
        if (coop_now() - tl >= 1000u) { tl = coop_now();
            for (w = 0; w < vs_arena_n(); w++) { uint32_t h = vs_actor(w); if (h >= 0x10000u)
                tt_dbg("[ARENA] SAMPLE t=%u round=%d state=%d P%d pos=%.3f,%.3f,%.3f inside=%d down=%d\n", tl, vs_round, vs_state, w + 1, MEMF(h + 0xF0), MEMF(h + 0xF4), MEMF(h + 0xF8), vs_arena_inside(MEMF(h + 0xF0), MEMF(h + 0xF4)), vs_down_abs(w)); }
        }
        if (getenv("TT_VS_ARENAPROBE") && vs_state == 0 && vs_arena.kill_ok) {
            static int done; int w = (int)((coop_now() - vs_round_t0) / 3000u) - 2;
            if (vs_round == 1 && w >= 0 && w < vs_arena_n() && !(done & (1 << w))) { uint32_t h = vs_actor(w); if (h >= 0x10000u) { done |= 1 << w; MEMF(h + 0xF8) = vs_arena.kill_z - 5; tt_dbg("[ARENA] PROBE caida forzada P%d\n", w + 1); } }
        }
    }
    if (!getenv("TT_VS_ARENAEDIT")) return;
    down = xbox_InputKeyDown(0x76); /* F7; rising edge only */
    if (down && !held && a >= 0x10000u) {
        tt_dbg("[ARENAEDIT] level=%u P1 s = %.4f,%.4f,%.4f,%.3f\n", MEM32(0x1BB2A4u), MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8), atan2f(MEMF(a + 0x74), MEMF(a + 0x70)) * 57.2957795f);
        if (cm >= 0x10000u) tt_dbg("[ARENAEDIT] level=%u CAMERA s = %.4f,%.4f,%.4f,%.3f target = %.4f,%.4f,%.4f\n", MEM32(0x1BB2A4u), MEMF(cm + 0x50), MEMF(cm + 0x54), MEMF(cm + 0x58), atan2f(MEMF(cm + 0x44) - MEMF(cm + 0x54), MEMF(cm + 0x40) - MEMF(cm + 0x50)) * 57.2957795f, MEMF(cm + 0x40), MEMF(cm + 0x44), MEMF(cm + 0x48));
    }
    held = down;
}

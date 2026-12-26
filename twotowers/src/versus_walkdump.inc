/* (WALKDUMP) diagnostic: the walkable ground by collision rays against the game's pathmaps, per 2-unit column and layer.
 * TT_VS_WALKDUMP=1 turns it on (SV or CQ, once per level); TT_VS_OLDWALKDUMP=1 keeps the game as it was.
 * TT_VS_WALKDUMP_DIR: the folder of the dump (default: the working folder); TT_VS_WALKDUMP_MS: time per frame (default 8 ms).
 * The work runs in slices: SAMPLE (rays down every column, up to 8 hits), LINK (neighbour columns: shared open pathmap, height,
 * two rays), ANCHOR (CQ bases and flags, players, SV seeds), WRITE (walkdump_<level>_<mode>_<epoch>_<capture>.tsv.part, then .tsv).
 * Three reachabilities: strict (a shared open pathmap), ext (+ seams between two pathmaps that overlap there), geo (rays only).
 * Height joins, sight lines and a grid are approximations: a native link needs an actor's walk to confirm it. */
TT_LIBC(void *fopen(const char *, const char *)) TT_LIBC(int fclose(void *)) TT_LIBC(size_t fwrite(const void *, size_t, size_t, void *))
TT_LIBC(int vsnprintf(char *, size_t, const char *, __builtin_va_list)) TT_LIBC(int remove(const char *)) TT_LIBC(int rename(const char *, const char *))
typedef struct { float x0, x1, y0, y1, z0, z1; } wd_box_t;
static const wd_box_t wd_boxes[12] = {
    [4]  = { -61, 704, -545, 121, -81, 45 },
    [5]  = { -408, 107, -481, 265, -3, 81 },
    [6]  = { -252, 43, -319, 64, -8, 65 },    /* 16ROHAN2 */
    [7]  = { -197, 175, -231, 395, -9, 82 },  /* 16ROHAN1 */
    [9]  = { -160, 342, -148, 196, -4, 122 },
    [10] = { -93, 82, -156, 168, -15, 32 },
    [11] = { -109, 156, -221, 42, -3, 67 }
};
#define WD_MAXHIT 8
#define WD_MAXANC 64
typedef struct { float z; uint8_t flags, npm, open; int8_t uxy, uz; uint8_t pm[4]; } wd_site;   /* flags: 1 a hit, 2 floor, 4 more pathmaps than 4 */
typedef struct { char name[16]; float p[3]; int pm, site, f4h[2]; } wd_anchor;
static struct {
    int phase;               /* 0 waiting, 1 sample, 2 link, 3 anchor, 4 write, 5 finished for this level, 6 stopped */
    unsigned li, lvn, cq44; int cq; uint32_t world, wait0, epoch;
    unsigned seen_lvn; int captures, paused;
    wd_box_t b; float step; int nx, ny; long ncol, cur, wrow;
    int *cfirst; uint8_t *cn; wd_site *s; long ns, cap;
    int *uf[3];
    uint32_t pms[256]; int npms; uint32_t pmsum0;
    void *f; char path[600], fin[600];
    wd_anchor a[WD_MAXANC]; int na;
    long hits, nohit, overcol, floors, links[3], seams, rays;
    uint32_t fnv;
    long long tick_per_ms;
} wd;

static int wd_enabled(void)
{
    static int v = -1;
    if (v < 0) { const char *on = getenv("TT_VS_WALKDUMP"); v = on && !strcmp(on, "1") && !getenv("TT_VS_OLDWALKDUMP");
        if (v) tt_dbg("[WALKDUMP] on\n"); }
    return v;
}
static long long wd_freq(void)
{
    if (!wd.tick_per_ms) { extern __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long *); long long f = 0;
        QueryPerformanceFrequency(&f); wd.tick_per_ms = f > 1000 ? f / 1000 : 1; }
    return wd.tick_per_ms;
}
static void wd_free(void)
{
    int k;
    if (wd.f) { fclose(wd.f); wd.f = 0; }
    free(wd.cfirst); free(wd.cn); free(wd.s); wd.cfirst = 0; wd.cn = 0; wd.s = 0;
    for (k = 0; k < 3; k++) { free(wd.uf[k]); wd.uf[k] = 0; }
    wd.ns = wd.cap = 0;
}
static uint32_t wd_pmsum(void)
{
    uint32_t i, h = 2166136261u;
    for (i = 0; i < 256; i++) { uint32_t q = MEM32(0x41F428u + 0x1088u + 4u * i); if (!vs_pm_ok(q)) q = 0; h = (h ^ q ^ (q ? MEM32(q + 0x6Cu) : 0u)) * 16777619u; }
    return h;
}
static void wd_abort(const char *why)
{
    tt_dbg("[WALKDUMP] abort %s level %u mode %s capture %d phase %d columns %ld/%ld sites %ld\n", why, wd.li, wd.cq ? "cq" : "sv", wd.captures, wd.phase, wd.cur, wd.ncol, wd.ns);
    wd_free();
    wd.phase = wd.captures >= 3 ? 6 : 0; wd.wait0 = 0;
}
static int wd_ready(void)   /* the rays answer: the arena is up and playing */
{
    uint32_t w = MEM32(0x3C35A0u);
    return vs_state == 0 && vs_have && MEM32(0x4AD050u) == 6u && coop_va_ok(w, 0x48u) && coop_va_ok(MEM32(w + 0x44u), 0x50u) &&
        (sv_on() || (cq_on() && cq29_ready));
}
static void wd_add_anchor(const char *name, const float *p, int pm)
{
    wd_anchor *a;
    if (wd.na >= WD_MAXANC) return;
    a = &wd.a[wd.na++]; memset(a, 0, sizeof *a);
    snprintf(a->name, sizeof a->name, "%s", name); a->p[0] = p[0]; a->p[1] = p[1]; a->p[2] = p[2];
    a->pm = pm; a->site = -1; a->f4h[0] = a->f4h[1] = -2;
}
static void wd_add_actor(const char *name, uint32_t h)
{
    float p[3]; uint32_t pm;
    if (!coop_va_ok(h, 0x500u)) return;
    p[0] = MEMF(h + 0xF0); p[1] = MEMF(h + 0xF4); p[2] = MEMF(h + 0xF8); pm = MEM32(h + 0x2ECu);
    wd_add_anchor(name, p, pm < 256u ? (int)pm : -1);
}
static int wd_new_job(unsigned li, uint32_t now)
{
    uint32_t i;
    wd_free();
    memset(&wd.a, 0, sizeof wd.a); wd.na = 0;
    wd.li = li; wd.lvn = coop_level_n; wd.cq = !sv_on(); wd.cq44 = wd.cq ? cq44_start : 0; wd.world = MEM32(0x3C35A0u);
    wd.b = wd_boxes[li]; wd.step = 2.0f;
    wd.nx = (int)floorf((wd.b.x1 - wd.b.x0) / wd.step) + 1; wd.ny = (int)floorf((wd.b.y1 - wd.b.y0) / wd.step) + 1;
    wd.ncol = (long)wd.nx * wd.ny; wd.cur = 0; wd.wrow = 0;
    wd.hits = wd.nohit = wd.overcol = wd.floors = wd.seams = wd.rays = 0; wd.links[0] = wd.links[1] = wd.links[2] = 0;
    wd.fnv = 2166136261u; wd.captures++; wd.epoch = (uint32_t)GetTickCount(); wd.paused = 0;
    wd.cfirst = (int *)malloc(sizeof(int) * (size_t)wd.ncol); wd.cn = (uint8_t *)calloc((size_t)wd.ncol, 1);
    wd.cap = wd.ncol + wd.ncol / 2; wd.s = (wd_site *)malloc(sizeof(wd_site) * (size_t)wd.cap);
    if (!wd.cfirst || !wd.cn || !wd.s) { wd_abort("alloc"); return 0; }
    wd.npms = 0;
    for (i = 0; i < 256; i++) { uint32_t q = MEM32(0x41F428u + 0x1088u + 4u * i); if (vs_pm_ok(q)) wd.pms[wd.npms++] = i; }
    wd.pmsum0 = wd_pmsum();
    if (sv_on()) { wd_add_actor("P1start", coop_first_char); if (coop_va_ok(coop_p2, 0x500u) && coop_p2 != coop_first_char) wd_add_actor("P2start", coop_p2); }
    else wd_add_actor("P1start", coop_first_char);
    wd.phase = 1;
    tt_dbg("[WALKDUMP] begin v1 level %u mode %s capture %d step %.1f box %.0f %.0f %.0f %.0f %.0f %.0f grid %dx%d world %08X pathmaps %d sum %08X epoch %u t %u\n",
        li, wd.cq ? "cq" : "sv", wd.captures, wd.step, wd.b.x0, wd.b.x1, wd.b.y0, wd.b.y1, wd.b.z0, wd.b.z1, wd.nx, wd.ny, wd.world, wd.npms, wd.pmsum0, wd.epoch, now);
    return 1;
}
/* the pathmaps over a point at its height (3 units either way, as vs_union_walk_z) and over it at any height */
static void wd_pm_site(wd_site *t, float x, float y, float z)
{
    int k, anyxy = 0, openxy = 0, anyz = 0, openz = 0;
    t->npm = 0; t->open = 0;
    for (k = 0; k < wd.npms; k++) { uint32_t id = wd.pms[k], q = MEM32(0x41F428u + 0x1088u + 4u * id); float sz; int c, r, v, inz;
        if (!vs_pm_ok(q)) continue;
        sz = (float)(int32_t)MEM32(q + 0x68);
        c = (int)floorf((x - MEMF(q + 0x48)) / sz); r = (int)floorf((y - MEMF(q + 0x4C)) / sz);
        if (c < 0 || r < 0 || c >= (int)MEM32(q + 0x70) || r >= (int)MEM32(q + 0x74)) continue;
        v = (MEM8(MEM32(q + 0x6Cu) + (uint32_t)((int)MEM32(q + 0x70) * r + c)) >> 2) & 3;
        anyxy = 1; if (v == 0 || v == 2) openxy = 1;
        inz = z == z && z >= MEMF(q + 0x50) - 3.0f && z <= MEMF(q + 0x60) + 3.0f;
        if (!inz) continue;
        anyz = 1; if (v == 0 || v == 2) openz = 1;
        if (t->npm < 4) { if (v == 0 || v == 2) t->open |= (uint8_t)(1u << t->npm); t->pm[t->npm++] = (uint8_t)id; }
        else t->flags |= 4; }
    t->uxy = (int8_t)(openxy ? 1 : anyxy ? 0 : -1); t->uz = (int8_t)(openz ? 1 : anyz ? 0 : -1);
}
static int wd_push(void)
{
    if (wd.ns >= wd.cap) { long nc = wd.cap + wd.cap / 2 + 1024; wd_site *n = (wd_site *)realloc(wd.s, sizeof(wd_site) * (size_t)nc);
        if (!n) return 0; wd.s = n; wd.cap = nc; }
    memset(&wd.s[wd.ns], 0, sizeof(wd_site));
    return 1;
}
static float wd_ray(float ax, float ay, float az, float bx, float by, float bz) { wd.rays++; return vs_ray(ax, ay, az, bx, by, bz); }
static int wd_sample_col(long ci)
{
    int ix = (int)(ci % wd.nx), iy = (int)(ci / wd.nx), n = 0;
    float x = wd.b.x0 + ix * wd.step, y = wd.b.y0 + iy * wd.step, top = wd.b.z1 + 2.0f, bottom = wd.b.z0 - 2.0f;
    wd.cfirst[ci] = (int)wd.ns;
    while (top > bottom) { float f = wd_ray(x, y, top, x, y, bottom), hit; wd_site *t;
        if (!(f >= 0.0f && f < 1.0f)) break;
        if (n >= WD_MAXHIT) { wd.overcol++; break; }
        hit = top + (bottom - top) * f;
        if (!wd_push()) return 0;
        t = &wd.s[wd.ns]; t->z = hit + 0.05f; t->flags = 1;
        if (!(vs_arena.kill_ok && t->z <= vs_arena.kill_z + 2.0f) && wd_ray(x, y, t->z + 0.12f, x, y, t->z + 1.8f) >= 0.99f) { t->flags |= 2; wd.floors++; }
        wd_pm_site(t, x, y, t->z);
        wd.ns++; n++; wd.hits++;
        top = hit - 0.08f; }
    if (!n) { wd_site *t; if (!wd_push()) return 0; t = &wd.s[wd.ns]; t->z = NAN; wd_pm_site(t, x, y, NAN); wd.ns++; n = 1; wd.nohit++; }
    wd.cn[ci] = (uint8_t)n;
    return 1;
}
static int wd_find(int *u, int i) { while (u[i] != i) { u[i] = u[u[i]]; i = u[i]; } return i; }
static void wd_union(int k, int a, int b) { int *u = wd.uf[k]; a = wd_find(u, a); b = wd_find(u, b); if (a != b) { if (a < b) u[b] = a; else u[a] = b; wd.links[k]++; } }
static int wd_has(const wd_site *t, int id) { int k; for (k = 0; k < t->npm; k++) if (t->pm[k] == id) return 1; return 0; }
static void wd_link_pair(int ia, int ib, float ax, float ay, float bx, float by)
{
    const wd_site *a = &wd.s[ia], *b = &wd.s[ib]; int i, j, strict = 0, seam = 0;
    if ((a->flags & 3) != 3 || (b->flags & 3) != 3 || fabsf(a->z - b->z) > 2.0f) return;
    if (wd_ray(ax, ay, a->z + 0.5f, bx, by, b->z + 0.5f) < 0.98f || wd_ray(ax, ay, a->z + 1.5f, bx, by, b->z + 1.5f) < 0.98f) return;
    wd_union(2, ia, ib);
    for (i = 0; i < a->npm && !strict; i++) if (a->open >> i & 1) for (j = 0; j < b->npm; j++) if ((b->open >> j & 1) && a->pm[i] == b->pm[j]) { strict = 1; break; }
    if (strict) { wd_union(0, ia, ib); wd_union(1, ia, ib); return; }
    if (a->uz == 1 && b->uz == 1)
        for (i = 0; i < a->npm && !seam; i++) if (a->open >> i & 1) for (j = 0; j < b->npm; j++)
            if ((b->open >> j & 1) && wd_has(a, b->pm[j]) && wd_has(b, a->pm[i])) { seam = 1; break; }
    if (seam) { wd.seams++; wd_union(1, ia, ib); }
}
static void wd_link_col(long ci)
{
    int ix = (int)(ci % wd.nx), iy = (int)(ci / wd.nx), d, i, j;
    float x = wd.b.x0 + ix * wd.step, y = wd.b.y0 + iy * wd.step;
    for (d = 0; d < 2; d++) { long cj; float x2 = x, y2 = y;
        if (d == 0) { if (ix + 1 >= wd.nx) continue; cj = ci + 1; x2 += wd.step; }
        else { if (iy + 1 >= wd.ny) continue; cj = ci + wd.nx; y2 += wd.step; }
        for (i = 0; i < wd.cn[ci]; i++) for (j = 0; j < wd.cn[cj]; j++) wd_link_pair(wd.cfirst[ci] + i, wd.cfirst[cj] + j, x, y, x2, y2); }
}
static void wd_anchor_find(wd_anchor *a)
{
    int cx = (int)floorf((a->p[0] - wd.b.x0) / wd.step + 0.5f), cy = (int)floorf((a->p[1] - wd.b.y0) / wd.step + 0.5f), dx, dy, i, pass;
    for (pass = 0; pass < 2 && a->site < 0; pass++) { float bd = 1e9f; int best = -1;   /* pass 0: on the actor's pathmap */
        if (pass == 0 && a->pm < 0) continue;
        for (dy = -1; dy <= 1; dy++) for (dx = -1; dx <= 1; dx++) { int ix = cx + dx, iy = cy + dy; long ci; float x, y;
            if (ix < 0 || iy < 0 || ix >= wd.nx || iy >= wd.ny) continue;
            ci = (long)iy * wd.nx + ix; x = wd.b.x0 + ix * wd.step; y = wd.b.y0 + iy * wd.step;
            if ((x - a->p[0]) * (x - a->p[0]) + (y - a->p[1]) * (y - a->p[1]) > 4.0f) continue;
            for (i = 0; i < wd.cn[ci]; i++) { int si = wd.cfirst[ci] + i; const wd_site *t = &wd.s[si]; float d;
                if ((t->flags & 3) != 3 || fabsf(t->z - a->p[2]) > 2.0f) continue;
                if (pass == 0 && !wd_has(t, a->pm)) continue;
                d = (x - a->p[0]) * (x - a->p[0]) + (y - a->p[1]) * (y - a->p[1]) + (t->z - a->p[2]) * (t->z - a->p[2]);
                if (d >= bd) continue;
                if (wd_ray(a->p[0], a->p[1], a->p[2] + 0.5f, x, y, t->z + 0.5f) < 0.98f) continue;
                bd = d; best = si; } }
        a->site = best; }
}
static void wd_anchors(void)
{
    char nm[16]; int i, k;
    if (wd.cq && cq_on() && cq29_ready) {
        int np = cq45_npoints();
        wd_add_anchor("H", cq29_bases[0], -1); wd_add_anchor("V", cq29_bases[1], -1);
        for (i = 0; i < np && i < CQ_MAXPTS; i++) { snprintf(nm, sizeof nm, "F%c", 'A' + i); wd_add_anchor(nm, cq29_points[i].p, -1); }
    }
    wd_add_actor("P1", coop_first_char);
    if (sv_on() && coop_va_ok(coop_p2, 0x500u) && coop_p2 != coop_first_char) wd_add_actor("P2", coop_p2);
    { int zr[16] = { 0 };
        for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) { const sv26_seed26 *s = &sv26_seeds26[i]; int z = s->zone;
            if (s->level != wd.li || z < 0 || z >= 16) continue;
            snprintf(nm, sizeof nm, "S%d.%d", z, zr[z]++); wd_add_anchor(nm, s->p, -1); } }
    for (k = 0; k < wd.na; k++) { wd_anchor *a = &wd.a[k];
        wd_anchor_find(a);
        if (sv_on()) { a->f4h[0] = sv_f4h_reach(a->p, 0); if (coop_va_ok(coop_p2, 0x500u) && coop_p2 != coop_first_char) a->f4h[1] = sv_f4h_reach(a->p, 1); }
        if (a->site >= 0) { const wd_site *t = &wd.s[a->site];
            tt_dbg("[WALKDUMP] anchor %s at %.2f %.2f %.2f pm %d -> site %d z %.2f strict %d ext %d geo %d f4h %d %d\n", a->name, a->p[0], a->p[1], a->p[2], a->pm,
                a->site, t->z, wd_find(wd.uf[0], a->site), wd_find(wd.uf[1], a->site), wd_find(wd.uf[2], a->site), a->f4h[0], a->f4h[1]); }
        else tt_dbg("[WALKDUMP] anchor %s at %.2f %.2f %.2f pm %d -> anchor=unknown f4h %d %d\n", a->name, a->p[0], a->p[1], a->p[2], a->pm, a->f4h[0], a->f4h[1]); }
}
static int wd_anchor_ix(const char *name) { int k; for (k = 0; k < wd.na; k++) if (!strcmp(wd.a[k].name, name)) return k; return -1; }
static void wd_put(const char *fmt, ...)
{
    char buf[1400]; int n; const unsigned char *p; __builtin_va_list ap;
    __builtin_va_start(ap, fmt); n = vsnprintf(buf, sizeof buf, fmt, ap); __builtin_va_end(ap);
    if (n <= 0) return; if (n >= (int)sizeof buf) n = (int)sizeof buf - 1;
    for (p = (const unsigned char *)buf; p < (const unsigned char *)buf + n; p++) wd.fnv = (wd.fnv ^ *p) * 16777619u;
    fwrite(buf, 1, (size_t)n, wd.f);
}
static void wd_reach(char *o, size_t cap, int k, int uf, int si)
{
    if (k < 0 || wd.a[k].site < 0) snprintf(o, cap, "\tNA");
    else snprintf(o, cap, "\t%d", (wd.s[si].flags & 3) == 3 && wd_find(wd.uf[uf], si) == wd_find(wd.uf[uf], wd.a[k].site) ? 1 : 0);
}
static int wd_open_file(void)
{
    const char *dir = getenv("TT_VS_WALKDUMP_DIR"); int k, h = wd_anchor_ix("H"), v = wd_anchor_ix("V");
    snprintf(wd.fin, sizeof wd.fin, "%s%swalkdump_%u_%s_%u_%d.tsv", dir ? dir : "", dir ? "/" : "", wd.li, wd.cq ? "cq" : "sv", wd.epoch, wd.captures);
    snprintf(wd.path, sizeof wd.path, "%s.part", wd.fin);
    wd.f = fopen(wd.path, "wb");
    if (!wd.f) return 0;
    wd_put("# WALKDUMP v1 level %u mode %s capture %d step %.1f box %.0f %.0f %.0f %.0f %.0f %.0f grid %d %d world %08X pathmaps %d sum_begin %08X epoch %u\n",
        wd.li, wd.cq ? "cq" : "sv", wd.captures, wd.step, wd.b.x0, wd.b.x1, wd.b.y0, wd.b.y1, wd.b.z0, wd.b.z1, wd.nx, wd.ny, wd.world, wd.npms, wd.pmsum0, wd.epoch);
    for (k = 0; k < wd.na; k++) { const wd_anchor *a = &wd.a[k];
        wd_put("# anchor %s %.2f %.2f %.2f pm %d site %d f4h %d %d\n", a->name, a->p[0], a->p[1], a->p[2], a->pm, a->site, a->f4h[0], a->f4h[1]); }
    wd_put("ix\tiy\tx\ty\tlayer\tray\tz\tfloor_candidate\tunion_xy\tunion_z\tpm_ids\tpm_open_ids\tcomp_strict\tcomp_ext\tcomp_geo\treach_H\treach_V\treach_H_strict\treach_V_strict");
    for (k = 0; k < wd.na; k++) if (k != h && k != v) wd_put("\treach_%s", wd.a[k].name);
    wd_put("\n");
    return 1;
}
static void wd_write_col(long ci)
{
    int ix = (int)(ci % wd.nx), iy = (int)(ci / wd.nx), i, k, h = wd_anchor_ix("H"), v = wd_anchor_ix("V");
    float x = wd.b.x0 + ix * wd.step, y = wd.b.y0 + iy * wd.step;
    for (i = 0; i < wd.cn[ci]; i++) { int si = wd.cfirst[ci] + i; const wd_site *t = &wd.s[si]; char ids[40], op[40], r[600]; int j, n = 0, m = 0, fl = (t->flags & 3) == 3;
        size_t rl = 0;
        ids[0] = op[0] = 0;
        for (j = 0; j < t->npm; j++) { n += snprintf(ids + n, sizeof ids - n, "%s%u", j ? "," : "", t->pm[j]); if (t->open >> j & 1) m += snprintf(op + m, sizeof op - m, "%s%u", m ? "," : "", t->pm[j]); }
        if (t->flags & 4) n += snprintf(ids + n, sizeof ids - n, "+");
        r[0] = 0;
        wd_reach(r + rl, sizeof r - rl, h, 1, si); rl = strlen(r);
        wd_reach(r + rl, sizeof r - rl, v, 1, si); rl = strlen(r);
        wd_reach(r + rl, sizeof r - rl, h, 0, si); rl = strlen(r);
        wd_reach(r + rl, sizeof r - rl, v, 0, si); rl = strlen(r);
        for (k = 0; k < wd.na && rl < sizeof r - 8; k++) if (k != h && k != v) { wd_reach(r + rl, sizeof r - rl, k, 1, si); rl = strlen(r); }
        if (t->flags & 1)
            wd_put("%d\t%d\t%.1f\t%.1f\t%d\t1\t%.2f\t%d\t%d\t%d\t%s\t%s\t%d\t%d\t%d%s\n", ix, iy, x, y, i, t->z, fl, t->uxy, t->uz, n ? ids : "-", m ? op : "-",
                fl ? wd_find(wd.uf[0], si) : -1, fl ? wd_find(wd.uf[1], si) : -1, fl ? wd_find(wd.uf[2], si) : -1, r);
        else wd_put("%d\t%d\t%.1f\t%.1f\t0\t0\tNA\t0\t%d\t%d\t%s\t%s\t-1\t-1\t-1%s\n", ix, iy, x, y, t->uxy, t->uz, n ? ids : "-", m ? op : "-", r); }
}
static void wd_summary(void)   /* the largest components of the ext and geo graphs */
{
    int k, i;
    for (k = 1; k <= 2; k++) { int *cnt = (int *)calloc((size_t)wd.ns, sizeof(int)), top[5] = { -1, -1, -1, -1, -1 }, ncomp = 0;
        if (!cnt) return;
        for (i = 0; i < wd.ns; i++) if ((wd.s[i].flags & 3) == 3) { int r = wd_find(wd.uf[k], i); if (!cnt[r]++) ncomp++; }
        for (i = 0; i < wd.ns; i++) if (cnt[i]) { int j, at = 5;
            for (j = 4; j >= 0; j--) if (top[j] < 0 || cnt[top[j]] < cnt[i]) at = j;
            if (at < 5) { for (j = 4; j > at; j--) top[j] = top[j - 1]; top[at] = i; } }
        tt_dbg("[WALKDUMP] %s components %d largest %d:%d %d:%d %d:%d %d:%d %d:%d\n", k == 1 ? "ext" : "geo", ncomp,
            top[0], top[0] >= 0 ? cnt[top[0]] : 0, top[1], top[1] >= 0 ? cnt[top[1]] : 0, top[2], top[2] >= 0 ? cnt[top[2]] : 0,
            top[3], top[3] >= 0 ? cnt[top[3]] : 0, top[4], top[4] >= 0 ? cnt[top[4]] : 0);
        free(cnt); }
}
static void wd_finish(uint32_t now)
{
    uint32_t sum1 = wd_pmsum(); int k, valid = 0;
    for (k = 0; k < wd.na; k++) if (wd.a[k].site >= 0) valid++;
    wd_put("# end columns %ld sites %ld hits %ld nohit %ld overflow_columns %ld floors %ld links_strict %ld links_ext %ld links_geo %ld seams %ld anchors %d valid %d rays %ld sum_end %08X%s\n",
        wd.ncol, wd.ns, wd.hits, wd.nohit, wd.overcol, wd.floors, wd.links[0], wd.links[1], wd.links[2], wd.seams, wd.na, valid, wd.rays, sum1, sum1 != wd.pmsum0 ? " pathmaps_changed" : "");
    { char fb[32]; int fn = snprintf(fb, sizeof fb, "# fnv %08X\n", wd.fnv); fwrite(fb, 1, (size_t)fn, wd.f); }
    fclose(wd.f); wd.f = 0;
    remove(wd.fin);
    if (rename(wd.path, wd.fin)) tt_dbg("[WALKDUMP] rename failed %s\n", wd.path);
    tt_dbg("[WALKDUMP] done level %u mode %s capture %d file %s sites %ld hits %ld floors %ld links %ld/%ld/%ld seams %ld anchors %d valid %d rays %ld fnv %08X%s t %u\n",
        wd.li, wd.cq ? "cq" : "sv", wd.captures, wd.fin, wd.ns, wd.hits, wd.floors, wd.links[0], wd.links[1], wd.links[2], wd.seams, wd.na, valid, wd.rays, wd.fnv,
        sum1 != wd.pmsum0 ? " pathmaps_changed" : "", now);
    wd_summary();
    wd_free();
    wd.phase = 5;
}
static void wd_tick(uint32_t now)
{
    unsigned li = MEM32(0x1BB2A4u);
    long long t0, lim; static int ms = -1, noray = -1;
    if (ms < 0) { const char *e = getenv("TT_VS_WALKDUMP_MS"); ms = e ? atoi(e) : 8; if (ms < 1) ms = 1; }
    if (noray < 0) { noray = getenv("TT_VS_NORAY") != 0; if (noray) tt_dbg("[WALKDUMP] off: TT_VS_NORAY\n"); }
    if (noray) return;
    if (wd.seen_lvn != coop_level_n) {   /* a level loaded: a new start */
        if (wd.phase >= 1 && wd.phase <= 4) wd_abort("level");
        wd.seen_lvn = coop_level_n; wd.captures = 0; wd.phase = 0; wd.wait0 = 0; }
    if (wd.phase >= 5) return;
    if (li >= sizeof wd_boxes / sizeof wd_boxes[0] || wd_boxes[li].x1 <= wd_boxes[li].x0) {
        COOP_PS unsigned said = ~0u; if (said != coop_level_n) { said = coop_level_n; tt_dbg("[WALKDUMP] no box for level %u\n", li); }
        return; }
    if (wd.phase >= 1) {
        if (li != wd.li || coop_level_n != wd.lvn || MEM32(0x3C35A0u) != wd.world || (wd.cq ? !cq_on() : !sv_on()) || (wd.cq && cq44_start != wd.cq44)) {
            wd_abort(li != wd.li || coop_level_n != wd.lvn ? "level" : MEM32(0x3C35A0u) != wd.world ? "world" : wd.cq && cq_on() ? "restart" : "mode");
            return; } }
    if (!wd_ready()) { if (wd.phase >= 1 && !wd.paused) { wd.paused = 1; tt_dbg("[WALKDUMP] pause phase %d column %ld t %u\n", wd.phase, wd.cur, now); } wd.wait0 = 0; return; }
    if (wd.paused) { wd.paused = 0; tt_dbg("[WALKDUMP] resume phase %d column %ld t %u\n", wd.phase, wd.cur, now); }
    if (wd.phase == 0) {
        if (!wd.wait0) { wd.wait0 = now | 1u; return; }
        if (now - wd.wait0 < 3000u) return;
        if (!wd_new_job(li, now)) return; }
    t0 = tt_pc_now(); lim = wd_freq() * ms;
    while (tt_pc_now() - t0 < lim) {
        if (wd.phase == 1) {
            if (wd.cur >= wd.ncol) { int k;
                for (k = 0; k < 3; k++) { long i; wd.uf[k] = (int *)malloc(sizeof(int) * (size_t)(wd.ns ? wd.ns : 1)); if (!wd.uf[k]) { wd_abort("alloc"); return; } for (i = 0; i < wd.ns; i++) wd.uf[k][i] = (int)i; }
                tt_dbg("[WALKDUMP] sampled level %u columns %ld sites %ld hits %ld floors %ld rays %ld t %u\n", wd.li, wd.ncol, wd.ns, wd.hits, wd.floors, wd.rays, now);
                wd.cur = 0; wd.phase = 2; continue; }
            if (!wd_sample_col(wd.cur)) { wd_abort("alloc"); return; }
            wd.cur++; }
        else if (wd.phase == 2) {
            if (wd.cur >= wd.ncol) { wd.phase = 3; continue; }
            wd_link_col(wd.cur++); }
        else if (wd.phase == 3) {
            wd_anchors();
            if (!wd_open_file()) { tt_dbg("[WALKDUMP] cannot write %s\n", wd.path); wd_free(); wd.phase = 6; return; }
            wd.cur = 0; wd.phase = 4; }
        else if (wd.phase == 4) {
            if (wd.cur >= wd.ncol) { wd_finish(now); return; }
            wd_write_col(wd.cur++); }
        else break; }
}

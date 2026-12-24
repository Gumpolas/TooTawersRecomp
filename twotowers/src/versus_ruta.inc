/* (RUTA, jefes39, J38 2026-12-21) the way to the foe when the game's own search gives up.
 * sub_0005F130 (route on one pathmap; ecx = map, [esp+4] start, +8 goal, +0xC the waypoint it writes, +0x10 cells off the
 * goal that will do; al = found) goes straight and, at a wall, follows it by the left and by the right, 32 deep and 512
 * nodes at most: it is no full search. Al = 0 makes the order's step (0xB7D75) send message 0x26, whose handler sends
 * input 22: the man who was charging (state 4) or closing in (3) drops to the hub (8), charges again, fails again. In J38
 * (Survival, Amon Hen, read live) 200-450 failures in 25 s, nearly all on the hero's own map with an open way there: the men
 * 6-28 u off walked at 1-3 u/s, 23-40 % of them standing.
 * Now a failed search in Survival or Conquista is done again over the same cells (the pathmap's walls, 2 bits a side, and
 * the ones the game has just drawn round the characters at 0x418C00): breadth first, so a way that exists is found. Then:
 *   - the characters close the way (a hero ringed): the way without them, up to the ring;
 *   - the man's own cell is shut (3 cells or less): the first step out of it is allowed;
 *   - still none: the reachable cell nearest to the goal, if it is nearer than where he stands; else the native "no".
 * The waypoint is the furthest cell of that way (24 at most) in a straight open line, with room for his shoulders.
 * [RUTA] every 10 s. TT_VS_OLDRUTA=1: as before.
 * (RUTA2, J39) Amon Hen in Survival is cut in small maps (28x17, 34x17, 21x11 cells): the hero 1-2 u past the edge of the
 * man's own one, or the way over to the next map, made the goal "off the map" and 130 of 130 failures got no help. A goal up
 * to 8 u off (4 u up or down) is now taken to the cell of the edge nearest to it; from that cell he goes straight on to the
 * goal. A man up to 4 u off starts from his nearest cell. And a man whose map number
 * was old (40 u outside "his" map, read live) gets the way on the map that holds both him and the goal, when there is one.
 * Otherwise: the native answer. TT_VS_OLDRUTA2=1: as before. */
extern void sub_0005F130_gen(void);
#define RUTA_MAX 16384
static uint16_t ruta_par[RUTA_MAX], ruta_q[RUTA_MAX];
static uint8_t ruta_seen[RUTA_MAX];
static unsigned ruta_n[8], ruta_far;   /* native yes, native no, saved with everybody, without them, out of a shut cell, nearest, goal off the map, on another map */
static unsigned ruta_no;
static const int ruta_dx[4] = { 0, 1, 0, -1 }, ruta_dy[4] = { 1, 0, -1, 0 }, ruta_sh[4] = { 6, 4, 2, 0 };
static int ruta_on(void)
{
    static int old_ = -1;
    if (old_ < 0) old_ = getenv("TT_VS_OLDRUTA") != NULL;
    return !old_ && (sv_on() || cq_on());
}
static int ruta2_on(void)
{
    static int old_ = -1;
    if (old_ < 0) old_ = getenv("TT_VS_OLDRUTA2") != NULL;
    return !old_;
}
static int ruta_shut(uint32_t st, int k, int d, int men)
{
    uint32_t v = MEM8(st + (uint32_t)k);
    if (men) v |= MEM8(0x418C00u + (uint32_t)k);
    return ((v >> ruta_sh[d]) & 3u) != 0;
}
/* every cell reachable from a (stops at b); the count, the cells in ruta_q, where each was come from in ruta_par */
static int ruta_fill(uint32_t st, int W, int H, int a, int b, int men, int out)
{
    int i = 0, n = 1, d;
    memset(ruta_seen, 0, (size_t)(W * H));
    ruta_seen[a] = 1; ruta_par[a] = (uint16_t)a; ruta_q[0] = (uint16_t)a;
    while (i < n && !ruta_seen[b]) {
        int k = ruta_q[i++], x = k % W, y = k / W;
        for (d = 0; d < 4; d++) {
            int x2 = x + ruta_dx[d], y2 = y + ruta_dy[d], k2;
            if (x2 < 0 || y2 < 0 || x2 >= W || y2 >= H) continue;
            k2 = y2 * W + x2;
            if (ruta_seen[k2]) continue;
            if (!(out && k == a) && ruta_shut(st, k, d, men)) continue;
            ruta_seen[k2] = 1; ruta_par[k2] = (uint16_t)k; ruta_q[n++] = (uint16_t)k2;
        }
    }
    return n;
}
/* a straight line from (x0,y0) to (x1,y1), in cells, that goes through no wall */
static int ruta_line(uint32_t st, int W, int H, float x0, float y0, float x1, float y1, int men)
{
    float dx = x1 - x0, dy = y1 - y0, m = fabsf(dx) > fabsf(dy) ? fabsf(dx) : fabsf(dy);
    int i, n = (int)(m * 4.0f) + 1, x = (int)floorf(x0), y = (int)floorf(y0);
    if (x < 0 || y < 0 || x >= W || y >= H) return 0;
    for (i = 1; i <= n; i++) {
        int x2 = (int)floorf(x0 + dx * (float)i / (float)n), y2 = (int)floorf(y0 + dy * (float)i / (float)n);
        if (x2 < 0 || y2 < 0 || x2 >= W || y2 >= H) return 0;
        while (x != x2 || y != y2) {
            int d = x2 > x ? 1 : x2 < x ? 3 : y2 > y ? 0 : 2;
            if (ruta_shut(st, y * W + x, d, men)) return 0;
            x += ruta_dx[d]; y += ruta_dy[d];
        }
    }
    return 1;
}
/* whole = 1 (another map than the game asked for): only a full way between two points on it */
static int ruta_solve(uint32_t pm, const float *s, const float *g, float *wp, int whole)
{
    static uint16_t way[RUTA_MAX];
    int W, H, a, b, t, n, i, k, men = 1, how = 2, len = 0, pick, last, off = 0;
    float sz, ox, oy, fx, fy, gx, gy;
    uint32_t st;
    if (!vs_pm_ok(pm)) return 0;
    W = (int)MEM32(pm + 0x70u); H = (int)MEM32(pm + 0x74u); st = MEM32(pm + 0x6Cu);
    sz = (float)(int32_t)MEM32(pm + 0x68u); ox = MEMF(pm + 0x48u); oy = MEMF(pm + 0x4Cu);
    if (W * H > RUTA_MAX) return 0;
    for (i = 0; i < 3; i++)   /* as sub_0005ADB0: off the map the game drew no walls for this search */
        if (!(s[i] >= MEMF(pm + 0x48u + 4u * i) && s[i] <= MEMF(pm + 0x58u + 4u * i) &&
              g[i] >= MEMF(pm + 0x48u + 4u * i) && g[i] <= MEMF(pm + 0x58u + 4u * i))) off = 1;
    fx = (s[0] - ox) / sz; fy = (s[1] - oy) / sz; gx = (g[0] - ox) / sz; gy = (g[1] - oy) / sz;
    if (!(fx >= 0.0f && fy >= 0.0f && fx < (float)W && fy < (float)H && gx >= 0.0f && gy >= 0.0f && gx < (float)W && gy < (float)H)) off = 1;
    if (off && whole) return 0;
    if (whole) men = 0;
    if (off) {
        float c;
        if (!ruta2_on()) return 0;
        ruta_far++;
        if (!(g[2] >= MEMF(pm + 0x50u) - 4.0f && g[2] <= MEMF(pm + 0x60u) + 4.0f && s[2] >= MEMF(pm + 0x50u) - 4.0f && s[2] <= MEMF(pm + 0x60u) + 4.0f)) return 0;
        c = fx < 0.0f ? 0.0f : fx > (float)W - 0.05f ? (float)W - 0.05f : fx; if (!(fabsf(c - fx) * sz <= 4.0f)) return 0; fx = c;
        c = fy < 0.0f ? 0.0f : fy > (float)H - 0.05f ? (float)H - 0.05f : fy; if (!(fabsf(c - fy) * sz <= 4.0f)) return 0; fy = c;
        c = gx < 0.0f ? 0.0f : gx > (float)W - 0.05f ? (float)W - 0.05f : gx; if (!(fabsf(c - gx) * sz <= 8.0f)) return 0; gx = c;
        c = gy < 0.0f ? 0.0f : gy > (float)H - 0.05f ? (float)H - 0.05f : gy; if (!(fabsf(c - gy) * sz <= 8.0f)) return 0; gy = c;
        men = 0; ruta_far--;
    }
    a = (int)fy * W + (int)fx; b = (int)gy * W + (int)gx;
    n = ruta_fill(st, W, H, a, b, men, 0);
    if (!ruta_seen[b] && men) { men = 0; how = 3; n = ruta_fill(st, W, H, a, b, 0, 0); }
    if (!ruta_seen[b] && n <= 3) { how = 4; n = ruta_fill(st, W, H, a, b, 0, 1); }
    if (whole && !ruta_seen[b]) return 0;
    if (off) how = 6;
    if (whole) how = 7;
    t = b;
    if (!ruta_seen[b]) {
        int bd = (a % W - b % W) * (a % W - b % W) + (a / W - b / W) * (a / W - b / W);
        if (!off) how = 5;
        t = a;
        for (i = 0; i < n; i++) { int q = ruta_q[i], dx = q % W - b % W, dy = q / W - b / W; if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; t = q; } }
        if (t == a) return 0;
    }
    for (k = t; k != a && len < RUTA_MAX; k = ruta_par[k]) way[len++] = (uint16_t)k;   /* goal first */
    if (len == 0) { memcpy(wp, g, 12); return how; }   /* the same cell */
    pick = len - 1; last = len > 24 ? len - 24 : 0;
    for (i = len - 2; i >= last; i--) {
        float cx = (float)(way[i] % W) + 0.5f, cy = (float)(way[i] / W) + 0.5f, dx = cx - fx, dy = cy - fy, l = sqrtf(dx * dx + dy * dy), nx, ny;
        if (l < 0.01f) continue;
        nx = -dy / l * 0.3f; ny = dx / l * 0.3f;
        if (ruta_line(st, W, H, fx, fy, cx, cy, men) && ruta_line(st, W, H, fx + nx, fy + ny, cx + nx, cy + ny, men) &&
            ruta_line(st, W, H, fx - nx, fy - ny, cx - nx, cy - ny, men)) pick = i;
    }
    if (pick == 0 && t == b) { memcpy(wp, g, 12); return how; }
    wp[0] = ox + ((float)(way[pick] % W) + 0.5f) * sz; wp[1] = oy + ((float)(way[pick] / W) + 0.5f) * sz; wp[2] = s[2];
    return how;
}
/* the map the game asked for does not hold both: one that does, with a whole way between them */
static int ruta_other(uint32_t pm, const float *s, const float *g, float *wp)
{
    uint32_t i, n = MEM32(0x41F428u); int k, in = 1;
    if (!ruta2_on() || !vs_pm_ok(pm)) return 0;
    for (k = 0; k < 2; k++) if (!(s[k] >= MEMF(pm + 0x48u + 4u * k) && s[k] <= MEMF(pm + 0x58u + 4u * k) && g[k] >= MEMF(pm + 0x48u + 4u * k) && g[k] <= MEMF(pm + 0x58u + 4u * k))) in = 0;
    if (in) return 0;
    for (i = 0; i < n && i < 256u; i++) {
        uint32_t q = MEM32(0x41F428u + 0x1088u + 4u * i);
        if (q != pm && vs_pm_ok(q) && ruta_solve(q, s, g, wp, 1)) return 7;
    }
    return 0;
}
void sub_0005F130(void)
{
    extern void tt_dbg(const char *fmt, ...);
    static uint32_t said; uint32_t pm = ecx, sp = MEM32(esp + 4), gp = MEM32(esp + 8), wpp = MEM32(esp + 0xC), now; float s[3], g[3], wp[3]; int i, how;
    if (!ruta_on() || sp < 0x10000u || gp < 0x10000u || wpp < 0x10000u) { sub_0005F130_gen(); return; }
    for (i = 0; i < 3; i++) { s[i] = MEMF(sp + 4u * i); g[i] = MEMF(gp + 4u * i); }
    sub_0005F130_gen();
    if (LO8(eax)) ruta_n[0]++;
    else {
        ruta_n[1]++;
        how = ruta_other(pm, s, g, wp);
        if (!how) how = ruta_solve(pm, s, g, wp, 0);
        if (how) {
            for (i = 0; i < 3; i++) MEMF(wpp + 4u * i) = wp[i];
            MEMF(wpp + 0xCu) = 1.0f;
            eax = (eax & ~0xFFu) | 1u;
            ruta_n[how]++;
        } else ruta_no++;
    }
    now = GetTickCount();
    if (now - said >= 10000u) {
        said = now;
        tt_dbg("[RUTA] 10 s: native found %u, gave up %u; saved: open way %u, past the men %u, out of a shut cell %u, nearest cell %u, goal off the map %u, on another map %u; none %u (%u too far off it)\n",
               ruta_n[0], ruta_n[1], ruta_n[2], ruta_n[3], ruta_n[4], ruta_n[5], ruta_n[6], ruta_n[7], ruta_no, ruta_far);
        memset(ruta_n, 0, sizeof ruta_n); ruta_no = ruta_far = 0;
    }
}

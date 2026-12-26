/* (TAS, 2026-12-22) Survival and Conquest recorded while a person plays, and played again the same: pads, times and seeds.
 * Recording: TT_TAS=1 (the launcher). A file per match in <exe>/partidas (TT_TAS_DIR), the last TAS_KEEP kept.
 * Playing:   TT_TAS_PLAY=file, with TT_VS_MENUSTART=1 and SKIPMAINMENU (bots/tas_play.py sets them from the file's header).
 *            TT_TAS_EXIT=1: the game ends with the recording.  TT_VS_OLDTAS=1: none of this.
 * The same exe plays the same match; another build parts from it where its AI first acts another way ([TAS] says where).
 *
 * States: idle -> armed (a match chosen, its level loading: the sim clock stands still) -> active (in play) -> idle.
 * The file: a line "TTAS1 seq=%08u hdr=%08u\n", hdr bytes of text (key=value), then one record a step:
 *   u16 mask, u16 wall ms, a word for each of the mask's bits 0-11 (the clock words not as predicted, in tas_order),
 *   bit 12: u8 ports, 36 bytes each (raw pad, the pad the game saw); bit 13: u8 n, n camera counts; bit 14: u32 hash. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
TT_LIBC(void *fopen(const char *, const char *)) TT_LIBC(int fclose(void *)) TT_LIBC(int fflush(void *))
TT_LIBC(size_t fread(void *, size_t, size_t, void *)) TT_LIBC(size_t fwrite(const void *, size_t, size_t, void *))
#pragma clang diagnostic pop

#if defined(_WIN32)
#define TAS_SEP "\\"
#else
#define TAS_SEP "/"
#endif
#define TAS_KEEP 8
#define TAS_CLK 0x4B8B94u   /* 12 words: total ms, dt ms, total s, dt s; the same again (never paused); the base ones */
#define TAS_MENUMAX 64
#define TAS_POLLS 64
typedef struct { uint16_t wall; uint32_t clk[12]; uint8_t ports, ncam, cam[16], hashed; uint8_t raw[4][18], out[4][18]; uint32_t hash; } TasStep;
enum { TAS_IDLE, TAS_ARMED, TAS_ACTIVE };
static int tas_mode = -1;            /* 0 off, 1 recording, 2 playing */
static int tas_state, tas_was_play, tas_kind, tas_slot, tas_short, tas_over;
static uint32_t tas_seed, tas_t0, tas_base, tas_step_n, tas_last, tas_armed_at, tas_seq, tas_match, tas_seen, tas_live, tas_pads, tas_offthread, tas_play_ms, tas_entry_n;
static uint32_t tas_polled[4], tas_packet[4], tas_prev[12];
static uint32_t tas_first_bad, tas_first_ms, tas_bad, tas_checked;
static tt_dword tas_thread;
static int32_t tas_menu_w[TAS_MENUMAX]; static int tas_menu_n;
static TasStep tas_cur; static int tas_cam_at; static uint8_t tas_cam_k;
static uint8_t tas_lraw[4][18], tas_lout[4][18];   /* the pads as last written / read */
static void *tas_f; static uint8_t *tas_buf; static uint32_t tas_len, tas_at;
static void (*tas_pad_prev)(unsigned long port, void *st);
static const uint8_t tas_order[12] = { 11, 9, 10, 8, 0, 1, 2, 3, 4, 5, 6, 7 };

extern volatile int tt_vs_menu_on;
extern int tt_net_on(void), tt_net_level_loaded(void), tt_vs_survival(void), tt_vs_conquest(void);
extern int tt_tas_menu(int32_t *w, int max, int set); extern void tt_tas_ini(char *out, int n);
static void tas_seed_modes(uint32_t s);   /* (Survival's and the voices' own, twotowers_manual.c) */
static void tas_pad_filter(unsigned long port, void *st);
static int tas_pad_hook(unsigned long port, void *st);
extern __declspec(dllimport) tt_dword __stdcall GetCurrentThreadId(void);

static uint32_t tas_ms(void) { extern __declspec(dllimport) tt_dword __stdcall GetTickCount(void); return (uint32_t)GetTickCount(); }
static int tas_play_screen(void) { uint32_t s = MEM32(0x4AD050u); return s == 6u || s == 8u; }

/* ---- the file ---- */
static const char *tas_key(const char *k)   /* the header's "k=" value, or NULL */
{
    const char *p = (const char *)tas_buf; size_t n = strlen(k);
    while (p && *p) { if (!strncmp(p, k, n) && p[n] == '=') return p + n + 1; p = strchr(p, '\n'); if (p) p++; }
    return NULL;
}
static uint32_t tas_key_u(const char *k) { const char *v = tas_key(k); return v ? (uint32_t)strtoul(v, NULL, 0) : 0u; }
static int tas_load(const char *path)
{
    char l[32] = ""; uint32_t seq = 0, hdr = 0, cap = 0, n; uint8_t *body; void *f = fopen(path, "rb");
    if (!f) { tt_dbg("[TAS] cannot open %s\n", path); return 0; }
    if (fread(l, 1, 31, f) == 31u && !strncmp(l, "TTAS1 seq=", 10)) { seq = (uint32_t)strtoul(l + 10, NULL, 10); hdr = (uint32_t)strtoul(l + 23, NULL, 10); }
    if (!hdr || hdr > 1000000u) { tt_dbg("[TAS] %s is not a recording\n", path); fclose(f); return 0; }
    tas_len = 0;
    for (;;) {
        if (tas_len + 65536u > cap) { uint8_t *b; cap = cap ? cap * 2u : 1048576u; b = (uint8_t *)realloc(tas_buf, cap + 1u); if (!b) { fclose(f); return 0; } tas_buf = b; }
        n = (uint32_t)fread(tas_buf + tas_len, 1, 65536u, f); if (!n) break; tas_len += n;
    }
    fclose(f);
    if (tas_len <= hdr + 1u) { tt_dbg("[TAS] %s has no steps\n", path); return 0; }
    body = tas_buf + hdr + 1u; body[-1] = 0;   /* (the header's last newline: its text ends there) */
    tas_at = hdr + 1u; tas_seq = seq; tas_seed = tas_key_u("seed"); tas_t0 = tas_key_u("t0"); tas_base = tas_key_u("base"); tas_kind = (int)tas_key_u("kind");
    { const char *v = tas_key("menu"); char *e; tas_menu_n = 0;
        while (v && *v && *v != '\n' && tas_menu_n < TAS_MENUMAX) { long x = strtol(v, &e, 10); if (e == v) break; tas_menu_w[tas_menu_n++] = (int32_t)x; v = e; } }
    tt_dbg("[TAS] playing %s: match %u, kind %d, seed %08X, %u bytes of steps%s\n", path, seq, tas_kind, tas_seed, tas_len - hdr - 1u,
           tas_kind == 1 ? "" : " (a restarted level: only near the original)");
    return 1;
}
static uint32_t tas_exe_id(void)   /* the exe's file summed up (its link stamp is 0): another sum is another build */
{
    extern __declspec(dllimport) tt_dword __stdcall GetModuleFileNameA(void *, char *, tt_dword); static uint32_t id; static uint32_t b[16384]; char p[512]; size_t n, i; void *f; uint32_t h = 2166136261u;
    if (id) return id;
    n = GetModuleFileNameA(NULL, p, sizeof p); if (!n || n >= sizeof p || !(f = fopen(p, "rb"))) return 0;
    while ((n = fread(b, 1, sizeof b, f)) >= 4u) for (i = 0; i < n / 4u; i++) h = (h ^ b[i]) * 16777619u;
    fclose(f); return id = h | 1u;
}
static void tas_dir(char *out, size_t n)
{
    extern __declspec(dllimport) tt_dword __stdcall GetModuleFileNameA(void *, char *, tt_dword); extern __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
    const char *e = getenv("TT_TAS_DIR"); char *s;
    if (e && *e) snprintf(out, n, "%s", e);
    else { char p[512]; tt_dword c = GetModuleFileNameA(NULL, p, sizeof p); if (!c || c >= sizeof p) p[0] = 0; s = strrchr(p, TAS_SEP[0]); if (s) *s = 0; snprintf(out, n, "%s" TAS_SEP "partidas", p[0] ? p : "."); }
    CreateDirectoryA(out, NULL);
}
static int tas_add(char *b, int at, int max, const char *s) { int n = (int)strlen(s); if (at + n >= max) return at; memcpy(b + at, s, (size_t)n); b[at + n] = 0; return at + n; }
static int tas_open(void)
{
    static char h[98304]; char dir[512], path[600], line[1200], l[32]; int n = 0, i, k, slot = 1; uint32_t low = 0xFFFFFFFFu, high = 0; void *f;
    extern __declspec(dllimport) void __stdcall GetLocalTime(uint16_t *); uint16_t t[8];
#if defined(_WIN32)
    extern __declspec(dllimport) char *__stdcall GetEnvironmentStringsA(void); extern __declspec(dllimport) int __stdcall FreeEnvironmentStringsA(char *);
#endif
    tas_dir(dir, sizeof dir);
    for (i = 1; i <= TAS_KEEP; i++) {   /* the oldest one's place, an empty one before */
        uint32_t s = 0; snprintf(path, sizeof path, "%s" TAS_SEP "partida_%d.tas", dir, i); memset(l, 0, sizeof l);
        f = fopen(path, "rb"); if (f) { if (fread(l, 1, 31, f) == 31u && !strncmp(l, "TTAS1 seq=", 10)) s = (uint32_t)strtoul(l + 10, NULL, 10); fclose(f); }
        if (s < low) { low = s; slot = i; } if (s > high) high = s;
    }
    if (tas_short && tas_slot) { slot = tas_slot; high = tas_seq - 1u; }   /* (the last was a few seconds: in its place) */
    tas_slot = slot; tas_seq = high + 1u; tas_short = 0;
    GetLocalTime(t);
    snprintf(line, sizeof line, "ver=1\nexe=0x%08X\ndate=%04u-%02u-%02u %02u:%02u:%02u\nmode=%s\nlevel=%u\nkind=%d\nmatch=%u\nseed=0x%08X\nt0=%u\nbase=0x%08X\npads=%u\ndiff=%u\nmenu=",
             tas_exe_id(), t[0], t[1], t[3], t[4], t[5], t[6], tt_vs_survival() ? "SV" : "CQ", MEM32(0x1BB2A4u), tas_kind, tas_match, tas_seed, tas_t0, tas_base, tas_pads, (unsigned)MEM8(0x4AB69Cu));
    n = tas_add(h, n, (int)sizeof h, line);
    for (k = 0; k < tas_menu_n; k++) { snprintf(line, sizeof line, "%s%d", k ? " " : "", (int)tas_menu_w[k]); n = tas_add(h, n, (int)sizeof h, line); }
    n = tas_add(h, n, (int)sizeof h, "\n");
#if defined(_WIN32)
    { char *env = GetEnvironmentStringsA(), *p = env; for (; p && *p; p += strlen(p) + 1) if (!strncmp(p, "TT_", 3) || !strncmp(p, "RECOMP_", 7)) { snprintf(line, sizeof line, "env:%s\n", p); n = tas_add(h, n, (int)sizeof h, line); } if (env) FreeEnvironmentStringsA(env); }
#else
    { extern char **environ; char **p = environ; for (; p && *p; p++) if (!strncmp(*p, "TT_", 3) || !strncmp(*p, "RECOMP_", 7)) { snprintf(line, sizeof line, "env:%s\n", *p); n = tas_add(h, n, (int)sizeof h, line); } }
#endif
    { char p[512] = "", *q, *e; static char b[32768]; size_t c; tt_tas_ini(p, sizeof p); f = p[0] ? fopen(p, "rb") : NULL;   /* the settings, but no online address */
        if (f) { c = fread(b, 1, sizeof b - 1u, f); b[c] = 0; fclose(f);
            for (q = b; *q; q = e) { e = strchr(q, '\n'); if (e) *e++ = 0; else e = q + strlen(q); if (strstr(q, "address") || !*q) continue; { size_t z = strlen(q); if (z && q[z - 1] == '\r') q[z - 1] = 0; } snprintf(line, sizeof line, "ini:%s\n", q); n = tas_add(h, n, (int)sizeof h, line); } } }
    snprintf(path, sizeof path, "%s" TAS_SEP "partida_%d.tas", dir, slot);
    tas_f = fopen(path, "wb");
    if (!tas_f) { tt_dbg("[TAS] cannot write %s: this match is not recorded\n", path); return 0; }
    snprintf(l, sizeof l, "TTAS1 seq=%08u hdr=%08u", tas_seq % 100000000u, (unsigned)n); l[31] = '\n';
    fwrite(l, 1, 31, tas_f); fwrite("\n", 1, 1, tas_f); fwrite(h, 1, (size_t)n, tas_f); fflush(tas_f);
    tt_dbg("[TAS] recording match %u in %s (kind %d, seed %08X)\n", tas_seq, path, tas_kind, tas_seed);
    return 1;
}

/* ---- one step's record ---- */
static float tas_f32(uint32_t w) { float f; memcpy(&f, &w, 4); return f; }
static uint32_t tas_u32(float f) { uint32_t w; memcpy(&w, &f, 4); return w; }
/* the clock word k as the game makes it from those before it in tas_order: only the ones not so are written */
static uint32_t tas_predict(const uint32_t *c, int k)
{
    if (k == 11) return tas_prev[11];
    if (k == 9) return tas_u32((float)((double)tas_f32(c[11]) * 1000.0));
    if (k == 10) return tas_u32((float)((double)tas_f32(tas_prev[10]) + (double)tas_f32(c[11])));
    if (k == 8) return tas_u32((float)(((double)tas_f32(tas_prev[10]) + (double)tas_f32(c[11])) * 1000.0));
    return tas_prev[k] ? c[8 + (k & 3)] : 0u;
}
static void tas_write(void)
{
    uint8_t b[256]; uint32_t n = 4; uint16_t mask = 0; int i, k;
    if (!tas_f) return;
    for (i = 0; i < 12; i++) { k = tas_order[i]; if (tas_cur.clk[k] != tas_predict(tas_cur.clk, k)) { mask |= (uint16_t)(1u << k); memcpy(b + n, &tas_cur.clk[k], 4); n += 4; } }
    memcpy(tas_prev, tas_cur.clk, sizeof tas_prev);
    if (tas_cur.ports) { mask |= 1u << 12; b[n++] = tas_cur.ports; for (i = 0; i < 4; i++) if (tas_cur.ports >> i & 1) { memcpy(b + n, tas_cur.raw[i], 18); memcpy(b + n + 18, tas_cur.out[i], 18); n += 36; } }
    if (tas_cur.ncam) { mask |= 1u << 13; b[n++] = tas_cur.ncam; memcpy(b + n, tas_cur.cam, tas_cur.ncam); n += tas_cur.ncam; }
    if (tas_cur.hashed) { mask |= 1u << 14; memcpy(b + n, &tas_cur.hash, 4); n += 4; }
    memcpy(b, &mask, 2); memcpy(b + 2, &tas_cur.wall, 2);
    if (fwrite(b, 1, n, tas_f) != n) { tt_dbg("[TAS] the disk took no more: the recording ends at step %u\n", tas_step_n); fclose(tas_f); tas_f = NULL; return; }
    if (tas_step_n % 512u == 0u) fflush(tas_f);
}
static int tas_take(void *to, uint32_t n) { if (n > tas_len - tas_at) return 0; memcpy(to, tas_buf + tas_at, n); tas_at += n; return 1; }
static int tas_read(void)   /* 0: no whole record left */
{
    uint16_t mask; int i, k;
    memset(&tas_cur, 0, sizeof tas_cur);
    if (!tas_take(&mask, 2) || !tas_take(&tas_cur.wall, 2)) return 0;
    for (i = 0; i < 12; i++) { k = tas_order[i]; if (!(mask >> k & 1)) tas_cur.clk[k] = tas_predict(tas_cur.clk, k); else if (!tas_take(&tas_cur.clk[k], 4)) return 0; }
    memcpy(tas_prev, tas_cur.clk, sizeof tas_prev);
    if (mask >> 12 & 1) { if (!tas_take(&tas_cur.ports, 1)) return 0;
        for (i = 0; i < 4; i++) if (tas_cur.ports >> i & 1) { if (!tas_take(tas_lraw[i], 18) || !tas_take(tas_lout[i], 18)) return 0; tas_seen |= 1u << i; tas_packet[i]++; } }
    if (mask >> 13 & 1) { if (!tas_take(&tas_cur.ncam, 1) || tas_cur.ncam > sizeof tas_cur.cam || !tas_take(tas_cur.cam, tas_cur.ncam)) return 0; }
    if (mask >> 14 & 1) { tas_cur.hashed = 1; if (!tas_take(&tas_cur.hash, 4)) return 0; }
    return 1;
}

/* ---- the state ---- */
static void tas_init(void)
{
    const char *p;
    if (tas_mode >= 0) return;
    tas_mode = 0; tas_thread = GetCurrentThreadId();
    if (getenv("TT_VS_OLDTAS") || tt_net_on()) return;
    if ((p = getenv("TT_TAS_PLAY")) != NULL && *p) {
        if (!tas_load(p)) { if (getenv("TT_TAS_EXIT")) { extern __declspec(dllimport) void __stdcall ExitProcess(tt_dword); fflush(NULL); ExitProcess(3); } return; }
        tas_mode = 2; tas_pads = tas_key_u("pads"); tt_net_ms = tas_t0 - 600000u;   /* (all the menus' stamps older than the match) */
        if (tas_key_u("exe") != tas_exe_id()) tt_dbg("[TAS] recorded with another build (%08X, this is %08X): the same start and seeds, the match parts where the AI does\n", tas_key_u("exe"), tas_exe_id());
    } else if ((p = getenv("TT_TAS")) != NULL && atoi(p)) { tas_mode = 1; tt_dbg("[TAS] the matches of Survival and Conquest are recorded\n"); }
}
int tt_tas_active(void) { return tas_state == TAS_ACTIVE; }
int tt_tas_on(void) { return tas_mode == 2 || (tas_mode == 1 && tas_state != TAS_IDLE); }
uint32_t tt_tas_entry(void) { return tas_entry_n; }
static void tas_seeds(void)
{
    uint32_t a = eax, c = ecx, d = edx, s = esp, p;
    tt_net_seed_v = tas_seed; coop_rand_r = tas_seed ^ 0x2545F491u; coop_rand_r |= 1u; coop_rand_seeded = 1;
    tas_seed_modes(tas_seed);
    PUSH32(esp, 0x00100122u); sub_001031D7(); p = eax;   /* (the game's rand(): the thread's own, +0x14) */
    if (p >= 0x10000u && p < 0x88000000u) MEM32(p + 0x14u) = tas_seed;
    eax = a; ecx = c; edx = d; esp = s;
}
static void tas_end(const char *why)
{
    if (tas_state == TAS_ACTIVE && tas_mode == 1) {
        if (tas_step_n) tas_write();
        if (tas_f) fclose(tas_f); tas_f = NULL;
        tas_short = tas_play_ms < 20000u;
        tt_dbg("[TAS] recorded: %u steps, %u s (%s)\n", tas_step_n, tas_play_ms / 1000u, why);
    } else if (tas_state == TAS_ACTIVE && tas_mode == 2) {
        tas_over = 1;
        if (tas_bad) tt_dbg("[TAS] played %u steps, %u s (%s): the same up to step %u (%u s), %u of %u checks differ\n", tas_step_n, tas_play_ms / 1000u, why, tas_first_bad, tas_first_ms / 1000u, tas_bad, tas_checked);
        else tt_dbg("[TAS] played %u steps, %u s (%s): THE SAME MATCH, %u checks\n", tas_step_n, tas_play_ms / 1000u, why, tas_checked);
        if (getenv("TT_TAS_EXIT")) { extern __declspec(dllimport) void __stdcall ExitProcess(tt_dword); fflush(NULL); ExitProcess(tas_bad ? 2u : 0u); }
    }
    tas_state = TAS_IDLE;
}
/* a match chosen, before it is set up (sub_000D1C10) */
static void tas_arm(void)
{
    tas_init();
    if (!tas_mode || tt_net_on() || tas_over) return;
    if (tas_state == TAS_ACTIVE) tas_end("a new match");
    if (tas_over) return;
    if (tas_mode == 2) { tt_tas_menu(tas_menu_w, tas_menu_n, 1); MEM8(0x4AB69Cu) = (uint8_t)tas_key_u("diff"); }
    if (!tt_vs_survival() && !tt_vs_conquest()) { tas_state = TAS_IDLE; return; }
    if (tas_mode == 1) {
        tas_menu_n = tt_tas_menu(tas_menu_w, TAS_MENUMAX, 0);
        tas_kind = 1; tas_match++; tas_seed = (tas_ms() * 2654435761u) ^ (tas_match << 20) | 1u; tas_t0 = tas_ms() - 1000000u; tas_pads = tas_live;
    }
    tt_net_ms = tas_t0; tas_armed_at = tas_ms(); tas_state = TAS_ARMED;
    tas_seeds();
    tt_dbg("[TAS] match ready (seed %08X)\n", tas_seed);
}
static void tas_enter(void)
{
    if (tas_mode == 1 && tas_state == TAS_IDLE) {   /* the level again, without a new game */
        tas_menu_n = tt_tas_menu(tas_menu_w, TAS_MENUMAX, 0);
        tas_kind = 2; tas_match++; tas_seed = (tas_ms() * 2654435761u) ^ (tas_match << 20) | 1u; tas_t0 = tas_ms() - 1000000u; tas_pads = tas_live;
    }
    if (tas_mode == 1) { float t = tas_f32(MEM32(TAS_CLK + 40u)); t = t > 0.0f && t < 1.0e6f ? t + 100.0f : 100.0f; if (t < 300.0f) t = 300.0f; tas_base = tas_u32(t);
        if (!tas_open()) { tas_state = TAS_IDLE; tas_mode = 0; return; } }
    tas_state = TAS_ACTIVE; tas_entry_n++; tas_step_n = tas_play_ms = tas_seen = 0; tas_last = tas_ms();
    memset(&tas_cur, 0, sizeof tas_cur); memset(tas_prev, 0, sizeof tas_prev); memset(tas_lraw, 0, sizeof tas_lraw); memset(tas_lout, 0, sizeof tas_lout);
    /* the game's running time on, past every stamp of the loading (how long it took is not the same twice) */
    MEM32(TAS_CLK + 40u) = tas_base; MEM32(TAS_CLK + 32u) = tas_u32(tas_f32(tas_base) * 1000.0f);
    tt_net_ms = tas_t0; tas_seeds();
}
/* once a step, before its times */
static void tas_step(void)
{
    extern void (*volatile xbox_pad_filter)(unsigned long port, void *st); extern int (*volatile xbox_pad_net)(unsigned long port, void *st);
    int play;
    tas_init();
    if (!tas_mode) return;
    tas_thread = GetCurrentThreadId();
    if (xbox_pad_filter && xbox_pad_filter != tas_pad_filter) { tas_pad_prev = xbox_pad_filter; xbox_pad_filter = tas_pad_filter; }
    if (tas_mode == 2 && !xbox_pad_net && !tt_net_on()) xbox_pad_net = tas_pad_hook;
    play = tt_vs_menu_on && tt_net_level_loaded() && tas_play_screen() && !tt_net_on() && (tt_vs_survival() || tt_vs_conquest());
    if (tas_state == TAS_ACTIVE && !play) tas_end("the match was left");
    else if (tas_state == TAS_ARMED && play) tas_enter();
    else if (tas_state == TAS_ARMED && tas_ms() - tas_armed_at > 240000u) { tas_state = TAS_IDLE; tt_dbg("[TAS] the match never began\n"); }
    else if (tas_state == TAS_IDLE && tas_mode == 1 && play && !tas_was_play) tas_enter();
    tas_was_play = play;
    if (tas_state != TAS_ACTIVE) return;
    if (tas_mode == 1) {
        uint32_t t = tas_ms(), w = t - tas_last; static int fake = -1;
        if (tas_step_n) tas_write();
        if (fake < 0) { const char *e = getenv("TT_FAKE_FRAME_MS"); fake = e ? (int)(atof(e) + 0.5) : 0; }
        memset(&tas_cur, 0, sizeof tas_cur); tas_last = t; tas_cur.wall = (uint16_t)(fake > 0 ? (uint32_t)fake : w > 65535u ? 65535u : w);
    } else if (!tas_read()) { tas_end("the recording ends here"); return; }
    tas_step_n++; tas_play_ms += tas_cur.wall; tas_cam_at = 0; memset(tas_polled, 0, sizeof tas_polled);
}
/* the clock's words, once the game has made them */
static void tas_times(void)
{
    uint32_t k;
    if (tas_state != TAS_ACTIVE) return;
    for (k = 0; k < 12; k++) if (tas_mode == 1) tas_cur.clk[k] = MEM32(TAS_CLK + 4u * k); else MEM32(TAS_CLK + 4u * k) = tas_cur.clk[k];
}
/* the sim clock's part of this step: 1 when it is ours */
static int tas_clock(void)
{
    if (tas_state == TAS_ACTIVE) { tt_net_ms += tas_cur.wall; return 1; }
    return tas_state == TAS_ARMED;
}

/* ---- the pads: the first poll of a step is the step's ---- */
/* (test) TT_TAS_FAKEPAD=1: a hand on player 1's pad while recording, never the same twice; a pause at 40 s */
static void tas_fake(uint8_t *g)
{
    static uint32_t r, next, bnext, bend; static int16_t s[4]; static uint8_t a[8]; static uint16_t w; uint32_t t = tas_ms(); int i; int16_t v; uint16_t bt;
#define TAS_R() ((r = r * 1664525u + 1013904223u) >> 12)
    if (!r) r = t | 1u;
    if ((int32_t)(t - next) >= 0) { next = t + 250u + TAS_R() % 900u; for (i = 0; i < 4; i++) s[i] = (int16_t)((int)(TAS_R() % 60001u) - 30000); if (TAS_R() % 4u == 0) s[0] = s[1] = 0; if (TAS_R() % 2u) s[2] = s[3] = 0; }
    if ((int32_t)(t - bnext) >= 0) { static const uint8_t k[8] = { 0, 0, 0, 2, 3, 1, 6, 7 }; memset(a, 0, 8); a[k[TAS_R() % 8u]] = 255; w = TAS_R() % 12u == 0 ? (uint16_t)(1u << (TAS_R() % 4u)) : 0; bend = t + 60u + TAS_R() % 160u; bnext = bend + 80u + TAS_R() % 400u; }
    memset(g, 0, 18);
    bt = (int32_t)(t - bend) < 0 ? w : 0; if ((int32_t)(t - bend) < 0) memcpy(g + 2, a, 8);
    for (i = 0; i < 4; i++) { v = (int16_t)(s[i] + (int)(TAS_R() % 400u) - 200); memcpy(g + 10 + 2 * i, &v, 2); }
    if (tas_play_ms > 40000u && tas_play_ms < 44500u) { memset(g, 0, 18); bt = tas_play_ms < 40200u || tas_play_ms > 44300u ? 0x10u : 0; }
    memcpy(g, &bt, 2);
#undef TAS_R
}
static void tas_pad_filter(unsigned long port, void *st)
{
    uint8_t *g = (uint8_t *)st + 4;
    if (port < 4) tas_live |= 1u << port;
    if (tas_mode == 2 && (tas_state != TAS_IDLE)) return;   /* (the hook's own) */
    if (tas_mode != 1 || tas_state != TAS_ACTIVE || port > 3) { if (tas_pad_prev) tas_pad_prev(port, st); return; }
    if (GetCurrentThreadId() != tas_thread) { if (!tas_offthread++) tt_dbg("[TAS] pad %lu read from another thread: given the step's\n", port); memcpy(g, tas_lout[port], 18); return; }
    if (tas_polled[port]++ == 0) {
        uint8_t raw[18]; static int fk = -1; if (fk < 0) fk = getenv("TT_TAS_FAKEPAD") != NULL;
        if (fk && !port) tas_fake(g);
        memcpy(raw, g, 18);
        if (tas_pad_prev) tas_pad_prev(port, st);
        if (!(tas_seen >> port & 1) || memcmp(raw, tas_lraw[port], 18) || memcmp(g, tas_lout[port], 18)) {
            tas_seen |= 1u << port; tas_cur.ports |= (uint8_t)(1u << port); tas_packet[port]++;
            memcpy(tas_lraw[port], raw, 18); memcpy(tas_lout[port], g, 18); memcpy(tas_cur.raw[port], raw, 18); memcpy(tas_cur.out[port], g, 18);
        }
    } else if (tas_polled[port] > TAS_POLLS) {   /* a loop of its own waiting for a button, inside one step */
        static int said; if (!said) { said = 1; tt_dbg("[TAS] pad %lu read over %d times in step %u: live there\n", port, TAS_POLLS, tas_step_n); }
        if (tas_pad_prev) tas_pad_prev(port, st); return;
    } else memcpy(g, tas_lout[port], 18);
    memcpy(st, &tas_packet[port], 4);
}
static int tas_pad_hook(unsigned long port, void *st)
{
    uint8_t *g = (uint8_t *)st + 4;
    if (tas_mode != 2 || tas_state == TAS_IDLE || port > 3) return -1;
    if (tas_state == TAS_ARMED) { if (!((tas_pads | 1u) >> port & 1)) return 0; if (st) memset(st, 0, 22); return 1; }
    if (!(tas_seen >> port & 1)) return 0;
    if (!st) return 1;
    if (tas_polled[port]++ == 0 && GetCurrentThreadId() == tas_thread && tas_pad_prev) { memcpy(st, &tas_packet[port], 4); memcpy(g, tas_lraw[port], 18); tas_pad_prev(port, st); }   /* (for what else it does: the shop's own buttons) */
    memcpy(st, &tas_packet[port], 4); memcpy(g, tas_lout[port], 18);
    return 1;
}

/* ---- the camera's search, cut by the real time: at the same view again.  k views tried, late: over its time ---- */
static int tas_cam_cut(int k, int late)
{
    if (tas_state != TAS_ACTIVE) return late;
    if (tas_mode == 1) { if (late) tas_cam_k = (uint8_t)k; return late; }
    return tas_cam_at < tas_cur.ncam && tas_cur.cam[tas_cam_at] && k >= tas_cur.cam[tas_cam_at];
}
static void tas_cam_done(void)
{
    if (tas_state != TAS_ACTIVE) return;
    if (tas_mode == 1) { if (tas_cur.ncam < sizeof tas_cur.cam) tas_cur.cam[tas_cur.ncam++] = tas_cam_k; tas_cam_k = 0; }   /* (0: not cut) */
    else tas_cam_at++;
}

/* ---- the check: the characters' state every 16 steps ---- */
static int tas_hash_due(void) { return tas_state == TAS_ACTIVE && (tas_mode == 1 ? tas_step_n % 16u == 0u : tas_cur.hashed); }
static void tas_hash(uint32_t h)
{
    if (!tas_hash_due()) return;
    if (tas_mode == 1) { tas_cur.hashed = 1; tas_cur.hash = h; return; }
    tas_checked++;
    if (h == tas_cur.hash) return;
    if (!tas_bad++) { tas_first_bad = tas_step_n; tas_first_ms = tas_play_ms; tt_dbg("[TAS] step %u (%u s): not the recorded match from here (%08X, was %08X)\n", tas_step_n, tas_play_ms / 1000u, h, tas_cur.hash); }
}

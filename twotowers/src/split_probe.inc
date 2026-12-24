/* PD0 (split screen study, probe only): 0xF1240 draws the world once per frame (ecx = this, one stack arg, ret 4;
 * its core is 0x430B0(min(int([4B8B98]), 100), this+0x2090, arg)). With TT_SPLIT_PROBE=N (2..4) and during play it
 * draws the world N times per frame with the same camera, to measure what each extra view costs. Off = untouched.
 * [SPLIT] lines every 2 s: calls, passes and the mean ms of the whole hook (all passes) and of one pass. */
extern void sub_000F1240_gen(void);
extern int tt_in_scene(void);

/* ---- PD1 (The128ReBits): split screen, one view per player ----
 * TT_SPLIT=N (2..4, Versus/Survival): the world is drawn once per player each frame, each with a camera that follows
 * that player, into his part of the screen. 2 players: side by side (TT_SPLIT_LAYOUT=1: one above the other); 3: three
 * quarters, the fourth the shared camera (the whole fight); 4: four quarters.
 * Per view (from F1310, return 0xF135F): the camera at [0x43B164] is set (+0x40 look, +0x50 eye and their copies of
 * the last frame) and its view rebuilt (0x684C0 on it, 0x60960 on +0x18, as the Versus camera does); the view's
 * rectangle goes into the pushbuffer (the runtime makes it the viewport and scissor, nv2a_pb_exec.c); then the world
 * (F1240) and the objects queued for it (0x8DAC0 fills the queue, 0x522E0 empties it). The last view's two are F1310's
 * own; after them (hook on 0x522E0) the whole frame again and the shared camera back, so the HUD and everything that
 * reads the camera (the sticks, the AI) see what they always did. The projection's shape follows the views' shape
 * (tt_split_aspect, applied in the 0x4E890 hook). The camera "follows the player": the shared camera's heading and
 * pitch, centred on each hero at TT_SPLIT_DIST (20) units, kept in the arena's eye box and in front of walls; with
 * the shared heading the sticks keep meaning the same direction for everyone (a camera of one's own is PD3).
 * 6 MB frame pushbuffers come with TT_SPLIT (twotowers_host.h). TT_SPLIT_OLD1=1: as before PD1 (one view). */
float tt_split_aspect = 1.0f, tt_split_aspect_applied = 1.0f;
static int split_env = -1, split_layout, split_pending, split_frames;
static int split_dbg;   /* TT_SPLIT_DBG (tests): 1 no rectangles, 2 no extra object passes, 4 no per-player camera, 8 no projection shape,
                         * 16 log the pushbuffer, 32 log 0x522E0's steps, 64 the extra passes with 0x4B570 (as before the fix) */
static int split_frames_in;   /* inside a view's own object pass (split_frame) */
static float split_dist = 20.0f, split_len[VS_MAXP];
static uint32_t split_saved[18];
extern void sub_000522E0_gen(void);
extern void sub_000684C0(void);
extern void sub_00060960(void);
extern void sub_0008DAC0(void);
static int split_req(void)
{
    if (split_env < 0) {
        const char *s = getenv("TT_SPLIT"), *o = getenv("TT_SPLIT_OLD1");
        split_env = s && !(o && atoi(o) == 1) ? atoi(s) : 0;
        if (split_env > 4) split_env = 4;
        s = getenv("TT_SPLIT_LAYOUT"); split_layout = s ? atoi(s) : 0;
        s = getenv("TT_SPLIT_DIST"); if (s && atof(s) > 4.0) split_dist = (float)atof(s);
        s = getenv("TT_SPLIT_DBG"); split_dbg = s ? atoi(s) : 0;
        if (split_env >= 2) tt_dbg("[SPLIT] split screen asked: %d views, layout %d, distance %.1f\n", split_env, split_layout, split_dist);
    }
    return split_env;
}
/* players with a view now (0: no split screen this frame) */
static int split_players(void)
{
    int n = split_req(); uint32_t scr = MEM32(0x4AD050u);
    if (cq43_solo() || sv_solo()) return 0;
    if (n < 2 || (scr != 6 && scr != 8) || tt_in_scene() || !tt_vs_on() || !vs_have || MEM32(0x43B164u) < 0x10000u) return 0;
    if (n > vs_nslots()) n = vs_nslots();
    return n >= 2 ? n : 0;
}
int tt_split_on_now(void) { return split_pending || split_players() > 0; }
static void split_rect(int n, int v, uint32_t *r)
{
    if (n == 2 && split_layout == 1) { r[0] = 0; r[1] = (uint32_t)v * 240u; r[2] = 640; r[3] = 240; }
    else if (n == 2) { r[0] = (uint32_t)v * 320u; r[1] = 0; r[2] = 320; r[3] = 480; }
    else { r[0] = (uint32_t)(v & 1) * 320u; r[1] = (uint32_t)(v >> 1) * 240u; r[2] = 320; r[3] = 240; }
}
/* the view's rectangle into the game's own pushbuffer (D3D's way: room made by 0x11ABA0 when the write pointer
 * [dev] reaches [dev+4], which keeps 0x200 bytes spare); 0 0 0 0 = the whole frame */
static void split_pb_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h)
{
    uint32_t dev = MEM32(0x00124180u), p, sp = esp, r0 = eax, r1 = ecx, r2 = edx;
    if (dev < 0x10000u || (split_dbg & 1)) return;
    p = MEM32(dev);
    if (p >= MEM32(dev + 4)) { PUSH32(esp, 0x00115F73u); sub_0011ABA0(); esp = sp; p = eax; }
    MEM32(p) = 0x000402DCu; MEM32(p + 4) = x | w << 16;
    MEM32(p + 8) = 0x000402FCu; MEM32(p + 12) = y | h << 16;
    MEM32(dev) = p + 16;
    { static int k; if ((split_dbg & 16) && k++ < 24) tt_dbg("[SPLIT] rect %u %u %u %u at %08X (end %08X, flags %08X, recording %08X)\n",
                                                              x, y, w, h, p, MEM32(dev + 4), MEM32(dev + 8), MEM32(dev + 0x350)); }
    eax = r0; ecx = r1; edx = r2;
}
static void split_view_rebuild(void)
{
    uint32_t sp = esp, r0 = eax, r1 = ecx, r2 = edx, cm = MEM32(0x43B164u);
    if (cm < 0x10000u) return;
    ecx = cm; PUSH32(esp, 0x000684C0u); sub_000684C0(); esp = sp;
    if (MEM32(cm + 0x18) >= 0x10000u) { ecx = MEM32(cm + 0x18); PUSH32(esp, 0x00060960u); sub_00060960(); esp = sp; }
    eax = r0; ecx = r1; edx = r2;
}
/* ---- PD4 (The128ReBits): the trees and leaves between a view's camera and its player ----
 * The camera's ray (vs_ray) meets the level's walls but not the trees' trunks and leaves, and with each view turned its
 * own way they stood between the eye and the player (Amon Hen). Each view's near plane goes out to TT_SPLIT_NEAR (0.45)
 * of its eye's distance, at most TT_SPLIT_NEARMAX (9) units: what is nearer the eye is not drawn. The ground at the
 * view's bottom edge stays further than that (at the steepest-to-flattest pitch, 0.48..0.77 of the distance).
 * The shared fourth view and the single view keep the game's own. TT_SPLIT_NEAR=0: as PD3. */
float tt_split_near, tt_split_near_applied;
static float split_near_k = -1.0f, split_near_max = 9.0f;
static float split_near_for(int p)
{
    if (split_near_k < 0.0f) { const char *s = getenv("TT_SPLIT_NEAR"), *m = getenv("TT_SPLIT_NEARMAX");
        split_near_k = s ? (float)atof(s) : 0.45f; if (split_near_k > 0.7f) split_near_k = 0.7f; if (split_near_k < 0.0f) split_near_k = 0.0f;
        if (m && atof(m) > 1.0) split_near_max = (float)atof(m);
        tt_dbg("[SPLIT] PD4 near plane: %.2f of the distance, at most %.1f\n", split_near_k, split_near_max); }
    if (split_near_k <= 0.0f || p < 0 || p >= VS_MAXP || split_len[p] <= 0.0f) return 0.0f;
    return fminf(split_near_max, split_len[p] * split_near_k);
}
/* the projection's shape for the views (the shot's own arguments again, as coop_persp_reapply does); near: the
 * view's near plane (0: the game's) */
static void split_persp_near(float want, float nearp)
{
    tt_split_aspect = want; tt_split_near = nearp;
    if ((fabsf(want - tt_split_aspect_applied) < 0.001f && fabsf(nearp - tt_split_near_applied) < 0.25f) || !coop_persp_obj) return;
    {
        uint32_t sp = esp, r0 = eax, r1 = ecx, r2 = edx;
        coop_persp_ours = 1;
        PUSH32(esp, coop_persp_args[3]); PUSH32(esp, coop_persp_args[2]); PUSH32(esp, coop_persp_args[1]); PUSH32(esp, coop_persp_args[0]); PUSH32(esp, 0x0004E890u);
        ecx = coop_persp_obj; sub_0004E890();
        esp = sp; eax = r0; ecx = r1; edx = r2; coop_persp_ours = 0;
        { static int k; if ((split_dbg & 128) && k++ < 12) { float g; memcpy(&g, &coop_persp_args[2], 4); tt_dbg("[SPLIT] near plane %.2f (game's %.2f), the shot's frustum now %.2f..%.1f\n", nearp, g, MEMF(coop_persp_obj), MEMF(coop_persp_obj + 4)); } }
    }
}
static void split_persp(float want)
{
    tt_split_aspect = want;
    if (tt_split_near != 0.0f) { split_persp_near(want, 0.0f); return; }
    if (fabsf(want - tt_split_aspect_applied) < 0.001f || !coop_persp_obj) return;
    {
        uint32_t sp = esp, r0 = eax, r1 = ecx, r2 = edx;
        coop_persp_ours = 1;
        PUSH32(esp, coop_persp_args[3]); PUSH32(esp, coop_persp_args[2]); PUSH32(esp, coop_persp_args[1]); PUSH32(esp, coop_persp_args[0]); PUSH32(esp, 0x0004E890u);
        ecx = coop_persp_obj; sub_0004E890();
        esp = sp; eax = r0; ecx = r1; edx = r2; coop_persp_ours = 0;
        tt_dbg("[SPLIT] projection shape x%.2f\n", want);
    }
}
static void split_cam_save(uint32_t cm) { int i; for (i = 0; i < 18; i++) split_saved[i] = MEM32(cm + 0x40u + 4u * (uint32_t)i); }
static void split_cam_restore(uint32_t cm) { int i; for (i = 0; i < 18; i++) MEM32(cm + 0x40u + 4u * (uint32_t)i) = split_saved[i]; }
/* ---- PD3 (The128ReBits): a camera of each player's own ----
 * TT_SPLIT_CAM: 0 the shared camera's heading for all (PD1); 1 (default) each one's own, turning to keep him in front
 * of his nearest foe standing (within 45 units; none: it stays), its look-at a little toward that foe so both are in
 * the view; 2 each one's own, turning slowly to where he faces. The turn: at most TT_SPLIT_TURN (100) degrees a
 * second, eased, none under 8 degrees off (no shaking with the foe close by), slower with the foe very near.
 * A person's sticks follow his own camera: up is his view's forward (split_stick, from the pad read: the stick turned
 * by his heading less the shared one, which the game and the mod's own aiming read). The CPU's are left as they are. */
static int split_cam_mode = -1;
static float split_turn = 100.0f;
static float split_hd[VS_MAXP], split_foe_off[VS_MAXP][2];   /* (forward heading, radians; the look-at's lean toward the foe) */
static int split_hd_ok[VS_MAXP], split_hd_round = -1;
static uint32_t split_hd_t;
static void split_cam_cfg(void)
{
    if (split_cam_mode >= 0) return;
    { const char *s = getenv("TT_SPLIT_CAM"), *t = getenv("TT_SPLIT_TURN");
      split_cam_mode = s ? atoi(s) : 1; if (split_cam_mode < 0 || split_cam_mode > 2) split_cam_mode = 1;
      if (t && atof(t) > 5.0) split_turn = (float)atof(t); }
    tt_dbg("[SPLIT] PD3 camera: %s, turn %.0f deg/s\n", split_cam_mode == 0 ? "shared heading (PD1)" : split_cam_mode == 1 ? "own, toward the nearest foe" : "own, where he faces", split_turn);
}
static int split_foe(int p, float *d)
{
    uint32_t a = vs_actor(p); int q, best = -1; float bd = 45.0f;
    if (a < 0x10000u) return -1;
    for (q = 0; q < vs_nslots(); q++) { uint32_t b = vs_actor(q); float x;
        if (!vs4_foes(p, q) || !vs4_alive(q) || b < 0x10000u) continue;
        x = hypotf(MEMF(b + 0xF0) - MEMF(a + 0xF0), MEMF(b + 0xF4) - MEMF(a + 0xF4));
        if (x < bd) { bd = x; best = q; } }
    *d = bd; return best;
}
/* each frame of views: every player's heading a step on (sf: the shared camera's forward heading) */
static void split_heading_step(int n, float sf)
{
    uint32_t now = coop_now(); float dt; int p;
    split_cam_cfg();
    if (!split_hd_t || now - split_hd_t > 500u || split_hd_round != vs_round) {   /* (from the shared heading: a new match, round, or views again) */
        for (p = 0; p < VS_MAXP; p++) { split_hd[p] = sf; split_hd_ok[p] = 1; split_foe_off[p][0] = split_foe_off[p][1] = 0.0f; }
        split_hd_round = vs_round; dt = 0.0f;
    } else dt = fminf((float)(now - split_hd_t) / 1000.0f, 0.1f);
    split_hd_t = now | 1u;
    if (split_cam_mode == 0) { for (p = 0; p < VS_MAXP; p++) split_hd[p] = sf; return; }
    for (p = 0; p < n && p < VS_MAXP; p++) {
        uint32_t a = vs_actor(p); float tf = split_hd[p], d = 99.0f, slow = 1.0f, diff, step, ox = 0.0f, oy = 0.0f; int q = -1;
        if (a < 0x10000u) continue;
        if (split_cam_mode == 1) { q = split_foe(p, &d);
            if (q >= 0 && d > 1.5f) { uint32_t b = vs_actor(q); float dx = MEMF(b + 0xF0) - MEMF(a + 0xF0), dy = MEMF(b + 0xF4) - MEMF(a + 0xF4), k = fminf(0.35f, 7.0f / d);
                tf = atan2f(dy, dx); slow = fminf(1.0f, d / 6.0f); ox = dx * k; oy = dy * k; } }
        else { float fx = MEMF(a + 0x70), fy = MEMF(a + 0x74); if (fx * fx + fy * fy > 0.01f) tf = atan2f(fy, fx); slow = 0.5f; }
        diff = remainderf(tf - split_hd[p], 6.2831853f);
        if (fabsf(diff) > 0.14f) {
            step = diff * fminf(1.0f, dt * 3.0f);
            { float mx = split_turn * 0.0174533f * slow * dt; if (step > mx) step = mx; if (step < -mx) step = -mx; }
            split_hd[p] = remainderf(split_hd[p] + step, 6.2831853f);
        }
        split_foe_off[p][0] += (ox - split_foe_off[p][0]) * fminf(1.0f, dt * 3.0f);
        split_foe_off[p][1] += (oy - split_foe_off[p][1]) * fminf(1.0f, dt * 3.0f);
    }
}
/* (pad read, vs_pad_rules) a person's sticks turned to his own camera; slot: the player the pad is read for */
void tt_split_stick(int slot, uint32_t st)
{
    uint32_t cm = MEM32(0x43B164u); float fx, fy, d, c, s; int k;
    extern int tt_vs_cpu(int pl);
    if (slot < 0 || slot >= VS_MAXP || split_cam_mode <= 0 || !split_hd_ok[slot] || !split_hd_t || coop_now() - split_hd_t > 250u
        || split_players() <= slot || tt_vs_cpu(slot) || cm < 0x10000u) return;
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54);
    if (fx * fx + fy * fy < 1e-4f) return;
    d = split_hd[slot] - atan2f(fy, fx); c = cosf(d); s = sinf(d);   /* (stick right/up are the view's right/forward: the same turn) */
    for (k = 0; k < 2; k++) {
        float x = (int16_t)MEM16(st + 0xE + 4u * (uint32_t)k), y = (int16_t)MEM16(st + 0x10 + 4u * (uint32_t)k), rx = x * c - y * s, ry = x * s + y * c;
        rx = fmaxf(-32767.0f, fminf(32767.0f, rx)); ry = fmaxf(-32767.0f, fminf(32767.0f, ry));
        MEM16(st + 0xE + 4u * (uint32_t)k) = (uint16_t)(int16_t)rx; MEM16(st + 0x10 + 4u * (uint32_t)k) = (uint16_t)(int16_t)ry;
    }
    { static uint32_t tl[VS_MAXP]; if ((split_dbg & 128) && coop_now() - tl[slot] > 1000u) { tl[slot] = coop_now();
        tt_dbg("[SPLIT] P%d stick turned %.0f deg\n", slot + 1, remainderf(d, 6.2831853f) * 57.29578f); } }
}
/* player p's camera from the shared one (saved): its pitch; the heading his own (PD3) or the shared one; centred on him */
static void split_cam_player(uint32_t cm, int p)
{
    const float *sv = (const float *)split_saved;   /* +0x40 look (sv[0..2]), +0x50 eye (sv[4..6]) */
    uint32_t a = vs_actor(p);
    float look[3], eye[3], dx, dy, dz, hd, pitch, cp, sp, want, f; int j;
    if (a < 0x10000u) return;
    dx = sv[4] - sv[0]; dy = sv[5] - sv[1]; dz = sv[6] - sv[2];
    hd = dx * dx + dy * dy > 0.01f ? atan2f(dy, dx) : -1.5707963f;   /* eye side of the look-at */
    if (split_cam_mode > 0 && p < VS_MAXP && split_hd_ok[p]) hd = split_hd[p] + 3.1415927f;
    pitch = atan2f(dz, hypotf(dx, dy)); pitch = fmaxf(0.30f, fminf(0.85f, pitch));
    cp = cosf(pitch); sp = sinf(pitch);
    look[0] = MEMF(a + 0xF0); look[1] = MEMF(a + 0xF4); look[2] = MEMF(a + 0xF8) + (vs_cpu_big(vs_skin_abs(p)) ? 6.0f : 2.5f);
    if (split_cam_mode == 1 && p < VS_MAXP) { look[0] += split_foe_off[p][0]; look[1] += split_foe_off[p][1]; }
    want = split_dist;
    f = vs_ray(look[0], look[1], look[2], look[0] + cosf(hd) * cp * (want + 2.0f), look[1] + sinf(hd) * cp * (want + 2.0f), look[2] + sp * (want + 2.0f));
    want = fmaxf(f * (want + 2.0f) - 2.0f, 6.0f);
    if (split_len[p] <= 0.0f || want < split_len[p]) split_len[p] = want; else split_len[p] += (want - split_len[p]) * 0.05f;   /* in at once, out slowly */
    for (j = 0; j < 3; j++) eye[j] = look[j];
    eye[0] += cosf(hd) * cp * split_len[p]; eye[1] += sinf(hd) * cp * split_len[p]; eye[2] += sp * split_len[p];
    vs_b2_bound_eye(eye, look);
    for (j = 0; j < 3; j++) {
        MEMF(cm + 0x40u + 4u * (uint32_t)j) = MEMF(cm + 0x64u + 4u * (uint32_t)j) = look[j];
        MEMF(cm + 0x50u + 4u * (uint32_t)j) = MEMF(cm + 0x74u + 4u * (uint32_t)j) = eye[j];
    }
    MEMF(cm + 0x60) = MEMF(cm + 0x84) = hd + 1.5707963f;   /* (the way the eye looks, less a quarter turn) */
}
/* back to one view: the whole frame, the shared camera */
static void split_end(void)
{
    uint32_t cm = MEM32(0x43B164u);
    split_pb_rect(0, 0, 0, 0);
    if (cm >= 0x10000u) { split_cam_restore(cm); split_view_rebuild(); }
    split_pending = 0;
    a9dr_view = -1;   /* (A9DR) split frame fully wrapped up (its last view's deferred objects pass included): back to the shared bucket */
}
/* (tests, TT_SPLIT_DBG&16) the frame pushbuffer's begin, end and run, with the write pointer */
extern void sub_0011AFC0_gen(void);
extern void sub_0011B030_gen(void);
extern void sub_0011AD50_gen(void);
static int split_pblog_n;
static void split_pblog(const char *what, uint32_t ra, uint32_t arg)
{
    uint32_t dv = MEM32(0x00124180u);
    if ((split_dbg & 16) && split_frames && split_pblog_n++ < 60)
        tt_dbg("[SPLIT] pb %s from %08X arg %08X: write %08X end %08X\n", what, ra, arg, dv >= 0x10000u ? MEM32(dv) : 0, dv >= 0x10000u ? MEM32(dv + 4) : 0);
}
void sub_0011AFC0(void) { split_pblog("begin", MEM32(esp), MEM32(esp + 4)); sub_0011AFC0_gen(); split_pblog("begun", 0, 0); }
void sub_0011B030(void) { split_pblog("end", MEM32(esp), MEM32(esp + 4)); sub_0011B030_gen(); }
void sub_0011AD50(void) { split_pblog("run", MEM32(esp), MEM32(esp + 4)); sub_0011AD50_gen(); }
/* 0x522E0 step by step, as the lifted code does it, for the views before the last one: without its 0x4B570 (skip4b), a pass
 * made once a frame (a 256x256 target and the scissors) that, run twice, sends the write pointer back to where it was
 * at the frame's start (+0x3E8) and the views recorded so far are lost. TT_SPLIT_DBG&32 logs where the pointer goes back. */
extern void sub_00051E10(void); extern void sub_000515A0(void); extern void sub_000491C0(void); extern void sub_000506B0(void);
extern void sub_00050B40(void); extern void sub_00050FC0(void); extern void sub_000517F0(void); extern void sub_00051130(void);
extern void sub_00051340(void); extern void sub_0004B570(void); extern void sub_00051B20(void);
static void split_522(int skip4b)
{
    static const char *nm[] = { "51E10", "515A0", "491C0", "506B0", "50B40", "50FC0", "517F0a", "51130", "51340", "517F0b", "4B570", "51B20" };
    static int shown;
    uint32_t a = MEM32(esp + 4), sp = esp, dv = MEM32(0x00124180u), p0 = MEM32(dv), p1; int i;
    for (i = 0; i < 12; i++) {
        if (i == 10 && skip4b) continue;
        esp = sp - 16;   /* (room below the caller's frame, as the lifted function's own pushes) */
        switch (i) {
        case 1: case 5: case 7: case 8: PUSH32(esp, a); break;
        case 3: case 4: PUSH32(esp, 0); PUSH32(esp, a); break;
        case 6: PUSH32(esp, 0); PUSH32(esp, 0x19B9BCu); PUSH32(esp, a); break;
        case 9: PUSH32(esp, 1); PUSH32(esp, 0x19BA4Cu); PUSH32(esp, a); break;
        default: break;
        }
        PUSH32(esp, 0x000522EAu);
        switch (i) {
        case 0: sub_00051E10(); break;  case 1: sub_000515A0(); break; case 2: sub_000491C0(); break;
        case 3: sub_000506B0(); break;  case 4: sub_00050B40(); break; case 5: sub_00050FC0(); break;
        case 6: sub_000517F0(); break;  case 7: sub_00051130(); break; case 8: sub_00051340(); break;
        case 9: sub_000517F0(); break;  case 10: sub_0004B570(); break; default: sub_00051B20(); break;
        }
        p1 = MEM32(MEM32(0x00124180u));
        if ((split_dbg & 32) && (p1 < p0 || p1 - p0 > 0x100000u) && shown++ < 40)
            tt_dbg("[SPLIT] 522E0 step %s (from %08X): write %08X -> %08X\n", nm[i], MEM32(sp), p0, p1);
        p0 = p1;
    }
    for (i = 0; i < 0x12; i++) { MEM32(0x4104F8u + 4u * (uint32_t)i) = MEM32(0x410540u + 4u * (uint32_t)i); MEM32(0x410540u + 4u * (uint32_t)i) = 0; }
    esp = sp + 4;   /* (ret) */
    (void)dv;
}
/* F1310's 0x522E0 (after the last view's objects): the frame whole again */
void sub_000522E0(void)
{
    uint32_t ra = MEM32(esp);
    split_pblog("objects", ra, split_pending);
    if (ra == 0x000F136Eu && split_frames_in) split_522(!(split_dbg & 64)); else   /* (a view before the last one) */
    sub_000522E0_gen();
    split_pblog("objects done", ra, split_pending);
    if (split_pending && ra == 0x000F137Eu) { uint32_t r0 = eax, r1 = ecx, r2 = edx; split_end(); eax = r0; ecx = r1; edx = r2; }
}
/* ---- PD2 (The128ReBits): each player's HUD in his own view, black bars between the views ----
 * The runtime moves every 2D piece whose centre falls in one of the boxes below into its player's view, shrunk by
 * TT_SPLIT_HUDSCALE (0.6) and kept to the view's corner it had on the whole screen (nv2a_pb_exec.c xbox_hud_split;
 * also the E3 HUD's overlay pieces). The boxes, in the 640x480 frame (observed in the PD1 shots): player 1's sword and
 * name top left (y < 108), player 2's top right; players 3 and 4's swords the row under them (y 108-170, the edge
 * boxes of vs4_swords_pre), moved up by 70 to their view's top; players 1 and 2's gauge, orb and arrows bottom left and
 * bottom right. Pieces across the middle (round notices, the knockout feed, the score) stay where they are. Set every
 * frame drawn in views (the runtime drops them 250 ms after the last); the HUD boxes only while the match's HUD shows
 * (vs10_hud_ok: not in the results, not paused). TT_SPLIT_OLD2=1: as PD1 (the HUD whole, no bars). */
extern volatile float xbox_hud_split[8][8];
extern volatile float xbox_split_bars[4][5];
extern volatile unsigned xbox_hud_split_t;
static void split_hud_box(int i, float x0, float x1, float y0, float y1, float a, float bx, float by)
{
    xbox_hud_split[i][0] = x0; xbox_hud_split[i][1] = x1; xbox_hud_split[i][2] = y0; xbox_hud_split[i][3] = y1;
    xbox_hud_split[i][4] = a; xbox_hud_split[i][5] = bx; xbox_hud_split[i][6] = by; xbox_hud_split[i][7] = 1.0f;
}
static void split_bar(int i, float x0, float x1, float y0, float y1)
{
    xbox_split_bars[i][0] = x0; xbox_split_bars[i][1] = x1; xbox_split_bars[i][2] = y0; xbox_split_bars[i][3] = y1; xbox_split_bars[i][4] = 1.0f;
}
static void split_hud_publish(int n)
{
    extern __declspec(dllimport) tt_dword __stdcall GetTickCount(void);
    static int old = -1; static float a = 0.0f; int i, p, k = 0; uint32_t r[4];
    if (old < 0) { const char *s = getenv("TT_SPLIT_OLD2"), *h = getenv("TT_SPLIT_HUDSCALE");
        old = s && atoi(s) == 1; a = h ? (float)atof(h) : 0.6f; if (a < 0.3f || a > 1.0f) a = 0.6f;
        tt_dbg("[SPLIT] PD2: %s, HUD scale %.2f\n", old ? "off (TT_SPLIT_OLD2)" : "each player's HUD in his view, bars between the views", a); }
    if (old) return;
    for (i = 0; i < 8; i++) xbox_hud_split[i][7] = 0.0f;
    for (i = 0; i < 4; i++) xbox_split_bars[i][4] = 0.0f;
    /* a player without a view of his own (more fighters than views: CPU ones) has his sword in another view: with 3 views
     * player 4's in the fourth quarter (the shared camera's), up to its top; with 2 players 3 and 4's under players 1
     * and 2's swords, in their views */
    if (vs10_hud_ok())
        for (p = 0; p < vs_nslots() && p < 4; p++) {
            float vx, vy, vw, vh, left, top; int vi = p < n ? p : n == 3 ? 3 : p - 2, up = p < n || n == 3;
            split_rect(n, vi, r); vx = (float)r[0]; vy = (float)r[1]; vw = (float)r[2]; vh = (float)r[3];
            left = vx; top = vy;
            if (p == 0 || p == 1) {   /* sword and name (top), gauge, orb and arrows (bottom), to the view's same side */
                float bx = p == 0 ? left : vx + vw - 640.0f * a;
                split_hud_box(k++, p == 0 ? 0.0f : 340.0f, p == 0 ? 300.0f : 640.0f, 0.0f, 108.0f, a, bx, top);
                split_hud_box(k++, p == 0 ? 0.0f : 380.0f, p == 0 ? 260.0f : 640.0f, 280.0f, 480.0f, a, bx, vy + vh - 480.0f * a);
            } else {   /* players 3 and 4: their sword's row, up to the view's top (or kept under the other's sword) */
                float bx = p == 2 ? left : vx + vw - 640.0f * a;
                split_hud_box(k++, p == 2 ? 0.0f : 340.0f, p == 2 ? 300.0f : 640.0f, 108.0f, 170.0f, a, bx, up ? top - 70.0f * a : top);
            }
        }
    if (n == 2 && split_layout == 1) split_bar(0, 0.0f, 640.0f, 239.0f, 241.0f);
    else { split_bar(0, 319.0f, 321.0f, 0.0f, 480.0f); if (n > 2) split_bar(1, 0.0f, 640.0f, 239.0f, 241.0f); }
    xbox_hud_split_t = (unsigned)GetTickCount() | 1u;
    { static int said; if (!said++) tt_dbg("[SPLIT] PD2 boxes: %d for %d players%s\n", k, n, vs10_hud_ok() ? "" : " (HUD not shown now)"); }
}
/* ---- PD3: the pieces placed from the world (the damage numbers, Survival's mark) once per view ----
 * Each view's eye and look-at are kept as it is drawn; the HUD (tt_coop_hud_pre) draws those pieces once per view,
 * with that view's rectangle in the pushbuffer (the runtime fits the whole 640x480 frame into it) and coop_project
 * through that view's camera (tt_split_project; the projection's scales of the views' shape). TT_SPLIT_MARKS=0: once,
 * by the shared camera, as before. */
static float split_veye[4][3], split_vlook[4][3], split_vsx, split_vsy;
static uint32_t split_vr[4][4], split_v_t; static int split_vn;
int tt_split_mark_v = -1;
int tt_split_marks_views(void)
{
    static int on = -1;
    if (on < 0) { const char *s = getenv("TT_SPLIT_MARKS"); on = !(s && atoi(s) == 0); }
    if (!on || split_vn < 2 || coop_now() - split_v_t > 250u || split_vsx <= 0.0f || split_vsy <= 0.0f || !split_players()) return 0;
    return split_vn;
}
void tt_split_mark_begin(int v) { tt_split_mark_v = v; split_pb_rect(split_vr[v][0], split_vr[v][1], split_vr[v][2], split_vr[v][3]); }
void tt_split_mark_end(void) { tt_split_mark_v = -1; split_pb_rect(0, 0, 0, 0); }
/* coop_project_old's way, through view tt_split_mark_v's camera */
int tt_split_project(float wx, float wy, float wz, float *fx, float *fy, float *dist)
{
    int v = tt_split_mark_v, i; float e[3], f[3], r[3], u[3], d[3], nn, x, y, z;
    if (v < 0 || v >= 4) return 0;
    for (i = 0; i < 3; i++) { e[i] = split_veye[v][i]; f[i] = split_vlook[v][i] - e[i]; }
    nn = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); if (nn < 1e-4f) return 0;
    for (i = 0; i < 3; i++) f[i] /= nn;
    r[0] = f[1]; r[1] = -f[0]; r[2] = 0.0f; nn = hypotf(r[0], r[1]); if (nn < 1e-4f) return 0; r[0] /= nn; r[1] /= nn;
    u[0] = r[1] * f[2] - r[2] * f[1]; u[1] = r[2] * f[0] - r[0] * f[2]; u[2] = r[0] * f[1] - r[1] * f[0];
    d[0] = wx - e[0]; d[1] = wy - e[1]; d[2] = wz - e[2];
    x = d[0] * r[0] + d[1] * r[1] + d[2] * r[2]; y = d[0] * u[0] + d[1] * u[1] + d[2] * u[2]; z = d[0] * f[0] + d[1] * f[1] + d[2] * f[2];
    if (z < 0.5f) return 0;
    *fx = (x * split_vsx / z + 1.0f) * 320.0f; *fy = (1.0f - y * split_vsy / z) * 240.0f;
    if (dist) *dist = z;
    { static uint32_t tl; if ((split_dbg & 128) && coop_now() - tl > 1000u) { tl = coop_now(); tt_dbg("[SPLIT] mark in view %d at %.0f %.0f (%.1f away)\n", v, *fx, *fy, z); } }
    return 1;
}
/* the frame drawn as n players' views (in place of one F1240 call from F1310; ret 4 done by the caller below) */
static void split_frame(int n, uint32_t sp, uint32_t ra, uint32_t arg, uint32_t th)
{
    uint32_t cm = MEM32(0x43B164u), r[4]; int v, nv = n == 3 ? 4 : n;
    if (!(split_dbg & 8)) split_persp(n == 2 ? (split_layout == 1 ? 2.0f : 0.5f) : 1.0f);
    split_cam_save(cm);
    {   /* (PD3) the headings a step on, from the shared camera's */
        const float *sv = (const float *)split_saved; float fx = sv[0] - sv[4], fy = sv[1] - sv[5];
        split_heading_step(n, fx * fx + fy * fy > 0.01f ? atan2f(fy, fx) : 1.5707963f);
    }
    for (v = 0; v < nv; v++) {
        a9dr_view = v;   /* (A9DR) this view's world/objects pass, for sub_00052090/sub_00052230/sub_00051B20's per-view counters */
        if (v < n && !(split_dbg & 4)) split_cam_player(cm, v); else split_cam_restore(cm);
        if (!(split_dbg & 8)) split_persp_near(n == 2 ? (split_layout == 1 ? 2.0f : 0.5f) : 1.0f, v < n && !(split_dbg & 4) ? split_near_for(v) : 0.0f);   /* (PD4) */
        split_view_rebuild();
        split_rect(n, v, r); split_pb_rect(r[0], r[1], r[2], r[3]);
        { int j; for (j = 0; j < 3; j++) { split_veye[v][j] = MEMF(cm + 0x50u + 4u * (uint32_t)j); split_vlook[v][j] = MEMF(cm + 0x40u + 4u * (uint32_t)j); }
          for (j = 0; j < 4; j++) split_vr[v][j] = r[j]; }
        esp = sp; MEM32(sp) = ra; MEM32(sp + 4) = arg; ecx = th;
        { uint32_t dv = MEM32(0x00124180u), p0 = dv >= 0x10000u ? MEM32(dv) : 0; static int k;
          { static int kk; uint32_t d0 = MEM32(0x00124180u); if ((split_dbg & 128) && kk < 16 && d0 >= 0x10000u) { kk++; tt_dbg("[SPLIT] view %d before world: device projection %.3f %.3f | z %.4f %.4f %.4f %.4f\n", v,
              MEMF(d0 + 0x850), MEMF(d0 + 0x850 + 20), MEMF(d0 + 0x850 + 40), MEMF(d0 + 0x850 + 44), MEMF(d0 + 0x850 + 56), MEMF(d0 + 0x850 + 60)); } }
          sub_000F1240_gen();
          { static int kk; uint32_t d0 = MEM32(0x00124180u); if ((split_dbg & 128) && kk < 16 && d0 >= 0x10000u) { kk++; tt_dbg("[SPLIT] view %d after world: device projection %.3f %.3f | z %.4f %.4f %.4f %.4f\n", v,
              MEMF(d0 + 0x850), MEMF(d0 + 0x850 + 20), MEMF(d0 + 0x850 + 40), MEMF(d0 + 0x850 + 44), MEMF(d0 + 0x850 + 56), MEMF(d0 + 0x850 + 60)); } }
          if ((split_dbg & 16) && k++ < 24) tt_dbg("[SPLIT] view %d: world written %08X..%08X\n", v, p0, dv >= 0x10000u ? MEM32(dv) : 0); }
        if (v < nv - 1 &&!(split_dbg & 2)) {   /* this view's objects (the last view's: F1310's own calls) */
            esp = sp; PUSH32(esp, th + 0x2090u); PUSH32(esp, 0x000F136Eu); sub_0008DAC0();
            esp = sp; PUSH32(esp, th + 0x2090u); PUSH32(esp, 0x000F136Eu); split_frames_in = 1; sub_000522E0(); split_frames_in = 0;
            esp = sp;
        }
    }
    split_pending = 1;
    { uint32_t dev = MEM32(0x00124180u); if (dev >= 0x10000u) { split_vsx = MEMF(dev + 0x850); split_vsy = MEMF(dev + 0x850 + 20); } }
    split_vn = nv; split_v_t = coop_now() | 1u;
    split_hud_publish(n);
    if ((split_frames++ % 600) == 0) tt_dbg("[SPLIT] frame %d: %d views (%d players), first view eye %.1f %.1f %.1f\n", split_frames, nv, n,
                                            MEMF(cm + 0x50), MEMF(cm + 0x54), MEMF(cm + 0x58));
}

void sub_000F1240(void)
{
    static int np = -1; static long long fq, acc_all, acc_one; static unsigned calls, extra; static uint32_t tl;
    extern __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long *);
    extern __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long *);
    uint32_t sp = esp, ra, arg, th, scr; long long t0, t1, t2; int k, n;
    if (np < 0) { const char *s = getenv("TT_SPLIT_PROBE"); np = s ? atoi(s) : 0; if (np > 4) np = 4; QueryPerformanceFrequency(&fq); }
    if (split_req() >= 2) {   /* (PD1) */
        if (split_pending) split_end();   /* (a frame that never reached its 0x522E0) */
        if (MEM32(sp) == 0x000F135Fu) {
            int n = split_players();
            if (n) { split_frame(n, sp, MEM32(sp), MEM32(sp + 4), ecx); esp = sp + 8; return; }
            if (tt_split_aspect != 1.0f) split_persp(1.0f);
        }
    }
    if (np <= 0) { sub_000F1240_gen(); return; }
    ra = MEM32(sp); arg = MEM32(sp + 4); th = ecx; scr = MEM32(0x4AD050u);
    n = (np >= 2 && (scr == 6 || scr == 8) && !tt_in_scene()) ? np : 1;
    QueryPerformanceCounter(&t0); t1 = t0;
    for (k = 0; k < n; k++) {
        esp = sp; MEM32(sp) = ra; MEM32(sp + 4) = arg; ecx = th;
        sub_000F1240_gen();
        if (k == 0) QueryPerformanceCounter(&t1);
    }
    QueryPerformanceCounter(&t2);
    esp = sp + 8;   /* (the callee's ret 4: return address + its one argument) */
    calls++; extra += (unsigned)(n - 1); acc_all += t2 - t0; acc_one += t1 - t0;
    if (coop_now() - tl >= 2000u) {
        if (calls) tt_dbg("[SPLIT] passes %d screen %u: %u calls, %.2f extra/call, world draw %.3f ms (all) %.3f ms (one pass)\n",
                          np, scr, calls, (double)extra / calls, 1000.0 * acc_all / fq / calls, 1000.0 * acc_one / fq / calls);
        tl = coop_now(); calls = extra = 0; acc_all = acc_one = 0;
    }
}

/* (PD0 fix, The128ReBits) The game records each frame into a D3D pushbuffer and keeps two, made back to back by
 * CreatePushBuffer (0x11AF30) with 3 MB each (0xE0890). Four views of the world pass 3 MB in the busier arenas, and
 * the recording runs over into the other one: the GPU then follows garbage. TT_SPLIT_PBMB=N makes those two N MB.
 * Only a request of exactly 3 MB is changed; off = untouched. */
/* (U203) 2.0.3 wraps CreatePushBuffer itself (8 MB above the window): this only changes the asked size when TT_SPLIT_PBMB is set, then the 2.0.3 path stays out */
static void split_pb_arg(void)
{
    static int mb = -1;
    if (mb < 0) { const char *s = getenv("TT_SPLIT_PBMB"); mb = s ? atoi(s) : 0; if (mb > 16) mb = 16; }
    if (mb > 3 && MEM32(esp + 4) == 0x300000u) {
        MEM32(esp + 4) = (uint32_t)mb << 20;
        tt_dbg("[SPLIT] frame pushbuffer: %d MB instead of 3\n", mb);
    }
}

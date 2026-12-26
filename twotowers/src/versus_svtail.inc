/* (SVTAIL1, RESTO 2026-12-17) Survival: the wave that never ends and the boss nobody sees.
 *
 * A human playtest (prueba_g8 log, Helm's Deep, three runs) stuck every time at wave 3 (CAPTAINS):
 * 11 of 11 kills, the wave waiting for its boss, and about four orcs left that walked away
 * (75 -> 153 u) and never came back.  In sv26 mode (Helm, Westfold, Fangorn, Amon Hen...) the boss
 * was picked in silence (sv_mech3_announcements is skipped by the sv26 path), nothing ordered him to
 * chase (that was sv42's job, off unless TT_VS_SV41PLAY), sv_pull25 leaves the boss and anyone past
 * 40 u alone, and the "boss missing 10 s" fallback is not for sv26.  So:
 *   1. the boss is announced on every map, with a name of his own (one per boss of the run);
 *   2. every 5 s (3 s under half health) the boss is sent after the nearest hero;
 *   3. a boss more than 40 u from every hero for 8 s, out of sight, is set down at a reachable hidden
 *      spot by the hero (sv26_spot26), then sent after him;
 *   4. the same for the wave's tail: an orc more than 40 u off for 10 s, no kill in 12 s, is brought
 *      back unseen (one a second);
 *   5. last resort: kills done and the boss still alive 150 s later (or missing 20 s) -> the wave clears.
 * BOSSBAR: his name and health bar at the top of the screen while he stands (and an edge mark over him).
 * TT_VS_OLDSVTAIL1=1: all of it off.  TT_VS_OLDBOSSBAR=1: no bar.  Log tag [SVTAIL1]. */
static int sv26_spot26(float *p, int who);
static void sv_put(uint32_t e, const float *p);
static void cq_hud_bar(uint32_t el, int x, int y, int w, int h, uint32_t color);
static void cq_hud_text(uint32_t el, uint32_t tmpl, int x, int y, int w, int h, uint32_t color, const char *text);
static int sv10e_on(void);
static int svbo2_on(void); static void svbo2_near_set(int v); static void svbo2_boss(uint32_t e, uint32_t now, float d, int who);   /* (SVBO2) versus_sv_bo2.inc */
static void svbo2_pm_join(uint32_t e, uint32_t h);
/* (SVPMJ) a brought orc / the boss takes the hero's pathmap when his spot lies on it: else he walks back into his own (L6 coop
 * Amon Hen: the captain on pathmap 2, the heroes on 9/10, brought by them 26 times in 3 min, each time back to 90 -65, the wave
 * 404 s long). TT_VS_OLDSVPMJ=1: off */
static int svpmj_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVPMJ"); return v; }
static int sv_tail_on(void) { return !getenv("TT_VS_OLDSVTAIL1") && !sv_old24(); }
static int sv_tail_bar_on(void) { return sv_tail_on() && !getenv("TT_VS_OLDBOSSBAR"); }
static uint32_t sv_tail_order_t, sv_tail_far_t, sv_tail_done_t, sv_tail_kill_t, sv_tail_move_t, sv_tail_boss_seen;
static int sv_tail_wave = -100, sv_tail_kills = -1, sv_tail_moves;
static uint32_t sv_tail_far_e[SV_MAXF], sv_tail_far_since[SV_MAXF];
/* (SVTAILPARK, jefes33) jefes32's log: the same archer (81E2BAA0) could not be brought, wave after wave (no site): 6 failed tries
 * for one orc in a wave (about 9 s) and sv26_tick parks him (the ledger brings him back at a good site). TT_VS_OLDSVTAILPARK=1: off */
static uint32_t svtp_e, svtp_park_e; static int svtp_n, svtp_wave;
/* (SVTAILPARK2) one counter for all: a failed bring does not break the loop, so with two orcs no site could take
 * the next one reset it (A, B, A, B: never 6) and neither was parked; and a parked mark left on a dead orc parked the copy that
 * reused him waves later. Now a counter for each orc and up to 8 marks, each good only in its own wave. TT_VS_OLDSVTAILPARK2=1: as jefes33 */
static uint32_t svtp2_e[SV_MAXF], svtp2_park[8]; static int svtp2_n[SV_MAXF], svtp2_w[SV_MAXF], svtp2_pw[8];
static int svtp2_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVTAILPARK2"); tt_dbg("[SVTAILPARK2] %s\n", v ? "on" : "off (TT_VS_OLDSVTAILPARK2)"); } return v; }
static int svtp2_take(uint32_t e)   /* parks him now? (the mark goes either way) */
{
    int k;
    for (k = 0; k < 8; ++k) if (svtp2_park[k] == e) { svtp2_park[k] = 0; return svtp2_pw[k] == sv_wave; }
    return 0;
}
static int svtp2_try(int i, uint32_t e)   /* one more failed try for sv_f[i]; 1 = the sixth this wave: marked */
{
    int k, at = 0;
    if (i < 0 || i >= SV_MAXF) return 0;
    if (svtp2_e[i] != e || svtp2_w[i] != sv_wave) { svtp2_e[i] = e; svtp2_w[i] = sv_wave; svtp2_n[i] = 0; }
    if (++svtp2_n[i] < 6) return 0;
    svtp2_n[i] = 0;
    for (k = 0; k < 8; ++k) { if (svtp2_park[k] == e) { at = k; break; } if (!svtp2_park[k] || svtp2_pw[k] != sv_wave) at = k; }
    svtp2_park[at] = e; svtp2_pw[at] = sv_wave;
    return 1;
}

static const char *sv_tail_boss_name(void)
{
    static const char *const good_en[5] = { "URUK CAPTAIN", "BLACK CLAW", "IRON TOOTH", "RED SHADOW", "SHIELD BREAKER" };
    static const char *const good_es[5] = { "CAPITAN URUK", "GARRA NEGRA", "DIENTE DE HIERRO", "SOMBRA ROJA", "ROMPEESCUDOS" };
    static const char *const evil_en[3] = { "ELF LORD", "ROHAN MARSHAL", "CAPTAIN OF GONDOR" };
    static const char *const evil_es[3] = { "SENOR ELFO", "MARISCAL DE ROHAN", "CAPITAN DE GONDOR" };
    int n = sv_wave > 0 ? sv12b_boss_n() : 1; unsigned k = (unsigned)(n > 0 ? n - 1 : 0);
    if (sv50r_boss_name()) return sv50r_boss_name();   /* (SV50R) */
    if (sv_boss_e && svlz_is(sv_boss_e)) return "LURTZ";   /* (SVLURTZ) */
    if (sv_evil()) return tt_mode_text(evil_en[k % 3u], evil_es[k % 3u]);
    return tt_mode_text(good_en[k % 5u], good_es[k % 5u]);
}
/* the nearest hero still up, and how far */
static uint32_t sv_tail_hero(uint32_t e, float *dist, int *who)
{
    uint32_t best = 0; float bd = 1e30f; int w;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d;
        if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); d = dx * dx + dy * dy;
        if (d < bd) { bd = d; best = h; if (who) *who = w; }
    }
    if (dist) *dist = best ? sqrtf(bd) : 1e9f;
    return best;
}
static int sv_tail_chase(uint32_t e, uint32_t target)
{
    uint32_t c = MEM32(e + 0x494u);
    if (!target || MEM8(e + 0x466u) || !coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || svpmx_hold(e)) return 0;   /* (SVPMX) */
    ia1_chase(c, e, target, 1, 1u); tt_gcall(0x00053F20u, c, 1, &target);   /* (as sv42: alert + chase) */
    return 1;
}
static void sv_badput_mark(uint32_t e);   /* (SVBADPUT) versus_survival.inc, after the ledger */
static uint32_t now_ms_svtail(void) { return coop_now(); }
static float sv_badput_p[3]; static uint32_t sv_badput_e;
static float sv_badput_from[3]; static uint32_t sv_badput_t;
static void sv_badput_last(uint32_t e, const float *p, const float *from) { sv_badput_e = e; sv_badput_t = coop_now() | 1u; memcpy(sv_badput_p, p, sizeof sv_badput_p); memcpy(sv_badput_from, from, sizeof sv_badput_from); }
/* (SVNEARBRING, 2026-12-21) jefes34's log: of 32 "passive orc" brings, 17 left the orc FARTHER from his hero
 * than before (20 -> 94 u, 25 -> 77, 26 -> 69): SVBRINGFAR turns svbo2_near off inside every bring, so sv26_spot26 picks the
 * horde's spots 42-101 u off even for an orc already 20 u away ("se quedan quietos ... tardan en venir"). Now a bring never
 * leaves him farther: a site past 34 u that is not 6 u nearer gives way to a hidden one 16-34 u from his hero (behind him
 * first), on walkable ground at the hero's height (3 u), on the hero's pathmap, and nearer than the orc stands now; no such
 * spot and the site no nearer -> no bring. TT_VS_OLDSVNEARBRING=1: as before. Log [SVNEARBRING] */
static int svnb_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVNEARBRING"); if (v) tt_dbg("[SVNEARBRING] on: a bring never leaves the orc farther from his hero\n"); } return v; }
static unsigned svnb_near, svnb_kept, svnb_refused;
/* (SVSPREAD, J36 2026-12-21) svnb_spot takes the first good cell of a fixed ring order, so orcs brought in the same breath
 * all land on one point: j36_sv_le_ah wave 3, 6 orcs and Lurtz set down at 77 -107 within 2 s, a stack that walks in as
 * one and blocks itself. A spot is now kept 4 s and the next pick stands 4 u off it (the stack only if no other cell).
 * TT_VS_OLDSVSPREAD=1: as before. Log [SVSPREAD] */
static float svsp_p[8][2]; static uint32_t svsp_t[8]; static int svsp_k; static unsigned svsp_n;
static int svsp_taken(const float *q)
{
    uint32_t nw; int k;
    if (getenv("TT_VS_OLDSVSPREAD")) return 0;
    nw = coop_now();
    for (k = 0; k < 8; k++) if (svsp_t[k] && nw - svsp_t[k] < 4000u
        && (q[0] - svsp_p[k][0]) * (q[0] - svsp_p[k][0]) + (q[1] - svsp_p[k][1]) * (q[1] - svsp_p[k][1]) < 16.0f) return 1;
    return 0;
}
static void svsp_note(const float *q) { svsp_p[svsp_k][0] = q[0]; svsp_p[svsp_k][1] = q[1]; svsp_t[svsp_k] = coop_now() | 1u; svsp_k = (svsp_k + 1) & 7; }
static int svnb_spot(float *out, int who, float before)
{
    float spare[3]; int have = 0;
    static const float ang[8] = { 3.1416f, 2.6f, -2.6f, 2.0f, -2.0f, 1.4f, -1.4f, 0.0f }; static const float rad[4] = { 22.0f, 28.0f, 16.0f, 34.0f };
    uint32_t h = sv_hero(who), pm; float hx, hy, hz, yaw; int a, r;
    if (h < 0x10000u || h >= 0x88000000u || coop_down[who ? 1 : 0]) return 0;
    hx = MEMF(h + 0xF0); hy = MEMF(h + 0xF4); hz = MEMF(h + 0xF8); pm = MEM32(h + 0x2ECu);
    { float fx = MEMF(h + 0x70), fy = MEMF(h + 0x74); yaw = (fx * fx + fy * fy > 1e-6f) ? atan2f(fx, fy) : 0.0f; }
    for (r = 0; r < 4; r++) { if (rad[r] > before - 4.0f) continue;
        for (a = 0; a < 8; a++) { float q[3], f, top = hz + 6.0f, bot = hz - 6.0f;
            q[0] = hx + rad[r] * sinf(yaw + ang[a]); q[1] = hy + rad[r] * cosf(yaw + ang[a]);
            if (vs_union_walk(q[0], q[1]) != 1) continue;
            if (pm < 256u && !sv_pm_walk25(pm, q[0], q[1])) continue;
            f = vs_ray(q[0], q[1], top, q[0], q[1], bot);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            q[2] = top + (bot - top) * f + 0.05f;
            if (fabsf(q[2] - hz) > 3.0f || sv26_seen(q) || sv_onscreen25(q) || !rsok(0, "near site", q)) continue;   /* (RESPAWNOK) */
            if (svsp_taken(q)) { if (!have) { memcpy(spare, q, sizeof spare); have = 1; } continue; }   /* (SVSPREAD) */
            out[0] = q[0]; out[1] = q[1]; out[2] = q[2]; if (!getenv("TT_VS_OLDSVSPREAD")) svsp_note(q); return 1; } }
    if (have) {   /* (SVSPREAD) every good cell just taken: share one, as before */
        if (++svsp_n <= 40u || svsp_n % 50u == 0) tt_dbg("[SVSPREAD] wave %d: every hidden cell by the hero taken in the last 4 s: shared %.0f %.0f (n %u)\n", sv_wave, spare[0], spare[1], svsp_n);
        memcpy(out, spare, sizeof spare); svsp_note(spare); return 1; }
    return 0;
}
/* (SVNEARBRING2, 2026-12-21) jefes35's bots (Gimli, Amon Hen): SVNEARBRING refused an orc on another pathmap
 * than his hero's: Uruk01 set down on the ledge at 55 -78 (pathmap 12, the hero on 9) stood 16-22 u off, so only the 16 u
 * ring was "nearer", hidden spots there were none, and 7 brings were refused in a row; he stood stuck on the ledge 36 s (fell
 * under it twice), wave 1 took 60 s. On another pathmap nearer means nothing: he can't come. Now such an orc gets a hidden
 * spot 16-34 u off on the hero's pathmap whatever he stood at, else the horde's site as before SVNEARBRING.
 * TT_VS_OLDSVNEARBRING2=1: as SVNEARBRING. Log [SVNEARBRING2] */
static int svnb2_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVNEARBRING2"); if (v) tt_dbg("[SVNEARBRING2] on: an orc on another pathmap is brought to the hero's, nearer or not\n"); } return v; }
static unsigned svnb2_n;
static int svnb_pick(float *p, int who, const float *q, uint32_t e, const char *what)   /* sv26_spot26, never farther (SVNEARBRING) */
{
    if (svrk_spot(p, who)) return 1;   /* (SVROCK) */
    int ok = sv26_spot26(p, who); uint32_t h = sv_hero(who); float before, after, r[3];
    if (!svnb_on() || h < 0x10000u || h >= 0x88000000u) return ok;
    before = sqrtf((q[0] - MEMF(h + 0xF0)) * (q[0] - MEMF(h + 0xF0)) + (q[1] - MEMF(h + 0xF4)) * (q[1] - MEMF(h + 0xF4)));
    after = ok ? sqrtf((p[0] - MEMF(h + 0xF0)) * (p[0] - MEMF(h + 0xF0)) + (p[1] - MEMF(h + 0xF4)) * (p[1] - MEMF(h + 0xF4))) : 1e9f;
    if (svnb2_on()) {   /* (SVNEARBRING2) an orc on another pathmap than his hero's cannot come: "nearer" means nothing there */
        uint32_t pe = MEM32(e + 0x2ECu), ph = MEM32(h + 0x2ECu);
        if ((pe < 256u && ph < 256u && pe != ph) || strstr(what, "off the hero's map")) {
            if (svnb_spot(r, who, 1e9f)) { ++svnb2_n;
                if (svnb2_n <= 40u || svnb2_n % 50u == 0) tt_dbg("[SVNEARBRING2] wave %d: %s %08X at %.0f u on pathmap %u (hero's %u): a hidden spot on the hero's, %.0f u off (n %u)\n",
                    sv_wave, what, e, before, pe, ph, sqrtf((r[0] - MEMF(h + 0xF0)) * (r[0] - MEMF(h + 0xF0)) + (r[1] - MEMF(h + 0xF4)) * (r[1] - MEMF(h + 0xF4))), svnb2_n);
                memcpy(p, r, sizeof r); return 1; }
            if (ok) { ++svnb_kept; return 1; } } }
    if (ok && (after <= 34.0f || after <= before - 6.0f)) { ++svnb_kept; return 1; }
    if (svnb_spot(r, who, before)) { ++svnb_near;
        if (svnb_near <= 40u || svnb_near % 50u == 0) tt_dbg("[SVNEARBRING] wave %d: %s %08X at %.0f u: the site was %.0f u off, a hidden one by the hero instead (n %u, kept %u, refused %u)\n", sv_wave, what, e, before, after < 1e8f ? after : -1.0f, svnb_near, svnb_kept, svnb_refused);
        memcpy(p, r, sizeof r); return 1; }
    if (ok && after < before) { ++svnb_kept; return 1; }
    ++svnb_refused;
    if (svnb_refused <= 40u || svnb_refused % 50u == 0) tt_dbg("[SVNEARBRING] wave %d: %s %08X at %.0f u: no nearer hidden spot (site %.0f u): not brought (n %u)\n", sv_wave, what, e, before, after < 1e8f ? after : -1.0f, svnb_refused);
    return 0;
}
/* out of sight, set him down at a hidden reachable spot by the hero and send him in */
static int sv_tail_bring(uint32_t e, int who, const char *what)
{
    float p[3], q[3]; uint32_t h = who ? coop_p2 : coop_first_char;
    if (!sv26_on()) return 0;   /* (sv26_spot26: the sv26 maps' spots) */
    q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
    if (!getenv("TT_VS_OLDSVBADPUT")) {   /* (SVBADPUT) a put that never takes: L8 coop Amon Hen, the wave-3 captain brought 27 times,
        * every time back at 95 -66 at once (then sinking under the map); give up on him after 3 */
        static uint32_t be; static int bn;
        if (e != be) { be = e; bn = 0; }
        if (bn >= 3) return 0;
        if (sv_badput_e == e && now_ms_svtail() - sv_badput_t < 20000u) {
            float ax = q[0] - sv_badput_p[0], ay = q[1] - sv_badput_p[1], fx = q[0] - sv_badput_from[0], fy = q[1] - sv_badput_from[1];
            if (ax * ax + ay * ay > 15.0f * 15.0f && fx * fx + fy * fy < 6.0f * 6.0f && ++bn >= 3) {
                tt_dbg("[SVBADPUT] wave %d: %s %08X put 3 times, each time still on his own path at %.0f %.0f %.0f: left alone%s\n", sv_wave, what, e, q[0], q[1], q[2],
                    e == sv_boss_e && sv_boss_required ? ", his health goes to the next captain" : "");
                sv_badput_mark(e);
                if (e == sv_boss_e) sv_boss_required = 0;
                return 0;
            }
        }
    }
    if (!getenv("TT_VS_OLDSVBRINGCAP") && e != sv_boss_e) {
        /* (SVBRINGCAP, jf4s) the user's run: 373 brings in 8 waves, the same orcs put by the hero again and again (and back on
         * their own map at once); one orc: once in 15 s and 3 times a wave at most */
        static uint32_t be[16], bt[16]; static int bw[16], bn[16]; static unsigned bk; int j, f = -1; uint32_t nw = now_ms_svtail();
        for (j = 0; j < 16; j++) if (be[j] == e) { f = j; break; }
        if (f >= 0) {
            if (bw[f] != sv_wave) { bw[f] = sv_wave; bn[f] = 0; }
            if (nw - bt[f] < 15000u || bn[f] >= 3) return 0;
        } else { f = (int)(bk++ & 15u); be[f] = e; bw[f] = sv_wave; bn[f] = 0; }
        if (sv26_seen(q)) return 0;
        /* (SVBRINGFAR) and far: the horde's spots 42-101 u off, out of sight, a way to him (not the ring by his face) */
        if (!getenv("TT_VS_OLDSVBRINGFAR")) svbo2_near_set(0);
        if (!svnb_pick(p, who, q, e, what)) return 0;   /* (SVNEARBRING) was sv26_spot26 */
        bt[f] = nw | 1u; bn[f]++;
    } else
    if (sv26_seen(q) || !svnb_pick(p, who, q, e, what)) return 0;   /* (SVNEARBRING) */
    sv_put(e, p);
    if (!getenv("TT_VS_OLDSVBADPUT")) sv_badput_last(e, p, q);
    if (svpmj_on() && h >= 0x10000u) svbo2_pm_join(e, h);   /* (SVPMJ) */
    sv_tail_chase(e, h);
    ++sv_tail_moves;
    tt_dbg("[SVTAIL1] wave %d: %s %08X brought from %.0f %.0f to %.0f %.0f (n %d)\n", sv_wave, what, e, q[0], q[1], p[0], p[1], sv_tail_moves);
    return 1;
}
static void sv_tail_new_wave(uint32_t now)
{
    sv_tail_wave = sv_wave; sv_tail_kills = sv_kills; sv_tail_kill_t = now;
    sv_tail_order_t = sv_tail_far_t = sv_tail_done_t = sv_tail_move_t = 0; sv_tail_boss_seen = 0;
    memset(sv_tail_far_e, 0, sizeof sv_tail_far_e);
}
/* sv_boss_frame, the boss standing (when sv42 is not driving him) */
static void sv_tail_boss(uint32_t now)
{
    uint32_t e = sv_boss_e, h; float d; int who = 0, pct;
    if (!sv_tail_on() || (sv42_boss_on() && getenv("TT_VS_OLDSVBOSSPM")) || !e || !sv_boss_required || !coop_va_ok(e, 0x530u)) return;
    if (sv_tail_wave != sv_wave) sv_tail_new_wave(now);
    if (sv_tail_boss_seen != e) { sv_tail_boss_seen = e; sv_tail_order_t = 0; sv_tail_far_t = 0;
        tt_dbg("[SVTAIL1] wave %d: boss %08X '%s' (%s) health %d\n", sv_wave, e, sv_tail_boss_name(), coop_nm(e), sv_boss_hp); }
    h = sv_tail_hero(e, &d, &who);
    if (!h) return;
    if (sv42_boss_on()) { svbo2_boss(e,now,d,who); return; }
    pct = sv_boss_hp > 0 ? (int)((int64_t)(int32_t)MEM32(e + 0x2FCu) * 100 / sv_boss_hp) : 100;
    if (!sv_tail_order_t || now - sv_tail_order_t >= (pct <= 50 ? 3000u : 5000u)) {
        if (svpmj_on()) svbo2_pm_join(e, h);   /* (SVPMJ) */
        if (sv_tail_chase(e, h)) sv_tail_order_t = now | 1u;
    }
    { int bo2 = svbo2_on();   /* (SVBO2) past 30 u for 6 s (was 40 / 8), to the nearest hidden site; passive: brought too */
      if ((getenv("TT_VS_OLDSVBOSSPM") || !bo2 || MEM32(e+0x2ECu)==MEM32(h+0x2ECu)) && d > (bo2 ? 30.0f : 40.0f)) {
        if (!sv_tail_far_t) sv_tail_far_t = now | 1u;
        else if (now - sv_tail_far_t >= (bo2 ? 6000u : 8000u)) {
            int ok; svbo2_near_set(bo2); ok = sv_tail_bring(e, who, "boss"); svbo2_near_set(0);
            if (ok) sv_tail_far_t = 0; }
      } else sv_tail_far_t = 0;
      if (bo2) svbo2_boss(e, now, d, who); }
}
/* every frame of a wave (sv26 path and the other one): announcements, the far tail, the last resort */
/* (SVBOSSDROP2, J36 2026-12-21) SVBOSSDROP's blow goes by the game's damage call, and that call's hook caps a blow on the boss
 * (svbo2_dmg, 7 % of his health): the blow meant to end him took 172 of 1729 and he stood on. J36 bots, Aragorn + Eomer on Amon
 * Hen: "boss at 1728 given up ... health now 1556" in wave 6 (wave 3 the same, 428 -> 288), then the boss in wave 7, a wave of
 * ordinary orcs, 16-48 u off, passive, not counted, out of every wave's reckoning. Now the cap and his hit count (JF2) are left
 * out for that one call, and a boss still standing after it is logged. TT_VS_OLDSVBOSSDROP2=1: as before. Log [SVBOSSDROP] */
static int svbd_nocap;
static void sv_tail_frame(uint32_t now)
{
    int i;
    if (!sv_tail_on() || !sv_on() || sv_over || vs_state != 0 || sv_wave <= 0) return;
    if (sv_tail_wave != sv_wave) sv_tail_new_wave(now);
    if (sv_kills != sv_tail_kills) { sv_tail_kills = sv_kills; sv_tail_kill_t = now; }
    if (sv26_on()) sv_mech3_announcements(now);   /* (1) the sv26 path skipped it: the boss now says his name */
    /* (4) the tail: no kill in 12 s, someone far off */
    /* (SVTAIL2, jefes25) the jefes23 log, waves 3 and 5: the last orcs stood 90-316 u off for 20-48 s (admitted east on
     * pathmap 4, the hero on 3, he went west): no kill for 7 s (was 12), far for 6 s (was 10); one on another pathmap than
     * his hero (no way to him) past 25 u for 3 s. TT_VS_OLDSVTAIL2=1: as before. Log [SVTAIL2] (first 40) */
    int t2 = !getenv("TT_VS_OLDSVTAIL2");
    if (sv26_on() && now - sv_tail_kill_t >= (t2 ? 7000u : 12000u) && (!sv_tail_move_t || now - sv_tail_move_t >= 1000u)) {
        for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
            uint32_t e = sv_f[i].e; float d; int who = 0;
            if (!sv_standing(e) || e == sv_boss_e || coop_is_lurtz(e)) { sv_tail_far_e[i] = 0; continue; }
            uint32_t th = sv_tail_hero(e, &d, &who); int offpm = 0;
            if (t2 && th && coop_va_ok(th, 0x300u) && MEM32(e + 0x2ECu) != MEM32(th + 0x2ECu)) offpm = 1;
            if (!th || d <= (offpm ? 25.0f : 40.0f)) { sv_tail_far_e[i] = 0; continue; }
            if (sv_tail_far_e[i] != e) { sv_tail_far_e[i] = e; sv_tail_far_since[i] = now; continue; }
            if (now - sv_tail_far_since[i] < (!t2 ? 10000u : offpm ? 3000u : 6000u)) continue;
            if (t2) { static int lg2; if (lg2++ < 40) tt_dbg("[SVTAIL2] wave %d: %08X %.0f u off for %u s (pathmap %u, hero %u), no kill %u s: bring\n",
                sv_wave, e, d, (now - sv_tail_far_since[i]) / 1000u, MEM32(e + 0x2ECu), MEM32(th + 0x2ECu), (now - sv_tail_kill_t) / 1000u); }
            { int ok; svbo2_near_set(svbo2_on()); ok = sv_tail_bring(e, who, "orc"); svbo2_near_set(0);   /* (SVBO2) the nearest hidden site */
              if (ok) { sv_tail_far_e[i] = 0; sv_tail_move_t = now | 1u; break; }
              if (!getenv("TT_VS_OLDSVTAILBACK")) {   /* (SVTAILBACK, 2026-12-21) no site for him: tried again in 1.5 s, not every frame
                  * (jefes31: one archer 41 u off on pathmap 9 asked 40 times in a second) */
                  static unsigned tb; uint32_t need = !t2 ? 10000u : offpm ? 3000u : 6000u;
                  sv_tail_far_since[i] = now - need + 1500u;
                  if (tb++ < 20u) tt_dbg("[SVTAILBACK] wave %d: %08X no site to bring him to, again in 1.5 s (%u)\n", sv_wave, e, tb);
                  if (!getenv("TT_VS_OLDSVTAILPARK") && svtp2_on()) {   /* (SVTAILPARK2) */
                      if (svtp2_try(i, e)) { static unsigned tp2; if (tp2++ < 40u) tt_dbg("[SVTAILPARK2] wave %d: %08X %.0f u off, 6 tries with no site: parked (comes back at a good site)\n", sv_wave, e, d); } }
                  else if (!getenv("TT_VS_OLDSVTAILPARK")) {
                      if (svtp_e != e || svtp_wave != sv_wave) { svtp_e = e; svtp_wave = sv_wave; svtp_n = 0; }
                      if (++svtp_n >= 6) { static unsigned tp; svtp_park_e = e; svtp_e = 0; svtp_n = 0;
                          if (tp++ < 40u) tt_dbg("[SVTAILPARK] wave %d: %08X %.0f u off, 6 tries with no site: parked (comes back at a good site)\n", sv_wave, e, d); } } } }
        }
    }
    /* (5) the last resort */
    if (sv_boss_required && sv_kills >= sv_need) {
        if (!sv_tail_done_t) sv_tail_done_t = now | 1u;
        else if (now - sv_tail_done_t >= (svbo2_on() ? 75000u : 150000u) || (sv26_on() && sv_boss_missing && now - sv_boss_missing_t >= 20000u)) {
            tt_dbg("[SVTAIL1] wave %d: kills %d of %d, boss %08X %s: clear condition dropped\n", sv_wave, sv_kills, sv_need, sv_boss_e,
                sv_boss_missing ? "missing 20 s" : "alive 75/150 s after the last kill");
            if (!sv_boss_missing && sv_boss_e >= 0x10000u && sv_standing(sv_boss_e) && !getenv("TT_VS_OLDSVBOSSDROP")) {
                /* (SVBOSSDROP, J35 2026-12-21) the boss still standing when his wave is given up falls with it, by the game's own
                 * damage call. Left standing he came back in the next waves as an ordinary enemy refilled to full (J35 bots,
                 * Aragorn on Amon Hen: Lurtz at 1 point given up in wave 3, 1646 health in wave 4, 1894 in wave 5, the boss again
                 * in wave 6 with nobody able to hit him; the 2-hero run the same in wave 3). TT_VS_OLDSVBOSSDROP=1: as before.
                 * Log [SVBOSSDROP] */
                uint32_t args[2]; int32_t hb = (int32_t)MEM32(sv_boss_e + 0x2FCu);
                if (hb > 0) { args[0] = (uint32_t)(hb + 1); args[1] = 0; svbd_nocap = !getenv("TT_VS_OLDSVBOSSDROP2"); tt_gcall(0x00084220u, sv_boss_e, 2, args); svbd_nocap = 0; }
                if ((int32_t)MEM32(sv_boss_e + 0x2FCu) > 0) tt_dbg("[SVBOSSDROP] wave %d: boss %08X still standing after it (SVBOSSDROP2 %s)\n", sv_wave, sv_boss_e, getenv("TT_VS_OLDSVBOSSDROP2") ? "off" : "on");
                tt_dbg("[SVBOSSDROP] wave %d: boss %08X at %d given up with his wave: the game's blow of %d, health now %d\n",
                    sv_wave, sv_boss_e, hb, hb + 1, (int32_t)MEM32(sv_boss_e + 0x2FCu));
            }
            sv_boss_required = 0; sv_tail_done_t = 0;
        }
    } else sv_tail_done_t = 0;
}
/* (BOSSBAR) a name and a health bar at the top, centred; y0 from the caller */
static void tt_bossbar_draw(uint32_t tmpl, int y0, const char *name, int32_t hp, int32_t mx, uint32_t fill)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els; char t[80]; int w, pct;
    if (!coop_va_ok(tmpl, 0xDCu) || mx <= 0 || hp <= 0) return;
    if (!els) els = xbox_ContiguousAlloc(4u * 0xDCu, 16u);
    if (!els) return;
    if (hp > mx) hp = mx;
    pct = (int)((int64_t)hp * 100 / mx); if (pct < 1) pct = 1;
    snprintf(t, sizeof t, "%s  %d%%", name, pct);
    cq_hud_bar(els, 166, y0, 308, 40, 0xB0101010u);   /* (ABGR: dark panel) */
    cq_hud_text(els + 0xDCu, tmpl, 170, y0 + 1, 300, 24, 0xFF40C0FFu, t);   /* (gold) */
    cq_hud_bar(els + 2u * 0xDCu, 174, y0 + 26, 292, 10, 0xFF202020u);
    w = (int)((int64_t)hp * 290 / mx); if (w < 2) w = 2;
    cq_hud_bar(els + 3u * 0xDCu, 175, y0 + 27, w, 8, fill);
}
static int svdbg_on(void);   /* (SVMARKLOW) below */
/* SVMARK2. World labels stay on their anchor. The edge uses camera yaw, not
 * cq9z_edge's lower-screen clamp. Both modes use the same ABGR as the bar. */
static int rev4a_hide(int x,int y,int w,int h);
static int cq19u_on(void);
static void sv19_mark(uint32_t tmpl,uint32_t e,int cq,int bar_y)
{
    extern void xbox_PresentMap(float m[5]);
    extern uint32_t xbox_ContiguousAlloc(uint32_t size,uint32_t alignment);
    extern int tt_split_on_now(void);
    static uint32_t els, last, actor;
    static int prev=-1;
    uint32_t now=coop_now(), col, cm;
    float x=MEMF(e+0xF0u),y=MEMF(e+0xF4u),z=MEMF(e+0xF8u);
    float ox=0,oy=0,d2=1e20f,pm[5],hx=0,hy=0,ux=0,uy=0;
    int i,n=0,screen=0,bx,by,w,dir=0;
    char label[32];
    if (tt_split_on_now() || !coop_va_ok(tmpl,0xDCu)) return;
    for (i=0;i<(cq || sv_solo()?1:2);i++) {
        uint32_t h=i?coop_p2:coop_first_char; float dx,dy,d;
        if (!coop_va_ok(h,0x500u) || coop_down[i] || vs_fell[i] || (int32_t)MEM32(h+0x2FCu)<=0) continue;
        dx=x-MEMF(h+0xF0u); dy=y-MEMF(h+0xF4u); d=dx*dx+dy*dy;
        if (!(d>=0 && d<1e10f)) continue;
        ox+=MEMF(h+0xF0u); oy+=MEMF(h+0xF4u); n++; if (d<d2) d2=d;
    }
    if (!n) return;
    ox/=n; oy/=n;
    xbox_PresentMap(pm);
    for (i=0;i<2;i++) {
        float fx,fy;
        if (!coop_project(x,y,z+(i?3.5f:7.5f),&fx,&fy)) continue;
        hx=320.f+(fx-320.f)*(pm[4]>1.f?pm[4]:1.f); hy=240.f+(fy-240.f)/.93f;
        if (hx>=0 && hx<640 && hy>=0 && hy<480) { screen=1; break; }
    }
    if (screen) {
        snprintf(label,sizeof label,"%s",tt_mode_text("BOSS","JEFE")); w=76;
        if (!cq) {
            float nx=hx,ny=hy;
            sv9o_nudge(&nx,&ny);
            if (ny>=34 && ny<480) hy=ny; /* FIN7's corner shift must not detach the label */
        }
        bx=(int)hx-w/2; by=(int)hy-34;
        if (!cq && svh5_behind(bx,by,w)) return;   /* (SVHUD5) his head is behind the panel: his bar says it */
        if (by<0) by=(int)hy+2;
    } else {
        float fx,fy,len,dx=x-ox,dy=y-oy;
        cm=MEM32(0x43B164u); if (!coop_va_ok(cm,0x80u)) return;
        fx=MEMF(cm+0x40u)-MEMF(cm+0x50u); fy=MEMF(cm+0x44u)-MEMF(cm+0x54u);
        ux=dx*fy-dy*fx; uy=-(dx*fx+dy*fy);
        if (getenv("TT_COOP_TAGFLIP")) ux=-ux;
        len=sqrtf(ux*ux+uy*uy); if (!(len>1e-4f && len<1e15f)) return;
        ux/=len; uy/=len;
        hx=320.f+213.f*ux; hy=(cq?257.f:242.f)+(cq?63.f:78.f)*uy;
        w=196; bx=(int)hx-w/2; by=(int)hy-16;
        if (cq && cq19u_on() && by<290) {
            /* Preserve the ellipse where the notice lane is empty. */
            if (by<230) by=uy<-.72f?114:230;
            if (by>=230 && vs_text[0] && (int32_t)(vs_banner_until-now)>0) by=294;
        }
        if (!cq && sv19_hud() && by<sv_fin7_low+68) by=sv_fin7_low+68;
        if (by>304) by=304;
        dir=fabsf(ux)>fabsf(uy)?(ux<0?1:2):(uy<0?3:4);
        snprintf(label,sizeof label,"%s %d M",tt_mode_text("BOSS","JEFE"),(int)(sqrtf(d2)+.5f));
    }
    if (bx<4) bx=4;
    if (bx+w>636) bx=636-w;
    if (cq && !screen && rev4a_hide(bx,by,w,32)) by=300;
    if (svdbg_on() && bx+w>480 && by<(cq?476:332) && by+32>(cq?294:170)) bx=480-w;
    if (actor!=e || prev!=screen+2*cq || now-last>=2000u) {
        actor=e; prev=screen+2*cq; last=now;
        tt_dbg("[SVMARK2] mode %s boss %08X screen %d edge %.0f %.0f distance %.1f\n",
               cq?"CQ":"SV",e,screen,screen?hx:bx+.5f*w,screen?hy:by+16.f,sqrtf(d2));
    }
    if (bx<474 && bx+w>166 && by<bar_y+40 && by+32>bar_y) return;
    if (cq && rev4a_hide(bx,by,w,32)) return;
    if (!els) els=xbox_ContiguousAlloc(10u*0xDCu,16u);
    if (!els) return;
    col=((now/350u)&1u)?0xFF2020E0u:0xCF2020E0u;
    cq_hud_bar(els,bx,by,w,32,0xD0141010u);
    cq_hud_text(els+0xDCu,tmpl,bx+(dir==1?20:0),by,w-(dir?20:0),32,col,label);
    /* Eight strips form a solid arrowhead even on fonts without arrow glyphs. */
    if (dir) for (i=0;i<8;i++) {
        int ax=bx+(dir==1?5+i:dir==2?w-6-i:w-14-i);
        int ay=by+(dir<=2?15-i:dir==3?11+i:20-i);
        cq_hud_bar(els+(2u+i)*0xDCu,ax,ay,dir<=2?1:2*i+1,dir<=2?2*i+1:1,col);
    }
}
static void sv_tail_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t e = sv_boss_e, now = coop_now(); int y0; float pm[5], kk, fx, fy, hx, hy;
    if (!sv_tail_bar_on() || !sv_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || !sv_boss_required || !e
        || !coop_va_ok(e, 0x530u) || !sv_standing(e)) return;
    y0 = (sv_fin7_low > 0 ? sv_fin7_low : sv_solo() ? 48 : 124) + 6;
    if (sv10e_on() && sv10e_kind >= 0 && sv10e_wave == sv_wave && now - sv10e_t0 < sv10e_dur) y0 += 26;   /* (F10E's challenge line sits there) */
    if (sv19_hud()) y0=18;
    if (svh5_use()) { y0 = 410; svh5_boss(tmpl, e, sv_tail_boss_name(), (int32_t)MEM32(e + 0x2FCu), sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(e + 0x300u)); }   /* (SVHUD5) bottom centre */
    else tt_bossbar_draw(tmpl, y0, sv_tail_boss_name(), (int32_t)MEM32(e + 0x2FCu), sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(e + 0x300u), 0xFF2020E0u);   /* (red) */
    /* the mark over him, at the screen's edge when he is off it (as the banner's) */
    if (tt_split_marks_views()) return;
    if (svh5_shop_open()) return;   /* (SVHUD5) no BOSS mark over the shop */
    if (!getenv("TT_VS_OLDSVMARK2")) { sv19_mark(tmpl,e,0,y0); return; }
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el || !coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx;
    {   /* (SVMARKTOP) solo, the wave's line (and its second line) sits under the bar: bots L8 had JEFE on "FURIA 4" */
        float top = (float)(y0 + (sv_solo() && !getenv("TT_VS_OLDSVMARKTOP") ? 120 : 70));
        hy = hy < top ? top : hy > 420.0f ? 420.0f : hy;
        if (!getenv("TT_VS_OLDSVMARKLOW") && !getenv("TT_VS_OLDBANLOW")) {   /* (SVMARKLOW, 2026-12-20) video 07-14: pinned at the bottom (boss below or off the side) the mark sat in BANLOW's notice band (y 342-452); and on SVDBG's lines at the right */
            if (hy > 330.0f) hy = 330.0f;
            if (svdbg_on() && hy > 150.0f && hx > 410.0f) hx = 410.0f; } }
    sv9o_nudge(&hx, &hy);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 34.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u;
    MEM32(el + 0x20) = (now / 300u) & 1u ? 0xFF40C0FFu : 0xA040C0FFu;
    coop_el_text(el, tt_mode_text("BOSS", "JEFE")); MEM8(el + 0x24) = 1; coop_el_draw(el);
}

/* (SVDBG, 2026-12-20) Survival's test lines on screen, as Conquest's (TT_VS_CQDEBUG): a playtest asked for them "where they do
 * not get in the way". TT_VS_SVDEBUG=1 (or TT_VS_CQDEBUG=1): ten short lines (14 letters at most, ~10 HUD units a letter),
 * right-aligned at the bottom right (solo Survival draws nothing there: the health sword is top left, the arrows' gauge bottom
 * left; in co-op player 2's gauge is there, so the lines go up the right side), and the same in the log once a second ([SVDBG])
 * to match a video: the wave and its time, P1's health and place, the boss (name, health, distance, height, state), the blows
 * P1 gave and took (count = damage), the orcs standing / near (15 u) / far (60 u) / idle (moved < 1 u in 3 s, 5 u off every
 * hero). Nothing in the game is changed. */
static int svdbg_on(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_SVDEBUG") || getenv("TT_VS_CQDEBUG"); return v; }
static uint32_t svdbg_epoch = 1u;
static int svdbg_dn, svdbg_dd, svdbg_rn, svdbg_rd, svdbg_bn, svdbg_bd, svdbg_br;
#define SVDBG_N 64
static uint32_t svdbg_e[SVDBG_N], svdbg_t[SVDBG_N]; static float svdbg_p[SVDBG_N][2];
static void svdbg_match(void)
{
    if (svdbg_epoch == sv10y_t0) return;
    svdbg_epoch = sv10y_t0; svdbg_dn = svdbg_dd = svdbg_rn = svdbg_rd = svdbg_bn = svdbg_bd = svdbg_br = 0;
    memset(svdbg_e, 0, sizeof svdbg_e);
}
/* from the damage call (sub_00084220): every blow that landed in Survival, hb the victim's health before it */
static void svdbg_hit(uint32_t victim, int32_t hb)
{
    uint32_t p1 = coop_first_char, a; int32_t d;
    if (!svdbg_on() || !sv_on() || vs_state != 0 || !p1 || !coop_va_ok(victim, 0x500u)) return;
    svdbg_match();
    d = hb - (int32_t)MEM32(victim + 0x2FCu); if (d <= 0) return;
    a = MEM32(victim + 0x4BCu);
    if (a != p1 && coop_va_ok(a, 0x500u) && MEM32(a + 0x114u) != 3u) { uint32_t o = MEM32(a + 0x11Cu); if (o == p1 || (coop_va_ok(o, 0x500u) && MEM32(o + 0x114u) == 3u)) a = o; }   /* (an arrow: its archer) */
    if (a == p1 && victim != p1) { ++svdbg_dn; svdbg_dd += d; if (victim == sv_boss_e) { ++svdbg_bn; svdbg_bd += d; } }
    else if (victim == p1) { ++svdbg_rn; svdbg_rd += d; if (a && a == sv_boss_e) ++svdbg_br; }
}
static void svdbg_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el[10], t_build, t_log; static char sl[10][20]; static int alive, nearn, farn, idle;
    uint32_t now = coop_now(), p1 = coop_first_char, b = sv_boss_e; int i, k;
    if (!svdbg_on() || !sv_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    svdbg_match();
    if (!t_build || now - t_build >= 250u) {
        float px = MEMF(p1 + 0xF0u), py = MEMF(p1 + 0xF4u);
        t_build = now;
        alive = nearn = farn = idle = 0;
        for (k = 0; k < coop_nchars; ++k) {
            uint32_t e = coop_chars[k]; float ex, ey, dx, dy, d2, h2 = 1e9f; int s, fr = -1;
            if (!coop_va_ok(e, 0x500u) || !sv_is_foe(e) || !sv_standing(e)) continue;
            ex = MEMF(e + 0xF0u); ey = MEMF(e + 0xF4u); dx = ex - px; dy = ey - py; d2 = dx * dx + dy * dy;
            ++alive; if (d2 < 225.0f) ++nearn; if (d2 > 3600.0f) ++farn;
            h2 = d2;
            if (coop_p2 && coop_va_ok(coop_p2, 0x500u)) { float qx = ex - MEMF(coop_p2 + 0xF0u), qy = ey - MEMF(coop_p2 + 0xF4u); if (qx * qx + qy * qy < h2) h2 = qx * qx + qy * qy; }
            for (s = 0; s < SVDBG_N; ++s) { if (svdbg_e[s] == e) break; if (fr < 0 && (!svdbg_e[s] || now - svdbg_t[s] > 20000u)) fr = s; }
            if (s == SVDBG_N) { if (fr < 0) continue; s = fr; svdbg_e[s] = e; svdbg_t[s] = now; svdbg_p[s][0] = ex; svdbg_p[s][1] = ey; continue; }
            dx = ex - svdbg_p[s][0]; dy = ey - svdbg_p[s][1];
            if (dx * dx + dy * dy > 1.0f || h2 < 25.0f) { svdbg_t[s] = now; svdbg_p[s][0] = ex; svdbg_p[s][1] = ey; }
            else if (now - svdbg_t[s] >= 3000u) ++idle;
        }
        snprintf(sl[0], sizeof sl[0], "O%d %d/%d", sv_wave, sv_kills, sv_need);
        snprintf(sl[1], sizeof sl[1], "T%u V%d", (now - vs_round_t0) / 1000u, (int32_t)MEM32(p1 + 0x2FCu));
        snprintf(sl[2], sizeof sl[2], "P %.0f,%.0f", px, py);
        if (sv_boss_required && b && coop_va_ok(b, 0x530u) && sv_standing(b)) {
            float dx = MEMF(b + 0xF0u) - px, dy = MEMF(b + 0xF4u) - py, dz = MEMF(b + 0xF8u) - MEMF(p1 + 0xF8u);
            snprintf(sl[3], sizeof sl[3], "J %d/%d", (int32_t)MEM32(b + 0x2FCu), sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(b + 0x300u));
            snprintf(sl[4], sizeof sl[4], "%.0fu z%+.0f E%u", sqrtf(dx * dx + dy * dy), dz, MEM32(b + 0x3E0u) % 1000u);
        } else { snprintf(sl[3], sizeof sl[3], "JEFE -"); sl[4][0] = 0; }
        snprintf(sl[5], sizeof sl[5], "DAS %d=%d", svdbg_dn, svdbg_dd);
        snprintf(sl[6], sizeof sl[6], "AL J %d=%d", svdbg_bn, svdbg_bd);
        snprintf(sl[7], sizeof sl[7], "REC %d=%d J%d", svdbg_rn, svdbg_rd, svdbg_br);
        snprintf(sl[8], sizeof sl[8], "ORC %d C%d L%d", alive, nearn, farn);
        snprintf(sl[9], sizeof sl[9], "QUIETOS %d", idle);
    }
    for (i = 0; i < 10; ++i) {
        int w = (int)strlen(sl[i]) * 10 + 8, y = (sv_solo() && (getenv("TT_VS_OLDSVDBGUP") || getenv("TT_VS_OLDBANLOW")) ? 294 : 170) + 15 * i;   /* (SVDBGUP, 2026-12-20) video 07-14: BANLOW's low notices (y 352-430, as wide as 600) sat on the lines at 294-444 ("DON - PIEL DE HIERRO" over them): up to 170-305, as co-op's */
        if (w > 150) w = 150;
        if (!el[i]) el[i] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (el[i] && sl[i][0]) cq_hud_text(el[i], tmpl, 634 - w, y, w, 32, 0xFF40FFFFu, sl[i]);
    }
    if (!t_log || now - t_log >= 1000u) {
        t_log = now;
        tt_dbg("[SVDBG] t %u | %s | %s | %s | %s %s | %s | %s | %s | %s | %s | boss %08X\n", (now - sv10y_t0) / 1000u,
               sl[0], sl[1], sl[2], sl[3], sl[4], sl[5], sl[6], sl[7], sl[8], sl[9], b);
    }
}

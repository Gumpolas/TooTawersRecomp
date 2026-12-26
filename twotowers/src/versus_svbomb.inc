/* (SVBOMB, 2026-12-22) Helm's Deep's bomber (Uruk09) in Amon Hen. His brain does run at the hero and reach START_BLAST and then DEAD
 * at 7.9 u, but the damage was the work of 18HOLE1's script, which is not here: he stood still with 4 health and gave no hurt.
 * Now: his health is a light soldier's; he runs at his hero, lights the fuse at 8 u and runs on (a notice, 0.9 s: time to get out of it) and
 * goes off: 35 per cent of a hero's health at the centre to 12 at 6.5 u, knocked down within 4; orcs in it are hurt as well. Slain
 * before that he goes off where he falls, half as strong on a hero close by: shoot him from afar. Included by versus_survival.inc.
 * TT_VS_OLDSVBOMB=1: as before. Log [SVBOMB] */
#define SVBM_N 4
static struct { uint32_t e, c, eng_t, st, st_t, way_t, best_t, fuse_t, gone_t; float best; } svbm[SVBM_N];
static struct { float p[3]; int slain; uint32_t e; } svbm_pend[SVBM_N]; static int svbm_npend; static unsigned svbm_lit, svbm_off, svbm_slain, svbm_hits;
static int svbm_on(void) { static int v = -1; if (v < 0) { const char *s = getenv("TT_VS_OLDSVBOMB"); v = !(s && atoi(s) == 1); tt_dbg("[SVBOMB] %s\n", v ? "on: the bomber lights his fuse and goes off" : "off (TT_VS_OLDSVBOMB)"); } return v; }
static int svbm_is(uint32_t e) { return svbm_on() && sv50_live() && coop_va_ok(e, 0x500u) && sv50_row(e) == 8; }
static int svbm_slot(uint32_t e, int make)
{
    int k, f = -1;
    for (k = 0; k < SVBM_N; ++k) { if (svbm[k].e == e) return k; if (f < 0 && (!svbm[k].e || !coop_va_ok(svbm[k].e, 0x500u) || !sv_standing(svbm[k].e))) f = k; }
    if (!make || f < 0) return -1;
    memset(&svbm[f], 0, sizeof svbm[f]); svbm[f].e = e; svbm[f].st = 99u; svbm[f].best = 1e9f;
    return f;
}
static float svbm_hp(uint32_t e)   /* (svcl_hp_mult) his own base health is 1 or 2: a shot from anyone */
{
    int k = sv_find(e); float h0;
    if (k < 0 || !svbm_is(e)) return 0.0f;
    h0 = (float)sv_f[k].hp0; return h0 >= 1.0f && h0 < 140.0f ? 140.0f / h0 : 0.0f;
}
static void svbm_blast(const float *p, int slain, uint32_t self, uint32_t now)
{
    uint32_t p1 = coop_first_char; int i, w, orcs = 0, heroes = 0;
    { extern int tt_vs_bank_sound(const char *bank, uint32_t id, float vol); if (!tt_vs_bank_sound("16ROHAN1", 2477u + now % 3u, 1.0f)) sv_sfx25(4); }
    for (i = 0; i < sv_nf && i < SV_MAXF; ++i) {
        uint32_t o = sv_f[i].e, args[2]; float dx, dy, dz; int32_t h, mx, d;
        if (o == self || !sv_standing(o) || !coop_va_ok(o, 0x530u)) continue;
        dx = MEMF(o + 0xF0u) - p[0]; dy = MEMF(o + 0xF4u) - p[1]; dz = MEMF(o + 0xF8u) - p[2];
        if (dx * dx + dy * dy > 42.0f || dz * dz > 16.0f) continue;
        h = (int32_t)MEM32(o + 0x2FCu); mx = (int32_t)MEM32(o + 0x300u); if (h <= 0) continue; if (mx < h) mx = h;
        d = mx * (sv_boss_required && o == sv_boss_e ? 8 : 60) / 100; if (d < 1) d = 1;
        if (p1 < 0x10000u) continue;
        args[0] = (uint32_t)d; args[1] = 0; MEM32(o + 0x4BCu) = p1; MEM8(o + 0x526u) = 1; coop_lastdmg_note(o, 1);
        tt_gcall(0x00084220u, o, 2, args); ++orcs;
    }
    for (w = 0; w < 2; ++w) {
        uint32_t hh = w ? coop_p2 : coop_first_char; float dx, dy, dz, r; int32_t h, mx, d;
        if (hh < 0x10000u || !coop_va_ok(hh, 0x500u) || coop_down[w] || vs_fell[w]) continue;
        dx = MEMF(hh + 0xF0u) - p[0]; dy = MEMF(hh + 0xF4u) - p[1]; dz = MEMF(hh + 0xF8u) - p[2]; r = sqrtf(dx * dx + dy * dy);
        if (r > (slain ? 4.5f : 6.5f) || dz * dz > 16.0f) continue;
        h = (int32_t)MEM32(hh + 0x2FCu); mx = (int32_t)MEM32(hh + 0x300u); if (h <= 1) continue; if (mx < h) mx = h;
        d = (int32_t)((float)mx * (0.35f - 0.23f * r / 6.5f) * (slain ? 0.5f : 1.0f)); if (h - d < 1) d = h - 1;
        vs_impact(hh); MEM32(hh + 0x2FCu) = (uint32_t)(h - d); sv_note_hit(w); coop_hero_state(hh, r < 4.0f && !slain ? 2u : 5u); ++heroes; ++svbm_hits;
        tt_dbg("[SVBOMB] P%d %.1f u from it: %d of %d\n", w + 1, r, d, mx);
    }
    tt_dbg("[SVBOMB] wave %d t %u went off at %.1f %.1f %.1f (%s): heroes %d, orcs %d\n", sv_wave, now, p[0], p[1], p[2], slain ? "slain first" : "his fuse", heroes, orcs);
}
static void svbm_kill(uint32_t e)   /* (sv_kill) slain before his fuse: he goes off where he fell, on the next frame */
{
    int k;
    if (!svbm_is(e)) return;
    k = svbm_slot(e, 0); if (k >= 0 && svbm[k].gone_t) return;   /* (his own blast) */
    if (k >= 0) { svbm[k].gone_t = coop_now() | 1u; svbm[k].fuse_t = 0; }
    if (svbm_npend >= SVBM_N) return;
    svbm_pend[svbm_npend].p[0] = MEMF(e + 0xF0u); svbm_pend[svbm_npend].p[1] = MEMF(e + 0xF4u); svbm_pend[svbm_npend].p[2] = MEMF(e + 0xF8u);
    svbm_pend[svbm_npend].slain = 1; svbm_pend[svbm_npend++].e = e; ++svbm_slain;
}
static void svbm_frame(uint32_t now)   /* each frame: the fuses and the blasts put off */
{
    int k, n = svbm_npend;
    if (!svbm_on() || vs_state != 0 || sv_over) { svbm_npend = 0; return; }
    svbm_npend = 0;
    for (k = 0; k < n; ++k) svbm_blast(svbm_pend[k].p, svbm_pend[k].slain, svbm_pend[k].e, now);
    for (k = 0; k < SVBM_N; ++k) {
        uint32_t e = svbm[k].e, args[2]; float p[3];
        if (!e || !svbm[k].fuse_t || now - svbm[k].fuse_t < 900u) continue;
        svbm[k].fuse_t = 0;
        if (!coop_va_ok(e, 0x530u) || !sv_standing(e) || sv_find(e) < 0) continue;
        p[0] = MEMF(e + 0xF0u); p[1] = MEMF(e + 0xF4u); p[2] = MEMF(e + 0xF8u);
        svbm[k].gone_t = now | 1u; ++svbm_off;
        svbm_blast(p, 0, e, now);
        if (sv_standing(e) && coop_first_char >= 0x10000u) {   /* he goes with it */
            args[0] = (int32_t)MEM32(e + 0x2FCu) > 0 ? MEM32(e + 0x2FCu) : 1u; args[1] = 0;
            MEM32(e + 0x4BCu) = coop_first_char; MEM8(e + 0x526u) = 1; coop_lastdmg_note(e, 1); tt_gcall(0x00084220u, e, 2, args); }
    }
}
/* 1: he is a bomber, the hunt's sword rules pass him by */
static int svbomb_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    int k, log = getenv("TT_VS_SVLOG") != NULL; uint32_t st; float dz;
    (void)i;
    if (!svbm_is(e) || (k = svbm_slot(e, 1)) < 0) return 0;
    if (svbm[k].c != c || (svbm[k].gone_t && now - svbm[k].gone_t > 2500u)) { memset(&svbm[k], 0, sizeof svbm[k]); svbm[k].e = e; svbm[k].c = c; svbm[k].st = 99u; svbm[k].best = 1e9f;
        if (log) tt_dbg("[SVBOMB] %08X comes: health %d, bands %.1f %.1f %.1f %.1f %.1f %.1f %.1f %.1f\n", e, (int32_t)MEM32(e + 0x2FCu), MEMF(e + 0x318u), MEMF(e + 0x320u), MEMF(e + 0x324u), MEMF(e + 0x328u), MEMF(e + 0x32Cu), MEMF(e + 0x330u), MEMF(e + 0x334u), MEMF(e + 0x338u)); }
    st = MEM32(c + 0x58u); dz = fabsf(MEMF(want + 0xF8u) - MEMF(e + 0xF8u));
    if (st != svbm[k].st) { if (log) tt_dbg("[SVBOMB] t %u %08X state %d -> %u after %u ms, %.1f u, mode %u\n", now, e, (int)svbm[k].st, st, now - svbm[k].st_t, bd, MEM32(c + 0xACu)); svbm[k].st = st; svbm[k].st_t = now; }
    if (svbm[k].gone_t) return 1;
    if (!svbm[k].fuse_t && bd <= 8.0f && dz < 4.0f) {   /* (v2) at 8 u and running: at 5 u both of R50E_sv50_8 were cut down before it, no blast hurt anyone */
        svbm[k].fuse_t = now | 1u; ++svbm_lit;
        vs_notice_post(tt_mode_text("BOMB! GET AWAY FROM HIM!", "BOMBA! APARTATE DE EL!"), 900u, 1, 0xFF3030FFu, 1); sv_sfx25(3);
        if (log) tt_dbg("[SVBOMB] t %u %08X lights the fuse at %.1f u (n %u)\n", now, e, bd, svbm_lit); }
    if (bd < svbm[k].best - 1.0f) { svbm[k].best = bd; svbm[k].best_t = now; }
    if (MEM32(c + 0x98u) != want || MEM32(c + 0xACu) != 3u) { if (now - svbm[k].eng_t >= 700u) { svbm[k].eng_t = now; svwg_engage(c, e, want); } return 1; }
    if (st == 3u || st == 5u) { if (now - svbm[k].eng_t >= 100u) { svbm[k].eng_t = now; svwg_in(c, 0x16u); svwg_in(c, 6u); } }   /* his brain is done at 8 u: run on */
    else if (st <= 1u) { if (now - svbm[k].eng_t >= 300u) { svbm[k].eng_t = now; svwg_in(c, 6u); } }
    else if (st == 4u) { if (now - svbm[k].st_t >= 500u && now - svbm[k].eng_t >= 500u) { svbm[k].eng_t = now; svwg_in(c, 5u); } }
    if ((bd < 11.0f || now - svbm[k].best_t > 2500u) && now - svbm[k].way_t >= (svbm[k].fuse_t ? 250u : 500u)) { svbm[k].way_t = now; svbm[k].best = bd; svai_walk(c, e, want); }
    return 1;
}
static void svbm_draw(uint32_t tmpl)   /* "BOMB" over him, quick with the fuse lit */
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern int tt_split_marks_views(void);
    static uint32_t el; int k; uint32_t now = coop_now();
    if (!svbm_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    for (k = 0; k < SVBM_N; ++k) {
        uint32_t e = svbm[k].e; float pm[5], kk, fx, fy, hx, hy;
        if (!e || svbm[k].gone_t || !coop_va_ok(e, 0x500u) || !sv_standing(e) || sv_find(e) < 0) continue;
        if (!coop_project(MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u) + 7.5f, &fx, &fy)) continue;
        if (!el) { el = xbox_ContiguousAlloc(0xDCu, 16u); if (!el) return; }
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f; hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx; hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
        sv9o_nudge(&hx, &hy); coop_el_copy(el, tmpl);
        MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 34.0f); MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u;
        MEM32(el + 0x20) = (now / (svbm[k].fuse_t ? 100u : 300u)) & 1u ? 0xFF3030FFu : 0xFF40A0FFu;
        coop_el_text(el, tt_mode_text("BOMB", "BOMBA")); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}

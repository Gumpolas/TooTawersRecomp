/* (SV50BOSS, 2026-12-22) the bosses of the 50 rounds, each with his own way of fighting (design: DOS_TORRES_SUPERVIVENCIA_50_RONDAS).
 *   charge: berserkers and trolls: 0.7-0.9 s of warning, then a straight run at where the hero WAS. It hits: a third of his health and down.
 *     It misses: the boss is open 1.8 s (2.5 s if a wall stopped him) and blows on him do half as much again. In its way orcs fall too.
 *   ground blow: trolls from half their life, the lord of the Nazgul from his second phase: 0.9 s of warning, 6.5 u round him.
 *   Nazgul: the cry (every 15-22 s, a flinch, the orcs hit harder for 6 s), the turns when there are several (one attacks, the
 *     others circle), 18 draws back at a third of his life lost, the last one of 45 as well; the first cry is heard at 16.
 *   50: alone; at 65 % he calls (a Nazgul, the troll, blows on the ground); at 30 % he calls again and is faster, and hurt more.
 *   pairs (20, 30, 40, 43, 45): one falls, the other goes mad. Shagrat and Gorbag strike each other when they miss.
 *   Grishnakh strikes and runs; Mauhur comes late; captains: +20 % to the blows of those near, who reel 2 s when he falls.
 *   no blow of a boss or a big one takes more than 35 % of a hero's health (+1 % a round past 50, 60 % at most).
 * Included by versus_svvar.inc. TT_VS_OLDSV50BOSS=1: as before. Log [SV50BOSS] */
#define SVB5_N 6
enum { SVB5_NONE, SVB5_TELL, SVB5_RUN, SVB5_SLAM, SVB5_OPEN, SVB5_AWAY };
typedef struct {
    uint32_t e, st_t, st_end, next_ch, next_sl, cry, walk_t, hit_t, last_t; int st, fled, hits, sw, blows; int32_t hp; float to[2], run, open_r; uint8_t mad, wall, hurt[2]; uint32_t orc_hit;
} Svb5;
static Svb5 svb5[SVB5_N]; static int svb5_wave = -1, svb5_phase, svb5_said, svb5_bigs; static uint32_t svb5_partner, svb5_turn_e, svb5_turn_t, svb5_note_t, svb5_cry_t;
static unsigned svb5_n_ch, svb5_n_chhit, svb5_n_open, svb5_n_sl, svb5_n_slhit, svb5_n_cry, svb5_n_cap, svb5_n_turn, svb5_n_away;
static uint32_t svb5_reel[SV_MAXF], svb5_reel_e[SV_MAXF];   /* reeling: until when, who */
static int sv50b_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSV50BOSS"); tt_dbg("[SV50BOSS] %s\n", v ? "on: each boss his own fight" : "off (TT_VS_OLDSV50BOSS)"); } return v && sv50r_on(); }
static int sv50b_row(void) { return (int)(sv50r_row(sv_wave) - sv50r_tab) + 1; }
static int svb5_is_boss(uint32_t e) { return sv_boss_required && e && e == sv_boss_e; }
static int svb5_min(uint32_t e) { return e && e == svb5_partner && !svb5_is_boss(e); }
/* he is one of those with a fight of his own */
static int sv50b_big(uint32_t e) { return sv50b_on() && (svb5_is_boss(e) || sv50r_big(e) || svb5_min(e)); }
static Svb5 *svb5_slot(uint32_t e, int make, uint32_t now)
{
    int k, f = -1;
    for (k = 0; k < SVB5_N; ++k) { if (svb5[k].e == e) return &svb5[k]; if (f < 0 && (!svb5[k].e || !coop_va_ok(svb5[k].e, 0x530u) || !sv_standing(svb5[k].e))) f = k; }
    if (!make || f < 0) return NULL;
    memset(&svb5[f], 0, sizeof svb5[f]); svb5[f].e = e; svb5[f].hp = (int32_t)MEM32(e + 0x2FCu); svb5[f].last_t = now;
    svb5[f].next_ch = now + 6000u + sv_rand() % 3000u; svb5[f].next_sl = now + 9000u; svb5[f].cry = now + 4000u + 3000u * (uint32_t)f;
    return &svb5[f];
}
static int svb5_pct(uint32_t e)
{
    int i = sv_find(e); int64_t mx = svb5_is_boss(e) && sv_boss_hp > 0 ? sv_boss_hp : (int32_t)MEM32(e + 0x300u), h = (int32_t)MEM32(e + 0x2FCu);
    if (i >= 0 && !svb5_is_boss(e)) { int32_t t = sv50r_boss_hp(e); if (t > mx) mx = t; }
    if (mx < 1) return 100;
    h = h * 100 / mx; return h < 0 ? 0 : h > 100 ? 100 : (int)h;
}
static uint32_t svb5_hero(uint32_t e, float *d, int *who)   /* the nearest hero who stands */
{
    int w; uint32_t r = 0; float bd = 1e30f;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, q;
        if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); q = dx * dx + dy * dy;
        if (q < bd) { bd = q; r = h; if (who) *who = w; } }
    *d = r ? sqrtf(bd) : 1e9f; return r;
}
static int svb5_sees(uint32_t e, uint32_t h) { return vs_ray(MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u) + 2.0f, MEMF(h + 0xF0u), MEMF(h + 0xF4u), MEMF(h + 0xF8u) + 2.0f) > 0.97f; }
static uint32_t svb5_brain(uint32_t e) { uint32_t c = MEM32(e + 0x494u); return coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e ? c : 0; }
static int svb5_busy(uint32_t e, uint32_t c) { uint32_t st = MEM32(e + 0x408u); return !c || (MEM32(c) & 0x68000u) || (MEM32(e + 0x49Cu) & 0x40u) || MEM8(e + 0x466u) || (st >= 0xDu && st <= 0x14u) || (svb5_is_boss(e) && (jf2_hold || !jf_boss_can_swing(e))); }
static void svb5_snd(const char *bank, uint32_t id, int alt) { extern int tt_vs_bank_sound(const char *, uint32_t, float); if (!tt_vs_bank_sound(bank, id, 1.0f)) sv_sfx25(alt); }
static void svb5_say(const char *en, const char *es, uint32_t col, uint32_t now)   /* one of these at a time; the same warnings do not pile up */
{
    if (svb5_note_t && now - svb5_note_t < 1800u) return;
    svb5_note_t = now | 1u; vs_notice_post(tt_mode_text(en, es), 1800u, 0, col, 1);
}
static int32_t svb5_cap_hp(uint32_t h)
{
    int32_t mx = (int32_t)MEM32(h + 0x300u), hp = (int32_t)MEM32(h + 0x2FCu); float f = 0.35f + (sv_wave > 50 ? 0.01f * (float)(sv_wave - 50) : 0.0f);
    if (mx < hp) mx = hp;
    if (f > 0.60f) f = 0.60f;
    return (int32_t)((float)mx * f + 0.5f);
}
/* (sv_foe_dmg) the last word on a boss's or a big one's blow */
static float sv50b_cap(uint32_t be, int victim, float d)
{
    uint32_t h = victim == 0 ? coop_first_char : victim == 1 ? coop_p2 : 0; float c;
    if (!sv50b_big(be) || !coop_va_ok(h, 0x500u)) return d;
    c = (float)svb5_cap_hp(h);
    if (d > c) { if (svb5_n_cap++ < 20u) tt_dbg("[SV50BOSS] %08X's blow %.0f -> %.0f (n %u)\n", be, d, c, svb5_n_cap); d = c; }
    return d;
}
static int svb5_cap_near(uint32_t e)   /* a captain within 20 u of him */
{
    static uint32_t t, cap[4]; static int n; uint32_t now = coop_now(); int i;
    if (now - t > 300u) { t = now; n = 0;
        for (i = 0; i < sv_nf && i < SV_MAXF && n < 4; ++i) { uint32_t o = sv_f[i].e; if (coop_va_ok(o, 0x530u) && sv_standing(o) && (sv50_row(o) == 7 || (svb5_is_boss(o) && sv50b_row() == 4))) cap[n++] = o; } }
    for (i = 0; i < n; ++i) { float dx, dy; if (cap[i] == e || !coop_va_ok(cap[i], 0x530u)) continue;
        dx = MEMF(cap[i] + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(cap[i] + 0xF4u) - MEMF(e + 0xF4u); if (dx * dx + dy * dy < 400.0f) return 1; }
    return 0;
}
static float sv50b_mult(uint32_t be)   /* (sv_foe_dmg) */
{
    Svb5 *s; float m = 1.0f;
    if (!sv50b_on() || !coop_va_ok(be, 0x530u)) return m;
    if (svb5_cap_near(be)) m *= 1.2f;
    if (sv50b_big(be) && (s = svb5_slot(be, 0, 0)) != NULL && s->mad) m *= 1.25f;
    return m;
}
/* the partner's life: a brother or a second chief is no common soldier */
static int32_t sv50b_partner_hp(uint32_t e)
{
    int r, k;
    if (!sv50b_on() || svb5_is_boss(e)) return 0;
    r = sv50b_row(); k = r == 30 ? 3 : r == 43 ? 7 : -1;
    if (k < 0 || sv50_row(e) != k) return 0;
    if (svb5_partner != e && svb5_partner && !svb5_is_boss(svb5_partner) && coop_va_ok(svb5_partner, 0x530u)) return 0;   /* one only a round */
    if (svb5_partner != e) { svb5_partner = e; tt_dbg("[SV50BOSS] wave %d: %08X is the second one\n", sv_wave, e); }
    return (r == 30 ? 30 : 32) * 40;
}
static uint32_t sv50b_gap(uint32_t gap)   /* (svbl_tick) the rest between blows of THE boss */
{
    Svb5 *s; int r;
    if (!sv50b_on() || !sv_boss_e) return gap;
    r = sv50b_row(); s = svb5_slot(sv_boss_e, 0, 0);
    if (r == 50) gap = gap * (svb5_phase >= 3 ? 65u : svb5_phase == 2 ? 80u : 100u) / 100u;
    if (s && s->mad) gap = gap * 7u / 10u;
    if (r == 5 || r == 30 || r == 35) { if (svb5_pct(sv_boss_e) <= 50) gap = gap * 3u / 4u; }
    return gap < 700u ? 700u : gap;
}
static int sv50b_hold(uint32_t e, uint32_t now)   /* (svbl_tick) 1: his own move has him now */
{
    Svb5 *s;
    if (!sv50b_on() || !(s = svb5_slot(e, 0, now))) return 0;
    if (s->st != SVB5_NONE) return 1;
    return svb5_bigs > 1 && sv50r_kind(e) == 10 && svb5_turn_e && svb5_turn_e != e;
}
static void sv50b_blow(uint32_t e, uint32_t now)   /* (svbl_tick) THE boss has given a blow */
{
    Svb5 *s = sv50b_on() ? svb5_slot(e, 1, now) : NULL;
    if (s) ++s->blows;
}
static void svb5_open(Svb5 *s, uint32_t now, uint32_t ms, int wall)
{
    s->st = SVB5_OPEN; s->st_t = now; s->st_end = now + ms; s->wall = (uint8_t)wall; ++svb5_n_open;
    { uint32_t c = svb5_brain(s->e); if (c) ia1_forget(c); }
    svb5_say(wall ? "HE HIT THE STONE: STRIKE NOW" : "HE MISSED: STRIKE NOW", wall ? "SE HA ESTRELLADO: PEGALE AHORA" : "HA FALLADO: PEGALE AHORA", 0xFF40FF80u, now);
}
static int svb5_strike(uint32_t e, int w, float frac, int down, const char *what)   /* a boss's own blow on a hero: a guard takes 60 % of it */
{
    uint32_t h = w ? coop_p2 : coop_first_char; int32_t hp, d, cap; int gd;
    if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w]) return 0;
    hp = (int32_t)MEM32(h + 0x2FCu); if (hp <= 1) return 0;
    gd = MEM32(h + 0x408u) == 18u || MEM32(h + 0x3D8u) == 18u;
    d = (int32_t)((float)svb5_cap_hp(h) / 0.35f * frac * (gd ? 0.4f : 1.0f)); cap = svb5_cap_hp(h); if (d > cap) d = cap;
    if (hp - d < 1) d = hp - 1;
    vs_impact(h); MEM32(h + 0x2FCu) = (uint32_t)(hp - d); sv_note_hit(w); coop_hero_state(h, down && !gd ? 2u : 5u);
    tt_dbg("[SV50BOSS] %s of %08X on P%d: %d of %d%s\n", what, e, w + 1, d, hp, gd ? " (guard)" : "");
    return 1;
}
static void svb5_orc(uint32_t o, int pct, uint32_t now)   /* an orc or another big one in the way */
{
    uint32_t p1 = coop_first_char, args[2]; int32_t mx = (int32_t)MEM32(o + 0x300u), h = (int32_t)MEM32(o + 0x2FCu), d; Svb5 *s;
    if (!coop_va_ok(p1, 0x500u) || h <= 1) return;
    if (mx < h) mx = h;
    if (sv50b_big(o)) { pct = 8; if (svb5_is_boss(o) && sv_boss_hp > mx) mx = sv_boss_hp; s = svb5_slot(o, 1, now); if (s && s->st != SVB5_OPEN) { s->st = SVB5_OPEN; s->st_t = now; s->st_end = now + 2500u; s->wall = 1; } }
    d = mx / 100 * pct + 1; if (d >= h) d = h - 1;   /* he hurts his own, the heroes do the killing */
    if (d < 1) return;
    args[0] = (uint32_t)d; args[1] = 0; MEM32(o + 0x4BCu) = p1; coop_lastdmg_note(o, 1); tt_gcall(0x00084220u, o, 2, args);
}
/* a place on the floor r u from the hero, k eighths of a turn from where he stands */
static int svb5_place(uint32_t e, uint32_t h, float r, int side, float *p)
{
    static const signed char tr[8] = {0, 1, -1, 2, -2, 3, -3, 4}; float a0 = atan2f(MEMF(e + 0xF4u) - MEMF(h + 0xF4u), MEMF(e + 0xF0u) - MEMF(h + 0xF0u)), hz = MEMF(h + 0xF8u); int k;
    for (k = 0; k < 8; ++k) {
        float a = a0 + 0.785398f * (float)(tr[k] + side), z; p[0] = MEMF(h + 0xF0u) + r * cosf(a); p[1] = MEMF(h + 0xF4u) + r * sinf(a);
        if (vs_union_walk(p[0], p[1]) != 1 || zona_reject(p[0], p[1], hz)) continue;
        z = tt_vs_ground_below(p[0], p[1], hz + 3.0f, 9.0f); if (!(z == z) || fabsf(z - hz) > 5.0f) continue;
        p[2] = z; return 1; }
    return 0;
}
static void svb5_away(Svb5 *s, uint32_t now, uint32_t ms, const char *en, const char *es)   /* he draws off a while, and comes back */
{
    s->st = SVB5_AWAY; s->st_t = now; s->st_end = now + ms; s->walk_t = 0; ++svb5_n_away;
    if (es) svb5_say(en, es, 0xFF40C0FFu, now);
    tt_dbg("[SV50BOSS] t %u wave %d %08X draws off %u ms at %d %%\n", now, sv_wave, s->e, ms, svb5_pct(s->e));
}
static void svb5_cry(Svb5 *s, uint32_t now, float r)   /* the Nazgul's cry: a flinch for those near who do not guard, harder blows for 6 s */
{
    int w; static const uint16_t id[3] = {1731u, 1732u, 1734u};
    svb5_cry_t = now | 1u; ++svb5_n_cry; svb5_snd("01WEAT1", id[svb5_n_cry % 3u], 1);
    if (!sv_dread_until || (int32_t)(sv_dread_until - (now + 6000u)) < 0) sv_dread_until = (now + 6000u) | 1u;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy; uint32_t st;
        if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w]) continue;
        dx = MEMF(h + 0xF0u) - MEMF(s->e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(s->e + 0xF4u); st = MEM32(h + 0x408u);
        if (dx * dx + dy * dy < r * r && !(st >= 0xDu && st <= 0x14u) && st != 18u) coop_hero_state(h, 5u); }
    svb5_say("THE CRY OF THE NAZGUL", "EL GRITO DEL NAZGUL", 0xFF3060FFu, now);
}
static void svb5_new_wave(uint32_t now)
{
    svb5_wave = sv_wave; memset(svb5, 0, sizeof svb5); svb5_phase = 1; svb5_said = 0; svb5_partner = svb5_turn_e = 0; svb5_bigs = 0; svb5_cry_t = 0;
    if (sv50b_row() == 16) { svb5_snd("01WEAT1", 1733u, 1); svb5_say("A CRY, FAR AWAY...", "UN GRITO, A LO LEJOS...", 0xFF3060FFu, now); }   /* the first one, a warning of 18 */
    tt_dbg("[SV50BOSS] wave %d (row %d): charges %u hit %u, open %u, ground blows %u hit %u, cries %u, blows cut %u, turns %u, drew off %u\n", sv_wave, sv50b_row(), svb5_n_ch, svb5_n_chhit, svb5_n_open, svb5_n_sl, svb5_n_slhit, svb5_n_cry, svb5_n_cap, svb5_n_turn, svb5_n_away);
}
static int svb5_charges(uint32_t e) { int k = sv50r_kind(e), r = sv50b_row(); return k == 4 || k == 11 || (k == 3 && (svb5_is_boss(e) || svb5_min(e))) || (k == 7 && r == 35 && svb5_is_boss(e)); }
static int svb5_slams(uint32_t e) { int k = sv50r_kind(e); return ((k == 4 || k == 11) && svb5_pct(e) <= 50) || (sv50b_row() == 50 && svb5_is_boss(e) && svb5_phase >= 2); }
/* a big one's frame. dt in ms */
static void svb5_one(Svb5 *s, uint32_t now, uint32_t dt)
{
    uint32_t e = s->e, c = svb5_brain(e), h; float d; int who = 0, r = sv50b_row(), k = sv50r_kind(e), pct = svb5_pct(e), troll = k == 4 || k == 11, i, w; int32_t hp = (int32_t)MEM32(e + 0x2FCu);
    h = svb5_hero(e, &d, &who);
    /* open (or, a troll, struck from behind; or the last phase of 50): the blows on him count half again */
    if (hp < s->hp && s->hp - hp < 100000 && hp > 1) {
        float x = s->st == SVB5_OPEN ? 0.5f : r == 50 && svb5_is_boss(e) && svb5_phase >= 3 ? 0.25f : 0.0f;
        if (troll && h && d < 7.0f && s->st != SVB5_OPEN) { float fx = MEMF(e + 0x70u), fy = MEMF(e + 0x74u);
            if (fx * (MEMF(h + 0xF0u) - MEMF(e + 0xF0u)) + fy * (MEMF(h + 0xF4u) - MEMF(e + 0xF4u)) < -0.3f * d) x = 0.35f; }
        if (x > 0.0f) { int32_t m = (int32_t)((float)(s->hp - hp) * x); if (m >= hp) m = hp - 1; if (m > 0) { hp -= m; MEM32(e + 0x2FCu) = (uint32_t)hp; } } }
    s->hp = hp;
    if (!h || !c) { if (s->st != SVB5_OPEN) s->st = SVB5_NONE; return; }
    {   int sw = MEM8(e + 0x466u) != 0;   /* Shagrat and Gorbag: a swing at the air next to the other one */
        if (sw && !s->sw && r == 43 && d > 4.0f && (svb5_is_boss(e) || svb5_min(e)) && now - s->hit_t > 15000u) {
            uint32_t o = svb5_is_boss(e) ? svb5_partner : sv_boss_e;
            if (coop_va_ok(o, 0x530u) && sv_standing(o)) { float dx = MEMF(o + 0xF0u) - MEMF(e + 0xF0u), dy = MEMF(o + 0xF4u) - MEMF(e + 0xF4u);
                if (dx * dx + dy * dy < 20.0f) { Svb5 *q; s->hit_t = now; svb5_orc(o, 8, now); q = svb5_slot(o, 1, now); if (q) { q->st_end = now + 4000u; q->hit_t = now; }
                    s->st = SVB5_OPEN; s->st_t = now; s->st_end = now + 4000u; aim_turn(e, o, 1000u, 1000.0f);
                    svb5_say("THEY FIGHT EACH OTHER: STRIKE", "SE PELEAN ENTRE ELLOS: APROVECHA", 0xFF40FF80u, now); } } }
        s->sw = sw; }
    switch (s->st) {
    case SVB5_TELL: case SVB5_SLAM:
        aim_turn(e, h, dt, 6.0f);
        if ((int32_t)(now - s->st_end) < 0) return;
        if (s->st == SVB5_SLAM) {
            for (w = 0; w < (sv_solo() ? 1 : 2); ++w) { uint32_t hh = w ? coop_p2 : coop_first_char; float dx, dy, q;
                if (!coop_va_ok(hh, 0x500u)) continue;
                dx = MEMF(hh + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(hh + 0xF4u) - MEMF(e + 0xF4u); q = sqrtf(dx * dx + dy * dy);
                if (q > 6.5f || fabsf(MEMF(hh + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
                if (svb5_strike(e, w, 0.32f - 0.18f * q / 6.5f, q < 4.5f, "ground blow")) ++svb5_n_slhit; }
            svb5_snd("16ROHAN1", 2477u + now % 3u, 4); s->next_sl = now + (pct <= 30 ? 9000u : 12000u);
            s->st = SVB5_OPEN; s->st_t = now; s->st_end = now + 1500u; s->wall = 0; return; }
        s->to[0] = MEMF(h + 0xF0u); s->to[1] = MEMF(h + 0xF4u);
        {   float dx = s->to[0] - MEMF(e + 0xF0u), dy = s->to[1] - MEMF(e + 0xF4u), q = sqrtf(dx * dx + dy * dy); if (q < 0.5f) q = 0.5f;
            s->to[0] += dx / q * 5.0f; s->to[1] += dy / q * 5.0f; s->run = q + 5.0f; }   /* on past him: he does not turn on the way */
        s->st = SVB5_RUN; s->st_t = now; s->st_end = now + 2200u; s->hurt[0] = s->hurt[1] = 0; s->orc_hit = 0;
        { uint32_t in = 4u; ia1_forget(c); ia1_chase(c, e, h, 1, 1u); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
        return;
    case SVB5_RUN: {
        float dx = s->to[0] - MEMF(e + 0xF0u), dy = s->to[1] - MEMF(e + 0xF4u), q = sqrtf(dx * dx + dy * dy), st = (troll ? 10.0f : 12.0f) * (float)dt / 1000.0f; int ok;
        ok = q > 0.8f ? svbr_step(e, s->to[0], s->to[1], q, st, 0.3f) : 0;
        for (w = 0; w < (sv_solo() ? 1 : 2); ++w) { uint32_t hh = w ? coop_p2 : coop_first_char; float ax, ay, t = troll ? 3.0f : 2.4f;
            if (s->hurt[w] || !coop_va_ok(hh, 0x500u)) continue;
            ax = MEMF(hh + 0xF0u) - MEMF(e + 0xF0u); ay = MEMF(hh + 0xF4u) - MEMF(e + 0xF4u);
            if (ax * ax + ay * ay > t * t || fabsf(MEMF(hh + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
            if (svb5_strike(e, w, 0.33f, 1, "charge")) { s->hurt[w] = 1; ++svb5_n_chhit; } }
        for (i = 0; i < sv_nf && i < SV_MAXF && troll; ++i) { uint32_t o = sv_f[i].e; float ax, ay;
            if (o == e || !coop_va_ok(o, 0x530u) || !sv_standing(o) || (s->orc_hit >> (i & 31)) & 1u) continue;
            ax = MEMF(o + 0xF0u) - MEMF(e + 0xF0u); ay = MEMF(o + 0xF4u) - MEMF(e + 0xF4u); if (ax * ax + ay * ay > 7.0f) continue;
            s->orc_hit |= 1u << (i & 31); svb5_orc(o, 50, now); }
        if (ok && (int32_t)(now - s->st_end) < 0 && !(s->hurt[0] | s->hurt[1])) return;
        s->next_ch = now + (pct <= 50 ? 7000u : 10000u) + sv_rand() % 3000u;
        if (s->hurt[0] | s->hurt[1]) { s->st = SVB5_NONE; return; }
        svb5_open(s, now, q > 2.0f && !ok ? 2500u : 1800u, q > 2.0f && !ok);
        return; }
    case SVB5_OPEN:
        if ((int32_t)(now - s->st_end) < 0) { MEM32(c + 0x38u) &= ~(1u << 0x14); return; }
        s->st = SVB5_NONE; ia1_forget(c); ia1_chase(c, e, h, 1, 1u); return;
    case SVB5_AWAY:
        if ((int32_t)(now - s->st_end) >= 0) { s->st = SVB5_NONE; ia1_forget(c); ia1_chase(c, e, h, 1, 1u); if (k == 10) s->cry = now; return; }
        if (!s->walk_t || now - s->walk_t >= 1200u) { float p[3]; s->walk_t = now | 1u;
            if (svb5_place(e, h, k == 10 ? 24.0f : 13.0f, (int)(now / 1200u % 3u) - 1, p)) svpmx_move(e, c, p); }
        return;
    default: break; }
    /* free: what he does next */
    if (r == 18 && svb5_is_boss(e) && !s->fled && pct <= 66) { s->fled = 1; svb5_away(s, now, 7000u, "HE FADES INTO THE SHADOWS... HE WILL BE BACK", "SE RETIRA A LAS SOMBRAS... VOLVERA"); return; }
    if (r == 45 && k == 10 && svb5_bigs == 1 && !s->fled && pct <= 45) { s->fled = 1; s->mad = 1; svb5_away(s, now, 6000u, "THE LAST ONE DRAWS BACK", "EL ULTIMO SE RETIRA... VOLVERA"); return; }
    if (r == 9 && svb5_is_boss(e)) {   /* Grishnakh: two blows and off, to come from another side; a third of his life left: once for good and all */
        if (!s->fled && pct <= 33) { s->fled = 1; svb5_away(s, now, 6000u, "GRISHNAKH RUNS AWAY", "GRISHNAKH HUYE: QUE NO SE ESCAPE"); return; }
        if (s->blows >= 2) { s->blows = 0; svb5_away(s, now, 2600u, NULL, NULL); return; } }
    if (k == 10 && (int32_t)(now - s->cry) >= 0) {
        if (d < 32.0f && (!svb5_cry_t || now - svb5_cry_t >= 15000u)) { svb5_cry(s, now, r == 45 && svb5_bigs < 3 ? 24.0f : 15.0f); s->cry = now + 15000u + sv_rand() % 7000u; }
        else s->cry = now + 1000u; }
    if (svb5_busy(e, c)) return;
    if (svb5_slams(e) && d < 6.0f && (int32_t)(now - s->next_sl) >= 0) {
        uint32_t in = 0x14u, ty = 1u; s->st = SVB5_SLAM; s->st_t = now; s->st_end = now + 900u; ++svb5_n_sl;
        MEM32(c + 0xA0u) = h; MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); tt_gcall(0x00080410u, e, 1, &ty);
        svb5_say("GROUND BLOW: GET AWAY", "GOLPE AL SUELO: ALEJATE", 0xFF3030FFu, now); return; }
    if (svb5_charges(e) && d > 7.0f && d < 20.0f && (int32_t)(now - s->next_ch) >= 0 && fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) < 2.5f && svb5_sees(e, h)) {
        s->st = SVB5_TELL; s->st_t = now; s->st_end = now + (troll ? 900u : 700u); ++svb5_n_ch; ia1_forget(c);
        { float p[3]; p[0] = MEMF(e + 0xF0u); p[1] = MEMF(e + 0xF4u); p[2] = MEMF(e + 0xF8u); svpmx_move(e, c, p); }   /* he plants himself */
        svb5_snd("13AMON1", 1619u, 4); svb5_say("HE CHARGES: OUT OF THE WAY", "VA A CARGAR: APARTATE", 0xFF3030FFu, now); return; }
}
static void svb5_turns(uint32_t now)   /* several Nazgul: one attacks at a time, 6 s each (hard menu 4.5); the others go round */
{
    uint32_t w[SVB5_N], len = sv41_diff() == 2 ? 4500u : 6000u; int i, n = 0, cur = -1;
    for (i = 0; i < SVB5_N; ++i) if (svb5[i].e && sv50r_kind(svb5[i].e) == 10) { if (svb5[i].e == svb5_turn_e) cur = n; w[n++] = svb5[i].e; }
    if (n < 2) { svb5_turn_e = 0; return; }
    if (cur < 0 || now - svb5_turn_t >= len) { svb5_turn_e = w[(cur + 1) % n]; svb5_turn_t = now; ++svb5_n_turn;
        { uint32_t c = svb5_brain(svb5_turn_e); int k = sv_find(svb5_turn_e); if (c) ia1_forget(c); if (k >= 0 && k < SV_MAXF && svtn_e[k] == svb5_turn_e) svtn_hold[k] = 0; } }
}
static void svb5_circle(uint32_t e, uint32_t c, uint32_t h, uint32_t now)
{
    Svb5 *s = svb5_slot(e, 0, now); float p[3];
    if (!s || svb5_busy(e, c) || (s->walk_t && now - s->walk_t < 1300u)) return;
    s->walk_t = now | 1u; if (svb5_place(e, h, 9.0f, 1, p)) svpmx_move(e, c, p);
}
/* (sv_hunt, each 0.5 s) a big one who is not THE boss: 1, his own move or his turn has him */
static int sv50b_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    Svb5 *s;
    (void)bd;
    if (!sv50b_on()) return 0;
    if (i >= 0 && i < SV_MAXF && svb5_reel_e[i] == e) { if ((int32_t)(now - svb5_reel[i]) < 0) { MEM32(c + 0x38u) &= ~(1u << 0x14); return 1; } svb5_reel_e[i] = 0; }
    if (svb5_is_boss(e) || !sv50b_big(e) || !(s = svb5_slot(e, 0, now))) return 0;
    if (s->st != SVB5_NONE) return 1;
    if (svb5_turn_e && svb5_turn_e != e && sv50r_kind(e) == 10) { svb5_circle(e, c, want, now); return 1; }
    return 0;
}
static void sv50b_killed(uint32_t e)   /* (sv50r_killed) */
{
    uint32_t now = coop_now(), p1 = coop_first_char; int i, n = 0, big;
    if (!sv50b_on() || !coop_va_ok(e, 0x530u)) return;
    big = sv50r_big(e) || svb5_is_boss(e) || svb5_min(e);
    if (sv50_row(e) == 7 || (svb5_is_boss(e) && (sv50b_row() == 4 || sv50b_row() == 32))) {   /* a captain: those near reel for 2 s */
        for (i = 0; i < sv_nf && i < SV_MAXF; ++i) { uint32_t o = sv_f[i].e, a[2]; float dx, dy;
            if (o == e || !coop_va_ok(o, 0x530u) || !sv_standing(o) || sv50b_big(o)) continue;
            dx = MEMF(o + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(o + 0xF4u) - MEMF(e + 0xF4u); if (dx * dx + dy * dy > 400.0f) continue;
            svb5_reel_e[i] = o; svb5_reel[i] = now + 2000u; ++n;
            if ((int32_t)MEM32(o + 0x2FCu) > 2 && coop_va_ok(p1, 0x500u)) { a[0] = 1u; a[1] = 0; MEM32(o + 0x4BCu) = p1; coop_lastdmg_note(o, 1); tt_gcall(0x00084220u, o, 2, a); } }
        if (n) svb5_say("THEIR CAPTAIN FELL: THEY WAVER", "CAE SU CAPITAN: DUDAN", 0xFF40FF80u, now);
        tt_dbg("[SV50BOSS] captain %08X down: %d reel\n", e, n); }
    if (!big) return;
    for (i = 0; i < SVB5_N; ++i) { uint32_t o = svb5[i].e; int r = sv50b_row();
        if (o == e) { svb5[i].e = 0; continue; }
        if (!o || !coop_va_ok(o, 0x530u) || !sv_standing(o) || !(r == 20 || r == 30 || r == 40 || r == 43 || r == 45) || svb5[i].mad) continue;
        svb5[i].mad = 1; svb5[i].next_ch = now + 2500u; svb5_note_t = 0; svb5_say("THE OTHER ONE GOES MAD", "EL OTRO SE ENFURECE", 0xFF3030FFu, now); }
}
/* (sv50r_want) how many of a "so many in the round" row may be in by now: the lord of the Nazgul calls them himself */
static int sv50b_quota(int i, int n)
{
    if (!sv50b_on() || sv50b_row() != 50 || svb5_wave != sv_wave || sv_boss_missing || !sv_boss_required || !sv_boss_e || svb5_phase >= 3) return n;
    if (svb5_phase < 2) return 0;
    return i == 0 ? 1 : i == 1 ? n : 0;   /* 65 %: a Nazgul and the troll; 30 %: the other one and the captain */
}
/* (sv50r_boss_ok, sv50r_want) Mauhur comes with the fight begun, not first */
static int sv50b_late(uint32_t now) { return sv50b_on() && sv50b_row() == 32 && now - sv_boss_t0 < 14000u; }
static void sv50b_frame(uint32_t now)
{
    static uint32_t lt; uint32_t dt = now - lt; int i, n = 0;
    if (now == lt) return;
    lt = now; if (dt > 100u) dt = 33u;
    if (!sv50b_on() || sv_over || sv_wave < 1) return;
    if (svb5_wave != sv_wave) svb5_new_wave(now);
    for (i = 0; i < sv_nf && i < SV_MAXF; ++i) { uint32_t e = sv_f[i].e; if (coop_va_ok(e, 0x530u) && sv_standing(e) && sv50b_big(e)) svb5_slot(e, 1, now); }
    for (i = 0; i < SVB5_N; ++i) if (svb5[i].e) { if (!coop_va_ok(svb5[i].e, 0x530u) || !sv_standing(svb5[i].e) || !sv50b_big(svb5[i].e)) { svb5[i].e = 0; continue; } if (sv50r_kind(svb5[i].e) == 10) ++n; }
    svb5_bigs = n;
    svb5_turns(now);
    if (sv50b_row() == 50 && sv_boss_required && sv_boss_e && coop_va_ok(sv_boss_e, 0x530u) && sv_standing(sv_boss_e)) {
        int p = svb5_pct(sv_boss_e), ph = p <= 30 ? 3 : p <= 65 ? 2 : 1;
        if (ph > svb5_phase) { svb5_phase = ph; sv50r_t = 0; svb5_note_t = 0; svb5_snd("01WEAT1", 1732u, 1);
            svb5_say(ph == 2 ? "THE LORD OF THE NAZGUL CALLS HIS OWN" : "HE THROWS ALL HE HAS AT YOU", ph == 2 ? "EL SENOR DE LOS NAZGUL LLAMA A LOS SUYOS" : "TE LANZA TODO LO QUE LE QUEDA", 0xFF3060FFu, now);
            tt_dbg("[SV50BOSS] t %u wave %d phase %d at %d %%\n", now, sv_wave, ph, p); } }
    for (i = 0; i < SVB5_N; ++i) if (svb5[i].e) svb5_one(&svb5[i], now, dt);
    if (svb5_is_boss(sv_boss_e) && svb5_turn_e && svb5_turn_e != sv_boss_e && sv50r_kind(sv_boss_e) == 10) {   /* THE boss waiting his turn goes round too */
        float d; uint32_t h = svb5_hero(sv_boss_e, &d, NULL), c = svb5_brain(sv_boss_e); Svb5 *s = svb5_slot(sv_boss_e, 0, now);
        if (h && c && s && s->st == SVB5_NONE) svb5_circle(sv_boss_e, c, h, now); }
}

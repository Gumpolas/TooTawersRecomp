/* (SVCONTACT / CQCONTACT, 2026-12-22) blows that reach. Two J39B games at a good speed, every damaging window
 * (@FlagAttacking, +0x466) of an orc after player 1: 2 hits in 110 windows, then 4 in 25 that came within 7 u. Most of those
 * misses were 4.1-5.4 u off with the orc facing him: the weapon stops short. And of 194 lunges 109 ran out of time on the way.
 * Shared by Survival and Conquest; included by versus_survival.inc after svbr_step:
 *   - an ordered blow starts facing the target (ct_blow);
 *   - until the weapon goes live (and 100 ms into that) he keeps closing at 4 u/s, 2 u at most, to 2.9 u, on walkable ground
 *     with no wall between (svbr_step). A target more than 5.5 u off has got away; one beside him (over 60 degrees) he turns
 *     after first, at 9 rad/s (AIMYAW; before, his blow was given up);
 *   - Survival: a lunge out of time within 5 u strikes instead of giving up;
 *   - Conquest: a foe 3.6-5 u from player 1 may take his turn to strike too (one such blow every 1.2 s at most).
 * SVPRESS still holds the damage a hero takes in Survival. In Survival the boss and Lurtz keep their own code; in Conquest a boss
 * at player 1 closes in like the rest (cqth_frame, out of his own clips only: jf_boss_can_swing).
 * (CTREACH, jefes43) measured blow by blow over five rounds: 57 of 81 began at 4-5 u and went live 0.9 s later still 4.7 u off,
 * for the hero steps back 1.1 u meanwhile and the closing ended at 0.9 s or 2 u; 23 never went live. Now he closes at 6 u/s from
 * 3.6 u on, 3.4 u at most, until the weapon goes live (1.5 s), a target is away at 6.5 u, and a blow whose clip has not begun in
 * 0.35 s is asked for once more. TT_VS_OLDCTREACH=1: as before.
 * (CTOVER, jefes43) of the blows begun within 3 u, 1 in 13 struck: the clip's own step carried him through the hero (0.1-0.8 u,
 * then out behind) and nearer than 2.9 u nobody turned him. Now he turns after him until the weapon goes live, and is held 2.1 u
 * off, 6 u/s, until 0.4 s into it, on open floor only. TT_VS_OLDCTOVER=1: as before.
 * TT_VS_OLDSVCONTACT=1 / TT_VS_OLDCQCONTACT=1: as before. Log [SVCONTACT] [CQCONTACT] every 10 s */
#define CT_N 64
#define CT_REACH 5.0f   /* a blow may start this far off */
static struct { uint32_t e, h, t0, lt, live, an; float moved; int turned, again; } ct_tab[CT_N];
static unsigned ct_n[2][7];   /* [Conquest]: blows, closed in, weapon live within 3.6 u, live farther off, got away, blocked, turned after him */
static unsigned ct_far[2];    /* lunges out of time that struck / turns at 3.6-5 u */
static unsigned ct_again[2];
static int ctr_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCTREACH"); return v; }   /* (CTREACH) */
static unsigned ct_over[2], ct_near[2];
static int cto_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCTOVER"); tt_dbg("[CTOVER] %s\n", v ? "on: a blow close by turns after him and does not walk through him" : "off (TT_VS_OLDCTOVER)"); } return v; }
static void ct_apart(uint32_t e, uint32_t h, float dx, float dy, float d, uint32_t dt, int cq, int face)   /* (CTOVER) */
{
    float fx = MEMF(e + 0x70u), fy = MEMF(e + 0x74u), fl = sqrtf(fx * fx + fy * fy), ux, uy, st = 6.0f * (float)dt / 1000.0f;
    if (d >= 2.1f) return;
    if (d > 0.3f) { ux = -dx / d; uy = -dy / d; } else if (fl > 1e-3f) { ux = -fx / fl; uy = -fy / fl; } else return;
    if (st > 2.1f - d) st = 2.1f - d;
    if (st < 0.01f) return;
    if (svbr_step(e, MEMF(e + 0xF0u) + ux * 10.0f, MEMF(e + 0xF4u) + uy * 10.0f, 10.0f, st, 0.0f)) ++ct_over[cq];
    if (face) aim_face(e, -ux, -uy); else if (fl > 1e-3f) aim_face(e, fx / fl, fy / fl);   /* (the step faced him the way he went) */
    (void)h;
}
static int ct_on(int cq)
{
    static int v[2] = { -1, -1 };
    if (v[cq] < 0) {
        v[cq] = !getenv(cq ? "TT_VS_OLDCQCONTACT" : "TT_VS_OLDSVCONTACT");
        tt_dbg("[%s] %s\n", cq ? "CQCONTACT" : "SVCONTACT", v[cq] ? "on: a blow faces its target and closes in" : "off");
    }
    return v[cq];
}
static void ct_blow(uint32_t e, uint32_t h, uint32_t now, int cq)   /* called as an ordered blow starts */
{
    int i, k = -1;
    if (!cq) svrg_blow(e, h, now);   /* (SVRING) */
    if (!ct_on(cq)) return;
    if (aim_on()) { aim_turn(e, h, 1000u, 1000.0f); ++aim_snaps; }
    for (i = 0; i < CT_N; ++i) {
        if (ct_tab[i].e == e) { k = i; break; }
        if (k < 0 && !ct_tab[i].e) k = i;
    }
    if (k < 0) return;
    ct_tab[k].e = e; ct_tab[k].h = h; ct_tab[k].t0 = ct_tab[k].lt = now; ct_tab[k].live = 0; ct_tab[k].moved = 0.0f; ct_tab[k].turned = 0; ct_tab[k].an = MEM32(e + 0x41Cu); ct_tab[k].again = 0;
    ++ct_n[cq][0];
}
static void ct_frame(uint32_t now, int cq)
{
    static uint32_t log_t; int i;
    if (!ct_on(cq)) return;
    for (i = 0; i < CT_N; ++i) {
        uint32_t e = ct_tab[i].e, h = ct_tab[i].h, c, dt, st; float dx, dy, d, fx, fy, fl, step; const int cr = ctr_on();
        if (!e || now == ct_tab[i].lt) continue;
        dt = now - ct_tab[i].lt; if (dt > 100u) dt = 33u;
        ct_tab[i].lt = now;
        if (now - ct_tab[i].t0 >= (cr ? 1500u : 900u) || !coop_va_ok(e, 0x530u) || !coop_va_ok(h, 0x530u)
            || (int32_t)MEM32(e + 0x2FCu) <= 0 || (int32_t)MEM32(h + 0x2FCu) <= 0) { ct_tab[i].e = 0; continue; }
        c = MEM32(e + 0x494u); st = MEM32(e + 0x408u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || (MEM32(c + 0x98u) != h && now - ct_tab[i].t0 >= 200u)   /* (a new target takes a tick) */
            || (st >= 0xDu && st <= 0x14u)) { ct_tab[i].e = 0; continue; }   /* gone, or knocked out of his blow */
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); d = sqrtf(dx * dx + dy * dy);
        if (!(d < (cr ? 6.5f : 5.5f)) || fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) > 2.5f) { ++ct_n[cq][4]; ct_tab[i].e = 0; continue; }
        if (MEM8(e + 0x466u)) {
            if (!ct_tab[i].live) { ct_tab[i].live = now | 1u; ++ct_n[cq][d <= 3.6f ? 2 : 3]; }
            if (now - ct_tab[i].live > 100u) { if (!cto_on() || now - ct_tab[i].live > 400u) ct_tab[i].e = 0; else ct_apart(e, h, dx, dy, d, dt, cq, 0); continue; }   /* from here his line is set: the hero may step out of it */
        }
        else if (ct_tab[i].live) { ct_tab[i].e = 0; continue; }
        if (cr && !ct_tab[i].again && !ct_tab[i].live && now - ct_tab[i].t0 >= 350u && MEM32(e + 0x41Cu) == ct_tab[i].an) {   /* (CTREACH) the clip has not begun */
            uint32_t in = 0x14u, ty = 0u;
            ct_tab[i].again = 1; ++ct_again[cq]; MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); tt_gcall(0x00080410u, e, 1, &ty);
        }
        if (d <= 2.9f) { if (cto_on()) { if (!ct_tab[i].live) { aim_turn(e, h, dt, 9.0f); ++ct_near[cq]; } ct_apart(e, h, dx, dy, d, dt, cq, !ct_tab[i].live); } continue; }
        fx = MEMF(e + 0x70u); fy = MEMF(e + 0x74u); fl = sqrtf(fx * fx + fy * fy);
        if (!(fl > 1e-3f) || (fx * dx + fy * dy) < 0.5f * fl * d) {
            if (!aim_on() || !aimyaw_on()) { ++ct_n[cq][4]; ct_tab[i].e = 0; continue; }
            if (!ct_tab[i].turned) { ct_tab[i].turned = 1; ++ct_n[cq][6]; }
            aim_turn(e, h, dt, 9.0f); continue;
        }
        step = (cr && d > 3.6f ? 6.0f : 4.0f) * (float)dt / 1000.0f;
        if (step > d - 2.9f) step = d - 2.9f;
        if (ct_tab[i].moved + step > (cr ? 3.4f : 2.0f)) continue;
        if (!svbr_step(e, MEMF(h + 0xF0u), MEMF(h + 0xF4u), d, step, 2.9f)) { ++ct_n[cq][5]; ct_tab[i].e = 0; continue; }
        if (ct_tab[i].moved == 0.0f) ++ct_n[cq][1];
        ct_tab[i].moved += step;
    }
    if (now - log_t >= 10000u) {
        log_t = now;
        tt_dbg("[%s] t %u blows %u, closed in %u, weapon live within 3.6 u %u, farther %u, got away %u, blocked %u, turned after him %u, asked again %u, held apart %u, turned close by %u; %s %u\n", cq ? "CQCONTACT" : "SVCONTACT", now,
            ct_n[cq][0], ct_n[cq][1], ct_n[cq][2], ct_n[cq][3], ct_n[cq][4], ct_n[cq][5], ct_n[cq][6], ct_again[cq], ct_over[cq], ct_near[cq], cq ? "turns at 3.6-5 u" : "late lunges that struck", ct_far[cq]);
    }
}

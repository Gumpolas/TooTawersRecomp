/* The128ReBits mod, hits block 2: a blow that lands is felt (a playtest: "I have to look at the health to see he was hurt").
 * Every health a fighter loses in a round (whatever took it: the engine's weapon test, the old judge, an arrow, the assist)
 * gives, each with its own switch (TT_VS_NOFEEL: none of them):
 *  - TT_VS_NOHITSTOP: a hit-stop -- the world's time slowed to TT_VS_HITSTOPK (0.15) for TT_VS_HITSTOPMS (60 ms; a heavy
 *    blow, 12 per cent of his health or more, 1.6 times that), only when a person struck or was struck (TT_VS_HITSTOPALL: the
 *    CPU's blows among themselves too), not again within 120 ms of the last;
 *  - TT_VS_NODMGNUM: the health taken over his head, rising and fading in 0.9 s, in the striker's marker colour;
 *  - TT_VS_NOHITFLASH: his head marker white for 120 ms;
 *  - TT_VS_NOHITRUMBLE: his controller's motors (both, 140 ms; a heavy blow stronger, 220 ms), the striker's light one (90 ms),
 *    a person's only. TT_VS_FEELLOG: every one in the log (else the first 40). */
static int vs_feel_off(const char *sw) { return getenv("TT_VS_NOFEEL") || getenv(sw); }
static struct { uint32_t a; int hp, on; } vs_feel_hp[VS_MAXP];
static struct { int v, by, dmg, big; uint32_t t0; } vs_feel_num[8];
static uint32_t vs_feel_stop_t0, vs_feel_stop_ms, vs_feel_stop_end, vs_feel_flash_t[VS_MAXP], vs_feel_rum_end[VS_MAXP];
static unsigned vs_feel_n[4];   /* (the log: hits, hit-stops, numbers, rumbles) */
static uint32_t vs_feel_col(int s)   /* (a slot's head marker colour, ABGR, as coop_tags) */
{
    if (s >= 0 && s < 4 && !vs_oldcols()) return vs_mark_col(s);
    if (s == 0) return 0xFF2828FFu;
    if (s == 1) return vs10_p2col();   /* (B10a: blue in 2 vs 2) */
    return s >= 2 && s < 4 ? vs4_tag_col(s) : 0xFFFAFAFAu;
}
/* the world's time this frame (tt_frametime): 1, or the hit-stop's */
static float vs_feel_timek(void)
{
    uint32_t now;
    if (!vs_feel_stop_t0) return 1.0f;
    now = coop_now();
    if (!tt_vs_on() || now - vs_feel_stop_t0 >= vs_feel_stop_ms) { vs_feel_stop_t0 = 0; vs_feel_stop_end = now; return 1.0f; }
    return getenv("TT_VS_HITSTOPK") ? (float)atof(getenv("TT_VS_HITSTOPK")) : 0.15f;
}
static void vs_feel_rumble(int s, unsigned l, unsigned r, uint32_t ms, uint32_t now)
{
    extern void xbox_InputSetVibrationDeferred(tt_dword port, unsigned short l, unsigned short r);
    if (s < 0 || s > 3 || tt_vs_cpu(s) || vs_feel_off("TT_VS_NOHITRUMBLE")) return;
    xbox_InputSetVibrationDeferred((tt_dword)s, (unsigned short)l, (unsigned short)r);   /* (player 1 the port 0, players 2-4 their virtual pads 1-3, as sub_00169845) */
    vs_feel_rum_end[s] = (now + ms) | 1u; vs_feel_n[3]++;
}
static void vs_feel_hit(int v, int d, uint32_t now)
{
    int n = vs_nall(), by, big, i, old, hum; uint32_t f = vs_actor(v), mx = f >= 0x10000u ? MEM32(f + 0x300) : 0;
    by = vs_hurt_t[v] && now - vs_hurt_t[v] < 250u ? vs_hurt_by[v] : n == 2 ? 1 - v : -1;
    if (by == v || by >= n) by = -1;
    big = mx > 0 && mx < 100000u && (unsigned)d * 100u >= mx * 12u;
    vs_feel_n[0]++;
    if (!vs_feel_off("TT_VS_NODMGNUM")) {
        old = -1; for (i = 0; i < 8 && old < 0; i++) if (!vs_feel_num[i].t0) old = i;   /* (a free one, else the oldest) */
        if (old < 0) { old = 0; for (i = 1; i < 8; i++) if ((int32_t)(vs_feel_num[i].t0 - vs_feel_num[old].t0) < 0) old = i; }
        vs_feel_num[old].v = v; vs_feel_num[old].by = by; vs_feel_num[old].dmg = d; vs_feel_num[old].big = big; vs_feel_num[old].t0 = now | 1u; vs_feel_n[2]++; }
    if (!vs_feel_off("TT_VS_NOHITFLASH")) vs_feel_flash_t[v] = now | 1u;
    hum = !tt_vs_cpu(v) || (by >= 0 && !tt_vs_cpu(by));
    if (!vs_feel_off("TT_VS_NOHITSTOP") && (hum || getenv("TT_VS_HITSTOPALL")) && !vs_feel_stop_t0 && now - vs_feel_stop_end > 120u) {
        uint32_t ms = getenv("TT_VS_HITSTOPMS") ? (uint32_t)atoi(getenv("TT_VS_HITSTOPMS")) : 60u;
        if (ms > 400u) ms = 400u;
        if (ms) { vs_feel_stop_ms = big ? ms * 8u / 5u : ms; vs_feel_stop_t0 = now | 1u; vs_feel_n[1]++; } }
    vs_feel_rumble(v, big ? 52000u : 30000u, big ? 40000u : 22000u, big ? 220u : 140u, now);
    if (by >= 0) vs_feel_rumble(by, 0u, big ? 26000u : 16000u, 90u, now);
    { static int k; char bys[8]; snprintf(bys, sizeof bys, by >= 0 ? "P%d" : "?", by + 1);   /* (? : no blow of ours on him in the last 250 ms) */
      if (k++ < 40 || getenv("TT_VS_FEELLOG")) tt_dbg("[FEEL] t=%u P%d hit for %d by %s%s: stop %s, rumble %s\n", now, v + 1, d, bys, big ? " (heavy)" : "",
        vs_feel_stop_t0 == (now | 1u) ? "yes" : "no", (!tt_vs_cpu(v) || (by >= 0 && !tt_vs_cpu(by))) && !vs_feel_off("TT_VS_NOHITRUMBLE") ? "yes" : "no"); }
}
/* each frame, after the blows (vs4_frame): the health each fighter lost */
static void vs_feel_frame(uint32_t now)
{
    static int lround = -1; static uint32_t tl; int n = vs_nall(), v;   /* (2.0.4: players 3 and 4 too) */
    extern void xbox_InputSetVibrationDeferred(tt_dword port, unsigned short l, unsigned short r);
    if (!tt_vs_on()) return;
    for (v = 0; v < VS_MAXP; v++) {
        uint32_t f = v < n ? vs_actor(v) : 0; int hp = f >= 0x10000u ? (int32_t)MEM32(f + 0x2FC) : 0, d;
        if (vs_feel_rum_end[v] && (int32_t)(now - vs_feel_rum_end[v]) >= 0) { vs_feel_rum_end[v] = 0; xbox_InputSetVibrationDeferred((tt_dword)v, 0, 0); }
        if (!vs_feel_hp[v].on || f != vs_feel_hp[v].a || vs_state == 3 || !vs_have || lround != vs_round) { vs_feel_hp[v].a = f; vs_feel_hp[v].hp = hp; vs_feel_hp[v].on = 1; continue; }
        d = vs_feel_hp[v].hp - hp; vs_feel_hp[v].hp = hp;
        if (d > 0 && d < 100000 && f >= 0x10000u && !getenv("TT_VS_NOFEEL")) vs_feel_hit(v, d, now);
    }
    lround = vs_round;
    if (getenv("TT_VS_FEELLOG") && now - tl > 30000u) { tl = now; tt_dbg("[FEEL] so far: %u hits, %u hit-stops, %u numbers, %u rumbles\n", vs_feel_n[0], vs_feel_n[1], vs_feel_n[2], vs_feel_n[3]); }
}
/* a head marker's colour (coop_tags): white for a moment when he is hit */
static uint32_t vs_feel_tagcol(int w, uint32_t c)
{
    if (w < 0 || w >= VS_MAXP || !vs_feel_flash_t[w] || !tt_vs_on()) return c;
    if (coop_now() - vs_feel_flash_t[w] >= 120u) { vs_feel_flash_t[w] = 0; return c; }
    return 0xFFFAFAFAu;   /* (not the game's pure white: the HUD's own pieces are told by their colour, hud_is_own) */
}
/* the numbers (after the head markers, tt_coop_hud_pre): the template a HUD text element */
static void vs_feel_draw(uint32_t tmpl)
{
    static uint32_t el; extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    float pm[5], kk; int i; uint32_t now = coop_now();
    if (!tt_vs_on() || vs_feel_off("TT_VS_NODMGNUM") || tmpl < 0x10000u) return;
    if ((cq43_solo() && !getenv("TT_VS_CQOLDHUD")) ||
        (tt_vs_survival() && !getenv("TT_VS_SVOLDHUD"))) return;
    if (!el && !(el = xbox_ContiguousAlloc(8 * 0xDC, 16u))) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (i = 0; i < 8; i++) {
        uint32_t e = el + (uint32_t)i * 0xDC, a, age, col; float fx, fy, hx, hy; char t[16]; int al, wd;
        MEM8(e + 0x24) = 0;
        if (!vs_feel_num[i].t0) continue;
        age = now - vs_feel_num[i].t0; if ((int32_t)age < 0) age = 0;   /* (B10a: set on the game's thread after this frame's "now": dropped at once before) */
        if (age >= 900u) { vs_feel_num[i].t0 = 0; continue; }
        a = vs_actor(vs_feel_num[i].v); if (a < 0x10000u) continue;
        if (!coop_project(MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8) + 5.6f, &fx, &fy)) continue;
        fy -= 44.0f + 40.0f * (float)age / 900.0f; fx += (float)((i % 3) - 1) * 18.0f;   /* (over the head marker, rising; side by side when several) */
        if (fy < 124.0f) fy = 124.0f;   /* (under the swords, as the markers) */
        if (fx < 8.0f || fx > 632.0f || fy > 472.0f) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        al = age < 600u ? 255 : (int)(255u * (900u - age) / 300u);
        col = vs_feel_num[i].by >= 0 ? vs_feel_col(vs_feel_num[i].by) : vs_feel_col(vs_feel_num[i].v);
        wd = vs_feel_num[i].big ? 80 : 64;
        coop_el_copy(e, tmpl);
        MEM32(e + 8) = (uint32_t)(int32_t)(hx - (float)wd * 0.5f); MEM32(e + 0xC) = (uint32_t)(int32_t)(hy - 15.0f); MEM32(e + 0x10) = (uint32_t)wd; MEM32(e + 0x14) = 30;
        MEM32(e + 0x20) = (col & 0x00FFFFFFu) | ((uint32_t)al << 24);
        snprintf(t, sizeof t, vs_feel_num[i].big ? "-%d!" : "-%d", vs_feel_num[i].dmg);
        coop_el_text(e, t); MEM8(e + 0x24) = 1; coop_el_draw(e);
    }
}

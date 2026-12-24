/* B32. Included AFTER versus_survival.inc: observe its ledger, never mutate it. */
extern int tt_vs_sv32_vox(int event);

static int sv32_on(void)
{
    extern int tt_split_marks_views(void);
    return sv_on() && !tt_split_marks_views();
}

static int sv32_off(const char *key)
{
    const char *v = getenv(key);
    return v && atoi(v) == 1;
}

static int sv32_noaim(void)
{
    static int logged;
    if (!sv32_on()) { logged = 0; return 0; }
    if (!logged && getenv("TT_VS_SVLOG")) {
        tt_dbg("[SV32] aim blue off native untouched\n"); logged = 1;
    }
    return 1;
}

/* Bounded FIFO: preserve simultaneous start/boss/clear across the cooldown. */
static void sv32_events(uint32_t now)
{
    static unsigned level = ~0u;
    static int wave, state = -1, boss_seen, clear_seen, head, count;
    static uint32_t start;
    static struct { int event, wave; } queue[16];
    int events[3], n = 0, i, ret;
    if (!sv32_on() || sv_over) { level = ~0u; count = head = 0; state = -1; return; }
    if (level != coop_level_n || sv_wave < wave
        || (sv_wave == wave && vs_state == 0 && state != 0 && start != vs_round_t0)) {
        level = coop_level_n; wave = 0; state = -1; head = count = 0;
        boss_seen = clear_seen = 0;
    }
    if (sv_wave != wave) { wave = sv_wave; boss_seen = clear_seen = 0; }
    if (vs_state == 0 && (state != 0 || start != vs_round_t0)) events[n++] = 0;
    if (vs_state == 0 && sv_boss_e && sv_standing(sv_boss_e) && !boss_seen) {
        boss_seen = 1; events[n++] = 1;
    }
    if (vs_state == 1 && state == 0 && !sv_over && sv_need > 0
        && sv_kills >= sv_need && !sv_boss_required && !clear_seen) {
        clear_seen = 1; events[n++] = 2;
    }
    state = vs_state; start = vs_round_t0;
    if (sv32_off("TT_VS_SVNOVOX")) { head = count = 0; return; }
    for (i = 0; i < n; i++) {
        if (count == 16) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV32] vox queue full event %d wave %d\n", events[i], wave);
            continue;
        }
        queue[(head + count) % 16].event = events[i];
        queue[(head + count) % 16].wave = wave; count++;
    }
    if (!count) return;
    ret = tt_vs_sv32_vox(queue[head].event);
    if (ret < 0) return; /* eight-second cooldown, including failed attempts */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV32] vox event %s wave %d result %d t %u\n",
        queue[head].event == 0 ? "start" : queue[head].event == 1 ? "boss" : "clear",
        queue[head].wave, ret, now);
    head = (head + 1) % 16; count--;
}

static void sv32_box(uint32_t el, uint32_t box, int x, int y, int w, int h, uint32_t col)
{
    coop_el_copy(el, box);
    MEM32(el + 8) = (uint32_t)x; MEM32(el + 0xC) = (uint32_t)y;
    MEM32(el + 0x10) = (uint32_t)w; MEM32(el + 0x14) = (uint32_t)h;
    MEM32(el + 0x20) = col; MEM8(el + 0x24) = 1;
    coop_el_draw(el);
}

/* (F9A) the loot on the ground: its name over it, in its colour (blinking its last 6 s); the wave's last 3 orcs: a red V */
static void sv9_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]);
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t els; static int tried;
    uint32_t now = coop_now(), p1 = coop_first_char;
    float pm[5], kk; int i, n = 0;
    if (!sv9_on() || !sv_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    if (!tried) { tried = 1; els = xbox_ContiguousAlloc(10u * 0xDCu, 16u); }
    if (!els) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (i = 0; i < sv9_nd && n < 10; i++) {
        float fx, fy, hx, hy, dx = sv9_drop[i].p[0] - MEMF(p1 + 0xF0), dy = sv9_drop[i].p[1] - MEMF(p1 + 0xF4);
        uint32_t age = (int32_t)(now - sv9_drop[i].t) < 0 ? 0u : now - sv9_drop[i].t, el;   /* (DROPLIFE) */
        if (dx * dx + dy * dy > 50.0f * 50.0f) continue;
        if (age >= SV9_LIFE - 6000u && ((now / 200u) & 1u)) continue;   /* (about to go) */
        if (!coop_project(sv9_drop[i].p[0], sv9_drop[i].p[1], sv9_drop[i].p[2] + 1.5f, &fx, &fy)) continue;
        if (!(fx >= 30.0f && fx <= 610.0f && fy >= 20.0f && fy <= 460.0f)) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        el = els + (uint32_t)n++ * 0xDCu;
        coop_el_copy(el, tmpl);
        MEM32(el + 8) = (uint32_t)(int32_t)(hx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
        MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = sv9_col(sv9_drop[i].kind);
        coop_el_text(el, sv9_name(sv9_drop[i].kind)); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
    if (sv26_on() && sv_need > sv_kills && sv_need - sv_kills <= 3 && !sv32_off("TT_VS_SVNOLAST")) {
        sv26_enemy26 *s; int m = 0;
        for (s = sv26_enemies26; s && n < 10 && m < 3; s = s->next) {
            float fx, fy, hx, hy; uint32_t el;
            if (!coop_va_ok(s->e, 0x500u) || !sv26_active(s->e)) continue;
            if (!coop_project(MEMF(s->e + 0xF0), MEMF(s->e + 0xF4), MEMF(s->e + 0xF8) + 7.5f, &fx, &fy)) continue;
            if (!(fx >= 20.0f && fx <= 620.0f && fy >= 20.0f && fy <= 460.0f)) continue;
            hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
            el = els + (uint32_t)n++ * 0xDCu; m++;
            coop_el_copy(el, tmpl);
            MEM32(el + 8) = (uint32_t)(int32_t)(hx - 20.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 15.0f);
            MEM32(el + 0x10) = 40u; MEM32(el + 0x14) = 30u;
            MEM32(el + 0x20) = (now / 300u) & 1u ? 0xFF3030FFu : 0x903030FFu;   /* red (ABGR), blinking */
            coop_el_text(el, "V"); MEM8(el + 0x24) = 1; coop_el_draw(el);
        }
    }
}

/* (SV13D) the boss marked over his head while in view (up to 80 u): "JEFE 80%", gold; red blinking once enraged.
 * Before, only a gold frame on his small bar within 18 u told him apart -- the same as any elite. TT_VS_OLDSV13D=1: off */
static void sv13_boss_tag(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]);
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el, lastlog; static int tried;
    uint32_t e = sv_boss_e, p1 = coop_first_char, now = coop_now();
    float pm[5], kk, fx, fy, hx, hy, dx, dy; int pct; char t[32];
    if (getenv("TT_VS_OLDSV13D") || !sv_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    if ((pct = sv42_boss_percent()) < 0 || !coop_va_ok(e, 0x500u) || !sv_standing(e) || !coop_va_ok(p1, 0x500u)) return;
    dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4);
    if (!(dx * dx + dy * dy <= 80.0f * 80.0f)) return;
    if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 8.5f, &fx, &fy)) return;
    if (!(fx >= 40.0f && fx <= 600.0f && fy >= 20.0f && fy <= 460.0f)) return;
    if (!tried) { tried = 1; el = xbox_ContiguousAlloc(0xDCu, 16u); }
    if (!el) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    if (hy < 96.0f && !getenv("TT_VS_OLDFIN2")) hy = 96.0f;   /* (FIN2) never over the health swords at the top */
    snprintf(t, sizeof t, tt_mode_text("BOSS %d%%", "JEFE %d%%"), pct);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 14.0f);
    MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 28u;
    MEM32(el + 0x20) = sv42_boss_rage && ((now / 250u) & 1u) ? 0xFF3030FFu : 0xFF40C0FFu;   /* ABGR: red / gold */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
    if (getenv("TT_VS_SVLOG") && now - lastlog >= 5000u) { lastlog = now; tt_dbg("[SV13D] boss tag %08X %d%% at %.0f %.0f\n", e, pct, hx, hy); }
}

static void sv32_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]);
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t elements, lastlog;
    static int tried;
    uint32_t now = coop_now(), p1 = coop_first_char;
    /* COOP_P1SWORD is defined later in manual.c; same box as vs_res_box. */
    const uint32_t box = 0x4A0398u + 7u * 0xDCu;
    sv26_enemy26 *s;
    float pm[5], kk;
    int n = 0;
    sv32_events(now);
    if (!sv32_on()) return;
    if (sv_over || vs_state != 0 || tmpl < 0x10000u || sv32_off("TT_VS_SVNOBARS")
        || !sv26_on() || !coop_va_ok(p1, 0x500u)) goto report;
    if (!tried) { tried = 1; elements = xbox_ContiguousAlloc(12u * 0xDCu, 16u); }
    if (!elements) goto report;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    {   /* (F8C) the 6 nearest within 18 u, not the first 6 of the ledger */
    static uint32_t pick[6]; float pd[6]; int np = 0, f8c = !getenv("TT_VS_OLDF8C"), k, i8c = 0;
    if (f8c) {
        for (s = sv26_enemies26; s; s = s->next) {
            float ex, ey, ez, d2;
            if (!coop_va_ok(s->e, 0x500u) || !sv26_active(s->e)) continue;
            ex = MEMF(s->e + 0xF0) - MEMF(p1 + 0xF0); ey = MEMF(s->e + 0xF4) - MEMF(p1 + 0xF4); ez = MEMF(s->e + 0xF8) - MEMF(p1 + 0xF8);
            d2 = ex * ex + ey * ey + ez * ez;
            if (!(d2 <= 324.0f)) continue;
            if (np < 6) { pick[np] = s->e; pd[np++] = d2; continue; }
            for (k = 0, i8c = 0; k < 6; k++) if (pd[k] > pd[i8c]) i8c = k;
            if (d2 < pd[i8c]) { pick[i8c] = s->e; pd[i8c] = d2; }
        }
    }
    for (s = sv26_enemies26; s && n < 6; s = s->next) {
        uint32_t e = s->e, el;
        int32_t hp, mx;
        float dx, dy, dz, fx, fy, hx, hy, ratio;
        int x, y, width;
        if (f8c) { for (k = 0; k < np && pick[k] != e; k++) {} if (k >= np) continue; }
        if (!coop_va_ok(e, 0x500u) || !sv26_active(e)) continue;
        hp = (int32_t)MEM32(e + 0x2FC); mx = (int32_t)MEM32(e + 0x300);
        if (hp <= 0 || mx <= 0) continue;
        dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0);
        dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4);
        dz = MEMF(e + 0xF8) - MEMF(p1 + 0xF8);
        if (!(dx * dx + dy * dy + dz * dz <= (f8c ? 324.0f : 225.0f))) continue;
        if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 5.6f, &fx, &fy)) continue;
        /* Positive tests also reject NaN; keep the full bar inside the view. */
        if (!(fx >= 24.0f && fx <= 616.0f && fy >= 16.0f && fy <= 464.0f)) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        ratio = (float)hp / (float)mx; if (ratio > 1.0f) ratio = 1.0f;
        width = (int)(40.0f * ratio + 0.5f); if (width < 1) width = 1;
        x = (int)hx - 22; y = (int)hy - 10;
        el = elements + (uint32_t)n * 2u * 0xDCu;
        sv32_box(el, box, x, y, 44, 7, !getenv("TT_VS_OLDF8E") && sv_find(e) >= 0 && sv_f[sv_find(e)].elite ? F8J_COL(0xFF40C0FFu) : 0xD8080A10u);   /* (F8E) an elite: gold (F8J: ABGR) */
        sv32_box(el + 0xDCu, box, x + 2, y + 2, width, 3,
            !f8c || ratio > 0.5f ? 0xFF40FF80u : ratio > 0.25f ? F8J_COL(0xFF40D0FFu) : F8J_COL(0xFF4040FFu));   /* (F8C) green, yellow, red (F8J: ABGR) */
        sv9f_label(e, x, y, n, tmpl);   /* (F9F) the elite's trait */
        svcl_label(e, x, y, n, tmpl);   /* (SVCLASS) the orc's class */
        n++;
    }
    }
report:
    sv13_boss_tag(tmpl);   /* (SV13D) */
    if (getenv("TT_VS_SVLOG") && now - lastlog >= 5000u) {
        lastlog = now; tt_dbg("[SV32] bars %d\n", n);
    }
}

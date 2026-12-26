/* IA nativa (2026-11-30), from out/INFORME_IA_NATIVA_PARA_CLAUDE_CODE_20261130.md.
 *
 * IA1  0x53C50 (@ObjectGoto / chase an actor) and 0x53CC0 (@GotoPoint) flag the running type-8 order of the
 *      same brain with 0x40 (canceled) before queuing the new one, even with the same target or the same
 *      coordinates. Survival re-sent the chase from seven places, so an orc's walk was thrown away again and
 *      again. ia1_chase keeps a live order with the same hero while it makes progress.
 *      TT_VS_OLDIA1=1: the old re-sends.
 * IA2  @SpawnAnObject (0x930F0) only queues OnSpawn; when the queue runs, 0x85340 -> 0x80E50 clears the brain's
 *      target (0x53AE0) and refills the health, and the APPEAR callback may put back a campaign leader
 *      (a waypoint, the barricade). A target or an order given on the admission tick is lost. ia2_note
 *      remembers the admission; ia2_tick, 120 ms / 700 ms / 1.5 s later, puts the target back, drops a leader
 *      that is not a character and refills the arrows (OnSpawn does not: word +0x304, max +0x306).
 *      ia2_recent lets the order dedupes (IA1, CQ14O, cq_engage) re-send inside that window.
 *      TT_VS_OLDIA2=1: off.
 * IA3  (versus_conquest*.inc) the march goes to an approach cell with a walk both ways inside the capture circle,
 *      not to the centre; two bases moved to cells with a walk to every flag. TT_VS_OLDIA3=1: off.
 * Log: [IA1] [IA2] [IA3] with TT_VS_SVLOG or TT_VS_CQLOG (or TT_VS_IALOG). */
static int ia_log(void) { return getenv("TT_VS_IALOG") || getenv("TT_VS_SVLOG") || getenv("TT_VS_CQLOG"); }
static int ia_is_char(uint32_t a)
{
    int i;
    if (a < 0x10000u) return 0;
    if (a == coop_first_char || a == coop_p2) return 1;
    for (i = 0; i < coop_nchars; ++i) if (coop_chars[i] == a) return 1;
    return 0;
}

/* ---------------- IA1 ---------------- */
#define IA1_N 512
static struct { uint32_t c, e, hero, at, op; float from[3]; } ia1_tab[IA1_N];
static unsigned ia1_kept, ia1_sent, ia1_tlog;
static int ia2_recent(uint32_t e, uint32_t now);

/* ---------------- IA4 ---------------- */
/* IA4  An archer (arrows left: word +0x304, max +0x306) chased into melee never shoots: its brain's MOVEOUT walks to a
 *      fire point and only aims on ARRIVED, and every chase cancels that walk. With the target 3-25 u away, in sight
 *      and less than 8 u above/below, the archer only gets the target and our own running chase is stopped; it
 *      shoots from where it is. Farther or out of sight it walks as before. TT_VS_OLDIA4=1: off.
 * (A9AR, versus_conquest.inc, defined later in this translation unit) g3_window_open(e, rival): 1 while Conquest's
 * own ia_cq_hold has had e's rival 3-8 u with no hit for 6 s and opened its 8 s movement window. When it is open,
 * IA4 below must not re-hold the archer in place: both layers have to agree, or N releasing it is undone here the
 * moment anything calls ia1_chase on the same pair. Off outside Conquest and under TT_VS_OLDG3A/TT_VS_OLDA9AR. */
static int g3_window_open(uint32_t e, uint32_t rival);
static unsigned ia4_held, ia4_stopped;
static int ia4_archer(uint32_t e)
{
    uint32_t w;
    if (getenv("TT_VS_OLDIA4") || !coop_va_ok(e, 0x500u)) return 0;
    w = MEM32(e + 0x304u);
    if (!((w >> 16) && (w >> 16) <= 5000u && (w & 0xFFFFu))) return 0;
    if (!getenv("TT_VS_OLDG3C")) {   /* (G3C) ammo alone is not a bow: Amon Hen's Uruk-hai (and the Rohan copies of Uruk01)
         * carry some, so IA4 held every soldier 3-25 u off its rival -- in pairs, face to face, no blow for a minute (G3T,
         * bots g3t_conqah) -- and stopped their chase of the hero at 25 u. Only a real archer (its name says so) or
         * Legolas holds to shoot; the rest close in. TT_VS_OLDG3C=1: any ammo, as before */
        const char *n = coop_nm(e); char b[40]; int i;
        for (i = 0; i < 39 && n[i]; i++) b[i] = (char)(n[i] | 0x20); b[i] = 0;
        if (!strstr(b, "archer") && !strstr(b, "legolas")) {
            static uint32_t seen[64]; static int ns; static unsigned lg;
            for (i = 0; i < ns && seen[i] != e; i++) {}
            if (i == ns && ns < 64) { seen[ns++] = e; if (lg++ < 40) tt_dbg("[G3C] %s %08X: ammo %u/%u but no bow, not held as an archer\n", n, e, w & 0xFFFFu, w >> 16); }
            return 0;
        }
    }
    return 1;
}
static int ia4_in_range(uint32_t e, uint32_t t)
{
    float ex, ey, ez, dx, dy, dz, d2;
    if (!ia4_archer(e) || !coop_va_ok(t, 0x500u) || (int32_t)MEM32(t + 0x2FCu) <= 0) return 0;
    ex = MEMF(e + 0xF0u); ey = MEMF(e + 0xF4u); ez = MEMF(e + 0xF8u);
    dx = MEMF(t + 0xF0u) - ex; dy = MEMF(t + 0xF4u) - ey; dz = MEMF(t + 0xF8u) - ez;
    d2 = dx * dx + dy * dy;
    if (d2 < 9.0f || d2 > 625.0f || fabsf(dz) > 8.0f) return 0;
    return vs_ray(ex, ey, ez + 1.5f, MEMF(t + 0xF0u), MEMF(t + 0xF4u), MEMF(t + 0xF8u) + 1.2f) >= 0.97f;
}

static int ia1_live(uint32_t c, uint32_t e)
{
    uint32_t op = MEM32(c + 8u);
    return coop_va_ok(op, 0x1Cu) && !(MEM32(op) & 0x40u) && (MEM32(op) & 0x3Fu) == 8u
        && MEM32(op + 8u) == e && MEM32(op + 0x18u) == c;
}

static int ia1_slot(uint32_t c, int make)
{
    int i, free_slot = -1, old = 0; uint32_t now = coop_now(), oldest = 0;
    for (i = 0; i < IA1_N; ++i) {
        if (ia1_tab[i].c == c) return i;
        if (!ia1_tab[i].c) { if (free_slot < 0) free_slot = i; }
        else if (now - ia1_tab[i].at > oldest) { oldest = now - ia1_tab[i].at; old = i; }
    }
    if (!make) return -1;
    if (free_slot < 0) free_slot = old;
    memset(&ia1_tab[free_slot], 0, sizeof ia1_tab[free_slot]);
    ia1_tab[free_slot].c = c;
    return free_slot;
}

/* Chase the hero (type-8 order on an actor). alert: the 0x55C70 input 8 first, as every old caller did.
 * Returns 1 sent, 2 kept (the running order already goes to this hero and is making progress). */
/* 1: the running chase of this brain already goes to this hero, is younger than 6 s and is making progress (or is
 * younger than 1.5 s): re-sending it would only cancel it. */
static int ia1_keep(uint32_t c, uint32_t e, uint32_t hero)
{
    uint32_t now = coop_now();
    int i = ia1_slot(c, 0);
    if (ia4_in_range(e, hero) && !g3_window_open(e, hero)) return 0;   /* (IA4) the caller goes on to ia1_chase, which holds
        * the archer, unless (A9AR) Conquest's movement window is open for this pair: fall through to the normal dedupe below */
    if (!getenv("TT_VS_OLDIA1") && i >= 0 && ia1_tab[i].e == e && ia1_tab[i].hero == hero
        && now - ia1_tab[i].at < 6000u && ia1_live(c, e) && MEM32(c + 0x98u) == hero && !ia2_recent(e, now)) {
        float dx = MEMF(e + 0xF0u) - ia1_tab[i].from[0], dy = MEMF(e + 0xF4u) - ia1_tab[i].from[1];
        if (tt_vs_survival() && !getenv("TT_VS_OLDSVDIR")) {   /* (SVDIR) only coming closer counts: circling is moving too */
            float fx = ia1_tab[i].from[0] - MEMF(hero + 0xF0u), fy = ia1_tab[i].from[1] - MEMF(hero + 0xF4u);
            float nx = MEMF(e + 0xF0u) - MEMF(hero + 0xF0u), ny = MEMF(e + 0xF4u) - MEMF(hero + 0xF4u);
            float d0 = sqrtf(fx * fx + fy * fy), d1 = sqrtf(nx * nx + ny * ny);
            dx = d0 - d1; dy = 0.0f; if (dx < 0.0f) dx = 0.0f;
            if (d1 <= 3.0f) dx = 1.0f;
        }
        if (now - ia1_tab[i].at < 1500u || dx * dx + dy * dy >= 1.0f) {
            ++ia1_kept;
            if (ia_log() && now - ia1_tlog >= 3000u) { ia1_tlog = now; tt_dbg("[IA1] t %u chase kept %u sent %u (last e %08X hero %08X age %u)\n", now, ia1_kept, ia1_sent, e, hero, now - ia1_tab[i].at); }
            return 1;
        }
    }
    return 0;
}

static void ia1_forget(uint32_t c) { int i = ia1_slot(c, 0); if (i >= 0) ia1_tab[i].at = coop_now() - 7000u; }   /* (SVDIR) the next chase is sent */
static int svpmx_hold(uint32_t e);   /* (SVPMX) versus_survival.inc */
static int ia1_chase(uint32_t c, uint32_t e, uint32_t hero, int alert, uint32_t side)
{
    uint32_t now = coop_now(), in8 = 8u, mv[6];
    int i; int a9ar_open = g3_window_open(e, hero);   /* (A9AR) Conquest only; always 0 elsewhere or under the old switches */
    if (ia4_in_range(e, hero) && !a9ar_open) {   /* (IA4) shoot from here */
        uint32_t h = hero, op = MEM32(c + 8u);
        if (MEM32(c + 0x98u) != hero) tt_gcall(0x00053F20u, c, 1, &h);
        i = ia1_slot(c, 0);
        if (i >= 0 && ia1_tab[i].op == op && ia1_live(c, e)) { MEM32(op) |= 0x40u; ia1_tab[i].op = 0; ++ia4_stopped; }   /* only our own chase */
        if (!(ia4_held++ & 63u) && ia_log()) tt_dbg("[IA4] t %u archer %08X holds and shoots at %08X (held %u, chases stopped %u)\n", now, e, hero, ia4_held, ia4_stopped);
        return 2;
    }
    if (tt_vs_survival() && svpmx_hold(e)) return 2;   /* (SVPMX) walking to a pathmap seam: his move order stays */
    if (ia1_keep(c, e, hero)) return 2;
    /* (A9AR) the window is open and there is no live order yet for this pair: this is the one reposition attempt --
     * a normal chase/goto order (transitable by the engine's own pathing), not a forced cancel of anything running.
     * ia1_keep's dedupe above (age < 6 s or < 1 u progress) is what keeps it to a single attempt per window. */
    if (a9ar_open && ia_log()) { static unsigned lg; if (lg++ < 24) tt_dbg("[A9AR] t %u archer %08X moves toward %08X instead of holding (window open)\n", now, e, hero); }
    mv[0] = hero; mv[1] = 0; mv[2] = 0; mv[3] = 0x40000000u; mv[4] = side; mv[5] = 0;
    if (alert) tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
    tt_gcall(0x00053C50u, c, 6, mv);
    i = ia1_slot(c, 1);
    ia1_tab[i].e = e; ia1_tab[i].hero = hero; ia1_tab[i].at = now; ia1_tab[i].op = MEM32(c + 8u);
    ia1_tab[i].from[0] = MEMF(e + 0xF0u); ia1_tab[i].from[1] = MEMF(e + 0xF4u); ia1_tab[i].from[2] = MEMF(e + 0xF8u);
    ++ia1_sent;
    return 1;
}

/* ---------------- IA2 ---------------- */
#define IA2_N 160
static struct { uint32_t e, name, hero, t0; int step; } ia2_q[IA2_N];
static unsigned ia2_fixtarget, ia2_fixleader, ia2_fixammo, ia2_logs;
static uint32_t ia2_last;

static void ia2_note(uint32_t e, uint32_t hero)
{
    int i, slot = -1; uint32_t now = coop_now(), oldest = 0;
    if (getenv("TT_VS_OLDIA2") || e < 0x10000u) return;
    for (i = 0; i < IA2_N; ++i) {
        if (ia2_q[i].e == e) { slot = i; break; }
        if (!ia2_q[i].e) { if (slot < 0 || ia2_q[slot].e) slot = i; }
        else if ((slot < 0 || ia2_q[slot].e) && now - ia2_q[i].t0 > oldest) { oldest = now - ia2_q[i].t0; slot = i; }
    }
    if (slot < 0) return;
    ia2_q[slot].e = e; ia2_q[slot].name = MEM32(e + 0x18u); ia2_q[slot].hero = hero;
    ia2_q[slot].t0 = now ? now : 1u; ia2_q[slot].step = 0;
}

static int ia2_recent(uint32_t e, uint32_t now)
{
    int i;
    if (getenv("TT_VS_OLDIA2")) return 0;
    for (i = 0; i < IA2_N; ++i)
        if (ia2_q[i].e == e && now - ia2_q[i].t0 < 1500u) return 1;
    return 0;
}

static void ia2_fix(int k, uint32_t now)
{
    uint32_t e = ia2_q[k].e, c = MEM32(e + 0x494u), hero = ia2_q[k].hero, leader;
    if (!coop_va_ok(e, 0x500u) || MEM32(e + 0x18u) != ia2_q[k].name
        || (int32_t)MEM32(e + 0x2FCu) <= 0 || (MEM32(e + 0x49Cu) & 0x40u)) { ia2_q[k].e = 0; return; }
    if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) return;
    if (ia2_q[k].step == 0) {   /* arrows: OnSpawn refills the health, not +0x304 (max at +0x306) */
        uint32_t w = MEM32(e + 0x304u), cur = w & 0xFFFFu, max = w >> 16;
        if (max && max <= 5000u && cur < max) { MEM32(e + 0x304u) = (w & 0xFFFF0000u) | max; ++ia2_fixammo; }
    }
    leader = MEM32(c + 0xB4u);
    if (!getenv("TT_VS_IA2NOLEAD") && leader && leader != hero && !ia_is_char(leader) && hero && coop_va_ok(hero, 0x500u) && coop_va_ok(leader, 0x130u)) {
        /* the APPEAR callback's campaign leader (waypoint, barricade). 0x54C00 reads [leader+0x124]: never 0, the hero instead */
        uint32_t h = hero;
        tt_gcall(0x00054C00u, c, 1, &h);
        ++ia2_fixleader;
        if (ia_log() && ia2_logs < 80u) { ++ia2_logs; tt_dbg("[IA2] t %u e %08X campaign leader %08X -> hero %08X (step %d)\n", now, e, leader, hero, ia2_q[k].step); }
    }
    if (hero && coop_va_ok(hero, 0x500u) && (int32_t)MEM32(hero + 0x2FCu) > 0 && MEM32(c + 0x98u) != hero) {
        uint32_t alert[4] = { hero, 0x42C80000u, 1u, 0x41200000u };
        tt_gcall(0x00053F20u, c, 1, &hero);
        tt_gcall(0x00054410u, c, 4, alert);
        ia1_chase(c, e, hero, 1, 1u);
        ++ia2_fixtarget;
        if (ia_log() && ia2_logs < 80u) { ++ia2_logs; tt_dbg("[IA2] t %u e %08X target %08X put back after OnSpawn (step %d, age %u)\n", now, e, hero, ia2_q[k].step, now - ia2_q[k].t0); }
    }
}

static void ia6_tick(uint32_t now);
static void ia2_tick(uint32_t now)
{
    static const uint32_t at[3] = { 120u, 700u, 1500u };
    int i;
    ia6_tick(now);   /* (IA6) */
    if (getenv("TT_VS_OLDIA2") || now == ia2_last) return;
    ia2_last = now;
    for (i = 0; i < IA2_N; ++i) {
        uint32_t age;
        if (!ia2_q[i].e) continue;
        age = now - ia2_q[i].t0;
        if (age > 10000u) { ia2_q[i].e = 0; continue; }
        if (ia2_q[i].step < 3 && age >= at[ia2_q[i].step]) {
            ia2_fix(i, now);
            if (ia2_q[i].e && ++ia2_q[i].step >= 3) ia2_q[i].e = 0;
        }
    }
    { static uint32_t lt; if (ia_log() && now - lt >= 10000u) { lt = now;
        tt_dbg("[IA2] t %u targets put back %u, campaign leaders dropped %u, arrows refilled %u; IA1 chase kept %u sent %u\n",
            now, ia2_fixtarget, ia2_fixleader, ia2_fixammo, ia1_kept, ia1_sent); } }
}

/* ---------------- IA6 ---------------- */
/* IA6  Three engine rules only ever served P1 (INFORME_IA_NATIVA):
 *      - the 15 u bubble (float 0x43B1C8, set at 0x97DDA): inside it a candidate of the attacker's own team scores x0.1
 *        (0x58A99), so soldiers near P1 ignore each other; 0 turns it off (the test skips when distance >= radius);
 *      - the attacker budget (float 0x1B0C60, 1.0, checked at 0x59663 against the summed +0x36C weights): one swing
 *        at a time; TT_VS_IA6BUDGET (4);
 *      - P1's engager limit (P1 +0x370, read at 0x53B4A / 0x5A479): TT_VS_IA6ENGAGE (6) at least.
 *      Only while Survival / Conquest tick; a level load writes the game's values back. TT_VS_OLDIA6=1: off. */
static void ia6_tick(uint32_t now)
{
    static float budget = -1.0f; static int engage = -1; static uint32_t logged;
    uint32_t p1;
    if (getenv("TT_VS_OLDIA6")) return;
    if (budget < 0.0f) {
        const char *s = getenv("TT_VS_IA6BUDGET"), *g = getenv("TT_VS_IA6ENGAGE");
        budget = s ? (float)atof(s) : 4.0f; if (budget < 1.0f) budget = 1.0f; if (budget > 64.0f) budget = 64.0f;
        engage = g ? atoi(g) : 6; if (engage < 1) engage = 1; if (engage > 32) engage = 32;
    }
    if (MEMF(0x43B1C8u) != 0.0f) MEMF(0x43B1C8u) = 0.0f;
    if (MEMF(0x1B0C60u) < budget) MEMF(0x1B0C60u) = budget;
    p1 = MEM32(0x43B15Cu);
    if (coop_va_ok(p1, 0x400u) && (int32_t)MEM32(p1 + 0x370u) < engage) MEM32(p1 + 0x370u) = (uint32_t)engage;
    if (!logged || now - logged >= 30000u) { logged = now | 1u;
        if (ia_log()) tt_dbg("[IA6] t %u bubble %.1f budget %.1f P1 engagers %d\n", now, MEMF(0x43B1C8u), MEMF(0x1B0C60u),
            coop_va_ok(p1, 0x400u) ? (int32_t)MEM32(p1 + 0x370u) : -1); }
}

/* ---------------- IA8 ---------------- */
/* IA8  A soldier whose brain target (+0x98) is not a character - the Courtyard's escuderos get BarricadeTargetMelee2,
 *      a @SetDamageProxy stand-in, and swing at the air - gets a real one: in Survival the nearer hero, in Conquest
 *      the nearest rival (versus_conquest_b48_nav.inc). Every 500 ms. TT_VS_OLDIA8=1: off. */
static unsigned ia8_fixed, ia8_logs;
static int ia8_bad_target(uint32_t c, uint32_t *was)
{
    uint32_t t = MEM32(c + 0x98u);
    *was = t;
    if (!t || ia_is_char(t)) return 0;
    if (!coop_va_ok(t, 0x20u)) return 0;
    return MEM32(t) != 0x1741C0u;   /* a character of a class the lists missed is left alone */
}
static int ia8_alive(uint32_t e)
{
    return coop_va_ok(e, 0x500u) && (int32_t)MEM32(e + 0x2FCu) > 0 && !(MEM32(e + 0x49Cu) & 0x40u) && !(MEM32(e + 0x110u) & 0x200000u);
}
/* Target, alert, leader and chase on t. */
static void ia8_retarget(uint32_t c, uint32_t e, uint32_t t, uint32_t was, uint32_t now)
{
    uint32_t alert[4] = { t, 0x42C80000u, 1u, 0x41200000u }, h = t, leader = MEM32(c + 0xB4u);
    tt_gcall(0x00053F20u, c, 1, &h);
    tt_gcall(0x00054410u, c, 4, alert);
    if (!getenv("TT_VS_IA2NOLEAD") && leader && !ia_is_char(leader) && coop_va_ok(leader, 0x130u)) { h = t; tt_gcall(0x00054C00u, c, 1, &h); }
    ia1_chase(c, e, t, 1, 1u);
    ++ia8_fixed;
    if (ia_log() && ia8_logs < 60u) { ++ia8_logs; tt_dbg("[IA8] t %u e %s %08X target %08X (not a character) -> %08X (fixed %u)\n", now, coop_nm(e), e, was, t, ia8_fixed); }
}
static void ia8_sv_tick(uint32_t now)
{
    static uint32_t last;
    int i; uint32_t side;
    if (getenv("TT_VS_OLDIA8") || now - last < 500u || !coop_va_ok(coop_first_char, 0x500u)) return;
    last = now;
    side = MEM32(coop_first_char + 0x114u);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], c, was, hero = 0; float best = 1e30f; int k;
        if (e == coop_first_char || e == coop_p2 || !ia8_alive(e) || MEM32(e + 0x114u) == side) continue;
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || !ia8_bad_target(c, &was)) continue;
        for (k = 0; k < 2; ++k) {
            uint32_t h = k ? coop_p2 : coop_first_char; float dx, dy;
            if (!h || (k && h == coop_first_char) || !ia8_alive(h)) continue;
            dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u);
            if (dx * dx + dy * dy < best) { best = dx * dx + dy * dy; hero = h; }
        }
        if (hero) ia8_retarget(c, e, hero, was, now);
    }
}

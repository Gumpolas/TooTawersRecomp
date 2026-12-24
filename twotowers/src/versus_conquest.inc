#if 0 /* B44 archive: rejected B41/fix1/B42/B43 systems, preserved verbatim. */
/* (The128ReBits v2, B27) Conquista fase 1: motor de batalla;
 * off unless TT_VS_CONQUEST=1. */

static int cq_on(void)
{
    extern int tt_vs_conquest(void); const char *s = getenv("TT_VS_CONQUEST");   /* (B28: or the main menu's Conquest) */
    return s ? atoi(s) == 1 : tt_vs_on() && tt_vs_conquest();
}

static int cq43_solo(void)
{
    return cq_on() && !getenv("TT_VS_CQDUEL");
}

static int cq_alive(uint32_t e)
{
    return e >= 0x10000u && coop_va_ok(e, 0x500u)
        && (int32_t)MEM32(e + 0x2FCu) > 0
        && !(MEM32(e + 0x49Cu) & 0x40u)
        && !(MEM32(e + 0x110u) & 0x200000u);
}

/* Side 0: villain soldiers; side 1: ally soldiers. */
static int cq_soldier(uint32_t e, int side)
{
    return e != coop_first_char && e != coop_p2 && cq_alive(e)
        && (side ? (MEM32(e + 0x114u) == 2u || MEM32(e + 0x114u) == 23u) : MEM32(e + 0x114u) == 3u);
}

static float cq_distance2(uint32_t e, uint32_t t)
{
    float dx = MEMF(e + 0xF0u) - MEMF(t + 0xF0u);
    float dy = MEMF(e + 0xF4u) - MEMF(t + 0xF4u);
    return dx * dx + dy * dy;
}

static uint32_t cq_nearest(uint32_t e, int side, float *distance2)
{
    uint32_t target = 0;
    float best = 0.0f;
    int i;
    if (!side && coop_first_char != coop_p2 && cq_alive(coop_first_char)) {
        target = coop_first_char;
        best = cq_distance2(e, target);
    }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t t = coop_chars[i];
        if (cq_soldier(t, !side)) {
            float d = cq_distance2(e, t);
            if (!target || d < best) { target = t; best = d; }
        }
    }
    *distance2 = best;
    return target;
}

static struct { uint32_t actor, target, time; } cq_orders[256];

static int cq_engage(uint32_t e, uint32_t t, uint32_t now)
{
    uint32_t c = MEM32(e + 0x494u);
    int i, slot = -1;
    uint32_t oldest = 0;
    if (!coop_va_ok(c, 0x240u) || (MEM32(c) & 0x68000u)) return 0;
    for (i = 0; i < 256; ++i) {
        if (cq_orders[i].actor == e) {
            if (now - cq_orders[i].time < 4000u
                && (cq_orders[i].target == t || MEM32(c + 0x98u) == t)) return 0;
            slot = i;
            break;
        }
        if (!cq_orders[i].actor) {
            if (slot < 0 || cq_orders[slot].actor) slot = i;
        } else if ((slot < 0 || cq_orders[slot].actor)
                   && now - cq_orders[i].time >= 4000u
                   && (slot < 0 || now - cq_orders[i].time > oldest)) {
            slot = i;
            oldest = now - cq_orders[i].time;
        }
    }
    /* Preserve recent history if more than 256 distinct actors rotate in. */
    if (slot < 0) return 0;
    {
        uint32_t alert[4] = { t, 0x42C80000u, 1u, 0x41200000u }, in8 = 8u;
        uint32_t mv[6] = { t, 0, 0, 0x40000000u, 1u, 0 };
        MEM32(c + 0x9C) = 0; tt_gcall(0x00054410u, c, 4, alert);
        tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
        tt_gcall(0x00053C50u, c, 6, mv); tt_gcall(0x00053F20u, c, 1, &t);
    }
    cq_orders[slot].actor = e;
    cq_orders[slot].target = t;
    cq_orders[slot].time = now;
    return 1;
}

/* (B29) Phase 2. Side indices here: 0 heroes, 1 villains.
 * Actor offsets: cq_alive/cq_soldier/cq_distance2 above, and Survival's
 * sv_spot_sample (+0x408). HUD element layout: sv_draw/sv_hold_draw25.
 * Level address: B28 cq_frame and options.c vs_arena_cq (17TOP1 = 9). */
static struct {
    float p[3];
    int owner, bar, h, v;
} cq29_points[3];
static struct { uint32_t actor; int alive, side; } cq29_deaths[COOP_MAXCHARS + 2];
static int cq29_ready, cq29_enabled, cq29_tickets[2], cq29_winner;
static int cq29_inside = -1, cq29_was_down, cq29_hold_side;
static unsigned cq29_level;
static uint32_t cq29_tick, cq29_bleed, cq29_log, cq29_hold, cq29_notice;
static float cq29_radius, cq29_bases[2][3];

/* (B40) Map-specific heroes' point bleed; actor lives stay with B29. */
static uint32_t cq40_hero_bleed;
static unsigned cq41_bonus_next[2];
static int cq41_f1(void)
{
    const char *s = getenv("TT_VS_CQNOFIX1"), *off = getenv("TT_VS_CQNO41");
    return cq_on() && !(s && atoi(s) == 1) && !(off && atoi(off) == 1);
}
static uint32_t cq40_bleed_ms(void)
{
#ifndef TT_VS_CQNOB40
    if (!getenv("TT_VS_CQNOB40") && cq29_enabled) {
        unsigned li = MEM32(0x1BB2A4u);
        const char *alloff = getenv("TT_VS_CQNO41"), *paceoff = getenv("TT_VS_CQNOPACE"), *holeoff = getenv("TT_VS_CQNOHOLEHELP");
        int b41 = !(alloff && atoi(alloff) == 1) && !(paceoff && atoi(paceoff) == 1);
        if (li == 10u) return b41 && !(holeoff && atoi(holeoff) == 1) ? (cq41_f1() ? 15000u : 10000u) : 15000u;
        if (li == 11u) return b41 ? 15000u : 10000u;
    }
#endif
    return 5000u;
}

/* (B33) All state belongs to one B29 load/activation. */
static struct {
    uint32_t actor, name, dead;
    int32_t hp;
} cq33_allies[COOP_MAXCHARS];
static int cq33_ready, cq33_nallies, cq33_acap;
static uint32_t cq33_reinf, cq33_push, cq33_census, cq33_turn;
static uint32_t cq33_march[2][COOP_MAXCHARS];
static int cq33_nmarch[2];

static int cq29_up(uint32_t e, int who)
{
    uint32_t st;
    if (!cq_alive(e)) return 0;
    if (who >= 0 && (coop_down[who] || vs_fell[who])) return 0;
    st = MEM32(e + 0x408u);
    return st != 47u && st != 48u && st != 49u && st != 52u;
}

static float cq29_d2(const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return x * x + y * y + z * z;
}

static int cq29_in(uint32_t e, int point)
{
    float p[3];
    p[0] = MEMF(e + 0xF0u); p[1] = MEMF(e + 0xF4u); p[2] = MEMF(e + 0xF8u);
    return fabsf(p[2] - cq29_points[point].p[2]) < 4.0f
        && cq29_d2(p, cq29_points[point].p) <= cq29_radius * cq29_radius;
}

static void cq29_death(uint32_t e, int side, int alive);
static int cq29_front(int owner);
static int cq33_move(uint32_t e, const float *p);
/* B41: feature state is reset on every B29 activation/load. */
static uint32_t cq41_start, cq41_counter_at, cq41_counter_until, cq41_bonus_at, cq41_bonus_until;
static uint32_t cq41_attack_at[3], cq41_message_at, cq41_recycle_at;
static int cq41_owners[3], cq41_last_hero, cq41_counter_target, cq41_lost;
static int cq41_bonus = -1, cq41_bonus_turn, cq41_initial[2], cq41_low[2];
static unsigned cq41_pressure[2];
static struct { char text[64]; int sound; } cq41_queue[8];
static int cq41_head, cq41_count;
static struct { uint32_t e, name, dead; int32_t hp; } cq41_roster[COOP_MAXCHARS];
static int cq41_nroster;
static int cq41_on(const char *off)
{
    const char *s = getenv("TT_VS_CQNO41"), *v = off ? getenv(off) : NULL;
    return cq_on() && cq29_enabled && !(s && atoi(s) == 1) && !(v && atoi(v) == 1);
}
static int cq42_safe(void) { return cq41_on("TT_VS_CQNO42A"); }
static uint32_t cq42_round_epoch;
static int cq42_wait_live;
static int cq41_diff(void)
{
    extern int tt_vs_mode_diff42(int mode);
    const char *s = getenv("TT_VS_CQDIFF"); int d = s ? atoi(s) : tt_vs_mode_diff42(3);
    return cq41_on("TT_VS_CQNOPACE") && d >= 0 && d <= 2 ? d : 1;
}
static void cq41_notice(const char *text, int sound)
{
    int slot;
    if (!cq41_on("TT_VS_CQNONOTICE")) return;
    if (cq42_safe()) {
        int i;
        if (!text) return;
        for (i = 0; i < cq41_count; ++i)
            if (!strncmp(cq41_queue[(cq41_head + i) % 8].text, text, sizeof cq41_queue[0].text)) return;
        if (cq41_count == 8 && getenv("TT_VS_CQLOG"))
            tt_dbg("[CQ42] queue full priority %d\n", sound == 2);
    }
    if (sound == 2) {
        cq41_head = (cq41_head + 7) % 8; slot = cq41_head;
        if (cq41_count < 8) ++cq41_count;
    } else {
        if (cq41_count == 8) return;
        slot = (cq41_head + cq41_count) % 8; ++cq41_count;
    }
    snprintf(cq41_queue[slot].text, sizeof cq41_queue[slot].text, "%s", text);
    cq41_queue[slot].sound = sound;
}
/* B42E: visible feedback, no score-dependent balance. */
static int cq42_last_minute, cq42_trailing, cq42_spawn_wait;
static uint32_t cq42_comeback_at, cq42_respawn_at;
static int cq38_results_sent;
static unsigned cq43_captures;
static int cq43_veteran;
static int32_t cq43_base_hp;
static int cq42_feel(void) { return cq41_on("TT_VS_CQNO42"); }
static void cq41_reset(uint32_t now)
{
    int i, d; unsigned li = MEM32(0x1BB2A4u);
    cq41_start = cq41_counter_at = cq41_bonus_at = cq41_message_at = cq41_recycle_at = now;
    cq41_counter_until = cq41_bonus_until = 0; cq41_counter_target = -1;
    cq41_last_hero = 0; cq41_lost = 0; cq41_bonus = -1; cq41_bonus_turn = 0;
    cq41_head = cq41_count = cq41_nroster = 0;
    cq41_bonus_next[0] = cq41_bonus_next[1] = 0;
    memset(cq41_roster, 0, sizeof cq41_roster);
    for (i = 0; i < 3; ++i) { cq41_owners[i] = cq29_points[i].owner; cq41_attack_at[i] = now - 15000u; }
    cq41_low[0] = cq41_low[1] = 0; cq41_pressure[0] = cq41_pressure[1] = 0;
    cq42_last_minute = cq42_trailing = cq42_spawn_wait = 0; cq42_comeback_at = now - 30000u;
    cq42_respawn_at = now - 500u;
    cq38_results_sent = 0;
    if (cq43_veteran && cq43_base_hp > 0 && coop_va_ok(coop_first_char, 0x500u)
        && MEM32(coop_first_char + 0x300u) == (uint32_t)(cq43_base_hp + cq43_base_hp / 3)) {
        MEM32(coop_first_char + 0x300u) = (uint32_t)cq43_base_hp;
        if ((int32_t)MEM32(coop_first_char + 0x2FCu) > cq43_base_hp)
            MEM32(coop_first_char + 0x2FCu) = (uint32_t)cq43_base_hp;
    }
    cq43_captures = 0; cq43_veteran = 0; cq43_base_hp = 0;
    if (cq41_on("TT_VS_CQNOPACE") && !getenv("TT_VS_CQTICKETS")) {
        cq29_tickets[0] = cq41_f1() ? (li == 10u ? 100 : li == 11u ? 240 : 250) : (li == 10u ? 60 : li == 11u ? 200 : 120);
        cq29_tickets[1] = cq41_f1() ? (li == 10u ? 250 : li == 11u ? 160 : 300) : (li == 10u ? 260 : li == 11u ? 150 : 260);
        d = cq41_diff();
        if (d == 0) { cq29_tickets[0] = cq29_tickets[0] * 6 / 5; cq29_tickets[1] = cq29_tickets[1] * 9 / 10; }
        if (d == 2) { cq29_tickets[0] = cq29_tickets[0] * 9 / 10; cq29_tickets[1] = cq29_tickets[1] * 6 / 5; }
    }
    cq41_initial[0] = cq29_tickets[0]; cq41_initial[1] = cq29_tickets[1];
    if (cq41_on(NULL) && getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] start t %u arena %u diff %d tickets h %d v %d min_points_ms 480000 limit_ms 720000\n",
        now, li, cq41_diff(), cq29_tickets[0], cq29_tickets[1]);
}
static void cq41_objectives(uint32_t now)
{
    int i; char text[64];
    if (!cq41_on(NULL)) return;
    for (i = 0; i < 3; ++i) {
        int owner = cq29_points[i].owner;
        if (owner != cq41_owners[i]) {
            int previous = cq41_owners[i]; cq41_owners[i] = owner;
            if (owner > 0) { cq41_last_hero = i; snprintf(text, sizeof text, "PUNTO CAPTURADO %c", 'A' + i); }
            else snprintf(text, sizeof text, "PUNTO PERDIDO %c", 'A' + i);
            cq41_notice(text, owner > 0 ? 1 : 0);
            if (previous < 0 && owner > 0) cq41_lost = 1;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] point t %u point %c from %d to %d\n", now, 'A' + i, previous, owner);
        }
        if (cq41_on("TT_VS_CQNONOTICE") && owner > 0 && cq29_points[i].v
            && now - cq41_attack_at[i] >= 15000u) {
            cq41_attack_at[i] = now;
            snprintf(text, sizeof text, "PUNTO ATACADO %c", 'A' + i); cq41_notice(text, 0);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] attacked t %u point %c h %d v %d\n", now, 'A' + i, cq29_points[i].h, cq29_points[i].v);
        }
    }
    if (!cq41_on("TT_VS_CQNOBONUS")) { cq41_bonus = -1; cq41_bonus_until = 0; return; }
    if (cq41_bonus >= 0 && now - cq41_bonus_at >= 45000u) {
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] bonus end t %u point %c\n", now, 'A' + cq41_bonus);
        cq41_bonus = -1; cq41_bonus_until = 0;
    }
    if (now - cq41_bonus_at >= 90000u) {
        cq41_bonus = cq41_bonus_turn++ % 3; cq41_bonus_at = now; cq41_bonus_until = now + 45000u;
        snprintf(text, sizeof text, cq41_f1() ? "PUNTO %c: PESO x2 / SANGRIA +50%% 45 S" : "PUNTO %c: SANGRIA DOBLE 45 S", 'A' + cq41_bonus); cq41_notice(text, 0);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] bonus start t %u point %c duration_ms 45000\n", now, 'A' + cq41_bonus);
    }
}
static int cq41_weight(int point)
{
    return cq41_on("TT_VS_CQNOBONUS") && cq41_bonus == point ? 2 : 1;
}
static void cq41_counter(uint32_t now)
{
    int i, behind; char text[64];
    if (!cq41_on("TT_VS_CQNOCOUNTER")) { cq41_counter_until = 0; cq41_counter_target = -1; return; }
    behind = (int64_t)cq29_tickets[1] * cq41_initial[0] * 100
        < (int64_t)cq29_tickets[0] * cq41_initial[1] * 80;
    if ((!cq41_lost && !behind) || now - cq41_counter_at < 60000u) return;
    i = cq41_last_hero;
    if (cq29_points[i].owner <= 0) { for (i = 0; i < 3 && cq29_points[i].owner <= 0; ++i) {} }
    if (i == 3) return;
    cq41_counter_at = now; cq41_counter_until = now + 20000u; cq41_counter_target = i;
    snprintf(text, sizeof text, "CONTRAATAQUE AL PUNTO %c", 'A' + i); cq41_notice(text, 2);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] counter t %u target %c lost %d behind %d duration_ms 20000\n",
        now, 'A' + i, cq41_lost, behind);
    cq41_lost = 0;
}
static int cq41_counter_active(uint32_t now)
{
    return cq41_on("TT_VS_CQNOCOUNTER") && cq41_counter_target >= 0
        && cq41_counter_until && (int32_t)(cq41_counter_until - now) > 0;
}
/* Only the same native ordinary actor, mature corpse, no generator owner.
 * Mirrors B33 identity/brain/vtable checks; never creates or converts actors. */
static void cq41_recycle(uint32_t now)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int i, j, alive = 0, front; const float *from;
    if (!cq41_on("TT_VS_CQNORECYCLE") || cq29_winner) return;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i];
        alive += cq_soldier(e, 0);
        if (!coop_va_ok(e, 0x530u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114u) != 3u
            || e == coop_first_char || e == coop_p2 || coop_is_lurtz(e) || coop_boss_kind(e)
            || sv_variant_actor25(e)) continue;
        for (j = 0; j < cq41_nroster && cq41_roster[j].e != e; ++j) {}
        if (j == cq41_nroster) {
            if (cq41_nroster >= COOP_MAXCHARS || !cq_soldier(e, 0)) continue;
            cq41_roster[j].e = e; cq41_roster[j].name = MEM32(e + 0x18u);
            cq41_roster[j].hp = (int32_t)MEM32(e + 0x300u); ++cq41_nroster;
        }
        if (cq41_roster[j].name != MEM32(e + 0x18u)) continue;
        if (cq_alive(e)) cq41_roster[j].dead = 0;
        else if (!cq41_roster[j].dead) cq41_roster[j].dead = now | 1u;
    }
    if (alive >= (MEM32(0x1BB2A4u) == 10u ? 24 : 32) || cq29_tickets[1] <= 0
        || now - cq41_recycle_at < (cq41_f1() && cq41_on("TT_VS_CQNOPACE")
            ? (MEM32(0x1BB2A4u) == 10u ? 9000u : MEM32(0x1BB2A4u) == 11u ? 10000u : 8000u)
                / (cq41_counter_active(now) ? 2u : 1u)
            : (cq41_counter_active(now) ? 3000u : 6000u))) return;
    front = cq43_solo() ? -1 : cq29_front(-1);
    from = front < 0 ? cq29_bases[1] : cq29_points[front].p;
    for (i = 0; i < cq41_nroster; ++i) {
        uint32_t e = cq41_roster[i].e, c, vt, one = 1, zero = 0; float p[3], view[3]; int k, found = 0;
        for (j = 0; j < coop_nchars && coop_chars[j] != e; ++j) {}
        if (j == coop_nchars || !cq41_roster[i].dead || now - cq41_roster[i].dead < 12000u
            || (cq42_safe() && (int32_t)(now - cq41_roster[i].dead) < 0)
            || !coop_va_ok(e, 0x530u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114u) != 3u
            || MEM32(e + 0x18u) != cq41_roster[i].name || cq_alive(e)
            || (MEM32(e + 0x110u) & 0x200000u) || sv_owner(e) || cq41_roster[i].hp <= 0) continue;
        c = MEM32(e + 0x494u); vt = MEM32(e);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)
            || !coop_va_ok(vt, 0x34u) || !MEM32(vt + 0x30u)) continue;
        for (k = 0; k < 8; ++k) {
            float d;
            if (!tt_vs_spot_from(from[0], from[1], 8.0f, 8.0f + 2.0f * (float)k, 24.0f, p)) continue;
            d = cq29_d2(from, p);
            if (!(d >= 64.0f && d <= 576.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
            memcpy(view, p, sizeof view); view[2] += 0.5f;
            if (!sv26_seen(view) && sv26_distance(view, 0) >= 30.0f && (cq43_solo() || sv26_distance(view, 1) >= 30.0f)) { found = 1; break; }
        }
        if (!found) continue;
        sv_put(e, p);
        if (!(MEM32(e + 0x110u) & 0x1000u)) tt_gcall(MEM32(vt + 0x30u), e, 1, &one);
        tt_foe_revive(e, cq41_roster[i].hp); tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
        cq29_death(e, 1, cq_alive(e)); cq41_roster[i].dead = 0; cq41_recycle_at = now;
        cq33_move(e, cq41_counter_active(now) ? cq29_points[cq41_counter_target].p : from);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] reinforcement t %u e %08X alive %d counter %d d1 %.2f d2 %.2f screen %d charge 0\n",
            now, e, alive + 1, cq41_counter_active(now), sv26_distance(view, 0), sv26_distance(view, 1), sv26_seen(view));
        break;
    }
}
static void cq42_priority(const char *text)
{
    if (!cq42_feel() || !cq41_on("TT_VS_CQNONOTICE")) return;
    cq41_notice(text, 2);
    if (!strncmp(cq41_queue[cq41_head].text, text, sizeof cq41_queue[0].text)) cq41_queue[cq41_head].sound = 0;
}
static void cq42_feedback(uint32_t now)
{
    int64_t margin, unit; int caught;
    if (!cq42_feel() || cq29_winner) return;
    if (cq41_on("TT_VS_CQNOPACE") && !cq42_last_minute && now - cq41_start >= 660000u) {
        cq42_last_minute = 1; cq42_priority("ULTIMOS 60 SEGUNDOS");
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ42] last60 t %u elapsed_ms %u\n", now, now - cq41_start);
    }
    margin = (int64_t)cq29_tickets[0] * cq41_initial[1] - (int64_t)cq29_tickets[1] * cq41_initial[0];
    unit = (int64_t)cq41_initial[0] * cq41_initial[1];
    caught = cq42_trailing > 0 ? margin >= 0 : cq42_trailing < 0 ? margin <= 0 : 0;
    if (caught && now - cq42_comeback_at >= 30000u) {
        cq42_priority(cq42_trailing > 0 ? "REMONTADA: HEROES IGUALAN" : "REMONTADA: VILLANOS IGUALAN");
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ42] comeback t %u side %s tickets h %d v %d\n", now,
            cq42_trailing > 0 ? "heroes" : "villains", cq29_tickets[0], cq29_tickets[1]);
        cq42_comeback_at = now; cq42_trailing = 0;
    }
    if (margin * 20 < -unit) cq42_trailing = 1;
    if (margin * 20 > unit) cq42_trailing = -1;
}
static const char *cq42_mark(int point)
{
    int owner, attacked;
    if (!cq42_feel() || point < 0 || point > 2) return "--";
    owner = cq29_points[point].owner;
    attacked = owner > 0 ? cq29_points[point].v > 0 : owner < 0 ? cq29_points[point].h > 0 : 0;
    return owner > 0 ? (attacked ? "H!" : "H") : owner < 0 ? (attacked ? "V!" : "V") : "--";
}
/* Validate the final lifted point, including every disputed/enemy-occupied disk. */
static int cq42_safe_site(const float *p)
{
    int i; float q[3], radius = cq29_radius + 2.0f;
    if (!cq42_feel() && !cq43_solo()) return 0;
    if (!(fabsf(p[0]) <= 5000.0f && fabsf(p[1]) <= 5000.0f && fabsf(p[2]) <= 5000.0f)) return 0;
    for (i = 0; i < 3; ++i) {
        float dx = p[0] - cq29_points[i].p[0], dy = p[1] - cq29_points[i].p[1];
        /* A lifted hero will land: test the whole XY disk, not its airborne Z. */
        if ((cq29_points[i].v || (cq43_solo() && cq29_points[i].owner < 0))
            && dx * dx + dy * dy <= radius * radius) return 0;
    }
    for (i = cq43_solo() ? 0 : -1; i < coop_nchars; ++i) {
        uint32_t e = i < 0 ? coop_p2 : coop_chars[i];
        if (i < 0 ? !cq29_up(e, 1) : !cq_soldier(e, 0)) continue;
        q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
        if (!(cq29_d2(p, q) >= (cq43_solo() ? 576.0f : 225.0f))) return 0;
    }
    return 1;
}
static int cq42_respawn_site(float *p)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int i, front = -1, pass, k; float best = 1e30f, view[3]; const float *from;
    if (!cq42_feel() && !cq43_solo()) return 0;
    for (i = 0; !cq43_solo() && i < 3; ++i) if (cq29_points[i].owner > 0 && !cq29_points[i].v) {
        float d = cq29_d2(cq29_points[i].p, cq29_bases[1]);
        if (d < best) { best = d; front = i; }
    }
    for (pass = 0; pass < (front >= 0 || (cq43_solo() && cq29_points[0].owner > 0) ? 2 : 1); ++pass) {
        from = cq43_solo() ? (pass ? cq29_points[0].p : cq29_bases[0])
            : !pass && front >= 0 ? cq29_points[front].p : cq29_bases[0];
        for (k = 0; k < 12; ++k) {
            float d;
            if (!tt_vs_spot_from(from[0], from[1], 6.0f, 6.0f + 2.0f * (float)k, 28.0f, p)) continue;
            d = cq29_d2(from, p);
            float height = !pass && front >= 0 ? 4.0f : 12.0f;
            if (!(d >= 36.0f && d <= 784.0f && fabsf(p[2] - from[2]) < height) || !sv26_ground26(p, 6.0f, 18.0f)
                || !(fabsf(p[2] - from[2]) < height)) continue;
            memcpy(view, p, sizeof view); view[2] += vs_lift() * 0.5f;
            if (cq42_safe_site(p) && cq42_safe_site(view)) return 1;
        }
        for (k = 0; k < (cq43_solo() ? 72 : 32); ++k) {
            float a = (float)(k % 8) * 0.785398163f, radius = 8.0f + 4.0f * (float)(k / 8);
            if (cq43_solo() && !k) radius = 0.0f;
            float height = !pass && front >= 0 ? 4.0f : 12.0f;
            p[0] = from[0] + radius * cosf(a); p[1] = from[1] + radius * sinf(a); p[2] = from[2];
            if (!sv26_ground26(p, 6.0f, 18.0f) || !(fabsf(p[2] - from[2]) < height)) continue;
            memcpy(view, p, sizeof view); view[2] += vs_lift() * 0.5f;
            if (cq42_safe_site(p) && cq42_safe_site(view)) return 1;
        }
    }
    return 0;
}
static int cq42_respawn(uint32_t now)
{
    float p[3];
    if ((!cq42_feel() && !cq43_solo()) || !coop_va_ok(coop_first_char, 0x500u)) return 0;
    /* Recheck the front twice per second while a safe site is unavailable. */
    if (now - cq42_respawn_at < 500u) return 0;
    cq42_respawn_at = now;
    if (!cq42_respawn_site(p)) {
        if (!cq42_spawn_wait && getenv("TT_VS_CQLOG")) tt_dbg("[CQ42] respawn wait t %u reason no_safe_front\n", now);
        cq42_spawn_wait = 1; return 0;
    }
    coop_respawn(0);
    if (coop_down[0]) return 0;
    vs_fell[0] = 0; cq29_was_down = 0; cq42_spawn_wait = 0;
    vs_safe[0][0] = p[0]; vs_safe[0][1] = p[1]; vs_safe[0][2] = p[2]; vs_safe_ok[0] = 1;
    p[2] += vs_lift() * 0.5f; vs_set_position(coop_first_char, p);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ42] respawn t %u at %.2f %.2f %.2f disputed 0\n", now, p[0], p[1], p[2]);
    return 1;
}
static void cq41_feedback(uint32_t now)
{
    int side;
    if (!cq41_on(NULL)) return;
    for (side = 0; side < 2; ++side) if (cq41_on("TT_VS_CQNONOTICE") && !cq41_low[side]
        && (int64_t)cq29_tickets[side] * 100 <= (int64_t)cq41_initial[side] * 20) {
        cq41_low[side] = 1;
        cq41_notice(side ? "VILLANOS: POCOS TICKETS" : "HEROES: POCOS TICKETS", 0);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] low t %u side %d tickets %d initial %d\n", now, side, cq29_tickets[side], cq41_initial[side]);
    }
    if (cq41_on("TT_VS_CQNONOTICE") && cq41_count && now - cq41_message_at >= 3000u) {
        extern void tt_vs_play_mode_wav(const char *, float);
        int sound = cq41_queue[cq41_head].sound;
        vs_say(cq41_queue[cq41_head].text, 2800u);
        if (sound && cq41_on("TT_VS_CQNOSOUND41")) tt_vs_play_mode_wav(sound == 1 ? "round_win.wav" : "fight.wav", 0.65f);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] notice t %u text %s\n", now, cq41_queue[cq41_head].text);
        cq41_head = (cq41_head + 1) % 8; --cq41_count; cq41_message_at = now;
    }
}
static void cq29_reset(uint32_t now)
{
    /* (B38) per map: [0] the Deeping Wall (17TOP1, B29); [1] the culvert (18HOLE1) and [2] the Hornburg
     * Courtyard (20YARD1), from Survival's tried ground seeds (heroes' end first). TT_VS_CQONLYTOP=1: the Wall only */
    static const float maps[3][3][3] = {
        { { 13.8f, 101.3f, 23.5f }, { 63.3f, 95.6f, 23.5f }, { 105.3f, 96.0f, 23.5f } },
        { { 8.0f, -90.0f, -3.0f }, { 8.0f, -35.0f, 0.0f }, { 8.0f, 30.0f, 0.1f } },
        { { 25.0f, -53.0f, 25.2f }, { 25.0f, -94.0f, 12.2f }, { 45.0f, -120.0f, 12.2f } }
    };
    static const float mapbases[3][2][3] = {
        { { -42.1f, 92.5f, 23.5f }, { 169.0f, 107.2f, 23.5f } },
        { { -1.0f, -113.0f, -4.4f }, { 8.0f, 55.0f, 0.1f } },
        { { -12.0f, -10.0f, 30.3f }, { 25.0f, -125.0f, 12.2f } }
    };
    unsigned li = MEM32(0x1BB2A4u);
    int m = li == 10u ? 1 : li == 11u ? 2 : 0;
    const float (*points)[3] = maps[m], (*bases)[3] = mapbases[m];
    float custom[3][3];
    const char *s;
    int i, j, valid = 1, tickets;
    cq29_ready = 1; cq29_level = coop_level_n;
    cq29_enabled = li == 9u || ((li == 10u || li == 11u) && !getenv("TT_VS_CQONLYTOP"));
    memcpy(custom, points, sizeof custom);
    s = getenv("TT_VS_CQPOINTS");
    if (s) {
        valid = sscanf(s, "%f,%f,%f;%f,%f,%f;%f,%f,%f",
            &custom[0][0], &custom[0][1], &custom[0][2],
            &custom[1][0], &custom[1][1], &custom[1][2],
            &custom[2][0], &custom[2][1], &custom[2][2]) == 9;
        for (i = 0; i < 3; ++i) for (j = 0; j < 3; ++j)
            if (!(fabsf(custom[i][j]) <= 5000.0f)) valid = 0;
        cq29_enabled = valid;
        if (!valid) tt_dbg("[CQ] invalid TT_VS_CQPOINTS; phase 2 disabled\n");
    }
    s = getenv("TT_VS_CQRADIUS"); cq29_radius = s ? (float)atof(s) : 8.0f;
    if (!(cq29_radius >= 1.0f && cq29_radius <= 100.0f)) cq29_radius = 8.0f;
    s = getenv("TT_VS_CQTICKETS"); tickets = s ? atoi(s) : 150;
    if (tickets < 1) tickets = 1;
    if (tickets > 1000000) tickets = 1000000;
    cq29_tickets[0] = cq29_tickets[1] = tickets;
    for (i = 0; i < 3; ++i) {
        memcpy(cq29_points[i].p, custom[i], sizeof custom[i]);
        cq29_points[i].owner = 1 - i; cq29_points[i].bar = (1 - i) * 100;
        cq29_points[i].h = cq29_points[i].v = 0;
    }
    memcpy(cq29_bases, bases, sizeof cq29_bases);
    memset(cq29_deaths, 0, sizeof cq29_deaths);
    cq33_ready = cq33_nallies = 0;
    cq33_reinf = cq33_push = cq33_census = now; cq33_turn = 0;
    cq33_nmarch[0] = cq33_nmarch[1] = 0;
    memset(cq33_allies, 0, sizeof cq33_allies);
    cq29_winner = 0; cq29_inside = -1; cq29_was_down = 0; cq29_hold_side = 0;
    cq29_tick = cq29_bleed = cq29_log = cq29_hold = cq29_notice = now;
    cq40_hero_bleed = now;
    cq41_reset(now);
    if (cq43_solo() && cq29_enabled && coop_va_ok(coop_first_char, 0x500u)) {
        float p[3];
        memcpy(p, cq29_bases[0], sizeof p);
        if (sv26_ground26(p, 6.0f, 18.0f) && cq42_safe_site(p)) {
            memcpy(vs_safe[0], p, sizeof p); vs_safe_ok[0] = 1;
            p[2] += vs_lift() * 0.5f; vs_set_position(coop_first_char, p);
        }
        vs_say_big("CAPTURA LOS PUNTOS A, B Y C", 2800u);
    }
    if (cq42_safe()) {
        cq42_round_epoch = vs_t; cq42_wait_live = 0;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ42] reset t %u round_token %u\n", now, cq42_round_epoch);
    }
    if (getenv("TT_VS_CQLOG") && cq40_bleed_ms() != 5000u)
        tt_dbg("[CQ] b40 policy level %u hero_bleed_ms %u villain_bleed_ms 5000\n",
            MEM32(0x1BB2A4u), cq40_bleed_ms());
    tt_dbg("[CQ] phase2 enabled %d level %u tickets h %d v %d radius %.1f\n",
        cq29_enabled, MEM32(0x1BB2A4u), cq29_tickets[0], cq29_tickets[1], cq29_radius);
}

/* Own point nearest a non-owned or contested point; enemy base breaks the
 * all-owned/no-front case. Stable A/B/C order breaks equal distances. */
static int cq29_front(int owner)
{
    int i, j, best = -1;
    float distance = 1e30f;
    for (i = 0; i < 3; ++i) if (cq29_points[i].owner == owner) {
        float near = 1e30f;
        for (j = 0; j < 3; ++j) if (j != i && (cq29_points[j].owner != owner
            || (cq29_points[j].h && cq29_points[j].v))) {
            float d = cq29_d2(cq29_points[i].p, cq29_points[j].p);
            if (d < near) near = d;
        }
        if (near == 1e30f) near = cq29_d2(cq29_points[i].p, cq29_bases[owner > 0 ? 1 : 0]);
        if (best < 0 || near < distance) { best = i; distance = near; }
    }
    return best;
}

/* Pointer-keyed, bounded ledger; no charge on first observation or on
 * disappearance. Keep missing entries so a roster reorder cannot double debit. */
static void cq29_death(uint32_t e, int side, int alive)
{
    int i, slot = -1;
    for (i = 0; i < COOP_MAXCHARS + 2; ++i) {
        if (cq29_deaths[i].actor == e) { slot = i; break; }
        if (!cq29_deaths[i].actor && slot < 0) slot = i;
    }
    if (slot < 0) return;
    if (cq29_deaths[slot].actor == e && cq29_deaths[slot].alive && !alive) {
        int oldside = cq29_deaths[slot].side;
        if (cq29_tickets[oldside] > 0) --cq29_tickets[oldside];
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] death e %08X side %s tickets %d\n",
            e, oldside ? "villains" : "heroes", cq29_tickets[oldside]);
    }
    cq29_deaths[slot].actor = e; cq29_deaths[slot].side = side;
    cq29_deaths[slot].alive = alive;
}

static void cq29_respawn(void)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int front = cq29_front(1), k, i, safe;
    const float *from = front >= 0 ? cq29_points[front].p : cq29_bases[0];
    float p[3], q[3], d;
    for (k = 0; k < 8; ++k) {
        if (!tt_vs_spot_from(from[0], from[1], 6.0f, 6.0f + 2.0f * (float)k, 20.0f, p)) continue;
        d = cq29_d2(from, p);
        if (!(d >= 36.0f && d <= 400.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
        safe = 1;
        for (i = -1; i < coop_nchars; ++i) {
            uint32_t e = i < 0 ? coop_p2 : coop_chars[i];
            if (i < 0 ? !cq29_up(e, 1) : !cq_soldier(e, 0)) continue;
            q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
            if (cq29_d2(p, q) < 225.0f) safe = 0;
        }
        if (!safe) continue;
        /* Survival sv_rise: hero placement and the edge guard's safe spot. */
        vs_safe[0][0] = p[0]; vs_safe[0][1] = p[1]; vs_safe[0][2] = p[2]; vs_safe_ok[0] = 1;
        p[2] += vs_lift() * 0.5f; vs_set_position(coop_first_char, p);
        tt_dbg("[CQ] respawn P1 front %c to %.1f %.1f %.1f\n", front < 0 ? '-' : 'A' + front, p[0], p[1], p[2]);
        return;
    }
    tt_dbg("[CQ] respawn P1 front %c no safe site; native position kept\n", front < 0 ? '-' : 'A' + front);
}

/* (B38) the end: 5 s of VICTORIA/DERROTA, then the match's results and the menu (vs_state 2, as Survival's end) */
static uint32_t cq38_won;
static void cq29_end(int winner, const char *reason, uint32_t now)
{
    cq29_winner = winner; cq29_notice = now; cq38_won = now;
    cq41_head = cq41_count = 0;
    if (cq41_on(NULL) && getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] end arena %u duration_ms %u winner %s reason %s tickets h %d v %d initial h %d v %d\n",
        MEM32(0x1BB2A4u), now - cq41_start, winner > 0 ? "heroes" : "villains", reason,
        cq29_tickets[0], cq29_tickets[1], cq41_initial[0], cq41_initial[1]);
    vs_say_big(winner > 0 ? "VICTORIA" : "DERROTA", 2000u);
    tt_dbg("[CQ] end winner %s reason %s\n", winner > 0 ? "heroes" : "villains", reason);
}
static void cq38_results(uint32_t now)
{
    if (!cq29_winner || cq38_results_sent || vs_state == 2
        || now - cq38_won < 5000u || getenv("TT_VS_CQNOEND")) return;
    cq38_results_sent = 1;
    vs_score[0] = cq29_tickets[0]; vs_score[1] = cq29_tickets[1];
    vs_last_win = cq29_winner > 0 ? 0 : 1; vs_state = 2; vs_t = now;
    tt_dbg("[CQ] results: tickets h %d v %d, back to the menu after the results\n", cq29_tickets[0], cq29_tickets[1]);
}
static uint32_t cq38_hold_ms(void)
{
    const char *s = getenv("TT_VS_CQHOLD"); int v = s ? atoi(s) : 60;
    if (v < 5) v = 5;
    if (v > 600) v = 600;
    return (uint32_t)v * 1000u;
}

static void cq29_frame(uint32_t now)
{
    int i, j, h = 0, v = 0, down, all;
    uint32_t hold_ms;
    if (!cq29_ready || cq29_level != coop_level_n) cq29_reset(now);
    if (!cq29_enabled) return;
    if (cq29_winner) {
        if (vs_state != 2 && now - cq29_notice >= 1000u) {
            cq29_notice = now; vs_say_big(cq29_winner > 0 ? "VICTORIA" : "DERROTA", 2000u);
        }
        cq38_results(now);
        goto report;
    }
    cq29_inside = -1;
    for (j = 0; j < 3; ++j) cq29_points[j].h = cq29_points[j].v = 0;
    /* Heroes have weight two. Down/fell marks debit a life even at hp=1.
     * Soldier deaths use cq_alive, not temporary knockdown states. */
    for (i = -2; i < coop_nchars; ++i) {
        uint32_t e = i == -2 ? coop_first_char : i == -1 ? coop_p2 : coop_chars[i];
        int side, alive, up, weight;
        if (i == -1 && cq43_solo()) continue;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u)) continue;
        if (i >= 0 && (e == coop_first_char || e == coop_p2)) continue;
        if (i < 0) {
            side = i + 2; alive = cq_alive(e) && !coop_down[side] && !vs_fell[side];
            up = cq29_up(e, side); weight = 2;
            if (!side && MEM32(0x1BB2A4u) == 10u && cq41_on("TT_VS_CQNOHOLEHELP")) weight = 3;
        } else {
            uint32_t type = MEM32(e + 0x114u);
            if (type != 2u && type != 23u && type != 3u) continue;
            side = type == 3u; alive = cq_alive(e);
            up = cq_soldier(e, !side) && cq29_up(e, -1); weight = 1;
        }
        cq29_death(e, side, alive);
        if (!up) continue;
        for (j = 0; j < 3; ++j) if (cq29_in(e, j)) {
            if (side) cq29_points[j].v += weight; else cq29_points[j].h += weight;
            if (i == -2 && cq29_inside < 0) cq29_inside = j;
        }
    }
    down = coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char);
    if (down) cq29_was_down = 1;
    else if (cq29_was_down && cq29_up(coop_first_char, 0)) {
        cq29_was_down = 0;
        if (!cq42_feel() && !cq43_solo()) cq29_respawn();
    }
    if (now - cq29_tick >= 1000u) {
        cq29_tick = now;
        for (j = 0; j < 3; ++j) {
            int diff = cq29_points[j].h - cq29_points[j].v, bar = cq29_points[j].bar;
            if (diff > 3) diff = 3;
            if (diff < -3) diff = -3;
            if (diff) bar += 10 * diff;
            else if (!cq29_points[j].h && !cq29_points[j].v) {
                int target = 100 * cq29_points[j].owner;
                if (bar < target) { bar += 2; if (bar > target) bar = target; }
                if (bar > target) { bar -= 2; if (bar < target) bar = target; }
            }
            if (bar > 100) bar = 100;
            if (bar < -100) bar = -100;
            /* Zero keeps its previous owner; strict sign crossing flips it. */
            if (cq43_solo()) {
                /* Full capture awards ownership. A contested point pauses. */
                if (cq29_points[j].h && cq29_points[j].v) bar = cq29_points[j].bar;
                if (bar == 100 && cq29_points[j].owner != 1) {
                    cq29_points[j].owner = 1;
                    if (cq29_inside == j && !cq43_veteran && ++cq43_captures >= 2u
                        && coop_va_ok(coop_first_char, 0x500u)) {
                        int32_t hp = (int32_t)MEM32(coop_first_char + 0x300u);
                        if (hp > 0 && hp <= 1000000) {
                            cq43_base_hp = hp;
                            cq43_veteran = 1;
                            MEM32(coop_first_char + 0x300u) = MEM32(coop_first_char + 0x2FCu) = (uint32_t)(hp + hp / 3);
                            cq41_notice("ASCENSO A CAPITAN: MAS VIDA", 0);
                            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ43] promotion captures %u max_hp %d\n",
                                cq43_captures, hp + hp / 3);
                        }
                    }
                } else if (bar == -100) cq29_points[j].owner = -1;
                else if ((bar <= 0 && cq29_points[j].owner > 0) || (bar >= 0 && cq29_points[j].owner < 0))
                    cq29_points[j].owner = 0;
            } else {
                if (bar > 0) cq29_points[j].owner = 1;
                if (bar < 0) cq29_points[j].owner = -1;
            }
            cq29_points[j].bar = bar;
        }
    }
    cq41_objectives(now);
    for (j = 0; j < 3; ++j) {
        if (cq29_points[j].owner > 0) h += cq41_weight(j);
        if (cq29_points[j].owner < 0) v += cq41_weight(j);
    }
    if (now - cq29_bleed >= 5000u) {
        uint32_t hero_ms = cq40_bleed_ms(), elapsed = now - cq40_hero_bleed;
        int debit = 0, debit_v = 0;
        cq29_bleed = now;
        if (elapsed >= hero_ms) {
            cq40_hero_bleed = now;
            if (h < v && cq29_tickets[0] > 0) {
                debit = cq41_on("TT_VS_CQNOBONUS") && cq41_bonus >= 0 && cq29_points[cq41_bonus].owner < 0 ? 2 : 1;
                if (cq41_f1() && debit == 2 && !(cq41_bonus_next[0]++ & 1u)) debit = 1;
                if (debit > cq29_tickets[0]) debit = cq29_tickets[0];
                cq29_tickets[0] -= debit;
            }
        }
        if (v < h && cq29_tickets[1] > 0) {
            int cost = cq41_on("TT_VS_CQNOBONUS") && cq41_bonus >= 0 && cq29_points[cq41_bonus].owner > 0 ? 2 : 1;
            if (cq41_f1() && cost == 2 && !(cq41_bonus_next[1]++ & 1u)) cost = 1;
            if (cost > cq29_tickets[1]) cost = cq29_tickets[1];
            cq29_tickets[1] -= cost; debit_v = cost;
        }
        if ((debit || debit_v) && cq41_f1() && cq41_on(NULL) && getenv("TT_VS_CQLOG")) tt_dbg("[CQ41] debit t %u h %d v %d bonus %d owner %d tickets h %d v %d\n",
            now, debit, debit_v,
            cq41_bonus, cq41_bonus >= 0 ? cq29_points[cq41_bonus].owner : 0, cq29_tickets[0], cq29_tickets[1]);
        if (cq41_on(NULL)) {
            if (h > v) ++cq41_pressure[0];
            if (v > h) ++cq41_pressure[1];
            if (getenv("TT_VS_CQLOG") && cq41_bonus >= 0) tt_dbg("[CQ41] bonus bleed t %u point %c weights h %d v %d tickets h %d v %d\n",
                now, 'A' + cq41_bonus, h, v, cq29_tickets[0], cq29_tickets[1]);
        }
        if (getenv("TT_VS_CQLOG") && hero_ms != 5000u)
            tt_dbg("[CQ] b40 bleed t %u level %u hero_ms %u elapsed %u points h %d v %d debit_h %d tickets h %d v %d\n",
                now, MEM32(0x1BB2A4u), hero_ms, elapsed, h, v, debit,
                cq29_tickets[0], cq29_tickets[1]);
    }
    all = cq29_points[0].owner == 1 && cq29_points[1].owner == 1 && cq29_points[2].owner == 1 ? 1
        : cq29_points[0].owner == -1 && cq29_points[1].owner == -1 && cq29_points[2].owner == -1 ? -1 : 0;
    if (!all || all != cq29_hold_side) { cq29_hold = now; cq29_hold_side = all; }
    hold_ms = now - cq29_hold;
    if (cq41_f1() && cq41_on("TT_VS_CQNOPACE") && !getenv("TT_VS_CQHOLD")) {
        uint32_t age = now - cq41_start;
        uint32_t window_ms = age > 480000u ? age - 480000u : 0u;
        if (hold_ms > window_ms) hold_ms = window_ms;
    }
    /* Simultaneous exhaustion: heroes win the deterministic tie. */
    if (!cq29_tickets[1]) cq29_end(1, "tickets", now);
    else if (!cq29_tickets[0]) cq29_end(-1, "tickets", now);
    else if (all && hold_ms >= cq38_hold_ms()
        && (!cq41_on("TT_VS_CQNOPACE") || getenv("TT_VS_CQHOLD") || now - cq41_start >= 480000u)) cq29_end(all, "points", now);
    else if (cq41_on("TT_VS_CQNOPACE") && now - cq41_start >= 720000u) {
        int winner; int64_t margin = (int64_t)cq29_tickets[0] * cq41_initial[1] - (int64_t)cq29_tickets[1] * cq41_initial[0];
        if (margin) winner = margin > 0 ? 1 : -1;
        else if (h != v) winner = h > v ? 1 : -1;
        else if (cq41_pressure[0] != cq41_pressure[1]) winner = cq41_pressure[0] > cq41_pressure[1] ? 1 : -1;
        else winner = cq29_points[cq41_last_hero].owner > 0 ? 1 : -1;
        cq29_end(winner, "time", now);
    }
    if (!cq29_winner) { cq41_counter(now); cq42_feedback(now); cq41_feedback(now); }
report:
    if (getenv("TT_VS_CQLOG") && now - cq33_census >= 30000u) {
        int allies = 0, villains = 0;
        cq33_census = now;
        for (i = 0; i < coop_nchars; ++i) {
            allies += cq_soldier(coop_chars[i], 1);
            villains += cq_soldier(coop_chars[i], 0);
        }
        tt_dbg("[CQ] census allies %d villains %d tickets h %d v %d\n",
            allies, villains, cq29_tickets[0], cq29_tickets[1]);
    }
    if (getenv("TT_VS_CQLOG") && now - cq29_log >= 5000u) {
        cq29_log = now;
        tt_dbg("[CQ] points A owner %d bar %d h %d v %d B owner %d bar %d h %d v %d C owner %d bar %d h %d v %d tickets h %d v %d inside P1 %c\n",
            cq29_points[0].owner, cq29_points[0].bar, cq29_points[0].h, cq29_points[0].v,
            cq29_points[1].owner, cq29_points[1].bar, cq29_points[1].h, cq29_points[1].v,
            cq29_points[2].owner, cq29_points[2].bar, cq29_points[2].h, cq29_points[2].v,
            cq29_tickets[0], cq29_tickets[1], cq29_inside < 0 ? '-' : 'A' + cq29_inside);
    }
}

/* Suppress ordinary Versus round scoring/automatic menu exit. Use the same
 * resurrection helper as sv_revive/sv_rise; phase 2 has two hero slots. */
static int cq29_round(uint32_t now)
{
    int w;
    if (!cq_on() || !cq29_ready || !cq29_enabled) return 0;
    if (cq29_winner) return vs_state != 2;   /* (B38) the results' wait and the menu: the Versus state machine's */
    for (w = 0; w < 2; ++w) {
        uint32_t e = w ? coop_p2 : coop_first_char;
        if (w && cq43_solo()) continue;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u)) continue;
        if (vs_fell[w] && !coop_down[w]) { coop_down[w] = 1; coop_down_t[w] = now; }
        if (coop_down[w] && now - coop_down_t[w] >= 5000u) {
            if (!w && (cq42_feel() || cq43_solo())) { cq42_respawn(now); continue; }
            coop_respawn(w); vs_fell[w] = 0;
            if (!w) cq29_was_down = 1;
        }
    }
    return 1;
}

/* Called from vs_results_hud's existing per-frame draw path, before its
 * results-only return. No split-screen code or Survival source is changed. */
static void cq29_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t elements;
    uint32_t el;
    char text[128];
    int row, p = cq29_inside;
    const char *status;
    if (!cq_on() || !cq29_ready || cq29_level != coop_level_n || !cq29_enabled || tmpl < 0x10000u) return;
    if (cq42_safe() && !coop_va_ok(tmpl, 0xDCu)) return;
    if (!elements) elements = xbox_ContiguousAlloc(3u * 0xDCu, 16u);
    if (!elements) return;
    for (row = 0; row < 3; ++row) {
        if (!row && cq42_feel()) snprintf(text, sizeof text, "A[%s] B[%s] C[%s] | HEROES %d VILLANOS %d",
            cq42_mark(0), cq42_mark(1), cq42_mark(2), cq29_tickets[0], cq29_tickets[1]);
        else if (!row) snprintf(text, sizeof text, "A[%s%+d] B[%s%+d] C[%s%+d]  HEROES %d  VILLANOS %d",
            cq29_points[0].owner > 0 ? "H" : cq29_points[0].owner < 0 ? "V" : "--", cq29_points[0].bar,
            cq29_points[1].owner > 0 ? "H" : cq29_points[1].owner < 0 ? "V" : "--", cq29_points[1].bar,
            cq29_points[2].owner > 0 ? "H" : cq29_points[2].owner < 0 ? "V" : "--", cq29_points[2].bar,
            cq29_tickets[0], cq29_tickets[1]);
        else if (row == 2) {
            unsigned age = coop_now() - cq41_start, remaining = age < 720000u ? (720000u - age) / 1000u : 0u;
            unsigned bonus_left = cq41_bonus >= 0 && (int32_t)(cq41_bonus_until - coop_now()) > 0 ? (cq41_bonus_until - coop_now()) / 1000u : 0u;
            int hpct = (int)((int64_t)cq29_tickets[0] * 100 / cq41_initial[0]);
            int vpct = (int)((int64_t)cq29_tickets[1] * 100 / cq41_initial[1]);
            if (!cq41_on("TT_VS_CQNOHUD41") || cq29_winner) continue;
            if (cq41_on("TT_VS_CQNOBONUS") && cq41_bonus >= 0) {
                if (cq41_on("TT_VS_CQNOPACE")) snprintf(text, sizeof text, "TIEMPO %u:%02u H %d%% V %d%% | %c [x2] %u S",
                    remaining / 60u, remaining % 60u, hpct, vpct, 'A' + cq41_bonus, bonus_left);
                else snprintf(text, sizeof text, "PUNTO %c [x2] %u S", 'A' + cq41_bonus, bonus_left);
            } else if (cq41_on("TT_VS_CQNOPACE")) snprintf(text, sizeof text, "TIEMPO %u:%02u | H %d%% V %d%%", remaining / 60u, remaining % 60u, hpct, vpct);
            else continue;
        } else {
            if (cq29_winner) continue;
            if (cq43_solo() && coop_down[0]) {
                uint32_t elapsed = coop_now() - coop_down_t[0];
                if (elapsed < 5000u) snprintf(text, sizeof text, "REAPARICION EN %u S", (5999u - elapsed) / 1000u);
                else snprintf(text, sizeof text, "BUSCANDO UNA REAPARICION SEGURA");
            } else if (cq43_solo() && p < 0 && coop_va_ok(coop_first_char, 0x500u)) {
                float here[3], best = 1e30f; int j, next = -1;
                sv26_xyz26(coop_first_char, here);
                for (j = 0; j < 3; ++j) if (cq29_points[j].owner <= 0) {
                    float distance = cq29_d2(here, cq29_points[j].p);
                    if (distance < best) { best = distance; next = j; }
                }
                if (next >= 0) snprintf(text, sizeof text, "OBJETIVO %c A %.0f U", 'A' + next, sqrtf(best));
                else snprintf(text, sizeof text, "MANTEN A, B Y C");
            } else {
            if (p < 0) continue;
                status = cq29_points[p].h && cq29_points[p].v
                    && (cq43_solo() || cq29_points[p].h == cq29_points[p].v) ? "EN DISPUTA"
                    : cq29_points[p].v > cq29_points[p].h ? "PERDIENDO"
                    : cq29_points[p].bar < 100 ? "CAPTURANDO" : "DEFENDIENDO";
                if (cq43_solo()) snprintf(text, sizeof text, "PUNTO %c: %s | CONTROL %d%%",
                    'A' + p, status, (cq29_points[p].bar + 100) / 2);
                else snprintf(text, sizeof text, "PUNTO %c: %s", 'A' + p, status);
            }
        }
        el = elements + (uint32_t)row * 0xDCu;
        coop_el_copy(el, tmpl);
        MEM32(el + 8) = 8; MEM32(el + 0xC) = 100u + (uint32_t)row * 24u;
        MEM32(el + 0x10) = 624; MEM32(el + 0x14) = 24;
        MEM32(el + 0x20) = 0xFF40E0FFu;
        coop_el_text(el, text); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}

/* (B33) Coordinate variant of B27's actor move order. 53CC0 takes a
 * four-word vector by value, then run, tolerance, callback, side, direct.
 * It cancels/replaces through the same native type-8 order manager. */
static int cq33_move(uint32_t e, const float *p)
{
    uint32_t c = MEM32(e + 0x494u), in8 = 8u;
    uint32_t mv[9] = { 0, 0, 0, 0, 0, 0x40000000u, 0, 1u, 0 };
    if (!cq_alive(e) || !coop_va_ok(c, 0x240u)
        || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) return 0;
    memcpy(mv, p, 3u * sizeof(float));
    tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
    tt_gcall(0x00053CC0u, c, 9, mv);
    return 1;
}

/* B27 side numbering: 0 villains, 1 allies. */
static int cq33_pushing(uint32_t e, uint32_t now)
{
    int side, i;
    if (!cq29_enabled || now - cq33_push >= 4000u) return 0;
    for (side = 0; side < 2; ++side)
        for (i = 0; i < cq33_nmarch[side]; ++i)
            if (cq33_march[side][i] == e) return 1;
    return 0;
}

static void cq33_frame(uint32_t now, int reinf_ms)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    const char *s;
    int i, side, alive = 0;
    if (!cq_on() || !cq29_enabled || cq29_winner) return;
    if (!cq33_ready) {
        for (i = 0; i < coop_nchars && cq33_nallies < COOP_MAXCHARS; ++i) {
            uint32_t e = coop_chars[i];
            int j;
            if (e == coop_first_char || e == coop_p2 || e < 0x10000u
                || !coop_va_ok(e, 0x500u)
                || (MEM32(e + 0x114u) != 2u && MEM32(e + 0x114u) != 23u)) continue;
            for (j = 0; j < cq33_nallies && cq33_allies[j].actor != e; ++j) {}
            if (j < cq33_nallies) continue;
            cq33_allies[j].actor = e; cq33_allies[j].name = MEM32(e + 0x18u);
            cq33_allies[j].hp = (int32_t)MEM32(e + 0x300u);
            ++cq33_nallies;
            alive += cq_soldier(e, 1);
        }
        s = getenv("TT_VS_CQACAP"); cq33_acap = s ? atoi(s) : alive;
        if (cq33_acap < 0) cq33_acap = 0;
        if (cq33_acap > COOP_MAXCHARS) cq33_acap = COOP_MAXCHARS;
        cq33_ready = 1;
        tt_dbg("[CQ] allies start %d roster %d cap %d\n", alive, cq33_nallies, cq33_acap);
    }
    alive = 0;
    for (i = 0; i < coop_nchars; ++i) alive += cq_soldier(coop_chars[i], 1);
    for (i = 0; i < cq33_nallies; ++i) {
        uint32_t e = cq33_allies[i].actor, c, vt, one = 1, zero = 0;
        float p[3], source[3];
        int k, front, dead, present = 0, found = 0;
        const float *from;
        for (k = 0; k < coop_nchars; ++k) if (coop_chars[k] == e) { present = 1; break; }
        if (!present || e == coop_first_char || e == coop_p2 || !coop_va_ok(e, 0x500u)
            || MEM32(e + 0x18u) != cq33_allies[i].name
            || (MEM32(e + 0x114u) != 2u && MEM32(e + 0x114u) != 23u)) continue;
        dead = !cq_alive(e);
        if (dead) { if (!cq33_allies[i].dead) cq33_allies[i].dead = now | 1u; }
        else cq33_allies[i].dead = 0;
        if (!cq33_acap || cq29_tickets[0] <= 0 || alive > cq33_acap
            || (dead && (alive >= cq33_acap || now - cq33_allies[i].dead < 12000u))
            || (!dead && (MEM32(e + 0x110u) & 0x9000u) == 0x9000u)
            || now - cq33_reinf < (uint32_t)reinf_ms) continue;
        /* Do not revive an identity still owned by a native ready list. */
        if ((MEM32(e + 0x110u) & 0x200000u) || sv_owner(e) || cq33_allies[i].hp <= 0) continue;
        c = MEM32(e + 0x494u); vt = MEM32(e);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e
            || !coop_va_ok(vt, 0x34u) || !MEM32(vt + 0x30u)) continue;
        source[0] = MEMF(e + 0xF0u); source[1] = MEMF(e + 0xF4u); source[2] = MEMF(e + 0xF8u);
        if (!dead && sv26_seen(source)) continue;
        front = cq29_front(1);
        from = front >= 0 ? cq29_points[front].p : cq29_bases[0];
        for (k = 0; k < 8; ++k) {
            float view[3], d;
            if (!tt_vs_spot_from(from[0], from[1], 6.0f, 6.0f + 2.0f * (float)k, 20.0f, p)) continue;
            d = cq29_d2(from, p);
            if (!(d >= 36.0f && d <= 400.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
            memcpy(view, p, sizeof view); view[2] += 0.5f; /* sv_put's actual Z */
            if (!sv26_seen(view)) { found = 1; break; }
        }
        if (!found) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] ally wait e %08X no hidden site front %c\n", e, front < 0 ? '-' : 'A' + front);
            continue;
        }
        /* B29 has already observed/debited this death before this helper.
         * Re-arm its ledger now: the reinforcement never charges again. */
        sv_put(e, p);
        if (!(MEM32(e + 0x110u) & 0x1000u)) tt_gcall(MEM32(vt + 0x30u), e, 1, &one);
        if (dead) {
            tt_foe_revive(e, cq33_allies[i].hp);
            tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        }
        MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
        cq29_death(e, 0, cq_alive(e));
        cq33_allies[i].dead = 0; cq33_reinf = now;
        if (dead && cq_alive(e)) ++alive;
        cq33_move(e, from);
        tt_dbg("[CQ] ally reinforcement e %08X dead %d alive %d cap %d front %c hidden 1 charge 0 tickets h %d to %.1f %.1f %.1f\n",
            e, dead, alive, cq33_acap, front < 0 ? '-' : 'A' + front,
            cq29_tickets[0], p[0], p[1], p[2] + 0.5f);
        break; /* at most one per cadence */
    }
    if (now - cq33_push < 4000u) return;
    cq33_push = now;
    s = getenv("TT_VS_CQPUSH");
    {
        int percent = s ? atoi(s) : 50;
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        for (side = 0; side < 2; ++side) {
            int owner = side ? 1 : -1, front = cq29_front(owner), target = -1;
            int total = 0, quota, n;
            float best = 1e30f;
            const float *from = front >= 0 ? cq29_points[front].p : cq29_bases[side ? 0 : 1];
            cq33_nmarch[side] = 0;
            /* (B38) first its own point under attack (the most attackers there); then the nearest it does not own */
            {
                int most = 0;
                for (i = 0; i < 3; ++i) if (cq29_points[i].owner == owner && !getenv("TT_VS_CQNODEFEND")) {
                    int foes = side ? cq29_points[i].v : cq29_points[i].h;
                    if (foes > most) { most = foes; target = i; }
                }
            }
            if (target < 0) for (i = 0; i < 3; ++i) if (cq29_points[i].owner != owner) {
                float d = cq29_d2(from, cq29_points[i].p);
                if (target < 0 || d < best) { target = i; best = d; }
            }
            if (!side && cq41_counter_active(now)) target = cq41_counter_target;
            for (i = 0; i < coop_nchars; ++i) total += cq_soldier(coop_chars[i], side);
            /* A fixed third of pushes attacks rather than endlessly defending.
             * Only existing allies move; HOLE has no safe ally donor. */
            if (side && cq41_f1() && cq41_on("TT_VS_CQNOPACE") && !s) {
                percent = 80;
                if (cq33_turn % 3u == 0u) {
                    int nearest = -1; float nd = 1e30f;
                    for (i = 0; i < 3; ++i) if (cq29_points[i].owner != owner) {
                        float d = cq29_d2(from, cq29_points[i].p);
                        if (nearest < 0 || d < nd) { nearest = i; nd = d; }
                    }
                    if (nearest >= 0) target = nearest;
                }
            }
            quota = total * percent / 100; /* floor: never exceed the fraction */
            if (!side && cq41_counter_active(now)) quota = total * 75 / 100;
            if (!side && cq41_counter_active(now) && quota < 6) quota = total < 6 ? total : 6;
            if (target >= 0 && coop_nchars > 0) for (n = 0; n < coop_nchars && cq33_nmarch[side] < quota; ++n) {
                uint32_t e = coop_chars[(n + cq33_turn % (uint32_t)coop_nchars) % coop_nchars];
                if (!cq_soldier(e, side) || !cq29_up(e, -1)) continue;
                if (cq33_move(e, cq29_points[target].p)) cq33_march[side][cq33_nmarch[side]++] = e;
            }
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] push side %d count %d target %c\n",
                side, cq33_nmarch[side], target < 0 ? '-' : 'A' + target);
        }
    }
    ++cq33_turn;
}

static void cq_frame(uint32_t now)
{
    cq12_lean_init();   /* (CQ12L) */
    static unsigned level;
    static int initialized, ticked;
    static uint32_t last_tick, last_log, last_reinf, reinf_k;
    static int ordered[2], reinforcements;
    struct cq_candidate { uint32_t actor, target; float distance2; } candidates[256];
    int standing[2] = { 0, 0 }, with_target[2] = { 0, 0 };
    int cap, side, i, reinf_ms, have_base, hero_ground = 0, far_off = getenv("TT_VS_CQNOFAR") != NULL;
    float range, base[3];
    const char *s;
    if (!cq_on()) { cq29_ready = 0; initialized = 0; cq42_wait_live = 0; return; }
    if (cq43_solo() && coop_va_ok(coop_p2, 0x500u)) {
        if (!coop_down[1]) { coop_down[1] = 1; coop_down_t[1] = now; }
        MEM32(coop_p2 + 0x2FCu) = 1u; vs_fell[1] = 0;
        if (MEM32(coop_p2 + 0x110u) & 0x20000u) vs_show(coop_p2, 0);
    }
    if (cq42_safe()) {
        /* Restart Match/Round can reuse coop_level_n and keep CQ env forced.
         * The new countdown token is the stable generation in that case. */
        if (vs_state == 3 && cq42_round_epoch != vs_t) {
            cq42_round_epoch = vs_t; cq42_wait_live = 1;
            cq29_ready = 0; initialized = 0;
        }
        if (cq42_wait_live && vs_state != 0) return;
    }
    cq29_frame(now);   /* (B29) per-frame deaths, hold, respawn; capture at 1 Hz */
    if (cq29_enabled && cq29_winner) return;

    if (!initialized || level != coop_level_n) {
        initialized = 1;
        level = coop_level_n;
        ticked = 0;
        last_tick = now;
        last_log = now;
        last_reinf = now;
        reinf_k = 0;
        reinforcements = 0;
        ordered[0] = ordered[1] = 0;
        for (i = 0; i < 256; ++i) {
            cq_orders[i].actor = cq_orders[i].target = cq_orders[i].time = 0;
        }
    }
    if (ticked && now - last_tick < 1000u) return;
    last_tick = now;

    s = getenv("TT_VS_CQACTIVE");
    cap = s ? atoi(s) : 16;
    if (cap < 1) cap = 1;
    if (cap > 64) cap = 64;
    s = getenv("TT_VS_CQRANGE");
    range = s ? (float)atof(s) : 60.0f;
    if (!(range >= 5.0f)) range = 5.0f;
    if (range > 500.0f) range = 500.0f;
    s = getenv("TT_VS_CQREINFMS");
    reinf_ms = s ? atoi(s) : 1500;
    if (reinf_ms < 200) reinf_ms = 200;
    if (reinf_ms > 20000) reinf_ms = 20000;
    if (cq41_on("TT_VS_CQNOPACE")) {
        int d = cq41_diff();
        if (!getenv("TT_VS_CQACTIVE")) cap = MEM32(0x1BB2A4u) == 10u ? 12 : 16;
        if (!getenv("TT_VS_CQACTIVE") && d == 0) cap = cap * 3 / 4;
        if (!getenv("TT_VS_CQACTIVE") && d == 2) cap = cap * 5 / 4;
        if (!getenv("TT_VS_CQREINFMS")) reinf_ms = d == 0 ? 2500 : d == 2 ? 1000 : 2000;
    }
    s = getenv("TT_VS_CQVBASE");
    have_base = s && sscanf(s, "%f,%f,%f", &base[0], &base[1], &base[2]) == 3;
    if (!s && MEM32(0x1BB2A4u) == 9u) { base[0] = 169.0f; base[1] = 107.2f; base[2] = 23.5f; have_base = 1; }   /* (B28) the Deeping Wall: the villains' base, as tried in B27 */
    else if (!s && cq29_enabled) { memcpy(base, cq29_bases[1], sizeof base); have_base = 1; }   /* (B38) the other Conquest maps: their villains' base */
    if (cq29_enabled && !cq43_solo()) {
        int front = cq29_front(-1);
        if (front >= 0) {
            memcpy(base, cq29_points[front].p, sizeof base); have_base = 1;
        }
    }
    if (!ticked) tt_dbg("[CQ] on: level %u, cap %d, range %.0f\n", level, cap, range);
    ticked = 1;

    cq41_recycle(now);
    cq33_frame(now, reinf_ms);   /* B33, after B29 death ledger, before battle orders */

    /* Optional (TT_VS_CQKEEPOBJ=1): keep the elves (side 23, 'ElvenWarriorObj*') topped up.
     * Off by default: the Eye came from a Fellowship companion of type 2
     * ('variableFellowObj2'), now blocked in cq_block_failcam (b27_t7). */
    s = getenv("TT_VS_CQKEEPOBJ");
    if (s && atoi(s)) {
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i];
            if (cq_alive(e) && MEM32(e + 0x114u) == 23u
                && (int32_t)MEM32(e + 0x2FCu) < (int32_t)MEM32(e + 0x300u))
                MEM32(e + 0x2FCu) = MEM32(e + 0x300u);
        }
    }

    for (side = 0; side < 2; ++side) {
        int count = 0;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i], target;
            float distance2;
            int pos, j;
            if (!cq_soldier(e, side)) continue;
            ++standing[side];
            if (!side && cq_alive(coop_first_char)
                && MEM32(e + 0x2ECu) == MEM32(coop_first_char + 0x2ECu)
                && fabsf(MEMF(e + 0xF8u) - MEMF(coop_first_char + 0xF8u)) < 4.0f
                && cq_distance2(e, coop_first_char) <= range * range) ++hero_ground;
            if (cq33_pushing(e, now) && (!cq43_solo() || !cq_alive(coop_first_char)
                || cq_distance2(e, coop_first_char) > 36.0f)) continue; /* leave this fraction on objective duty */
            target = cq_nearest(e, side, &distance2);
            /* (B39) Conquest: villains beyond range may still be picked, so
             * the reinforcement branch below can bring idle far ones in. */
            if (!target || (!(distance2 <= range * range)
                && !(!side && cq29_enabled && have_base && !far_off))) continue;
            /* Keep the closest cap entries, in ascending distance order. */
            pos = 0;
            while (pos < count && candidates[pos].distance2 <= distance2) ++pos;
            if (pos >= cap) continue;
            if (count < cap) ++count;
            for (j = count - 1; j > pos; --j) candidates[j] = candidates[j - 1];
            candidates[pos].actor = e;
            candidates[pos].target = target;
            candidates[pos].distance2 = distance2;
        }
        for (i = 0; i < count; ++i) {
            uint32_t e = candidates[i].actor, target = candidates[i].target;
            if (!side && (!(candidates[i].distance2 <= range * range) || MEM32(e + 0x2ECu) != MEM32(target + 0x2ECu)
                || fabsf(MEMF(e + 0xF8u) - MEMF(target + 0xF8u)) >= 4.0f)) {
                float p[3], from[3];
                if (!have_base || !cq_alive(coop_first_char) || hero_ground >= cap
                    || now - last_reinf < (uint32_t)reinf_ms + (cq41_f1() && cq41_on("TT_VS_CQNOPACE")
                        && !getenv("TT_VS_CQREINFMS") ? (MEM32(0x1BB2A4u) == 9u ? 500u : 1000u) : 0u)) continue;
                from[0] = MEMF(e + 0xF0u);
                from[1] = MEMF(e + 0xF4u);
                from[2] = MEMF(e + 0xF8u);
                p[0] = base[0] + (float)(reinf_k % 5u) * 1.5f;
                p[1] = base[1] + (float)(reinf_k / 5u % 5u) * 1.5f;
                p[2] = base[2];
                if (cq43_solo()) {
                    float view[3];
                    if (sv26_seen(from) || !sv26_ground26(p, 6.0f, 18.0f)) { ++reinf_k; continue; }
                    memcpy(view, p, sizeof view); view[2] += 0.5f;
                    if (!(sv26_distance(view, 0) >= 30.0f) || sv26_seen(view)) { ++reinf_k; continue; }
                }
                sv_put(e, p);
                if (!(MEM32(e + 0x110u) & 0x1000u)) {
                    uint32_t one = 1;
                    tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one);
                }
                MEM8(e + 0x3B8u) = 0;
                MEM32(e + 0x110u) |= 0x9000u;
                ordered[side] += cq_engage(e, target, now);
                last_reinf = now;
                ++reinf_k;
                ++reinforcements;
                tt_dbg("[CQ] reinforcement e %08X from %.1f %.1f %.1f to %.1f %.1f %.1f front %c\n",
                       e, from[0], from[1], from[2], p[0], p[1], p[2],
                       cq29_enabled && cq29_front(-1) >= 0 ? 'A' + cq29_front(-1) : '-');
                continue;
            }
            ordered[side] += cq_engage(e, target, now);
        }
    }

    if (getenv("TT_VS_CQLOG") && now - last_log >= 5000u) {
        uint32_t side_values[12];
        int side_counts[12] = { 0 }, nsides = 0, hp = 0;
        int in_range = 0, same_pm = 0, near_z = 0, used;
        char sides[384];
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i];
            if (e != coop_first_char && e != coop_p2 && cq_alive(e)) {
                uint32_t value = MEM32(e + 0x114u);
                int j;
                for (j = 0; j < nsides && side_values[j] != value; ++j) {}
                if (j < nsides) ++side_counts[j];
                else if (nsides < 12) {
                    side_values[nsides] = value;
                    side_counts[nsides++] = 1;
                }
            }
            if (cq_soldier(e, 0)) {
                float distance2;
                uint32_t target = cq_nearest(e, 0, &distance2);
                if (target && distance2 <= range * range) {
                    ++in_range;
                    if (MEM32(e + 0x2ECu) == MEM32(target + 0x2ECu)) ++same_pm;
                    if (fabsf(MEMF(e + 0xF8u) - MEMF(target + 0xF8u)) < 4.0f) ++near_z;
                }
            }
            for (side = 0; side < 2; ++side) {
                if (cq_soldier(e, side)) {
                    uint32_t c = MEM32(e + 0x494u);
                    if (coop_va_ok(c, 0x240u) && MEM32(c + 0x98u) != 0) ++with_target[side];
                }
            }
        }
        if (coop_first_char >= 0x10000u && coop_va_ok(coop_first_char, 0x500u))
            hp = (int32_t)MEM32(coop_first_char + 0x2FCu);
        tt_dbg("[CQ] t %u villains %d standing, %d ordered, %d with a target | allies %d standing, %d ordered, %d with a target | P1 hp %d | reinforcements %d\n",
               now, standing[0], ordered[0], with_target[0],
               standing[1], ordered[1], with_target[1], hp, reinforcements);
        used = snprintf(sides, sizeof sides, "[CQ] sides:");
        for (i = 0; i < nsides; ++i)
            used += snprintf(sides + used, sizeof sides - (size_t)used,
                             " v%u=%d", side_values[i], side_counts[i]);
        tt_dbg("%s\n", sides);
        tt_dbg("[CQ] reach: villains in range %d, same pathmap %d, |dz|<4 %d\n",
               in_range, same_pm, near_z);
        ordered[0] = ordered[1] = 0;
        reinforcements = 0;
        last_log = now;
    }
}

int cq_block_end(uint32_t code)
{
    static unsigned count;
    if (cq_on() && code == 5 && coop_first_char >= 0x10000u
        && coop_va_ok(coop_first_char, 0x500u)
        && (int32_t)MEM32(coop_first_char + 0x2FCu) > 0) {
        ++count;
        if (count == 1u || count % 60u == 0u)
            tt_dbg("[CQ] mission end 5 blocked (P1 alive, hp %d) count %u\n",
                   (int32_t)MEM32(coop_first_char + 0x2FCu), count);
        return 1;
    }
    return 0;
}

/* (B27) The mission-failed camera (Eye, mode 20) is prepared by sub_000695F0, called from the
 * damage code (0x843B0) when a protected actor of type 2 dies. In conquest, with P1 alive, skip
 * it (the override pops ret 16 = 20 bytes). Args: [esp+4] the actor that died. */
int cq_block_failcam(void)
{
    static unsigned count;
    uint32_t actor = MEM32(esp + 4u);
    if (!cq_on() || !cq_alive(coop_first_char)) return 0;
    ++count;
    tt_dbg("[CQ] failure camera blocked #%u: actor %08X side %u, caller %08X\n", count, actor,
           coop_va_ok(actor, 0x500u) ? MEM32(actor + 0x114u) : 0xFFFFFFFFu, MEM32(esp));
    return 1;
}

#endif /* B44 archive */

/* (The128ReBits v2, B27) Conquista fase 1: motor de batalla;
 * off unless TT_VS_CONQUEST=1. */

static int cq_on(void)
{
    extern int tt_vs_conquest(void); const char *s = getenv("TT_VS_CONQUEST");   /* (B28: or the main menu's Conquest) */
    return s ? atoi(s) == 1 : tt_vs_on() && tt_vs_conquest();
}

/* B44: the only gameplay selector. CLASSIC=1 projects to 28a17be. */
static int cq44_simple(void)
{
    const char *s = getenv("TT_VS_CQCLASSIC");
    return !(s && !strcmp(s, "1"));
}
static int cq43_solo(void) { return cq_on() && cq44_simple(); }
static int cq_player_villain(void)
{
    extern int tt_cq_player_villain(void);
    return cq44_simple() && tt_cq_player_villain();
}
static int cq_soldier(uint32_t e, int side);
static int cq_player_spawn(float *p);
static int cq_merit, cq_promoted;
static uint32_t a10as_t; static int a10as_fail;   /* (A10AS) the hero swap's retry clock and failures */
static int cq_spawn_class, cq_archer, cq_spawn_confirmed;
static uint32_t cq_spawn_buttons;
static int cq_spawn_menu_on(void)
{
    extern int tt_cqx_on(void);
    return tt_cqx_on() && tt_vs_cpu(0) == 0 && !getenv("TT_VS_OLDCQ9P") && !getenv("TT_VS_CQNOPOSTSPAWN");
}
int tt_cq_friendly_hit(uint32_t src, uint32_t v)   /* (C35FF) v is on player 1's side (not player 1) */
{
    uint32_t r;
    (void)src;
    if (!cq_on() || getenv("TT_VS_CQFRIENDLYFIRE") || v == coop_first_char) return 0;
    r = MEM32(v + 0x114u);
    return cq_player_villain() ? r == 3u : (r == 2u || r == 23u);
}
static int cq_merit_enabled(void)
{
    return cq43_solo() && !getenv("TT_VS_CQNOSOLDIER");
}
static void cq_earn_merit(int amount)
{
    if (cq_merit_enabled() && !cq_promoted && cq_merit < 5) {
        cq_merit += amount;
        if (cq_merit > 5) cq_merit = 5;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ49] merit %d/5\n", cq_merit);
    }
}
/* (C6S) the factions by map (options.c) */
static int cq6s_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDC6S") == NULL; tt_dbg("[C6S] Conquest sides: %s\n", v ? "factions by map (menu Side row, HUD names, capture notices)" : "TT_VS_OLDC6S=1, as before"); } return v; }
static const char *cq_fac(int villain) { extern const char *tt_cq_faction_at(int level, int villain); return tt_cq_faction_at((int)MEM32(0x1BB2A4u), villain); }
static int cq6s_t0, cq6s_low[2];
static void cq6s_capture(int j, int previous, int owner);
static void cq6s_low_check(void);
static uint32_t cq44_start, cq44_epoch;
static int cq44_wait_live, cq44_results_sent;
#define CQ_MAXPTS 5   /* (C7H) Amon Hen's five */
static int cq7h_on(void) { return MEM32(0x1BB2A4u) == 4u && !getenv("TT_VS_CQNOAMON"); }
static int cq7h_route(uint32_t e, int point, float *p);   /* (C7H2) */
static int cq7h_spawn(int owner, float *p);   /* (C7H3) */
static int cq3d_near;   /* (REV3D) the last cq7h_spawn site was near player 1 */
static int cq9p_force = -1;   /* (CQ9P) player 1's spawn being placed: -1 the front, -2 the base, else a point */
static int cq9p_get(void);
static int cqx_lane_spot(const float *here, float *ground);
static void cq9p_hud(uint32_t tmpl);
static uint32_t cq9t_epoch, cq9t_t, cq9t_last; static float cq9t_p[3];   /* (CQ9T) the rally banner */
static int cq9t_ok(void);
static void cq9t_draw(uint32_t tmpl);
/* CQ19P: leave the pre-1412 archive and prologue untouched. */
#undef CQ_MAXPTS
#define CQ_MAXPTS 7
static int cq19_seven(void) { return cq7h_on() && !getenv("TT_VS_OLDCQ19P"); }
static int cq19_east(void) { return getenv("TT_VS_CQ19F") && atoi(getenv("TT_VS_CQ19F"))==1?5:6; }
static int cq19_node(int j,uint32_t pm,float *out);
static int cqpmx_pm_at(const float *q);
static int cq19_classes(void);
static void cq9r_hud(uint32_t tmpl);   /* (CQ9R) */
static int cqs_frozen(uint32_t e, uint32_t now);   /* (C7I2) */
/* (C7H3) the dynamic heat: +1 a kill by player 1, -1 each 10 s; its level 0-4 makes the enemy respawn sooner, hit
 * harder and send more hunters after player 1. TT_VS_CQNODYN off */
static float cqd_heat; static uint32_t cqd_t, cqd_hunt; static int cqd_lvl, cqd_kills;
static uint32_t cqd_h_e[6], cqd_h_until[6]; static int cqd_h_walk[6] = { -1, -1, -1, -1, -1, -1 };   /* (FIN10H) point a far hunter walks to */ static int cqd_h_deep[6];   /* (FIN10J) back on the route from a wall: on it to 10 u */
static uint32_t cqs_surge_until;   /* (C7H4) a stalemate broken: the enemy all on his attack point till then */
static int cq9u_point = -1; static uint32_t cq9u_until;   /* (CQ9U) player 1's attack order: its point, its end */
static int cq9u_on(void);
static void cq9u_draw(uint32_t tmpl);
static int cq9v_overtime(uint32_t now, int h, int v);   /* (CQ9V) */
static int cqtw_winner(int h, int v);   /* (CQTIMEWIN) */
static void cqmr_goal(uint32_t e, uint32_t c, const float *p, uint32_t now);   /* (CQMARCH) */
static int cq9w_damage(uint32_t victim, uint32_t source, int damage);   /* (CQ9W) the forge */
static void cq9w_draw(uint32_t tmpl);
static uint32_t cq9x_until, cq9x_epoch; static int cq9x_n, cq9x_paid;   /* (CQ9X) wanted: its end */
static int cq9x_damage(uint32_t victim, uint32_t source, int damage);
static void cq9x_mark(uint32_t now);
static void cq9x_frame(uint32_t now);
static void cq9x_draw(uint32_t tmpl);
#define CQ9Y_N 4
static float cq9y_p[CQ9Y_N][3]; static uint32_t cq9y_t[CQ9Y_N], cq9y_epoch; static int cq9y_got, cq9y_denied;   /* (CQ9Y) the tokens */
static void cq9y_drop(uint32_t e);
static int cq9k_foe(void);
static void cq9y_frame(uint32_t now);
static void cq9y_draw(uint32_t tmpl);
static uint32_t cq9z_t, cq9z_e; static float cq9z_p[3];   /* (CQ9Z) the last blow on player 1: its maker, where, when */
static int cq9z_damage(uint32_t victim, uint32_t source, int damage);
static int cq9z_edge(float ox, float oy, float px, float py, float rx, float ry, float *hx, float *hy, float *ahead);
static void cq9z_draw(uint32_t tmpl);
#define CQ10A_N 4
static uint32_t cq10a_e[CQ10A_N], cq10a_until, cq10a_next, cq10a_epoch; static int cq10a_n, cq10a_slain_n;   /* (CQ10A) the marked foes */
static int cq10a_damage(uint32_t victim, uint32_t source, int damage);
static void cq10a_slain(uint32_t e);
static void cq10a_frame(uint32_t now);
static void cq10a_draw(uint32_t tmpl);
#define CQ10B_N 6
static uint32_t cq10b_e[CQ10B_N], cq10b_until, cq10b_next, cq10b_epoch, cq10b_tick; static int cq10b_n;   /* (CQ10B) the escort */
static int cq10b_follows(uint32_t e, uint32_t now);
static int cq10b_damage(uint32_t victim, uint32_t source, int damage);
static void cq10b_frame(uint32_t now);
static void cq10b_draw(uint32_t tmpl);
static uint32_t cq10d_t, cq10d_next, cq10d_epoch, cq10d_tick; static int cq10d_state, cq10d_home = -1, cq10d_n, cq10d_caps, cq10d_lost; static float cq10d_p[3];   /* (CQ10D) the foe's pennant */
static int cq10d_damage(uint32_t victim, uint32_t source, int damage);
static void cq10d_frame(uint32_t now);
static void cq10d_draw(uint32_t tmpl);
static uint32_t cq10e_e, cq10e_t, cq10e_next, cq10e_epoch, cq10e_tick, cq10e_ftick; static int cq10e_to = -1, cq10e_n, cq10e_done, cq10e_lost;   /* (CQ10E) the messenger */
static int cq10e_is(uint32_t e, uint32_t now);
static int cq10e_damage(uint32_t victim, uint32_t source, int damage);
static void cq10e_frame(uint32_t now);
static void cq10e_draw(uint32_t tmpl);
static uint32_t cq10f_epoch, cq10f_next, cq10f_t; static int cq10f_live, cq10f_ours, cq10f_k, cq10f_n, cq10f_hf, cq10f_ho; static float cq10f_p[3];   /* (CQ10F) the catapults */
static void cq10i_frame(uint32_t now); static void cq10i_draw(uint32_t tmpl);   /* (CQ10I) to the fight */
static uint32_t cq10l_e, cq10l_t0, cq10l_until, cq10l_next, cq10l_epoch; static int cq10l_n, cq10l_slain, cq10l_blown, cq10l_mine;   /* (CQ10L) the horn blower; (CQ10M) player 1's */
static int cq10l_damage(uint32_t victim, uint32_t source, int damage);
static void cq10l_frame(uint32_t now); static void cq10l_draw(uint32_t tmpl);
static uint32_t cq10n_e, cq10n_t0, cq10n_next, cq10n_epoch, cq10n_held, cq10n_last; static int cq10n_n, cq10n_mine, cq10n_lost;   /* (CQ10N) the wounded ally */
static int cq10n_damage(uint32_t victim, uint32_t source, int damage);
static void cq10n_frame(uint32_t now); static void cq10n_draw(uint32_t tmpl);
static uint32_t cq10o_e, cq10o_t0, cq10o_next, cq10o_epoch, cq10o_tick, cq10o_glow; static int cq10o_n, cq10o_slain, cq10o_heals;   /* (CQ10O) the enemy healer */
static void cq10o_frame(uint32_t now); static void cq10o_draw(uint32_t tmpl);
static uint32_t cq10p_e, cq10p_t0, cq10p_next, cq10p_epoch, cq10p_scan; static int32_t cq10p_mx0; static int cq10p_vk, cq10p_n, cq10p_mine;   /* (CQ10P) the enemy veteran */
static void cq10p_frame(uint32_t now); static void cq10p_draw(uint32_t tmpl);
static uint32_t cq10r_epoch, cq10r_scan, cq10r_rr; static int cq10r_n, cq10r_paid;   /* (CQ10R) assists */
static void cq10r_frame(uint32_t now);
static uint32_t cq10s_epoch; static int cq10s_n;   /* (CQ10S) close calls */
static void cq10s_frame(uint32_t now);
static void cq10t_frame(uint32_t now);
static void cq10u_frame(uint32_t now);
static void cq10z_frame(uint32_t now);
static void cq11a_frame(uint32_t now);
static void cq11b_frame(uint32_t now);
static void cq11c_last(uint32_t now, int h, int v);
static void cq11d_frame(uint32_t now);
static void cq11d_end(int winner);
static void cq11e_first(uint32_t e, int oldside);
static void cq11f_frame(uint32_t now);   /* (CQ11F) the bow */
static void cq11f_slain(uint32_t e);
static uint32_t cq9e_who(uint32_t src);
static uint32_t cq10j_hurt;   /* (CQ10J) the last blow on player 1, for CQ10I */
static void cq10f_frame(uint32_t now);
static void cq10f_draw(uint32_t tmpl);
static void cq9_kill(uint32_t now);   /* (CQ9A) */
static void cq9_capture(int j, int owner, uint32_t now);
static int cq9_frame(uint32_t now, int h, int v);
static int cq9c_damage(uint32_t victim, uint32_t source, int d);   /* (CQ9C) */
static int cq13h_damage(uint32_t victim, uint32_t source, int d);   /* (CQ13H) the AI hero's blows */
static int c35d_hero_blow(uint32_t victim, uint32_t source, int d);   /* (C35D) */
static uint32_t cq13h_e[2];   /* (CQ13H) the AI hero of each side (cq_soldier's side) */
static void cq13h_frame(uint32_t now); static void cq13h_draw(uint32_t tmpl);   /* (CQ13H) */
static void cqph_frame(uint32_t now); static int cqph_act(void); static int cqph_held(uint32_t e); static int cqph_home(int sd); static int cqph_k2[2];   /* (CQPHASE) versus_cqphase.inc */
static int cqb_damage(uint32_t victim, uint32_t attacker, uint32_t source, int damage, int enemy); static void cqb_frame(uint32_t now); static void jf_cq_frame(uint32_t now);
static void cqdbg_hit(uint32_t victim, uint32_t source, int in, int out); static void cqdbg_draw(uint32_t tmpl);   /* (CQDBG) versus_cqboss.inc */
static unsigned cq19u_dropped;
static int cq19_menu,cq19_offer,cq19_warn,cq19_extended,cq19_r3;
static uint32_t cq9p_epoch; static int cq9p_pick=-1;
static int cq19_hero(void) { return !getenv("TT_VS_OLDCQ19H") && cq43_solo() && !tt_vs_cpu(0) &&
    !getenv("TT_VS_OLDCQ9P") && !getenv("TT_VS_CQNOPOSTSPAWN"); }
static int cq19_menu_on(void) { return cq_spawn_menu_on() || cq19_hero() || cq19_classes(); }
static void cq9p_frame(uint32_t now);
static int cq19_default_class(void);
static int cq19_cls=-1;
static unsigned cq19_class_level=~0u;
static uint32_t cq19_reload;
static int cq19_classes(void)
{
    return !getenv("TT_VS_OLDCQ19K") && cq43_solo() && !tt_vs_cpu(0) && !tt_vs_cq_party()
        && !getenv("TT_VS_OLDCQ9P") && !getenv("TT_VS_CQNOPOSTSPAWN");
}
int tt_cq19_class_live(void)
{
    return cq19_cls>=0 && cq19_class_level==coop_level_n && cq19_classes()?cq19_cls:-1;
}
static uint32_t cq19_body(int role,const float *p);
static int cq19_change(int role,const float *p);
static void cq19_run(uint32_t now);
static uint32_t cq19_stunned,cq19_guard[2],cq19_guard_until;
static void cqb_draw(uint32_t tmpl); static const char *cqb_class_line(void); static int cqb_class_on(void); static int cq3_cls(void);   /* (CQBOSS, CQCLASS) versus_cqboss.inc */
/* (CQ13N) fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay.
   TT_VS_OLDCQ13N=1 all as before */
static int cq13n_quiet(void) { return !getenv("TT_VS_OLDCQ13N"); }
static void cq9c_frame(uint32_t now);
static void cq9d_frame(uint32_t now);   /* (CQ9D) */
static int cq9i_bar(int j, int bar, uint32_t now);   /* (CQ9I) */
static int cq9s_rate(int n)   /* (CQ9S) an uncontested capture's step a second, by the men on the point */
{
    if (getenv("TT_VS_OLDCQ9S") || !cq43_solo() || n < 2) return 20;
    return n >= 3 ? 30 : 25;
}
static void cq9i_draw(uint32_t tmpl);
static int cq9j_extra(int side);   /* (CQ9J) the key point: one more for its owner in the bleed */
static void cq9j_draw(uint32_t tmpl);
static void cq9l_frame(uint32_t now);   /* (CQ9L) the supply crate */
static void cq9l_draw(uint32_t tmpl);
static void cq9n_cry(uint32_t now);   /* (CQ9N) the war cry */
static int cq9n_damage(uint32_t victim, uint32_t attacker, int d);
static int cq11g_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11G) the flank */
static int cq11h_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11H) the sweep */
static int cq11i_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11I) adrenaline */
static int cq11j_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11J) the counter */
static int cq11k_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11K) the finishing blow */
static int cq11l_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11L) the clean rhythm */
static int cq11m_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11M) the bastion */
static int cq11n_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11N) the opening blow */
static void a9op_hit(uint32_t victim, uint32_t source, int d);   /* (A9OP, review) first exchange on Amon Hen, observer only */
static int cq11o_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11O) the pincer */
static int cq11p_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11P) in formation */
static int cq11q_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11Q) no let up */
static int cq11s_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11S) the charge */
static int cq11t_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11T) grit */
static int cq11u_damage(uint32_t victim, uint32_t source, int d);   /* (CQ11U) covering fire */
static void cq11h_frame(uint32_t now);
static void cq11r_frame(uint32_t now);   /* (CQ11R) the breather */
static void cq9d_hud(uint32_t tmpl);
static void cq9h_draw(uint32_t tmpl);   /* (CQ9H) */
static int cq9d_done;
static void cq9e_frame(uint32_t now);   /* (CQ9E) */
static void cq9e_draw(uint32_t tmpl);
static void cq9e_slain(uint32_t e);
static int cq9e_rev;
static void cq9g_arm(uint32_t now);   /* (CQ9G) */
static void cq9g_frame(uint32_t now);
static int cq9c_kills, cq9c_falls, cq9c_bstreak, cq9c_bmulti, cq9c_caps, cq9c_defs, cq9c_capk;
static void cq9b_multi(uint32_t now);   /* (CQ9B) */
static void cq9b_frame(uint32_t now);
static int cq9b_last_min(uint32_t now);
static void cq9b_draw(uint32_t tmpl);
static void cqd_kill(uint32_t now) { cq9_kill(now); if (!getenv("TT_VS_CQNODYN")) { cqd_heat += 1.0f; ++cqd_kills; } }
static int cqd_level(void) { return getenv("TT_VS_CQNODYN") ? 0 : cqd_lvl; }
static int cqd_edge_pct(void) { const char *s = getenv("TT_VS_CQEDGE"); return (s ? atoi(s) : 125) + 10 * cqd_level(); }
/* (CQSHARE, jefes43) the flags snowballed: 226 to 28 with the deaths even (Q20A, Isengard), one flag more was already a drain and the
 * side pushed back to its last one lost 2 every 10 s for the rest of the match. Now a side drains the other only for the flags it holds
 * beyond the bigger half (7 flags: with 5 one, with 6 two), and a side left with a quarter of them or fewer gets its dead back in
 * 60 % of the wait. Both sides alike. TT_VS_OLDCQSHARE=1: as before */
static int cqshare_low[2];   /* 0 heroes, 1 villains: cornered (written by the drain, below) */
static int cqshare_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQSHARE"); tt_dbg("[CQSHARE] %s\n", v ? "on: only flags past the half drain; the cornered side comes back sooner" : "off (TT_VS_OLDCQSHARE)"); } return v; }
static uint32_t cqd_wait(int villains)   /* a dead soldier's wait before his side's wave takes him back */
{ int enemy = villains ? !cq_player_villain() : cq_player_villain(); uint32_t w = enemy ? 10000u - 1500u * (uint32_t)cqd_level() : 12000u;
  return cqshare_low[villains ? 1 : 0] && cqshare_on() ? w * 6u / 10u : w; }
static int cqd_hunting(uint32_t e, uint32_t now)
{ int i; for (i = 0; i < 6; ++i) if (cqd_h_e[i] == e && (int32_t)(now - cqd_h_until[i]) < 0) return 1; return 0; }
/* (CQX3) Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five */
static int cqx3_on(void) { extern int tt_cqx_on(void); return tt_cqx_on() && !getenv("TT_VS_OLDCQX3"); }
/* (CQX5, 2026-12-20) the user: "aprovecharlo todo y que hayan 5 puntos", 15 vs 15. Five flags along the whole walk between
 * the bases (nodes 4 and 17, 727 u of chain): nodes 6, 8, 10, 12, 14 = 92, 216, 341, 478, 600 u from Rohan's base (127 u
 * from Isengard's), 122-137 u apart. The old five (0, 7, 10, 14, 16) had A behind Rohan's base on the start hill and E 35 u
 * from Isengard's: that is why CQX3 cut them to 3. Two each at the start, the middle one free (line "owner = i >= np").
 * TT_VS_OLDCQX5=1: the three of CQX3 */
static int cqx5_on(void) { return cqx3_on() && !getenv("TT_VS_OLDCQX5"); }
static int cq45_npoints(void)
{
    if (cq19_seven()) return 7;
    if (cq7h_on()) return cqx3_on() && !cqx5_on() ? 3 : 5;   /* (C7H) (CQX3) (CQX5) */
    return cq44_simple() && MEM32(0x1BB2A4u) == 10u ? 2 : 3;
}


static int cq_party_actor(uint32_t e)
{
    return e && tt_vs_cq_party() && (e == vs_twin_of(2) || e == vs_twin_of(3));
}

static int cq_alive(uint32_t e)
{
    if (cq_party_actor(e)) {
        int slot = e == vs_twin_of(2) ? 2 : 3;
        if (vs_down_abs(slot) || vs_fell[slot]) return 0;
    }
    return e >= 0x10000u && coop_va_ok(e, 0x500u)
        && (int32_t)MEM32(e + 0x2FCu) > 0
        && (((e == coop_first_char || cq_party_actor(e)) && !getenv("TT_VS_CQOLDPLAYERALIVE")) || !(MEM32(e + 0x49Cu) & 0x40u))
        && !(MEM32(e + 0x110u) & 0x200000u);
}

/* Side 0: villain soldiers; side 1: ally soldiers. */
static int cq_soldier(uint32_t e, int side)
{
    /* (STRIPC, Claude 19) the cheap type test before the strip test (two name compares): this runs for every pair of soldiers */
    return e != coop_first_char && e != coop_p2 && cq_alive(e)
        && (side ? (MEM32(e + 0x114u) == 2u || MEM32(e + 0x114u) == 23u) : MEM32(e + 0x114u) == 3u)
        && (!vs_strip_on() || !vs_strip_actor(e));
}

static int cq_hole_troll(uint32_t e)
{
    return MEM32(0x1BB2A4u) == 10u && MEM32(e) == 0x1741C0u && MEM32(e + 0x114u) == 3u &&
        (coop_boss_kind(e) == 3 || !_strnicmp(coop_nm(e), "TrollObj", 8));
}

static int cq_hole_companion(uint32_t e)
{
    const char *name;
    if (MEM32(0x1BB2A4u) != 10u || MEM32(e + 0x114u) != 2u) return 0;
    if (cq_party_actor(e)) return 1;
    name = coop_nm(e);
    return !strcmp(name, "legolasConquestAlly") || !strcmp(name, "gimliConquestAlly") || !strcmp(name, "aragornConquestAlly");
}

static const char *cq_outcome_text(int winner)
{
    if (winner == 2) return tt_mode_text("DRAW", "EMPATE");
    return (winner < 0) == cq_player_villain() ? tt_mode_text("VICTORY", "VICTORIA") : tt_mode_text("DEFEAT", "DERROTA");
}

static void cq_hole_roster(void)
{
    int i;
    if (MEM32(0x1BB2A4u) != 10u || !cq44_simple() || getenv("TT_VS_CQOLDHOLEPARTY")) return;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], kind;
        int32_t hp;
        if (!coop_va_ok(e, 0x530u) || e == coop_first_char || e == coop_p2 || MEM32(e) != 0x1741C0u) continue;
        kind = MEM32(e + 0x2F0u);
        if (cq_hole_companion(e)) {
            uint32_t hp = MEM32(e + 0x300u);
            if (hp < 1000u) MEM32(e + 0x300u) = hp = 1000u;
            if ((int32_t)MEM32(e + 0x2FCu) > 0) MEM32(e + 0x2FCu) = hp;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ49] hole_companion kind %u %s alive %d\n", kind, coop_nm(e), cq_alive(e));
            continue;
        }
        if (!cq_hole_troll(e)) continue;
        hp = (int32_t)MEM32(e + 0x300u);
        if (hp > 0 && hp < 1500) {
            int32_t current = (int32_t)MEM32(e + 0x2FCu);
            MEM32(e + 0x300u) = 1500;
            if (current > 0 && current <= hp) MEM32(e + 0x2FCu) = (uint32_t)(current + 1500 - hp);
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ49] hole_troll %s e %08X hp %d max_hp %d active %d bits %08X flags %08X owner %08X\n", coop_nm(e), e,
            (int32_t)MEM32(e + 0x2FCu), (int32_t)MEM32(e + 0x300u), cq_alive(e), MEM32(e + 0x110u), MEM32(e + 0x49Cu), sv_owner(e));
    }
}

/* (CQTHREAT, 2026-12-20) see cqth_frame below; TT_VS_OLDCQTHREAT=1: as before */
static int cqth_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQTHREAT"); return v; }
static int cqth_diff(void) { extern int tt_vs_mode_diff42(int mode); const char *s = getenv("TT_VS_CQDIFF"); int d = s ? atoi(s) : tt_vs_mode_diff42(3); return d < 0 || d > 2 ? 1 : d; }
static int cq_class_damage0(uint32_t victim, uint32_t source, int damage)
{
    uint32_t attacker = source;
    if (cq19_menu && (victim==coop_first_char || source==coop_first_char)) return 0;
    if (damage <= 0 || !cq43_solo()) return damage;
    int enemy = cq_player_villain();
    if ((source == coop_first_char || (coop_va_ok(source, 0x120u) && MEM32(source + 0x11Cu) == coop_first_char)) && getenv("TT_VS_CQLOG")) {   /* (REV3C) */
        static int n3; if (n3++ < 80) tt_dbg("[REV3C] P1 blow on %08X role %u (P1 villain %d) damage %d\n", victim, coop_va_ok(victim, 0x500u) ? MEM32(victim + 0x114u) : 0u, enemy, damage); }
    if (source != coop_first_char && !cq_party_actor(source) && !cq_soldier(source, 0) && !cq_soldier(source, 1) && coop_va_ok(source, 0x120u))
        attacker = MEM32(source + 0x11Cu);
    if (tt_vs_cq_party()) {
        int ally_hit = cq_party_actor(attacker), ally_hurt = cq_party_actor(victim);
        if ((ally_hit && (victim == coop_first_char || ally_hurt)) ||
            (ally_hurt && (attacker == coop_first_char || ally_hit))) return 0;
        if (!getenv("TT_VS_CQNOCLASSDMG")) {
            if (ally_hurt && coop_va_ok(attacker, 0x500u) && MEM32(attacker + 0x114u) == 3u)
                return (int)((int64_t)damage * 35 / 100) + (damage < 3);
            if (ally_hit && coop_va_ok(victim, 0x500u) && MEM32(victim + 0x114u) == 3u)
                return damage > 858993458 ? 2147483647 : (int)((int64_t)damage * 5 / 2);
        }
    }
    if ((victim == coop_first_char && cq_soldier(attacker, !enemy)) ||
        (attacker == coop_first_char && cq_soldier(victim, !enemy))) return 0;
    if (getenv("TT_VS_CQNOCLASSDMG")) return damage;
    { int d9 = cqb_damage(victim, attacker, source, damage, enemy); if (d9 >= 0) return d9; }   /* (CQBOSS whole blows on a boss, CQCLASS) */
    if (victim == coop_first_char && cq_soldier(attacker, enemy))
        return (int)((int64_t)damage * (getenv("TT_VS_OLDC35D") ? 35 : !cqth_on() ? 60 : cqth_diff() == 0 ? 55 : cqth_diff() == 2 ? 95 : 75) / 100) + (damage < 3);   /* (C35D) was x0.35; (CQTHREAT) 55/75/95 % by the menu difficulty, was 60 */
    if (attacker == coop_first_char && victim != coop_p2 && coop_va_ok(victim, 0x500u)
        && (enemy ? MEM32(victim + 0x114u) == 2u || MEM32(victim + 0x114u) == 23u
                  : MEM32(victim + 0x114u) == 3u)) {
        if (cq_merit_enabled() && !cq_promoted)
            return cq_archer && source == coop_first_char ? (damage > 3 ? damage / 3 : 1)
                : damage / 2 + (damage == 1);
        return damage > 858993458 ? 2147483647 : (int)((int64_t)damage * 5 / 2);
    }
    return damage;
}

static void f1a_pos(uint32_t e, float *p); static float cq29_d2(const float *a, const float *b);   /* (G3R: below) */
/* (G3A) when each soldier last landed a blow (an arrow counts for its archer): ia_cq_hold lets go of an archer that has had its
 * rival close for 6 s and hit nothing (Amon Hen: an Isengard archer stood 5 u from a Rohan soldier the whole match, IA4 holding
 * it "to shoot" and it never shot).
 * (A9AR) one clock per actor, generation (+0x18, the same "name" guard used elsewhere against a recycled actor slot) and
 * rival, Conquest-only (cq43_solo): .close counts continuous time 3-8 u from the current rival with no hit; .open, once
 * .close reaches 6 s, marks an 8 s window where both this layer (ia_cq_hold) and the native-IA layer (ia1_keep/ia1_chase,
 * via g3_window_open) must authorize movement instead of holding the archer in place. g3_window_open is the single
 * point both layers read, so they can no longer disagree. TT_VS_OLDA9AR=1: g3_tab still backs the clock, but only as
 * the original single (actor, rival-blind) .close/.hit pair and the 6-14 s window below -- byte-for-byte g8s. */
#define G3_N 128
static struct { uint32_t e, name, rival, hit, close, open; } g3_tab[G3_N];
static int g3_n;
static int g3_slot(uint32_t e)
{
    int i, old = 0;
    for (i = 0; i < g3_n; ++i) if (g3_tab[i].e == e) return i;
    if (g3_n < G3_N) i = g3_n++;
    else { for (i = 1; i < G3_N; ++i) if (g3_tab[i].hit < g3_tab[old].hit) old = i; i = old; }
    memset(&g3_tab[i], 0, sizeof g3_tab[i]);
    g3_tab[i].e = e;
    return i;
}
/* (A9AR) 1 while actor e may move instead of being held for shooting rival; read by ia_cq_hold (N) and
 * ia1_keep/ia1_chase (I). Conquest-only; off under TT_VS_OLDG3A/TT_VS_OLDA9AR. Does not create the window: only
 * ia_cq_hold opens it, from its own per-tick distance/line-of-sight reading. */
static int g3_window_open(uint32_t e, uint32_t rival)
{
    int s;
    if (!rival || getenv("TT_VS_OLDG3A") || getenv("TT_VS_OLDA9AR") || !cq43_solo()) return 0;
    /* (review) look up only: ia1_chase calls this for every chaser, and g3_slot would hand each of them a slot and
     * evict the real archers' clocks out of the 128-entry table */
    for (s = 0; s < g3_n && g3_tab[s].e != e; ++s) ;
    if (s >= g3_n) return 0;
    return g3_tab[s].name == MEM32(e + 0x18u) && g3_tab[s].rival == rival && g3_tab[s].open
        && coop_now() - g3_tab[s].open < 8000u;
}
static int cq_class_damage1(uint32_t victim, uint32_t source, int damage)   /* (C7H3) the enemy's edge: his soldiers' hits on
  * player 1's side x1.25 (+0.10 a heat level), the player's allies' on them x0.85; player 1's own blows as they were */
{
    uint32_t attacker = source; int d = cq_class_damage0(victim, source, damage), pct = 100, pv, c35 = 0; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_CQNOEDGE")) return d;
    if (source != coop_first_char && !cq_party_actor(source) && !cq_soldier(source, 0) && !cq_soldier(source, 1) && coop_va_ok(source, 0x120u))
        attacker = MEM32(source + 0x11Cu);
    if (!coop_va_ok(attacker, 0x500u) || !coop_va_ok(victim, 0x500u) || attacker == victim) return d;
    if (!getenv("TT_VS_OLDG3A")) {   /* (A9AR) a real blow clears the clock before the bonus filters below can hide or zero it */
        int s = g3_slot(attacker); uint32_t name = MEM32(attacker + 0x18u);
        if (g3_tab[s].name != name) g3_tab[s].name = name;
        g3_tab[s].hit = coop_now() | 1u; g3_tab[s].close = 0;
        if (!getenv("TT_VS_OLDA9AR")) {
            g3_tab[s].open = 0;
            if (getenv("TT_VS_G3LOG") || getenv("TT_VS_CQLOG")) {
                static unsigned lg;
                if (lg++ < 40) tt_dbg("[A9AR] t %u %08X hit %08X for real: clock cleared\n", g3_tab[s].hit & ~1u, attacker, victim);
            }
        }
    }
    if (getenv("TT_VS_G3LOG")) {   /* (G3R, research) blows landed per attacker: who never hits (Amon Hen, Gumpolas) */
        static uint32_t ga[128], gt; static int gn[128], gk; int i; uint32_t now = coop_now();
        for (i = 0; i < gk && ga[i] != attacker; i++) ; if (i == gk && gk < 128) { ga[gk] = attacker; gn[gk++] = 0; } if (i < gk) gn[i]++;
        if (now - gt >= 30000u) { gt = now; tt_dbg("[G3R] t %u blows landed:", now); for (i = 0; i < gk; i++) tt_dbg(" %08X(%u)=%d", ga[i], MEM32(ga[i] + 0x114u), gn[i]); tt_dbg("\n");
            {   /* (G3R) and the villains alive that never landed one: how far from the nearest of player 1's side, their brain's state */
                int c, j, nz = 0;
                for (c = 0; c < coop_nchars; ++c) { uint32_t e = coop_chars[c]; float pe[3], pf[3], best = 1e12f; uint32_t near = 0;
                    if (!cq_soldier(e, 0)) continue;
                    for (j = 0; j < gk && ga[j] != e; j++) ; if (j < gk) continue;
                    f1a_pos(e, pe);
                    for (j = 0; j < coop_nchars; ++j) { uint32_t f = coop_chars[j]; float d;
                        if (f != coop_first_char && !cq_soldier(f, 1)) continue;
                        f1a_pos(f, pf); d = cq29_d2(pe, pf); if (d < best) { best = d; near = f; } }
                    if (nz++ < 24) tt_dbg("[G3R]   never hit: %08X '%s' at %.1f %.1f %.1f, nearest foe %08X %.1f u, +2EC %08X +408 %08X +110 %08X\n", e, coop_nm(e),
                        pe[0], pe[1], pe[2], near, sqrtf(best), MEM32(e + 0x2ECu), MEM32(e + 0x408u), MEM32(e + 0x110u)); }
                tt_dbg("[G3R]   villains alive that never hit: %d\n", nz);
            } }
    }
    pv = cq_player_villain();
    {   uint32_t ta = MEM32(attacker + 0x114u), tv = MEM32(victim + 0x114u);
        int a_enemy = attacker != coop_first_char && (pv ? ta == 2u || ta == 23u : ta == 3u);
        int a_mine = attacker != coop_first_char && (pv ? ta == 3u : ta == 2u || ta == 23u);
        int v_mine = victim == coop_first_char || (pv ? tv == 3u : tv == 2u || tv == 23u);
        int v_enemy = victim != coop_first_char && (pv ? tv == 2u || tv == 23u : tv == 3u);
        if (a_enemy && v_mine) pct = cqd_edge_pct(); else if (a_mine && v_enemy) pct = 85;
        if (victim != coop_first_char && !getenv("TT_VS_OLDC35D")) c35 = a_enemy && v_mine ? 150 : a_mine && v_enemy ? 60 : 0; }   /* (C35D) */
    {   extern int tt_cqx_on(void);   /* (CQXE) Amon Hen CQX: soldier against soldier, both sides hit alike (the edge left
         * 30-hit Rohan against 125-hit Uruk-hai); blows on player 1 keep it. TT_VS_OLDCQXE: as before */
        if (victim != coop_first_char && tt_cqx_on() && !getenv("TT_VS_OLDCQXE")) pct = 100; }
    if (c35) pct = c35;   /* (C35D) the enemy's soldiers x1.5 on ours, ours x0.6 on theirs */
    if (victim != coop_first_char && pct != 100 && !getenv("TT_VS_OLDCQEVEN")) {   /* (CQEVEN, J35 2026-12-21) soldier against
         * soldier at 100 % on every map, blows on player 1 keep the edge. C35D came after CQXE and stamped it out: J35 bots,
         * hits/damage between soldiers over 25 min, player 1's side against the other: the Yard (P1 Isengard) 10/540 against
         * 720/62216 and 243 deaths to 1; Amon Hen P1 Isengard 28/1165 against 44/6007; P1 Rohan 316/10602 against 392/57698
         * (33 a blow against 147). Player 1's side lost 11 of 11 matches. TT_VS_OLDCQEVEN=1: as before */
        static unsigned nev;
        if (nev++ < 8) tt_dbg("[CQEVEN] %08X -> %08X soldier blow %d kept at 100 %% (was %d %%)\n", attacker, victim, d, pct);
        pct = 100;
    }
    if (pct == 100) return d;
    r = (int64_t)d * pct / 100; if (r < 1) r = 1; if (r > 2147483647) r = 2147483647;
    { static int n; if (n++ < 8) tt_dbg("[C7H3] edge %08X -> %08X%s damage %d -> %d (%d%%)\n", attacker, victim, victim == coop_first_char ? " (P1)" : "", d, (int)r, pct); }
    return (int)r;
}
static int cq_rev1_cap(uint32_t victim, uint32_t source, int in, int out)   /* (REV1) player 1's CQ11 bonuses on one blow
  * add at most the blow once more; a capped blow that would have killed and leaves 15 % or less still finishes (CQ11K) */
{
    uint32_t p1 = coop_first_char; int32_t hp, mx; int64_t cap;
    if (getenv("TT_VS_OLDREV1") || p1 < 0x10000u || source != p1 || victim == p1 || in <= 0 || out <= in) return out;
    cap = (int64_t)in * 2;
    if ((int64_t)out <= cap) return out;
    if (!getenv("TT_VS_OLDCQ11K") && coop_va_ok(victim, 0x500u)) {
        hp = (int32_t)MEM32(victim + 0x2FC); mx = (int32_t)MEM32(victim + 0x300);
        if (hp > 0 && mx > 0 && mx <= 2000000000 && out >= hp && hp - cap > 0 && (int64_t)(hp - cap) * 100 <= (int64_t)mx * 15)
            cap = (int64_t)hp + 10;   /* (the finishing blow) */
    }
    if (cap > out) cap = out;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[REV1] P1 blow on %08X: %d in, %d out of the bonuses, %d kept\n", victim, in, out, (int)cap);
    return (int)cap;
}
/* CQ19A: soldier indices 0=Isengard, 1=Rohan. Ticket indices are reversed. */
static int cqrf_given[2];
static unsigned cqrf_cut[2];
static struct { unsigned hits[4], damage[4], deaths[2], refunds[2]; uint32_t t; } cq19a;
static void cqd25_hit(uint32_t v, uint32_t a, int d);   /* (CQHITFIX, jefes25) versus_cqduel.inc */
static void cq19_hit(uint32_t v,uint32_t a,int d)
{
    int s,k;
    if (getenv("TT_VS_OLDCQ19A") || a==coop_first_char || !coop_va_ok(a,0x120u)) return;
    if (MEM32(a)!=0x1741C0u) a=MEM32(a+0x11cu);
    if (a==coop_first_char || cq_party_actor(a)) return;
    s=cq_soldier(a,0)?0:cq_soldier(a,1)?1:-1;
    if (s<0 || (v!=coop_first_char && !cq_soldier(v,!s))) return;
    cqd25_hit(v,a,d);
    k=s+(v==coop_first_char?2:0);
    ++cq19a.hits[k]; if (d>0) cq19a.damage[k]+=(unsigned)d;
}
static int cqm_damage(uint32_t victim, uint32_t source, int damage);   /* (CQMIND23) */
static int cqpr_blow(int r);   /* (CQPROF) */
/* (CQDMGS, jefes43) only a meter: who hurts whom in Conquest, so a lopsided match shows its cause. Each blow after the rules:
 * [side of the hurt: 0 Isengard, 1 Rohan][who: 0 a soldier, 1 player 1, 2 player 2, 3 a boss, 4 other]; every 30 s, with TT_VS_CQLOG */
static struct { unsigned n, in, out, kill; } cqdm[2][5]; static uint32_t cqdm_t, cqdm_ep;
static int cq_soldier(uint32_t e, int side);
/* who hits: by the attacker's name, blows and arrows apart (the first t19 match: Rohan's soldiers 175 blows, 42 of them forced by CQDUEL) */
static struct { uint32_t name; int s; unsigned n, arr, in, out, kill; } cqdw_t[40]; static int cqdw_n;
static void cqdw_hit(int s, uint32_t a, int arrow, int in, int out, int kill)
{
    int i; uint32_t nm = coop_va_ok(a, 0x120u) ? MEM32(a + 0x18u) : 0u;
    for (i = 0; i < cqdw_n && (cqdw_t[i].name != nm || cqdw_t[i].s != s); ++i) {}
    if (i == cqdw_n) { if (cqdw_n >= 40) return; memset(&cqdw_t[i], 0, sizeof cqdw_t[i]); cqdw_t[i].name = nm; cqdw_t[i].s = s; ++cqdw_n; }
    if (arrow) ++cqdw_t[i].arr; else ++cqdw_t[i].n;
    cqdw_t[i].in += (unsigned)in; cqdw_t[i].out += (unsigned)(out > 0 ? out : 0); if (kill) ++cqdw_t[i].kill;
}
static void cqdm_hit(uint32_t v, uint32_t a, int in, int out)
{
    int s, w, arrow = 0; uint32_t now = coop_now(); static int on = -1; if (on < 0) on = getenv("TT_VS_CQLOG") != NULL;
    if (!on || in <= 0) return;
    if (cqdm_ep != cq44_start) { cqdm_ep = cq44_start; memset(cqdm, 0, sizeof cqdm); cqdw_n = 0; cqdm_t = now; }
    s = v == coop_first_char ? !cq_player_villain() : cq_soldier(v, 0) ? 0 : cq_soldier(v, 1) ? 1 : -1;
    if (s >= 0) {
        if (a != coop_first_char && a != coop_p2 && !cq_soldier(a, 0) && !cq_soldier(a, 1) && coop_va_ok(a, 0x120u)) { a = MEM32(a + 0x11Cu); arrow = 1; }   /* (an arrow: its archer) */
        w = a == coop_first_char ? 1 : a && a == coop_p2 ? 2 : coop_va_ok(a, 0x500u) && coop_boss_kind(a) ? 3 : cq_soldier(a, 0) || cq_soldier(a, 1) ? 0 : 4;
        ++cqdm[s][w].n; cqdm[s][w].in += (unsigned)in; cqdm[s][w].out += (unsigned)(out > 0 ? out : 0);
        if (out > 0 && (int32_t)MEM32(v + 0x2FCu) > 0 && (int32_t)MEM32(v + 0x2FCu) <= out) ++cqdm[s][w].kill;
        cqdw_hit(s, a, arrow, in, out, out > 0 && (int32_t)MEM32(v + 0x2FCu) > 0 && (int32_t)MEM32(v + 0x2FCu) <= out);
    }
    if (now - cqdm_t >= 30000u) {
        cqdm_t = now;
        for (s = 0; s < 2; ++s) tt_dbg("[CQDMGS] t %u %s hurt (blows raw>real kills) by soldiers %u %u>%u k%u, P1 %u %u>%u k%u, P2 %u %u>%u k%u, boss %u %u>%u k%u, other %u %u>%u k%u\n", now - cq44_start, s ? "Rohan" : "Isengard",
            cqdm[s][0].n, cqdm[s][0].in, cqdm[s][0].out, cqdm[s][0].kill, cqdm[s][1].n, cqdm[s][1].in, cqdm[s][1].out, cqdm[s][1].kill, cqdm[s][2].n, cqdm[s][2].in, cqdm[s][2].out, cqdm[s][2].kill,
            cqdm[s][3].n, cqdm[s][3].in, cqdm[s][3].out, cqdm[s][3].kill, cqdm[s][4].n, cqdm[s][4].in, cqdm[s][4].out, cqdm[s][4].kill);
        for (w = 0; w < cqdw_n; ++w) tt_dbg("[CQDMGW] t %u on %s by '%s': blows %u arrows %u %u>%u k%u\n", now - cq44_start, cqdw_t[w].s ? "Rohan" : "Isengard",
            cqdw_t[w].name > 0x10000u ? (const char *)XBOX_PTR(cqdw_t[w].name) : "?", cqdw_t[w].n, cqdw_t[w].arr, cqdw_t[w].in, cqdw_t[w].out, cqdw_t[w].kill);
    }
}
static int cq_class_damage(uint32_t victim, uint32_t source, int damage)   /* (CQ9C) the spawn shield, the last stand */
{
    int in = cq13h_damage(victim, source, cq9z_damage(victim, source, cq10n_damage(victim, source, cq10l_damage(victim, source, cq10e_damage(victim, source, cq10d_damage(victim, source, cq10b_damage(victim, source, cq10a_damage(victim, source, cq9x_damage(victim, source, cq9w_damage(victim, source, cq9c_damage(victim, source, cq_class_damage1(victim, source, damage))))))))))));   /* (CQ13H) the AI hero; (REV1) the blow as it comes to the CQ11 bonuses */
    int out = cq11u_damage(victim, source, cq11t_damage(victim, source, cq11s_damage(victim, source, cq11q_damage(victim, source, cq11p_damage(victim, source, cq11o_damage(victim, source, cq11n_damage(victim, source, cq11m_damage(victim, source, cq11l_damage(victim, source, cq11k_damage(victim, source, cq11j_damage(victim, source, cq11i_damage(victim, source, cq11h_damage(victim, source, cq11g_damage(victim, source, in))))))))))))));
    a9op_hit(victim, source, damage);   /* (A9OP, review) logs the first exchange; the damage is not touched */
    { int r = c35d_hero_blow(victim, source, cq_rev1_cap(victim, source, in, out)); r = cqpr_blow(cqm_damage(victim, source, r)); cqdbg_hit(victim, source, damage, r); cqdm_hit(victim, source, damage, r); cq19_hit(victim,source,r); return r; }   /* (CQDBG) counted for the test lines */
    /* was: return c35d_hero_blow(...) */   /* (C35D) heroes: 2 blows */   /* (CQ11U) covering fire */   /* (CQ11T) grit */   /* (CQ11S) the charge */   /* (CQ11Q) no let up */   /* (CQ11P) in formation */   /* (CQ11O) the pincer */   /* (CQ11N) the opening blow */   /* (CQ11M) the bastion */   /* (CQ11L) the clean rhythm */   /* (CQ11K) the finishing blow */   /* (CQ11J) the counter */   /* (CQ11I) adrenaline */   /* (CQ11H) the sweep */   /* (CQ11G) the flank */   /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */   /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted */
}

static float cq_distance2(uint32_t e, uint32_t t)
{
    float dx = MEMF(e + 0xF0u) - MEMF(t + 0xF0u);
    float dy = MEMF(e + 0xF4u) - MEMF(t + 0xF4u);
    return dx * dx + dy * dy;
}

static uint32_t cq_nearest(uint32_t e, int side, float *distance2)
{
    uint32_t target = 0;
    float best = 0.0f;
    int i;
    if (side == cq_player_villain() && coop_first_char != coop_p2 && cq_alive(coop_first_char)) {
        target = coop_first_char;
        best = cq_distance2(e, target);
    }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t t = coop_chars[i];
        if (cq_soldier(t, !side)) {
            float d = cq_distance2(e, t);
            if (!target || d < best) { target = t; best = d; }
        }
    }
    *distance2 = best;
    return target;
}

static struct { uint32_t actor, target, time; } cq_orders[256];

static int cq_engage(uint32_t e, uint32_t t, uint32_t now)
{
    uint32_t c = MEM32(e + 0x494u);
    int i, slot = -1;
    uint32_t oldest = 0;
    if (!coop_va_ok(c, 0x240u) || (MEM32(c) & 0x68000u)) return 0;
    for (i = 0; i < 256; ++i) {
        if (cq_orders[i].actor == e) {
            if (now - cq_orders[i].time < (!getenv("TT_VS_OLDCQ19A") && MEM32(c+0x98u)!=t ? 500u : 4000u)
                && (cq_orders[i].target == t || MEM32(c + 0x98u) == t)) return 0;
            slot = i;
            break;
        }
        if (!cq_orders[i].actor) {
            if (slot < 0 || cq_orders[slot].actor) slot = i;
        } else if ((slot < 0 || cq_orders[slot].actor)
                   && now - cq_orders[i].time >= 4000u
                   && (slot < 0 || now - cq_orders[i].time > oldest)) {
            slot = i;
            oldest = now - cq_orders[i].time;
        }
    }
    /* Preserve recent history if more than 256 distinct actors rotate in. */
    if (slot < 0) return 0;
    if (cq_orders[slot].actor == e && ia1_keep(c, e, t)) {   /* (IA1) the 4 s re-send cancelled a live chase */
        cq_orders[slot].time = now;
        if (!getenv("TT_VS_OLDCQAM3") && MEM32(c + 0x98u) == t && MEM32(c + 0xACu) != 3u && !(MEM32(c) & 0x68000u)) {
            /* (CQAM3) a live chase kept in attack mode: an ally's message 0x1A (0x552D0) writes mode 1 back, and the
             * campaign AI 0xB8000 then sends input 8 and a walk spot instead of holding input 6 */
            static unsigned am3n; uint32_t m0 = MEM32(c + 0xACu); MEM32(c + 0xACu) = 3u; ++am3n;
            if (am3n <= 40u || getenv("TT_VS_CQLOG")) tt_dbg("[CQAM3] t %u e %08X target %08X mode %u -> 3 state %u n %u\n", now, e, t, m0, MEM32(c + 0x58u), am3n);
        }
        return 0;
    }
    {
        uint32_t alert[4] = { t, 0x42C80000u, getenv("TT_VS_OLDCQAM3") ? 1u : 3u, 0x41200000u };   /* (CQAM3) mode 3 = attack, as the campaign's 0xC6010 */
        MEM32(c + 0x9C) = 0; tt_gcall(0x00054410u, c, 4, alert);
        ia1_chase(c, e, t, 1, 1u); tt_gcall(0x00053F20u, c, 1, &t);
    }
    cq_orders[slot].actor = e;
    cq_orders[slot].target = t;
    cq_orders[slot].time = now;
    return 1;
}

/* (B29) Phase 2. Side indices here: 0 heroes, 1 villains.
 * Actor offsets: cq_alive/cq_soldier/cq_distance2 above, and Survival's
 * sv_spot_sample (+0x408). HUD element layout: sv_draw/sv_hold_draw25.
 * Level address: B28 cq_frame and options.c vs_arena_cq (17TOP1 = 9). */
static struct {
    float p[3];
    int owner, bar, h, v;
} cq29_points[CQ_MAXPTS];
static struct { uint32_t actor; int alive, side, nonlethal; } cq29_deaths[COOP_MAXCHARS + 2];
static int cq29_ready, cq29_enabled, cq29_tickets[2], cq29_winner;
static int cq29_inside = -1, cq29_was_down, cq29_hold_side;
static unsigned cq29_level;
static uint32_t cq29_tick, cq29_bleed, cq29_log, cq29_hold, cq29_notice;
/* (CQBLEED15, J38 2026-12-21) the tickets for the 15 minutes of CQLEN15: they were still the 10-minute ones, 240
 * and the point difference (the key point counting two) every 6 s. J38 cq_r4, 2 flags to 5: 4-5 tickets every 6 s, over by
 * tickets at 519 s of 900. Now 300 a side and the bleed every 10 s, at most 3 (6 in the last minute): 2 to 5 all match plus
 * some 110 deaths is about 12 minutes, and an even match reaches the clock. TT_VS_OLDCQBLEED15=1 (or TT_VS_OLDCQLEN15=1, the
 * 10-minute match): as before. Log [CQBLEED15] */
static int cqbl_on(void)
{
    static int v = -1;
    if (v < 0) { v = !getenv("TT_VS_OLDCQBLEED15") && !getenv("TT_VS_OLDCQLEN15");
        tt_dbg("[CQBLEED15] %s\n", v ? "on: 300 tickets, the bleed every 10 s, at most 3" : "off: 240 tickets, the bleed every 6 s, no cap"); }
    return v;
}
static float cq29_radius, cq29_bases[2][3];
static uint32_t cq45_owned[CQ_MAXPTS], cq45_plan;
static int cq_merit_last_owner[CQ_MAXPTS];
static uint32_t cq32_t[CQ_MAXPTS];
static int cq45_attack[2], cq45_defend[2], cq45_rotation[2];
static uint32_t cq46_log, cq46_step;
static struct { uint32_t e, name; int point; float p[3]; } cq46_duty[2][COOP_MAXCHARS];

/* (B40) Map-specific heroes' point bleed; actor lives stay with B29. */
static uint32_t cq40_hero_bleed;
static uint32_t cq40_bleed_ms(void)
{
#ifndef TT_VS_CQNOB40
    if (!getenv("TT_VS_CQNOB40") && cq29_enabled) {
        unsigned li = MEM32(0x1BB2A4u);
        if (li == 10u) return 15000u;
        if (li == 11u) return 10000u;
    }
#endif
    return 5000u;
}

/* (B33) All state belongs to one B29 load/activation. */
static struct {
    uint32_t actor, name, dead;
    int32_t hp;
} cq33_allies[COOP_MAXCHARS];
static int cq33_ready, cq33_nallies, cq33_acap;
static uint32_t cq33_reinf, cq33_push, cq33_census, cq33_turn;
static uint32_t cq33_march[2][COOP_MAXCHARS];
static int cq33_nmarch[2];

static int cq29_up(uint32_t e, int who)
{
    uint32_t st;
    if (!cq_alive(e)) return 0;
    if (who >= 0 && (coop_down[who] || vs_fell[who])) return 0;
    st = MEM32(e + 0x408u);
    return st != 47u && st != 48u && st != 49u && st != 52u;
}

static float cq29_d2(const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return x * x + y * y + z * z;
}

/* CPU-only objective target. Human movement is never changed here. */
static int cq44_cpu_goal(float *p)
{
    extern int tt_vs_cpu(int slot);
    static int target=-1; static uint32_t epoch,progress,banned[CQ_MAXPTS]; static float from,best_progress;
    int i, own = 0, faction = cq_player_villain() ? -1 : 1;
    const float *base = cq29_bases[faction < 0];
    float here[3],best=1e30f; uint32_t now=coop_now();
    if(!cq43_solo() || !cq29_ready || !cq29_enabled || cq29_winner || !coop_va_ok(coop_first_char,0x500u))return 0;
    if (tt_vs_cpu(0) <= 0) return 0;
    if(epoch!=cq44_start){epoch=cq44_start;target=-1;progress=0;memset(banned,0,sizeof banned);}
    sv26_xyz26(coop_first_char,here);
    for(i=1;i<cq45_npoints();++i)if(cq29_d2(cq29_points[i].p,base)<cq29_d2(cq29_points[own].p,base))own=i;
    if(target>=0) {
        float d=sqrtf(cq29_d2(here,cq29_points[target].p));
        int contested = cq29_points[target].h && cq29_points[target].v;
        if(d<best_progress)best_progress=d;
        if(from-best_progress>=5.0f){progress=now;from=best_progress=d;}
        else if (contested && d < cq29_radius && !getenv("TT_VS_CQOLDCPUPOINT") && now - progress >= 18000u) {
            banned[target] = now + 12000u;
            target = -1;
        }
        else if(progress && now-progress>=30000u && d>cq29_radius) {
            banned[target]=now+60000u;
            tt_dbg("[CQ48] cpu_veto t %u point %c distance %.2f until %u\n",now,'A'+target,d,banned[target]);target=-1;
        }
    }
    /* Retake the home objective first, except during its measured veto. */
    if(cq29_points[own].owner!=faction || cq29_points[own].bar*faction<100) {
        if((int32_t)(now-banned[own])>=0 && target!=own){target=-1;best=-1.0f;}
    }
    if(target>=0 && cq29_points[target].owner==faction && cq29_points[target].bar*faction==100)target=-1;
    if(target<0) {
        if(best<0)target=own;
        else for(i=0;i<cq45_npoints();++i)if((int32_t)(now-banned[i])>=0 && cq29_points[i].owner*faction<=0) {
            float d=cq29_d2(here,cq29_points[i].p);if(d<best){best=d;target=i;}
        }
        if(target<0)for(i=0;i<cq45_npoints();++i)if((int32_t)(now-banned[i])>=0){target=i;break;}
        if(target<0)target=own;
        from=best_progress=sqrtf(cq29_d2(here,cq29_points[target].p));progress=now;
    }
    memcpy(p,cq29_points[target].p,sizeof(float)*3);
    return fabsf(here[2]-p[2])<4 && cq29_d2(here,p)<=cq29_radius*cq29_radius*
        (getenv("TT_VS_CQOLDCPUPOINT") ? 1.0f : 0.64f) ? 2 : 1;
}


static int cq29_in(uint32_t e, int point)
{
    float p[3];
    p[0] = MEMF(e + 0xF0u); p[1] = MEMF(e + 0xF4u); p[2] = MEMF(e + 0xF8u);
    return fabsf(p[2] - cq29_points[point].p[2]) < 4.0f
        && cq29_d2(p, cq29_points[point].p) <= cq29_radius * cq29_radius;
}

static void cq29_death(uint32_t e, int side, int alive);
static int cq33_move(uint32_t e, const float *p);
static int cq19_risk(const float *p);
static int cq19_safe_spawn(float *p);
static int cq19_idle[COOP_MAXCHARS],cq19_route[COOP_MAXCHARS];
#include "versus_cq2.inc"   /* (CQ2) Conquest rework: spawns away from the players, the watch on appearances, the census */
/* (CQXR) Amon Hen CQX: a soldier comes back at his own side's base, spread around it, out of sight when it can (the
 * respawns at the front, around player 1 or by the points stood in pits and on rocks: 60 % still against 20 % for
 * the first life, walked from the base). TT_VS_OLDCQXR: as before */
static int cqx_r_on(void) { extern int tt_cqx_on(void); return tt_cqx_on() && !getenv("TT_VS_OLDCQXR"); }
static int cqx_base_spawn(int owner, float *p)
{
    static uint32_t kr; const float *b; int pass, j, r2 = !getenv("TT_VS_OLDCQXR2");   /* (CQXR2) Rohan's base never passed (0 of 20): a low ray, and the base itself at last */
    if (!cqx_r_on() || (owner != 1 && owner != -1)) return 0;
    int cq2 = cq2_on() && !getenv("TT_VS_OLDCQ2R") && cq2_owner_hostile(owner); float cq2_best[3] = { 0.0f, 0.0f, 0.0f }, cq2_bd = -1.0f;   /* (CQ2R) */
    b = cq29_bases[owner > 0 ? 0 : 1];
    if (b[0] == 0.0f && b[1] == 0.0f) return 0;
    if (cq2i_spawn(owner, p)) { cq3d_near = 0; return 1; }   /* (CQ2IR) by the flag of ours nearest the front, no foe within 40 u */
    for (pass = 0; pass < 2; ++pass) for (j = 0; j < 32; ++j) {
        float a = (float)(kr + (uint32_t)j) * 2.39996f, r = 3.0f + (float)((kr + (uint32_t)j) % 5u) * 1.5f, top = b[2] + (r2 ? 2.0f : 6.0f), bottom = b[2] - (r2 ? 4.0f : 6.0f), fr, view[3];   /* (CQXR2) under the roofs and trees */
        p[0] = b[0] + r * cosf(a); p[1] = b[1] + r * sinf(a);
        fr = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
        if (!(fr >= 0.0f && fr < 1.0f)) continue;
        p[2] = top + (bottom - top) * fr + 0.05f;
        if (vs_union_walk(p[0], p[1]) != 1 || fabsf(p[2] - b[2]) > 2.5f
            || vs_ray(b[0], b[1], b[2] + 1.0f, p[0], p[1], p[2] + 1.0f) < 0.97f) continue;
        memcpy(view, p, sizeof view); view[2] += 0.5f;
        if (!rsok(1, "base spawn", p)) continue;   /* (RESPAWNOK) */
        if (cq2) {   /* (CQ2R) never by a player */
            float dpl = cq2_player_d(p);
            if (dpl > cq2_bd) { cq2_bd = dpl; memcpy(cq2_best, p, sizeof cq2_best); }
            if (dpl < CQ2_SPAWN_MIN) continue;
        }
        if (pass == 0 && sv26_seen(view)) continue;
        kr += (uint32_t)j + 1u; cq3d_near = 0;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQXR] spawn owner %d at its base: %.1f %.1f %.1f (pass %d)\n", owner, p[0], p[1], p[2], pass);
        return 1;
    }
    if (cq2) {   /* (CQ2R) the base camped: by another point of the side's, else the base's spot farthest from the players */
        if (cq2_anchor_spawn(owner, p)) { cq3d_near = 0; return 1; }
        if (cq2_bd > 0.0f) {
            memcpy(p, cq2_best, sizeof cq2_best); cq3d_near = 0;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ2R] spawn owner %d at its camped base, the farthest spot: %.1f %.1f %.1f (%.0f u)\n", owner, p[0], p[1], p[2], cq2_bd);
            return 1;
        }
    }
    if (r2) {   /* (CQXR2) the base spot itself, a little apart each time (the armies start there) */
        float a = (float)(kr++) * 2.39996f; p[0] = b[0] + 1.2f * cosf(a); p[1] = b[1] + 1.2f * sinf(a); p[2] = b[2] + 0.3f; cq3d_near = 0;
        if (!sv26_ground26(p, 1.0f, 4.0f)) {
            memcpy(p, b, 3 * sizeof(float));
            if (!sv26_ground26(p, 1.0f, 4.0f)) return 0;
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQXR] spawn owner %d on its base spot: %.1f %.1f %.1f\n", owner, p[0], p[1], p[2]);
        return 1;
    }
    return 0;
}
/* (C34R) the respawn's last ground test: sv26_ground26 (Survival's zones, pathmap heights) turned down every Amon Hen base
 * site; now the base spawn's own -- a walkable cell and a floor 1 over / 3 under. TT_VS_OLDC34R: as before */
static int c34r_ground(float *p)
{
    static int nl; float q[3], f;
    memcpy(q, p, sizeof q);
    if (sv26_ground26(q, 1.0f, 3.0f)) { memcpy(p, q, sizeof q); return 1; }
    if (getenv("TT_VS_OLDC34R")) return 0;
    if (!(p[0] == p[0] && p[1] == p[1] && p[2] == p[2]) || vs_union_walk(p[0], p[1]) != 1) { if (nl++ < 20) tt_dbg("[C34R] site %.1f %.1f %.1f: not walkable\n", p[0], p[1], p[2]); return 0; }
    f = vs_ray(p[0], p[1], p[2] + 1.0f, p[0], p[1], p[2] - 3.0f);
    if (!(f >= 0.0f && f < 1.0f)) { if (nl++ < 20) tt_dbg("[C34R] site %.1f %.1f %.1f: no floor\n", p[0], p[1], p[2]); return 0; }
    p[2] = p[2] + 1.0f - 4.0f * f + 0.05f;
    if (nl++ < 20) tt_dbg("[C34R] site %.1f %.1f %.1f taken (sv26_ground26: %s)\n", p[0], p[1], p[2], sv26_groundwhy26 ? sv26_groundwhy26 : "?");
    return 1;
}
static void cqf_prepare(uint32_t now);   /* (CQFLANK) versus_cqflank.inc */
static void cqr_prepare(uint32_t now);   /* (CQROLES) versus_cqroles.inc */
static void cqf_pick(uint32_t e, int point, uint32_t now, const int **nx, const float **ds);
#include "versus_conquest_b48_nav.inc"

static void cq_hole_admit_troll(void)
{
    static uint32_t admitted_epoch;
    int i;
    if (MEM32(0x1BB2A4u) != 10u || !cq43_solo() || getenv("TT_VS_CQOLDHOLEPARTY")) return;
    if (admitted_epoch == cq44_start) return;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], owner;
        float p[3], from[3];
        if (!coop_va_ok(e, 0x530u) || e == coop_first_char || e == coop_p2 || !cq_hole_troll(e)) continue;
        if (!cq48_spawn(-1, p)) continue;
        owner = sv_owner(e);
        if (owner) {
            uint32_t vt = MEM32(owner), zero = 0, released;
            if (!coop_va_ok(vt, 0xC8u) || !MEM32(vt + 0xC4u)) continue;
            released = tt_gcall(MEM32(vt + 0xC4u), owner, 1, &zero);
            if (!coop_va_ok(released, 0x530u) || !cq_hole_troll(released)) continue;
            e = released;
        }
        if (MEM32(e + 0x110u) & 0x200000u) continue;
        if ((int32_t)MEM32(e + 0x2FCu) <= 0 || MEM32(e + 0x49Cu) & 0x40u) continue;
        sv26_xyz26(e, from);
        if (sv26_seen(from)) continue;
        sv_put(e, p);
        if ((int32_t)MEM32(e + 0x300u) < 1500) MEM32(e + 0x300u) = MEM32(e + 0x2FCu) = 1500;
        cq48_wake(e);
        ia2_note(e, cq_player_villain() ? 0u : coop_first_char);   /* (IA2) the spawner queued OnSpawn */
        admitted_epoch = cq44_start;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ49] hole_troll_admit %s e %08X at %.2f %.2f %.2f\n", coop_nm(e), e, p[0], p[1], p[2]);
        break;
    }
}

static uint32_t cq_point_rival(uint32_t actor, int side, int point)
{
    uint32_t closest = 0;
    float best = 1e18f;
    int i;
    if (getenv("TT_VS_CQOLDPOINTORDERS") || !cq29_in(actor, point)) return 0;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t rival = coop_chars[i];
        float distance;
        if (!cq_soldier(rival, !side) || !cq29_in(rival, point)) continue;
        distance = cq_distance2(actor, rival);
        if (distance < best) { closest = rival; best = distance; }
    }
    return closest;
}

static struct { uint32_t e, name, dead; int32_t hp; } cq44_roster[COOP_MAXCHARS];
/* (CQFIFO, jefes43) a wave took the first of the list who had waited enough, so those at its end were passed over: one came back 3 times
 * in 15 minutes, 56 s of mean wait, while others came back 14 times after 17 (Q20A r4, up to 110 s). Longest dead first, both sides.
 * TT_VS_OLDCQFIFO=1: the list's order */
static int cqfifo_o[2][COOP_MAXCHARS];
static void cqfifo_sort(int *o, const uint32_t *dead, int n)
{
    static int on = -1; int i, j;
    if (on < 0) { on = !getenv("TT_VS_OLDCQFIFO"); tt_dbg("[CQFIFO] %s\n", on ? "on: the longest dead comes back first" : "off (TT_VS_OLDCQFIFO)"); }
    for (i = 0; i < n; ++i) {
        for (j = i; on && j > 0 && (dead[i] ? dead[o[j - 1]] && (int32_t)(dead[o[j - 1]] - dead[i]) > 0 : dead[o[j - 1]] != 0); --j) o[j] = o[j - 1];
        o[j] = i;
    }
}
static int cq44_nroster;
static uint32_t cq44_recycle_at;
/* B48 A1: observation only; identity includes placement name. */
static struct { uint32_t e, name; float p[3]; } cq48_previous[2][COOP_MAXCHARS];
static uint32_t cq48_sample_at;
static float cq48_cpu_previous[3];
static void cq48_observe(uint32_t now)
{
    int side, i, j; float dt = (float)(now - cq48_sample_at) / 1000.0f;
    for (side = 0; side < 2; ++side) {
        int n = 0, moved = 0, matched = 0; float sum[3] = {0, 0, 0}, sum2 = 0, spread = 0;
        for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
            uint32_t e = coop_chars[i]; float p[3];
            if (!cq_soldier(e, side)) continue;
            sv26_xyz26(e, p);
            for (j = 0; j < COOP_MAXCHARS; ++j) if (cq48_previous[side][j].e == e
                && cq48_previous[side][j].name == MEM32(e + 0x18u)) {
                float d2 = cq29_d2(p, cq48_previous[side][j].p);
                if (cq48_sample_at) { ++matched; moved += d2 > 4.0f; }
                break;
            }
            if (MEM32(0x1BB2A4u)==10u) {
                uint32_t c=MEM32(e+0x494u),target=coop_va_ok(c,0x240u)?MEM32(c+0x98u):0;
                tt_dbg("[CQ48] faction_target t %u e %08X side %d target %08X target_faction %u\n",now,e,side,target,coop_va_ok(target,0x118u)?MEM32(target+0x114u):0xFFFFFFFFu);
            }
            sum[0] += p[0]; sum[1] += p[1]; sum[2] += p[2];
            sum2 += p[0]*p[0] + p[1]*p[1] + p[2]*p[2]; ++n;
            tt_dbg("[CQ48] actor t %u side %d e %08X name %08X at %.2f %.2f %.2f pm %08X state %u brain %08X\n",
                now, side, e, MEM32(e + 0x18u), p[0], p[1], p[2], MEM32(e + 0x2ECu), MEM32(e + 0x408u), MEM32(e + 0x494u));
        }
        memset(cq48_previous[side], 0, sizeof cq48_previous[side]);
        for (i = 0, j = 0; i < coop_nchars && j < COOP_MAXCHARS; ++i) {
            uint32_t e = coop_chars[i];
            if (!cq_soldier(e, side)) continue;
            cq48_previous[side][j].e = e; cq48_previous[side][j].name = MEM32(e + 0x18u);
            sv26_xyz26(e, cq48_previous[side][j].p); ++j;
        }
        if (n) { sum[0] /= n; sum[1] /= n; sum[2] /= n;
            spread = sum2 / n - sum[0]*sum[0] - sum[1]*sum[1] - sum[2]*sum[2]; }
        tt_dbg("[CQ46] census t %u side %d alive %d centroid %.2f %.2f %.2f rms %.2f moved2 %d matched %d dt %.2f\n",
            now, side, n, sum[0], sum[1], sum[2], sqrtf(fmaxf(0.0f, spread)), moved, matched, cq48_sample_at ? dt : 0.0f);
    }
    if (coop_va_ok(coop_first_char, 0x500u)) {
        float p[3], speed; sv26_xyz26(coop_first_char, p);
        speed = cq48_sample_at && dt > 0 ? sqrtf(cq29_d2(p, cq48_cpu_previous)) / dt : 0;
        tt_dbg("[CQ46] motion t %u speed %.3f stick %d %d age %u anim %u pm %08X flags %08X bits %08X waypoint %.2f %.2f %.2f node %d\n",
            now, speed, cq48_stick[0], cq48_stick[1], now - (uint32_t)cq48_stick[3], MEM32(coop_first_char + 0x408u),
            MEM32(coop_first_char + 0x2ECu), MEM32(coop_first_char + 0x110u), MEM32(coop_first_char + 0x49Cu), cq48_waypoint[0],cq48_waypoint[1],cq48_waypoint[2],cq48_waynode);
        memcpy(cq48_cpu_previous, p, sizeof p);
    }
    cq48_sample_at = now;
}

/* (C7W) Conquest's armies by squads and the fallen by waves. Side: 0 the villains, 1 the heroes (cq_soldier's) */
static int cqw_on(void) { return cq43_solo() && !getenv("TT_VS_CQNOWAVES"); }
static uint32_t cqw_t0;   /* the battle's start (cql2_place) */
static uint32_t cqw_hold_e[COOP_MAXCHARS], cqw_hold_t[COOP_MAXCHARS];
static int cqw_nhold, cqw_attack2[2] = { -1, -1 }, cqw_k[2];
static uint32_t cqw_wave[2] = { ~0u, ~0u };
static int cqw_held(uint32_t e, uint32_t now)   /* a squad still waiting at its base */
{
    int i;
    if (!cqw_on()) return 0;
    for (i = 0; i < cqw_nhold; ++i) if (cqw_hold_e[i] == e) return (int32_t)(now - cqw_hold_t[i]) < 0;
    return 0;
}
static uint32_t cqw_period(void)
{
    const char *s = getenv("TT_VS_CQWAVE"); int v = s ? atoi(s) : 10000;
    return (uint32_t)(v < 3000 ? 3000 : v > 60000 ? 60000 : v);
}
static uint32_t cqw_id(int side, uint32_t now) { return (now - cqw_t0 + (side ? cqw_period() / 2u : 0u)) / cqw_period(); }
static int cqw_open(int side, uint32_t now)   /* the first 2 s of each period: the wave comes in */
{
    return (now - cqw_t0 + (side ? cqw_period() / 2u : 0u)) % cqw_period() < 2000u;
}
static void cqw_spread(int side, uint32_t now, float *p)   /* the wave's k-th around its site (the golden angle), not on one spot */
{
    uint32_t id = cqw_id(side, now); int k; float q[3], a, r;
    if (id != cqw_wave[side]) {
        cqw_wave[side] = id; cqw_k[side] = 0;
        if (side == (cq_player_villain() ? 0 : 1))
            vs_notice_post(tt_mode_text("REINFORCEMENTS", "REFUERZOS"), 1500u, 0, side ? 0xFFFFB050u : 0xFF6060FFu, 0);
    }
    k = cqw_k[side]++;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[C7W] wave t %u side %d id %u member %d at %.1f %.1f %.1f\n", now, side, id, k, p[0], p[1], p[2]);
    if (!k) return;
    a = (float)k * 2.39996f; r = 1.3f + 0.35f * (float)k;
    memcpy(q, p, sizeof q); q[0] += r * cosf(a); q[1] += r * sinf(a);
    if (sv26_ground26(q, 2.0f, 4.0f) && fabsf(q[2] - p[2]) < 2.0f) {
        float v[3];
        if (!getenv("TT_VS_OLDCQ14F") && vs_union_walk(q[0], q[1]) == 0) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14F] t %u side %d blocked wave offset %.2f %.2f, using %.2f %.2f\n",
                now, side, q[0], q[1], p[0], p[1]);
            return;
        }
        memcpy(v, q, sizeof v); v[2] += 0.5f;   /* (F1Y) the spread spot not in view either */
        if (getenv("TT_VS_OLDF1Y") || !sv26_seen(v)) memcpy(p, q, sizeof q);
    }
}
static int cq14e_reinforce_route(uint32_t e, int point, uint32_t now, float *p)
{
    if (point < 0 || point >= cq45_npoints()) return 0;
    if (cq48_graph) return cq48_route(e, point, now, p, 0);
    if (!cq7h_on()) return 0;
    if (!getenv("TT_VS_OLDCQ14E")) {
        /* cq7h_route leaves the supplied destination in place on the last leg. */
        memcpy(p, cq29_points[point].p, sizeof cq29_points[point].p);
        if (!cq7h_route(e, point, p)) return 0;
        if (getenv("TT_VS_CQLOG") && cq29_d2(p, cq29_points[point].p) < 0.01f)
            tt_dbg("[CQ14E] t %u reinforcement %08X routes to point %c\n", now, e, 'A' + point);
        return 1;
    }
    return cq7h_route(e, point, p);
}

/* (G7B) Survival's "variants" (archers, berserkers, the captain) were left out of Conquest's recycling, so a dead archer
 * never came back: on the Breached Wall 4 of the 6 orcs kept are archers or the captain (g7a10_cqr10: 42 [G7R] "variant").
 * Only the named leaders stay out (lurtz, ugluk, sharku, boss); TT_VS_OLDG7B=1: as before */
static int g7b_out(uint32_t e)
{
    uint32_t n; char b[48]; int i;
    if (getenv("TT_VS_OLDG7B")) return sv_variant_actor25(e) != 0;
    n = MEM32(e + 0x18u); if (!coop_va_ok(n, 48u)) return 0;
    for (i = 0; i < 47 && MEM8(n + (uint32_t)i); i++) b[i] = (char)(MEM8(n + (uint32_t)i) | 0x20); b[i] = 0;
    return strstr(b, "lurtz") || strstr(b, "ugluk") || strstr(b, "sharku") || strstr(b, "boss");
}
#include "versus_cq10v10.inc"   /* (CQ10V10) RESTO */
/* (A9SP) defined further below, with cq_hole_band and sv26_ground26 in scope */
static int a9sp_place_ok(const char *site, uint32_t now, uint32_t e, int side, float above, float below, float *p);
static void g2v_note(uint32_t e, const float *p, int side);
static int cqsp4_was_near(uint32_t e, uint32_t now); static void cqsp4_note(uint32_t e, uint32_t now); static int cqsp4_on(void);   /* (CQSP4) below */
static int cqsp2_spot(int owner, float *out); static int cqsp2_settle_on(void); static void cqsp2_charge(uint32_t e, const float *p, int side, uint32_t now);   /* (CQSP2) below */
static void cq44_recycle(uint32_t now)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int i, j, oi, alive = 0, taken = 0, capv; const float *from;
    if (!cq43_solo() || !cq29_enabled || cq29_winner) return;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i];
        alive += cq_soldier(e, 0);
        if (!coop_va_ok(e, 0x530u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114u) != 3u
            || e == coop_first_char || e == coop_p2 || coop_is_lurtz(e) || coop_boss_kind(e)
            || g7b_out(e)) continue;
        for (j = 0; j < cq44_nroster && cq44_roster[j].e != e; ++j) {}
        if (j == cq44_nroster) {
            if (cq44_nroster >= COOP_MAXCHARS) continue;
            if (!cq_soldier(e, 0)) {   /* (G7R) one already dead when first seen (the Breached Wall with P1 of Isengard: the opening blast kills 5 before the battle starts, cqi10) was never on the roster, so never came back */
                if (getenv("TT_VS_OLDG7R") || (int32_t)MEM32(e + 0x300u) <= 0 || (MEM32(e + 0x110u) & 0x200000u)) continue;
                tt_dbg("[G7R] t %u Isengard soldier %08X \"%.20s\" dead when first seen: on the roster\n", now, e, coop_nm(e));
            }
            cq44_roster[j].e = e; cq44_roster[j].name = MEM32(e + 0x18u);
            cq44_roster[j].hp = (int32_t)MEM32(e + 0x300u); ++cq44_nroster;
        }
        if (cq44_roster[j].name != MEM32(e + 0x18u)) continue;
        if (cq_alive(e)) cq44_roster[j].dead = 0;
        else if (!cq44_roster[j].dead) cq44_roster[j].dead = now | 1u;
    }
    if (getenv("TT_VS_CQLOG")) {   /* (G7R, research) why a dead Isengard soldier is not brought back: every 10 s, each dead one's first failing check */
        static uint32_t g7r_t; static unsigned g7r_n;
        if (now - g7r_t >= 10000u && g7r_n < 60u) {
            g7r_t = now;
            for (i = 0; i < coop_nchars; ++i) {
                uint32_t e = coop_chars[i], c; const char *why = NULL;
                if (!coop_va_ok(e, 0x530u) || MEM32(e + 0x114u) != 3u || e == coop_first_char || e == coop_p2 || cq_alive(e)) continue;
                for (j = 0; j < cq44_nroster && cq44_roster[j].e != e; ++j) {}
                c = MEM32(e + 0x494u);
                if (MEM32(e) != 0x1741C0u) why = "class";
                else if (coop_is_lurtz(e) || coop_boss_kind(e) || g7b_out(e)) why = "lurtz/boss/variant";
                else if (j == cq44_nroster) why = "not on the roster";
                else if (!cq44_roster[j].dead) why = "death not seen";
                else if (now - cq44_roster[j].dead < cqd_wait(1)) why = "waiting";
                else if (MEM32(e + 0x18u) != cq44_roster[j].name) why = "name changed";
                else if (MEM32(e + 0x110u) & 0x200000u) why = "+110 ready list";
                else if (sv_owner(e)) why = "owned";
                else if (cq44_roster[j].hp <= 0) why = "max hp 0";
                else if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) why = "no brain";
                else if (MEM32(c) & 0x68000u) why = "brain flags";
                else if (cq29_tickets[1] <= 0) why = "no tickets";
                else if (alive >= 24) why = "24 alive";
                else why = "ready (spot or timer)";
                ++g7r_n;
                tt_dbg("[G7R] t %u dead Isengard %08X \"%.20s\" vt %08X: %s (alive %d, roster %d, P1 %s, 110 %08X brain %08X)\n", now, e,
                    coop_nm(e), MEM32(e), why, alive, cq44_nroster, cq_player_villain() ? "Isengard" : "Rohan", MEM32(e + 0x110u),
                    coop_va_ok(c, 0x240u) ? MEM32(c) : 0u);
            }
        }
    }
    capv = cq44_nroster < 24 ? cq44_nroster : 24;
    cq10v10_census(0, alive, capv, now);   /* (CQ10V10) */
    if (alive >= 24 || cq29_tickets[1] <= 0 || (cqw_on() ? !cqw_open(0, now) || now - cq44_recycle_at < 200u :   /* (C7W) by waves */
        now - cq44_recycle_at < (!getenv("TT_VS_CQNOREPLENISH") && alive < 8 ? 1000u : 8000u))
        || !cq10v10_open(0, now)) return;   /* (CQ10V10) the wave's quota */
    from = cq29_bases[1];
    { uint32_t dt[COOP_MAXCHARS]; for (i = 0; i < cq44_nroster; ++i) dt[i] = cq44_roster[i].dead; cqfifo_sort(cqfifo_o[0], dt, cq44_nroster); }
    for (oi = 0; oi < cq44_nroster; ++oi) {
        i = cqfifo_o[0][oi];
        uint32_t e = cq44_roster[i].e, c, vt, one = 1, zero = 0; float p[3], view[3], p0[3], site[3]; int k, found = 0, near2 = 0;
        for (j = 0; j < coop_nchars && coop_chars[j] != e; ++j) {}
        if (j == coop_nchars || !cq44_roster[i].dead || now - cq44_roster[i].dead < cqd_wait(1)   /* (C7H3) */
            || ((int32_t)(now - cq44_roster[i].dead) < 0)
            || !coop_va_ok(e, 0x530u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114u) != 3u
            || MEM32(e + 0x18u) != cq44_roster[i].name || cq_alive(e)
            || (MEM32(e + 0x110u) & 0x200000u) || sv_owner(e) || cq44_roster[i].hp <= 0) continue;
        c = MEM32(e + 0x494u); vt = MEM32(e);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)
            || !coop_va_ok(vt, 0x34u) || !MEM32(vt + 0x30u)) continue;
        if (cqsp2_spot(-1, p)) found = near2 = 1;   /* (CQSP2) 50-85 u from the players, unseen, on their pathmap */
        else if (!getenv("TT_VS_CQNOPOSTSPAWN")) {
            if (!cq48_spawn(-1, p)) continue; found = 1;
        }
        for (k = 0; !found && k < 8; ++k) {
            float d;
            if (!tt_vs_spot_from(from[0], from[1], 8.0f, 8.0f + 2.0f * (float)k, 24.0f, p)) continue;
            d = cq29_d2(from, p);
            if (!(d >= 64.0f && d <= 576.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
            memcpy(view, p, sizeof view); view[2] += 0.5f;
            if (!sv26_ground26(p, 6.0f, 18.0f) || !(fabsf(p[2] - from[2]) < 4.0f) || (!getenv("TT_VS_OLDF1X") && vs_union_walk(p[0], p[1]) == 0)) continue;   /* (F1X) */
            memcpy(view, p, sizeof view); view[2] += 0.5f;
            if (!sv26_seen(view) && sv26_distance(view, 0) >= 30.0f) { found = 1; break; }
        }
        if (!found) continue;
        memcpy(p0, p, sizeof p0);   /* (A9SP) the already-validated candidate, kept in case cqw_spread invalidates it */
        if (cqw_on() && !near2) cqw_spread(0, now, p);   /* (C7W) (CQSP2: not a near spot) */
        if (!a9sp_place_ok("cq44_recycle", now, e, 0, 6.0f, 18.0f, p)) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[A9SP] t %u side 0 cq44_recycle spread invalid, back to %.1f %.1f %.1f\n",
                now, p0[0], p0[1], p0[2]);
            memcpy(p, p0, sizeof p0);
        }
        if (cqx_r_on() && !c34r_ground(p)) continue;
        memcpy(view, p, sizeof view); view[2] += 0.5f;   /* (F1Y) the site really used, for the [CQ44] log */
        sv_put(e, p); memcpy(site, p, sizeof site);
        if (cqx_r_on()) MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
        if (!(MEM32(e + 0x110u) & 0x1000u)) tt_gcall(MEM32(vt + 0x30u), e, 1, &one);
        tt_foe_revive(e, cq44_roster[i].hp); tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        if (cqsp2_settle_on()) { cqgnd_put(e, p); }   /* (CQSP2) the body too, not only the copies */
        cq48_wake(e); ia2_note(e, 0u);   /* (IA2) arrows */
        MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
        cq29_death(e, 1, cq_alive(e)); cq44_recycle_at = now;
        { int point = (cq_player_villain() ? (++cq45_rotation[0] & 1) : (++cq45_rotation[0] % 3u) != 0) ? cq45_attack[0] : cq45_defend[0];   /* (C7H3) the enemy: two of three attack */
          if (point < 0) point = cq45_attack[0] >= 0 ? cq45_attack[0] : cq45_defend[0];
          if (cq14e_reinforce_route(e, point, now, p)) cq33_move(e, p);
          if (!near2 && cq33_nmarch[0] < COOP_MAXCHARS) cq33_march[0][cq33_nmarch[0]++] = e; }   /* (CQSP2: a near one hunts, no march) */
        if (cq3d_near && cq_alive(coop_first_char)) cq_engage(e, coop_first_char, now);   /* (REV3D) */
        if (near2) { cqsp2_charge(e, site, 0, now); cqsp4_note(e, now); }   /* (CQSP2) runs at the nearest player */
        g2v_note(e, site, 0);   /* (A9SP) was only called on the heroes' side (cq33_frame): Isengard's recycle never reported to G2V */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ44] reinforcement t %u e %08X alive %d counter %d d1 %.2f d2 %.2f screen %d charge 0 age_ms %u\n",
            now, e, alive + 1, 0, sv26_distance(view, 0), sv26_distance(view, 1), sv26_seen(view), now - cq44_roster[i].dead);
        cq44_roster[i].dead = 0;
        ++taken;   /* (CQ10V10) a wave by pressure: another in this call? */
        if (near2 && taken >= (cqsp4_on() ? 3 : 2)) break;   /* (CQSP2) at most 2 by the players at a time: never the whole wave on one spot */
        if (!cq10v10_more(0, alive + taken, capv, taken, now)) break;
    }
}


/* (C7C0) Read-only census; elapsed time starts at cq29_reset. */
static uint32_t c7c0_start;
static unsigned c7c0_level = ~0u;
static int c7c0_stage;
static int c7c0_on(void)
{
    const char *s = getenv("TT_VS_CQCENSUS");
    return s && !strcmp(s, "1");
}
static void c7c0_base(uint32_t e, char *base)
{
    const char *name = coop_nm(e); int n = 0;
    while (name[n] && n < 127) { base[n] = name[n]; ++n; }
    while (n && base[n-1] >= '0' && base[n-1] <= '9') --n;
    base[n] = 0;
}
static void c7c0_dump(uint32_t now, unsigned sample)
{
    int i, j; unsigned level = MEM32(0x1BB2A4u);
    tt_dbg("[C7CENSUS] begin t %u level %u sample %u count %d\n", now - c7c0_start, level, sample, coop_nchars);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float p[3] = {0,0,0};
        if (!coop_va_ok(e, 0x500u)) {
            tt_dbg("[C7CENSUS] invalid t %u level %u i %d e %08X\n", now - c7c0_start, level, i, e);
            continue;
        }
        sv26_xyz26(e, p);
        tt_dbg("[C7CENSUS] t %u level %u i %d e %08X type %u kind %u name %s alive %d maxhp %d %.2f %.2f %.2f\n",
            now - c7c0_start, level, i, e, MEM32(e+0x114u), MEM32(e+0x2F0u), coop_nm(e), cq_alive(e),
            (int32_t)MEM32(e+0x300u), p[0], p[1], p[2]);
    }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], type; char base[128], other[128]; int count = 0, alive = 0;
        if (!coop_va_ok(e, 0x500u)) continue;
        type = MEM32(e+0x114u); c7c0_base(e, base);
        for (j = 0; j < i; ++j) {
            uint32_t q = coop_chars[j];
            if (!coop_va_ok(q, 0x500u) || MEM32(q+0x114u) != type) continue;
            c7c0_base(q, other); if (!strcmp(base, other)) break;
        }
        if (j < i) continue;
        for (j = i; j < coop_nchars; ++j) {
            uint32_t q = coop_chars[j];
            if (!coop_va_ok(q, 0x500u) || MEM32(q+0x114u) != type) continue;
            c7c0_base(q, other);
            if (!strcmp(base, other)) { ++count; alive += cq_alive(q); }
        }
        tt_dbg("[C7CENSUS] summary t %u level %u sample %u base %s type %u count %d alive %d\n",
            now-c7c0_start, level, sample, base, type, count, alive);
    }
}


/* (C7C3) Real promotion: TT_VS_CQASCEND=1 (off by default). The soldier (P1, TT_VS_HERO1) and the hero
 * (the hidden twin, TT_VS_HERO2) swap roles with C7C1's take-over sequence; back to the soldier when the hero
 * dies (at the respawn) or after TT_VS_CQHEROSECS (default 90) alive. Not with the party (it uses P2). */
static uint32_t c7k_start, c7k_changed, c7k_old, c7k_new, c7k_enemy;
static int cq_asc_swapped, cq_asc_hero, cq_asc_pending, cq_asc_forced;
static int fin11s_demote;   /* (FIN11S) a new round with P1 still the hero: the soldier again */
static unsigned cq12a_lv;   /* (CQ12A) coop_level_n + 1 of the last promotion: FIN11S only on that same level load */
static uint32_t cq_asc_since, cq_asc_t0;
static int c7k_on(void);
static int cq19_default_class(void) {return cq3_cls()==1?1:cq19_classes() && cq3_cls()==2?3:0;}
static int cq_asc_on(void)
{
    const char *s = getenv("TT_VS_CQASCEND"); extern int tt_vs_cq_side_menu(void);
    int on = s ? !strcmp(s, "1") : tt_vs_cq_side_menu() >= 0;   /* (FIN9) on by default from the menu's simple Conquest */
    return on && cq_merit_enabled() && !tt_vs_cq_party() && !c7k_on();
}
static const char *cq_asc_skin(int hero)
{
    const char *s = getenv(hero ? "TT_VS_HERO2" : "TT_VS_HERO1"); extern int tt_vs_cq_side_menu(void); extern const char *tt_vs_hero_name(int pl);
    if (!(s && *s) && tt_vs_cq_side_menu() >= 0) return tt_vs_hero_name(hero ? 1 : 0);   /* (FIN9) */
    return s && *s ? s : hero ? "aragorn" : "rohanwarrior";
}
static void cq_asc_log(uint32_t now, const char *what, uint32_t soldier, uint32_t hero)
{
    uint32_t h = coop_first_char;
    tt_dbg("[C7ASC] %s t %u soldier %08X hero %08X player %08X hp %d/%d merit %d tickets %d %d\n", what, now-cq_asc_t0,
        soldier, hero, MEM32(0x43B15Cu), coop_va_ok(h, 0x500u) ? (int32_t)MEM32(h+0x2FCu) : -1,
        coop_va_ok(h, 0x500u) ? (int32_t)MEM32(h+0x300u) : -1, cq_merit, cq29_tickets[0], cq29_tickets[1]);
}
/* P1 <-> hidden twin. tag: the log prefix. Returns 0 (nothing changed) when an actor is missing. */
/* SetPosition directly: vs_set_position would snap an underground bench
 * back above the floor. Match the native copies used by cqgnd_settle. */
static uint32_t cq19_hold_e; static float cq19_hold_p[3];   /* (CQ19H2) the last actor parked and his bench */
static void cq19_park(uint32_t h)
{
    float p[3],g; uint32_t a[3],b=MEM32(h+0x494u); int k;
    memcpy(p,cq29_bases[cq_player_villain()],sizeof p);
    g=tt_vs_ground_below(p[0],p[1],p[2]+4,18);
    if (g!=g) { sv26_xyz26(h,p); g=tt_vs_ground_below(p[0],p[1],p[2]+4,18); }
    if (g!=g) return;
    p[2]=g-5; memcpy(a,p,sizeof a); tt_gcall(0x865D0u,h,3,a);
    for (k=0;k<3;++k) {
        MEM32(h+0x90+4*k)=MEM32(h+0x130+4*k)=MEM32(h+0x140+4*k)=MEM32(h+0x628+4*k)=a[k];
        if (coop_va_ok(b,0x100u)) MEM32(b+0xE8+4*k)=a[k];
    }
    MEMF(h+0x2B0)=MEMF(h+0x2B4)=0;
    cq19_hold_e=h; memcpy(cq19_hold_p,p,sizeof cq19_hold_p);
    tt_dbg("[CQ19H] park %08X base %.1f %.1f floor %.1f z %.1f\n",h,p[0],p[1],g,p[2]);
}
/* (CQ19H2, Claude 19) the soldier who accepted the hero menu is parked under the base with his body still simulated: with no
 * floor under him he may fall, be taken for "fell off the map" and be set back, unseen, in the fight. While the voluntary
 * menu is open, and only then, he is set back on his bench when he drifts. Nothing here touches the player in play: he
 * takes damage, falls and costs a reinforcement as any soldier. TT_VS_OLDCQ19H2=1: parked once, as Codex 19 wrote it. */
static void cq19_hold(uint32_t now)
{
    static uint32_t lg; uint32_t h=coop_first_char,a[3],b; float dx,dy,dz; int k;
    if (!cq19_menu || !cq19_hold_e || cq19_hold_e!=h || !coop_va_ok(h,0x640u) || getenv("TT_VS_OLDCQ19H2")) return;
    dx=MEMF(h+0xF0u)-cq19_hold_p[0]; dy=MEMF(h+0xF4u)-cq19_hold_p[1]; dz=MEMF(h+0xF8u)-cq19_hold_p[2];
    if (dx*dx+dy*dy+dz*dz<0.0025f) return;
    memcpy(a,cq19_hold_p,sizeof a); tt_gcall(0x865D0u,h,3,a); b=MEM32(h+0x494u);
    for (k=0;k<3;++k) {
        MEM32(h+0x90+4*k)=MEM32(h+0x130+4*k)=MEM32(h+0x140+4*k)=MEM32(h+0x628+4*k)=a[k];
        if (coop_va_ok(b,0x100u)) MEM32(b+0xE8+4*k)=a[k];
    }
    MEMF(h+0x2B0)=MEMF(h+0x2B4)=0;
    memcpy(vs_safe[0],cq19_hold_p,sizeof cq19_hold_p); vs_safe_ok[0]=1;
    if (now-lg>=2000u) { lg=now; tt_dbg("[CQ19H2] hold %08X menu %d drift %.2f %.2f %.2f: back on the bench\n",h,cq19_menu,dx,dy,dz); }
}
static int cq_swap_roles(uint32_t now, const char *tag, const char *p1_skin, const char *p2_skin)
{
    uint32_t h = coop_first_char, t = coop_twin, component;
    uint8_t old_state[sizeof coop_s1]; float p[3], away[3];
    extern const char *tt_coop_p2_char_now;
    component = coop_va_ok(t, 0x500u) ? MEM32(t+0x494u) : 0;
    if (!coop_va_ok(h, 0x500u) || !coop_va_ok(t, 0x500u) || h == t || !coop_va_ok(component, 0x120u)) {
        tt_dbg("%s twin_failed t %u reason invalid_actor_or_component\n", tag, now-c7k_start);
        return 0;
    }
    sv26_xyz26(h, p); memcpy(away, p, sizeof away); away[0] += 500.0f; away[2] -= 100.0f;
    /* The hidden twin has been down since match start. Reuse its normal revive. */
    tt_dbg("%s twin_revive_before t %u actor %08X state %u hp %d model %08X\n",
        tag, now-c7k_start, t, MEM32(t+0x408u), (int32_t)MEM32(t+0x2FCu), MEM32(t+0x3D0u));
    coop_respawn(1);
    tt_dbg("%s twin_revive_after t %u actor %08X state %u hp %d model %08X\n",
        tag, now-c7k_start, t, MEM32(t+0x408u), (int32_t)MEM32(t+0x2FCu), MEM32(t+0x3D0u));
    vs_set_position(t, p);
    /* Reuse the actual take-over builder, then make its context permanent on port 0. */
    coop_take(t);
    memcpy(old_state, coop_s1, sizeof old_state);
    coop_load(coop_s2);
    coop_first_char = t; coop_p2 = h; coop_twin = h;
    /* The weapon registry follows the same two actors when their roles swap. */
    {
        int i, j, count = 0;
        for (i = 0; i < coop_np2w && i < 16; ++i) {
            uint32_t weapon = coop_p2w[i];
            for (j = 0; j < coop_nwpn && j < 4; ++j)
                if (weapon == coop_wpn_copy[j]) break;
            if (j >= coop_nwpn || j >= 4) continue;
            coop_p2w[count] = coop_wpn_orig[j];
            coop_p2w_slot[count] = coop_p2w_slot[i];
            ++count;
        }
        coop_np2w = count;
        for (i = 0; i < coop_nwpn && i < 4; ++i) {
            uint32_t previous = coop_wpn_orig[i];
            coop_wpn_orig[i] = coop_wpn_copy[i]; coop_wpn_copy[i] = previous;
            tt_dbg("%s weapon_roles t %u pair %d p1_weapon %08X owner %08X p2_weapon %08X owner %08X\n",
                tag, now-c7k_start, i, coop_wpn_orig[i], MEM32(coop_wpn_orig[i]+0x11Cu),
                coop_wpn_copy[i], MEM32(coop_wpn_copy[i]+0x11Cu));
        }
    }
    MEM32(0x43B15Cu) = t; MEM32(0x43B160u) = component; MEM32(0x1CB8B4u) = 0;
    MEM32(t+0x114u) = 1; MEM32(h+0x114u) = 2;
    MEM32(t+0x49Cu) &= ~0x40u;
    MEM32(t+0x110u) = (MEM32(t+0x110u) | 0x2B000u) & ~0x200000u;
    MEM32(t+0x2FCu) = MEM32(t+0x300u);
    coop_down[0] = vs_fell[0] = 0; coop_down[1] = 1; vs_fell[1] = 0;
    snprintf(vs_p1_pick, sizeof vs_p1_pick, "%s", p1_skin);
    tt_coop_p2_char_now = p2_skin;
    coop_save(coop_s1); memcpy(coop_s2, old_state, sizeof coop_s2);
    {
        uint32_t block, offset = 0, port = (uint32_t)coop_slot_port();
        for (block = 0; block < COOP_NBLK; ++block) {
            if (coop_blk[block].a == 0x1CB8B4u && coop_blk[block].n == 4u) {
                memcpy(coop_s2+offset, &port, sizeof port); break;
            }
            offset += coop_blk[block].n;
        }
        tt_dbg("%s control_ports t %u player %08X p1_port %u hidden %08X p2_port %u\n",
            tag, now-c7k_start, t, MEM32(0x1CB8B4u), h, coop_blk_val(1, 0x1CB8B4u));
    }
    vs_show(t, 1); vs_show(h, 0); if (cq19_hero()) cq19_park(h); else vs_set_position(h, away);
    memcpy(vs_safe[0], p, sizeof p); vs_safe_ok[0] = 1;
    c7k_old = h; c7k_new = t;   /* the player lookup's redirect pair (twotowers_manual.c) */
    return 1;
}
static int sv_rise_swap(uint32_t now)
{
    static char hidden_name[2][32];
    char selected[32];
    int next = !sv_alt_active;
    snprintf(selected, sizeof selected, "%s", vs_skin_name(1));
    snprintf(hidden_name[next], sizeof hidden_name[next], "%s", vs_skin_name(0));
    if (!cq_swap_roles(now, "[SVRESPAWN]", selected, hidden_name[next])) return 0;
    sv_alt_active = next;
    sv_alt_level = coop_level_n;
    tt_dbg("[SVRESPAWN] recruited %s\n", selected);
    return 1;
}

static void cq_asc_promote(uint32_t now)
{
    uint32_t soldier = coop_first_char, hero = coop_twin;
    if (!cq_swap_roles(now, "[C7ASC]", cq_asc_skin(1), cq_asc_skin(0))) return;
    cq_asc_swapped = 1; cq_asc_hero = 1; cq_asc_pending = 0; cq_asc_since = now; cq12a_lv = coop_level_n + 1u;
    if (cq19_hero()) { cq19_warn=cq19_extended=cq19_offer=0; }
    cq_asc_log(now, "promote", soldier, hero);
}
static int cq_asc_demote(uint32_t now, const char *why)
{
    uint32_t hero = coop_first_char, soldier = coop_twin;
    if (!cq_swap_roles(now, "[C7ASC]", cq_asc_skin(0), cq_asc_skin(1))) return 0;
    cq_asc_swapped = 0; cq_asc_hero = 0; cq_asc_pending = 0;
    cq_merit = cq_promoted = 0;
    cq_asc_log(now, why, soldier, hero);
    return 1;
}
static void cq19_open(uint32_t now,int hero)
{
    cq19_menu=hero?1:2; cq19_offer=0;
    cq_spawn_class=hero?2:cq19_default_class(); cq_spawn_buttons=~0u; cq_spawn_confirmed=0;
    cq9p_epoch=cq44_start; cq9p_pick=-2;
    cq19_hold_e=0;   /* (CQ19H2) no bench kept when the park below finds no floor */
    vs_show(coop_first_char,0); cq19_park(coop_first_char);
    tt_dbg("[CQHERO] %s t %u merit %d tickets %d %d\n",hero?"accept":"end",now,cq_merit,cq29_tickets[0],cq29_tickets[1]);
}
static void cq19_choice(uint32_t now,uint32_t limit)
{
    XBOX_INPUT_STATE st={0}; uint32_t port=MEM32(0x1CB8B4u),h=coop_first_char;
    int r3=0,edge;
    if (xbox_InputGetState(port<4u?port:0,&st)==0) r3=(st.Gamepad.wButtons&128u)!=0;
    edge=r3 && !cq19_r3 && st.Gamepad.bAnalogButtons[6]<=30; cq19_r3=r3;
    if (cq19_menu || !cq29_up(h,0) || vs_state!=0) return;
    if (!cq_asc_hero && !cq_promoted && cq_merit>=5) {
        if (!cq19_offer) {cq19_offer=1;tt_dbg("[CQHERO] offer merit %d R3 without aim\n",cq_merit);}
        else if (edge) cq19_open(now,1);
    }
    if (cq_asc_hero && !cq_asc_pending) {
        uint32_t age=now-cq_asc_since; int i,nearby=0;
        if (!cq19_warn && age+10000u>=limit) {
            cq19_warn=1; tt_dbg("[CQHERO] expire-warn t %u\n",now);
            vs_notice_post(tt_mode_text("HERO: 10 S LEFT","HEROE: QUEDAN 10 S"),2200u,1,0xFFFFC060u,1);
        }
        if (age<limit) return;
        for (i=0;i<coop_nchars;++i) if (cq_soldier(coop_chars[i],cq_player_villain()) &&
            cq_distance2(h,coop_chars[i])<100 && fabsf(MEMF(h+0xF8)-MEMF(coop_chars[i]+0xF8))<4) {nearby=1;break;}
        if (nearby && age-limit<30000u) {
            if (!cq19_extended) {cq19_extended=1;tt_dbg("[CQHERO] extend combat max 30 s\n");}
        } else if (cq_asc_demote(now,"expire-menu")) cq19_open(now,0);
    }
}
static void cq_asc_frame(uint32_t now)
{
    const char *at = getenv("TT_VS_CQASCENDAT"), *secs = getenv("TT_VS_CQHEROSECS");
    uint32_t limit = (secs && atoi(secs) > 0 ? (uint32_t)atoi(secs) : 90u) * 1000u;
    if (!cq_asc_on() || coop_depth || coop_slot_cur != 0) return;
    if (fin11s_demote) {   /* (FIN11S) Restart Match while ascended: the round began with P1 the hero and the soldier revived hidden */
        fin11s_demote = 0;
        { int ok; cq_asc_hero = cq_asc_swapped = 1; cq_asc_pending = 0; ok = cq_asc_demote(now, "round"); if (!ok) cq_asc_hero = cq_asc_swapped = 0; tt_dbg("[FIN11S] new round: P1 back to the soldier %s\n", ok ? "ok" : "FAILED"); }   /* the round start already zeroed the flags (line ~2690): set them back for the swap */
        cq_asc_forced = 0; cq_asc_t0 = now;
    }
    if (at && !cq_asc_forced && !cq_asc_hero && now-cq_asc_t0 >= (uint32_t)atoi(at) * 1000u) {
        cq_asc_forced = 1; cq_merit = 5;
        tt_dbg("[C7ASC] forced_merit t %u\n", now-cq_asc_t0);
    }
    if (cq19_hero()) { cq19_choice(now,limit); return; }
    if (cq_asc_hero && !cq_asc_pending && cq29_up(coop_first_char, 0) && now-cq_asc_since >= limit)
        cq_asc_demote(now, "expire");
}

/* (C7C1) Experimental takeover. All writes require exactly TT_VS_C7KPROBE=1. */
static int c7k_input_phase = -1;
static int c7k_done, c7k_sample, c7k_encounter;
static int c7k_xprev, c7k_xcount;   /* (C7C2) press edge + log budget */
static int c7k_on(void)
{
    const char *s = getenv("TT_VS_C7KPROBE");
    return s && !strcmp(s, "1");
}
/* (C7C2) TT_VS_C7KXDIST: X distance threshold (default 6.0). TT_VS_C7KNOSWAP=1: same probe, no swap. */
static float c7k_xdist(void)
{
    const char *s = getenv("TT_VS_C7KXDIST"); float v = s ? (float)atof(s) : 0.0f;
    return v > 0.5f ? v : 6.0f;
}
static int c7k_noswap(void)
{
    const char *s = getenv("TT_VS_C7KNOSWAP");
    return s && !strcmp(s, "1");
}
static void c7k_log(uint32_t now, const char *phase)
{
    uint32_t h = coop_first_char, cam = MEM32(0x43B164u); int i, targeting = 0;
    if (!coop_va_ok(h, 0x500u)) return;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], c;
        if (!coop_va_ok(e, 0x500u) || MEM32(e+0x114u) != 3u || !cq_alive(e)) continue;
        c = MEM32(e+0x494u);
        if (coop_va_ok(c, 0xA0u) && MEM32(c+0x98u) == h) ++targeting;
    }
    tt_dbg("[C7KPROBE] %s t %u level %u before %08X after %08X actor %08X player %08X component %08X camera %08X hp %d maxhp %d type %u pos %.2f %.2f %.2f state %u flags %08X enemies_targeting %d hud_hp %d hud_max %d hud_fill %u\n",
        phase, now-c7k_start, MEM32(0x1BB2A4u), c7k_old, c7k_new, h, MEM32(0x43B15Cu), MEM32(0x43B160u), cam,
        (int32_t)MEM32(h+0x2FCu), (int32_t)MEM32(h+0x300u), MEM32(h+0x114u), MEMF(h+0xF0u), MEMF(h+0xF4u), MEMF(h+0xF8u),
        MEM32(h+0x408u), MEM32(h+0x110u), targeting, (int32_t)MEM32(0x4ACB80u), (int32_t)MEM32(0x4ACB14u), MEM32(0x4A0398u+8u*0xDCu+0x10u));
    {
        uint32_t sp = esp, r0 = eax, r1 = ecx, r2 = edx, vt = MEM32(h);
        uint32_t hp_fn = MEM32(vt+0x98u), max_fn = MEM32(vt+0xA4u);
        if (hp_fn >= 0x12000u && hp_fn < 0x124000u && max_fn >= 0x12000u && max_fn < 0x124000u) {
            uint32_t native_hp = tt_gcall(hp_fn, h, 0, NULL), native_max = tt_gcall(max_fn, h, 0, NULL);
            tt_dbg("[C7KPROBE] hud_getters t %u actor %08X native_hp %d native_max %d hud_hp %d hud_max %d\n",
                now-c7k_start, h, (int32_t)native_hp, (int32_t)native_max,
                (int32_t)MEM32(0x4ACB80u), (int32_t)MEM32(0x4ACB14u));
        }
        esp = sp; eax = r0; ecx = r1; edx = r2;
    }
    if (coop_va_ok(cam, 0x60u))
        tt_dbg("[C7KPROBE] camera t %u ptr %08X look %.2f %.2f %.2f eye %.2f %.2f %.2f\n", now-c7k_start, cam,
            MEMF(cam+0x40u), MEMF(cam+0x44u), MEMF(cam+0x48u), MEMF(cam+0x50u), MEMF(cam+0x54u), MEMF(cam+0x58u));
}
/* The normal pad entry point supplies these test inputs only during the probe. */
static void c7k_pad(CoopPad *pad)
{
    uint32_t now, age, actor, camera;
    int phase;
    float dx, dy, distance, fx, fy, length;
    if (getenv("TT_VS_C7TBTN") && !coop_depth && coop_slot_cur == 0) {   /* (C7T) bot test: each button in turn */
        static uint32_t t0; static int last = -1; uint32_t n2 = coop_now(); int ph;
        if (!t0) t0 = n2;
        ph = (int)((n2 - t0) / 4000u);
        if (ph != last) { last = ph; tt_dbg("[C7T] phase %d t %u actor %08X\n", ph, n2 - t0, coop_first_char); }
        if (ph < 1 || ph > 10) return;
        memset(pad, 0, sizeof *pad);
        if (getenv("TT_VS_C7TSTICK")) {   /* (C7T2) stick directions, one per phase from 2 */
            const char *s = getenv("TT_VS_C7TSTICK"); int k = ph - 2, lx = 0, ly = 0;
            while (k > 0 && s && *s) { s = strchr(s, '/'); if (s) ++s; --k;   /* (C7T3) '/' between phases */ }
            if (ph >= 2 && s && *s) { lx = atoi(s); s = strchr(s, ','); ly = s ? atoi(s + 1) : 0; }
            pad->lx = (int16_t)lx; pad->ly = (int16_t)ly;
            { static uint32_t lp; uint32_t e = coop_first_char;   /* (C7T3) */
              if (n2 - lp >= 500u && e) { lp = n2; tt_dbg("[C7T] pos ph %d stick %d %d at %.2f %.2f %.2f\n", ph, lx, ly, MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u)); } }
            return;
        }
        if (ph >= 3 && getenv("TT_VS_C7TSEQ")) {   /* (C7T5) a pair of buttons per phase: a, then b */
            const char *s = getenv("TT_VS_C7TSEQ"); int k = ph - 3, a, b; uint32_t in = (n2 - t0) % 2000u,
                gap = getenv("TT_VS_C7TGAP") ? (uint32_t)atoi(getenv("TT_VS_C7TGAP")) : 300u;
            while (k > 0 && s && *s) { s = strchr(s, '/'); if (s) ++s; --k; }
            if (!s || !*s) return;
            a = atoi(s); s = strchr(s, '>'); b = s ? atoi(s + 1) : -1;
            if (in < 180u && a >= 0 && a < 8) pad->analog[a] = 255;
            else if (in >= gap && in < gap + 180u && b >= 0 && b < 8) pad->analog[b] = 255;
            return;
        }
        if (ph == 2) pad->ly = 28000;
        else if (ph >= 3 && ((n2 - t0) % 600u < 180u || getenv("TT_VS_C7THOLD"))) pad->analog[ph - 3] = 255;   /* (C7T4) held */
        return;
    }
    if (!c7k_on() || !c7k_changed || coop_depth || coop_slot_cur != 0) return;
    now = coop_now(); age = now - c7k_changed;
    if (age < 15000u) return;
    phase = age < 25000u ? 0 : age < 45000u ? 1 : 2;
    if (phase != c7k_input_phase) {
        c7k_input_phase = phase;
        tt_dbg("[C7KPROBE] input_phase t %u phase %s enemy %08X\n", now-c7k_start,
            phase == 0 ? "neutral" : phase == 1 ? "normal_X_pulses" : "cpu_restored", c7k_enemy);
    }
    if (phase == 2) return;
    memset(pad, 0, sizeof *pad);
    actor = coop_first_char; camera = MEM32(0x43B164u);
    if (phase == 0 || !cq_alive(actor) || !cq_alive(c7k_enemy) || !coop_va_ok(camera, 0x60u)) return;
    dx = MEMF(c7k_enemy+0xF0u) - MEMF(actor+0xF0u);
    dy = MEMF(c7k_enemy+0xF4u) - MEMF(actor+0xF4u);
    distance = sqrtf(dx*dx + dy*dy);
    fx = MEMF(camera+0x40u) - MEMF(camera+0x50u);
    fy = MEMF(camera+0x44u) - MEMF(camera+0x54u);
    length = sqrtf(fx*fx + fy*fy);
    if (distance > 0.5f && length > 0.001f) {
        pad->lx = (int16_t)((dx*fy-dy*fx)/(distance*length)*28000.0f);
        pad->ly = (int16_t)((dx*fx+dy*fy)/(distance*length)*28000.0f);
    }
    {   /* (C7C2) configurable threshold; log each press edge */
        int press = distance < c7k_xdist() && age % 600u < 180u;
        if (press) {   /* (C7C2b) A by default: X makes no attack box */
            const char *b = getenv("TT_VS_C7KBTN"); int k = b ? atoi(b) : 0;
            pad->analog[k >= 0 && k < 4 ? k : 0] = 255;
        }
        if (press && !c7k_xprev && c7k_xcount++ < 200)
            tt_dbg("[C7KPROBE] xpress t %u dist %.2f actor %08X\n", now-c7k_start, distance, actor);
        c7k_xprev = press;
    }
}

static void c7k_frame(uint32_t now)
{
    if (!c7k_on() || !cq43_solo() || coop_depth || coop_slot_cur != 0) return;
    if (!c7k_done && now-c7k_start >= 40000u) {
        uint32_t h = coop_first_char, t = coop_twin;
        c7k_done = 1; c7k_old = h; c7k_new = t;
        c7k_log(now, "before");
        if (c7k_noswap()) {   /* (C7C2) baseline: same timing and stimulus on the soldier itself */
            c7k_new = h; c7k_changed = now; c7k_sample = 0;
            tt_dbg("[C7KPROBE] switched t %u level %u before %08X after %08X model_before rohanwarrior model_after rohanwarrior reload 0 noswap 1\n",
                now-c7k_start, MEM32(0x1BB2A4u), h, h);
            c7k_log(now, "after");
            return;
        }
        if (!cq_swap_roles(now, "[C7KPROBE]", "aragorn", "rohanwarrior")) return;   /* (C7C3) shared swap */
        cq_merit = 5; cq_promoted = 1;
        c7k_changed = now; c7k_sample = 0;
        tt_dbg("[C7KPROBE] switched t %u level %u before %08X after %08X model_before rohanwarrior model_after aragorn reload 0\n",
            now-c7k_start, MEM32(0x1BB2A4u), h, t);
        c7k_log(now, "after");
    }
    /* (C7C1b) After the ten observation samples, bring one existing live enemy
     * within contact range. Keep the game's AI and damage paths responsible for hits. */
    if (c7k_changed && !c7k_encounter && now-c7k_changed >= 15000u) {
        int i; uint32_t enemy = 0; float best = 1.0e30f, p[3];
        c7k_encounter = 1;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float d;
            if (!cq_soldier(e, 0)) continue;
            d = cq_distance2(e, coop_first_char);
            if (d < best) { best = d; enemy = e; }
        }
        c7k_enemy = enemy;
        if (enemy) {
            int ordered; sv26_xyz26(coop_first_char, p); p[0] += 2.0f;
            vs_set_position(enemy, p); ordered = cq_engage(enemy, coop_first_char, now);
            tt_dbg("[C7KPROBE] encounter_setup t %u existing_enemy %08X player %08X ordered %d hp %d pos %.2f %.2f %.2f\n",
                now-c7k_start, enemy, coop_first_char, ordered, (int32_t)MEM32(enemy+0x2FCu), p[0], p[1], p[2]);
        } else tt_dbg("[C7KPROBE] encounter_unavailable t %u no_live_villain\n", now-c7k_start);
    }
    if (c7k_changed && now-c7k_changed >= 15000u && now-c7k_changed < 45000u && cq_alive(c7k_enemy))
        cq_engage(c7k_enemy, coop_first_char, now);
    if (c7k_changed && c7k_sample < 10 && now-c7k_changed >= (uint32_t)(c7k_sample+1)*1000u) {
        ++c7k_sample; c7k_log(now, "sample");
    }
}

/* (C7H) Amon Hen: its walk from the heroes' end to the villains' (Survival's zones 1-4), the points on it */
#define CQ7H_N 18   /* (C7H3) from the playtest's walk: the north hill (A), the heroes' base (4), the river path, the villains' base (17) */
#define CQ7H_HB (cq19_seven()?1:4)
static const float cq7h_chain[CQ7H_N][3] = {
    { 16.0f, 63.0f, 35.5f }, { -18.0f, 31.0f, 21.5f }, { 34.0f, 15.0f, 17.5f }, { 82.0f, -28.0f, 4.5f },
    { 69.0f, -71.0f, 4.5f }, { 100.0f, -76.0f, 1.5f }, { 111.0f, -136.0f, 1.5f }, { 171.0f, -156.0f, -3.5f },
    { 224.0f, -123.0f, -10.5f }, { 280.0f, -95.0f, -12.5f }, { 342.0f, -102.0f, -12.5f }, { 411.0f, -118.0f, -15.5f },
    { 477.0f, -116.0f, -22.5f }, { 532.0f, -151.0f, -32.5f }, { 525.0f, -208.0f, -38.5f }, { 538.0f, -269.0f, -44.5f },
    { 551.0f, -295.0f, -48.5f }, { 559.0f, -330.0f, -52.5f } };
static int cq7h_at[CQ_MAXPTS] = { 0, 7, 10, 14, 16 };   /* (CQX3) not const: CQX uses { 7, 10, 14 } */
static float cq7h_node[CQ7H_N][3];
#define CQ2Z_N 24
static struct { float p[3]; uint32_t t; int from; unsigned n; } cq2z_trap[CQ2Z_N];   /* (CQ2Z) */
static uint32_t cq2z_ep;
static void cq7h_snap(float *p)
{
    float top = p[2] + 2.5f, bottom = p[2] - 24.0f, f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);   /* (C7H2) from just over the seed */
    if (f >= 0.0f && f < 1.0f) p[2] = top + (bottom - top) * f + 0.05f;
}
/* the next node of the chain towards the point: the one past his nearest when he is already between them */
static int cq7h_route(uint32_t e, int point, float *p)
{
    float here[3], best = 1e30f; int k, near = 0, goal, next;
    if (point < 0 || point >= CQ_MAXPTS) return 0;
    goal = cq7h_at[point];
    sv26_xyz26(e, here);
    for (k = 0; k < CQ7H_N; ++k) {
        const float *node = k == CQ7H_HB && cqx_r_on() ? cq29_bases[0] : cq7h_node[k];
        float d = cq29_d2(here, node);
        if (d < best) { best = d; near = k; }
    }
    if (near == goal) return 1;
    /* In CQX the chain west of this exit is behind the first objective.
     * Returning to the old campaign waypoint strands Rohan below the path. */
    if (cqx_r_on() && near <= CQ7H_HB && goal > CQ7H_HB + 1) {
        memcpy(p, cq7h_node[CQ7H_HB + 1], 3 * sizeof(float));
        return 1;
    }
    next = near + (goal > near ? 1 : -1);
    if (cq29_d2(here, cq7h_node[next]) >= cq29_d2(cq7h_node[near], cq7h_node[next])
        && best > (getenv("TT_VS_OLDF1A") ? 36.0f : 144.0f)) next = near;
    if (!getenv("TT_VS_OLDF1A") && next != near && next != goal && cq29_d2(here, cq7h_node[next]) < 225.0f)
        next += goal > next ? 1 : -1;
    if (next != goal) memcpy(p, cq7h_node[next], 3 * sizeof(float));
    return 1;
}
/* (C7H3) Amon Hen has no walk graph: a respawn (either side, player 1 too) on the ground around the side's front point,
 * out of sight; else around its base out of sight; else around its base */
static int c33e_player;   /* (C33E3) cq7h_spawn is placing P1 */
static float cq_respawn_threat(const float *p, int *visible);   /* (C33E4) */
/* (C33E) Amon Hen CQX: P1's Rohan base respawn by the campaign start, where its camera frames him */
static int c33e_start_spot(float *p)
{
    if (cq19_seven()) return 0;
    static const float c33e_from[3] = { 94.9f, -102.5f, 12.3f };
    if (cq_player_villain() || !cqx_r_on() || !cq7h_on() || getenv("TT_VS_OLDC33E")) return 0;
    int i2, vis2; float th2;
    for (i2 = 0; i2 < 80; ++i2) {   /* (C33E4) 40..79: the looser pass */
            float a = (float)i2 * 2.39996f + (float)(coop_now() % 628u) * 0.01f, r = (float)(i2 % 8) * 1.5f, f, view[3];
            p[0] = c33e_from[0] + r * cosf(a); p[1] = c33e_from[1] + r * sinf(a);
            f = vs_ray(p[0], p[1], c33e_from[2] + 30.0f, p[0], p[1], c33e_from[2] - 30.0f);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            p[2] = c33e_from[2] + 30.0f - 60.0f * f + 0.05f;
            if (vs_union_walk(p[0], p[1]) != 1) continue;
            memcpy(view, p, sizeof view); view[2] += 0.5f;
            th2 = cq_respawn_threat(view, &vis2);   /* (C33E4) the enemies, not the players */
            if (i2 < 40 ? vis2 || (th2 >= 0.0f && th2 < 24.0f) : th2 >= 0.0f && th2 < 8.0f) continue;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[C33E] P1 base respawn by the campaign start: %.1f %.1f %.1f pass %d threat %.1f\n", p[0], p[1], p[2], i2 / 40, th2);
            return 1;
        }
    return 0;
}
static int cq7h_spawn(int owner, float *p)
{
    int front = cq29_front(owner), pass, i;
    cq3d_near = 0;
    int cq2r = cq2_on() && !getenv("TT_VS_OLDCQ2R") && cq2_owner_hostile(owner);   /* (CQ2R) no foe dropped round the player any more */
    if (!cq2r && owner < 0 && cq43_solo() && !cq_player_villain() && !getenv("TT_VS_OLDREV3D") && cq_alive(coop_first_char)) {   /* (REV3D) */
        static uint32_t k3d; float here[3]; const float *fr = front >= 0 ? cq29_points[front].p : cq29_bases[1]; int i3;
        sv26_xyz26(coop_first_char, here);
        if (cq29_d2(here, fr) > 90.0f * 90.0f && (k3d++ % 3u) != 2u)
            for (i3 = 0; i3 < 48; ++i3) {
                float a = (float)i3 * 2.39996f + (float)(coop_now() % 628u) * 0.01f, r = 34.0f + (float)(i3 % 8) * 4.0f,
                    top = here[2] + 12.0f, bottom = here[2] - 12.0f, f, view[3];
                p[0] = here[0] + r * cosf(a); p[1] = here[1] + r * sinf(a);
                f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
                if (!(f >= 0.0f && f < 1.0f)) continue;
                p[2] = top + (bottom - top) * f + 0.05f;
                if (fabsf(p[2] - here[2]) > 6.0f || vs_union_walk(p[0], p[1]) != 1) continue;
                memcpy(view, p, sizeof view); view[2] += 0.5f;
                if (sv26_seen(view) || sv26_distance(view, 0) < 30.0f || !rsok(1, "near P1", p)) continue;   /* (RESPAWNOK) */
                cq3d_near = 1;
                if (getenv("TT_VS_CQLOG")) tt_dbg("[REV3D] spawn near P1: %.1f u off, front %c %.0f u away, at %.1f %.1f %.1f\n",
                    sv26_distance(view, 0), front < 0 ? '-' : 'A' + front, sqrtf(cq29_d2(here, fr)), p[0], p[1], p[2]);
                return 1;
            }
    }
    if (cq9p_force == -2) front = -1; else if (cq9p_force >= 0) front = cq9p_force;   /* (CQ9P) the chosen spawn */
    if (front >= 0 && (owner > 0 ? cq29_points[front].v : cq29_points[front].h) > 0) front = -1;   /* (C7I2) not into a fight */
    if (front < 0 && c33e_player && owner > 0 && c33e_start_spot(p)) return 1;   /* (C33E3) */
    for (pass = front < 0 ? 1 : 0; pass < 3; ++pass) {
        const float *from = pass == 0 ? cq29_points[front].p : cq29_bases[owner > 0 ? 0 : 1];
        for (i = 0; i < 30; ++i) {
            float a = (float)i * 2.39996f + (float)(coop_now() % 628u) * 0.01f, r = (pass == 0 ? cq29_radius + 2.0f : 4.0f) + (float)(i % 6) * 1.6f, top, bottom, f, view[3];   /* (C7I2) out of the ring */
            p[0] = from[0] + r * cosf(a); p[1] = from[1] + r * sinf(a); top = from[2] + (pass < 2 ? 20.0f : 4.0f); bottom = from[2] - 8.0f;   /* (C7I2) not under a tree */
            f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            p[2] = top + (bottom - top) * f + 0.05f;
            if (fabsf(p[2] - from[2]) > 3.0f || vs_union_walk(p[0], p[1]) == 0) continue;
            memcpy(view, p, sizeof view); view[2] += 0.5f;
            if (pass < 2 && sv26_seen(view)) continue;
            if (pass < 2 && !getenv("TT_VS_OLDF1Y") && (sv26_distance(view, 0) < 15.0f || sv26_distance(view, 1) < 15.0f)) continue;   /* (F1Y) */
            if (cq2r && cq2_player_d(p) < CQ2_SPAWN_MIN) continue;   /* (CQ2R) */
            if (!rsok(1, "front spawn", p)) continue;   /* (RESPAWNOK) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[C7H3] spawn owner %d front %c pass %d at %.1f %.1f %.1f\n", owner, front < 0 ? '-' : 'A' + front, pass, p[0], p[1], p[2]);
            return 1;
        }
    }
    return 0;
}
static int cq7h_owned(int s)
{ int i, n = 0; for (i = 0; i < cq45_npoints(); ++i) n += s > 0 ? cq29_points[i].owner > 0 : cq29_points[i].owner < 0; return n; }

/* (F1W) the share of a ring around p (radius r) the pathmaps leave open */
static float cq_f1w_frac(const float *p, float r)
{
    int a, b, n = 0, k = 0;
    for (a = -4; a <= 4; a++) for (b = -4; b <= 4; b++) { float x = (float)a * r / 4.0f, y = (float)b * r / 4.0f;
        if (x * x + y * y > r * r) continue;
        n++; if (vs_union_walk(p[0] + x, p[1] + y) == 1) k++; }
    return n ? (float)k / (float)n : 0.0f;
}
/* (F1W) a point or base walled in (or most of its ring): to the best open spot within 16 u; 1 when moved */
static int cq_f1w_fix1(float *p, float r, const char *what, int idx)
{
    float f0 = cq_f1w_frac(p, r), best = -1e9f, bf = 0.0f, bq[3] = { 0.0f, 0.0f, 0.0f }, bd = 0.0f;
    int c0 = vs_union_walk(p[0], p[1]), ring, i;
    if (c0 < 0) { tt_dbg("[F1W] %s %d at %.1f %.1f %.1f: no pathmap under it, left\n", what, idx, p[0], p[1], p[2]); return 0; }
    if (c0 == 1 && f0 >= 0.6f) { tt_dbg("[F1W] %s %d at %.1f %.1f %.1f walk 1 open %.2f: ok\n", what, idx, p[0], p[1], p[2], f0); return 0; }
    for (ring = 1; ring <= 8; ring++) for (i = 0; i < 8 + 2 * ring; i++) {
        float a = (float)i * 6.28318f / (float)(8 + 2 * ring), d = 2.0f * (float)ring, q[3], top, bottom, f, fr, score;
        q[0] = p[0] + d * cosf(a); q[1] = p[1] + d * sinf(a);
        if (vs_union_walk(q[0], q[1]) != 1) continue;
        top = p[2] + 4.0f; bottom = p[2] - 4.0f; f = vs_ray(q[0], q[1], top, q[0], q[1], bottom);
        if (!(f >= 0.0f && f < 1.0f)) continue;
        q[2] = top + (bottom - top) * f + 0.05f;
        fr = cq_f1w_frac(q, r); score = fr - 0.02f * d;
        if (score > best) { best = score; bf = fr; bd = d; memcpy(bq, q, sizeof bq); }
    }
    if (best > -1e8f && (bf >= 0.6f || bf > f0 + 0.15f || c0 == 0)) {
        tt_dbg("[F1W] %s %d at %.1f %.1f %.1f walk %d open %.2f: moved %.1f u to %.1f %.1f %.1f open %.2f\n", what, idx, p[0], p[1], p[2], c0, f0, bd, bq[0], bq[1], bq[2], bf);
        memcpy(p, bq, sizeof bq);
        return 1;
    }
    tt_dbg("[F1W] %s %d at %.1f %.1f %.1f walk %d open %.2f: no better ground within 16 u\n", what, idx, p[0], p[1], p[2], c0, f0);
    return 0;
}
static void cq_f1w_fix(void)
{
    int i;
    for (i = 0; i < cq45_npoints(); i++)
        if (cq_f1w_fix1(cq29_points[i].p, cq29_radius, "point", i) && cq7h_on() && i < CQ_MAXPTS)
            memcpy(cq7h_node[cq7h_at[i]], cq29_points[i].p, sizeof cq7h_node[0]);
    for (i = 0; i < 2; i++) cq_f1w_fix1(cq29_bases[i], 4.0f, "base", i);
}
static uint32_t fin11r_gen;   /* (FIN11R) bumped at each new round: the per-soldier tables start empty */
static void fin11r_round_reset(uint32_t now);
static float cq_respawn_threat(const float *p, int *visible);

/* CQ14AB: set the companions' initial formation on the same walk as P1.
 * The generic Versus grid was set around the old P1 position. */
static void cq14ab_party_start(uint32_t now)
{
    extern int tt_vs_cpu(int slot);
    float leader[3], previous[3];
    int slot, have_previous = 0;
    if (!cq43_solo() || !tt_vs_cq_party() || !cq48_graph || !cq_alive(coop_first_char) ||
        getenv("TT_VS_OLDCQ14AB") || getenv("TT_VS_CQNOPOSTSPAWN")) return;
    sv26_xyz26(coop_first_char, leader);
    for (slot = 2; slot < 4; ++slot) {
        uint32_t actor = vs_twin_of(slot);
        float here[3], p[3], score = 1e30f;
        int i, found = 0;
        if (tt_vs_cpu(slot) <= 0 || !cq_alive(actor)) continue;
        sv26_xyz26(actor, here);
        if (cq29_d2(leader, here) <= 100.0f) {
            memcpy(previous, here, sizeof previous);
            have_previous = 1;
            continue;
        }
        for (i = 0; i < cq48_graph->n; ++i) {
            const Cq48Node *node = &cq48_graph->nodes[i];
            float d = cq29_d2(leader, node->p), q[3], threat, s = fabsf(d - 16.0f);
            int seen;
            if (node->component != cq48_component || d < 4.0f || d > 121.0f || s >= score ||
                fabsf(node->p[2] - leader[2]) > 2.4f) continue;
            memcpy(q, node->p, sizeof q);
            if (!sv26_ground26(q, 2.0f, 4.0f) || fabsf(q[2] - leader[2]) > 2.4f ||
                (have_previous && cq29_d2(q, previous) < 6.25f)) continue;
            threat = cq_respawn_threat(q, &seen);
            if (seen || (threat >= 0.0f && threat < 14.0f)) continue;
            if (vs_union_rim_z(q[0], q[1], q[2])) s += 6.0f;
            if (s >= score) continue;
            memcpy(p, q, sizeof p);
            found = 1;
            score = s;
        }
        if (!found) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14AB] t %u companion P%d keeps original site: no safe node near P1\n", now, slot + 1);
            continue;
        }
        vs_set_position(actor, p);
        memcpy(vs_safe[slot], p, sizeof p); vs_safe_ok[slot] = 1;
        memcpy(previous, p, sizeof previous); have_previous = 1;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14AB] t %u companion P%d starts %.1f u from P1 (was %.1f)\n",
            now, slot + 1, sqrtf(cq29_d2(leader, p)), sqrtf(cq29_d2(leader, here)));
    }
}

/* (A9OP) state for the Amon Hen opening; a9op_open (defined below a9sp_place_ok) does the work.
 * TT_VS_OLDA9OP=1: skip it entirely, same as not having this task at all. */
static int a9op_old(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDA9OP") != NULL; return v; }
static float a9op_mine[3], a9op_rival[3]; static int a9op_done = 1;
static uint32_t a9op_epoch, a9op_placed_t; static int a9op_placed;   /* (A9OP, review) for the first-exchange log */
static void a9op_open(uint32_t now);

static uint32_t cq_match_ms(void);   /* (CQLEN15: defined below) */
/* (CQPROF, 2026-12-22) the prophecy: a rule for both sides alike, drawn at the start and changed for another half way
 * (30 pairs). The key point and the supplies already moved about, but the shape of a match (captures, bleed, losses) was
 * always one. No clock of the game is random at the start (the simulation's repeats), so it takes the PC's own (sv_rand).
 * TT_VS_OLDCQPROF=1: off; TT_VS_CQPROF=1..6 forces one, all match. Log [CQPROF] */
enum { CQPR_NONE, CQPR_FAST, CQPR_BLEED, CQPR_STEEL, CQPR_TOLL, CQPR_CRATES, CQPR_KEY, CQPR_N };
static const char *const cqpr_en[CQPR_N] = { "", "LIGHTNING WAR: POINTS FALL TWICE AS FAST", "THE FLAGS WEIGH: THEY DRAIN TWICE AS FAST",
    "SHARP STEEL: EVERY BLOW HURTS MORE", "WAR OF ATTRITION: EACH FALLEN COUNTS TWO", "SPOILS OF WAR: SUPPLIES EVERY MINUTE",
    "NO REST: THERE IS ALWAYS A KEY POINT" };
static const char *const cqpr_es[CQPR_N] = { "", "GUERRA RAPIDA: LOS PUNTOS CAEN EL DOBLE", "BANDERAS PESADAS: DESGASTAN EL DOBLE",
    "ACERO AFILADO: TODO GOLPE DUELE MAS", "DESGASTE: CADA CAIDO CUENTA DOBLE", "BOTIN: SUMINISTROS CADA MINUTO",
    "SIN TREGUA: SIEMPRE HAY UN PUNTO CLAVE" };
static int cqpr_now, cqpr_half; static uint32_t cqpr_epoch, cqpr_due;
static int cqpr_is(int k) { return cqpr_now == k && cqpr_epoch == cq44_start && !cq29_winner; }
static void cqpr_draw(uint32_t now, const char *why)
{
    const char *f = getenv("TT_VS_CQPROF"); int prev = cqpr_now, k = 0;
    if (f) { k = atoi(f); if (k < 1 || k >= CQPR_N) k = 0; }
    if (!k) {
        k = 1 + (int)(sv_rand() % (unsigned)(CQPR_N - 1)); if (k == prev) k = 1 + k % (CQPR_N - 1);
    }
    cqpr_now = k; cqpr_due = now | 1u;
    tt_dbg("[CQPROF] t %u %s: %s (was %s)\n", now - cq44_start, why, cqpr_en[k], prev ? cqpr_en[prev] : "none");
}
static void cqpr_update(uint32_t now)   /* once a second */
{
    if (getenv("TT_VS_OLDCQPROF") || !cq43_solo() || !cq44_simple() || !cq29_enabled) { cqpr_now = CQPR_NONE; return; }
    if (cqpr_epoch != cq44_start) { cqpr_epoch = cq44_start; cqpr_half = 0; cqpr_draw(now, "start"); }
    if (cq29_winner || vs_state != 0) return;
    if (!cqpr_half && now - cq44_start >= cq_match_ms() / 2u) { cqpr_half = 1; cqpr_draw(now, "half way"); }
    if (cqpr_due && now - cq44_start >= 7000u) {   /* after "CAPTURE A, B AND C" */
        cqpr_due = 0;
        vs_notice_post(tt_mode_text(cqpr_en[cqpr_now], cqpr_es[cqpr_now]), 3400u, 1, 0xFFFFB0E0u, 1);
    }
}
static int cqpr_blow(int r) { return cqpr_is(CQPR_STEEL) && r > 0 && r < 1000000 ? r + (r * 3 + 9) / 10 : r; }   /* x1.3, both sides */
static int cqpr_bar(int j, int bar)   /* the bar's step doubled, whoever takes it (cq29_points[j].bar: where it was) */
{
    int d = bar - cq29_points[j].bar;
    return cqpr_is(CQPR_FAST) ? cq29_points[j].bar + 2 * d : bar;
}
static uint32_t cqpr_gap(int kind, uint32_t ms)   /* the wait to the next crate (CRATES) or key point (KEY) */
{
    if (!cqpr_is(kind)) return ms;
    return kind == CQPR_CRATES ? 45000u : 4000u;
}
static void cq29_reset(uint32_t now)
{
    { extern void tt_cq19u_loaded(void); tt_cq19u_loaded(); cq19u_dropped=0; }
    vs_strip_level(now,1);
    /* (B38) per map: [0] the Deeping Wall (17TOP1, B29); [1] the culvert (18HOLE1) and [2] the Hornburg
     * Courtyard (20YARD1), from Survival's tried ground seeds (heroes' end first). TT_VS_CQONLYTOP=1: the Wall only */
    static const float maps[3][3][3] = {
        { { 13.8f, 101.3f, 23.5f }, { 63.3f, 95.6f, 23.5f }, { 105.3f, 96.0f, 23.5f } },
        { { 8.0f, -90.0f, -3.0f }, { 8.0f, -35.0f, 0.0f }, { 8.0f, 30.0f, 0.1f } },
        { { 25.0f, -53.0f, 25.2f }, { 25.0f, -94.0f, 12.2f }, { 45.0f, -120.0f, 12.2f } }
    };
    static const float mapbases[3][2][3] = {
        { { -42.1f, 92.5f, 23.5f }, { 169.0f, 107.2f, 23.5f } },
        { { -1.0f, -113.0f, -4.4f }, { 8.0f, 55.0f, 0.1f } },
        { { -12.0f, -10.0f, 30.3f }, { 25.0f, -125.0f, 12.2f } }
    };
    unsigned li = MEM32(0x1BB2A4u);
    int m = li == 10u ? 1 : li == 11u ? 2 : 0;
    const float (*points)[3] = maps[m], (*bases)[3] = mapbases[m];
    float custom[CQ_MAXPTS][3];
    const char *s;
    int i, j, valid = 1, tickets;
    cq29_ready = 1; cq29_level = coop_level_n;
    cq29_enabled = li == 9u || ((li == 10u || li == 11u) && !getenv("TT_VS_CQONLYTOP")) || cq7h_on();   /* (C7H) Amon Hen */
    memset(custom, 0, sizeof custom);
    memcpy(custom, points, sizeof maps[0]);
    if (m == 0 && !getenv("TT_VS_CQOLDPOINTS")) {   /* (C7P) the Wall: one end, the middle, the other end */
        static const float spread[3][3] = { { -12.0f, 103.0f, 23.5f }, { 63.3f, 103.0f, 23.5f }, { 138.0f, 103.0f, 23.5f } };
        memcpy(custom, spread, sizeof spread);
    }
    if (cq7h_on()) {   /* (C7H) the chain on the ground, the five points on it */
        for (i = 0; i < CQ7H_N; ++i) { memcpy(cq7h_node[i], cq7h_chain[i], sizeof cq7h_node[i]); cq7h_snap(cq7h_node[i]); }
        {   static const int x3[CQ_MAXPTS] = { 7, 10, 14, 14, 14 }, x5[CQ_MAXPTS] = { 0, 7, 10, 14, 16 }, xx5[CQ_MAXPTS] = { 6, 8, 10, 12, 14 };   /* (CQX3) (CQX5) */
            memcpy(cq7h_at, cqx5_on() ? xx5 : cqx3_on() ? x3 : x5, sizeof cq7h_at); }
        if (cq19_seven()) {
            static const int at[CQ_MAXPTS]={2,4,6,8,10,12,14};
            memcpy(cq7h_at,at,sizeof at);
            for (i=0;i<CQ7H_N;++i) {
                float q[3]; int ok=cq19_node(i,256u,q);
                if (ok) memcpy(cq7h_node[i],q,sizeof q);
                tt_dbg("[CQ19P] node %d floor %d pm %d xyz %.1f %.1f %.1f\n",i,ok,cqpmx_pm_at(cq7h_node[i]),
                    cq7h_node[i][0],cq7h_node[i][1],cq7h_node[i][2]);
            }
        }
        for (i = 0; i < CQ_MAXPTS; ++i) memcpy(custom[i], cq7h_node[cq7h_at[i]], sizeof custom[i]);
        if (!cq19_seven())
        tt_dbg("[C7H] Amon Hen points A %.1f %.1f %.1f B %.1f %.1f %.1f C %.1f %.1f %.1f D %.1f %.1f %.1f E %.1f %.1f %.1f\n",
            custom[0][0], custom[0][1], custom[0][2], custom[1][0], custom[1][1], custom[1][2], custom[2][0], custom[2][1], custom[2][2],
            custom[3][0], custom[3][1], custom[3][2], custom[4][0], custom[4][1], custom[4][2]);
    }
    s = getenv("TT_VS_CQPOINTS");
    if (s) {
        valid = sscanf(s, "%f,%f,%f;%f,%f,%f;%f,%f,%f",
            &custom[0][0], &custom[0][1], &custom[0][2],
            &custom[1][0], &custom[1][1], &custom[1][2],
            &custom[2][0], &custom[2][1], &custom[2][2]) == 9;
        for (i = 0; i < 3; ++i) for (j = 0; j < 3; ++j)
            if (!(fabsf(custom[i][j]) <= 5000.0f)) valid = 0;
        cq29_enabled = valid;
        if (!valid) tt_dbg("[CQ] invalid TT_VS_CQPOINTS; phase 2 disabled\n");
    }
    s = getenv("TT_VS_CQRADIUS"); cq29_radius = s ? (float)atof(s) : 8.0f;
    if (!(cq29_radius >= 1.0f && cq29_radius <= 100.0f)) cq29_radius = 8.0f;
    s = getenv("TT_VS_CQTICKETS"); tickets = s ? atoi(s) : (cq44_simple() ? (cqbl_on() ? 300 : 240) : 150);   /* (CQBLEED15) */
    if (tickets < 1) tickets = 1;
    if (tickets > 1000000) tickets = 1000000;
    cq29_tickets[0] = cq29_tickets[1] = tickets;
    for (i = 0; i < CQ_MAXPTS; ++i) {   /* (C7H) the first half the heroes', the middle nobody's, the rest the villains' */
        int np = cq19_seven()?7:cq45_npoints() == 5 ? 5 : 3;
        memcpy(cq29_points[i].p, custom[i], sizeof custom[i]);
        cq29_points[i].owner = i >= np ? 0 : 2 * i < np - 1 ? 1 : 2 * i > np - 1 ? -1 : 0; cq29_points[i].bar = cq29_points[i].owner * 100;
        if (cq19_seven()) {
            cq29_points[i].owner=i==0?1:i==cq19_east()?-1:0;
            cq29_points[i].bar=100*cq29_points[i].owner;
        }
        cq29_points[i].h = cq29_points[i].v = 0;
    }
    if (cq45_npoints() == 2) {
        cq29_points[1] = cq29_points[2]; /* HOLE: retain the two native end points. */
        memset(&cq29_points[2], 0, sizeof cq29_points[2]);
    }
    memcpy(cq29_bases, bases, sizeof cq29_bases);
    if (li == 10u && !getenv("TT_VS_OLDG2A") && !getenv("TT_VS_OLDHOLESPAWN")) {   /* (G2A) the Breached Wall's bases inside the play (Gumpolas, 2.0.4):
         * Rohan's at y -113 was the stair behind the great door, Isengard's at y 55 the ground behind the catapult, both shut off, and the
         * soldiers, their reinforcements and player 1's first place (C7L3) came out there. Now Rohan's just behind A (y -96), Isengard's
         * between B and C (y 0), the bands P1's own spawns already keep to (cq_hole_band). TT_VS_OLDG2A=1: as before */
        static const float g2a[2][3] = { { 8.0f, -96.0f, -3.0f }, { 8.0f, 0.0f, 0.1f } };
        tt_dbg("[G2A] Breached Wall bases: Rohan %.1f %.1f -> %.1f %.1f, Isengard %.1f %.1f -> %.1f %.1f\n", cq29_bases[0][0], cq29_bases[0][1],
            g2a[0][0], g2a[0][1], cq29_bases[1][0], cq29_bases[1][1], g2a[1][0], g2a[1][1]);
        memcpy(cq29_bases, g2a, sizeof g2a);
    }
    /* (A9OP) trial only, off by default: Isengard closer in than G2A1 (y 0), still behind cq_hole_band
     * (checked here through the shared A9SP gate, side 0 = villain). Two candidates (puntos.tsv
     * testA/testB near the stair), first one that passes wins; if neither does, G2A's base stands.
     * Rohan's own G2A0 opening is left exactly as is. TT_VS_A9OPCQI=1 to try this. */
    if (li == 10u && getenv("TT_VS_A9OPCQI")) {
        static const float a9opi[2][3] = { { 8.0f, -64.0f, -6.70f }, { 8.0f, -34.0f, -4.49f } };
        float cand[3]; int kk, okk = 0;
        for (kk = 0; kk < 2 && !okk; ++kk) {
            memcpy(cand, a9opi[kk], sizeof cand);
            okk = a9sp_place_ok("a9op_cqi", now, 0u, 0, 6.0f, 18.0f, cand);
        }
        if (okk) {
            tt_dbg("[A9OP] Breach Isengard base trial %.1f %.1f -> %.1f %.1f\n", cq29_bases[1][0], cq29_bases[1][1], cand[0], cand[1]);
            memcpy(cq29_bases[1], cand, sizeof cand);
        } else tt_dbg("[A9OP] Breach Isengard base trial: both candidates failed validation, kept %.1f %.1f\n", cq29_bases[1][0], cq29_bases[1][1]);
    }
    if (cq7h_on()) { memcpy(cq29_bases[0], cq7h_node[CQ7H_HB], sizeof cq29_bases[0]); memcpy(cq29_bases[1], cq7h_node[CQ7H_N - 1], sizeof cq29_bases[1]); }   /* (C7H) (C7H3) */
    if (!getenv("TT_VS_OLDF1W")) cq_f1w_fix();   /* (F1W) points and bases on walkable ground */
    /* (A9OP) Amon Hen opening: one shot, armed again on every reset. The two candidates straddle
     * N10 (puntos.tsv testA/testB); whichever is nearer to P1's own side is "mine" so he ends up
     * on his own side of the point, the other becomes where the already-alive rival(s) are put.
     * a9op_open (called once cq33_ready, from cq_frame) does the actual moving and validation. */
    if (cq7h_on() && !cq19_seven() && !a9op_old()) {
        static const float a9op_A[3] = { 327.0f, -100.0f, -14.13f }, a9op_B[3] = { 357.0f, -105.0f, -15.86f };
        int villain = cq_player_villain();
        memcpy(a9op_mine, villain ? a9op_B : a9op_A, sizeof a9op_mine);
        memcpy(a9op_rival, villain ? a9op_A : a9op_B, sizeof a9op_rival);
        a9op_done = 0; a9op_placed = 0;
    } else a9op_done = 1;   /* not Amon Hen, or TT_VS_OLDA9OP=1: a9op_open never fires */
    cq19_offer=cq19_menu=cq19_warn=cq19_extended=0; cq19_r3=1;
    cq_archer = cq_spawn_class = cq_spawn_confirmed = 0;
    cq19_cls=-1; cq19_reload=0; cq19_class_level=coop_level_n;
    if (cq19_classes()) {
        cq19_cls=cq3_cls();
        if (cq19_cls<0) cq19_cls=0;
        cq_spawn_class=cq19_default_class();
        tt_dbg("[CQ19K] active class %d (0 sword, 1 bow, 2 pike)\n",cq19_cls);
        {   extern volatile int tt_vs_menu_on;   /* (CQ19K2) which way the match began: options.c tt_vs_cq_class follows the class picked on death in both */
            tt_dbg("[CQ19K2] match by %s: class picked on death %s\n", tt_vs_menu_on ? "menu" : getenv("TT_VS_CONQUEST") ? "TT_VS_CONQUEST" : "other",
                getenv("TT_VS_OLDCQ19K") ? "off (TT_VS_OLDCQ19K)" : !tt_vs_menu_on && getenv("TT_VS_OLDCQ19K2") ? "off (TT_VS_OLDCQ19K2)" : "followed"); }
    }
    if (cq3_cls() == 1) cq_archer = cq_spawn_class = 1;   /* (CQ3) the archer's body */
    cq_spawn_buttons = ~0u;
    memset(cq29_deaths, 0, sizeof cq29_deaths);
    cq19_guard[0]=cq19_guard[1]=cq19_guard_until=cq19_stunned=0;
    cq33_ready = cq33_nallies = 0;
    cq33_reinf = cq33_push = cq33_census = now; cq33_turn = 0;
    cq33_nmarch[0] = cq33_nmarch[1] = 0;
    memset(cq33_allies, 0, sizeof cq33_allies);
    cq29_winner = 0; cq29_inside = -1; cq29_was_down = 0; cq29_hold_side = 0;
    cq_merit = cq_promoted = 0;
    a10as_t = 0; a10as_fail = 0;   /* (A10AS) */
    for (i = 0; i < CQ_MAXPTS; ++i) cq_merit_last_owner[i] = cq29_points[i].owner;
    cq29_tick = cq29_bleed = cq29_log = cq29_hold = cq29_notice = now;
    cq40_hero_bleed = now;
    cqd_heat = 0.0f; cqd_lvl = cqd_kills = 0; cqd_t = cqd_hunt = now; memset(cqd_h_e, 0, sizeof cqd_h_e);   /* (C7H3) */
    cqs_surge_until = now;   /* (C7H4) */
    cq44_start = now; cq45_plan = now - 20000u; cq33_push = now - 4000u;
    if (!getenv("TT_VS_OLDCQ19A")) {
        memset(&cq19a,0,sizeof cq19a); cq19a.t=now;
        tt_dbg("[CQ19A] NPC contact 12 u, ticket ledger R/I\n");
    }
    if (!getenv("TT_VS_OLDCQ14I")) {
        memset(cq32_t, 0, sizeof cq32_t);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14I] t %u point attack notice timers reset\n", now);
    }
    for (i = 0; i < CQ_MAXPTS; ++i) cq45_owned[i] = now;
    cq45_rotation[0] = cq45_rotation[1] = 0;
    cq48_prepare(now);
    if (cq48_graph && !getenv("TT_VS_OLDFIN10C")) {   /* (FIN10C) each base on the battlefield's walk: the Courtyard's Rohan base sat cut off on the keep, so P1 and the allies came back where nobody can play; TT_VS_OLDFIN10C=1 */
        int b10;
        for (b10 = 0; b10 < 2; ++b10) {
            int any = cq48_nearest(cq29_bases[b10], -1), nd = cq48_nearest(cq29_bases[b10], cq48_component);
            if (nd < 0) continue;
            if (any < 0 || cq48_graph->nodes[any].component != cq48_component
                || cq29_d2(cq29_bases[b10], cq48_graph->nodes[nd].p) > 64.0f
                || fabsf(cq29_bases[b10][2] - cq48_graph->nodes[nd].p[2]) >= 4.0f) {
                tt_dbg("[FIN10C] base %d from %.1f %.1f %.1f to node %d %.1f %.1f %.1f\n", b10, cq29_bases[b10][0], cq29_bases[b10][1], cq29_bases[b10][2],
                    nd, cq48_graph->nodes[nd].p[0], cq48_graph->nodes[nd].p[1], cq48_graph->nodes[nd].p[2]);
                memcpy(cq29_bases[b10], cq48_graph->nodes[nd].p, sizeof cq29_bases[b10]);
            }
        }
    }
    if (cq48_graph && getenv("TT_VS_G2DUMP")) { int q; for (q = 0; q < cq48_graph->n; ++q) tt_dbg("[G2DUMP] node %d comp %d %.1f %.1f %.1f\n", q, cq48_graph->nodes[q].component, cq48_graph->nodes[q].p[0], cq48_graph->nodes[q].p[1], cq48_graph->nodes[q].p[2]); }   /* (research) */
    ia3_bases(now);   /* (IA3) Amon Hen base 0, Deeping Wall west: a walk back from the flags */
    if (cq19_seven()) {
        char list[320]; int w=0;
        for (i=0;i<7;++i) {
            float *p=cq29_points[i].p;
            w+=snprintf(list+w,sizeof list-(size_t)w,"%c %.1f %.1f %.1f ",'A'+i,p[0],p[1],p[2]);
        }
        tt_dbg("[C7H] Amon Hen points %s\n",list);
        tt_dbg("[CQ19P] start owners Rohan A Isengard %c neutral 5 bases %.1f %.1f %.1f / %.1f %.1f %.1f\n",
               'A'+cq19_east(),cq29_bases[0][0],cq29_bases[0][1],cq29_bases[0][2],
               cq29_bases[1][0],cq29_bases[1][1],cq29_bases[1][2]);
    }
    cq_hole_roster();
    {   /* (CQ12E01) a Rohan P1 off the walk (the Breached Wall's stair): moved as an Isengard one */
        int e01 = 0;
        if (!cq_player_villain() && !getenv("TT_VS_OLDCQ12E01") && cq48_graph && coop_first_char) {
            float s[3]; int nd;
            s[0] = MEMF(coop_first_char + 0xF0u); s[1] = MEMF(coop_first_char + 0xF4u); s[2] = MEMF(coop_first_char + 0xF8u);
            nd = cq48_nearest(s, -1);
            e01 = li == 10u || nd < 0 || cq48_graph->nodes[nd].component != cq48_component
                || cq29_d2(s, cq48_graph->nodes[nd].p) > 64.0f || fabsf(s[2] - cq48_graph->nodes[nd].p[2]) >= 4.0f;
            tt_dbg("[CQ12E01] Rohan P1 start %.1f %.1f %.1f node %d: %s\n", s[0], s[1], s[2], nd, e01 ? "moved to a spawn" : "kept");
        }
        if (e01 && !getenv("TT_VS_CQNOPOSTSPAWN")) {
            float p[3];
            if (cq_player_spawn(p)) {
                tt_dbg("[CQ12E01] P1 to %.1f %.1f %.1f\n", p[0], p[1], p[2]);
                vs_set_position(coop_first_char, p); memcpy(vs_safe[0], p, sizeof p); vs_safe_ok[0] = 1;
            }
        }
    }
    if (cq_player_villain() && !getenv("TT_VS_CQNOPOSTSPAWN")) {
        float p[3];
        if (cq_player_spawn(p)) {
            vs_set_position(coop_first_char, p);
            memcpy(vs_safe[0], p, sizeof p);
            vs_safe_ok[0] = 1;
        }
    }
    if (cq19_seven() && coop_va_ok(coop_first_char,0x500u)) {
        int pt=cq_player_villain()?cq19_east():0;
        float *p=cq29_points[pt].p;
        if (cqpmx_pm_at(p)>=0) { vs_set_position(coop_first_char,p); memcpy(vs_safe[0],p,3*sizeof(float)); vs_safe_ok[0]=1; }
    }
    cq14ab_party_start(now);
    cq48_sample_at = 0; memset(cq48_previous, 0, sizeof cq48_previous);
    cq46_log = now - 10000u; cq46_step = now;
    memset(cq46_duty, 0, sizeof cq46_duty);
    if (!getenv("TT_VS_OLDFIN11R")) fin11r_round_reset(now);   /* (FIN11R) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ44] start t %u arena %u tickets h %d v %d mode %s limit_ms %u\n",
        now, li, cq29_tickets[0], cq29_tickets[1], cq44_simple() ? "simple" : "classic", cq_match_ms());   /* (CQLEN15: the real limit) */
    if (cq44_simple()) {
        cq44_results_sent = 0; cq44_wait_live = 0;
        cq44_nroster = 0; cq44_recycle_at = now; memset(cq44_roster, 0, sizeof cq44_roster);
        if (cq29_enabled && !getenv("TT_VS_NOINTRO"))
            vs_notice_post(cq45_npoints() == 2
                ? tt_mode_text("CAPTURE A AND B", "CAPTURA A Y B")
                : cq19_seven()?tt_mode_text("CAPTURE A THROUGH G","CAPTURA DE A A G")
                : cq45_npoints() >= 5 && !getenv("TT_VS_OLDCQ12E9") ? tt_mode_text("CAPTURE A, B, C, D AND E", "CAPTURA A, B, C, D Y E")   /* (CQ12E9) */
                : tt_mode_text("CAPTURE A, B AND C", "CAPTURA A, B Y C"),
                3000u, 1, 0xFFFFB050u, 1);
        cq6s_t0 = cq29_tickets[0]; cq6s_low[0] = cq6s_low[1] = 0;
        if (!vs_strip_on() && cq29_enabled) c6v_event(C6V_START, cq_player_villain());   /* (C6V) */
        if (cq29_enabled && cq6s_on() && !getenv("TT_VS_NOINTRO")) {   /* (C6S) "ROHAN CONTRA ISENGARD", his side first */
            char t[64]; int me = cq_player_villain();
            snprintf(t, sizeof t, tt_mode_text("%s AGAINST %s", "%s CONTRA %s"), cq_fac(me), cq_fac(!me));
            vs_notice_post(t, 3000u, 1, 0xFFE8E8E8u, 1);
        }
    }
    if (getenv("TT_VS_CQLOG") && cq40_bleed_ms() != 5000u)
        tt_dbg("[CQ] b40 policy level %u hero_bleed_ms %u villain_bleed_ms 5000\n",
            MEM32(0x1BB2A4u), cq40_bleed_ms());
    cq_asc_swapped = cq_asc_hero = cq_asc_pending = cq_asc_forced = 0; cq_asc_t0 = now;   /* (C7C3) */
    if (c7k_on()) { c7k_start = now; c7k_changed = c7k_old = c7k_new = c7k_enemy = 0; c7k_input_phase = -1; c7k_done = c7k_sample = c7k_encounter = 0; c7k_xprev = c7k_xcount = 0; }   /* (C7C1) (C7C2) */
    tt_dbg("[CQ] phase2 enabled %d level %u tickets h %d v %d radius %.1f\n",
        cq29_enabled, MEM32(0x1BB2A4u), tickets, tickets, cq29_radius);
    if (c7c0_on()) {   /* (C7C0) after cq_hole_roster; clock spans native rounds on levels 6-8 */
        if (c7c0_level != coop_level_n) { c7c0_level = coop_level_n; c7c0_start = now; c7c0_stage = 0; }
        c7c0_dump(now, 0);
    }
}

/* Own point nearest a non-owned or contested point; enemy base breaks the
 * all-owned/no-front case. Stable A/B/C order breaks equal distances. */
static int cq29_front(int owner)
{
    int i, j, best = -1;
    float distance = 1e30f;
    for (i = 0; i < cq45_npoints(); ++i) if (cq29_points[i].owner == owner) {
        float near = 1e30f;
        for (j = 0; j < cq45_npoints(); ++j) if (j != i && (cq29_points[j].owner != owner
            || (cq29_points[j].h && cq29_points[j].v))) {
            float d = cq29_d2(cq29_points[i].p, cq29_points[j].p);
            if (d < near) near = d;
        }
        if (near == 1e30f) near = cq29_d2(cq29_points[i].p, cq29_bases[owner > 0 ? 1 : 0]);
        if (best < 0 || near < distance) { best = i; distance = near; }
    }
    return best;
}

/* Pointer-keyed, bounded ledger; no charge on first observation or on
 * disappearance. Keep missing entries so a roster reorder cannot double debit. */
static void cq29_death(uint32_t e, int side, int alive)
{
    int i, slot = -1;
    for (i = 0; i < COOP_MAXCHARS + 2; ++i) {
        if (cq29_deaths[i].actor == e) { slot = i; break; }
        if (!cq29_deaths[i].actor && slot < 0) slot = i;
    }
    if (slot < 0) return;
    /* CQ14A: the native dead/inactive bits can flicker with HP left. Preserve
       a living AI actor's ledger entry until its health actually reaches zero. */
    if (cq44_simple() && !getenv("TT_VS_OLDCQ13T") && !getenv("TT_VS_OLDCQ14A") &&
        e != coop_first_char && e != coop_p2 && !cq_party_actor(e)) {
        int32_t hp = (int32_t)MEM32(e + 0x2FCu);
        int nonlethal = !alive && hp > 0 && cq29_deaths[slot].alive;
        if (nonlethal && !cq29_deaths[slot].nonlethal && getenv("TT_VS_CQLOG"))
            tt_dbg("[CQ14A] no debit t %u actor %08X side %d hp %d flags %08X\n",
                coop_now(), e, side, hp, MEM32(e + 0x49Cu));
        cq29_deaths[slot].nonlethal = nonlethal;
        if (nonlethal) alive = 1;
    }
    if (cq29_deaths[slot].actor == e && cq29_deaths[slot].alive && !alive) {
        int oldside = cq29_deaths[slot].side;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ45] death t %u e %08X side %d at %.2f %.2f %.2f state %u hp %d\n",
            coop_now(), e, oldside, MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u),
            MEM32(e + 0x408u), (int32_t)MEM32(e + 0x2FCu));
        if (getenv("TT_VS_CQLOG")) {   /* (CQDEATHWHY) who he was after, who killed him, from where */
            uint32_t c = MEM32(e + 0x494u), t = 0, k = MEM32(e + 0x4BCu), md = 0; float dt = -1.0f, dk = -1.0f, dp = -1.0f;
            if (coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e) { t = MEM32(c + 0x98u); md = MEM32(c + 0xACu); }
            if (coop_va_ok(t, 0x500u)) dt = sqrtf(cq_distance2(e, t));
            if (coop_va_ok(k, 0x500u)) dk = sqrtf(cq_distance2(e, k));
            if (coop_va_ok(coop_first_char, 0x500u)) dp = sqrtf(cq_distance2(e, coop_first_char));
            tt_dbg("[CQDEATHWHY] side %d %08X after %s %.1f u mode %u, killed by %s %.1f u, P1 at %.1f u, near spawn %d\n", oldside, e,
                t == 0 ? "nobody" : t == coop_first_char ? "P1" : t == k ? "his killer" : "another", dt, md,
                k == coop_first_char ? "P1" : k == 0 ? "?" : "a soldier", dk, dp, cqsp4_was_near(e, coop_now()));
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ46] death t %u e %08X side %d flags %08X bits %08X down %d fell %d\n",
            coop_now(), e, oldside, MEM32(e + 0x49Cu), MEM32(e + 0x110u),
            e == coop_first_char ? coop_down[0] : 0, e == coop_first_char ? vs_fell[0] : 0);
        if ((!cq44_simple() || !getenv("TT_VS_OLDCQ13T")) && cq29_tickets[oldside] > 0) {   /* (CQ13T) simple Conquest too: every death costs its side a ticket */
            --cq29_tickets[oldside];
            if (cqpr_is(CQPR_TOLL) && cq29_tickets[oldside] > 0) --cq29_tickets[oldside];   /* (CQPROF) */
            if (!getenv("TT_VS_OLDCQ19A")) ++cq19a.deaths[oldside];
            if (cq44_simple() && getenv("TT_VS_CQLOG")) tt_dbg("[CQ13T] death costs side %d a ticket: %d left\n", oldside, cq29_tickets[oldside]);
        }
        cq11e_first(e, oldside);   /* (CQ11E) first blood */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] death e %08X side %s tickets %d\n",
            e, oldside ? "villains" : "heroes", cq29_tickets[oldside]);
    }
    cq29_deaths[slot].actor = e; cq29_deaths[slot].side = side;
    cq29_deaths[slot].alive = alive;
}

static float cq_respawn_threat(const float *p, int *visible)
{
    int i;
    float nearest2 = 1e18f;
    *visible = 0;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i];
        float q[3], dz, d2;
        if (!cq_soldier(e, cq_player_villain())) continue;
        sv26_xyz26(e, q);
        dz = q[2] - p[2];
        d2 = cq29_d2(p, q) + dz * dz;
        if (d2 < nearest2) nearest2 = d2;
        if (!*visible && vs_ray(q[0], q[1], q[2] + 1.5f, p[0], p[1], p[2] + 1.5f) >= 0.98f)
            *visible = 1;
    }
    return nearest2 < 1e18f ? sqrtf(nearest2) : -1.0f;
}

static void cq_respawn_log(const char *site)
{
    float p[3], nearest;
    int visible;
    if (!getenv("TT_VS_CQLOG")) return;
    sv26_xyz26(coop_first_char, p);
    nearest = cq_respawn_threat(p, &visible);
    tt_dbg("[CQ49] respawn d_near %.2f visible %d site %s t %u\n", nearest, visible, site, coop_now());
}

/* (2.0.4) the Breached Wall (18HOLE1): P1's spawns in the play between the points, a playtest -- the hidden sites nearest a
 * side's front were Rohan's stair behind the great door and Isengard's ground behind the catapult, both shut off.
 * Rohan from y -100 (A at -90), Isengard to y 5 (B at 20 is in the catapult's frame), neither on the stair (x < -15, y < -100). TT_VS_OLDHOLESPAWN */
static int cq_hole_on(void) { return MEM32(0x1BB2A4u) == 10u && !getenv("TT_VS_OLDHOLESPAWN"); }
static int cq_hole_band(const float *q, int villain)
{
    if (!cq_hole_on()) return 1;
    if (q[0] < -15.0f && q[1] < -100.0f) return 0;
    return villain ? q[1] <= 5.0f : q[1] >= -100.0f;   /* (Isengard: B itself, y 20, is in the catapult's frame, a playtest video) */
}
static int cq_player_spawn(float *p)
{
    int pass, hole = cq_hole_on();
    int i, best = -1, visible, villain = cq_player_villain(), front = cq29_front(villain ? -1 : 1), pk9 = cq9p_get();
    float score = 1e18f;
    const float *from;
    if (pk9 == -2) front = -1; else if (pk9 >= 0) front = pk9;   /* (CQ9P) the chosen spawn */
    from = front < 0 ? cq29_bases[villain] : cq29_points[front].p;
    if (cq19_hero() && (cq19_menu || coop_down[0]) && (pk9==-2 || pk9>=0)) {
        int n;
        for (n=0;n<25;++n) {
            float a=n*2.399963f,r=n?2.0f+(n%5):0.0f;
            p[0]=from[0]+r*cosf(a); p[1]=from[1]+r*sinf(a); p[2]=from[2];
            if (!cq19_risk(p) && vs_union_walk(p[0],p[1])==1) {
                float g=tt_vs_ground_below(p[0],p[1],p[2]+3,8);
                if (g==g && fabsf(g-from[2])<4) {p[2]=g;return 1;}
            }
        }
        return 0;
    }
    if (!cq19_seven() && front < 0 && !villain && cqx_r_on() && cq7h_on() && !getenv("TT_VS_OLDC33E")) {   /* (C33E) the campaign's start */
        static const float c33e_start[3] = { 94.9f, -102.5f, 12.3f }; from = c33e_start; }
    if (pk9 == -3) from = cq9t_p;   /* (CQ9T) the rally banner */
    if (!cq48_graph && front < 0 && pk9 != -3 && !villain && c33e_start_spot(p)) return 1;   /* (C33E2) */
    if (!cq48_graph) { int r9; c33e_player = 1; cq9p_force = pk9; r9 = cq7h_on() && cq7h_spawn(villain ? -1 : 1, p); cq9p_force = -1; c33e_player = 0; return r9; }   /* (C7H3) */
    for (pass = 0; pass < 2 && best < 0; ++pass)   /* (2.0.4) the second pass: the Breached Wall's band, seen or not */
    for (i = 0; i < cq48_graph->n; ++i) {
        float q[3], distance, threat;
        if (cq48_graph->nodes[i].component != cq48_component) continue;
        memcpy(q, cq48_graph->nodes[i].p, sizeof q);
        if (!cq_hole_band(q, villain)) continue;
        if (pass && !hole) break;
        distance = cq29_d2(q, from);
        if (distance >= score || !sv26_ground26(q, 2.0f, 4.0f) ||
            fabsf(q[2] - cq48_graph->nodes[i].p[2]) > 2.0f) continue;
        threat = cq_respawn_threat(q, &visible);
        if (!pass && (visible || (threat >= 0.0f && threat < 24.0f))) continue;
        if (!rsok(1, "P1 node", q)) continue;   /* (RESPAWNOK) */
        best = i;
        score = distance;
        memcpy(p, q, sizeof q);
    }
    if (hole && best >= 0 && getenv("TT_VS_CQLOG")) tt_dbg("[HOLESPAWN] P1 (%s) at %.1f %.1f %.1f\n", villain ? "Isengard" : "Rohan", p[0], p[1], p[2]);
    return best >= 0;
}

static void cq29_respawn(void)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int front = cq44_simple() ? -1 : cq29_front(1), k, i, safe;
    const float *from = front >= 0 ? cq29_points[front].p : cq29_bases[0];
    float p[3], q[3], d;
    if (cq44_simple() && !getenv("TT_VS_CQNOPOSTSPAWN")) {
        if (cq_player_spawn(p)) {
            memcpy(vs_safe[0], p, sizeof p); vs_safe_ok[0] = 1; vs_set_position(coop_first_char, p);
            cq_respawn_log("graph");
        } else {
            tt_dbg("[CQ48] postspawn_wait P1 no hidden graph site\n");
            cq_respawn_log("native");
        }
        return;
    }
    for (k = 0; k < (cq44_simple() ? 16 : 8); ++k) {
        if (k < 8) {
            if (!tt_vs_spot_from(from[0], from[1], 6.0f, 6.0f + 2.0f * (float)k, 20.0f, p)) continue;
        } else {
            float a = (float)(k - 8) * 0.785398163f;
            p[0] = from[0] + 8.0f * cosf(a); p[1] = from[1] + 8.0f * sinf(a); p[2] = from[2];
        }
        if (cq44_simple() && (!sv26_ground26(p, 2.0f, 4.0f) || fabsf(p[2] - from[2]) >= 4.0f)) continue;
        if ((!getenv("TT_VS_OLDF1X") && vs_union_walk(p[0], p[1]) == 0)) continue;   /* (F1X) on walkable ground */
        d = cq29_d2(from, p);
        if (!(d >= 36.0f && d <= 400.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
        safe = 1;
        for (i = -1; i < coop_nchars; ++i) {
            uint32_t e = i < 0 ? coop_p2 : coop_chars[i];
            if (cq44_simple() && i < 0) continue;
            if (i < 0 ? !cq29_up(e, 1) : !cq_soldier(e, 0)) continue;
            q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
            if (cq29_d2(p, q) < (cq44_simple() ? 576.0f : 225.0f)) safe = 0;
        }
        if (!safe) continue;
        /* (A9SP) the legacy (non-simple) branch above had no ground/band check at all beyond the
         * loose F1X union_walk!=0 test; this is the same final gate the other five sites share. */
        if (!a9sp_place_ok("cq29_respawn", coop_now(), coop_first_char, cq_player_villain() ? 0 : 1, 2.0f, 6.0f, p)) continue;
        /* Survival sv_rise: hero placement and the edge guard's safe spot. */
        vs_safe[0][0] = p[0]; vs_safe[0][1] = p[1]; vs_safe[0][2] = p[2]; vs_safe_ok[0] = 1;
        p[2] += vs_lift() * 0.5f; vs_set_position(coop_first_char, p);
        cq_respawn_log("front");
        tt_dbg("[CQ] respawn P1 front %c to %.1f %.1f %.1f\n", front < 0 ? '-' : 'A' + front, p[0], p[1], p[2]);
        return;
    }
    cq_respawn_log("native");
    tt_dbg("[CQ] respawn P1 front %c no safe site; native position kept\n", front < 0 ? '-' : 'A' + front);
}

/* (B38) the end: 5 s of VICTORIA/DERROTA, then the match's results and the menu (vs_state 2, as Survival's end) */
static uint32_t cq38_won;
static void cq29_end(int winner, const char *reason, uint32_t now)
{
    cq29_winner = winner; cq29_notice = now; cq38_won = now | 1u;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ44] end duration_ms %u winner %s reason %s tickets h %d v %d points h %d v %d\n",
        now - cq44_start, winner == 2 ? "draw" : winner > 0 ? "heroes" : "villains", reason, cq29_tickets[0], cq29_tickets[1],
        cq7h_owned(1), cq7h_owned(-1));
    vs_say_big(cq_outcome_text(winner), 2000u);
    cq11d_end(winner);   /* (CQ11D) the records that last */
    if (!vs_strip_on() && winner != 2) { int me6 = cq_player_villain(); c6v_event((winner < 0) == (me6 != 0) ? C6V_WIN : C6V_LOSE, me6); }   /* (C6V) */
    if (cq6s_on() && cq44_simple() && winner != 2) {   /* (C6S) */
        char t[64];
        snprintf(t, sizeof t, tt_mode_text("%s WINS", "%s GANA"), cq_fac(winner < 0));
        vs_notice_post(t, 2500u, 1, winner < 0 ? 0xFF6060FFu : 0xFFFFB050u, 1);
    }
    tt_dbg("[CQ] end winner %s reason %s\n", winner == 2 ? "draw" : winner > 0 ? "heroes" : "villains", reason);
}
static uint32_t cq_match_ms(void)
{
    const char *pilot = getenv("TT_VS_CQTESTSECONDS");
    /* (CQLEN15, jefes38) 15 minutes a match, not 10: "partidas en plan de 15 minutos" (the user, 2026-12-21); bots J36 had
     * every match over by the clock or before it (Patio 135 s, the Breached Wall a draw at 600 s), a fight hardly started.
     * TT_VS_CQTESTSECONDS still sets it (20..1800 s). TT_VS_OLDCQLEN15=1: 600 s as before. Log [CQLEN15] */
    static int old = -1; int def, seconds;
    if (old < 0) { old = getenv("TT_VS_OLDCQLEN15") != NULL; tt_dbg("[CQLEN15] %s\n", old ? "off: 600 s a match" : "on: 900 s a match"); }
    def = old ? 600 : 900;
    seconds = pilot ? atoi(pilot) : def;
    return (uint32_t)(seconds >= 20 && seconds <= (old ? 600 : 1800) ? seconds : def) * 1000u;
}
static void cq38_results(uint32_t now)
{
    if ((cq44_simple() && cq44_results_sent) || !cq29_winner || vs_state == 2 || !cq38_won || now - cq38_won < 5000u || getenv("TT_VS_CQNOEND")) return;
    vs_score[0] = cq29_tickets[0]; vs_score[1] = cq29_tickets[1];
    if (cq44_simple()) {
        extern int tt_vs_res_win, tt_vs_res_score[2];
        cq44_results_sent = 1;
        tt_vs_res_win = (cq29_winner < 0) != cq_player_villain();
        tt_vs_res_score[0] = cq29_tickets[cq_player_villain()];
        tt_vs_res_score[1] = cq29_tickets[!cq_player_villain()];
    }
    vs_last_win = cq29_winner == 2 ? -1 : (cq29_winner < 0) != cq_player_villain();
    vs_state = 2; vs_t = now;
    tt_dbg("[CQ] results: tickets h %d v %d, back to the menu after the results\n", cq29_tickets[0], cq29_tickets[1]);
}
static uint32_t cq38_hold_ms(void)
{
    const char *s = getenv("TT_VS_CQHOLD"); int v = s ? atoi(s) : 60;
    if (v < 5) v = 5;
    if (v > 600) v = 600;
    return (uint32_t)v * 1000u;
}

/* CQ14D: wait for the HUD's shared notice slot and serve captures before
   captain, objective and streak notices generated in the same burst. */
enum { CQ14D_STREAK, CQ14D_OBJECTIVE, CQ14D_CAPTAIN, CQ14D_CAPTURE };
static struct {
    struct vs_notice notice;
    int priority;
} cq14d_pending[12];
static unsigned cq14d_count;

/* CQ19U: use the native slot and its existing pending array, including G8.
 * One transient headline, one contextual line. Never build a second backlog. */
static int cq19u_on(void)
{
    static int enabled=-1;
    if (enabled<0) enabled=!getenv("TT_VS_OLDCQ19U") && !getenv("TT_VS_CQOLDHUD");
    return enabled && cq43_solo() && vs_state==0 && !cq29_winner;
}
static int cq19u_menu(void) { return cq19_menu || coop_down[0] || vs_fell[0]; }
static int cq19u_loading_bow(void)
{
    return cq19_classes() && cq19_reload && (int32_t)(cq19_reload-coop_now())>0 && !cq19u_menu();
}
static int cq19u_rank(const char *text)
{
    if (strstr(text,"ESQUIVA") || strstr(text,"DODGE") || strstr(text,"10 S LEFT") || strstr(text,"QUEDAN 10 S")) return 6;
    if (strstr(text,"CAPTUR") || strstr(text,"REFUERZ") || strstr(text,"TICKETS")) return 5;
    if (strstr(text,"JEFE") || strstr(text,"BOSS") || strstr(text,"CAPIT")) return 4;
    if (strstr(text,"OBJETIV") || strstr(text,"OBJECTIV") || strstr(text,"RECUPERA") || strstr(text,"RETAKE")) return 3;
    if (strstr(text,"COMBO") || strstr(text,"FORJA") || strstr(text,"FORGE")) return 1;
    return 2;
}
static uint32_t cq19_marked;
/* Only one secondary line survives a frame. The highest priority wins. */
static struct { int rank; uint32_t color; char text[96]; } cq19u_line;
static void cq19u_hint(int rank,uint32_t color,const char *text)
{
    if (cq19u_menu() || rank<=cq19u_line.rank) return;
    cq19u_line.rank=rank; cq19u_line.color=color;
    snprintf(cq19u_line.text,sizeof cq19u_line.text,"%s",text);
}
static void cq19u_select(uint32_t now)
{
    unsigned i; int pick=-1, rank;
    if (!cq19u_on()) return;
    if (!vs_notice_count) { vs_text_big=0; return; }
    rank=vs_text[0] && (int32_t)(vs_banner_until-now)>0 ? cq19u_rank(vs_text):0;
    for (i=0;i<vs_notice_count;i++) {
        int p=cq19u_rank(vs_notices[i].text);
        if (p>rank && (int32_t)(now-vs_notices[i].posted)<(int32_t)vs_notices[i].duration) { rank=p; pick=(int)i; }
    }
    cq19u_dropped+=vs_notice_count;
    if (pick>=0) {
        struct vs_notice item=vs_notices[pick];
        vs_notice_end(now,"CQ19U"); item.big=0;
        vs_notice_live=1; vs_notice_start(&item,now);
    }
    vs_notice_count=0; vs_text_big=0;
}
static void cq19u_push(const char *text,uint32_t ms,int big,uint32_t color,int force)
{
    uint32_t now=coop_now();
    if (!cq19u_on()) { vs_notice_post(text,ms,big,color,force); return; }
    cq19u_select(now);
    if (vs_text[0] && (int32_t)(vs_banner_until-now)>0 && cq19u_rank(text)<=cq19u_rank(vs_text)) {
        ++cq19u_dropped; return;
    }
    if (vs_notice_live) { ++cq19u_dropped; vs_notice_reset(); }
    vs_notice_post(text,ms,0,color,force);
}
static int cq19u_y(void) { return cq19u_menu()?112:248; }
static void cq19u_log(int second)
{
    static unsigned dropped; static uint32_t epoch,stamp;
    static int previous=-1;
    uint32_t now=coop_now();
    int shown=second+(vs_text[0] && (int32_t)(vs_banner_until-now)>0);
    if (epoch!=cq44_start || now-stamp>=2000u || shown!=previous || dropped!=cq19u_dropped) {
        epoch=cq44_start; stamp=now; previous=shown; dropped=cq19u_dropped;
        tt_dbg("[CQ19U] shown %d dropped %u y %d menu %d\n",shown,dropped,cq19u_y(),cq19u_menu());
    }
}
static void cq14d_post(const char *text, uint32_t ms, int big, uint32_t color, int priority)
{
    unsigned i, slot = cq14d_count;
    uint32_t now = coop_now();
    struct vs_notice *notice;
    if (cq19u_on()) { cq19u_push(text,ms,big,color,1); return; }
    if (getenv("TT_VS_OLDCQ14D") || getenv("TT_VS_NOMSGQUEUE") || !cq43_solo()) {
        vs_notice_post(text, ms, big, color, 1);
        return;
    }
    /* Lower-priority notices wait out the ordinary HUD queue. Captures
       enter it right away, as they did before CQ14D. */
    if (priority == CQ14D_CAPTURE && !getenv("TT_VS_OLDCQ14M")) {
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14M] t %u capture sent to HUD queue: %s\n", now, text);
        vs_notice_post(text, ms, big, color, 1);
        return;
    }
    for (i = 0; i < cq14d_count; ++i)
        if (!strcmp(cq14d_pending[i].notice.text, text)) return;
    if (slot == sizeof cq14d_pending / sizeof cq14d_pending[0]) {
        slot = 0;
        for (i = 1; i < cq14d_count; ++i)
            if (cq14d_pending[i].priority < cq14d_pending[slot].priority) slot = i;
        if (priority <= cq14d_pending[slot].priority) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14D] full t %u priority %d text %s\n", now, priority, text);
            return;
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14D] replaced t %u text %s\n", now, cq14d_pending[slot].notice.text);
    } else ++cq14d_count;
    cq14d_pending[slot].priority = priority;
    notice = &cq14d_pending[slot].notice;
    snprintf(notice->text, sizeof notice->text, "%s", text);
    notice->duration = ms;
    notice->big = big;
    notice->color = color;
    notice->posted = now;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14D] pending t %u priority %d text %s\n", now, priority, text);
}

static void cq14d_tick(uint32_t now)
{
    unsigned i, best = 0;
    struct vs_notice notice;
    if (cq19u_on()) { cq19u_dropped+=cq14d_count; cq14d_count=0; cq19u_select(now); return; }
    if (!cq14d_count || vs_state != 0 || cq29_winner) return;
    vs_notice_tick(now);
    if (vs_notice_live || vs_notice_count) return;
    for (i = 1; i < cq14d_count; ++i) {
        if (cq14d_pending[i].priority > cq14d_pending[best].priority ||
            (cq14d_pending[i].priority == cq14d_pending[best].priority &&
             (int32_t)(cq14d_pending[i].notice.posted - cq14d_pending[best].notice.posted) < 0)) best = i;
    }
    notice = cq14d_pending[best].notice;
    /* Give higher-priority notices from this second time to join the queue. */
    if (cq14d_pending[best].priority != CQ14D_CAPTURE && (int32_t)(now - notice.posted) < 1000) return;
    --cq14d_count;
    memmove(cq14d_pending + best, cq14d_pending + best + 1, (cq14d_count - best) * sizeof cq14d_pending[0]);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14D] show t %u waited %u text %s\n", now, now - notice.posted, notice.text);
    vs_notice_post(notice.text, notice.duration, notice.big, notice.color, 1);
}

static void cq29_frame(uint32_t now)
{
    int i, j, h = 0, v = 0, down, all;
    if (!cq29_ready || cq29_level != coop_level_n) { cq14d_count = 0; cq29_reset(now); }
    if (c7c0_on()) {   /* (C7C0) also census maps with capture phase disabled */
        if (c7c0_stage == 0 && now-c7c0_start >= 60000u) { c7c0_stage = 1; c7c0_dump(now, 60); }
        if (c7c0_stage == 1 && now-c7c0_start >= 150000u) { c7c0_stage = 2; c7c0_dump(now, 150); }
    }
    if (!cq29_enabled) return;
    if (vs_strip_on()) vs_strip_level(now,0); else c6v_tick(now);
    if (cq29_winner) {
        if (!cq44_simple() && vs_state != 2 && now - cq29_notice >= 1000u) {
            cq29_notice = now; vs_say_big(cq29_winner > 0 ? "VICTORIA" : "DERROTA", 2000u);
        }
        cq38_results(now);
        goto report;
    }
    if (cq_merit_enabled() && cq_merit >= 5 && !cq_promoted && cq29_up(coop_first_char, 0)
        && !cq19_hero() && (!cq_spawn_menu_on() || !cq_asc_on() || !getenv("TT_VS_OLDC34A"))   /* (C34A) also with the spawn menu */
        && (getenv("TT_VS_OLDA10AS") || !a10as_t || now - a10as_t >= 3000u)) {
        /* (A10AS) cq_asc_promote returns quietly when cq_swap_roles fails (twin missing or without its component), and
         * cq_promoted was already 1: the notice, full health, the hero's weight and ticket cost, but the soldier's body,
         * and no new try until death ("en Amon Hen no te sale Aragorn"). Now a failed swap leaves merit at 5 and is
         * tried again every 3 s; after 5 failures it is promoted as before, without the model. TT_VS_OLDA10AS=1: g8s */
        int asc = cq_asc_on(), a10as = !getenv("TT_VS_OLDA10AS"); uint32_t before = coop_first_char;
        if (!a10as) cq_promoted = 1;
        tt_dbg("[C34A] merit 5: promote now (spawn menu %d, ascend %d)\n", cq_spawn_menu_on(), asc);
        if (asc) cq_asc_promote(now);   /* (C7C3) */
        if (a10as && asc && coop_first_char == before && ++a10as_fail < 5) {
            a10as_t = now | 1u;
            tt_dbg("[A10AS] t %u the hero swap failed (try %d of 5, twin %08X): merit kept, again in 3 s\n", now, a10as_fail, coop_twin);
        } else {
            if (a10as) {
                if (asc && coop_first_char == before) tt_dbg("[A10AS] t %u the hero swap failed 5 times: promoted without the hero model\n", now);
                cq_promoted = 1; a10as_fail = 0; a10as_t = 0;
            }
            MEM32(coop_first_char + 0x2FCu) = MEM32(coop_first_char + 0x300u);
            vs_notice_post(tt_mode_text("PROMOTED TO HERO", "ASCENDIDO A HEROE"), 2200u, 1, 0xFF80D080u, 1);
        }
    }
    cq_asc_frame(now);   /* (C7C3) */
    if (cq19_menu) { vs_show(coop_first_char,0); coop_down[0]=vs_fell[0]=0; cq19_hold(now); }
    if (cq19_menu_on()) cq9p_frame(now);
    if (!cq19_classes() && cq_merit_enabled() && !cq_promoted && cq29_up(coop_first_char, 0)) {
        int32_t cap = (int32_t)MEM32(coop_first_char + 0x300u) / 2;
        int32_t hp = (int32_t)MEM32(coop_first_char + 0x2FCu);
        if (cap > 0 && hp > cap && hp < 50000) MEM32(coop_first_char + 0x2FCu) = (uint32_t)cap;
    }
    cq29_inside = -1;
    for (j = 0; j < cq45_npoints(); ++j) cq29_points[j].h = cq29_points[j].v = 0;
    /* Heroes have weight two. Down/fell marks debit a life even at hp=1.
     * Soldier deaths use cq_alive, not temporary knockdown states. */
    for (i = -2; i < coop_nchars; ++i) {
        uint32_t e = i == -2 ? coop_first_char : i == -1 ? coop_p2 : coop_chars[i];
        int side, alive, up, weight;
        if (i == -1 && cq44_simple()) continue;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u)) continue;
        if (i >= 0 && (e == coop_first_char || e == coop_p2)) continue;
        if (i==-2 && cq19_menu) continue;
        if (i < 0) {
            int slot = i + 2;
            side = cq44_simple() ? cq_player_villain() : slot;
            alive = cq_alive(e) && !coop_down[slot] && !vs_fell[slot];
            up = cq29_up(e, slot); weight = cq_merit_enabled() && !cq_promoted ? 1 : 2;
        } else {
            uint32_t type = MEM32(e + 0x114u);
            if (type != 2u && type != 23u && type != 3u) continue;
            side = type == 3u; alive = cq_alive(e);
            up = cq_soldier(e, !side) && cq29_up(e, -1) && !cqs_frozen(e, now); weight = cq_hole_companion(e) ? 2 : 1;   /* (C7I2) */
            if (up && side && cq7h_on() && cq43_solo() && !getenv("TT_VS_OLDREV3D") && vs_union_walk(MEMF(e + 0xF0u), MEMF(e + 0xF4u)) == 0) {   /* (REV3D) inside rock */
                static uint32_t l3w; if (now - l3w >= 5000u && getenv("TT_VS_CQLOG")) { l3w = now;
                    tt_dbg("[REV3D] villain %08X on a blocked spot %.1f %.1f %.1f: not counted at a point\n", e, MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u)); }
                up = 0; }
        }
        cq29_death(e, side, alive);
        if (!up) continue;
        for (j = 0; j < cq45_npoints(); ++j) if (cq29_in(e, j)) {
            if (side) cq29_points[j].v += weight; else cq29_points[j].h += weight;
            if (i == -2 && cq29_inside < 0) cq29_inside = j;
        }
    }
    if (cq29_inside >= 0 && cq29_points[cq29_inside].v > 0 && getenv("TT_VS_CQLOG")) {   /* (REV3D) who holds the point against him */
        static uint32_t l3d; if (now - l3d >= 3000u) { l3d = now;
            for (i = 0; i < coop_nchars; ++i) { uint32_t e = coop_chars[i]; float q[3];
                if (!cq_soldier(e, 0) || !cq29_in(e, cq29_inside)) continue;
                sv26_xyz26(e, q); q[2] += 0.5f;
                tt_dbg("[REV3D] point %c v %d: e %08X at %.1f %.1f %.1f state %u walk %d seen %d frozen %d\n", 'A' + cq29_inside,
                    cq29_points[cq29_inside].v, e, q[0], q[1], q[2], MEM32(e + 0x408u), vs_union_walk(q[0], q[1]), sv26_seen(q), cqs_frozen(e, now)); } } }
    if (cq44_simple() && getenv("TT_VS_CQLOG") && now - cq46_log >= 10000u) {
        float goal[3], here[3]; int mode = cq44_cpu_goal(goal), target = -1;
        cq46_log = now;
        cq48_observe(now);
        for (j = 0; j < cq45_npoints(); ++j) {
            int nh = 0, nv = 0; float dh = 1e9f, dv = 1e9f;
            for (i = -1; i < coop_nchars; ++i) {
                uint32_t e = i < 0 ? coop_first_char : coop_chars[i]; float p[3], d; int villain;
                if (e == coop_p2 || (i >= 0 && e == coop_first_char)) continue;
                if (i < 0 ? !cq29_up(e, 0) : (!cq_soldier(e, 0) && !cq_soldier(e, 1))) continue;
                villain = i < 0 ? cq_player_villain() : MEM32(e + 0x114u) == 3u;
                sv26_xyz26(e, p); d = sqrtf(cq29_d2(p, cq29_points[j].p));
                if (villain) { if (d < dv) dv = d; if (cq29_up(e, -1) && cq29_in(e, j)) ++nv; }
                else { if (d < dh) dh = d; if (cq29_up(e, i < 0 ? 0 : -1) && cq29_in(e, j)) ++nh; }
            }
            if (mode && cq29_d2(goal, cq29_points[j].p) < 0.01f) target = j;
            tt_dbg("[CQ46] point t %u id %d owner %d bar %d h %d v %d dh %.2f dv %.2f\n",
                now, j, cq29_points[j].owner, cq29_points[j].bar, nh, nv, dh < 1e9f ? dh : -1.0f, dv < 1e9f ? dv : -1.0f);
        }
        if (coop_va_ok(coop_first_char, 0x500u)) {
            int dead = !cq_alive(coop_first_char) || coop_down[0] || vs_fell[0];
            int knocked_down = !dead && !cq29_up(coop_first_char, 0);
            float nearest; uint32_t foe;
            sv26_xyz26(coop_first_char, here); foe = cq_nearest(coop_first_char, !cq_player_villain(), &nearest);
            tt_dbg("[CQ46] cpu t %u at %.2f %.2f %.2f target %d d %.2f inside %d state %s enabled %d\n",
                now, here[0], here[1], here[2], target, mode ? sqrtf(cq29_d2(here, goal)) : -1.0f,
                cq29_inside >= 0, dead ? "muerto" : knocked_down ? "derribado" : mode == 2 ? "captura" : foe && nearest <= 30.25f ? "combate" : "ruta", mode != 0);
        }
    }
    if (cq43_solo() && getenv("TT_VS_CQRESPAWNPILOT")) {
        static uint32_t tested;
        if (tested != cq44_start && now - cq44_start >= 30000u && cq29_up(coop_first_char, 0)) {
            extern void coop_p1_down_now(void);
            tested = cq44_start;
            MEM32(coop_first_char + 0x2FCu) = 1;
            coop_p1_down_now();
            tt_dbg("[CQ49] respawn_pilot forced_down t %u\n", now);
        }
    }
    down = coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char);
    if (cq19_menu) down=0;
    if (down && cq19_offer) { cq19_offer=0; tt_dbg("[CQHERO] decline merit kept %d on death\n",cq_merit); }
    if (down) {
        if (!cq29_was_down && cq_merit_enabled()) {
            int *tickets = &cq29_tickets[cq_player_villain()];
            if (cq_promoted) {
                int cost = *tickets >= 2 ? 2 : *tickets;
                *tickets -= cost;
                if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ49] hero_debit t %u side %d amount %d tickets h %d v %d\n",
                    now, cq_player_villain(), cost, cq29_tickets[0], cq29_tickets[1]);
            }
            if (!cq19_menu_on() || cq_promoted) cq_merit = 0;
            cq_promoted = cq_archer = cq_spawn_class = cq_spawn_confirmed = 0;
            cq_spawn_class=cq19_default_class();   /* (CQ3) back to the archer's body */
            if (cq19_hero()) {cq9p_epoch=cq44_start;cq9p_pick=-2;}
            a10as_t = 0; a10as_fail = 0;   /* (A10AS) */
            cq_spawn_buttons = ~0u;
            if (cq_asc_on() && cq_asc_hero && !cq_asc_pending) {   /* (C7C3) */
                cq_asc_pending = 1; cq_asc_log(now, "death", coop_twin, coop_first_char);
            }
        }
        cq29_was_down = 1;
    }
    else if (cq29_was_down && cq29_up(coop_first_char, 0)) {
        if (!cq44_simple() || getenv("TT_VS_CQNOPOSTSPAWN")) {
            cq29_was_down = 0;
            cq29_respawn();
        } else {
            /* Another engine path got P1 up. Still require a safe landing. */
            coop_down[0] = 1;
            coop_down_t[0] = now - 5000u;
        }
    }
    if (now - cq29_tick >= 1000u) {
        cq29_tick = now;
        if (getenv("TT_VS_CQLOG")) {
            int fighting = 0;
            for (i = 0; i < coop_nchars && !fighting; ++i) {
                uint32_t actor = coop_chars[i], brain, target;
                int side = cq_soldier(actor, 0) ? 0 : cq_soldier(actor, 1) ? 1 : -1;
                if (side < 0 || !MEM8(actor + 0x466u)) continue;
                brain = MEM32(actor + 0x494u);
                if (!coop_va_ok(brain, 0x240u)) continue;
                target = MEM32(brain + 0x98u);
                if (!cq_soldier(target, !side)) continue;
                for (j = 0; j < cq45_npoints(); ++j)
                    if (cq29_in(actor, j) && cq29_in(target, j)) { fighting = 1; break; }
            }
            tt_dbg("[CQ49] soldier_combat t %u active %d\n", now, fighting);
        }
        for (j = 0; j < cq45_npoints(); ++j) {
            int diff = cq29_points[j].h - cq29_points[j].v, bar = cq29_points[j].bar;
            if (diff > 3) diff = 3;
            if (diff < -3) diff = -3;
            if (diff) bar += 10 * diff;
            else if (!cq29_points[j].h && !cq29_points[j].v) {
                int target = 100 * cq29_points[j].owner;
                if (bar < target) { bar += 2; if (bar > target) bar = target; }
                if (bar > target) { bar -= 2; if (bar < target) bar = target; }
            }
            if (bar > 100) bar = 100;
            if (bar < -100) bar = -100;
            /* Zero keeps its previous owner; strict sign crossing flips it. */
            if (cq44_simple()) {
                int previous_owner = cq29_points[j].owner;
                if (cq29_points[j].h && cq29_points[j].v) {
                    int h = cq29_points[j].h, v = cq29_points[j].v;
                    bar = cq29_points[j].bar;
                    if (cq45_npoints() == 2 && !getenv("TT_VS_CQNOHOLEMAJORITY")) {
                        if (h > v) bar += 20;
                        if (v > h) bar -= 20;
                    }
                } else if (cq29_points[j].h) bar = cq29_points[j].bar + (cq45_npoints() == 2 && cq29_points[j].h >= 2 ? 40 : cq9s_rate(cq29_points[j].h));   /* (CQ9S) */
                else if (cq29_points[j].v) bar = cq29_points[j].bar - cq9s_rate(cq29_points[j].v);   /* (CQ9S) */
                else bar = cq29_points[j].bar;
                bar = cqpr_bar(j, bar);   /* (CQPROF) */
                bar = cq9i_bar(j, bar, now);   /* (CQ9I) a fortified point's capture at half speed */
                if (bar > 100) bar = 100;
                if (bar < -100) bar = -100;
                if (bar == 100) cq29_points[j].owner = 1;
                else if (bar == -100) cq29_points[j].owner = -1;
                else if ((bar <= 0 && cq29_points[j].owner > 0)
                    || (bar >= 0 && cq29_points[j].owner < 0)) cq29_points[j].owner = 0;
                if (previous_owner != cq29_points[j].owner && cq29_points[j].owner)
                    cq45_owned[j] = now;
                if (previous_owner != cq29_points[j].owner && cq29_points[j].owner) {
                    int new_owner = cq29_points[j].owner;
                    if (new_owner != cq_merit_last_owner[j] && cq29_inside == j && new_owner == (cq_player_villain() ? -1 : 1))
                        cq_earn_merit(2);
                    cq_merit_last_owner[j] = new_owner;
                }
                if (previous_owner != cq29_points[j].owner && cq6s_on()) cq6s_capture(j, previous_owner, cq29_points[j].owner);   /* (C6S) */
                if (previous_owner != cq29_points[j].owner && cq29_points[j].owner) cq9_capture(j, cq29_points[j].owner, now);   /* (CQ9A) */
                if (!vs_strip_on() && previous_owner != cq29_points[j].owner) {   /* (C6V) his side took it, or lost it */
                    int me6 = cq_player_villain(), ps6 = me6 ? -1 : 1;
                    if (cq29_points[j].owner == ps6) c6v_event(C6V_TAKE, me6); else if (previous_owner == ps6) c6v_event(C6V_LOST, me6);
                }
                if (!getenv("TT_VS_OLDCQ32") && cq29_inside != j) {   /* (CQ32) one of his side's points: only enemies on it */
                    int ps32 = cq_player_villain() ? -1 : 1;
                    int foe32 = ps32 > 0 ? cq29_points[j].v : cq29_points[j].h, own32 = ps32 > 0 ? cq29_points[j].h : cq29_points[j].v;
                    if (cq29_points[j].owner == ps32 && foe32 > 0 && own32 == 0 && (!cq32_t[j] || now - cq32_t[j] >= (cq13n_quiet() ? 45000u : 20000u))) {   /* (CQ13N: 45 s a point) */
                        char t32[48];
                        cq32_t[j] = now | 1u;
                        snprintf(t32, sizeof t32, tt_mode_text("%c UNDER ATTACK!", "%c BAJO ATAQUE!"), 'A' + j);
                        vs_notice_post(t32, 1800u, 0, 0xFF40A0FFu, 1);   /* (orange, ABGR) */
                        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ32] t %u point %c under attack (h %d v %d bar %d)\n", now, 'A' + j, cq29_points[j].h, cq29_points[j].v, bar);
                    }
                }
                if (previous_owner != cq29_points[j].owner && getenv("TT_VS_CQLOG"))
                    tt_dbg("[CQ44] capture t %u point %c from %d to %d personal %d bar %d h %d v %d\n",
                        now, 'A' + j, previous_owner, cq29_points[j].owner, cq29_inside == j, bar,
                        cq29_points[j].h, cq29_points[j].v);
            } else {
            if (bar > 0) cq29_points[j].owner = 1;
            if (bar < 0) cq29_points[j].owner = -1;
            }
            cq29_points[j].bar = bar;
        }
    }
    for (j = 0; j < cq45_npoints(); ++j) {
        if (cq29_points[j].owner > 0) ++h;
        if (cq29_points[j].owner < 0) ++v;
    }
    { int q4 = cq45_npoints() / 4; if (q4 < 1) q4 = 1; cqshare_low[0] = h <= q4 && v > h + 1; cqshare_low[1] = v <= q4 && h > v + 1; }   /* (CQSHARE) */
    if (cq44_simple()) {
        uint32_t bl_ms = cqbl_on() ? 10000u : 6000u;   /* (CQBLEED15) */
        cqpr_update(now);   /* (CQPROF) */
        if (cqpr_is(CQPR_BLEED)) bl_ms /= 2u;
        if (now - cq29_bleed >= bl_ms) {
            int hk = h + cq9j_extra(1), vk = v + cq9j_extra(-1);   /* (CQ9J) the key point counts two */
            int dh = vk > hk ? vk - hk : 0, dv = hk > vk ? hk - vk : 0;
            if (cqshare_on()) { int nk = cq45_npoints(), hf = nk / 2 + 1; if (dh > vk - hf) dh = vk > hf ? vk - hf : 0; if (dv > hk - hf) dv = hk > hf ? hk - hf : 0; }   /* (CQSHARE) */
            if (cqbl_on()) {   /* (CQBLEED15) (CQBLEED2, 2026-12-22) at most 2, was 3: the drain took 228 tickets where the fights took 70. TT_VS_OLDCQBLEED2=1: 3 */
                static int top = 0;
                if (!top) top = getenv("TT_VS_OLDCQBLEED2") ? 3 : 2;
                if (dh > top) dh = top;
                if (dv > top) dv = top;
            }
            if (cq9b_last_min(now)) { dh *= 2; dv *= 2; }   /* (CQ9B) the last minute bleeds double */
            uint32_t tick = cq29_bleed + bl_ms;
            cq29_bleed = !getenv("TT_VS_CQOLDBLEED") && now - tick < bl_ms ? tick : now;
            if (dh > cq29_tickets[0]) dh = cq29_tickets[0];
            if (dv > cq29_tickets[1]) dv = cq29_tickets[1];
            cq29_tickets[0] -= dh; cq29_tickets[1] -= dv;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ44] debit t %u h %d v %d points h %d v %d tickets h %d v %d scheduled %u\n",
                now, dh, dv, h, v, cq29_tickets[0], cq29_tickets[1], cq29_bleed);
        }
        if (cq9_frame(now, h, v)) goto report;   /* (CQ9A) domination won it */
        if (cq6s_on()) cq6s_low_check();   /* (C6S) */
        cq14d_tick(coop_now());
        if (!cq29_tickets[0] && !cq29_tickets[1]) cq29_end(2, "tickets", now);
        else if (!cq29_tickets[1]) cq29_end(1, "tickets", now);
        else if (!cq29_tickets[0]) cq29_end(-1, "tickets", now);
        else if (now - cq44_start >= cq_match_ms() && !cq9v_overtime(now, h, v)) {   /* (CQ9V) not while overtime runs */
            cq29_end(cqtw_winner(h, v), "time", now);   /* (CQTIMEWIN) */
        }
    } else {
    if (now - cq29_bleed >= 5000u) {
        uint32_t hero_ms = cq40_bleed_ms(), elapsed = now - cq40_hero_bleed;
        int debit = 0;
        cq29_bleed = now;
        if (elapsed >= hero_ms) {
            cq40_hero_bleed = now;
            if (h < v && cq29_tickets[0] > 0) { --cq29_tickets[0]; debit = 1; }
        }
        if (v < h && cq29_tickets[1] > 0) --cq29_tickets[1];
        if (getenv("TT_VS_CQLOG") && hero_ms != 5000u)
            tt_dbg("[CQ] b40 bleed t %u level %u hero_ms %u elapsed %u points h %d v %d debit_h %d tickets h %d v %d\n",
                now, MEM32(0x1BB2A4u), hero_ms, elapsed, h, v, debit,
                cq29_tickets[0], cq29_tickets[1]);
    }
    all = h == 3 ? 1 : v == 3 ? -1 : 0;
    if (!all || all != cq29_hold_side) { cq29_hold = now; cq29_hold_side = all; }
    /* Simultaneous exhaustion: heroes win the deterministic tie. */
    if (!cq29_tickets[1]) cq29_end(1, "tickets", now);
    else if (!cq29_tickets[0]) cq29_end(-1, "tickets", now);
    else if (all && now - cq29_hold >= cq38_hold_ms()) cq29_end(all, "points", now);   /* (B38: 60 s, was 30) */
    }
report:
    if (getenv("TT_VS_CQLOG") && now - cq33_census >= 30000u) {
        int allies = 0, villains = 0;
        cq33_census = now;
        for (i = 0; i < coop_nchars; ++i) {
            allies += cq_soldier(coop_chars[i], 1);
            villains += cq_soldier(coop_chars[i], 0);
        }
        tt_dbg("[CQ] census allies %d villains %d tickets h %d v %d\n",
            allies, villains, cq29_tickets[0], cq29_tickets[1]);
    }
    if (getenv("TT_VS_CQLOG") && now - cq29_log >= 5000u) {
        cq29_log = now;
        tt_dbg("[CQ] points A owner %d bar %d h %d v %d B owner %d bar %d h %d v %d C owner %d bar %d h %d v %d tickets h %d v %d inside P1 %c\n",
            cq29_points[0].owner, cq29_points[0].bar, cq29_points[0].h, cq29_points[0].v,
            cq29_points[1].owner, cq29_points[1].bar, cq29_points[1].h, cq29_points[1].v,
            cq29_points[2].owner, cq29_points[2].bar, cq29_points[2].h, cq29_points[2].v,
            cq29_tickets[0], cq29_tickets[1], cq29_inside < 0 ? '-' : 'A' + cq29_inside);
    }
}

static void cq_party_respawn(uint32_t now)
{
    int slot;
    static uint32_t probe_epoch;
    static uint32_t last_try[2];
    if (!tt_vs_cq_party() || !cq43_solo() || coop_depth || vs_cur_slot != 1) return;
    for (slot = 2; slot < 4; ++slot) {
        uint32_t actor = vs_twin_of(slot);
        float p[3];
        if (!coop_va_ok(actor, 0x500u) || !vs_slot_swap(slot)) continue;
        if (slot == 2 && getenv("TT_VS_CQPARTYRESPAWNPILOT") && probe_epoch != cq44_start && now - cq44_start >= 45000u) {
            probe_epoch = cq44_start;
            MEM32(actor + 0x2FCu) = 0;
            tt_dbg("[CQ50] companion forced_down t %u slot %d\n", now, slot);
        }
        if (!coop_down[1] && ((int32_t)MEM32(actor + 0x2FCu) <= 0 || vs_fell[slot])) {
            coop_down[1] = 1; coop_down_t[1] = now;
            MEM32(actor + 0x2FCu) = 1;
            last_try[slot - 2] = 0;
            tt_dbg("[CQ50] companion down t %u slot %d\n", now, slot);
        }
        if (coop_down[1] && now - coop_down_t[1] >= 5000u && now - last_try[slot - 2] >= 500u) {
            last_try[slot - 2] = now;
            if (cq_player_spawn(p)) {
                coop_respawn(1);
                vs_set_position(actor, p);
                memcpy(vs_safe[slot], p, sizeof p); vs_safe_ok[slot] = 1; vs_fell[slot] = 0;
                tt_dbg("[CQ50] companion respawn t %u slot %d at %.2f %.2f %.2f\n", now, slot, p[0], p[1], p[2]);
            }
        }
        vs_slot_swap(slot);
    }
}

/* Suppress ordinary Versus round scoring/automatic menu exit. Use the same
 * resurrection helper as sv_revive/sv_rise; phase 2 has two hero slots. */
static int cq29_round(uint32_t now)
{
    int w;
    if (!cq_on() || !cq29_ready || !cq29_enabled) return 0;
    if (cq29_winner) return vs_state != 2;   /* (B38) the results' wait and the menu: the Versus state machine's */
    cq_party_respawn(now);
    for (w = 0; w < 2; ++w) {
        uint32_t e = w ? coop_p2 : coop_first_char;
        if (w && cq44_simple()) continue;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u)) continue;
        if (!w && cq19_menu && !cq_spawn_confirmed) continue;
        if (vs_fell[w] && !coop_down[w]) { coop_down[w] = 1; coop_down_t[w] = now; }
        if (coop_down[w] && (int32_t)(now - coop_down_t[w]) < 0) {   /* (C7C3b) stamped later in this frame */
            static uint32_t ahead_t;
            if (ahead_t != coop_down_t[w]) {
                ahead_t = coop_down_t[w];
                tt_dbg("[CQ] down_stamp_ahead t %u slot %d stamp %u ahead %d\n", now, w, coop_down_t[w],
                    (int)(coop_down_t[w] - now));
            }
            continue;
        }
        if ((!w && cq19_menu && cq_spawn_confirmed) || (coop_down[w] && (now - coop_down_t[w] >= (!w && cq19_menu_on() ? 9000u : 5000u)
            || (!w && cq19_menu_on() && cq_spawn_confirmed && now - coop_down_t[w] >= 2000u)))) {
            if (!w && cq44_simple() && !getenv("TT_VS_CQNOPOSTSPAWN")) {
                static uint32_t last_try;
                float p[3];
                if (last_try && now - last_try < 500u) continue;
                last_try = now;
                if (!cq_player_spawn(p)) {
                    if (cq19_menu) { cq_spawn_confirmed=0; cq9p_pick=-2; continue; }
                    if (!cq7h_on() || now - coop_down_t[w] < 9000u) continue;
                    memcpy(p, cq29_bases[cq_player_villain()], sizeof p);
                    if (!sv26_ground26(p, 1.0f, 4.0f) && !cqx_lane_spot(cq29_bases[cq_player_villain()], p)) continue;
                }
                if (cq_asc_pending) {
                    if (cq_asc_demote(now,"respawn")) e=coop_first_char;
                    else if (cq19_menu_on()) continue;
                }
                if (cq19_classes() && cq_spawn_class!=2) {
                    if (!cq19_change(cq_spawn_class,p)) {
                        cq_spawn_confirmed=0;
                        if (!cq19_menu && now-coop_down_t[w]>=9000u) cq_spawn_class=cq19_default_class();
                        continue;
                    }
                    e=coop_first_char;
                }
                if (cq19_menu_on() && cq_spawn_class == 2 && cq_merit >= 5 && cq_asc_on()) {
                    cq_asc_promote(now);
                    if (cq_asc_hero) {
                        cq_promoted = 1;
                        cq_merit = 0;
                        e = coop_first_char;
                    }
                    else if (cq19_hero()) {   /* (CQ19H2) the swap failed: five tries, then out of the menu as the soldier he was */
                        static int fails; static uint32_t fails_m;
                        if (fails_m!=cq44_start) { fails_m=cq44_start; fails=0; }
                        if (!cq19_menu || getenv("TT_VS_OLDCQ19H2") || ++fails<5) { cq_spawn_confirmed=0; continue; }
                        fails=0; cq_spawn_class=cq19_default_class();
                        tt_dbg("[CQ19H2] hero swap failed 5 times: back as a soldier at the spawn chosen, merit %d kept\n",cq_merit);
                    }
                }
                vs_set_position(e, p);
                memcpy(vs_safe[0], p, sizeof p);
                vs_safe_ok[0] = 1;
                if (!cq19_menu) coop_respawn(w); else vs_show(e,1);
                if (cq19_menu_on()) {
                    cq_archer = cq_spawn_class == 1;
                    if (cq_archer) sv_ammo(0, cqb_class_on() ? 60 : 40);   /* (CQCLASS) */
                    tt_dbg("[CQRESPAWN] class %d merit %d tickets %d\n", cq_promoted ? 2 : cq_archer,
                        cq_merit, cq29_tickets[cq_player_villain()]);
                }
                if (cq19_hero()) {
                    int pk=cq9p_get(); char point[8]="BASE";
                    if (pk>=0) {point[0]=(char)('A'+pk); point[1]=0;}
                    tt_dbg("[CQHERO] spawn point %s class %d merit %d voluntary %d tickets %d %d\n",point,cq_spawn_class,cq_merit,cq19_menu,cq29_tickets[0],cq29_tickets[1]);
                    cq19_menu=0; cq_spawn_confirmed=0; cq9p_pick=-2;
                }
                vs_fell[w] = cq29_was_down = 0;
                cq_respawn_log("graph");
                continue;
            }
            coop_respawn(w); vs_fell[w] = 0;
            if (!w) cq29_was_down = 1;
        }
    }
    return 1;
}

/* Called from vs_results_hud's existing per-frame draw path, before its
 * results-only return. No split-screen code or Survival source is changed. */
static void cq_hud_text(uint32_t el, uint32_t tmpl, int x, int y, int w, int h,
                        uint32_t color, const char *text)
{
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)x;
    MEM32(el + 0xC) = (uint32_t)y;
    MEM32(el + 0x10) = (uint32_t)w;
    MEM32(el + 0x14) = (uint32_t)(h < 32 ? 32 : h);
    MEM32(el + 0x20) = color;
    coop_el_text(el, text);
    MEM8(el + 0x24) = 1;
    if (getenv("TT_VS_CQHUDLOG")) {
        static int logged;
        if (logged++ < 14) tt_dbg("[CQHUD49] text '%s' type %u font %u mode %u box %d,%d %dx%d color %08X first %04X\n",
            text, MEM32(el + 4), MEM32(el + 0x2C), MEM32(el + 0x28), x, y, w, h, color,
            MEM16(MEM32(el + 0x34) ? MEM32(el + 0x34) : el + 0x38));
    }
    coop_el_draw(el);
}
/* (REV4A) the Versus banner's text box (HUD units, set where it is drawn, w 0: none) and the labels under it not drawn */
static int rev4a_box[4];
/* (CQLAYOUT2, 2026-12-20) the capture panel (bar 371-416, "CAPTURING A" at 375) was drawn this frame: BANLOW's low notice
 * (y 400, twotowers_manual.c) would sit on it; cqlay_notice_y() gives the y under it (424) while it shows, else 0 (BANLOW's own) */
static uint32_t cqlay_cap_t;
static int cqlay_notice_y(void)
{
    if (cq19u_on()) { cq19u_select(coop_now()); return cq19u_y(); }
    if (getenv("TT_VS_OLDCQLAYOUT") || !cq_on() || !cqlay_cap_t || coop_now() - cqlay_cap_t > 300u) return 0;
    return 424;
}
static int rev4a_cq_low(void) { extern const char *tt_vs_banner(void); return !getenv("TT_VS_OLDREV4A") && cq_on() && tt_vs_banner() != NULL; }
static int rev4a_hide(int x, int y, int w, int h)
{
    extern const char *tt_vs_banner(void);
    if (getenv("TT_VS_OLDREV4A") || !cq_on() || rev4a_box[2] <= 0 || !tt_vs_banner()) return 0;
    if (h < 24) h = 24;
    return x < rev4a_box[0] + rev4a_box[2] && x + w > rev4a_box[0] && y < rev4a_box[1] + rev4a_box[3] && y + h > rev4a_box[1];
}
/* (CQHL) the simple Conquest HUD's labels drawn in one frame do not land on each other: a label that would
 * cover the score box, a fixed banner (PENDON, MENSAJERO, BUSCADO, the objective's countdown: last frame's) or a
 * label already drawn this frame moves down below it; no room left above the bottom, it is not drawn */
#define CQHL_MAX 40
static int cqhl_on, cqhl_n, cqhl_fn, cqhl_fixing;
static short cqhl_r[CQHL_MAX][4], cqhl_f[12][4];
static int rev4l_bw(int points);
static int cqhl_enabled(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQHL"); return v; }
static void cqhl_glyphs(int x, int y, int w, int h, const char *text, short r[4])
{
    int tw = (int)strlen(text) * 10 + 6, th = h < 18 ? h : 18;
    if (tw > w) tw = w;
    r[0] = (short)(x + (w - tw) / 2); r[1] = (short)(y + (h - th) / 2); r[2] = (short)tw; r[3] = (short)th;
}
static void cqhl_add(const short r[4]) { if (cqhl_n < CQHL_MAX) { memcpy(cqhl_r[cqhl_n], r, sizeof cqhl_r[0]); ++cqhl_n; } }
static int cqhl_place(int *x, int *y, int w, int h, const char *text)
{
    short g[4];
    int tries, i, hit;
    for (tries = 0; tries < 10; ++tries) {
        if (*y + h > 300 && w <= 200 && !getenv("TT_VS_OLDFIN8")) { if (*x < 160) *x = 160; else if (*x + w > 480) *x = 480 - w; }   /* (FIN8) the corners' gauges, also when moved down */
        cqhl_glyphs(*x, *y, w, h, text, g);
        for (hit = -1, i = 0; i < cqhl_n; ++i)
            if (g[0] < cqhl_r[i][0] + cqhl_r[i][2] && g[0] + g[2] > cqhl_r[i][0]
                && g[1] < cqhl_r[i][1] + cqhl_r[i][3] && g[1] + g[3] > cqhl_r[i][1]) { hit = i; break; }
        if (hit < 0) { cqhl_add(g); return 1; }
        *y += cqhl_r[hit][1] + cqhl_r[hit][3] + (getenv("TT_VS_OLDCQLAYOUT") ? 2 : 10) - g[1];   /* (CQLAYOUT) 10 apart, not glued: a playtest */
        if (*y + h > 470) return 0;
    }
    return 0;
}
/* (CQHUD3, jefes25) the score as one framed strip, top right where the box was (the native health bar is top left):
 * the two sides' names over their tickets, the clock always between them (red, blinking, the last minute), the
 * bleeding side's -N beside its tickets, and the flags as boxes filled with their owner's colour, the one P1 stands in
 * outlined yellow, a two-colour bar under one being taken. The playtest: "la interfaz que sea mas bonita y comoda de
 * ver y leer... los puntos" (letters coloured over a 2 px line before). TT_VS_OLDCQHUD3=1: the old box. Log [CQHUD3] */
static int cqhud3_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDCQHUD3") == NULL; tt_dbg("[CQHUD3] Conquest score strip: %s\n", v ? "framed strip, flag boxes" : "TT_VS_OLDCQHUD3=1, the old box"); } return v; }
static void cqhl_begin(int points)
{
    short hdr[4];
    int i;
    cqhl_on = cqhl_enabled(); cqhl_n = 0; cqhl_fixing = 0;
    if (!cqhl_on) return;
    hdr[0] = 282; hdr[1] = 10; hdr[2] = (short)rev4l_bw(points); hdr[3] = (short)(cq6s_on() ? 100 : 72);   /* the score box */
    if (cqhud3_on()) { hdr[0] = 282; hdr[1] = 2; hdr[2] = 352; hdr[3] = 100; }   /* (CQHUD3) the strip */
    cqhl_add(hdr);
    if (cq19u_on()) {
        short cap[4]={0,350,640,91}, fixed[4]={0,194,640,36}, menu[4]={48,226,544,110};
        cqhl_add(cap);
        if (cq19u_menu()) cqhl_add(menu);
        else cqhl_add(fixed);
        if (vs_text[0] && (int32_t)(vs_banner_until-coop_now())>0) {
            short notice[4]={48,(short)(cq19u_y()-12),544,54};
            cqhl_add(notice);
        }
    }
    for (i = 0; i < cqhl_fn; ++i) cqhl_add(cqhl_f[i]);
    cqhl_fn = 0;
}
static void cq_hud_wtext(uint32_t el, uint32_t tmpl, int x, int y, int w, int h, uint32_t color, const char *text)
{
    if (rev4a_hide(x, y, w, h)) return;
    if (w <= 200 && !getenv("TT_VS_OLDFIN8")) {   /* (FIN8) on screen, and off the bottom corners' gauges */
        if (x < 4) x = 4; if (x + w > 636) x = 636 - w;
        if (y + h > 300) { if (x < 160) x = 160; else if (x + w > 480) x = 480 - w; }
    }
    if (cqhl_on && cqhl_fixing) {   /* (CQHL) a fixed banner: drawn where it is, the others keep off it */
        if (cqhl_fn < 12) { cqhl_glyphs(x, y, w, h, text, cqhl_f[cqhl_fn]); ++cqhl_fn; }
    } else if (cqhl_on) {
        int y0 = y;
        if (!cqhl_place(&x, &y, w, h, text)) {
            static int logged;
            if (logged++ < 8) tt_dbg("[CQHL] no room for '%s' (from %d,%d): not drawn\n", text, x, y0);
            return;
        }
        if (y != y0) { static int logged; if (logged++ < 8) tt_dbg("[CQHL] '%s' moved down %d to %d,%d: it covered another label\n", text, y - y0, x, y); }
    }
    if (cq19u_on() && (rev4a_hide(x,y,w,h<32?32:h) || (y<441 && y+32>350))) return;
    cq_hud_text(el, tmpl, x, y, w, h, color, text);
}

static void cq_hud_bar(uint32_t el, int x, int y, int w, int h, uint32_t color)
{
    const uint32_t tmpl = 0x4A0398u + 7u * 0xDCu; /* Native solid rectangle used by the results panel. */
    if (w <= 0 || !coop_va_ok(tmpl, 0xDCu)) return;
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)x;
    MEM32(el + 0xC) = (uint32_t)y;
    MEM32(el + 0x10) = (uint32_t)w;
    MEM32(el + 0x14) = (uint32_t)h;
    MEM32(el + 0x20) = color;
    MEM8(el + 0x24) = 1;
    coop_el_draw(el);
}

static int rev4l_bw(int points)   /* (REV4L) the score box's width: room for both names */
{
    int w = points > 3 ? 300 : 210;
    if (w < 300 && cq6s_on() && !getenv("TT_VS_OLDREV4L") && (strlen(cq_fac(0)) > 8 || strlen(cq_fac(1)) > 8)) w = 300;
    return w;
}
static void cqhud3_strip(uint32_t tmpl, int points)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el, logt;
    const uint32_t heroes = 0xFFFFB050u, villains = 0xFF6060FFu;
    unsigned age = coop_now() - cq44_start, limit = cq_match_ms();
    unsigned left = age < limit ? (limit - age + 999u) / 1000u : 0u;
    int x0 = 286, w0 = 346, y0 = 6, h0 = 92, n = 0, i, bw = 30, gap = 8, tot, bx, h28 = 0, v28 = 0;
    char t[48];
    if (!el) el = xbox_ContiguousAlloc(60u * 0xDCu, 16u);
    if (!el) return;
    if (points > CQ_MAXPTS) points = CQ_MAXPTS;
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 - 2, y0 - 2, w0 + 4, h0 + 4, 0xE0406080u);   /* bronze frame (ABGR) */
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0, y0, w0, h0, 0xE00C0A08u);
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0, y0, w0 / 2, 56, 0x38FFB050u);   /* each side's half faintly its colour */
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 + w0 / 2, y0, w0 - w0 / 2, 56, 0x386060FFu);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 4, y0 - 2, w0 / 2 - 8, 32, heroes, cq_fac(0));
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 / 2 + 4, y0 - 2, w0 / 2 - 8, 32, villains, cq_fac(1));
    snprintf(t, sizeof t, "%d", cq29_tickets[0]);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 8, y0 + 24, 80, 32, heroes, t);
    snprintf(t, sizeof t, "%d", cq29_tickets[1]);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 - 88, y0 + 24, 80, 32, villains, t);
    snprintf(t, sizeof t, "%u:%02u", left / 60u, left % 60u);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 / 2 - 36, y0 + 24, 72, 32,
        left <= 60u && ((coop_now() / 500u) & 1u) ? 0xFF4848FFu : 0xFFE8E8E8u, t);
    for (i = 0; i < points; ++i) { if (cq29_points[i].owner > 0) ++h28; if (cq29_points[i].owner < 0) ++v28; }
    h28 += cq9j_extra(1); v28 += cq9j_extra(-1);   /* (CQ9J) */
    if (!getenv("TT_VS_OLDCQ28") && h28 != v28 && cq29_tickets[h28 < v28 ? 0 : 1] > 0 && ((coop_now() / 400u) & 1u)) {   /* (CQ28) who bleeds */
        snprintf(t, sizeof t, "-%d", h28 < v28 ? v28 - h28 : h28 - v28);
        if (h28 < v28) cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 84, y0 + 24, 50, 32, heroes, t);
        else cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 - 134, y0 + 24, 50, 32, villains, t);
    }
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 + 8, y0 + 57, w0 - 16, 1, 0xA0406080u);
    tot = points * bw + (points - 1) * gap; bx = x0 + w0 / 2 - tot / 2;
    for (i = 0; i < points; ++i) {
        int x = bx + i * (bw + gap), y = y0 + 62, owner = cq29_points[i].owner, bar = cq29_points[i].bar;
        uint32_t col = owner > 0 ? heroes : owner < 0 ? villains : 0xFF707070u;
        char l[2] = { (char)('A' + i), 0 };
        if (i == cq29_inside) cq_hud_bar(el + 0xDCu * (uint32_t)n++, x - 2, y - 2, bw + 4, 28, 0xFF40E0FFu);   /* P1 is in it: yellow */
        cq_hud_bar(el + 0xDCu * (uint32_t)n++, x, y, bw, 24, (col & 0x00FFFFFFu) | 0xD8000000u);
        cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x - 6, y - 5, bw + 12, 32,
            cq29_points[i].h && cq29_points[i].v && ((coop_now() / 300u) & 1u) ? 0xFF40E0FFu : 0xFFFFFFFFu, l);   /* (contested: blinking) */
        if (bar > -100 && bar < 100 && (bar != 0 || cq29_points[i].h || cq29_points[i].v)) {   /* being taken: the heroes' share */
            int hw = (100 + bar) * bw / 200;
            cq_hud_bar(el + 0xDCu * (uint32_t)n++, x, y + 25, bw, 3, villains);
            if (hw > 0) cq_hud_bar(el + 0xDCu * (uint32_t)n++, x, y + 25, hw, 3, heroes);
        }
    }
    if (!logt || coop_now() - logt >= 30000u) { logt = coop_now() | 1u; tt_dbg("[CQHUD3] strip: tickets %d-%d left %u s points %d inside %d elements %d\n",
        cq29_tickets[0], cq29_tickets[1], left, points, cq29_inside, n); }
}
static void cq_hud_live(uint32_t elements, uint32_t tmpl)
{
    const uint32_t heroes = 0xFFFFB050u, villains = 0xFF6060FFu, neutral = 0xFFE8E8E8u;
    unsigned age = coop_now() - cq44_start, limit = cq_match_ms();
    unsigned left = age < limit ? (limit - age + 999u) / 1000u : 0u;
    int i, points = cq45_npoints(), own_side = cq_player_villain() ? -1 : 1;
    char text[40];
    if (cqhud3_on()) cqhud3_strip(tmpl, points); else {   /* (CQHUD3) */
    cq_hud_bar(elements + 6u * 0xDCu, 282, 10, rev4l_bw(points), cq6s_on() ? 100 : 72, 0xD0080A10u);   /* (C6S: room for the names) */   /* (C7H3) five letters: a wider box */
    snprintf(text, sizeof text, "%d", cq29_tickets[0]);
    cq_hud_text(elements, tmpl, 290, 15, 75, 32, heroes, text);
    snprintf(text, sizeof text, "%d", cq29_tickets[1]);
    cq_hud_text(elements + 2u * 0xDCu, tmpl, 410, 15, 75, 32, villains, text);
    if (!getenv("TT_VS_OLDCQ28") && ((coop_now() / 400u) & 1u)) {   /* (CQ28) who is bleeding tickets, blinking */
        extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
        static uint32_t bleed_el;
        int h28 = 0, v28 = 0, k28;
        for (k28 = 0; k28 < points; ++k28) {
            if (cq29_points[k28].owner > 0) ++h28;
            if (cq29_points[k28].owner < 0) ++v28;
        }
        h28 += cq9j_extra(1); v28 += cq9j_extra(-1);   /* (CQ9J) */
        if (!bleed_el) bleed_el = xbox_ContiguousAlloc(0xDCu, 16u);
        if (bleed_el && h28 != v28 && cq29_tickets[h28 < v28 ? 0 : 1] > 0) {
            snprintf(text, sizeof text, "-%d", h28 < v28 ? v28 - h28 : h28 - v28);
            if (h28 < v28) cq_hud_text(bleed_el, tmpl, 226, 15, 54, 32, heroes, text);
            else cq_hud_text(bleed_el, tmpl, 288 + rev4l_bw(points), 15, 54, 32, villains, text);
        }
    }
    if (cq6s_on()) {   /* (C6S) the factions under the tickets */
        if (!getenv("TT_VS_OLDREV4L")) {   /* (REV4L) half the box each: FELLOWSHIP did not fit 105 and was not drawn */
            int hw = rev4l_bw(points) / 2;
            cq_hud_wtext(elements + 17u * 0xDCu, tmpl, 282, 80, hw, 32, heroes, cq_fac(0));
            cq_hud_wtext(elements + 18u * 0xDCu, tmpl, 282 + hw, 80, hw, 32, villains, cq_fac(1));
        } else {
        cq_hud_wtext(elements + 17u * 0xDCu, tmpl, 282, 80, 105, 32, heroes, cq_fac(0));
        cq_hud_wtext(elements + 18u * 0xDCu, tmpl, 387, 80, 105, 32, villains, cq_fac(1)); }
    }
    if (left <= 60u) {
        snprintf(text, sizeof text, "%u:%02u", left / 60u, left % 60u);
        cq_hud_text(elements + 0xDCu, tmpl, 360, 15, 60, 32, neutral, text);
    }
    for (i = 0; i < points; ++i) {
        int x = points==7?288+41*i:(points > 3 ? 300 : 388 - points * 28) + 56 * i, owner = cq29_points[i].owner;   /* (C7H3) A was under the health bar */
        uint32_t color = owner > 0 ? heroes : owner < 0 ? villains : 0xFF909090u;
        snprintf(text, sizeof text, "%c", 'A' + i);
        cq_hud_bar(elements + (i < 3 ? 7u + (uint32_t)i : (19u + CQ_MAXPTS - 3u) + (uint32_t)(i - 3)) * 0xDCu, x + 9, 74, 26, i == cq29_inside ? 4 : 2, color);
        cq_hud_text(elements + (i < 3 ? 3u + (uint32_t)i : 19u + (uint32_t)(i - 3)) * 0xDCu, tmpl, x, 44, 44, 32, color, text);   /* (C7H) */
    }
    }   /* (CQHUD3) */
    if (cq_merit_enabled() && cq_merit > 0 && !cq_promoted) {
        uint32_t color = own_side > 0 ? heroes : villains;
        cq_hud_text(elements + 14u * 0xDCu, tmpl, 50, 83, 103, 32, neutral,
            tt_mode_text("HERO RANK", "ASCENSO"));
        cq_hud_bar(elements + 15u * 0xDCu, 160, 98, 66, 4, 0x805C5C5Cu);
        cq_hud_bar(elements + 16u * 0xDCu, 160, 98, cq_merit * 66 / 5, 4, color);
    }
    i = cq29_inside;
    if (i >= 0 && i < points) {
        int contested = cq29_points[i].h && cq29_points[i].v;
        int progress = (100 + own_side * cq29_points[i].bar) / 2;
        if (contested || progress < 100) {
            int own = cq29_points[i].owner == own_side;
            cqlay_cap_t = coop_now() | 1u;   /* (CQLAYOUT2) */
            const char *label = contested ? tt_mode_text("CONTESTED", "EN DISPUTA")
                : own ? tt_mode_text("DEFENDING", "DEFENDIENDO") : tt_mode_text("CAPTURING", "CAPTURANDO");
            int u9s = snprintf(text, sizeof text, "%s %c", label, 'A' + i), n9s = own_side > 0 ? cq29_points[i].h : cq29_points[i].v;
            if (!contested && !own && cq9s_rate(n9s) > 20 && u9s > 0 && u9s < (int)sizeof text - 4)   /* (CQ9S) the men on it */
                snprintf(text + u9s, sizeof text - (size_t)u9s, " x%d", n9s >= 3 ? 3 : n9s);
            cq_hud_bar(elements + 10u * 0xDCu, 200, 371, 240, 45, 0xC0101010u);
            cq_hud_bar(elements + 11u * 0xDCu, 220, 408, 200, 3, 0x805C5C5Cu);
            cq_hud_bar(elements + 12u * 0xDCu, 220, 408, progress * 200 / 100, 3,
                contested ? neutral : own_side > 0 ? heroes : villains);
            cq_hud_text(elements + 13u * 0xDCu, tmpl, 200, 375, 240, 32, neutral, text);
        }
    }
}

/* (C7F) the points' flags in the world: a pole, a cloth in the owner's colour with the letter, the capture's progress */
static int coop_project(float wx, float wy, float wz, float *fx, float *fy);
static void cq7f_flags(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t els;
    const uint32_t heroes = 0xFFFFB050u, villains = 0xFF6060FFu, nobody = 0xFF909090u;
    float pm[5], kk, pole = getenv("TT_VS_CQFLAGH") ? (float)atof(getenv("TT_VS_CQFLAGH")) : 7.0f;
    int i, points = cq45_npoints();
    if (getenv("TT_VS_CQNOFLAGS") || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!els) els = xbox_ContiguousAlloc((uint32_t)CQ_MAXPTS * 5u * 0xDCu, 16u);
    if (!els) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (i = 0; i < points && i < CQ_MAXPTS; ++i) {
        const float *p = cq29_points[i].p; float bx, by, tx, ty; char t[2] = { (char)('A' + i), 0 };
        int owner = cq29_points[i].owner, bar = cq29_points[i].bar, ph, pw, fw, fh, x, y;
        uint32_t color = owner > 0 ? heroes : owner < 0 ? villains : nobody, el = els + (uint32_t)i * 5u * 0xDCu;
        if (!coop_project(p[0], p[1], p[2], &bx, &by) || !coop_project(p[0], p[1], p[2] + pole, &tx, &ty)) continue;
        bx = 320.0f + (bx - 320.0f) * kk; by = 240.0f + (by - 240.0f) / 0.93f;   /* (the HUD's own placing, as coop_tags) */
        tx = 320.0f + (tx - 320.0f) * kk; ty = 240.0f + (ty - 240.0f) / 0.93f;
        ph = (int)(by - ty);
        if (ph < 10) ph = 10;
        if (ph > 420 || tx < 4.0f || tx > 600.0f || ty < 100.0f || ty > 470.0f) continue;   /* (on top of the camera, off the frame, or up among the HUD's swords and letters) */
        pw = ph / 45 < 2 ? 2 : ph / 45;
        fw = ph * 3 / 5; if (fw < 34) fw = 34; if (fw > 96) fw = 96;
        fh = fw * 2 / 3;
        x = (int)tx; y = (int)ty;
        if (!getenv("TT_VS_OLDREV4H") && rev4a_hide(x - pw / 2, y, pw + fw, fh + 6)) continue;   /* (REV4H) not over the notice */
        cq_hud_bar(el, x - pw / 2, y, pw, ph, 0xE0C8C8C8u);
        cq_hud_bar(el + 0xDCu, x + pw / 2, y, fw, fh, (color & 0x00FFFFFFu) | 0xE0000000u);
        if (bar > -100 && bar < 100) {   /* (being taken: the heroes' share of the bar) */
            int hw = (100 + bar) * fw / 200;
            cq_hud_bar(el + 2u * 0xDCu, x + pw / 2, y + fh, fw, fh / 6 < 3 ? 3 : fh / 6, (villains & 0x00FFFFFFu) | 0xE0000000u);
            if (hw > 0) cq_hud_bar(el + 3u * 0xDCu, x + pw / 2, y + fh, hw, fh / 6 < 3 ? 3 : fh / 6, (heroes & 0x00FFFFFFu) | 0xE0000000u);
        }
        cq_hud_text(el + 4u * 0xDCu, tmpl, x + pw / 2, y + fh / 2 - 17, fw, 32, 0xFFFFFFFFu, t);
    }
}

/* (CQ9Q) the points out of sight: letter and distance at the screen's edge, the way they lie */
static float cq9q_ux[CQ_MAXPTS], cq9q_uy[CQ_MAXPTS]; static int cq9q_nu; static uint32_t cq9q_when;   /* (U203H) where they went, for the other edge labels */
static void cq9q_avoid(float x, float *y, float half)   /* (U203H) a label not over a point's letter at the edge ("FOES 60" on "B 71") */
{
    int k, moved, guard = 0; float step = *y > 240.0f ? -30.0f : 30.0f;   /* (FIN8) one way */
    if (getenv("TT_VS_OLDU203H") || !cq9q_when || coop_now() - cq9q_when >= 200u) return;
    do {
        moved = 0;
        for (k = 0; k < cq9q_nu; ++k) if (fabsf(x - cq9q_ux[k]) < 40.0f + half && fabsf(*y - (cq9q_uy[k] - 4.0f)) < 28.0f) { *y += getenv("TT_VS_OLDFIN8") ? (*y > 295.0f ? -30.0f : 30.0f) : step; moved = 1; break; }
    } while (moved && ++guard < 6);
}
static void cq9q_edge(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t els;
    const uint32_t heroes = 0xFFFFB050u, villains = 0xFF6060FFu, nobody = 0xFF909090u;
    uint32_t cm = MEM32(0x43B164u), p1 = coop_first_char, now = coop_now(), stamp = now | 1u;
    static uint32_t cq14k_logged;
    float pm[5], kk, fx, fy, fn, ux[CQ_MAXPTS], uy[CQ_MAXPTS]; int i, k, nu = 0, points = cq45_npoints();
    cq9q_nu = 0;
    if (getenv("TT_VS_OLDCQ9Q") || !cq43_solo() || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || cm < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if (!els) els = xbox_ContiguousAlloc((uint32_t)CQ_MAXPTS * 0xDCu, 16u);
    if (!els) return;
    if (now && stamp != now && !getenv("TT_VS_OLDCQ14K")) {
        stamp = now;
        if (cq14k_logged != cq44_start && getenv("TT_VS_CQLOG")) {
            cq14k_logged = cq44_start;
            tt_dbg("[CQ14K] t %u edge label stamp available this frame\n", now);
        }
    }
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54); fn = sqrtf(fx * fx + fy * fy);
    if (!(fn > 1e-3f)) return;
    fx /= fn; fy /= fn;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (i = 0; i < points && i < CQ_MAXPTS; ++i) {
        const float *p = cq29_points[i].p; float sx, sy, vx, vy, d, a, r, n, hx, hy, hy0; char t[12]; int moved, guard = 0;
        int owner = cq29_points[i].owner; uint32_t col = owner > 0 ? heroes : owner < 0 ? villains : nobody;
        vx = p[0] - MEMF(p1 + 0xF0); vy = p[1] - MEMF(p1 + 0xF4); d = sqrtf(vx * vx + vy * vy);
        if (i == cq29_inside || !(d >= cq29_radius + 4.0f)) continue;
        if (coop_project(p[0], p[1], p[2] + 3.0f, &sx, &sy)) {
            sx = 320.0f + (sx - 320.0f) * kk; sy = 240.0f + (sy - 240.0f) / 0.93f;
            if (sx >= 40.0f && sx <= 600.0f && sy >= 60.0f && sy <= 460.0f) continue;   /* (in sight: its flag says it) */
        }
        a = vx * fx + vy * fy; r = vx * fy - vy * fx; n = sqrtf(a * a + r * r);
        if (!(n > 1e-3f)) continue;
        a /= n; r /= n;
        hx = 320.0f + r * 260.0f; hy = 295.0f - a * 145.0f;   /* (ahead 150: under the objective's line; behind 440: under the capture's bar) */
        if (!getenv("TT_VS_OLDCQLAYOUT")) {   /* (CQLAYOUT, 2026-12-20) on the screen's edge, not on an oval round P1: a playtest, "the
                                               * gameplay labels further away"; the oval put the ones half behind at (200, 396), at his feet.
                                               * The box's edge: x 50-590, y 150 (under the objective) to 450; at the sides kept at y 280,
                                               * over the arrows' gauge (left) and the test lines (right), where FIN8 does not pull them in */
            float m = fabsf(r) > fabsf(a) ? fabsf(r) : fabsf(a);
            hx = 320.0f + r / m * 270.0f; hy = 300.0f - a / m * 150.0f;
            if (hy > 280.0f && (hx < 200.0f || hx > 440.0f)) hy = 280.0f;
        }
        if (hx < 220.0f && hy > 300.0f && !getenv("TT_VS_OLDREV4L")) hy = 300.0f;   /* (REV4L) not under the arrows' counter, bottom left */
        if (hy > 284.0f && !getenv("TT_VS_OLDFIN8")) { if (hx < 200.0f) hx = 200.0f; if (hx > 440.0f) hx = 440.0f; }   /* (FIN8) off the corner gauges before the stacking, not after it */
        hy0 = hy;
        do {
            moved = 0;
            for (k = 0; k < nu; ++k) if (fabsf(hx - ux[k]) < 64.0f && fabsf(hy - uy[k]) < 28.0f) { hy += getenv("TT_VS_OLDFIN8") ? (hy > 295.0f ? -30.0f : 30.0f) : hy0 > 240.0f ? -30.0f : 30.0f; moved = 1; break; }
        } while (moved && ++guard < 6);
        ux[nu] = hx; uy[nu] = hy; ++nu;
        cq9q_ux[nu - 1] = hx; cq9q_uy[nu - 1] = hy; cq9q_nu = nu; cq9q_when = stamp;
        if (cq29_points[i].h && cq29_points[i].v && ((now / 300u) & 1u)) col = 0xFFFFFFFFu;   /* (contested: blinking) */
        snprintf(t, sizeof t, "%c %d", 'A' + i, (int)d);
        cq_hud_wtext(els + (uint32_t)i * 0xDCu, tmpl, (int)hx - 40, (int)hy - 16, 80, 32, col, t);
    }
}
static void cq29_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t elements;
    uint32_t el;
    char text[128];
    int row, p = cq29_inside;
    const char *status;
    if (!cq_on() || !cq29_ready || cq29_level != coop_level_n || !cq29_enabled || tmpl < 0x10000u) return;
    if (cq44_simple() && (!coop_va_ok(tmpl, 0xDCu) || vs_state != 0 || cq29_winner)) return;
    if (!elements) elements = xbox_ContiguousAlloc((19u+2u*(CQ_MAXPTS-3u)) * 0xDCu, 16u);   /* (C7H: 19-22 D and E) */   /* (C6S: 17 and 18 the factions) */
    if (!elements) return;
    if (cq44_simple() && !getenv("TT_VS_CQOLDHUD")) {
        cq19_marked=0;
        if (cq19u_on()) { cq19u_line.rank=0; cq19u_select(coop_now()); }
        cqhl_begin(cq45_npoints());   /* (CQHL) labels off each other from here */
        cq7f_flags(tmpl);   /* (C7F) under the HUD */
        cq9q_edge(tmpl);   /* (CQ9Q) the points out of sight */
        if (!getenv("TT_VS_OLDSVMARK2")) cqb_draw(tmpl);
        cq9b_draw(tmpl);
        cq13h_draw(tmpl);
        if (getenv("TT_VS_OLDSVMARK2")) cqb_draw(tmpl);
        cq9d_hud(tmpl);   /* (CQ9D) the objective's countdown */
        cq9h_draw(tmpl);   /* (CQ9H) its mark over the point */
        cq9i_draw(tmpl);   /* (CQ9I) the fortified points */
        cq9j_draw(tmpl);   /* (CQ9J) the key point */
        cq9l_draw(tmpl);   /* (CQ9L) the supply crate */
        cq9e_draw(tmpl);   /* (CQ9E) the nemesis' mark */
        cq9t_draw(tmpl);   /* (CQ9T) the rally banner */
        cq9u_draw(tmpl);   /* (CQ9U) the attack order */
        cq9w_draw(tmpl);   /* (CQ9W) the forge */
        cq9x_draw(tmpl);   /* (CQ9X) wanted */
        cq9y_draw(tmpl);   /* (CQ9Y) the tokens */
        cq10a_draw(tmpl);   /* (CQ10A) the marked foes */
        cq10b_draw(tmpl);   /* (CQ10B) the escort */
        cq10d_draw(tmpl);   /* (CQ10D) the foe's pennant */
        cq10e_draw(tmpl);   /* (CQ10E) the messenger */
        cq10l_draw(tmpl);   /* (CQ10L) the horn blower */
        cq10n_draw(tmpl);   /* (CQ10N) the wounded ally */
        cq10o_draw(tmpl);   /* (CQ10O) the enemy healer */
        cq10p_draw(tmpl);   /* (CQ10P) the enemy veteran */
        cq10f_draw(tmpl);   /* (CQ10F) the catapults */
        cq10i_draw(tmpl);   /* (CQ10I) to the fight */
        cq9z_draw(tmpl);   /* (CQ9Z) where the blow came from */
        cqhl_on = 0;   /* (CQHL) to here */
        if (!cq19u_on() && cq19_classes() && cq19_reload && (int32_t)(cq19_reload-coop_now())>0 && !coop_down[0] && !cq19_menu) {
            static uint32_t reload_el;
            if (!reload_el) reload_el=xbox_ContiguousAlloc(0xDCu,16u);
            if (reload_el) cq_hud_text(reload_el,tmpl,220,218,200,24,0xFF80FFFFu,tt_mode_text("RELOADING","RECARGANDO"));
        }
        /* Collect the remaining prompts before drawing either of them. */
        cq9p_hud(tmpl);   /* (CQ9P) the spawn screen */
        cq9r_hud(tmpl);   /* (CQ9R) low health */
        if (cq19u_on()) {
            static uint32_t aux;
            if (cq19u_line.rank && !aux) aux=xbox_ContiguousAlloc(0xDCu,16u);
            if (cq19u_line.rank && aux)
                cq_hud_text(aux,tmpl,64,196,512,32,cq19u_line.color,cq19u_line.text);
            cq19u_log(cq19u_line.rank && aux);
        }
        cq_hud_live(elements, tmpl);
        cqdbg_draw(tmpl);   /* (CQDBG) TT_VS_CQDEBUG=1: the test lines */
        return;
    }
    for (row = 0; row < 2; ++row) {
        if (cq44_simple()) {
            unsigned age = coop_now() - cq44_start, lim15 = cq_match_ms(), left = age < lim15 ? (lim15 - age) / 1000u : 0u;   /* (CQLEN15) */
            if (row) continue;
            if (cq45_npoints() == 2) snprintf(text, sizeof text, "H %d V %d | A:%c B:%c | %u:%02u",
                cq29_tickets[0], cq29_tickets[1],
                cq29_points[0].owner > 0 ? 'H' : cq29_points[0].owner < 0 ? 'V' : '-',
                cq29_points[1].owner > 0 ? 'H' : cq29_points[1].owner < 0 ? 'V' : '-', left / 60u, left % 60u);
            else snprintf(text, sizeof text, "H %d V %d | A:%c B:%c C:%c | %u:%02u",
                cq29_tickets[0], cq29_tickets[1],
                cq29_points[0].owner > 0 ? 'H' : cq29_points[0].owner < 0 ? 'V' : '-',
                cq29_points[1].owner > 0 ? 'H' : cq29_points[1].owner < 0 ? 'V' : '-',
                cq29_points[2].owner > 0 ? 'H' : cq29_points[2].owner < 0 ? 'V' : '-', left / 60u, left % 60u);
        } else if (!row) snprintf(text, sizeof text, "A[%s%+d] B[%s%+d] C[%s%+d]  HEROES %d  VILLANOS %d",
            cq29_points[0].owner > 0 ? "H" : cq29_points[0].owner < 0 ? "V" : "--", cq29_points[0].bar,
            cq29_points[1].owner > 0 ? "H" : cq29_points[1].owner < 0 ? "V" : "--", cq29_points[1].bar,
            cq29_points[2].owner > 0 ? "H" : cq29_points[2].owner < 0 ? "V" : "--", cq29_points[2].bar,
            cq29_tickets[0], cq29_tickets[1]);
        else {
            if (p < 0 || cq29_winner) continue;
            status = cq29_points[p].h && cq29_points[p].h == cq29_points[p].v ? "EN DISPUTA"
                : cq29_points[p].v > cq29_points[p].h ? "PERDIENDO"
                : cq29_points[p].bar < 100 ? "CAPTURANDO" : "DEFENDIENDO";
            snprintf(text, sizeof text, "PUNTO %c: %s", 'A' + p, status);
        }
        if (!row && cq19_seven()) {
            int k; char owners[8];
            for (k=0;k<7;++k) owners[k]=cq29_points[k].owner>0?'R':cq29_points[k].owner<0?'I':'-';
            owners[7]=0; snprintf(text,sizeof text,"R %d  A-G [ %s ]  I %d",cq29_tickets[0],owners,cq29_tickets[1]);
        }
        el = elements + (uint32_t)row * 0xDCu;
        coop_el_copy(el, tmpl);
        MEM32(el + 8) = 8; MEM32(el + 0xC) = cq44_simple() ? 140u : 100u + (uint32_t)row * 24u;
        MEM32(el + 0x10) = 624; MEM32(el + 0x14) = cq44_simple() ? 20 : 24;
        MEM32(el + 0x20) = 0xFF40E0FFu;
        coop_el_text(el, text); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}

/* (B33) Coordinate variant of B27's actor move order. 53CC0 takes a
 * four-word vector by value, then run, tolerance, callback, side, direct.
 * It cancels/replaces through the same native type-8 order manager. */

/* F1A0: bounded, read-only pathmap and native move diagnostics. */
static struct {
    uint32_t e, time, pm, state, flags, tgt, tgt2, brain[24];
    float here[3], dest[3];
    int followed;
} f1a_orders[24];
static int f1a_count[2];
static int f1a_dumped;
static uint32_t f1a_start;

static void f1a_level(void)
{
    if (f1a_start == cq44_start) return;
    f1a_start = cq44_start;
    f1a_count[0] = f1a_count[1] = 0;
    f1a_dumped = 0;
}

static uint32_t f1a_pm(uint32_t i)
{
    return i < 256u ? MEM32(0x41F428u + 0x1088u + 4u * i) : 0u;
}

static void f1a_cell(uint32_t q, const float *p, int *col, int *row)
{
    float size = (float)(int32_t)MEM32(q + 0x68u);
    *col = (int)floorf((p[0] - MEMF(q + 0x48u)) / size);
    *row = (int)floorf((p[1] - MEMF(q + 0x4Cu)) / size);
}

static int f1a_byte(uint32_t q, int col, int row)
{
    uint32_t w = MEM32(q + 0x70u), h = MEM32(q + 0x74u);
    if ((uint32_t)col >= w || (uint32_t)row >= h) return -1;
    return MEM8(MEM32(q + 0x6Cu) + w * (uint32_t)row + (uint32_t)col);
}

static int f1a_walk(int byte)
{
    return byte < 0 ? -1 : (byte >> 2) & 3;
}

static int f1a_at(uint32_t q, const float *p)
{
    int col, row;
    if (!vs_pm_ok(q)) return -1;
    f1a_cell(q, p, &col, &row);
    return f1a_walk(f1a_byte(q, col, row));
}

static void f1a_pos(uint32_t e, float *p)
{
    p[0] = MEMF(e + 0xF0u);
    p[1] = MEMF(e + 0xF4u);
    p[2] = MEMF(e + 0xF8u);
}

static void f1a_grid(uint32_t q)
{
    int node_col[3], node_row[3], actor_col[COOP_MAXCHARS], actor_row[COOP_MAXCHARS];
    int actors = 0, i, k, x, y;
    if (!vs_pm_ok(q)) return;
    for (k = 0; k < 3; ++k) f1a_cell(q, cq7h_node[15 + k], &node_col[k], &node_row[k]);
    for (i = 0; i < coop_nchars && actors < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i];
        float p[3];
        if (!cq_soldier(e, 0) && !cq_soldier(e, 1)) continue;
        f1a_pos(e, p);
        if (p[0] < 516.0f || p[0] > 570.0f || p[1] < -354.0f || p[1] > -254.0f) continue;
        f1a_cell(q, p, &actor_col[actors], &actor_row[actors]);
        ++actors;
    }
    for (y = -254; y >= -354; y -= 2) {
        char line[29];
        for (x = 516; x <= 570; x += 2) {
            float p[3] = { (float)x, (float)y, 0.0f };
            int col, row, walk;
            char mark;
            f1a_cell(q, p, &col, &row);
            walk = f1a_walk(f1a_byte(q, col, row));
            mark = walk < 0 ? ' ' : (walk == 0 || walk == 2 ? '.' : '#');
            if (walk >= 0) {
                for (i = 0; i < actors; ++i)
                    if (col == actor_col[i] && row == actor_row[i]) mark = 'v';
                for (k = 0; k < 3; ++k)
                    if (col == node_col[k] && row == node_row[k]) mark = 'N';
            }
            line[(x - 516) / 2] = mark;
        }
        line[28] = '\0';
        tt_dbg("[F1A] grid y %.1f |%s|\n", (double)y, line);
    }
    for (k = 17; k >= 16; --k) {
        int row, col;
        for (row = node_row[k - 15] - 3; row <= node_row[k - 15] + 3; ++row) {
            char line[22];
            for (col = 0; col < 7; ++col) {
                int byte = f1a_byte(q, node_col[k - 15] + col - 3, row);
                if (byte < 0) memcpy(line + 3 * col, "--", 2);
                else snprintf(line + 3 * col, 3, "%02X", (unsigned)byte);
                line[3 * col + 2] = col == 6 ? '\0' : ' ';
            }
            tt_dbg("[F1A] raw node %d r %d |%s|\n", k, row, line);
        }
    }
}

static void f1a_dump(void)
{
    uint32_t i;
    int k;
    if (f1a_dumped) return;
    ++f1a_dumped;
    for (i = 0; i < 256u; ++i) {
        uint32_t q = f1a_pm(i);
        if (!vs_pm_ok(q)) continue;
        tt_dbg("[F1A] pm %u box x %.1f..%.1f y %.1f..%.1f z %.1f..%.1f cell %u %ux%u\n",
               i, MEMF(q + 0x48u), MEMF(q + 0x58u), MEMF(q + 0x4Cu), MEMF(q + 0x5Cu),
               MEMF(q + 0x50u), MEMF(q + 0x60u), MEM32(q + 0x68u), MEM32(q + 0x70u), MEM32(q + 0x74u));
    }
    for (k = 12; k <= 17; ++k) {
        const float *p = cq7h_node[k];
        tt_dbg("[F1A] node %d at %.1f %.1f %.1f:\n", k, p[0], p[1], p[2]);
        for (i = 0; i < 256u; ++i) {
            uint32_t q = f1a_pm(i);
            int col, row, byte;
            float zd;
            if (!vs_pm_ok(q) || p[0] < MEMF(q + 0x48u) || p[0] > MEMF(q + 0x58u)
                || p[1] < MEMF(q + 0x4Cu) || p[1] > MEMF(q + 0x5Cu)) continue;
            f1a_cell(q, p, &col, &row);
            byte = f1a_byte(q, col, row);
            zd = fmaxf(0.0f, fmaxf(MEMF(q + 0x50u) - p[2], p[2] - MEMF(q + 0x60u)));
            if (byte < 0) tt_dbg("[F1A]  pm %u walk -1 byte -- zd %.1f\n", i, zd);
            else tt_dbg("[F1A]  pm %u walk %d byte 0x%02X zd %.1f\n", i, f1a_walk(byte), (unsigned)byte, zd);
        }
    }
    f1a_grid(f1a_pm(7u));
}

static void f1a_order(uint32_t e, const float *p, uint32_t c)
{
    uint32_t pm = MEM32(e + 0x2ECu), q = f1a_pm(pm);
    int group = pm == 7u ? 0 : 1, j;
    f1a_level();
    if (f1a_count[group] >= 12) return;
    j = group * 12 + f1a_count[group]++;
    f1a_orders[j].e = e;
    f1a_orders[j].time = coop_now();
    f1a_orders[j].pm = pm;
    f1a_pos(e, f1a_orders[j].here);
    memcpy(f1a_orders[j].dest, p, sizeof f1a_orders[j].dest);
    f1a_orders[j].state = MEM32(e + 0x408u);
    f1a_orders[j].flags = MEM32(c);
    f1a_orders[j].tgt = MEM32(c + 0x98u);
    f1a_orders[j].tgt2 = MEM32(c + 0x9Cu);
    f1a_orders[j].followed = 0;
    for (uint32_t w = 0; w < 24u; ++w) f1a_orders[j].brain[w] = MEM32(c + 4u * w);
    const float *here = f1a_orders[j].here;
    const float *dest = f1a_orders[j].dest;
    tt_dbg("[F1A] order e %08X pm %u at %.2f %.2f %.2f to %.2f %.2f %.2f dist %.2f walk_here %d walk_dest %d state %u flags %08X tgt %08X tgt2 %08X\n",
           e, pm, here[0], here[1], here[2], dest[0], dest[1], dest[2], sqrtf(cq29_d2(here, dest)),
           f1a_at(q, here), f1a_at(q, dest), f1a_orders[j].state, f1a_orders[j].flags, f1a_orders[j].tgt, f1a_orders[j].tgt2);
}

static void f1a_follow(uint32_t now)
{
    int group, i;
    f1a_level();
    for (group = 0; group < 2; ++group) {
        for (i = 0; i < f1a_count[group]; ++i) {
            int j = group * 12 + i;
            uint32_t age = now - f1a_orders[j].time, e = f1a_orders[j].e, c;
            float pos[3];
            int stage = f1a_orders[j].followed;
            if (stage >= 2 || (int32_t)age < (stage == 0 ? 1000 : 3000)) continue;
            ++f1a_orders[j].followed;
            if (!coop_va_ok(e, 0x500u)) continue;
            c = MEM32(e + 0x494u);
            if (!coop_va_ok(c, 0xA0u) || MEM32(c + 4u) != e) c = 0;
            f1a_pos(e, pos);
            tt_dbg("[F1A] follow e %08X +%ds moved %.2f (u) state %u flags %08X tgt %08X tgt2 %08X pm %u\n",
                   e, stage == 0 ? 1 : 3, sqrtf(cq29_d2(pos, f1a_orders[j].here)), MEM32(e + 0x408u),
                   c ? MEM32(c) : 0u, c ? MEM32(c + 0x98u) : 0u, c ? MEM32(c + 0x9Cu) : 0u, MEM32(e + 0x2ECu));
            if (stage == 0 && c) {
                char diff[24 * 23 + 1] = "";
                size_t used = 0;
                for (uint32_t w = 0; w < 24u; ++w) {
                    uint32_t old = f1a_orders[j].brain[w], current = MEM32(c + 4u * w);
                    if (old != current)
                        used += (size_t)snprintf(diff + used, sizeof diff - used, " %02X %08X->%08X", 4u * w, old, current);
                }
                tt_dbg("[F1A] brain e %08X +1s diff%s\n", e, diff);
            }
        }
    }
}

/* (CQXD) Amon Hen CQX: one director of the marches; TT_VS_OLDCQXD: every system as before */
static int cqx_dir_calling;
/* (CQXJ) a soldier's own spot around p (angle and 1.5-5.1 u from his address), on the ground and reachable; else p */
static int cqx_pmq(const float *q)   /* (CQXPM) the pathmap whose open cell holds q (-1: none) */
{
    uint32_t pmi = ~0u;
    return vs_pm_walk_at(q[0], q[1], &pmi) ? (int)pmi : -1;
}
static void cqx_jit(uint32_t e, float *p)
{
    float a = (float)((e >> 4) % 97u) * 2.39996f, r = 1.5f + (float)((e >> 7) % 4u) * 1.2f, h[3], top, bottom, fr;
    if (getenv("TT_VS_OLDCQXJ")) return;
    h[0] = p[0] + r * cosf(a); h[1] = p[1] + r * sinf(a); top = p[2] + 3.0f; bottom = p[2] - 6.0f;
    fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
    if (!(fr >= 0.0f && fr < 1.0f)) return;
    h[2] = top + (bottom - top) * fr + 0.05f;
    if (vs_union_walk(h[0], h[1]) != 1 || fabsf(h[2] - p[2]) > 1.6f || vs_ray(p[0], p[1], p[2] + 1.0f, h[0], h[1], h[2] + 1.0f) < 0.97f) return;
    memcpy(p, h, sizeof h);
}
static int cq19_risk(const float *p)
{
    return cq7h_on() && !getenv("TT_VS_OLDCQ19B") &&
        ((p[0]>=285 && p[0]<=325 && p[1]>=-121 && p[1]<=-102) ||
         (p[0]>=337 && p[0]<=341 && p[1]>=-112 && p[1]<=-106) ||
         (p[0]>=353 && p[0]<=361 && p[1]>=-117 && p[1]<=-111));
}
static int cqx_ground_near(float *p)
{
    float seed[3];
    int i;
    memcpy(seed, p, sizeof seed);
    for (i = 0; i < 17; ++i) {
        float a = (float)i * 2.399963f, r = i ? (i <= 8 ? 2.5f : 5.0f) : 0.0f;
        p[0] = seed[0] + r * cosf(a);
        p[1] = seed[1] + r * sinf(a);
        p[2] = seed[2];
        if (!cq19_risk(p) && sv26_ground26(p, 1.8f, 4.0f) && fabsf(p[2] - seed[2]) < 3.0f) return 1;
    }
    return 0;
}
/* (C33C) the rescue's ground: sv26_ground26's chain, but the pathmap test takes the cell's pathmap over its whole height
 * range (vs_spot_ok keeps a start near a pathmap's lowest height: Amon Hen's slope by C, z -39, was out of every one) */
static int cqx_pm_any(float x, float y, float z, int dump)
{
    uint32_t i; int ok = 0;
    for (i = 0; i < 256; i++) { uint32_t q = MEM32(0x41F428u + 0x1088u + 4u * i); float ox, oy, sz; int c, r, v;
        if (!vs_pm_ok(q)) continue;
        ox = MEMF(q + 0x48); oy = MEMF(q + 0x4C); sz = (float)(int32_t)MEM32(q + 0x68);
        if (!(sz > 0.0f)) continue;
        c = (int)floorf((x - ox) / sz); r = (int)floorf((y - oy) / sz);
        if (c < 0 || r < 0 || c >= (int)MEM32(q + 0x70) || r >= (int)MEM32(q + 0x74)) continue;
        v = (MEM8(MEM32(q + 0x6Cu) + (uint32_t)((int)MEM32(q + 0x70) * r + c)) >> 2) & 3;
        if (dump) tt_dbg("[C33C]   %.1f %.1f %.1f: pathmap %u cell %d,%d state %d z %.1f..%.1f\n", x, y, z, i, c, r, v, MEMF(q + 0x50), MEMF(q + 0x60));
        if ((v == 0 || v == 2) && z >= MEMF(q + 0x50) - 6.0f && z <= MEMF(q + 0x60) + 6.0f) ok = 1; }
    return ok;
}
/* (G2V, research) every Conquest reinforcement's spot checked against the level's pathmaps: the count, and each one off them */
static unsigned g2v_ok, g2v_bad;
static void g2v_note(uint32_t e, const float *p, int side)
{
    if (cqx_pm_any(p[0], p[1], p[2], 0)) ++g2v_ok;
    else { ++g2v_bad; if (g2v_bad <= 16u) tt_dbg("[G2V] level %u side %d reinforcement %08X at %.1f %.1f %.1f: off the pathmaps (%u ok, %u off)\n",
        MEM32(0x1BB2A4u), side, e, p[0], p[1], p[2], g2v_ok, g2v_bad); }
    if (((g2v_ok + g2v_bad) & 31u) == 0) tt_dbg("[G2V] level %u reinforcements on the pathmaps %u, off %u\n", MEM32(0x1BB2A4u), g2v_ok, g2v_bad);
}
/* (A9SP) One final check shared by every site that moves, revives, or recycles a Conquest death
 * (cql2_spot, cql2_place, cq44_recycle, cq33_frame, cq29_respawn, cq_frame): strict walkable ground
 * (U==1, not -1 "unknown/transient"; ray; zone; vs_spot_ok via sv26_ground26, which already requires
 * U==1) plus the Breached Wall's side band (cq_hole_band) when it applies. p is adjusted in place to
 * the ray's actual height (as sv_put's own +0.5 vertical offset expects). side follows this file's
 * convention: 0 villains (Isengard), 1 heroes (Rohan), -1 skip the band check (e.g. P1 before a side
 * is known). Does not re-apply hidden/distance/occupancy filters: callers that need those (reinforcement
 * and respawn spots) keep their own, since only they know which set of rivals/allies matters.
 * TT_VS_OLDA9SP=1: always accept, as before this task. */
static int a9sp_old(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDA9SP") != NULL; return v; }
static unsigned a9sp_ok_n, a9sp_bad_n;
static int a9sp_place_ok(const char *site, uint32_t now, uint32_t e, int side, float above, float below, float *p)
{
    float before[3]; int u; const char *why;
    if (a9sp_old()) return 1;
    memcpy(before, p, sizeof before);
    u = vs_union_walk(p[0], p[1]);
    if (u != 1) why = "union_walk";
    else if (!sv26_ground26(p, above, below)) why = sv26_groundwhy26 ? sv26_groundwhy26 : "ground";
    else if (side >= 0 && !cq_hole_band(p, side == 0)) why = "hole_band";
    else if (!rsok(1, site, p)) why = "respawn_ok";   /* (RESPAWNOK) */
    else why = NULL;
    if (why) {
        ++a9sp_bad_n;
        if (getenv("TT_VS_CQLOG") && (a9sp_bad_n <= 32u || (a9sp_bad_n & 63u) == 0u))
            tt_dbg("[A9SP] t %u level %u side %d site %s actor %08X reject from %.1f %.1f %.1f U %d why %s (ok %u bad %u)\n",
                now, MEM32(0x1BB2A4u), side, site, e, before[0], before[1], before[2], u, why, a9sp_ok_n, a9sp_bad_n);
        return 0;
    }
    ++a9sp_ok_n;
    if (getenv("TT_VS_CQLOG") && (a9sp_ok_n <= 32u || (a9sp_ok_n & 63u) == 0u))
        tt_dbg("[A9SP] t %u level %u side %d site %s actor %08X accept %.1f %.1f %.1f -> %.1f %.1f %.1f U %d dz %.2f (ok %u bad %u)\n",
            now, MEM32(0x1BB2A4u), side, site, e, before[0], before[1], before[2], p[0], p[1], p[2], u, p[2] - before[2], a9sp_ok_n, a9sp_bad_n);
    return 1;
}
/* (A9OP) Amon Hen opening: once cq33_ready, put P1 (+ his companion, if he has one on his own side)
 * and one or two already-alive rivals close enough around N10 to trade a blow in well under 20 s,
 * instead of the native march across most of the map (puntos.tsv testA/testB, both already union=1
 * with a short dz there). Both centers are re-validated here through the very same gate the other
 * six A9SP sites use (ground + union + hole_band): if either fails, nothing moves and the native/
 * front spawn from cq29_reset or cq_player_spawn stands untouched. Runs once per level (a9op_done),
 * and never when the player already has an explicit spawn pick (cq9p_get()). No new ground/ray/
 * union primitive: this is a9sp_place_ok with two fixed points instead of a search.
 * TT_VS_OLDA9OP=1: a9op_done is forced to 1 in cq29_reset, so this never runs. */
static void a9op_open(uint32_t now)
{
    float mine[3], rival[3], lifted[3]; int side, i, nrivals = 0; uint32_t rivals[2], e;
    if (a9op_done) return;
    if (a9op_old() || !cq7h_on()) { a9op_done = 1; return; }
    side = cq_player_villain() ? 0 : 1;
    /* (A9OP, review) P1 may still be spawning on the first ready tick: wait (cq_frame ticks at 1 Hz) up to 10 s
     * of battle time instead of burning the level's only try silently. */
    if (!cq29_enabled || !cq33_ready || !cq_alive(coop_first_char) || !cq29_up(coop_first_char, 0)) {
        if (now - cq44_start < 10000u) return;
        a9op_done = 1;
        tt_dbg("[A9OP] level %u side %d opening discard reason p1_not_ready t %u\n", MEM32(0x1BB2A4u), side, now - cq44_start);
        return;
    }
    a9op_done = 1;   /* one try per level from here on, pass or fail */
    if (cq9p_get() != -1) {
        tt_dbg("[A9OP] level %u side %d opening discard reason player_pick %d\n", MEM32(0x1BB2A4u), side, cq9p_get());
        return;
    }
    memcpy(mine, a9op_mine, sizeof mine); memcpy(rival, a9op_rival, sizeof rival);
    if (!a9sp_place_ok("a9op_mine", now, coop_first_char, side, 6.0f, 18.0f, mine)
        || !a9sp_place_ok("a9op_rival", now, coop_first_char, 1 - side, 6.0f, 18.0f, rival)) {
        tt_dbg("[A9OP] level %u side %d opening discard reason center_invalid\n", MEM32(0x1BB2A4u), side);
        return;
    }
    for (i = 0; i < coop_nchars && nrivals < 2; ++i) {
        e = coop_chars[i];
        if (e == coop_first_char || e == coop_p2 || cq_party_actor(e) || !cq_alive(e) || !cq_soldier(e, 1 - side)) continue;
        rivals[nrivals++] = e;
    }
    if (!nrivals) {
        tt_dbg("[A9OP] level %u side %d opening discard reason no_rival\n", MEM32(0x1BB2A4u), side);
        return;
    }
    /* P1: safe spot = the validated ground, the body put half a lift above it, exactly as cq29_reset/cq42 do */
    memcpy(vs_safe[0], mine, sizeof vs_safe[0]); vs_safe_ok[0] = 1;
    memcpy(lifted, mine, sizeof lifted); lifted[2] += vs_lift() * 0.5f;
    vs_set_position(coop_first_char, lifted);
    /* (A9OP, review) the second player, if up: cq_soldier() always refuses coop_p2, so it is not used here.
     * His offset is validated on its own; if it fails he stands on P1's validated spot. */
    if (coop_p2 && coop_p2 != coop_first_char && cq29_up(coop_p2, 1)) {
        float q[3]; memcpy(q, mine, sizeof q); q[0] += 2.0f;
        if (!a9sp_place_ok("a9op_p2", now, coop_p2, side, 6.0f, 18.0f, q)) memcpy(q, mine, sizeof q);
        memcpy(vs_safe[1], q, sizeof vs_safe[1]); vs_safe_ok[1] = 1;
        sv_put(coop_p2, q);
        tt_dbg("[A9OP] level %u p2 at %.1f %.1f %.1f\n", MEM32(0x1BB2A4u), q[0], q[1], q[2]);
    }
    for (i = 0; i < nrivals; ++i) {
        float q[3]; memcpy(q, rival, sizeof q); q[0] += (float)i * 2.0f;
        if (i && !a9sp_place_ok("a9op_rival2", now, rivals[i], 1 - side, 6.0f, 18.0f, q)) memcpy(q, rival, sizeof q);
        sv_put(rivals[i], q); cq48_wake(rivals[i]);
        cq33_move(rivals[i], mine);   /* head straight for P1 instead of the far objective cql2_place already gave them */
        tt_dbg("[A9OP] level %u rival %08X at %.1f %.1f %.1f\n", MEM32(0x1BB2A4u), rivals[i], q[0], q[1], q[2]);
    }
    a9op_epoch = cq44_start; a9op_placed_t = now - cq44_start; a9op_placed = 1;
    tt_dbg("[A9OP] level %u side %d opening t0 %u mine %.1f %.1f %.1f rival %.1f %.1f %.1f rivals %d d %.1f\n",
        MEM32(0x1BB2A4u), side, now - cq44_start, mine[0], mine[1], mine[2],
        rival[0], rival[1], rival[2], nrivals, sqrtf(cq29_d2(mine, rival)));
}
/* (A9OP, review) the first exchange, as the task measures it: battle time of P1's first blow on an enemy soldier
 * and of the first enemy blow on P1, once per battle on Amon Hen. Observer only: never changes the damage.
 * Logged also when the opening did not fire (or TT_VS_OLDA9OP=1) so the old start can be timed the same way. */
static uint32_t a9op_hit_epoch; static int a9op_hit_mask;
static void a9op_hit(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, t; int bit;
    if (d <= 0 || !cq7h_on() || p1 < 0x10000u || victim == source) return;
    if (source == p1 && victim >= 0x10000u && cq_soldier(victim, cq_player_villain() ? 1 : 0)) bit = 1;
    else if (victim == p1 && source >= 0x10000u && cq_soldier(source, cq_player_villain() ? 1 : 0)) bit = 2;
    else return;
    if (a9op_hit_epoch != cq44_start) { a9op_hit_epoch = cq44_start; a9op_hit_mask = 0; }
    if (a9op_hit_mask & bit) return;
    a9op_hit_mask |= bit; t = coop_now() - cq44_start;
    tt_dbg("[A9OP] level %u first %s t %u opening %s (placed at %u)\n", MEM32(0x1BB2A4u),
        bit == 1 ? "p1_hit" : "p1_hurt", t, a9op_placed && a9op_epoch == cq44_start ? "a9op" : "old",
        a9op_placed && a9op_epoch == cq44_start ? a9op_placed_t : 0u);
}
static int cqx_rescue_ground(float *p, float above, float below)
{
    float top, bottom, f;
    if (!(p[0] == p[0] && p[1] == p[1] && p[2] == p[2]) || fabsf(p[0]) > 5000.0f || fabsf(p[1]) > 5000.0f || fabsf(p[2]) > 5000.0f
        || vs_union_walk(p[0], p[1]) != 1) { sv26_groundwhy26 = "union_walk"; return 0; }
    top = p[2] + above; bottom = p[2] - below;
    f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
    if (!(f >= 0.0f && f < 1.0f)) { sv26_groundwhy26 = "ray"; return 0; }
    p[2] = top + (bottom - top) * f + 0.05f;
    if (sv26_zone(p) <= 0) { sv26_groundwhy26 = "zone"; return 0; }
    if (!cqx_pm_any(p[0], p[1], p[2], 0)) { sv26_groundwhy26 = "pathmap"; return 0; }
    if (vs_arena.kill_ok && !(p[2] > vs_arena.kill_z + 2.0f)) { sv26_groundwhy26 = "kill_z"; return 0; }
    return 1;
}
/* C33A already probes three nodes. Probe the actual walk grid first,
 * then a legal transfer to a different grid, with a ray in both cases. */
static int cq19_node(int j,uint32_t pm,float *out)
{
    int i;
    for (i=0;i<=32;++i) {
        float a=i*2.399963f,r=i?1.95f*((i+7)/8):0;
        float p[3]={cq7h_node[j][0]+r*cosf(a),cq7h_node[j][1]+r*sinf(a),cq7h_node[j][2]};
        if (cq19_risk(p) || (pm<256u && !sv_pm_walk25(pm,p[0],p[1]))) continue;
        if (!cqx_rescue_ground(p,5,8) || fabsf(p[2]-cq7h_node[j][2])>5 ||
            (pm<256u && !svpmx_zok(pm,p[2]))) continue;
        memcpy(out,p,sizeof p); return 1;
    }
    return 0;
}
static int cq19_safe_spawn(float *p)
{
    int j=p[0]<310?9:10;
    if (cq19_node(j,256u,p)) return 1;
    return cq19_node(j==9?10:9,256u,p);
}
static int cq19_detour(uint32_t e,const float *p,float *out)
{
    float h[3]; int i;
    if (!cq7h_on() || getenv("TT_VS_OLDCQ19B")) return 0;
    sv26_xyz26(e,h);
    for (i=1;i<=32;++i) {
        float q[3]={h[0]+(p[0]-h[0])*i/32,h[1]+(p[1]-h[1])*i/32,0};
        if (cq19_risk(q)) {
            int j;
            for (j=0;j<8;++j) {
                q[0]=h[0]+(p[0]>h[0]?9:-9);
                q[1]=-99.0f+j; q[2]=h[2];
                if (cqx_rescue_ground(q,5,8) && fabsf(q[2]-h[2])<4 &&
                    sv_pm_walk25(MEM32(e+0x2ECu),q[0],q[1])) {
                    memcpy(out,q,sizeof q); return 1;
                }
            }
            return -1;
        }
    }
    return 0;
}
/* (C33A) the node rescue's spot: the next node toward the goal, else the ones past it (never past the goal), each first with the
 * tight search, then a wider one (ground up to 8 over / 12 under the node). The CQX32 rescue tried one spot only: a Rohan soldier
 * stuck at the base exit (pm 9 to 10) and an Isengard archer by C sat 60 s+ with no line in the log */
static int cqx_rescue_spot(uint32_t actor, int near, int goal, float *out, const char **why)
{
    int dir = goal > near ? 1 : -1, j, pass;
    *why = "no node";
    if (!getenv("TT_VS_OLDCQ19B") && cq7h_on()) {
        for (pass=0;pass<2;++pass)
            for (j=near+dir;j>=0 && j<CQ7H_N && (j-goal)*dir<=0 && (j-near)*dir<=3;j+=dir) {
                uint32_t pm=MEM32(actor+0x2ECu);
                if ((!pass && pm>=256u) || !cq19_node(j,pass?256u:pm,out)) continue;
                if (cq2_actor_hostile(actor) && cq2_player_d(out)<CQ2_RESEAT_MIN) continue;
                tt_dbg("[CQ19B] rescue %08X node %d pm %u transfer %d at %.1f %.1f %.1f\n",actor,j,pm,pass,out[0],out[1],out[2]);
                return j;
            }
        *why="no safe walk cell"; return -1;
    }
    for (j = near + dir; j >= 0 && j < CQ7H_N && (j - goal) * dir <= 0 && (j - near) * dir <= 3; j += dir)   /* (C33D) nearest first */
        for (pass = 0; pass < 2; ++pass) {
            float p[3]; int i;
            memcpy(p, cq7h_node[j], sizeof p);
            if (!pass) { if (cqx_ground_near(p)) { memcpy(out, p, sizeof p); return j; } *why = sv26_groundwhy26; continue; }
            for (i = 0; i < 17; ++i) {
                float a = (float)i * 2.399963f, r = i ? (i <= 8 ? 3.0f : 6.0f) : 0.0f;
                p[0] = cq7h_node[j][0] + r * cosf(a); p[1] = cq7h_node[j][1] + r * sinf(a); p[2] = cq7h_node[j][2] + 6.0f;
                if ((getenv("TT_VS_OLDC33C") ? sv26_ground26(p, 2.0f, 18.0f) : cqx_rescue_ground(p, 2.0f, 18.0f))
                    && fabsf(p[2] - cq7h_node[j][2]) < 8.0f) { memcpy(out, p, sizeof p); return j; }
                *why = sv26_groundwhy26;
            }
        }
    return -1;
}
static int cqx_lane_spot(const float *here, float *ground)
{
    int i, found = 0;
    float distance = 1e30f;
    for (i = 0; i < CQ7H_N; ++i) {
        float q[3], d = cq29_d2(here, cq7h_node[i]);
        if (d >= distance) continue;
        memcpy(q, cq7h_node[i], sizeof q);
        if (!cqx_ground_near(q)) continue;
        memcpy(ground, q, sizeof q);
        distance = d;
        found = 1;
    }
    return found;
}
/* (CQOV, 2026-12-20) soldiers inside one another (jefes15, a playtest video). The rescues put a soldier on a route node itself
 * when cqx_jit found no spot round it: 81F60E00, 81F60680 and 81F7EC40 all at 477.0 -116.0 (node 12, 0.00 u, CQ2U/CQ2F), two at
 * 551.0 -295.0, and A10CM swings "from 0.01 u" -- a blow at a body inside yours misses. Now a reseat onto a spot another soldier
 * stands on (1.2 u, 2 u of height) takes the first free one 2, 3.5 or 5 u round it (8 ways, on walkable ground at that height,
 * in sight of it); none: as before. TT_VS_OLDCQOV=1: as before */
static int cqov_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQOV"); return v; }
static int cqov_busy(uint32_t e, const float *p)
{
    int k;
    for (k = 0; k < coop_nchars; ++k) {
        uint32_t a = coop_chars[k]; float dx, dy, dz;
        if (a == e || !coop_va_ok(a, 0x500u) || (int32_t)MEM32(a + 0x2FCu) <= 0) continue;
        dx = MEMF(a + 0xF0u) - p[0]; dy = MEMF(a + 0xF4u) - p[1]; dz = MEMF(a + 0xF8u) - p[2];
        if (dx * dx + dy * dy < 1.44f && dz > -2.0f && dz < 2.0f) return 1;
    }
    return 0;
}
static void cqov_spread(uint32_t e, float *p)
{
    static int lg; static uint32_t moved, none; int ri, di; static const float rr[3] = { 2.0f, 3.5f, 5.0f };
    if (!cqov_on() || !cqov_busy(e, p)) return;
    for (ri = 0; ri < 3; ++ri) for (di = 0; di < 8; ++di) {
        float a = (float)di * 0.785398f + (float)((e >> 4) % 8u) * 0.392699f, h[3], top = p[2] + 3.0f, bottom = p[2] - 6.0f, fr;
        h[0] = p[0] + rr[ri] * cosf(a); h[1] = p[1] + rr[ri] * sinf(a);
        fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
        if (!(fr >= 0.0f && fr < 1.0f)) continue;
        h[2] = top + (bottom - top) * fr + 0.05f;
        if (fabsf(h[2] - p[2]) > 1.6f || vs_union_walk(h[0], h[1]) != 1 || cqov_busy(e, h)
            || vs_ray(p[0], p[1], p[2] + 1.0f, h[0], h[1], h[2] + 1.0f) < 0.97f) continue;
        ++moved;
        if (lg++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQOV] %08X '%s' to %.1f %.1f, a soldier there: %.1f %.1f instead (%.1f u; %u so far, %u none)\n",
            e, coop_nm(e), p[0], p[1], h[0], h[1], rr[ri], moved, none);
        memcpy(p, h, sizeof h);
        return;
    }
    ++none;
}
static void cqx_reseat(uint32_t actor, const float *ground)
{
    /* Move the collision body as well as the render position. */
    if (!cq2_reseat_ok(actor, ground)) return;   /* (CQ2G) */
    cqgnd_put(actor, ground);   /* (CQGND; CQOV inside: not on top of another soldier) */
    cq48_wake(actor);
}
/* (CQSP2, 2026-12-20) the foes "all at once, right where you are" (jefes15, a playtest video: "aparecen TODOS DE GOLPE en el
 * mismo sitio y justo DONDE TU ESTAS ... el respawn a 50 metros del jugador y que vaya el orco corriendo hacia ti"). The log:
 * a revived Isengard soldier was put at his base 100-160 u off (sv_put: the place and its copies), and 4-10 s later he stood
 * again EXACTLY where he had died (Uruk10 died at 349.8 -86.5, revived t 50016 at 509.6 -217.9, back at 349.8 -86.5 at t 54016;
 * Uruk11, 09, 08, 05, 02 alike): 48 of 123 [CQ2SP] lines were such jumps -- the body (the game's SetPosition) was never moved.
 * Now (1) after the revive the body is set too (vs_set_position, as every rescue does); (2) on Amon Hen a revived foe comes at
 * 50-85 u from the nearest player (unseen; else 70-95 u in view), on a route node of the player's pathmap, never by the
 * players' base, a node used in the last 2.5 s skipped, at most 2 per call -- and runs at that player; (3) cq2_watch puts
 * back a revived foe who still jumps onto his death spot within 30 s ([CQSP2] snap). TT_VS_OLDCQSP2=1: (2) off;
 * TT_VS_OLDCQSP2S=1: (1) off; TT_VS_OLDCQSP2G=1: (3) off */
/* (CQHOP, 2026-12-22) J41I_cq_r4 (jefes40, 17 min): Uruk12 stood 236 s at 515.1 -181.0 with the order to march, 43 of the 150 reports of a
 * soldier over 20 s in place, 115 refusals for 16 soldiers: CQ2A holds the jump to the next node while a player is within 40 u of it
 * ("he waits stuck"), and a player fighting there keeps him so for minutes. Now, that jump refused, a short one: 4-18 u toward the node,
 * on a walkable cell with a floor within 3 u of his height, out of sight (stuck 25 s: in sight too, 7 u at most), never nearer than
 * 15 u to a player. A few of them carry him out of the hole and he walks. TT_VS_OLDCQHOP=1: off. Log [CQHOP] */
static int cqhop_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQHOP"); if (v) tt_dbg("[CQHOP] on: a stuck soldier whose node a player holds takes short steps out\n"); } return v; }
static int cqhop_spot(const float *here, const float *to, uint32_t stuck, float *out)
{
    static const float rr[5] = { 4.0f, 7.0f, 10.0f, 14.0f, 18.0f };
    float v[3], bc = 1e18f, dp = cq2_player_d(here); int a, r, ok = 0, lit;
    memcpy(v, here, sizeof v); v[2] += 1.0f; lit = sv26_seen(v);
    if (lit && stuck < 25000u) return 0;
    for (r = 0; r < (lit ? 2 : 5); r++) for (a = 0; a < 12; a++) {
        float an = (float)a * 0.5236f, q[3], pd, c;
        q[0] = here[0] + rr[r] * cosf(an); q[1] = here[1] + rr[r] * sinf(an); q[2] = here[2];
        c = cq29_d2(q, to); if (c >= bc || c >= cq29_d2(here, to)) continue;   /* toward the node, always */
        pd = cq2_player_d(q); if (pd < 15.0f && pd < dp) continue;
        if (cq19_risk(q) || vs_union_walk(q[0], q[1]) != 1 || !sv26_ground26(q, 1.8f, 4.0f) || fabsf(q[2] - here[2]) >= 3.0f) continue;
        memcpy(v, q, sizeof v); v[2] += 1.0f; if (!lit && sv26_seen(v)) continue;
        memcpy(out, q, sizeof q); bc = c; ok = 1;
    }
    return ok;
}
static int cqpmx_pm_at(const float *q);   /* (below) */
static int cqsp2_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQSP2"); return v && cq7h_on(); }
static int cqsp2_settle_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQSP2S"); return v; }
static uint32_t cqsp2_used[CQ7H_N], cqsp2_k, cqsp2_n, cqsp2_none;
static uint32_t cqsp2_near_player(const float *p)
{
    uint32_t best = 0; float bd = 1e18f; int w;
    for (w = 0; w < (cq43_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d;
        if (!coop_va_ok(h, 0x500u) || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        dx = p[0] - MEMF(h + 0xF0u); dy = p[1] - MEMF(h + 0xF4u); d = dx * dx + dy * dy;
        if (d < bd) { bd = d; best = h; }
    }
    return best;
}
/* (CQSP3, jefes43) which of the nodes that fit. They were taken in turn and one refusal sent the soldier to his far base. Now each
 * is weighed and the best four are tried, each at the node and at five places round it:
 *   - squads: the next two come up by the first (within 26 u, 7 s), then another side is due;
 *   - minus: a side that has just given a squad, a place of the last 15 s, a death of theirs within 14 u in the last 12 s,
 *     player's men within 16 u (nobody comes up inside a fight); no body stands within 2.2 u of the place;
 *   - and up to 14 of chance. TT_VS_OLDCQSP3=1: as before. Log [CQSP3] */
#define CQSP3_N 16
static struct { float p[2]; uint32_t t; int squad; } cqsp3_a[CQSP3_N]; static unsigned cqsp3_an;
static int cqsp3_squad, cqsp3_left; static uint32_t cqsp3_last;
static int cqsp3_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQSP3"); tt_dbg("[CQSP3] %s\n", v ? "on: reinforcements by squads, sides weighed" : "off (TT_VS_OLDCQSP3)"); } return v; }
static float cqsp3_score(const float *q, uint32_t now, int squad)
{
    float s = (float)(sv_rand() % 15u), h[3], ax, ay, al; int k; uint32_t hp = coop_first_char;
    sv26_xyz26(hp, h); ax = q[0] - h[0]; ay = q[1] - h[1]; al = sqrtf(ax * ax + ay * ay); if (al < 1.0f) al = 1.0f;
    for (k = 0; k < CQSP3_N; ++k) { float bx, by, bl, d2; uint32_t age;
        if (!cqsp3_a[k].t) continue;
        age = now - cqsp3_a[k].t; if (age > 15000u) continue;
        d2 = cq29_d2(q, cqsp3_a[k].p);
        if (squad && cqsp3_a[k].squad == cqsp3_squad) { if (d2 < 26.0f * 26.0f) s += 30.0f; continue; }   /* by his squad */
        if (d2 < 12.0f * 12.0f) s -= 25.0f;
        bx = cqsp3_a[k].p[0] - h[0]; by = cqsp3_a[k].p[1] - h[1]; bl = sqrtf(bx * bx + by * by); if (bl < 1.0f) bl = 1.0f;
        if ((ax * bx + ay * by) / (al * bl) > 0.7f) s -= 9.0f; }
    for (k = 0; k < cq44_nroster; ++k) if (cq44_roster[k].dead && now - cq44_roster[k].dead < 12000u) {
        uint32_t e = cq44_roster[k].e; if (coop_va_ok(e, 0x500u)) { float d[3]; sv26_xyz26(e, d); if (cq29_d2(q, d) < 196.0f) s -= 15.0f; } }
    for (k = 0; k < coop_nchars; ++k) { uint32_t e = coop_chars[k]; float d[3];
        if (!coop_va_ok(e, 0x500u) || MEM32(e + 0x114u) != (cq_player_villain() ? 3u : 2u) || (int32_t)MEM32(e + 0x2FCu) <= 0) continue;
        sv26_xyz26(e, d); if (cq29_d2(q, d) < 256.0f) { s -= 12.0f; if (s < -150.0f) break; } }
    return s;
}
static int cqsp3_free(const float *q)   /* nobody standing there */
{
    int k;
    for (k = 0; k < coop_nchars; ++k) { uint32_t e = coop_chars[k]; float d[3];
        if (!coop_va_ok(e, 0x500u) || (int32_t)MEM32(e + 0x2FCu) <= 0) continue;
        sv26_xyz26(e, d); if (cq29_d2(q, d) < 4.84f && fabsf(d[2] - q[2]) < 5.0f) return 0; }
    return 1;
}
static int cqsp3_pick(const int *cand, int n, uint32_t now, float *out)   /* the node taken, -1 none */
{
    float sc[CQ7H_N]; int k, t, squad = cqsp3_left > 0 && now - cqsp3_last < 7000u;
    if (!squad) { ++cqsp3_squad; cqsp3_left = 3; }
    for (k = 0; k < n; ++k) sc[k] = cqsp3_score(cq7h_node[cand[k]], now, squad);
    for (t = 0; t < 4 && t < n; ++t) { int b = -1, a; float q[3];
        for (k = 0; k < n; ++k) if (sc[k] > -1e8f && (b < 0 || sc[k] > sc[b])) b = k;
        if (b < 0) break;
        for (a = 0; a < 6; ++a) { float an = (float)(cqsp2_k++) * 2.39996f, rr = a == 5 ? 0.0f : 3.0f + 0.8f * (float)a; const float *nd = cq7h_node[cand[b]];
            q[0] = nd[0] + rr * cosf(an); q[1] = nd[1] + rr * sinf(an); q[2] = nd[2] + 0.3f;
            if (!c34r_ground(q) || fabsf(q[2] - nd[2]) > 4.0f || cq2_player_d(q) < 45.0f || !cqsp3_free(q) || !rsok(1, "near spawn", q)) continue;
            memcpy(out, q, sizeof q);
            cqsp3_a[cqsp3_an % CQSP3_N].p[0] = q[0]; cqsp3_a[cqsp3_an % CQSP3_N].p[1] = q[1]; cqsp3_a[cqsp3_an % CQSP3_N].t = now | 1u; cqsp3_a[cqsp3_an++ % CQSP3_N].squad = cqsp3_squad;
            cqsp3_last = now; --cqsp3_left;
            if (cqsp3_an < 200u || getenv("TT_VS_CQLOG")) tt_dbg("[CQSP3] t %u squad %d man %d: node %d of %d, try %d.%d, score %.0f\n", now - cq44_start, cqsp3_squad, 3 - cqsp3_left, cand[b], n, t, a, sc[b]);
            return cand[b]; }
        sc[b] = -1e9f; }
    return -1;
}
/* (CQSP4, jefes43 t27) more places. The 18 route nodes gave the same one 64 times in a match (Q25A). Now up to 26 points of the ring
 * 52-84 u round player 1 are drawn as well (ten of them round the squad's own site when its next man is due) and stand beside the
 * nodes that fit, weighed alike. A point must be on the player's own pathmap and be reached from him by walking (F4H's flood, at most
 * 150 u of path), on the floor near the height of the closest node with no step round it, out of sight, 30 u from his side's base,
 * 20 u from a flag of his side, free, and pass rsok. TT_VS_OLDCQSP4=1: the nodes only. Log [CQSP4] */
static int cqsp4_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQSP4"); tt_dbg("[CQSP4] %s\n", v ? "on: near spawns anywhere round the player" : "off (TT_VS_OLDCQSP4)"); } return v && cqsp3_on(); }
static struct { uint32_t e, t; } cqsp4_e[64]; static unsigned cqsp4_en;
static void cqsp4_note(uint32_t e, uint32_t now) { unsigned k; for (k = 0; k < 64u && cqsp4_e[k].e != e; ++k) {} if (k == 64u) k = cqsp4_en++ & 63u; cqsp4_e[k].e = e; cqsp4_e[k].t = now; }
static int cqsp4_was_near(uint32_t e, uint32_t now) { unsigned k; for (k = 0; k < 64u; ++k) if (cqsp4_e[k].e == e) return (int)((now - cqsp4_e[k].t) / 1000u); return -1; }
#define CQSP4_N 40
static int cqsp4_spot(const int *cand, int n, int owner, int pmp, const float *hb, uint32_t now, float *out)
{
    extern float tt_vs_ground_below(float x, float y, float z, float depth);
    static unsigned done, none, pts, tw, tpm, treach, tz, tseen, tflag; static uint32_t lt;
    float it[CQSP4_N][3], sc[CQSP4_N], pp[3], sq[2] = { 0, 0 }, sz = 1.0f; int node[CQSP4_N], m = 0, k, t, i, squad = cqsp3_left > 0 && now - cqsp3_last < 7000u, own = cq_player_villain() ? -1 : 1, have = 0;
    uint32_t h = coop_first_char;
    if (!squad) { ++cqsp3_squad; cqsp3_left = 3; }
    else if (cqsp3_an) { unsigned a = (cqsp3_an - 1u) % CQSP3_N; sq[0] = cqsp3_a[a].p[0]; sq[1] = cqsp3_a[a].p[1]; have = 1; }
    for (k = 0; k < n && m < CQSP4_N; ++k) { memcpy(it[m], cq7h_node[cand[k]], sizeof it[m]); node[m++] = cand[k]; }
    sv26_xyz26(h, pp);
    { uint32_t q = pmp >= 0 ? MEM32(0x41F428u + 0x1088u + 4u * (uint32_t)pmp) : 0u; if (vs_pm_ok(q)) sz = (float)(int32_t)MEM32(q + 0x68u); else pmp = -1; }
    for (t = 0; pmp >= 0 && t < 26 && m < CQSP4_N; ++t) {
        float a = (float)(sv_rand() % 6283u) * 0.001f, r, q[3], v[3], bd = 1e18f, g; int nj = -1, bad = 0;
        if (have && t < 10) { r = 3.0f + (float)(sv_rand() % 90u) * 0.1f; q[0] = sq[0] + r * cosf(a); q[1] = sq[1] + r * sinf(a); }
        else { r = 52.0f + (float)(sv_rand() % 320u) * 0.1f; q[0] = pp[0] + r * cosf(a); q[1] = pp[1] + r * sinf(a); }
        if (!sv_pm_walk25((uint32_t)pmp, q[0], q[1])) { ++tw; continue; }
        for (i = 0; i < CQ7H_N; ++i) { float d = cq29_d2(q, cq7h_node[i]); if (d < bd) { bd = d; nj = i; } }
        if (nj < 0 || bd > 70.0f * 70.0f || ((hb[0] != 0.0f || hb[1] != 0.0f) && cq29_d2(q, hb) < 900.0f)) { ++tpm; continue; }
        for (i = 0; i < cq45_npoints(); ++i) if (cq29_points[i].owner == own && cq29_d2(q, cq29_points[i].p) < 400.0f) bad = 1;
        if (bad) { ++tflag; continue; }
        g = tt_vs_ground_below(q[0], q[1], cq7h_node[nj][2] + 6.0f, 14.0f);
        if (!(g == g)) { ++tz; continue; }
        q[2] = g + 0.3f;
        for (i = 0; i < 4 && !bad; ++i) { float g2 = tt_vs_ground_below(q[0] + (i < 2 ? (i ? 1.5f : -1.5f) : 0.0f), q[1] + (i >= 2 ? (i > 2 ? 1.5f : -1.5f) : 0.0f), g + 2.0f, 4.0f); if (!(g2 == g2) || fabsf(g2 - g) > 1.3f) bad = 1; }
        if (bad) { ++tz; continue; }
        if (sv_f4h_reach(q, 0) != 1 || !sv_f4h[0].d) { ++treach; continue; }
        { uint32_t pq = sv_f4h[0].q; float s4 = (float)(int32_t)MEM32(pq + 0x68u); int W = (int)MEM32(pq + 0x70u), c = (int)floorf((q[0] - MEMF(pq + 0x48u)) / s4), rr = (int)floorf((q[1] - MEMF(pq + 0x4Cu)) / s4);
          if ((float)sv_f4h[0].d[rr * W + c] * s4 > 150.0f * 1.27f) { ++treach; continue; } }   /* (4-way steps: 1.27 of the true length on average) */
        if (cq2_player_d(q) < 48.0f) { ++tpm; continue; }
        memcpy(v, q, sizeof v); v[2] += 1.0f; if (sv26_seen(v)) { ++tseen; continue; }
        memcpy(it[m], q, sizeof q); node[m++] = -1; ++pts;
    }
    for (k = 0; k < m; ++k) { sc[k] = cqsp3_score(it[k], now, squad); if ((hb[0] != 0.0f || hb[1] != 0.0f) && cq29_d2(it[k], hb) < 48.0f * 48.0f) sc[k] -= 12.0f; }
    for (t = 0; t < 7 && t < m; ++t) { int b = -1, a; float q[3];
        for (k = 0; k < m; ++k) if (sc[k] > -1e8f && (b < 0 || sc[k] > sc[b])) b = k;
        if (b < 0) break;
        for (a = 0; a < (node[b] >= 0 ? 4 : 1); ++a) {
            if (node[b] >= 0) { float an = (float)(cqsp2_k++) * 2.39996f, rr = a == 3 ? 0.0f : 3.0f + 0.9f * (float)a; q[0] = it[b][0] + rr * cosf(an); q[1] = it[b][1] + rr * sinf(an); q[2] = it[b][2] + 0.3f; }
            else memcpy(q, it[b], sizeof q);
            if (!c34r_ground(q) || fabsf(q[2] - it[b][2]) > (node[b] >= 0 ? 4.0f : 1.5f) || cq2_player_d(q) < 45.0f || !cqsp3_free(q) || !rsok(1, "near spawn", q)) continue;
            memcpy(out, q, sizeof q);
            cqsp3_a[cqsp3_an % CQSP3_N].p[0] = q[0]; cqsp3_a[cqsp3_an % CQSP3_N].p[1] = q[1]; cqsp3_a[cqsp3_an % CQSP3_N].t = now | 1u; cqsp3_a[cqsp3_an++ % CQSP3_N].squad = cqsp3_squad;
            cqsp3_last = now; --cqsp3_left; ++done; ++cqsp2_n;
            if (node[b] >= 0) cqsp2_used[node[b]] = now | 1u;
            if (done < 300u || getenv("TT_VS_CQLOG")) tt_dbg("[CQSP4] t %u side %d squad %d man %d: %s %d at %.1f %.1f %.1f, %.1f u from a player (%d nodes, %d places, score %.0f, try %d)\n", now - cq44_start, owner, cqsp3_squad, 3 - cqsp3_left,
                node[b] >= 0 ? "node" : "place", node[b], q[0], q[1], q[2], cq2_player_d(q), n, m - n, sc[b], t);
            return 1; }
        sc[b] = -1e9f; }
    ++none; ++cqsp2_none;
    if (now - lt >= 10000u) { lt = now; tt_dbg("[CQSP4] t %u none: P1 %.1f %.1f %.1f pathmap %d cell %.0f, %d nodes %d places; so far done %u none %u places %u, refused: not walked %u, base/far %u, flag %u, floor %u, path %u, seen %u\n",
        now - cq44_start, pp[0], pp[1], pp[2], pmp, sz, n, m - n, done, none, pts, tw, tpm, tflag, tz, treach, tseen); }
    return 0;
}
static int cqsp2_spot(int owner, float *out)
{
    static int lg; int j, tier, n, cand[CQ7H_N], pmp; float pp[3]; uint32_t now = coop_now(), h = coop_first_char;
    const float *hb;
    if (!cqsp2_on() || !cq2_owner_hostile(owner) || !coop_va_ok(h, 0x500u) || (int32_t)MEM32(h + 0x2FCu) <= 0) return 0;
    sv26_xyz26(h, pp); pmp = cqpmx_pm_at(pp);
    hb = cq29_bases[cq_player_villain() ? 1 : 0];
    for (tier = 0; tier < 2; ++tier) {
        n = 0;
        for (j = 0; j < CQ7H_N; ++j) {
            float v[3], d = cq2_player_d(cq7h_node[j]);
            if (tier == 0 ? (d < 50.0f || d > 85.0f) : (d < 70.0f || d > 95.0f)) continue;
            if ((hb[0] != 0.0f || hb[1] != 0.0f) && cq29_d2(cq7h_node[j], hb) < 900.0f) continue;
            if (!cqsp3_on() && cqsp2_used[j] && now - cqsp2_used[j] < 2500u) continue;
            if (pmp >= 0 && cqpmx_pm_at(cq7h_node[j]) != pmp) continue;
            memcpy(v, cq7h_node[j], sizeof v); v[2] += 1.0f;
            if (tier == 0 && sv26_seen(v)) continue;
            cand[n++] = j;
        }
        if (n) break;
    }
    if (cqsp4_on()) return cqsp4_spot(cand, n, owner, pmp, hb, now, out);   /* (CQSP4) */
    if (!n) { ++cqsp2_none; return 0; }
    if (cqsp3_on()) { j = cqsp3_pick(cand, n, now, out); if (j < 0) { ++cqsp2_none; return 0; } }   /* (CQSP3) */
    else {
    j = cand[cqsp2_k % (uint32_t)n];
    {   float a = (float)(cqsp2_k++) * 2.39996f, q[3];
        q[0] = cq7h_node[j][0] + 3.0f * cosf(a); q[1] = cq7h_node[j][1] + 3.0f * sinf(a); q[2] = cq7h_node[j][2] + 0.3f;
        if (!c34r_ground(q) || fabsf(q[2] - cq7h_node[j][2]) > 4.0f || cq2_player_d(q) < 45.0f || !rsok(1, "near spawn", q)) {   /* (RESPAWNOK) */
            memcpy(q, cq7h_node[j], sizeof q); q[2] += 0.3f;
            if (!c34r_ground(q) || !rsok(1, "node", q)) { cqsp2_used[j] = now | 1u; ++cqsp2_none; return 0; }
        }
        memcpy(out, q, sizeof q);
    } }
    cqsp2_used[j] = now | 1u; ++cqsp2_n;
    if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQSP2] t %u spot for side %d: node %d at %.1f %.1f %.1f, %.1f u from a player (%s, %d nodes fit)\n",
        now - cq44_start, owner, j, out[0], out[1], out[2], cq2_player_d(out), tier ? "in view, far" : "unseen", n);
    return 1;
}
static void cqsp2_charge(uint32_t e, const float *p, int side, uint32_t now)
{
    static int lg; uint32_t h = cqsp2_near_player(p); float q[3];
    if (!h) return;
    q[0] = MEMF(h + 0xF0u); q[1] = MEMF(h + 0xF4u); q[2] = MEMF(h + 0xF8u);
    cq33_move(e, q);
    cq_engage(e, h, now);
    if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQSP2] t %u %08X '%s' side %d up at %.1f %.1f %.1f: runs at %s %.1f u off (%u near spawns, %u without a spot)\n",
        now - cq44_start, e, coop_nm(e), side, p[0], p[1], p[2], h == coop_p2 ? "P2" : "P1", sqrtf(cq29_d2(p, q)), cqsp2_n, cqsp2_none);
}
/* (CQFLOAT, 2026-12-20) soldiers in the air (jefes7, a playtest: "enemigos y aliados que estan en el aire"). A soldier put on a
 * node by a jump (C33A: 81F57800 and 81F55A00 at node 11, 411 -118, z -17) walked on at that height: 490 -122 and 517 -131 at
 * -15.8 for minutes, the floor there -26 to -30 (SVGR's own snaps of others at 491 -113 and 512 -129); SVGR looks only 8 u down,
 * so SVGRZ "no floor seen, height steady: kept" 77 times. A soldier off the floor 1.2 s, on a walkable cell, with a floor up to
 * 30 u below that lies within 8 u of the nearest route node's height (so never a floor under a bridge he stands on): set on it.
 * Every time it happens (no count): the glide comes back after each move. TT_VS_OLDCQFLOAT=1: as before */
static int cqfl_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQFLOAT"); return v; }
static int cqfl_drop(uint32_t e, const float *here, int sd, uint32_t now)
{
    static int lg; int j, nj = -1; float bd = 1e9f, f, g[3], top, bottom;
    if (!cq7h_on()) return 0;   /* (the route nodes are Amon Hen's) */
    for (j = 0; j < CQ7H_N; ++j) { float dx = here[0] - cq7h_node[j][0], dy = here[1] - cq7h_node[j][1], d = dx * dx + dy * dy; if (d < bd) { bd = d; nj = j; } }
    if (nj < 0 || bd > 3600.0f || vs_union_walk(here[0], here[1]) != 1) return 0;
    top = here[2] + 1.0f; bottom = here[2] - 30.0f;
    f = vs_ray(here[0], here[1], top, here[0], here[1], bottom);
    if (!(f >= 0.0f && f < 1.0f)) return 0;
    g[0] = here[0]; g[1] = here[1]; g[2] = top + (bottom - top) * f + 0.05f;
    if (here[2] - g[2] < 2.5f || fabsf(g[2] - cq7h_node[nj][2]) > 8.0f) return 0;
    cqgnd_put(e, g);
    if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQFLOAT] t %u side %d %08X at %.1f %.1f: z %.2f -> floor %.2f (%.1f u up), node %d z %.1f\n",
        now, sd, e, here[0], here[1], here[2], g[2], here[2] - g[2], nj, cq7h_node[nj][2]);
    return 1;
}
/* (CQXDV, 2026-12-22) the director only ran when player 1 was of Rohan (tt_cqx_on). As Isengard, on the same map with the same
 * flags and squads, the soldiers were walked by the older marches: Q19A i4 had 777 idle samples against 198 in r4, three
 * quarters of them attackers standing far from their flag with an order. Now it walks them there too.
 * TT_VS_OLDCQXDV=1: as before. Log [CQXDV] once a level */
static int cqx_dir_on(void)
{
    extern int tt_cqx_on(void); static int v = -1; static unsigned lv = ~0u;
    if (tt_cqx_on()) return !getenv("TT_VS_OLDCQXD");
    if (v < 0) v = !getenv("TT_VS_OLDCQXDV") && !getenv("TT_VS_OLDCQXD");
    if (!v || !cq_player_villain() || !cq44_simple() || !cq7h_on()) return 0;
    if (lv != coop_level_n) { lv = coop_level_n; tt_dbg("[CQXDV] on: Isengard's match on Amon Hen gets the soldiers' director\n"); }
    return 1;
}
/* (CQ2U) the stacked soldiers: L8_L_cq_r4 (Amon Hen, jf3x) had 2445 of its 4657 "[CQXD] fights" samples at 0.0-0.5 u, and
 * a blob of 6 (4 uruks, 2 Rohan men) stood inside one another at 520.6 -205.7 by C for 500 s, nobody hurt (a soldier has
 * ~150 hp): no blow lands on a foe at the same spot. Two soldiers under 0.8 u apart for 2 s: the later one steps 2 u away
 * (away from the other, else round), on walkable ground at his height, and is sent at his foe again.
 * TT_VS_OLDCQ2U=1: as before.
 * (CQ2F) foes too close to hit: L7_L_cq_r4 had 12 soldiers in 6 pairs 0.2-1.9 u apart at 385-428 -112..-123 from minute
 * 6 to 22, 0 deaths in those 16 minutes, while A10CM pushed ~2200 swings at 0.6-1.9 u: a blow at a body inside yours
 * misses. Two foes under 2 u apart for 2 s: the later one steps back to ~3 u (a blow's reach is 3.6 u) and is sent at
 * him again. TT_VS_OLDCQ2F=1: only the 0.8 u stacks, as CQ2U */
static void cq2u_frame(uint32_t now)
{
    static uint32_t since[COOP_MAXCHARS], tick, lv = ~0u; static int lg, moved;
    float p[COOP_MAXCHARS][3]; int sd[COOP_MAXCHARS], i, j, n;
    if (!cq2w_on() || vs_state != 0 || getenv("TT_VS_OLDCQ2U")) return;
    if (lv != coop_level_n) { lv = coop_level_n; memset(since, 0, sizeof since); }
    if (now - tick < 500u) return;
    tick = now;
    n = coop_nchars < COOP_MAXCHARS ? coop_nchars : COOP_MAXCHARS;
    for (i = 0; i < n; ++i) {
        uint32_t e = coop_chars[i];
        sd[i] = !coop_va_ok(e, 0x500u) || cq_party_actor(e) ? -1 : cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (sd[i] >= 0) sv26_xyz26(e, p[i]);
    }
    for (i = 0; i < n; ++i) {
        uint32_t e = coop_chars[i], foe; int other = -1; float dx = 0.0f, dy = 0.0f, d2f, step = 2.0f;
        int close_foes = !getenv("TT_VS_OLDCQ2F");
        if (sd[i] < 0) { since[i] = 0; continue; }
        for (j = 0; j < i; ++j) {   /* the earlier one keeps his place */
            float ex, ey, lim;
            if (sd[j] < 0 || fabsf(p[j][2] - p[i][2]) > 2.0f) continue;
            ex = p[i][0] - p[j][0]; ey = p[i][1] - p[j][1];
            if (sd[j]!=sd[i] && !getenv("TT_VS_OLDCQ19C")) {
                if (ex*ex+ey*ey<4.0f) {
                    static uint32_t said;
                    if (now-said>=5000u) { said=now; tt_dbg("[CQ19C] melee %08X vs %08X, no step back\n",e,coop_chars[j]); }
                    cq_engage(e,coop_chars[j],now);
                }
                continue;
            }
            lim = close_foes && sd[j] != sd[i] ? 4.0f : 0.64f;   /* (CQ2F) a foe: under 2 u */
            if (ex * ex + ey * ey < lim) { other = j; dx = ex; dy = ey; break; }
        }
        if (other >= 0 && sd[other] != sd[i] && close_foes) { float l0 = sqrtf(dx * dx + dy * dy); step = 3.0f - l0; if (step < 1.2f) step = 1.2f; }
        if (other < 0) { since[i] = 0; continue; }
        if (!since[i]) { since[i] = now | 1u; continue; }
        if (now - since[i] < 2000u) continue;
        {
            float l = sqrtf(dx * dx + dy * dy), a0 = l > 0.05f ? atan2f(dy, dx) : (float)i * 2.39996f, h[3];
            int k, ok = 0;
            for (k = 0; k < 8 && !ok; ++k) {
                float a = a0 + (float)((k + 1) / 2) * ((k & 1) ? 0.785398f : -0.785398f), top, bottom, fr;
                h[0] = p[i][0] + step * cosf(a); h[1] = p[i][1] + step * sinf(a);
                top = p[i][2] + 3.0f; bottom = p[i][2] - 5.0f;
                fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
                if (fr < 0.0f || fr >= 1.0f) continue;
                h[2] = top + (bottom - top) * fr + 0.05f;
                if (fabsf(h[2] - p[i][2]) > 1.8f || vs_union_walk(h[0], h[1]) != 1) continue;
                if (vs_ray(p[i][0], p[i][1], p[i][2] + 1.0f, h[0], h[1], p[i][2] + 1.0f) < 0.97f) continue;
                ok = 1;
            }
            since[i] = 0;
            if (!ok) continue;
            cqx_reseat(e, h); memcpy(p[i], h, sizeof h); ++moved;
            foe = cq_nearest(e, sd[i], &d2f);
            if (sd[other] != sd[i] && close_foes) foe = coop_chars[other], d2f = 0.0f;   /* (CQ2F) back at the same foe */
            if (foe && d2f < 400.0f) cq_engage(e, foe, now);
            if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg(sd[other] != sd[i] && close_foes ? "[CQ2F] t %u side %d %08X too close to foe %08X (side %d, %.2f u) at %.1f %.1f: stepped back to %.1f %.1f (%d so far)\n"
                : "[CQ2U] t %u side %d %08X stacked on %08X (side %d, %.2f u) at %.1f %.1f: stepped to %.1f %.1f (%d so far)\n",
                now, sd[i], e, coop_chars[other], sd[other], sqrtf(dx * dx + dy * dy), p[other][0], p[other][1], h[0], h[1], moved);
        }
    }
}
/* (CQPMX, 2026-12-20) the soldiers who never got to the flags (jefes7, a playtest: "no atacan los puntos A B o C"). Amon Hen
 * has 19 pathmaps and the game walks a soldier only inside his own (+0x2EC): the men out of Rohan's base on pathmap 3, the
 * stretch past B on 5 (P2 put back at 409 -115 "pathmap 5"), C on 6. An order to a node on another map walks nowhere, so the
 * allies sent to C at t 16 s stood at 324-440 until the stuck rescue jumped them a node on (C33A 30+ times "stuck ... next
 * node", 13-15 of 17 "elsewhere" for 85 s, C never touched till t 100 s), the villains the same way from C (node 13, 12).
 * Survival found it too (SVPMX). Now every march order (cq33_move) looks at the goal's pathmap first: on his own, as before;
 * he stands on a cell of the goal's map as well, his pathmap becomes that one; else he walks first to the nearest cell on
 * both maps (within 64 u, on the way to the goal). TT_VS_OLDCQPMX=1: as before; TT_VS_CQPMXALL=1: on every Conquest map,
 * not only Amon Hen. Log [CQPMX] (each change with TT_VS_CQLOG, a summary every 15 s) */
static unsigned cqpmx_joins, cqpmx_walks, cqpmx_noseam; static uint32_t cqpmx_log_t; static int cqpmx_lg;
static int cqpmx_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQPMX"); return v && (cq7h_on() || getenv("TT_VS_CQPMXALL")); }
static int cqpmx_pm_at(const float *q)   /* the pathmap with an open cell at q, the nearest to its height (4 u slack; -1 none) */
{
    uint32_t i; int best = -1; float bd = 1e9f;
    for (i = 0; i < 256u; ++i) {
        uint32_t m = MEM32(0x41F428u + 0x1088u + 4u * i); float d;
        if (!vs_pm_ok(m) || !sv_pm_walk25(i, q[0], q[1])) continue;
        d = q[2] < MEMF(m + 0x50) ? MEMF(m + 0x50) - q[2] : q[2] > MEMF(m + 0x60) ? q[2] - MEMF(m + 0x60) : 0.0f;
        if (d < bd) { bd = d; best = (int)i; }
    }
    return bd <= 4.0f ? best : -1;
}
/* the cell open on both maps (and a step inside the goal's) within 64 u of him that makes the shortest way him -> cell -> goal */
static int cqpmx_seam(uint32_t pe, uint32_t pg, float ex, float ey, const float *q, float *out)
{
    uint32_t m = pe < 256u ? MEM32(0x41F428u + 0x1088u + 4u * pe) : 0u; float sz, ox, oy, best = 1e30f; int c0, r0, R, st, r, c, W, H, got = 0;
    if (!vs_pm_ok(m)) return 0;
    sz = (float)(int32_t)MEM32(m + 0x68); if (!(sz > 0.0f)) return 0;
    W = (int)MEM32(m + 0x70); H = (int)MEM32(m + 0x74); ox = MEMF(m + 0x48); oy = MEMF(m + 0x4C);
    c0 = (int)floorf((ex - ox) / sz); r0 = (int)floorf((ey - oy) / sz);
    R = (int)(64.0f / sz); if (R < 2) R = 2; st = R > 40 ? R / 40 : 1;
    for (r = r0 - R; r <= r0 + R; r += st) {
        if (r < 0 || r >= H) continue;
        for (c = c0 - R; c <= c0 + R; c += st) {
            float x, y, d1, d2;
            if (c < 0 || c >= W) continue;
            x = ox + ((float)c + 0.5f) * sz; y = oy + ((float)r + 0.5f) * sz;
            d1 = (x - ex) * (x - ex) + (y - ey) * (y - ey);
            if (d1 > 4096.0f || !sv_pm_walk25(pe, x, y) || !sv_pm_walk25(pg, x, y)) continue;
            if (!sv_pm_walk25(pg, x + sz, y) || !sv_pm_walk25(pg, x - sz, y) || !sv_pm_walk25(pg, x, y + sz) || !sv_pm_walk25(pg, x, y - sz)) continue;
            d1 = sqrtf(d1); d2 = sqrtf((x - q[0]) * (x - q[0]) + (y - q[1]) * (y - q[1]));
            if (d1 + d2 < best) { best = d1 + d2; out[0] = x; out[1] = y; got = 1; }
        }
    }
    return got;
}
static int cqpmx_fix(uint32_t e, const float *p, float *out)   /* 1: walk to out (a seam) instead of p; 2: now on the goal's map */
{
    uint32_t pe = MEM32(e + 0x2ECu), now = coop_now(); int pg, lg; float ex = MEMF(e + 0xF0u), ey = MEMF(e + 0xF4u), ez = MEMF(e + 0xF8u);
    if (!cqpmx_on() || pe >= 256u || !(ex == ex && ey == ey && ez == ez) || !(p[0] == p[0] && p[1] == p[1] && p[2] == p[2])) return 0;
    if (now - cqpmx_log_t >= 15000u && cqpmx_joins + cqpmx_walks + cqpmx_noseam) { cqpmx_log_t = now;
        tt_dbg("[CQPMX] t %u onto the goal's pathmap %u, walks to a seam %u, no seam %u\n", now, cqpmx_joins, cqpmx_walks, cqpmx_noseam); }
    if (sv_pm_walk25(pe, p[0], p[1]) && svpmx_zok(pe, p[2])) return 0;   /* the goal on his own map */
    pg = cqpmx_pm_at(p);
    if (pg < 0 || (uint32_t)pg == pe) return 0;
    lg = cqpmx_lg < 60 || getenv("TT_VS_CQLOG");
    if (sv_pm_walk25((uint32_t)pg, ex, ey) && svpmx_zok((uint32_t)pg, ez)) {   /* he stands on the goal's map too: onto it */
        MEM32(e + 0x2ECu) = (uint32_t)pg; ++cqpmx_joins;
        if (lg) { ++cqpmx_lg; tt_dbg("[CQPMX] t %u %08X at %.1f %.1f: pathmap %u -> %u (the goal's, %.1f %.1f)\n", now, e, ex, ey, pe, pg, p[0], p[1]); }
        return 2;
    }
    if (!cqpmx_seam(pe, (uint32_t)pg, ex, ey, p, out)) {
        ++cqpmx_noseam;
        if (lg) { ++cqpmx_lg; tt_dbg("[CQPMX] t %u %08X at %.1f %.1f pathmap %u: no cell on %d within 64 u (goal %.1f %.1f)\n", now, e, ex, ey, pe, pg, p[0], p[1]); }
        return 0;
    }
    out[2] = ez; ++cqpmx_walks;
    if (lg) { ++cqpmx_lg; tt_dbg("[CQPMX] t %u %08X at %.1f %.1f pathmap %u: walks to the seam with %d at %.1f %.1f (goal %.1f %.1f)\n", now, e, ex, ey, pe, pg, out[0], out[1], p[0], p[1]); }
    return 1;
}
static int cq33_move(uint32_t e, const float *p)
{
    if (!cqx_dir_calling && cqx_dir_on() && !cq_party_actor(e) && e != coop_first_char && e != coop_p2) return 1;   /* (CQXD) */
    uint32_t c = MEM32(e + 0x494u), in8 = 8u;
    uint32_t mv[9] = { 0, 0, 0, 0, 0, 0x40000000u, 0, 1u, 0 };
    int simple = cq44_simple() && !getenv("TT_VS_OLDCQ14O");
    int keep = simple || (!getenv("TT_VS_OLDCQ14O") && !getenv("TT_VS_OLDIA1"));   /* (IA1) every Conquest, not only the simple one */
    p = ia5_spot(e, ia3_goal(p));   /* (IA3) a capture centre -> its two-way approach cell; (IA5) one spot per soldier */
    if (cq_party_actor(e)) return 0;
    if (ia_cq_hold(e)) return 1;   /* (IA4) an archer shooting, (IA7) a bomber on its job */
    if (!cq_alive(e) || !coop_va_ok(c, 0x240u)
        || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) { cq48_move_record(e, 0); return 0; }
    {   /* (CQPMX) the goal on another pathmap: onto it (and a fresh order), or first to the seam */
        static float cqpmx_p[3]; int f = cqpmx_fix(e, p, cqpmx_p);
        if (f == 1) p = cqpmx_p; else if (f == 2) keep = keep ? 2 : 0;
    }
    float detour[3]; int det=cq19_detour(e,p,detour);
    if (det<0) return 0;
    if (det>0) p=detour;
    /* (W10HUB) a man stuck in state 10 of the Uruk graph is not "already on that move": the wake below must run */
    if (keep == 1 && !ia2_recent(e, coop_now()) && !(w10h_on() && (MEM32(c + 0x58u) == 10u || MEM32(c + 0x58u) == 9u) && w10h_uruk(c)) && cq14o_same_move(e, c, p, coop_now())) {
        static uint32_t lt14o;
        cqmr_goal(e, c, p, coop_now());   /* (CQMARCH) */
        if (getenv("TT_VS_CQLOG") && coop_now() - lt14o >= 1000u) { lt14o = coop_now(); tt_dbg("[CQ14O] t %u actor %08X keeps move to %.2f %.2f %.2f\n",
            coop_now(), e, p[0], p[1], p[2]); }
        return 1;
    }
    /* (CQW10ALL, J35 2026-12-21) CQXW10's wake on every Conquest map, not only inside Amon Hen's director: on the Breached
     * Wall (j35_cq_r10) the marches to A were accepted (CQ46 assign A 6-7) but the Uruk-hai stood 100-200 s around B, and
     * 182 of the 295 "still 8 s" CQVIA samples were brain state 10 (r4 229/324, i4 408/566). State 10 of the Uruk graph
     * (28 states) has no way back to a march; input 5 takes it to the hub, 6 keeps it there. TT_VS_OLDCQW10ALL=1: as before */
    if (!getenv("TT_VS_OLDCQW10ALL") && (MEM32(c + 0x58u) == 10u || MEM32(c + 0x58u) == 9u)
        && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) == 28u) {
        static unsigned w10n; static uint32_t w10t; uint32_t in5 = 5u, in6 = 6u, s0 = MEM32(c + 0x58u);
        tt_gcall(0x00055C70u, c + 0x20u, 1, &in5); tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); ++w10n;
        w10h_note(e, c, p, 0u, coop_now());   /* (W10HUB) held on the hub and marched from it, versus_aim.inc */
        if (w10n <= 40u || coop_now() - w10t >= 10000u) { w10t = coop_now();
            tt_dbg("[CQW10ALL] t %u %08X state %u -> %u before the march to %.1f %.1f (n %u)\n", coop_now(), e, s0, MEM32(c + 0x58u), p[0], p[1], w10n); }
    }
    memcpy(mv, p, 3u * sizeof(float));
    tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
    tt_gcall(0x00053CC0u, c, 9, mv);
    if (getenv("TT_VS_CQLOG") && cq7h_on()) f1a_order(e, p, c);
    cqmr_goal(e, c, p, coop_now());   /* (CQMARCH) */
    if (keep) {
        uint32_t order = MEM32(c + 8u);
        int queued = cq14o_native_move(e, c, order);
        cq48_move_record(e, simple ? queued : 1);
        cq14o_move_store(e, order, p);
        if (!queued && getenv("TT_VS_CQLOG")) tt_dbg("[CQ14O] t %u actor %08X native move rejected, order %08X\n",
            coop_now(), e, order);
        return simple ? queued : 1;
    }
    cq48_move_record(e, 1);
    return 1;
}

/* B27 side numbering: 0 villains, 1 allies. */
static int cq33_pushing(uint32_t e, uint32_t now)
{
    int side, i;
    if (!cq29_enabled || now - cq33_push >= 4000u) return 0;
    for (side = 0; side < 2; ++side)
        for (i = 0; i < cq33_nmarch[side]; ++i)
            if (cq33_march[side][i] == e) return 1;
    return 0;
}

/* (A10CM) Conquest melee stand-off: CQ14N hands a soldier its rival within 6.5 u with a clear line and cq_engage
 * re-sends the chase, but nothing ever asks it to swing (Survival has F4C/G7S for that, Conquest had nothing).
 * The shield orcs stop at 4.5-4.7 u and wait (bots g7s_cqi10: [CQ14N] melee at 4.55-4.69 u, player 1 hit 0
 * times; cqr10 0/0/2/3/8). After 1.5 s in contact without swinging, push the graph's attack edge (0x14, the
 * same input F4C/G7S/G8R use) with the rival as attack target. At most 2 swing at one soldier; at player 1,
 * 1/2/3 by the menu difficulty, one push every 1000/700/500 ms. Archers are left to IA4.
 * TT_VS_OLDA10CM=1: no push, as g8s. */
static struct { uint32_t e, rival, t0, push, seen; } a10cm_tab[COOP_MAXCHARS];
static uint32_t a10cm_p1_t;
static int a10cm_busy(uint32_t rival, int side)
{
    int i, n = 0;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t f = coop_chars[i], c;
        if (!cq_soldier(f, side)) continue;
        c = MEM32(f + 0x494u);
        if (!coop_va_ok(c, 0x240u) || (MEM32(c + 0x98u) != rival && MEM32(c + 0xA0u) != rival)) continue;
        if (MEM32(c + 0x108u) == 0u && MEM32(c + 0x58u) != 4u) continue;   /* (F4E) state 4: attacking */
        if (cq_distance2(f, rival) < 49.0f) ++n;
    }
    return n;
}
static void a10cm_swing(uint32_t e, uint32_t rival, int i, int side, uint32_t now)
{
    extern int tt_vs_mode_diff42(int mode);
    uint32_t c, gap; int cap, diff, p1 = rival == coop_first_char; const char *s;
    if (getenv("TT_VS_OLDA10CM") || !cq43_solo() || i < 0 || i >= COOP_MAXCHARS || ia4_archer(e)) return;
    if (p1 && cqth_on()) return;   /* (CQTHREAT) the blows at player 1 are cqth_frame's, every frame */
    c = MEM32(e + 0x494u);
    if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & (0x60000u | 0x8000u))) return;
    if (a10cm_tab[i].e != e || a10cm_tab[i].rival != rival || now - a10cm_tab[i].seen > 1000u) {   /* new pair, or contact lost a while */
        a10cm_tab[i].e = e; a10cm_tab[i].rival = rival; a10cm_tab[i].t0 = a10cm_tab[i].seen = now | 1u; a10cm_tab[i].push = 0;
        return;
    }
    a10cm_tab[i].seen = now | 1u;
    if (ords_blow(e, c, 1, now)) { a10cm_tab[i].t0 = now | 1u; return; }   /* swinging: the clock starts again */
    if (now - a10cm_tab[i].t0 < 1500u || (a10cm_tab[i].push && now - a10cm_tab[i].push < 1800u)) return;
    if (MEM32(c + 0x98u) != rival) return;   /* cq_engage's 0x53F20 has not taken yet */
    s = getenv("TT_VS_CQDIFF"); diff = s ? atoi(s) : tt_vs_mode_diff42(3);
    if (diff < 0 || diff > 2) diff = 1;
    cap = p1 ? 1 + diff : 2;
    gap = diff == 0 ? 1000u : diff == 2 ? 500u : 700u;
    if (p1 && a10cm_p1_t && now - a10cm_p1_t < gap) return;
    if (a10cm_busy(rival, side) >= cap) return;
    { uint32_t in = 0x14u; MEM32(c + 0xA0u) = rival; tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
    a10cm_tab[i].push = a10cm_tab[i].t0 = now | 1u;
    if (p1) a10cm_p1_t = now | 1u;
    { static unsigned n; if (n++ < 40u || !(n % 200u)) tt_dbg("[A10CM] t %u side %d %08X swings at %08X%s from %.2f u (cap %d, n %u)\n",
        now, side, e, rival, p1 ? " (player 1)" : "", sqrtf(cq_distance2(e, rival)), cap, n); }
}

/* (CQTHREAT, 2026-12-20) the enemies were no threat (jefes7, a playtest: "los enemigos no representan NINGUNA AMENAZA").
 * The log of that Conquest match: the nearest enemy stood 4.4-4.6 u from player 1 for minutes ([COOPNEAR] 4.5 again and
 * again), 2-5 of them aiming at him, and he was hit 8 times in the whole match ([COOPEAGGRO] hits 28 -> 36). A blow
 * reaches 3.6 u; the chase stops the shield orcs at 4.5. The only push to swing (A10CM) ran in cq_frame's once-a-second
 * pass, after 1.5 s of contact and 1.8 s between pushes, from where it stood: one swing every 4 s per orc, at the air.
 * Now, every frame, for player 1's foes within 9 u, on his height (3 u), aiming at him, not swinging:
 *   - 3.3-6 u off and standing there 0.6 s: they step in at 3 u/s (on the floor, no wall between, at most 2.5 u a go);
 *   - within 3.6 u: the one who waited longest swings (the graph's attack edge and the forced blow, as Survival's SVDIR),
 *     past his patience (2.6/1.9/1.3 s), one turn every 900/600/380 ms, under 2/3/4 swinging at once (menu difficulty).
 * His blows on player 1 count 55/75/95 % (was 60, cq_class_damage0). [CQTHREAT] in the log every 10 s.
 * TT_VS_OLDCQTHREAT=1: as before (A10CM's push at him) */
static struct { uint32_t e, act, near_t; float moved; } cqth_tab[COOP_MAXCHARS];
static uint32_t cqth_turn, cqth_prev, cqth_log_t; static unsigned cqth_swings, cqth_steps, cqth_blocked; static float cqth_near = 99.0f;
static void cqth_step(uint32_t e, const float *pp, float d, uint32_t dt, int i)
{
    float h[3], n[3], st = 3.0f * (float)dt / 1000.0f, f0, f1, g0, g1;
    h[0] = MEMF(e + 0xF0u); h[1] = MEMF(e + 0xF4u); h[2] = MEMF(e + 0xF8u);
    if (st > d - 3.2f) st = d - 3.2f;
    if (st <= 0.0f) return;
    n[0] = h[0] + (pp[0] - h[0]) / d * st; n[1] = h[1] + (pp[1] - h[1]) / d * st;
    if (vs_union_walk(n[0], n[1]) != 1 || zona_reject(n[0], n[1], h[2])) { ++cqth_blocked; cqth_tab[i].moved = 9.0f; return; }   /* (ZONA) */
    f0 = vs_ray(h[0], h[1], h[2] + 1.5f, h[0], h[1], h[2] - 2.5f);
    f1 = vs_ray(n[0], n[1], h[2] + 1.5f, n[0], n[1], h[2] - 2.5f);
    if (!(f0 >= 0.0f && f0 < 1.0f && f1 >= 0.0f && f1 < 1.0f)) { ++cqth_blocked; cqth_tab[i].moved = 9.0f; return; }
    g0 = h[2] + 1.5f - 4.0f * f0; g1 = h[2] + 1.5f - 4.0f * f1;
    if (fabsf(g1 - g0) > 0.6f || vs_ray(h[0], h[1], h[2] + 1.0f, n[0], n[1], h[2] + 1.0f) < 0.97f) { ++cqth_blocked; cqth_tab[i].moved = 9.0f; return; }
    n[2] = h[2] + (g1 - g0);
    MEMF(e + 0xF0u) = n[0]; MEMF(e + 0xF4u) = n[1]; MEMF(e + 0xF8u) = n[2];
    MEMF(e + 0x90u) = n[0]; MEMF(e + 0x94u) = n[1];   /* (as vs_push) */
    cqth_tab[i].moved += st;
    if (cqth_tab[i].moved >= 0.75f && cqth_tab[i].moved - st < 0.75f) ++cqth_steps;
}
static void cqth_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char, dt, pat, gap, bw = 0, bc = 0, kc = 0; int i, side, diff, cap, busy = 0, best = -1, bk = -1; float pp[3], reach2 = 12.96f; static uint32_t cqbk_t, far_t; static unsigned cqbk_n;
    if (!cqth_on() || !cq43_solo()) return;
    dt = now - cqth_prev; cqth_prev = now; if (dt > 100u) dt = 100u;
    if (coop_down[0] || vs_fell[0] || !cq_alive(p1)) return;
    side = cq_player_villain(); diff = cqth_diff();
    cap = 2 + diff; pat = diff == 0 ? 2600u : diff == 2 ? 1300u : 1900u; gap = diff == 0 ? 900u : diff == 2 ? 380u : 600u;
    pp[0] = MEMF(p1 + 0xF0u); pp[1] = MEMF(p1 + 0xF4u); pp[2] = MEMF(p1 + 0xF8u);
    if (ct_on(1) && now - far_t >= 1200u) reach2 = CT_REACH * CT_REACH;   /* (CQCONTACT) he closes in during the blow */
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], c; float d2;
        if (!cq_soldier(e, side) || ia4_archer(e)) continue;
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) continue;
        if (cqth_tab[i].e != e) { cqth_tab[i].e = e; cqth_tab[i].act = now; cqth_tab[i].near_t = 0; cqth_tab[i].moved = 0.0f; }
        d2 = cq_distance2(e, p1);
        if (d2 < cqth_near * cqth_near) cqth_near = sqrtf(d2);
        if (d2 >= 81.0f || fabsf(MEMF(e + 0xF8u) - pp[2]) > 3.0f || MEM32(c + 0x98u) != p1) { cqth_tab[i].near_t = 0; cqth_tab[i].moved = 0.0f; continue; }
        if (ords_blow(e, c, 1, now)) { cqth_tab[i].act = now; ++busy; continue; }   /* swinging now (ORDSTALE) */
        if (MEM32(c) & 0x68000u) continue;
        if (!getenv("TT_VS_OLDCQBSWING") && !jf_boss_can_swing(e)) { cqth_tab[i].act = now; continue; }   /* (CQBSWING, 2026-12-20) the boss in
            * his roar, stun or one of his own clips (anim_jefes): no step in and no forced blow, as Survival's SVBOSSATK; anyone else: 1 */
        if (!cqth_tab[i].near_t) cqth_tab[i].near_t = now | 1u;
        if (d2 > 10.9f && d2 < 36.0f && now - cqth_tab[i].near_t >= 600u && cqth_tab[i].moved < 2.5f) cqth_step(e, pp, sqrtf(d2), dt, i);
        else if (d2 <= 12.96f && (best < 0 || now - cqth_tab[i].act > bw)) { best = i; bw = now - cqth_tab[i].act; bc = c; }
        if (d2 > 12.96f && d2 <= reach2 && cqth_tab[i].moved < 9.0f && (best < 0 || now - cqth_tab[i].act > bw)) { best = i; bw = now - cqth_tab[i].act; bc = c; }
        if (d2 <= 12.96f && bk < 0 && now - cqth_tab[i].act >= 700u && aim_on() && !getenv("TT_VS_OLDCQBACK") && aim_behind(p1, e)) { bk = i; kc = c; }
    }
    /* (CQBACK, 2026-12-21) a foe in player 1's back arc within 3.6 u swings past the turn-taking (once every 2 s, cap + 1 at most):
     * "esta el enemigo detras tuyo y no se entera". TT_VS_OLDCQBACK=1: off */
    if (bk >= 0 && now - cqbk_t >= 2000u && busy <= cap) {
        cqbk_t = now; best = bk; bc = kc; bw = pat; cqth_turn = now - gap; busy = 0; ++aim_backs;
        if (cqbk_n++ < 40u || getenv("TT_VS_CQLOG")) tt_dbg("[CQBACK] t %u %08X behind player 1 at %.1f u: swings\n", now, coop_chars[bk], sqrtf(cq_distance2(coop_chars[bk], p1)));
    }
    if (best >= 0 && bw >= pat && now - cqth_turn >= gap && busy < cap) {
        uint32_t e = coop_chars[best], in = 0x14u, ty = cqth_swings & 1u;
        MEM32(bc + 0xA0u) = p1; if (aim_on()) { aim_turn(e, p1, 1000u, 1000.0f); ++aim_snaps; }   /* (AIM) faces him as the blow starts */
        ct_blow(e, p1, now, 1); if (cq_distance2(e, p1) > 12.96f) { far_t = now; ++ct_far[1]; }   /* (CQCONTACT) */
        tt_gcall(0x00055C70u, bc + 0x20u, 1, &in);
        tt_gcall(0x00080410u, e, 1, &ty);
        cqth_turn = now | 1u; cqth_tab[best].act = now; ++cqth_swings;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQTHREAT] t %u %08X swings at player 1 from %.2f u (waited %u ms, %d swinging)\n", now, e, sqrtf(cq_distance2(e, p1)), bw, busy);
    }
    if (now - cqth_log_t >= 10000u) {
        cqth_log_t = now;
        tt_dbg("[CQTHREAT] t %u swings %u, steps in %u, steps blocked %u, nearest foe %.1f u, diff %d, hp %d/%d\n",
            now, cqth_swings, cqth_steps, cqth_blocked, cqth_near, diff, (int32_t)MEM32(p1 + 0x2FCu), (int32_t)MEM32(p1 + 0x300u));
        cqth_near = 99.0f;
    }
}

/* (CQAIM, 2026-12-21) every frame, a soldier whose target (a soldier or player 1) is within 5.5 u (archers 25 u) turns to him at
 * about 400 deg/s, 520 in the first quarter second of a swing. (CQSENSE) four times a second, a foe of player 1 within 4.5 u
 * of him, not swinging, busy with someone 2 u farther (or nobody), turns on player 1 -- he no longer fights a soldier while
 * the player stands at his back. TT_VS_OLDAIM=1 / TT_VS_OLDCQSENSE=1: off */
static int cq14n_clear_melee(uint32_t actor, uint32_t rival);
static void cqaim_frame(uint32_t now)
{
    static uint32_t prev, st_t, sw_e[COOP_MAXCHARS], sw_t[COOP_MAXCHARS], pm[3]; static signed char sdv[COOP_MAXCHARS]; static unsigned cqfoe_n, cqansw_n;
    uint32_t dt, p1 = coop_first_char; int i, j, k, sense, pside, tick, s2, foe, np = 0, pon[3] = { 0, 0, 0 }, cap;
    w10h_frame(now);   /* (W10HUB) the woken Uruk held on the hub, versus_aim.inc */
    if (!aim_on()) return;
    dt = now - prev; prev = now; if (dt > 100u) dt = 100u;
    if (!dt) return;
    aim_log(now);
    tick = !getenv("TT_VS_OLDCQSENSE") && now - st_t >= 250u;
    if (tick) st_t = now;
    sense = tick && cq_alive(p1) && !coop_down[0] && !vs_fell[0];
    pside = cq_player_villain();
    /* (CQSENSE2) CQSENSE knew only player 1: the bots of the party (vs_twin_of 2/3) were hit from behind by foes
     * busy elsewhere just the same, and every foe within 4.5 u of player 1 dropped his fight to go at him (eight round him while
     * his soldiers stood idle). Now each of the party (player 1 too, while up) draws the foes at hand, each foe the nearest of
     * them, and no more than 3 + the difficulty go at one of them at once (the turn-taking cap + 1); one already on him stays.
     * (CQFOE) four times a second a soldier of either side whose foe within 3.2 u has him as target (hitting him
     * from behind, say) while he is busy with someone 2 u farther (or nobody; not while on one of the party) turns on that foe.
     * TT_VS_OLDCQSENSE2=1 / TT_VS_OLDCQFOE=1: as jefes33. Log [CQSENSE2] [CQFOE] */
    s2 = tick && !getenv("TT_VS_OLDCQSENSE2");
    foe = tick && !getenv("TT_VS_OLDCQFOE");
    cap = 3 + cqth_diff();
    if (s2) for (k = 0; k < 3; ++k) { uint32_t m = k == 0 ? p1 : vs_twin_of(k + 1);
        if (m < 0x10000u || !cq_alive(m)) continue;
        if (k == 0 ? (coop_down[0] || vs_fell[0]) : !cq_party_actor(m)) continue;
        for (j = 0; j < np && pm[j] != m; ++j) {}
        if (j < np) continue;
        pm[np++] = m; }
    if (s2 || foe) for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {   /* the sides once; who goes at each of the party now */
        uint32_t e = coop_chars[i], c; int sd = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        sdv[i] = (signed char)sd;
        if (sd != pside || !np) continue;
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) continue;
        for (j = 0; j < np; ++j) if (MEM32(c + 0x98u) == pm[j] && cq_distance2(e, pm[j]) < 36.0f) ++pon[j]; }
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], c, t, st; float dx, dy, d2, lim; int sd = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1, turned = 0;
        if (sd < 0 || cq_party_actor(e) || !cq_alive(e) || coop_is_lurtz(e) || coop_boss_kind(e)) { sw_e[i] = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) continue;
        st = MEM32(e + 0x408u); if (st >= 0xDu && st <= 0x14u) continue;
        t = MEM32(c + 0x98u);
        if (s2) {   /* (CQSENSE2) */
            if (np > 0 && sd == pside && !ords_blow(e, c, 0, now)) {
                int bj = -1; float bdp = 20.25f;
                for (j = 0; j < np; ++j) { float dp;
                    if (pon[j] >= cap && t != pm[j]) continue;
                    dp = cq_distance2(e, pm[j]);
                    if (dp < bdp && fabsf(MEMF(e + 0xF8u) - MEMF(pm[j] + 0xF8u)) < 2.5f) { bdp = dp; bj = j; } }
                if (bj >= 0 && t != pm[bj]) {
                    uint32_t m = pm[bj]; float dpp = sqrtf(bdp) + 2.0f;
                    if ((t < 0x10000u || t == e || !cq_alive(t) || cq_distance2(e, t) > dpp * dpp) && cq14n_clear_melee(e, m) && cq_engage(e, m, now)) {
                        for (j = 0; j < np; ++j) if (pm[j] == t && pon[j] > 0) --pon[j];
                        ++pon[bj]; t = m; turned = 1;
                        if (aim_senses++ < 40u || getenv("TT_VS_CQLOG")) tt_dbg("[CQSENSE2] t %u %08X %.1f u from %s%s: turns on him (%d on him, cap %d)\n", now, e, sqrtf(bdp),
                            m == p1 ? "player 1" : "a party bot", aim_behind(m, e) ? " (at his back)" : "", pon[bj], cap);
                    }
                }
            }
        }
        else if (sense && sd == pside && !ords_blow(e, c, 0, now) && t != p1) {
            float dp = cq_distance2(e, p1);
            if (dp < 20.25f && fabsf(MEMF(e + 0xF8u) - MEMF(p1 + 0xF8u)) < 2.5f) {
                float dpp = sqrtf(dp) + 2.0f;
                if ((t < 0x10000u || t == e || !cq_alive(t) || cq_distance2(e, t) > dpp * dpp) && cq14n_clear_melee(e, p1) && cq_engage(e, p1, now)) {
                    t = p1; turned = 1;
                    if (aim_senses++ < 40u || getenv("TT_VS_CQLOG")) tt_dbg("[CQSENSE] t %u %08X %.1f u from player 1%s: turns on him\n", now, e, sqrtf(dp), aim_behind(p1, e) ? " (at his back)" : "");
                }
            }
        }
        /* (CQANSWER, jefes43 t27) those sent at player 1 (all the near spawns) never answered a soldier hitting them: the rule
         * above left them out. Now they do while the player is over 5 u away, from 3.8 u. TT_VS_OLDCQANSWER=1 */
        int ans = (t == p1 || cq_party_actor(t)); static int answ = -1;
        if (answ < 0) { answ = !getenv("TT_VS_OLDCQANSWER"); tt_dbg("[CQANSWER] %s\n", answ ? "on: men on their way to the player answer who hits them" : "off (TT_VS_OLDCQANSWER)"); }
        if (foe && !turned && !ords_blow(e, c, 0, now) && (!ans || (answ && coop_va_ok(t, 0x500u) && cq_distance2(e, t) > 25.0f))) {   /* (CQFOE) */
            int bf = -1; float bfd = ans ? 14.44f : 10.24f;
            for (j = 0; j < coop_nchars && j < COOP_MAXCHARS; ++j) { uint32_t f = coop_chars[j], cf; float df;
                if (f == e || sdv[j] < 0 || sdv[j] == sd) continue;
                cf = MEM32(f + 0x494u);
                if (!coop_va_ok(cf, 0x240u) || MEM32(cf + 4u) != f || MEM32(cf + 0x98u) != e) continue;
                df = cq_distance2(e, f);
                if (df < bfd && fabsf(MEMF(e + 0xF8u) - MEMF(f + 0xF8u)) < 2.5f) { bfd = df; bf = j; } }
            if (bf >= 0 && coop_chars[bf] != t) {
                uint32_t f = coop_chars[bf]; float dff = sqrtf(bfd) + 2.0f;
                if ((t < 0x10000u || t == e || !cq_alive(t) || cq_distance2(e, t) > dff * dff) && cq14n_clear_melee(e, f) && cq_engage(e, f, now)) {
                    t = f; if (ans) ++cqansw_n;
                    if (cqfoe_n++ < 40u || getenv("TT_VS_CQLOG")) tt_dbg("[CQFOE] t %u %08X (side %d) hit at by %08X %.1f u off%s: turns on him (n %u, answers %u)\n", now, e, sd, f, sqrtf(bfd),
                        aim_behind(e, f) ? " from behind" : "", cqfoe_n, cqansw_n);
                }
            }
        }
        if (t < 0x10000u || t == e || !cq_alive(t)) { sw_e[i] = 0; continue; }
        dx = MEMF(t + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(t + 0xF4u) - MEMF(e + 0xF4u); d2 = dx * dx + dy * dy;
        lim = ia4_archer(e) ? 625.0f : 30.25f;
        if (d2 > lim || fabsf(MEMF(t + 0xF8u) - MEMF(e + 0xF8u)) > 2.5f) { sw_e[i] = 0; continue; }
        if (MEM8(e + 0x466u)) { if (sw_e[i] != e) { sw_e[i] = e; sw_t[i] = now; } if (now - sw_t[i] > 250u) continue; aim_turn(e, t, dt, 9.0f); }
        else { sw_e[i] = 0; aim_turn(e, t, dt, 7.0f); }
        ++aim_turns;
    }
}

/* CQ14N: a reachable rival in melee range takes priority over march orders. */
static int cq14n_clear_melee(uint32_t actor, uint32_t rival)
{
    float a[3], b[3];
    sv26_xyz26(actor, a);
    sv26_xyz26(rival, b);
    if (fabsf(a[2] - b[2]) >= 2.8f) return 0;
    return vs_ray(a[0], a[1], a[2] + 1.5f, b[0], b[1], b[2] + 1.5f) >= 0.95f;
}

static uint32_t cq14n_contact(uint32_t actor, int side)
{
    uint32_t best = 0;
    float nearest = 42.25f;
    int i;
    if (!getenv("TT_VS_OLDCQ19A") && !coop_boss_kind(actor) && !coop_is_lurtz(actor)) {
        float limit=144.001f;
        for (i=0;i<coop_nchars;++i) {
            uint32_t r=coop_chars[i]; float d;
            if (r==actor || !cq_soldier(r,!side) || cq_party_actor(r)) continue;
            d=cq_distance2(actor,r);
            if (d<limit && cq14n_clear_melee(actor,r)) { best=r; limit=d; }
        }
        if (best) return best;
    }
    if (!cq44_simple() || getenv("TT_VS_OLDCQ14N")) return 0;
    for (i = -1; i < coop_nchars; ++i) {
        uint32_t rival = i < 0 ? coop_first_char : coop_chars[i];
        float distance;
        if (i < 0) {
            if (side != cq_player_villain() || coop_down[0] || vs_fell[0] || !cq_alive(rival)) continue;
        } else if (!cq_soldier(rival, !side)) continue;
        distance = cq_distance2(actor, rival);
        if (distance < nearest && cq14n_clear_melee(actor, rival)) {
            nearest = distance;
            best = rival;
        }
    }
    return best;
}

#include "versus_cqflank.inc"   /* (CQFLANK) second routes and flag defenders on the walked graphs */
#include "versus_cqroles.inc"   /* (CQROLES) archer posts, retreat of the wounded, the captain's group */
/* CQ14AE: the periodic march refresh respects a later assignment
 * from the hunter, escort, counterattack or held-reinforcement logic. */
static int cq14ae_other_order(uint32_t actor, uint32_t now)
{
    return cq_party_actor(actor) || cqw_held(actor, now) || cqd_hunting(actor, now) ||
        cq10b_follows(actor, now) || cq10e_is(actor, now) || cqf_defending(actor, now) || cqr_busy(actor, now);
}
#include "versus_cqmind.inc"   /* (CQMIND23) individual minds, unstacking and tough soldiers */
#include "versus_cqduel.inc"   /* (CQDUEL/CQHITFIX/CQPERSON, jefes25) soldier against soldier, every frame */
#include "versus_cqmarch.inc"   /* (CQMARCH, jefes43) a stuck march goes round the obstacle, every frame */

static void cq33_frame(uint32_t now, int reinf_ms)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    const char *s;
    int i, side, alive = 0, taken = 0;
    ia2_tick(now); ia_cq_tick(now);   /* (IA2) (IA6) (IA7) (IA8) */
    {   /* (CQX) Amon Hen's Rohan soldiers (Uruk-hai copies): kept on Rohan's side, role 2 and the allies' mask */
        extern int tt_cqx_soldier(uint32_t e); static int lg;
        for (i = 0; i < coop_nchars; ++i) { uint32_t e = coop_chars[i];
            if (!coop_va_ok(e, 0x500u) || !tt_cqx_soldier(e) || (MEM32(e + 0x114u) == 2u && MEM32(e + 0x3A4u) == 0xAu)) continue;
            if (lg++ < 20) tt_dbg("[CQX] soldier %08X back to Rohan: role %u mask %08X\n", e, MEM32(e + 0x114u), MEM32(e + 0x3A4u));
            MEM32(e + 0x114u) = 2u; MEM32(e + 0x3A4u) = 0xAu; }
    }
    if (!cq_on() || !cq29_enabled || cq29_winner) return;
    if (!cq33_ready) {
        cq48_hole_allies();
        for (i = 0; i < coop_nchars && cq33_nallies < COOP_MAXCHARS; ++i) {
            uint32_t e = coop_chars[i];
            int j;
            if (e == coop_first_char || e == coop_p2 || cq_party_actor(e) || e < 0x10000u
                || !coop_va_ok(e, 0x500u)
                || (MEM32(e + 0x114u) != 2u && MEM32(e + 0x114u) != 23u)) continue;
            for (j = 0; j < cq33_nallies && cq33_allies[j].actor != e; ++j) {}
            if (j < cq33_nallies) continue;
            cq33_allies[j].actor = e; cq33_allies[j].name = MEM32(e + 0x18u);
            cq33_allies[j].hp = (int32_t)MEM32(e + 0x300u);
            ++cq33_nallies;
            alive += cq_soldier(e, 1);
        }
        s = getenv("TT_VS_CQACAP"); cq33_acap = s ? atoi(s) : alive;
        if (!s && cq_hole_on() && !getenv("TT_VS_OLDG5B")) {   /* (G5B) the Breached Wall's G5 men: copies of a level orc that
             * starts out of play, so only one counted alive and the cap stayed 1 (one ally on the field, the rest never came);
             * the cap is the men made, and the reinforcements bring the others in; TT_VS_OLDG5B=1: as before */
            extern int tt_cqx_soldier(uint32_t e); int made = 0;
            for (i = 0; i < cq33_nallies; ++i) { uint32_t e = cq33_allies[i].actor;
                if (!tt_cqx_soldier(e)) continue; ++made;
                if (!cq_alive(e)) tt_dbg("[G5B] man %08X out at start: hp %d/%d +49C %08X +110 %08X\n", e,
                    (int32_t)MEM32(e + 0x2FCu), (int32_t)MEM32(e + 0x300u), MEM32(e + 0x49Cu), MEM32(e + 0x110u)); }
            if (made > cq33_acap) { tt_dbg("[G5B] ally cap %d -> %d (the men made)\n", cq33_acap, made); cq33_acap = made; }
        }
        if (cq33_acap < 0) cq33_acap = 0;
        cq33_acap = cq10v10_ally_cap(cq33_acap, cq33_nallies);   /* (CQ10V10) */
        if (cq33_acap > COOP_MAXCHARS) cq33_acap = COOP_MAXCHARS;
        cq33_ready = 1;
        tt_dbg("[CQ] allies start %d roster %d cap %d\n", alive, cq33_nallies, cq33_acap);
    }
    alive = 0;
    for (i = 0; i < coop_nchars; ++i)
        if (!cq_party_actor(coop_chars[i])) alive += cq_soldier(coop_chars[i], 1);
    cq10v10_census(1, alive, cq33_acap, now);   /* (CQ10V10) */
    { uint32_t dt[COOP_MAXCHARS]; for (i = 0; i < cq33_nallies; ++i) dt[i] = cq33_allies[i].dead; cqfifo_sort(cqfifo_o[1], dt, cq33_nallies); }   /* (CQFIFO) */
    for (int oi = 0; oi < cq33_nallies; ++oi) {
        i = cqfifo_o[1][oi];
        uint32_t e = cq33_allies[i].actor, c, vt, one = 1, zero = 0;
        float p[3], source[3], p0[3];
        int k, front, dead, present = 0, found = 0, near2 = 0;
        const float *from; float site[3]; uint32_t age;
        for (k = 0; k < coop_nchars; ++k) if (coop_chars[k] == e) { present = 1; break; }
        if (!present || e == coop_first_char || e == coop_p2 || !coop_va_ok(e, 0x500u)
            || MEM32(e + 0x18u) != cq33_allies[i].name
            || (MEM32(e + 0x114u) != 2u && MEM32(e + 0x114u) != 23u)) continue;
        dead = !cq_alive(e);
        if (dead) { if (!cq33_allies[i].dead) cq33_allies[i].dead = now | 1u; }
        else cq33_allies[i].dead = 0;
        if (!cq33_acap || cq29_tickets[0] <= 0 || alive > cq33_acap
            || (dead && (alive >= cq33_acap || now - cq33_allies[i].dead < cqd_wait(0)   /* (C7H3) */
                || (cq44_simple() && (int32_t)(now - cq33_allies[i].dead) < 0)))
            || (!dead && (MEM32(e + 0x110u) & 0x9000u) == 0x9000u)
            || (!dead && cqw_held(e, now))   /* (C7W) */
            || (cqw_on() ? !cqw_open(1, now) || (now - cq33_reinf < 200u && !taken) : now - cq33_reinf < (uint32_t)reinf_ms && !taken)
            || (!taken && !cq10v10_open(1, now))) continue;   /* (CQ10V10) a burst passes the cadence; the wave's quota */
        /* Do not revive an identity still owned by a native ready list. */
        if ((MEM32(e + 0x110u) & 0x200000u) || sv_owner(e) || cq33_allies[i].hp <= 0) continue;
        c = MEM32(e + 0x494u); vt = MEM32(e);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e
            || !coop_va_ok(vt, 0x34u) || !MEM32(vt + 0x30u)) continue;
        source[0] = MEMF(e + 0xF0u); source[1] = MEMF(e + 0xF4u); source[2] = MEMF(e + 0xF8u);
        if (!dead && sv26_seen(source)) continue;
        front = cq29_front(1);
        from = cq44_simple() ? cq29_bases[0] : front >= 0 ? cq29_points[front].p : cq29_bases[0];
        if (dead && cqsp2_spot(1, p)) found = near2 = 1;   /* (CQSP2) P1 of Isengard: Rohan's men 50-85 u off */
        else if ((cq44_simple() || cqx_r_on()) && !getenv("TT_VS_CQNOPOSTSPAWN")) {   /* (CQXR) */
            if (!cq48_spawn(1, p)) continue; found = 1;
        }
        for (k = 0; !found && k < 8; ++k) {
            float view[3], d;
            if (!tt_vs_spot_from(from[0], from[1], 6.0f, 6.0f + 2.0f * (float)k, 20.0f, p)) continue;
            d = cq29_d2(from, p);
            if (!(d >= 36.0f && d <= 400.0f && fabsf(p[2] - from[2]) < 4.0f)) continue;
            if (!sv26_ground26(p, 6.0f, 18.0f) || !(fabsf(p[2] - from[2]) < 4.0f) || (!getenv("TT_VS_OLDF1X") && vs_union_walk(p[0], p[1]) == 0)) continue;   /* (F1X) */
            memcpy(view, p, sizeof view); view[2] += 0.5f; /* sv_put's actual Z */
            if (!sv26_seen(view) && (!cq44_simple() || sv26_distance(view, 0) >= 30.0f)) { found = 1; break; }
        }
        if (!found) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] ally wait e %08X no hidden site front %c\n", e, front < 0 ? '-' : 'A' + front);
            continue;
        }
        /* B29 has already observed/debited this death before this helper.
         * Re-arm its ledger now: the reinforcement never charges again. */
        memcpy(p0, p, sizeof p0);   /* (A9SP) the already-validated candidate, kept in case cqw_spread invalidates it */
        if (cqw_on() && !near2) cqw_spread(1, now, p);   /* (C7W) (CQSP2: not a near spot) */
        if (!a9sp_place_ok("cq33_frame", now, e, 1, 6.0f, 18.0f, p)) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[A9SP] t %u side 1 cq33_frame spread invalid, back to %.1f %.1f %.1f\n",
                now, p0[0], p0[1], p0[2]);
            memcpy(p, p0, sizeof p0);
        }
        if (cqx_r_on() && !c34r_ground(p)) continue;
        sv_put(e, p); memcpy(site, p, sizeof site); age = cq33_allies[i].dead ? now - cq33_allies[i].dead : 0u;
        if (cqx_r_on()) MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
        if (!(MEM32(e + 0x110u) & 0x1000u)) tt_gcall(MEM32(vt + 0x30u), e, 1, &one);
        if (dead) {
            tt_foe_revive(e, cq33_allies[i].hp);
            tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
            ia2_note(e, 0u);   /* (IA2) arrows */
            if (cqsp2_settle_on()) { cqgnd_put(e, p); }   /* (CQSP2) */
        }
        MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
        cq29_death(e, 0, cq_alive(e));
        cq33_allies[i].dead = 0; cq33_reinf = now;
        if (dead && cq_alive(e)) ++alive;
        if (cq44_simple()) {
            int goal45 = (++cq45_rotation[1] & 1) ? cq45_attack[1] : cq45_defend[1];
            if (cq14e_reinforce_route(e, goal45, now, p)) cq33_move(e, p);
            if (cq33_nmarch[1] < COOP_MAXCHARS) cq33_march[1][cq33_nmarch[1]++] = e;
        } else cq33_move(e, from);
        if (near2) { cqsp2_charge(e, site, 1, now); cqsp4_note(e, now); }   /* (CQSP2) */
        g2v_note(e, site, 1);
        tt_dbg("[CQ] ally reinforcement e %08X dead %d alive %d cap %d front %c hidden 1 charge 0 tickets h %d at %.1f %.1f %.1f near %d age_ms %u\n",
            e, dead, alive, cq33_acap, front < 0 ? '-' : 'A' + front,
            cq29_tickets[0], site[0], site[1], site[2] + 0.5f, near2, age);
        ++taken;   /* (CQ10V10) at most one per cadence, or a burst by pressure */
        if (near2 && taken >= 3 && cqsp4_on()) break;   /* (CQSP4) one squad at a time */
        if (!cq10v10_more(1, alive, cq33_acap, taken, now)) break;
    }
    if (cq44_simple()) {
        int replan = now - cq45_plan >= 20000u;
        cq46_step = now;
        for (side = 0; side < 2; ++side) for (i = 0; i < cq33_nmarch[side]; ++i) {
            uint32_t e = cq46_duty[side][i].e; int point = cq46_duty[side][i].point; float p[3];
            if (e != cq33_march[side][i] || !cq_soldier(e, side)
                || MEM32(e + 0x18u) != cq46_duty[side][i].name || point < 0
                || point >= cq45_npoints() || cq29_in(e, point) || cq14n_contact(e, side)) continue;
            if (!getenv("TT_VS_OLDCQ14AE") && cq14ae_other_order(e, now)) {
                if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14AE] t %u actor %08X keeps later order over march to %c\n", now, e, 'A' + point);
                continue;
            }
            if (cq48_route(e, point, now, p, 0)) cq33_move(e, p);
        }
        cqf_frame(now);   /* (CQFLANK) defenders for a threatened flag, stats */
        cqr_frame(now);   /* (CQROLES) posts, retreats, the captain's group */
        if (now - cq33_push < 4000u) { cqm_frame(now); return; }
        cq33_push = now;
        if (replan) cq45_plan = now;
        for (side = 0; side < 2; ++side) {
            int owner = side ? 1 : -1, attack = -1, defend = -1, n = 0;
            int assigned[CQ_MAXPTS] = { 0 }, attempted = 0, attack2 = -1;
            float best2 = 1e30f;
            float best = 1e30f;
            const float *base = cq29_bases[side ? 0 : 1];
            cq33_nmarch[side] = 0;
            if (replan) for (i = 0; i < cq45_npoints(); ++i) {
                if (cq29_points[i].owner == owner) {
                    if (defend < 0 || (int32_t)(cq45_owned[i] - cq45_owned[defend]) > 0) defend = i;
                }
                else { float d = cq29_d2(base, cq29_points[i].p);
                    if (d < best) { best2 = best; attack2 = attack; best = d; attack = i; }
                    else if (d < best2) { best2 = d; attack2 = i; } }
            }
            if (replan) { cq45_attack[side] = attack; cq45_defend[side] = defend; cqw_attack2[side] = attack2; }
            else { attack = cq45_attack[side]; defend = cq45_defend[side]; }
            for (i = 0; i < coop_nchars; ++i) {
                uint32_t e = coop_chars[i]; int target, point;
                if (!cq_soldier(e, side) || cq14ae_other_order(e, now)) continue;
                target = (n & 1) && defend >= 0 ? defend : attack;
                if (cqw_on() && defend < 0 && cqw_attack2[side] >= 0 && n % 3 == 2) target = cqw_attack2[side];   /* (C7W) nothing held yet: a third to the second point */
                if ((side == (cq_player_villain() ? 1 : 0) || !getenv("TT_VS_OLDCQ12E03")) && defend >= 0) target = n % 3 == 2 ? defend : n % 3 == 1 && cqw_attack2[side] >= 0 ? cqw_attack2[side] : attack;   /* (C7H3) the enemy: two of three attack */   /* (CQ12E03) both sides */
                if (!getenv("TT_VS_OLDCQ12E03") && attack >= 0 && now - cq44_start < 30000u) target = attack;   /* (CQ12E03) the opening: all to the front */
                if (cq2i_on()) { float h2i[3]; int d2i, f2i, p2i; sv26_xyz26(e, h2i); p2i = cq2i_pick(e, side, now, h2i, &d2i, &f2i);
                    if (p2i >= 0) target = p2i; else if (p2i == -1) target = attack >= 0 ? attack : defend; }   /* (CQ2I) the squads */
                if (side == (cq_player_villain() ? 1 : 0) && attack >= 0 && (int32_t)(now - cqs_surge_until) < 0) target = attack;   /* (C7H4) the surge */
                if (side == (cq_player_villain() ? 0 : 1) && cq9u_point >= 0 && cq9u_point < cq45_npoints() && n % 3 != 2
                    && (int32_t)(now - cq9u_until) < 0 && cq9u_on()) target = cq9u_point;   /* (CQ9U) player 1's order: two of three */
                ++n;
                if (target < 0) target = defend;
                if (!getenv("TT_VS_CQOLDPOINTORDERS")) {
                    for (point = 0; point < cq45_npoints(); ++point) {
                        if (!cq_point_rival(e, side, point)) continue;
                        target = point;
                        break;
                    }
                }
                if (target >= 0 && cq33_nmarch[side] < COOP_MAXCHARS) {
                    int slot = cq33_nmarch[side]; float p[3], a, r;
                    unsigned seed = (unsigned)e ^ (unsigned)(now / 20000u);
                    ++attempted; a = (float)(seed % 6283u) * 0.001f;
                    r = 0.6f * cq29_radius * (float)((seed >> 8) % 1000u) / 1000.0f;
                    memcpy(p, cq29_points[target].p, sizeof p);
                    p[0] += r * cosf(a); p[1] += r * sinf(a);
                    if (!sv26_ground26(p, 2.0f, 4.0f) || cq29_d2(p, cq29_points[target].p) > 0.36f * cq29_radius * cq29_radius
                        || fabsf(p[2] - cq29_points[target].p[2]) >= 4.0f) memcpy(p, cq29_points[target].p, sizeof p);
                    if (cq14n_contact(e, side) || cq_point_rival(e, side, target) || ((cq48_graph ? cq48_route(e, target, now, p, 0) : cq7h_on() && cq7h_route(e, target, p)) && cq33_move(e, p))) {
                        cq33_march[side][slot] = e; ++cq33_nmarch[side]; ++assigned[target];
                        cq46_duty[side][slot].e = e; cq46_duty[side][slot].name = MEM32(e + 0x18u);
                        cq46_duty[side][slot].point = target; memcpy(cq46_duty[side][slot].p, p, sizeof p);
                    }
                }
            }
            if (replan && getenv("TT_VS_CQLOG")) tt_dbg("[CQ45] front t %u side %d attack %d defend %d orders %d\n",
                now, side, attack, defend, cq33_nmarch[side]);
            if (replan && getenv("TT_VS_CQLOG")) tt_dbg("[CQ46] assign t %u side %d attempted %d accepted %d A %d B %d C %d\n",
                now, side, attempted, cq33_nmarch[side], assigned[0], assigned[1], assigned[2]);
        }
        cqm_frame(now);
        return;
    }
    if (now - cq33_push < 4000u) { cqm_frame(now); return; }
    cq33_push = now;
    s = getenv("TT_VS_CQPUSH");
    {
        int percent = s ? atoi(s) : 50;
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        for (side = 0; side < 2; ++side) {
            int owner = side ? 1 : -1, front = cq29_front(owner), target = -1;
            int total = 0, quota, n;
            float best = 1e30f;
            const float *from = front >= 0 ? cq29_points[front].p : cq29_bases[side ? 0 : 1];
            cq33_nmarch[side] = 0;
            /* (B38) first its own point under attack (the most attackers there); then the nearest it does not own */
            {
                int most = 0;
                for (i = 0; i < cq45_npoints(); ++i) if (cq29_points[i].owner == owner && !getenv("TT_VS_CQNODEFEND")) {
                    int foes = side ? cq29_points[i].v : cq29_points[i].h;
                    if (foes > most) { most = foes; target = i; }
                }
            }
            if (target < 0) for (i = 0; i < cq45_npoints(); ++i) if (cq29_points[i].owner != owner) {
                float d = cq29_d2(from, cq29_points[i].p);
                if (target < 0 || d < best) { target = i; best = d; }
            }
            for (i = 0; i < coop_nchars; ++i) total += cq_soldier(coop_chars[i], side);
            quota = total * percent / 100; /* floor: never exceed the fraction */
            if (target >= 0 && coop_nchars > 0) for (n = 0; n < coop_nchars && cq33_nmarch[side] < quota; ++n) {
                uint32_t e = coop_chars[(n + cq33_turn % (uint32_t)coop_nchars) % coop_nchars];
                if (!cq_soldier(e, side) || !cq29_up(e, -1)) continue;
                if (cq33_move(e, cq29_points[target].p)) cq33_march[side][cq33_nmarch[side]++] = e;
            }
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ] push side %d count %d target %c\n",
                side, cq33_nmarch[side], target < 0 ? '-' : 'A' + target);
        }
    }
    ++cq33_turn;
    cqm_frame(now);
}

/* (C7L2) Conquest's armies in their bases: once a level, every soldier of each side on the wall at its base, spread
 * over the walk graph's nodes 3-20 units from it (a ground grid without a graph), woken and sent to its attack point */
static unsigned cql2_level = ~0u;
static int cql2_spot(int side, int k, float *p)
{
    const float *base = cq29_bases[side ? 0 : 1];
    int i, n = 0, pick, g2a = cq_hole_on() && !getenv("TT_VS_OLDG2A");   /* (G2A) the Breached Wall: only nodes in the side's band */
    float far2 = 400.0f;
    if (cq48_graph) {
        for (;;) {   /* (G2B) too few nodes near the base in its band (the Breached Wall's Rohan base: P1 "no place at his base", left at the duel's spawn): wider, 40 then 60 u */
            for (n = 0, i = 0; i < cq48_graph->n; ++i) {
                float d = cq29_d2(base, cq48_graph->nodes[i].p);
                if (cq48_graph->nodes[i].component == cq48_component && d >= 9.0f && d <= far2
                    && fabsf(cq48_graph->nodes[i].p[2] - base[2]) < 4.0f && (!g2a || cq_hole_band(cq48_graph->nodes[i].p, !side))) ++n;
            }
            if (n >= 4 || !g2a || getenv("TT_VS_OLDG2B") || far2 >= 3600.0f) break;
            far2 = far2 < 1600.0f ? 1600.0f : 3600.0f;
            { static int lg; if (lg++ < 4) tt_dbg("[G2B] side %d: %d nodes near its base, looking to %.0f u\n", side, n, sqrtf(far2)); }
        }
    }
    if (n >= 4) {
        int pass, tries = 0;   /* (G2C) a node the ground refuses: the next ones in the band, 8 at most (it gave up: the men left where the duel put them) */
        pick = k % n;
        for (pass = 0; pass < 2; ++pass)
        for (i = 0; i < cq48_graph->n; ++i) {
            float d = cq29_d2(base, cq48_graph->nodes[i].p);
            if (cq48_graph->nodes[i].component != cq48_component || d < 9.0f || d > far2
                || !(fabsf(cq48_graph->nodes[i].p[2] - base[2]) < 4.0f) || (g2a && !cq_hole_band(cq48_graph->nodes[i].p, !side))) continue;
            if (pick-- == 0) {
                memcpy(p, cq48_graph->nodes[i].p, 3 * sizeof(float));
                p[0] += (float)(k / n % 3) * 0.9f; p[1] += (float)(k / n / 3 % 3) * 0.9f;
                if (sv26_ground26(p, 2.0f, 4.0f)) return 1;
                memcpy(p, cq48_graph->nodes[i].p, 3 * sizeof(float));
                if (sv26_ground26(p, 2.0f, 4.0f)) return 1;
                { static int lg; if (lg++ < 8) tt_dbg("[G2C] side %d node %d (%.1f %.1f %.1f) of %d: ground refused (%s)\n", side, i,
                    cq48_graph->nodes[i].p[0], cq48_graph->nodes[i].p[1], cq48_graph->nodes[i].p[2], n, sv26_groundwhy26 ? sv26_groundwhy26 : "?"); }
                if (getenv("TT_VS_OLDG2C") || ++tries >= 8) return 0;
                pick = 0;   /* (the next node in the band) */
            }
        }
    }
    if (cq7h_on()) {   /* (C7H2) Amon Hen: a short ray around the spawn center */
        if (!getenv("TT_VS_OLDF1A")) {
            int f = cq29_front(side ? 1 : -1);
            if (cq19_seven() && coop_now()-cq44_start<10000u) f=side?0:cq19_east();
            if (f >= 0) base = cq29_points[f].p;
            if (getenv("TT_VS_CQLOG")) {
                static uint32_t spawn_start;
                static int spawn_logs[2];
                if (spawn_start != cq44_start) {
                    spawn_start = cq44_start;
                    spawn_logs[0] = spawn_logs[1] = 0;
                }
                if (!spawn_logs[side]) {
                    ++spawn_logs[side];
                    tt_dbg("[F1A] spawn side %d front %d at %.2f %.2f %.2f\n", side, f, base[0], base[1], base[2]);
                }
            }
        }
        for (i = 0; i < 49; ++i) {
            int j = (k + i) % 49; float top, bottom, f;
            p[0] = base[0] + (float)(j % 7 - 3) * 1.4f; p[1] = base[1] + (float)(j / 7 - 3) * 1.4f;
            top = base[2] + 2.5f; bottom = base[2] - 6.0f;
            f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
            if (!(f >= 0.0f && f < 1.0f) || vs_union_walk(p[0], p[1]) != 1) continue;   /* (A9SP) U==1 strictly: -1 (unknown/transient) no longer passes */
            p[2] = top + (bottom - top) * f + 0.05f;
            return 1;
        }
        /* (A9SP) 49 tries around the spawn center failed: do not invent a spot by copying the base's
         * raw position with an offset (it was never checked against ray or union_walk at all). Fail,
         * so the caller (cql2_place/cq_frame) waits and retries with a bounded delay instead of
         * placing on possibly unwalkable ground. TT_VS_OLDA9SP=1: the old unconditional success. */
        if (a9sp_old()) {
            memcpy(p, base, 3 * sizeof(float)); p[0] += (float)(k % 4) * 0.6f; p[1] += (float)(k / 4 % 4) * 0.6f; p[2] += 0.3f;
            return 1;
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[A9SP] level %u side %d cql2_spot: 49 tries around %.1f %.1f %.1f failed, no invented spot\n",
            MEM32(0x1BB2A4u), side, base[0], base[1], base[2]);
        return 0;
    }
    for (i = 0; i < 49; ++i) {
        int j = (k + i) % 49;
        p[0] = base[0] + (float)(j % 7 - 3) * 1.6f; p[1] = base[1] + (float)(j / 7 - 3) * 1.6f; p[2] = base[2];
        if (sv26_ground26(p, 6.0f, 18.0f) && fabsf(p[2] - base[2]) < 4.0f) return 1;
    }
    return 0;
}
/* (A9SP) Actors cql2_place could not seat when the level started: queued here and retried at the
 * frame's own 1 Hz cadence (cql2_retry, called from cq_frame), never re-teleporting an actor that
 * is already placed or already fighting. Capped at 20 tries (~20 s of game time); past that the
 * actor just keeps its native position -- never pulled from its side, never charged a life. */
static uint32_t cql2_pending[2][COOP_MAXCHARS];
static int cql2_npending[2], cql2_rk[2], cql2_rtries[2];
static void cql2_place(uint32_t now)
{
    int side, i, k[2] = { 0, 0 }, placed[2] = { 0, 0 }, failed[2] = { 0, 0 };
    cqw_t0 = now; cqw_nhold = 0; cqw_wave[0] = cqw_wave[1] = ~0u; cqw_attack2[0] = cqw_attack2[1] = -1;   /* (C7W) */
    cql2_npending[0] = cql2_npending[1] = cql2_rk[0] = cql2_rk[1] = cql2_rtries[0] = cql2_rtries[1] = 0;   /* (A9SP) */
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float p[3]; int point;
        side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (side < 0 || cq_party_actor(e) || e == coop_first_char || e == coop_p2 || !cq_alive(e)) continue;
        if (!cql2_spot(side, k[side]++, p)) {
            ++failed[side];   /* (A9SP) no invented spot: wait for cql2_retry instead */
            if (cql2_npending[side] < COOP_MAXCHARS) cql2_pending[side][cql2_npending[side]++] = e;
            continue;
        }
        sv_put(e, p); cq48_wake(e);
        if (cqw_on()) {   /* (C7W) by squads: the first goes at once, the others wait at the base */
            const char *sq = getenv("TT_VS_CQSQUAD"); int size = 5, gap = 7000, squad;
            if (sq) sscanf(sq, "%d,%d", &size, &gap);
            if (size < 1) size = 1;
            if (gap < 0) gap = 0;
            squad = placed[side] / size;
            if (squad > 0 && cqw_nhold < COOP_MAXCHARS) {
                cqw_hold_e[cqw_nhold] = e; cqw_hold_t[cqw_nhold++] = now + (uint32_t)(squad * gap);
                ++placed[side]; continue;
            }
        }
        point = cq45_attack[side ? 1 : 0] >= 0 ? cq45_attack[side ? 1 : 0] : cq29_front(side ? 1 : -1);
        if (cq19_seven()) point=side?0:cq19_east();
        if (point >= 0 && !cq48_graph && cq7h_on() && !getenv("TT_VS_OLDF1A"))
            memcpy(p, cq29_points[point].p, sizeof p);
        if (point >= 0 && (cq48_graph ? cq48_route(e, point, now, p, 0) : cq7h_on() && cq7h_route(e, point, p))) cq33_move(e, p);   /* (C7H2) */
        if (!side && cq33_nmarch[0] < COOP_MAXCHARS) cq33_march[0][cq33_nmarch[0]++] = e;
        ++placed[side];
    }
    if (!getenv("TT_VS_CQNOP1BASE") && cq_alive(coop_first_char)) {   /* (C7L3) player 1 at his side's base, not the arena's duel spawn */
        float p[3]; int s = cq_player_villain() ? 0 : 1;
        if (cql2_spot(s, k[s]++, p)) {
            tt_dbg("[C7L3] player 1 %08X from %.1f %.1f %.1f to his base (%s) at %.1f %.1f %.1f\n", coop_first_char,
                MEMF(coop_first_char + 0xF0u), MEMF(coop_first_char + 0xF4u), MEMF(coop_first_char + 0xF8u), s ? "heroes" : "villains", p[0], p[1], p[2]);
            sv_put(coop_first_char, p);
        } else tt_dbg("[C7L3] player 1: no place at his base\n");
    }
    tt_dbg("[C7L2] armies in their bases t %u villains %d (failed %d) at %.1f %.1f %.1f allies %d (failed %d) at %.1f %.1f %.1f graph %d\n",
        now, placed[0], failed[0], cq29_bases[1][0], cq29_bases[1][1], cq29_bases[1][2],
        placed[1], failed[1], cq29_bases[0][0], cq29_bases[0][1], cq29_bases[0][2], cq48_graph ? cq48_graph->n : 0);
}
/* (A9SP) cql2_place's leftovers, one bounded try per side per call (this file's own 1 Hz cadence
 * in cq_frame already paces it -- never a blocking loop here). */
static void cql2_retry(uint32_t now)
{
    int side;
    if (a9sp_old()) return;
    for (side = 0; side < 2; ++side) {
        int i, kept = 0, point;
        if (!cql2_npending[side]) continue;
        if (++cql2_rtries[side] > 20) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[A9SP] level %u side %d cql2_retry gave up on %d actor(s) after 20 tries: native position kept\n",
                MEM32(0x1BB2A4u), side, cql2_npending[side]);
            cql2_npending[side] = 0; continue;
        }
        for (i = 0; i < cql2_npending[side]; ++i) {
            uint32_t e = cql2_pending[side][i]; float p[3]; int j;
            for (j = 0; j < coop_nchars && coop_chars[j] != e; ++j) {}
            if (j == coop_nchars || !cq_alive(e)) continue;   /* gone or dead meanwhile: drop it, no retry needed */
            if (!cql2_spot(side, cql2_rk[side]++, p)) { cql2_pending[side][kept++] = e; continue; }
            sv_put(e, p); cq48_wake(e);
            point = cq45_attack[side ? 1 : 0] >= 0 ? cq45_attack[side ? 1 : 0] : cq29_front(side ? 1 : -1);
            if (point >= 0 && (cq48_graph ? cq48_route(e, point, now, p, 0) : cq7h_on() && cq7h_route(e, point, p))) cq33_move(e, p);
            if (!side && cq33_nmarch[0] < COOP_MAXCHARS) cq33_march[0][cq33_nmarch[0]++] = e;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[A9SP] level %u side %d cql2_retry placed %08X at %.1f %.1f %.1f (try %d)\n",
                MEM32(0x1BB2A4u), side, e, p[0], p[1], p[2], cql2_rtries[side]);
        }
        cql2_npending[side] = kept;
    }
}
/* (C7W) the soldier's blows (player 1 not yet a hero): at most 3 in a row (A or Y), then a breath of 1 s; a press in
 * the breath is held off till let go. TT_VS_CQSOLDIERHITS: how many; TT_VS_CQFREECOMBO: off */
static void cq_rev3c_masks(int who)   /* (REV3C) player 1 a villain: he strikes Rohan and the elves, not the orcs (+0x3A4, 1 << role) */
{
    static uint32_t t; uint32_t p1 = coop_first_char, now, m, w; int i, other1 = 0, to_him = 0, off_him = 0;
    if (who != 0 || getenv("TT_VS_OLDREV3C") || !cq43_solo() || !cq_player_villain() || !coop_va_ok(p1, 0x500u)) return;
    if (!getenv("TT_VS_OLDFIN10F") && MEM32(p1 + 0x114u) == 1u) {   /* (FIN10F) a villain player 1 kept the heroes' role 1, and
         * Rohan's own fighting never swings at role 1 (they ran at him and stood): he is an orc, role 3, soldier or ascended
         * (the body put by in the swap is coop_p2, out of the soldiers' counts); TT_VS_OLDFIN10F=1 */
        static int lf; MEM32(p1 + 0x114u) = 3u;
        if (lf++ < 6) tt_dbg("[FIN10F] P1 (villain%s) role 1 -> 3\n", cq_promoted ? ", ascended" : " soldier");
    }
    m = MEM32(p1 + 0x3A4u); w = (m & ~8u) | 0x800006u;
    if (w != m) { static int ln; MEM32(p1 + 0x3A4u) = w;
        if (ln++ < 6) tt_dbg("[REV3C] P1 (villain) hostile mask %08X -> %08X: Rohan and the elves, not the orcs\n", m, w); }
    now = coop_now(); if (now - t < 1000u) return; t = now;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; i++) { uint32_t e = coop_chars[i];
        if (e != p1 && coop_va_ok(e, 0x500u) && MEM32(e + 0x114u) == 1u && (int32_t)MEM32(e + 0x2FCu) > 0) other1 = 1; }
    if (other1) return;   /* (another hero of role 1 about: the soldiers' masks left as they are) */
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; i++) { uint32_t e = coop_chars[i];
        if (cq_soldier(e, 1) && !(MEM32(e + 0x3A4u) & 2u)) { MEM32(e + 0x3A4u) |= 2u; to_him++; }
        else if (cq_soldier(e, 0) && (MEM32(e + 0x3A4u) & 2u)) { MEM32(e + 0x3A4u) &= ~2u; off_him++; } }
    if ((to_him || off_him) && getenv("TT_VS_CQLOG")) tt_dbg("[REV3C] masks: %d of Rohan / the elves now go for P1, %d orcs leave him be\n", to_him, off_him);
}
static void cq_soldier_pad(int who, uint32_t st)
{
    static uint8_t was, block; static int chain, logs; static uint32_t last, rest;
    uint32_t now; uint8_t raw = 0, fresh; int max; const char *s;
    if (!who && cq_on() && !getenv("TT_VS_OLDCQ19J") && cq19_stunned && (int32_t)(cq19_stunned-coop_now())>0) {
        memset(XBOX_PTR(st+6),0,16); return;
    }
    cq_rev3c_masks(who);   /* (REV3C) */
    if (!who && cq_on() && cq19_menu) { memset(XBOX_PTR(st+6),0,16); return; }
    if (who != 0 || !cq_on() || !cq_asc_on() || cq_promoted || getenv("TT_VS_CQFREECOMBO")) { was = block = 0; chain = 0; rest = 0; return; }
    now = coop_now() | 1u;
    s = getenv("TT_VS_CQSOLDIERHITS"); max = s ? atoi(s) : 3;
    if (max < 1) max = 1;
    if (MEM8(st + 6 + 0) > 64) raw |= 1u;
    if (MEM8(st + 6 + 3) > 64) raw |= 8u;
    fresh = (uint8_t)(raw & ~was); was = raw; block &= raw;
    if (fresh) {
        if (rest && (int32_t)(now - rest) < 0) block |= fresh;
        else {
            rest = 0;
            if (now - last > 1000u) chain = 0;
            last = now;
            if (++chain >= max) {
                rest = now + 1000u; chain = 0;
                if (logs++ < 40) tt_dbg("[C7W] soldier: %d blows, a breath till %u\n", max, rest);
            }
        }
    }
    if (block & 1u) MEM8(st + 6 + 0) = 0;
    if (block & 8u) MEM8(st + 6 + 3) = 0;
}
static int fin10p_node(uint32_t e)   /* (FIN10P probe) the graph node under an actor, -1 none */
{
    float q[3];
    if (!cq48_graph || !coop_va_ok(e, 0x100u)) return -1;
    q[0] = MEMF(e + 0xF0u); q[1] = MEMF(e + 0xF4u); q[2] = MEMF(e + 0xF8u);
    return cq48_nearest(q, -1);
}
static void fin10i_step(uint32_t e, uint32_t now)   /* (FIN10I) a straight step to 2 u short of player 1 */
{
    float q[3], dx = MEMF(e + 0xF0u) - MEMF(coop_first_char + 0xF0u), dy = MEMF(e + 0xF4u) - MEMF(coop_first_char + 0xF4u);
    float l = sqrtf(dx * dx + dy * dy);
    static int lg;
    if (l < 0.01f) return;
    q[0] = MEMF(coop_first_char + 0xF0u) + dx / l * 2.0f; q[1] = MEMF(coop_first_char + 0xF4u) + dy / l * 2.0f;
    q[2] = MEMF(coop_first_char + 0xF8u);
    if (cq33_move(e, q) && getenv("TT_VS_CQLOG") && lg++ < 30) tt_dbg("[FIN10I] hunter %08X %.1f u off steps up t %u\n", e, l, now - cq44_start);
}
static int fin10i_close(uint32_t e, float d2, uint32_t now)   /* (FIN10I) the stalled chase near player 1; 1: even the straight
     * step gains nothing (a wall between, Breached Wall), back to the route */
{
    static struct { uint32_t e, t; float best; int stepping; } tab[8];
    static uint32_t gen11; if (gen11 != fin11r_gen) { gen11 = fin11r_gen; memset(tab, 0, sizeof tab); }   /* (FIN11R) */
    int s, free_s = -1, old = 0; float d = sqrtf(d2);
    for (s = 0; s < 8; ++s) { if (tab[s].e == e) break; if (free_s < 0 && (!tab[s].e || now - tab[s].t > 10000u)) free_s = s;
        if (tab[s].t < tab[old].t) old = s; }
    if (s == 8) { s = free_s >= 0 ? free_s : old; tab[s].e = e; tab[s].t = now; tab[s].best = d; tab[s].stepping = 0; return 0; }
    if (d < 8.0f) {   /* near enough for the engine's own attack: hand him back, the order forced through */
        if (tab[s].stepping) {
            int i; for (i = 0; i < 256; ++i) if (cq_orders[i].actor == e) cq_orders[i].time = now - 5000u;
            cq_engage(e, coop_first_char, now); tab[s].stepping = 0;
        }
        tab[s].best = d; tab[s].t = now; return 0;
    }
    {   /* busy with someone else (a turned orc, an ally): a fight on the way, leave him to it */
        uint32_t c = MEM32(e + 0x494u), tg = coop_va_ok(c, 0x240u) ? MEM32(c + 0x98u) : 0u;
        /* (FIN10K) no target at all is no fight: Breached Wall, one stood 70 s at 23.9 u with the target 0, left as busy */
        int busy = !getenv("TT_VS_OLDFIN10K") ? tg && tg != coop_first_char && coop_va_ok(tg, 0x100u) && cq_alive(tg)
            : (!coop_va_ok(c, 0x240u) || tg != coop_first_char);
        if (!tab[s].stepping && busy) { tab[s].best = d; tab[s].t = now; return 0; }
    }
    if (d < tab[s].best - 1.0f) { tab[s].best = d; tab[s].t = now; if (!tab[s].stepping) return 0; }
    if (tab[s].stepping || now - tab[s].t >= 3000u) { tab[s].stepping = 1; fin10i_step(e, now); }
    return tab[s].stepping && now - tab[s].t >= 6000u;
}
/* (FIN10K) the walk on the graph to player 1 himself, not to a point: Breached Wall, a hunter 9-20 u off with the wall between
 * went to and fro a whole minute (the point route was dropped at every pick, the point nearest player 1 lay on the hunter's own
 * side); a Dijkstra from player 1's node, again when he moves to another node (1 s at most); TT_VS_OLDFIN10K=1 */
#define FIN10K_P1 99
static float fin10k_dist[CQ48_MAXN]; static int fin10k_next[CQ48_MAXN], fin10k_root = -1; static uint32_t fin10k_t; static const void *fin10k_g;
static unsigned char fin10k_done[CQ48_MAXN];
static int fin10k_field(uint32_t now)
{
    float here[3]; int root, i, j;
    if (!cq48_graph || getenv("TT_VS_OLDFIN10K") || !coop_va_ok(coop_first_char, 0x100u)) return 0;
    here[0] = MEMF(coop_first_char + 0xF0u); here[1] = MEMF(coop_first_char + 0xF4u); here[2] = MEMF(coop_first_char + 0xF8u);
    root = cq48_nearest(here, cq48_component);
    if (root < 0) return 0;
    if (fin10k_g == cq48_graph && (root == fin10k_root || now - fin10k_t < 1000u)) return fin10k_root >= 0;
    fin10k_g = cq48_graph; fin10k_root = root; fin10k_t = now;
    for (i = 0; i < cq48_graph->n; ++i) { fin10k_dist[i] = 1e30f; fin10k_next[i] = -1; fin10k_done[i] = 0; }
    fin10k_dist[root] = 0.0f; fin10k_next[root] = root;
    for (i = 0; i < cq48_graph->n; ++i) {
        int u = -1; float best = 1e30f;
        for (j = 0; j < cq48_graph->n; ++j) if (!fin10k_done[j] && fin10k_dist[j] < best) { best = fin10k_dist[j]; u = j; }
        if (u < 0) break;
        fin10k_done[u] = 1;
        for (j = 0; j < cq48_graph->nodes[u].count; ++j) {
            int v = cq48_graph->edges[cq48_graph->nodes[u].first + j];
            float d = best + sqrtf(cq29_d2(cq48_graph->nodes[u].p, cq48_graph->nodes[v].p));
            if (d < fin10k_dist[v]) { fin10k_dist[v] = d; fin10k_next[v] = u; }
        }
    }
    return 1;
}
static float fin10k_left(uint32_t e)   /* the walk left to player 1 on the graph, 1e30 none */
{
    float here[3]; int node;
    if (fin10k_root < 0 || fin10k_g != cq48_graph) return 1e30f;
    here[0] = MEMF(e + 0xF0u); here[1] = MEMF(e + 0xF4u); here[2] = MEMF(e + 0xF8u);
    node = cq48_nearest(here, cq48_component);
    if (node < 0 || fin10k_dist[node] >= 1e29f) return 1e30f;
    return fin10k_dist[node] + sqrtf(cq29_d2(here, cq48_graph->nodes[node].p));
}
static int fin10k_step(uint32_t e, float *p)   /* the next node on the walk to player 1, a few short ones skipped */
{
    float here[3]; int node, next, hops;
    here[0] = MEMF(e + 0xF0u); here[1] = MEMF(e + 0xF4u); here[2] = MEMF(e + 0xF8u);
    node = cq48_nearest(here, cq48_component);
    if (node < 0 || fin10k_dist[node] >= 1e29f) return 0;
    next = cq29_d2(here, cq48_graph->nodes[node].p) > 4.0f ? node : fin10k_next[node];
    for (hops = 0; hops < 8 && next >= 0; ++hops) {
        const float *q = cq48_graph->nodes[next].p; float dx = q[0] - here[0], dy = q[1] - here[1];
        if (dx * dx + dy * dy >= 9.0f || fin10k_next[next] == next) break;
        next = fin10k_next[next];
    }
    if (next < 0) return 0;
    memcpy(p, cq48_graph->nodes[next].p, sizeof(float) * 3);
    return 1;
}
/* CQ14AF: the next graph node can lie across a corner from where a
 * companion is standing. Try a reachable entrance to the same route. */
static int cq14af_hop_clear(const float *from, const float *to)
{
    float d = sqrtf(cq29_d2(from, to)), f = d > 6.0f ? 6.0f / d : 1.0f;
    float step[3];
    int i;
    for (i = 0; i < 3; ++i) step[i] = from[i] + (to[i] - from[i]) * f;
    return cq14t_step_clear(from, step);
}

static int cq14af_party_detour(const float *from, float *to)
{
    float score = 1e30f;
    int i, best = -1;
    if (cq14af_hop_clear(from, to)) return 0;
    for (i = 0; i < cq48_graph->n; ++i) {
        const Cq48Node *node = &cq48_graph->nodes[i];
        float d = cq29_d2(from, node->p), s;
        if (node->component != cq48_component || d < 2.25f || d > 36.0f || fin10k_dist[i] >= 1e29f) continue;
        s = fin10k_dist[i] + sqrtf(d);
        if (s >= score || !cq14af_hop_clear(from, node->p)) continue;
        score = s;
        best = i;
    }
    if (best < 0) return 0;
    memcpy(to, cq48_graph->nodes[best].p, sizeof(float) * 3);
    return 1;
}

/* CQ14AG: a pathmap rim is a hint. A short graph step can cross it
 * when the actual collision floor is present all the way to its endpoint. */
static int cq14ag_party_short_clear(uint32_t actor, int slot, const float *goal, uint32_t now)
{
    static struct { uint32_t actor, epoch, at; float from[3], to[3]; int clear; } cache[2];
    float here[3], destination[3];
    int i = slot - 2;
    if (i < 0 || i >= 2 || getenv("TT_VS_OLDCQ14AG")) return 0;
    sv26_xyz26(actor, here);
    if (cq29_d2(here, goal) > 20.25f) return 0;
    if (cache[i].actor == actor && cache[i].epoch == cq44_start && now - cache[i].at < 160u &&
        cq29_d2(cache[i].from, here) < 0.64f && cq29_d2(cache[i].to, goal) < 0.25f) return cache[i].clear;
    cache[i].actor = actor;
    cache[i].epoch = cq44_start;
    cache[i].at = now;
    memcpy(cache[i].from, here, sizeof here);
    memcpy(cache[i].to, goal, sizeof cache[i].to);
    memcpy(destination, goal, sizeof destination);
    cache[i].clear = sv26_ground26(destination, 2.0f, 4.0f) && fabsf(destination[2] - goal[2]) <= 0.8f &&
        cq14t_step_clear(here, destination);
    return cache[i].clear;
}

/* CQ14P: co-op allies in the Wall follow the existing field rooted at P1. */
static int cq14p_party_goal(uint32_t actor, int slot, uint32_t now, float *p)
{
    static struct { uint32_t epoch, actor, time, log; int valid; float point[3]; } route[2];
    float a[3], b[3];
    int dyad = slot - 2, graph = 0, detour = 0;
    int safe = !getenv("TT_VS_OLDCQ14AF");
    if (dyad < 0 || dyad >= 2 || !cq29_ready || !cq_alive(coop_first_char) || coop_down[0] || vs_fell[0]) return 0;
    if (route[dyad].epoch == cq44_start && route[dyad].actor == actor && now - route[dyad].time < 250u) {
        memcpy(p, route[dyad].point, sizeof route[dyad].point);
        return route[dyad].valid;
    }
    if (route[dyad].epoch != cq44_start || route[dyad].actor != actor) route[dyad].log = 0;
    route[dyad].epoch = cq44_start;
    route[dyad].actor = actor;
    route[dyad].time = now;
    route[dyad].valid = 0;
    sv26_xyz26(actor, a);
    sv26_xyz26(coop_first_char, b);
    if (cq29_d2(a, b) > 16.0f) {
        if (cq29_d2(a, b) <= 256.0f && cq14n_clear_melee(actor, coop_first_char) &&
            (!safe || cq14af_hop_clear(a, b))) {
            memcpy(p, b, sizeof b);
            route[dyad].valid = 1;
        } else if (fin10k_field(now) && fin10k_step(actor, p)) {
            if (safe) detour = cq14af_party_detour(a, p);
            route[dyad].valid = graph = 1;
        }
    }
    if (route[dyad].valid) memcpy(route[dyad].point, p, sizeof route[dyad].point);
    if (graph && (!route[dyad].log || now - route[dyad].log >= 5000u) && getenv("TT_VS_CQLOG")) {
        route[dyad].log = now;
        if (detour) tt_dbg("[CQ14AF] t %u ally P%d found a walkable approach to the route\n", now, slot + 1);
        tt_dbg("[CQ14P] t %u ally P%d %08X at %.1f %.1f %.1f route %.1f %.1f %.1f\n",
            now, slot + 1, actor, a[0], a[1], a[2], p[0], p[1], p[2]);
    }
    return route[dyad].valid;
}

static int fin10k_hop_next(int pt, int node)   /* the next node toward a point, or toward player 1 (FIN10K_P1); -1 none */
{
    if (pt == FIN10K_P1) return fin10k_root >= 0 && fin10k_dist[node] < 1e29f ? fin10k_next[node] : -1;
    if (pt < 0 || pt >= cq45_npoints() || cq48_distance[pt][node] >= 1e29f) return -1;
    return cq48_next[pt][node];
}
static void fin10j_hop(uint32_t e, int pt, uint32_t now)   /* (FIN10J) Breached Wall: a Rohan hunter stood 30-40 s at a time
     * on the walk to player 1 (the native recover allows one hop a minute); no 1 u in 3 s and nobody sees him or the spot:
     * on to the next node of the route, one hop per 4 s; TT_VS_OLDFIN10J=1 */
{
    static struct { uint32_t e, t, hop; float p[3]; } tab[8];
    static uint32_t gen11; if (gen11 != fin11r_gen) { gen11 = fin11r_gen; memset(tab, 0, sizeof tab); }   /* (FIN11R) */
    int s, free_s = -1, old = 0, node, next; float here[3], q[3], view[3];
    static int lg;
    here[0] = MEMF(e + 0xF0u); here[1] = MEMF(e + 0xF4u); here[2] = MEMF(e + 0xF8u);
    for (s = 0; s < 8; ++s) { if (tab[s].e == e) break; if (free_s < 0 && (!tab[s].e || now - tab[s].t > 10000u)) free_s = s;
        if (tab[s].t < tab[old].t) old = s; }
    if (s == 8) { s = free_s >= 0 ? free_s : old; tab[s].e = e; tab[s].t = now; tab[s].hop = 0; memcpy(tab[s].p, here, sizeof here); return; }
    if (cq29_d2(here, tab[s].p) >= 1.0f) { tab[s].t = now; memcpy(tab[s].p, here, sizeof here); return; }
    if (now - tab[s].t < 3000u || (tab[s].hop && now - tab[s].hop < 4000u)) return;
    if (pt != FIN10K_P1 && (pt < 0 || pt >= cq45_npoints())) return;
    node = cq48_nearest(here, cq48_component);
    if (node < 0) return;
    next = fin10k_hop_next(pt, node);
    if (next < 0 || next == node) return;
    if (cq29_d2(here, cq48_graph->nodes[node].p) > 16.0f) next = node;   /* off the graph: first onto his own node */
    memcpy(q, cq48_graph->nodes[next].p, sizeof q);
    if (!sv26_ground26(q, 2.0f, 4.0f) || fabsf(q[2] - cq48_graph->nodes[next].p[2]) > 2.0f) return;
    memcpy(view, here, sizeof view); view[2] += 0.5f;
    if (sv26_seen(view)) return;
    memcpy(view, q, sizeof view); view[2] += 0.5f;
    if (sv26_seen(view)) return;
    sv_put(e, q); cq48_wake(e);
    tab[s].hop = now; tab[s].t = now; memcpy(tab[s].p, q, sizeof q);
    if (getenv("TT_VS_CQLOG") && lg++ < 30) tt_dbg("[FIN10J] hunter %08X hops %.1f %.1f %.1f -> node %d %.1f %.1f %.1f t %u\n",
        e, here[0], here[1], here[2], next, q[0], q[1], q[2], now - cq44_start);
}
/* (CQ10P2) Breached Wall, bots L_cq_r10: "[CQ14AA] hunter keeps walking the route at 14.7 u" hundreds of times; CQ14AA keeps a
 * FIN10K walker on the walk while 10 u or more of it is left and never asks whether it shrinks; three hunters stood 10-15 u
 * from player 1 for minutes and never swung (FIN10J's hop waits for nobody to see him, and player 1 sees him). Now: no 2 u off
 * the walk left in 4 s (and |dz| < 4) -> the chase straight at player 1, the order forced through, and no walk again for 8 s;
 * still stuck at the end of the straight step (FIN10I gives up) inside those 8 s -> let go, and not picked for 10 s, so
 * another orc comes. TT_VS_OLDCQ10P2=1: as jf3n. */
static struct { uint32_t e, t, noroute, banned; float best; } cq10p2_tab[8];
static int cq10p2_slot(uint32_t e, uint32_t now, int add)
{
    static uint32_t gen11; int s, free_s = -1, old = 0;
    if (gen11 != fin11r_gen) { gen11 = fin11r_gen; memset(cq10p2_tab, 0, sizeof cq10p2_tab); }
    for (s = 0; s < 8; ++s) {
        if (cq10p2_tab[s].e == e) return s;
        if (free_s < 0 && (!cq10p2_tab[s].e || (now - cq10p2_tab[s].t > 20000u && (int32_t)(now - cq10p2_tab[s].banned) >= 0))) free_s = s;
        if (cq10p2_tab[s].t < cq10p2_tab[old].t) old = s;
    }
    if (!add) return -1;
    s = free_s >= 0 ? free_s : old;
    memset(&cq10p2_tab[s], 0, sizeof cq10p2_tab[s]); cq10p2_tab[s].e = e; cq10p2_tab[s].t = now; cq10p2_tab[s].best = 1e30f;
    cq10p2_tab[s].noroute = cq10p2_tab[s].banned = now;
    return s;
}
static int cq10p2_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQ10P2"); return v; }
static int cq10p2_noroute(uint32_t e, uint32_t now)   /* 1: no FIN10K walk for this hunter now */
{
    int s = cq10p2_on() ? cq10p2_slot(e, now, 0) : -1;
    return s >= 0 && (int32_t)(now - cq10p2_tab[s].noroute) < 0;
}
static int cq10p2_banned(uint32_t e, uint32_t now)   /* 1: not to be picked as a hunter now */
{
    int s = cq10p2_on() ? cq10p2_slot(e, now, 0) : -1;
    return s >= 0 && (int32_t)(now - cq10p2_tab[s].banned) < 0;
}
static int cq10p2_stalled(uint32_t e, float left, float dz, uint32_t now)   /* the FIN10K walk gains nothing */
{
    int s;
    if (!cq10p2_on() || left >= 1e29f) return 0;
    s = cq10p2_slot(e, now, 1);
    if (cq10p2_tab[s].best >= 1e29f || left < cq10p2_tab[s].best - 2.0f) { cq10p2_tab[s].best = left; cq10p2_tab[s].t = now; return 0; }
    if (left < cq10p2_tab[s].best) cq10p2_tab[s].best = left;
    if (now - cq10p2_tab[s].t < 4000u || dz >= 4.0f) return 0;
    {
        int i; static int lg;
        for (i = 0; i < 256; ++i) if (cq_orders[i].actor == e) cq_orders[i].time = now - 5000u;
        cq10p2_tab[s].noroute = now + 8000u; cq10p2_tab[s].best = 1e30f; cq10p2_tab[s].t = now;
        if (getenv("TT_VS_CQLOG") && lg++ < 40) tt_dbg("[CQ10P2] t %u hunter %08X walk stalled at %.1f u left: straight at P1\n",
            now - cq44_start, e, left);
    }
    return 1;
}
static void cq10p2_release(uint32_t e, uint32_t now)   /* the straight step failed too, inside the no-walk time */
{
    int s = cq10p2_on() ? cq10p2_slot(e, now, 0) : -1; static int lg;
    if (s < 0 || (int32_t)(now - cq10p2_tab[s].noroute) >= 0) return;
    cq10p2_tab[s].banned = now + 10000u;
    if (getenv("TT_VS_CQLOG") && lg++ < 40) tt_dbg("[CQ10P2] t %u hunter %08X let go (no way to P1), not picked for 10 s\n",
        now - cq44_start, e);
}
/* (CQ10P3) Breached Wall, bots L_cq_r10: two Isengard soldiers stood the whole match at (-4.6, 7.0) / (-2, 3), 15 u short of B.
 * The walking graph has them on component 2, three cells (152, 153, 192 at x -6..-3, y 2..7) with no walk out to the main
 * component 1, where every route (flags, FIN10K to player 1) runs; their next node (191 at -1.22 3.74) was 3.6 u off and never
 * reached. Any Conquest soldier on such a small pocket (nearest cell of another component within 3.5 u, a main-component cell
 * within 8 u) for 3 s, with player 1 not within 6 u, is put on that main cell (ground checked), once per 5 s each. Seen or not:
 * the step is a few units. TT_VS_OLDCQ10P3=1: as jf3n. */
static void cq10p3_frame(uint32_t now)
{
    static struct { uint32_t e, t0, put; } tab[COOP_MAXCHARS];
    static uint32_t tick, gen11; static int lg;
    int i, s;
    if (getenv("TT_VS_OLDCQ10P3") || !cq44_simple() || !cq48_graph || !cq29_enabled || cq29_winner || cq48_component < 0) return;
    if (gen11 != fin11r_gen) { gen11 = fin11r_gen; memset(tab, 0, sizeof tab); }
    if (now - tick < 500u) return;
    tick = now;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float here[3], q[3]; int na, nm, free_s = -1;
        if (e == coop_first_char || e == coop_p2 || cq_party_actor(e) || (!cq_soldier(e, 0) && !cq_soldier(e, 1)) || !cq_alive(e)) continue;
        for (s = 0; s < COOP_MAXCHARS; ++s) { if (tab[s].e == e) break;
            if (free_s < 0 && (!tab[s].e || (!tab[s].t0 && now - tab[s].put > 30000u))) free_s = s; }
        here[0] = MEMF(e + 0xF0u); here[1] = MEMF(e + 0xF4u); here[2] = MEMF(e + 0xF8u);
        na = cq48_nearest(here, -1);
        if (na < 0 || (int)cq48_graph->nodes[na].component == cq48_component || cq29_d2(here, cq48_graph->nodes[na].p) > 3.5f * 3.5f
            || fabsf(here[2] - cq48_graph->nodes[na].p[2]) > 3.0f || (nm = cq48_nearest(here, cq48_component)) < 0
            || cq29_d2(here, cq48_graph->nodes[nm].p) > 8.0f * 8.0f
            || (coop_va_ok(coop_first_char, 0x100u) && cq_distance2(e, coop_first_char) < 6.0f * 6.0f)) {
            if (s < COOP_MAXCHARS) tab[s].t0 = 0;
            continue;
        }
        if (s == COOP_MAXCHARS) { if (free_s < 0) continue; s = free_s; tab[s].e = e; tab[s].t0 = 0; tab[s].put = now - 5000u; }
        if (!tab[s].t0) { tab[s].t0 = now | 1u; continue; }
        if (now - tab[s].t0 < 3000u || now - tab[s].put < 5000u) continue;
        memcpy(q, cq48_graph->nodes[nm].p, sizeof q);
        if (!sv26_ground26(q, 2.0f, 4.0f) || fabsf(q[2] - cq48_graph->nodes[nm].p[2]) > 2.0f) continue;
        sv_put(e, q); cq48_wake(e);
        tab[s].put = now; tab[s].t0 = 0;
        if (getenv("TT_VS_CQLOG") && lg++ < 40) tt_dbg("[CQ10P3] t %u soldier %08X on pocket component %d node %d (%.1f %.1f %.1f) -> node %d %.1f %.1f %.1f\n",
            now - cq44_start, e, (int)cq48_graph->nodes[na].component, na, here[0], here[1], here[2], nm, q[0], q[1], q[2]);
    }
}
static void cqd_frame(uint32_t now)   /* (C7H3) */
{
    static const float up[5] = { 0.0f, 4.0f, 8.0f, 12.0f, 16.0f };
    int i, k, lvl = 0, pv = cq_player_villain(), enemy = pv ? 1 : 0, m, n = 0;
    uint32_t pick[6], prior[6], prior_until[6]; float pd[6]; int prior_walk[6];
    int keep_hunt = !getenv("TT_VS_OLDCQ14AA");
    if (!cq43_solo() || !cq29_enabled || cq29_winner || getenv("TT_VS_CQNODYN")) return;
    if ((int32_t)(now - cqd_t) > 0) { cqd_heat -= (float)(now - cqd_t) / 10000.0f; if (cqd_heat < 0.0f) cqd_heat = 0.0f; }
    cqd_t = now;
    while (lvl < 4 && cqd_heat >= up[lvl + 1]) ++lvl;
    if (lvl > cqd_lvl) {
        char txt[64]; const char *f = cq_fac(!pv);
        if (!f || !*f) f = pv ? "ROHAN" : "ISENGARD";
        cqd_lvl = lvl;
        snprintf(txt, sizeof txt, tt_mode_text("%s GROWS FURIOUS", "%s SE ENFURECE"), f);
        vs_notice_post(txt, 2500u, 0, pv ? 0xFFFFB050u : 0xFF6060FFu, !getenv("TT_VS_OLDCQ10X"));   /* (CQ10X forced) */
        tt_dbg("[C7D] heat up: level %d heat %.1f kills %d t %u\n", lvl, cqd_heat, cqd_kills, now - cq44_start);
    } else if (lvl < cqd_lvl && cqd_heat < up[cqd_lvl] - 2.5f) {
        cqd_lvl = lvl; tt_dbg("[C7D] heat down: level %d heat %.1f t %u\n", lvl, cqd_heat, now - cq44_start);
    }
    if (now - cqd_hunt < 3000u) {
        static uint32_t rw;   /* (FIN10H) the walkers keep walking between the picks */
        if (now - rw >= 400u && !getenv("TT_VS_OLDFIN10H")) {
            rw = now;
            for (k = 0; k < 6; ++k) {
                float p[3], d, dz; int pt = cqd_h_walk[k]; uint32_t e = cqd_h_e[k];
                if (!e || (int32_t)(now - cqd_h_until[k]) >= 0 || !cq_alive(e)) continue;
                d = cq_distance2(e, coop_first_char);
                dz = fabsf(MEMF(e + 0xF8u) - MEMF(coop_first_char + 0xF8u));
                if (pt < 0) {   /* (FIN10I) the engine's chase stops a hunter 10-15 u short of player 1 (Amon Hen: one stood at
                     * 14.6 u for a minute, never swinging); no gain in 2 s, he steps right up, then the attack again */
                    if (!getenv("TT_VS_OLDFIN10I") && d < 30.0f * 30.0f && dz < 4.0f && fin10i_close(e, d, now)
                        && cq48_graph && !getenv("TT_VS_OLDFIN10J")) {   /* (FIN10J) a wall between: the route again, to 10 u */
                        int j, best_pt = -1; float bd = 1e30f, here[3];
                        if (cq10p2_noroute(e, now)) {   /* (CQ10P2) the walk stalled before and now the straight step too: let go */
                            cq10p2_release(e, now); cqd_h_e[k] = 0; cqd_h_until[k] = now;
                            continue;
                        }
                        if (fin10k_field(now) && fin10k_left(e) >= 10.0f && fin10k_left(e) < 1e29f) {   /* (FIN10K) round to him */
                            static int lk; cqd_h_walk[k] = FIN10K_P1; cqd_h_deep[k] = 0;
                            if (getenv("TT_VS_CQLOG") && lk++ < 20) tt_dbg("[FIN10K] hunter %08X %.1f u off, a wall between: %.1f u round to P1\n", e, sqrtf(d), fin10k_left(e));
                            continue;
                        }
                        here[0] = MEMF(coop_first_char + 0xF0u); here[1] = MEMF(coop_first_char + 0xF4u); here[2] = MEMF(coop_first_char + 0xF8u);
                        for (j = 0; j < cq45_npoints(); ++j) { float q = cq29_d2(here, cq29_points[j].p); if (q < bd) { bd = q; best_pt = j; } }
                        if (best_pt >= 0) { static int lg; cqd_h_walk[k] = best_pt; cqd_h_deep[k] = 1;
                            if (getenv("TT_VS_CQLOG") && lg++ < 20) tt_dbg("[FIN10J] hunter %08X %.1f u off, a wall between: route to %c\n", e, sqrtf(d), 'A' + best_pt); }
                    }
                    continue;
                }
                if (pt == FIN10K_P1) {   /* (FIN10K) on the graph to player 1: the chase once the walk left is short */
                    float left = fin10k_field(now) ? fin10k_left(e) : 1e30f;
                    if (left < 10.0f || left >= 1e29f) { cqd_h_walk[k] = -1; cq_engage(e, coop_first_char, now); continue; }
                    if (cq10p2_stalled(e, left, dz, now)) { cqd_h_walk[k] = -1; cq_engage(e, coop_first_char, now); continue; }   /* (CQ10P2) */
                    if (fin10k_step(e, p)) cq33_move(e, p);
                    fin10j_hop(e, pt, now);
                    continue;
                }
                if (d < (cqd_h_deep[k] ? 10.0f * 10.0f : 30.0f * 30.0f)) { cqd_h_walk[k] = -1; cqd_h_deep[k] = 0; cq_engage(e, coop_first_char, now); continue; }
                if (!getenv("TT_VS_OLDFIN10I") && dz < 8.0f && pt < cq45_npoints()) {   /* (FIN10I) at the point and player 1
                     * still beyond: the walker stood on the point for good (level 10, ~2 min to close in); straight to him */
                    float here[3]; here[0] = MEMF(e + 0xF0u); here[1] = MEMF(e + 0xF4u); here[2] = MEMF(e + 0xF8u);
                    if (cq29_d2(here, cq29_points[pt].p) < 12.0f * 12.0f) { fin10i_step(e, now); continue; }
                }
                if (!getenv("TT_VS_OLDFIN10L")) memcpy(p, cq29_points[pt].p, sizeof p);   /* (FIN10L) cq7h_route leaves p as it is one node short of the point */
                if (cq48_graph ? cq48_route(e, pt, now, p, 0) : cq7h_on() && cq7h_route(e, pt, p)) cq33_move(e, p);
                if (cq48_graph && !getenv("TT_VS_OLDFIN10J")) fin10j_hop(e, pt, now);
            }
        }
        return;
    }
    cqd_hunt = now;
    if (!cq_alive(coop_first_char) || coop_down[0]) return;
    m = 1 + cqd_lvl;
    {   /* (FIN10E) one hunter at a quiet heat left the rest of the army on its points, "the orcs stand dumb and never come for
         * you": two at least, a third with 10 or more of them about, and from 90 u; TT_VS_OLDFIN10E=1 */
        float reach = 70.0f;
        if (!getenv("TT_VS_OLDFIN10E")) {
            int army = 0;
            for (i = 0; i < coop_nchars; ++i) if (cq_soldier(coop_chars[i], enemy) && !cq_party_actor(coop_chars[i])) ++army;
            m = 2 + cqd_lvl + (army >= 10); reach = 90.0f;
            if (cq2_on() && !getenv("TT_VS_OLDCQ2H")) {   /* (CQ2H) Amon Hen: 3-6 of 10 hunted player 1 all match, from 90 u (and the
                * two nearest from 200 u when none was near), and the war for A, B and C was never seen; now one or two from 60 u,
                * a third when they are furious, and the rest keep to the points */
                m = 1 + (cqd_lvl >= 2) + (cqd_lvl >= 4 && army >= 10); reach = 60.0f;
            }
        }
        if (m > 6) m = 6;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float d;
        if (!cq_soldier(e, enemy) || cq_party_actor(e) || cqw_held(e, now) || cq10p2_banned(e, now)) continue;   /* (CQ10P2) */
        d = cq_distance2(e, coop_first_char);
        if (!(d < reach * reach) || fabsf(MEMF(e + 0xF8u) - MEMF(coop_first_char + 0xF8u)) > 8.0f) continue;
        if (cq2_on() && !getenv("TT_VS_OLDCQ2H") && d > 25.0f * 25.0f) {   /* (CQ2H) one holding or taking a flag stays on it */
            int j, on = 0; for (j = 0; j < cq45_npoints(); ++j) if (cq29_in(e, j)) { on = 1; break; }
            if (on) continue;
        }
        for (k = n < m ? n : m - 1; k > 0 && pd[k - 1] > d; --k) { pick[k] = pick[k - 1]; pd[k] = pd[k - 1]; }
        if (n < m || d < pd[k]) { pick[k] = e; pd[k] = d; if (n < m) ++n; }
    }
    if (!n && !getenv("TT_VS_OLDFIN10G") && (!cq2_on() || getenv("TT_VS_OLDCQ2H"))) {   /* (FIN10G) Amon Hen is wide: nobody of theirs within reach and he walked alone the
         * whole round; then the two nearest out to 200 u, whatever the height, come for him; TT_VS_OLDFIN10G=1 */
        int m2 = m < 2 ? m : 2;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float d;
            if (!cq_soldier(e, enemy) || cq_party_actor(e) || cqw_held(e, now) || cq10p2_banned(e, now)) continue;   /* (CQ10P2) */
            d = cq_distance2(e, coop_first_char);
            if (!(d < 200.0f * 200.0f)) continue;
            for (k = n < m2 ? n : m2 - 1; k > 0 && pd[k - 1] > d; --k) { pick[k] = pick[k - 1]; pd[k] = pd[k - 1]; }
            if (n < m2 || d < pd[k]) { pick[k] = e; pd[k] = d; if (n < m2) ++n; }
        }
    }
    }
    if (keep_hunt) {
        memcpy(prior, cqd_h_e, sizeof prior);
        memcpy(prior_until, cqd_h_until, sizeof prior_until);
        memcpy(prior_walk, cqd_h_walk, sizeof prior_walk);
    }
    memset(cqd_h_e, 0, sizeof cqd_h_e);
    {   /* (FIN10H) the engine's own chase gives up past ~95 u (Deeping level 10: a hunter stood 98 u off all round); a far one
         * walks the graph to the point nearest player 1, then the chase; TT_VS_OLDFIN10H=1 */
        int near_pt = -1, j; float nd = 1e30f, here[3];
        here[0] = MEMF(coop_first_char + 0xF0u); here[1] = MEMF(coop_first_char + 0xF4u); here[2] = MEMF(coop_first_char + 0xF8u);
        if (!getenv("TT_VS_OLDFIN10H")) for (j = 0; j < cq45_npoints(); ++j) {
            float d = cq29_d2(here, cq29_points[j].p); if (d < nd) { nd = d; near_pt = j; } }
        for (k = 0; k < n; ++k) {
            float p[3]; int walked = 0;
            cqd_h_e[k] = pick[k]; cqd_h_until[k] = now + 3500u; cqd_h_walk[k] = -1; cqd_h_deep[k] = 0;
            if (keep_hunt) {
                int old;
                for (old = 0; old < 6; ++old)
                    if (prior[old] == pick[k] && (int32_t)(now - prior_until[old]) < 0) break;
                if (old < 6) {
                    uint32_t c = MEM32(pick[k] + 0x494u);
                    int attacking = prior_walk[old] < 0 && pd[k] < 64.0f &&
                        coop_va_ok(c, 0x240u) && MEM32(c + 4u) == pick[k] && MEM32(c + 0x98u) == coop_first_char &&
                        MEM32(c + 0x108u) && cq14n_clear_melee(pick[k], coop_first_char);
                    if (prior_walk[old] == FIN10K_P1 && !cq10p2_noroute(pick[k], now) && fin10k_field(now)) {   /* (CQ10P2: not after a stall) */
                        float left = fin10k_left(pick[k]);
                        if (left >= 10.0f && left < 1e29f) cqd_h_walk[k] = FIN10K_P1;
                    }
                    if (attacking || cqd_h_walk[k] == FIN10K_P1) {
                        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14AA] t %u hunter %08X keeps %s at %.1f u\n",
                            now, pick[k], attacking ? "fighting" : "walking the route", sqrtf(pd[k]));
                        continue;
                    }
                }
            }
            if (!cq10p2_noroute(pick[k], now) && fin10k_field(now)) {   /* (FIN10K) far, or near with a much longer walk (a wall between): the graph to him; (CQ10P2) not after a stall */
                float left = fin10k_left(pick[k]), eu = sqrtf(pd[k]);
                if (left < 1e29f && left >= 10.0f && (eu > 30.0f || left > eu * 1.5f + 8.0f) && fin10k_step(pick[k], p)
                    && cq33_move(pick[k], p)) {
                    cqd_h_walk[k] = FIN10K_P1;
                    if (getenv("TT_VS_CQLOG")) { static int lk; if (lk++ < 30) tt_dbg("[FIN10K] hunter %08X %.1f u off walks %.1f u to P1\n", pick[k], eu, left); }
                    continue;
                }
            }
            if (near_pt >= 0 && !getenv("TT_VS_OLDFIN10L")) memcpy(p, cq29_points[near_pt].p, sizeof p);   /* (FIN10L) Amon Hen: one node short of
             * the point cq7h_route returns 1 and leaves p unset, the walker went for stack garbage and stood 100-120 u off all match */
            if (near_pt >= 0 && pd[k] > 30.0f * 30.0f
                && (cq48_graph ? cq48_route(pick[k], near_pt, now, p, 0) : cq7h_on() && cq7h_route(pick[k], near_pt, p)))
                walked = cq33_move(pick[k], p);
            if (!walked) cq_engage(pick[k], coop_first_char, now); else cqd_h_walk[k] = near_pt;
            if (walked && getenv("TT_VS_CQLOG")) { static int lw; if (lw++ < 20) tt_dbg("[FIN10H] hunter %08X %.1f u off walks to %c\n", pick[k], sqrtf(pd[k]), 'A' + near_pt); }
        }
    }
    if (n && getenv("TT_VS_CQLOG")) { static int lg; if (lg++ < 120) tt_dbg("[C7D] hunters t %u level %d heat %.1f n %d nearest %.1f\n", now - cq44_start, cqd_lvl, cqd_heat, n, sqrtf(pd[0])); }
    if (n && getenv("TT_VS_CQLOG")) { static int lp; uint32_t p = coop_first_char, e = pick[0], c = MEM32(e + 0x494u);   /* (FIN10F probe) */
        if (lp++ < 12) tt_dbg("[FIN10P] P1 role %u m %08X %08X %08X | hunter %08X role %u m %08X %08X %08X ctl tgt %08X d %.1f | P1 %.1f %.1f %.1f hunter %.1f %.1f %.1f node %d/%d comp %d\n",
            MEM32(p + 0x114u), MEM32(p + 0x3A0u), MEM32(p + 0x3A4u), MEM32(p + 0x3A8u), e, MEM32(e + 0x114u), MEM32(e + 0x3A0u),
            MEM32(e + 0x3A4u), MEM32(e + 0x3A8u), coop_va_ok(c, 0x240u) ? MEM32(c + 0x98u) : 0u, sqrtf(pd[0]),
            MEMF(p + 0xF0u), MEMF(p + 0xF4u), MEMF(p + 0xF8u), MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u),
            fin10p_node(p), fin10p_node(e), cq48_component); }
}
#define CQS_N 64
static struct { uint32_t e, t, last; float p[3]; int n, puts; } cqs_tab[CQS_N];
static unsigned cqs_drops[6], cqs_engages, cqs_frozen_n;   /* (C7I2) */
static void fin11r_round_reset(uint32_t now)   /* (FIN11R) Restart Match / play again keeps the level and its soldiers: their
     * round-1 records (recover counts that retire them, hunters' walks and steps, stuck clocks) and their old targets
     * carried over and the second round's orcs stood dumb; all cleared; TT_VS_OLDFIN11R=1 */
{
    int i, k, cleared = 0;
    ++fin11r_gen;
    if ((cq_asc_hero || cq_asc_swapped) && !getenv("TT_VS_OLDFIN11S")
        && (getenv("TT_VS_OLDCQ12A") || cq12a_lv == coop_level_n + 1u)) fin11s_demote = 1;   /* (FIN11S, CQ12A: same level only) */
    else if ((cq_asc_hero || cq_asc_swapped) && getenv("TT_VS_CQLOG")) tt_dbg("[CQ12A] new level: no back-to-soldier swap (the bodies are fresh)\n");
    memset(cq48_units, 0, sizeof cq48_units); memset(cq48_move_diag, 0, sizeof cq48_move_diag);
    for (k = 0; k < 6; ++k) { cqd_h_until[k] = 0; cqd_h_walk[k] = -1; cqd_h_deep[k] = 0; }
    fin10k_root = -1; fin10k_t = 0; fin10k_g = 0;
    memset(cqs_tab, 0, sizeof cqs_tab); cqs_frozen_n = 0;
    memset(cqw_hold_e, 0, sizeof cqw_hold_e); memset(cqw_hold_t, 0, sizeof cqw_hold_t); cqw_nhold = 0;
    for (i = 0; i < coop_nchars; ++i) {   /* the old fight's targets dropped: the engine and the orders pick anew */
        uint32_t e = coop_chars[i], c;
        if (!coop_va_ok(e, 0x500u) || e == coop_first_char || e == coop_p2) continue;
        if (!cq_soldier(e, 0) && !cq_soldier(e, 1)) continue;
        c = MEM32(e + 0x494u);
        if (coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e && MEM32(c + 0x98u)) { MEM32(c + 0x98u) = 0; MEM32(c + 0x9Cu) = 0; ++cleared; }
    }
    tt_dbg("[FIN11R] new round t %u: soldier tables cleared, %d old targets dropped\n", now, cleared);
}
static int cqs_frozen(uint32_t e, uint32_t now)   /* (C7I2) stuck 16 s away from his point: not counted at a point */
{
    int s;
    if (getenv("TT_VS_CQFROZENCOUNT")) return 0;
    if (cqx_dir_on() && !getenv("TT_VS_OLDCQXZ")) return 0;   /* (CQXZ) the CQX director walks them; still on a flag is taking it */
    for (s = 0; s < CQS_N; ++s) if (cqs_tab[s].e == e)
        return now - cqs_tab[s].last < 3000u && now - cqs_tab[s].t >= 16000u;
    return 0;
}
static void cqs_frame(uint32_t now)   /* (C7H4) Amon Hen: the stuck, the fallen, the stalemate. TT_VS_CQNOSTUCK off */
{
    static uint32_t tick, changed; static int owners[CQ_MAXPTS];
    int i, k, s, enemy = cq_player_villain() ? 1 : 0;
    if (!cq43_solo() || !cq29_enabled || cq29_winner || !cq7h_on() || cq48_graph || getenv("TT_VS_CQNOSTUCK")) return;
    if (now - tick < 1000u) return;
    tick = now;
    if (getenv("TT_VS_CQLOG")) f1a_follow(now);
    if (now - cq44_start < 8000u) return;   /* (C7H4b) not yet placed */
    if (getenv("TT_VS_CQLOG")) f1a_dump();
    {   int diff = 0;
        for (k = 0; k < cq45_npoints(); ++k) if (cq29_points[k].owner && owners[k] != cq29_points[k].owner) { owners[k] = cq29_points[k].owner; diff = 1; }   /* (C7H4b) */
        if (diff || !changed || now - changed > 600000u) changed = now;
        else if (now - changed > 60000u) {
            char txt[64]; const char *f = cq_fac(!cq_player_villain());
            if (!f || !*f) f = cq_player_villain() ? "ROHAN" : "ISENGARD";
            cqs_surge_until = now + 25000u; changed = now;
            snprintf(txt, sizeof txt, tt_mode_text("%s ATTACKS!", "%s AL ATAQUE"), f);
            vs_notice_post(txt, 2500u, 0, cq_player_villain() ? 0xFFFFB050u : 0xFF6060FFu, !getenv("TT_VS_OLDCQ10X"));   /* (CQ10X forced) */
            cq45_plan = 0; cq33_push = now - 4000u;
            tt_dbg("[C7H4] stalemate: surge on %d t %u\n", cq45_attack[enemy], now - cq44_start);
        }
    }
    if (cqx_dir_on()) return; /* CQX has already handled navigation and recovery. */
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], foe; float here[3], q[3], view[3], best = 1e30f, d2e; int side, near = 0, slot = -1, point = -1, j;
        side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (side < 0 || cq_party_actor(e) || !cq_alive(e) || e == coop_first_char) continue;
        sv26_xyz26(e, here);
        for (k = 0; k < CQ7H_N; ++k) { float d = cq29_d2(here, cq7h_node[k]); if (d < best) { best = d; near = k; } }
        for (s = 0; s < CQS_N; ++s) if (cqs_tab[s].e == e) { slot = s; break; }
        if (slot < 0) {
            for (s = 0; s < CQS_N; ++s) if (!cqs_tab[s].e || now - cqs_tab[s].last > 5000u) { slot = s; break; }
            if (slot < 0) continue;
            cqs_tab[slot].e = e; cqs_tab[slot].t = now; cqs_tab[slot].n = 0; cqs_tab[slot].puts = 0; memcpy(cqs_tab[slot].p, here, sizeof here);
        }
        cqs_tab[slot].last = now;
        if (here[2] < cq7h_node[near][2] - 25.0f) {   /* fallen through the world */
            /* (CQ2E) a foe that fell put back on the nearest node out of the players' reach and sight: as Isengard the
             * Rohan men falling through by B (335,-110) were put on B's own node, 3-8 u from the player, seen.
             * TT_VS_OLDCQ2E=1: the nearest node. */
            if (!getenv("TT_VS_OLDCQ2E") && cq2_actor_hostile(e)) {
                int z, pick = -1; float bd2 = 1e30f, v[3];
                for (z = 0; z < CQ7H_N; ++z) {
                    float d = cq29_d2(here, cq7h_node[z]);
                    memcpy(v, cq7h_node[z], sizeof v); v[2] += 1.0f;
                    if (d < bd2 && cq2_player_d(cq7h_node[z]) >= CQ2_RESEAT_MIN && !sv26_seen(v)) { bd2 = d; pick = z; }
                }
                if (pick >= 0 && pick != near) {
                    static int cq2e_lg;
                    if (cq2e_lg++ < 40) tt_dbg("[CQ2E] fallen %08X put on node %d, not %d (%.1f u from a player)\n", e, pick, near, cq2_player_d(cq7h_node[near]));
                    near = pick;
                }
            }
            memcpy(q, cq7h_node[near], sizeof q); q[2] += 0.3f;
            sv_put(e, q);
            tt_dbg("[C7H4] fallen %08X side %d at %.1f %.1f %.1f -> node %d\n", e, side, here[0], here[1], here[2], near);
            cqs_tab[slot].t = now; memcpy(cqs_tab[slot].p, q, sizeof q); continue;
        }
        {   /* (C7I2) a target he can never reach: the hidden twin, a dead or gone actor, or one far off */
            uint32_t c = MEM32(e + 0x494u), tg = coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e ? MEM32(c + 0x98u) : 0;
            if (tg >= 0x10000u && !getenv("TT_VS_CQKEEPTGT")) {
                int bad = tg == coop_p2 || tg == coop_twin ? 1 : !coop_va_ok(tg, 0x500u) ? 2 : (int32_t)MEM32(tg + 0x2FCu) <= 0 ? 3
                    : cq_distance2(e, tg) > 60.0f * 60.0f ? 5 : 0;
                if (tg == coop_first_char && bad != 2) bad = 0;
                if (bad) {
                    MEM32(c + 0x98u) = 0; MEM32(c + 0x9Cu) = 0; ++cqs_drops[bad];
                    if (getenv("TT_VS_CQLOG")) { static int lg; if (lg++ < 60) tt_dbg("[C7I2] drop target %08X of %08X side %d why %d type %u dist %.1f state %u\n",
                        tg, e, side, bad, coop_va_ok(tg, 0x118u) ? MEM32(tg + 0x114u) : 0u, bad == 2 ? -1.0f : sqrtf(cq_distance2(e, tg)), MEM32(e + 0x408u)); }
                    tg = 0;
                }
            }
            if (!tg && !getenv("TT_VS_CQNOENGAGE") && coop_va_ok(c, 0x240u)) {   /* (C7I2) a foe at hand: fight him, not the order */
                float d2f; uint32_t f = cq_nearest(e, side, &d2f);
                if (f && d2f < 12.0f * 12.0f && fabsf(MEMF(f + 0xF8u) - here[2]) < 4.0f && cq_engage(e, f, now)) {
                    ++cqs_engages;
                    if (getenv("TT_VS_CQLOG")) { static int lg; if (lg++ < 40) tt_dbg("[C7I2] engage %08X side %d foe %08X at %.1f\n", e, side, f, sqrtf(d2f)); }
                }
            }
        }
        if (cqx_dir_on()) continue;   /* (CQXD) the director walks them */
        if (cqw_held(e, now)) { cqs_tab[slot].t = now; memcpy(cqs_tab[slot].p, here, sizeof here); continue; }   /* (C7I2) a squad waiting at its base */
        if (cq29_d2(here, cqs_tab[slot].p) > 2.25f) { memcpy(cqs_tab[slot].p, here, sizeof here); cqs_tab[slot].t = now; cqs_tab[slot].n = 0; cqs_tab[slot].puts = 0; continue; }
        if (now - cqs_tab[slot].t < 8000u) continue;
        foe = cq_nearest(e, side, &d2e);
        if (foe && d2e < 100.0f) { cqs_tab[slot].t = now; continue; }   /* fighting */
        for (j = 0; j < cq33_nmarch[side]; ++j) if (cq46_duty[side][j].e == e) { point = cq46_duty[side][j].point; break; }
        if (point < 0) point = cq45_attack[side] >= 0 ? cq45_attack[side] : cq45_defend[side];
        if (point < 0 || point >= cq45_npoints() || cq29_in(e, point)) { cqs_tab[slot].t = now; continue; }
        memcpy(q, cq29_points[point].p, sizeof q);
        if (!cq7h_route(e, point, q)) continue;
        if (cqs_tab[slot].n == 0) {   /* first: ordered again */
            int ok = cq33_move(e, q); uint32_t c = MEM32(e + 0x494u);
            cqs_tab[slot].n = 1; cqs_tab[slot].t = now;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[C7H4] stuck %08X side %d at %.1f %.1f: ordered to %c again (C7I2: move %d state %u flags %08X target %08X puts %d)\n", e, side, here[0], here[1], 'A' + point,
                ok, MEM32(e + 0x408u), coop_va_ok(c, 0x240u) ? MEM32(c) : 0u, coop_va_ok(c, 0x240u) ? MEM32(c + 0x98u) : 0u, cqs_tab[slot].puts);
            continue;
        }
        if (near != cq7h_at[point]) memcpy(q, cq7h_node[near + (cq7h_at[point] > near ? 1 : -1)], sizeof q);   /* (C7H4b) one node on */
        memcpy(view, here, sizeof view); view[2] += 1.0f;
        if (sv26_seen(view)) { cqs_tab[slot].t = now - 6000u; continue; }
        memcpy(view, q, sizeof view); view[2] += 1.0f;
        if (sv26_seen(view)) { cqs_tab[slot].t = now - 6000u; continue; }
        q[2] += 0.3f; sv_put(e, q);
        if (++cqs_tab[slot].puts >= 2) { cq48_wake(e); cqs_tab[slot].puts = 0; tt_dbg("[C7I2] woken %08X state %u\n", e, MEM32(e + 0x408u)); }   /* (C7I2) */
        { float r[3]; memcpy(r, cq29_points[point].p, sizeof r); if (cq7h_route(e, point, r)) cq33_move(e, r); }
        tt_dbg("[C7H4] stuck %08X side %d at %.1f %.1f %.1f: put on the way to %c at %.1f %.1f %.1f\n", e, side, here[0], here[1], here[2], 'A' + point, q[0], q[1], q[2]);
        cqs_tab[slot].n = 0; cqs_tab[slot].t = now; memcpy(cqs_tab[slot].p, q, sizeof q);
    }
    {   static uint32_t lt; unsigned fz = 0; int s2;   /* (C7I2) the tally, every 30 s */
        for (s2 = 0; s2 < CQS_N; ++s2) if (cqs_tab[s2].e && cqs_frozen(cqs_tab[s2].e, now)) ++fz;
        cqs_frozen_n = fz;
        if (now - lt >= 30000u) { lt = now; tt_dbg("[C7I2] tally t %u drops twin %u gone %u dead %u far %u engages %u frozen now %u\n",
            now - cq44_start, cqs_drops[1], cqs_drops[2], cqs_drops[3], cqs_drops[5], cqs_engages, fz); }
    }
}
static void cq_unstick(uint32_t now)   /* (C7T6) player 1 held in a state waiting for INP_EXPIRED: the T-pose */
{
    static uint32_t a0, st = ~0u, st_t, lt; static int tries, n;
    uint32_t a = coop_first_char, s, wait;
    if (getenv("TT_VS_CQNOUNSTICK") || coop_depth || !coop_va_ok(a, 0x500u) || coop_down[0]) { st = ~0u; return; }
    s = MEM32(a + 0x41Cu);
    if (a != a0 || s != st) { a0 = a; st = s; st_t = now; tries = 0; return; }
    wait = s == 22u ? 600u : s == 23u || s == 24u ? 600u : 2000u;   /* (C7H4) */   /* (C7H3) 23/24: about 0.5-0.8 s; 39 s in 24 in the playtest */
    if (getenv("TT_VS_C7T6SCAN") && s == 22u && now - st_t > wait && (tries == 0 || now - lt > 300u) && tries < 60) {   /* (C7T6, research) which input takes him out of 22 */
        const char *l = getenv("TT_VS_C7T6SCAN"); int k = tries; uint32_t in;
        while (k > 0 && l) { l = strchr(l, ','); if (l) ++l; --k; }
        if (!l || !*l) return;
        in = (uint32_t)atoi(l);
        lt = now; tries++;
        tt_dbg("[C7T6SCAN] %u ms in 22 (accepts %08X %08X, pending %08X %08X): input %u\n", now - st_t, MEM32(a + 0x414u), MEM32(a + 0x410u), MEM32(a + 0x3E4u), MEM32(a + 0x3E0u), in);
        coop_hero_state(a, in);
        return;
    }
    if ((s == 22u || s == 11u || s == 13u || s == 46u || s == 49u || s == 56u || s == 57u || s == 23u || s == 24u) && now - st_t > wait && (tries == 0 || now - lt > 1000u) && tries < (getenv("TT_VS_OLDREV2B") ? 2 : 12)) {
        static const uint32_t rv2_in[2][3] = { { 11u, 5u, 30u }, { 30u, 5u, 11u } };   /* (REV2B) the ways out, in turn */
        uint32_t in = !getenv("TT_VS_OLDREV2B") ? rv2_in[s == 22u || s == 23u || s == 24u ? 0 : 1][tries % 3]
            : s == 23u || s == 24u ? (tries == 0 ? 11u : 5u) : tries >= 1 ? 5u : s == 22u ? 11u : 30u;   /* (C7H3) */   /* (22 takes INP_LOOPED, 11: to 23, its usual way out -- an input scan, bot runs; it never took 30) */
        lt = now; tries++;
        if (n++ < 60) tt_dbg("[C7T6] player 1 %08X %u ms in state %u (time %.2f, accepts %08X %08X, pending %08X %08X): input %u raised\n", a, now - st_t, s, MEMF(a + 0x420u), MEM32(a + 0x414u), MEM32(a + 0x410u), MEM32(a + 0x3E4u), MEM32(a + 0x3E0u), in);
        coop_hero_state(a, in);
    }
}
/* (REV4F) player 1 frozen: the stick held, no press, no blow taken, the same state, not moving -- logged, and the ways out raised */
static void rev4f_watch(uint32_t now)
{
    extern int16_t tt_vs_stick[2][2];
    static uint32_t a0, t0, st0, lt, tt; static float p0[2]; static int32_t h0; static int tries, n;
    static uint32_t rev4g_low; static float rev4g_d0[2]; static int rev4g_turned;   /* (REV4G) the stick's first way, turned since */
    uint32_t a = coop_first_char, s; float m, dx, dy; int32_t h;
    if (getenv("TT_VS_OLDREV4F") || !(cq_on() || sv_on()) || vs_state != 0 || coop_depth || !coop_va_ok(a, 0x500u) || coop_down[0] || vs_fell[0]) { t0 = 0; return; }
    s = MEM32(a + 0x41Cu); h = (int32_t)MEM32(a + 0x2FCu);
    m = sqrtf((float)tt_vs_stick[0][0] * (float)tt_vs_stick[0][0] + (float)tt_vs_stick[0][1] * (float)tt_vs_stick[0][1]) / 32767.0f;
    dx = MEMF(a + 0xF0) - p0[0]; dy = MEMF(a + 0xF4) - p0[1];
    if (!getenv("TT_VS_OLDREV4G") && m < 0.55f && t0 && a == a0) {   /* (REV4G) let go a moment: flicked through the middle */
        if (!rev4g_low) rev4g_low = now | 1u;
        if (now - rev4g_low < 400u) return;
    } else if (m >= 0.55f) rev4g_low = 0;
    if (a != a0 || !t0 || m < 0.55f || s != st0 || h < h0 || dx * dx + dy * dy > 0.25f
        || (vs_atk_t[0] && now - vs_atk_t[0] < 1500u) || (vs_guard_t[0] && now - vs_guard_t[0] < 1500u)) {
        a0 = a; t0 = now | 1u; st0 = s; h0 = h; p0[0] = MEMF(a + 0xF0); p0[1] = MEMF(a + 0xF4); tries = 0;
        rev4g_low = 0; rev4g_turned = 0; rev4g_d0[0] = m > 0.0f ? (float)tt_vs_stick[0][0] / (32767.0f * m) : 0.0f; rev4g_d0[1] = m > 0.0f ? (float)tt_vs_stick[0][1] / (32767.0f * m) : 0.0f;
        return;
    }
    if (m >= 0.55f && ((float)tt_vs_stick[0][0] * rev4g_d0[0] + (float)tt_vs_stick[0][1] * rev4g_d0[1]) / (32767.0f * m) < 0.35f) rev4g_turned = 1;
    h0 = h;
    if (now - t0 < 2500u) return;
    if (n < 80 && (!lt || now - lt >= 1000u)) {
        lt = now | 1u; ++n;
        tt_dbg("[REV4F] P1 %08X %u ms still, stick %.2f: state %u (time %.2f, accepts %08X %08X, pending %08X %08X) at %.1f %.1f %.1f hp %d tries %d turned %d %s\n",
            a, now - t0, m, s, MEMF(a + 0x420u), MEM32(a + 0x414u), MEM32(a + 0x410u), MEM32(a + 0x3E4u), MEM32(a + 0x3E0u),
            MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8), h, tries, rev4g_turned, cq_on() ? "CQ" : "SV");
    }
    if (!rev4g_turned && !getenv("TT_VS_OLDREV4G")) return;   /* (REV4G) the same way all along: a wall, not a freeze */
    if (s == 1u || tries >= 6 || (tries && now - tt < 1000u)) return;   /* (1: running -- into a wall, his own doing) */
    {   static const uint32_t in4[3] = { 11u, 5u, 30u };
        tt = now; coop_hero_state(a, in4[tries % 3]); ++tries;
        tt_dbg("[REV4F] input %u raised (try %d)\n", in4[(tries - 1) % 3], tries); }
}
/* (CQ12L) the lean Conquest: the CQ10/CQ11 specials off through their own switches; TT_VS_OLDCQ12L=1 all on as before */
static void cq12_lean_init(void)
{
    static int done; static char kv[40][32]; static const char *const cut[] = { "CQ10D", "CQ10E", "CQ10F", "CQ10G", "CQ10L", "CQ10N", "CQ10O", "CQ10P", "CQ10R", "CQ10S", "CQ10T", "CQ10U", "CQ10Z", "CQ11C", "CQ11E", "CQ11F", "CQ11G", "CQ11H", "CQ11I", "CQ11J", "CQ11K", "CQ11L", "CQ11M", "CQ11N", "CQ11O", "CQ11P", "CQ11Q", "CQ11R", "CQ11S", "CQ11T", "CQ11U" };
    int i, n = 0;
    if (done) return;
    done = 1;
    if (getenv("TT_VS_OLDCQ12L")) { tt_dbg("[CQ12L] lean Conquest off (TT_VS_OLDCQ12L)\n"); return; }
    for (i = 0; i < (int)(sizeof cut / sizeof cut[0]) && i < 40; ++i) {
        char k[32]; snprintf(k, sizeof k, "TT_VS_OLD%s", cut[i]);
        if (getenv(k)) continue;
        snprintf(kv[i], sizeof kv[i], "%s=1", k); _putenv(kv[i]); ++n;
    }
    tt_dbg("[CQ12L] lean Conquest: %d specials off (TT_VS_OLDCQ12L=1 to keep them)\n", n);
}
/* (CQRISKWALK, 2026-12-21) jefes34's playtest: "reaparecen fuera del mapa y tardan en venir". CQ19B's fall box on the
 * river path between B and C (285-325, -121..-102, and two small ones by 339 -109 / 357 -114) set every soldier who stepped in onto
 * node 9 (280 -95) or 10 (342 -102), unlogged: 30 such puts in jefes34's log (28 in the one before), on the main road, often
 * before P1's eyes. And cq2_watch, run next, took each put for a native jump (over 15 u in a frame): within 40 u of a player
 * and in view, CQ2J sent him back to his base -- 3 times in jefes34's log, 11 in the one before (10 of them over 200 u off:
 * Uruk12 running at P1 at 294 -102, 26 u, put on node 9 at 10 u, then home 289 u off). Now (1) a soldier in the box who
 * stands on the floor (walkable, floor within 2.5 u under him) in view of a player within 40 u walks out to that node
 * (an order every 1.5 s, at most 5 s; still in the box after that: the put as before); (2) every put of CQ19B's is told to
 * cq2_watch (as CQ2A does for the node rescue), so it is never taken for a jump. TT_VS_OLDCQRISKWALK=1: as before. Log [CQRISKWALK] */
static int cqrw_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQRISKWALK"); if (v) tt_dbg("[CQRISKWALK] on: the river box walks a soldier out in view, its puts are no jump\n"); } return v; }
static unsigned cqrw_walks, cqrw_puts, cqrw_late;
static void cqrw_mark(uint32_t e, const float *from)
{
    static int lg; int z; float now_p[3];
    ++cqrw_puts; sv26_xyz26(e, now_p);
    if (!getenv("TT_VS_OLDCQ2A")) for (z = 0; z < cq2_ntr; ++z) if (cq2_tr[z].e == e) { memcpy(cq2_tr[z].p, now_p, sizeof now_p); break; }
    if (lg++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQRISKWALK] %08X '%s' in the river box at %.1f %.1f: put on %.1f %.1f (no jump for CQ2J; %u puts, %u walks, %u late)\n",
        e, coop_nm(e), from[0], from[1], now_p[0], now_p[1], cqrw_puts, cqrw_walks, cqrw_late);
}
static int cqrw_walk(uint32_t e, int i, const float *p, const float *safe, uint32_t now)
{
    static uint32_t ent[COOP_MAXCHARS], since[COOP_MAXCHARS], ord[COOP_MAXCHARS]; static int lg;
    float view[3], f;
    if (i < 0 || i >= COOP_MAXCHARS) return 0;
    if (ent[i] != e || now - ord[i] > 3000u) { ent[i] = e; since[i] = now; ord[i] = 0; }
    memcpy(view, p, sizeof view); view[2] += 0.5f;
    if (cq2_player_d(p) >= CQ2_RESEAT_MIN || !sv26_seen(view)) return 0;   /* unseen or far: the put, nobody sees it */
    if (vs_union_walk(p[0], p[1]) != 1) return 0;
    f = vs_ray(p[0], p[1], p[2] + 1.0f, p[0], p[1], p[2] - 2.5f);
    if (!(f >= 0.0f && f < 1.0f)) return 0;   /* no floor under him: falling, the put */
    if (now - since[i] >= 5000u) { ++cqrw_late; ent[i] = 0; return 0; }
    if (!ord[i] || now - ord[i] >= 1500u) {
        int old = cqx_dir_calling; float q[3]; memcpy(q, safe, sizeof q);
        cqx_dir_calling = 1; cq33_move(e, q); cqx_dir_calling = old;
        ord[i] = now | 1u; ++cqrw_walks;
        if (lg++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQRISKWALK] %08X '%s' in the river box at %.1f %.1f, %.1f u from a player in view: walks to %.1f %.1f (%u walks, %u puts, %u late)\n",
            e, coop_nm(e), p[0], p[1], cq2_player_d(p), safe[0], safe[1], cqrw_walks, cqrw_puts, cqrw_late);
    }
    return 1;
}
/* (CQRISKDIR, 2026-12-21) jefes35's bots: CQ19B's exit node goes by where the soldier is, not where he walks.
 * The big box (285-325) lies across the road between B and C: an Isengard soldier walking west who stepped in at 322 was set
 * back on node 10 (342 -102), east, walked in again and again -- Uruk04 9 times in 3 minutes, 23 puts in all, never across
 * (and Rohan walking east the same, onto node 9). Now each soldier's last x outside the boxes is kept: coming from the east
 * (over 325) he leaves on node 9 (280 -95), from the west (under 285) on node 10, so the put (or CQRISKWALK's walk, which
 * cq19_detour sends round by the north) carries him across. TT_VS_OLDCQRISKDIR=1: as before. Log [CQRISKDIR] */
static int cqrd_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQRISKDIR"); if (v) tt_dbg("[CQRISKDIR] on: the river box sends a soldier on the way he walks\n"); } return v; }
static uint32_t cqrd_e[COOP_MAXCHARS]; static float cqrd_x[COOP_MAXCHARS]; static unsigned cqrd_n;
static void cqrd_seen_out(int i, uint32_t e, const float *p) { if (i >= 0 && i < COOP_MAXCHARS && (cqrd_e[i] != e || p[0] > 325.0f || p[0] < 285.0f)) { cqrd_e[i] = e; cqrd_x[i] = p[0]; } }   /* the side of the crossing he came from: kept while he walks the north strip over the box */
static void cqrd_pick(int i, uint32_t e, const float *p, float *safe)
{
    static int lg; float q[3]; int want;
    if (i < 0 || i >= COOP_MAXCHARS || cqrd_e[i] != e || p[0] < 285.0f || p[0] > 325.0f) return;   /* the big box only */
    want = cqrd_x[i] > 325.0f ? 9 : cqrd_x[i] < 285.0f ? 10 : 0;
    if (!want || (want == 9) == (safe[0] < 310.0f)) return;   /* nothing known, or the node is already on his way */
    if (!cq19_node(want, 256u, q)) return;
    if (lg++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQRISKDIR] %08X '%s' in the river box at %.1f %.1f from x %.1f: node %d %.1f %.1f, not %.1f %.1f (%u)\n",
        e, coop_nm(e), p[0], p[1], cqrd_x[i], want, q[0], q[1], safe[0], safe[1], ++cqrd_n);
    memcpy(safe, q, sizeof q);
}
/* (CQWAKE, 2026-12-22) most of the soldiers standing still 5 s (Q20A: 554 lines as Rohan, 272 as Isengard) had a flag or a foe to go to
 * and a sleeping brain: idle 0/1/2 (or 8/9/10 of the Uruk graph), or a foe within 28 u behind a corner, which the reorder below left
 * out. Every 3 s such a man is woken (input 21 cleared, then 22 and 6, as CQXW) and sent: at the foe if he can see him, else on the
 * march to where the foe stands (CQMARCH takes him round the wall), else to his flag, else to the nearest flag not his side's. A man
 * standing on his flag with nobody near is left alone. Log [CQWAKE]; TT_VS_OLDCQWAKE=1: off */
static int cqwk_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQWAKE"); return v; }
static int cqwk_go(uint32_t e, uint32_t c, int i, int sd, int pt, uint32_t foe, float d2, const float *p, uint32_t now)
{
    static uint32_t who[COOP_MAXCHARS], at[COOP_MAXCHARS]; static unsigned n, seen, hunt, flag, woke; static uint32_t lt;
    uint32_t s0 = MEM32(c + 0x58u), st = MEM32(e + 0x408u); float q[3]; int was, ok = 0, j; const char *what;
    if (i < 0 || i >= COOP_MAXCHARS || (MEM32(c) & 0x68000u) || (int32_t)MEM32(e + 0x2FCu) <= 0) return 0;
    if (who[i] == e && now - at[i] < 3000u) return 1;
    if (st >= 12u && st != 62u && st != 63u) return 0;   /* hurt, down or in a blow: not asleep */
    if (pt >= 0 && pt < cq45_npoints() && cq29_d2(p, cq29_points[pt].p) < 64.0f && (!foe || d2 >= 784.0f)) return 0;
    if (pt >= cq45_npoints()) pt = -1;
    if (pt < 0) { float best = 1e20f; for (j = 0; j < cq45_npoints(); ++j) { float f = cq29_d2(p, cq29_points[j].p);
        if (cq29_points[j].owner != (sd ? 1 : -1) && f < best) { best = f; pt = j; } } }
    if ((!foe || d2 >= 3600.0f) && pt < 0) return 0;
    who[i] = e; at[i] = now;
    if (getenv("TT_VS_CQLOG") && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) != 28u) sv_gdump25(c);   /* (research) a companion's body: its graph, once */
    if (s0 <= 2u && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) == 28u) {
        uint32_t in22 = 22u, in6 = 6u;
        MEM32(c + 0x30u) &= ~0x00200000u; MEM32(c + 0x38u) &= ~0x00200000u;
        tt_gcall(0x00055C70u, c + 0x20u, 1, &in22); tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); ++woke;
    }
    if (foe && d2 < 784.0f && cq14n_clear_melee(e, foe) && cq_engage(e, foe, now)) { what = "at the foe in sight"; ++seen; ok = 1; }
    else {
        if (foe && d2 < 3600.0f) { sv26_xyz26(foe, q); what = "to the foe behind the wall"; ++hunt; }
        else { memcpy(q, cq29_points[pt].p, sizeof q); cq7h_route(e, pt, q); what = "to a flag"; ++flag; }
        was = cqx_dir_calling; cqx_dir_calling = 1; ok = cq33_move(e, q); cqx_dir_calling = was;
    }
    if (++n <= 60u) tt_dbg("[CQWAKE] t %u side %d %08X at %.1f %.1f brain %u -> %u %s (foe %.1f, plan %d) ok %d\n", now, sd, e, p[0], p[1], s0, MEM32(c + 0x58u), what, foe ? sqrtf(d2) : -1.0f, pt, ok);
    if (now - lt >= 30000u) { lt = now; tt_dbg("[CQWAKE] t %u sent %u: foe in sight %u, foe behind a wall %u, flag %u; brains woken %u\n", now, n, seen, hunt, flag, woke); }
    return 1;
}
static void cq19_watch(uint32_t now)
{
    static struct {uint32_t e,t,retry; float p[3];} hist[COOP_MAXCHARS];
    static uint32_t last,log,epoch;
    int i,j,n=0,report;
    if (!cq7h_on() || getenv("TT_VS_OLDCQ19B") || !cq29_enabled || vs_state!=0 || now-last<250u) return;
    if (epoch!=cq44_start) {
        epoch=cq44_start; memset(hist,0,sizeof hist); log=now;
        tt_dbg("[CQ19B] Amon Hen route watch, excluded fall sites near 320 -103\n");
    }
    last=now; report=now-log>=5000u;
    for (i=0;i<coop_nchars && i<COOP_MAXCHARS;++i) {
        uint32_t e=coop_chars[i],c,foe; float p[3],d=1e20f; int sd,def,fl,pt;
        cq19_idle[i]=cq19_route[i]=0;
        sd=cq_soldier(e,0)?0:cq_soldier(e,1)?1:-1;
        if (sd<0 || cq_party_actor(e) || coop_boss_kind(e)) {hist[i].e=0;continue;}
        sv26_xyz26(e,p); c=MEM32(e+0x494u);
        if (!coop_va_ok(c,0x240u)) continue;
        if (cq19_risk(p)) {
            float safe[3]; memcpy(safe,p,sizeof safe);
            if (cq19_safe_spawn(safe)) {
                if (cqrd_on()) cqrd_pick(i,e,p,safe);   /* (CQRISKDIR) out on the side he walks to */
                if (cqrw_on() && cqrw_walk(e,i,p,safe,now)) { hist[i].e=0; continue; }   /* (CQRISKWALK) in the player's view: walks out */
                cqgnd_put(e,safe); if (cqrw_on()) cqrw_mark(e,p); hist[i].e=0; continue; }
        } else if (cqrd_on()) cqrd_seen_out(i,e,p);   /* (CQRISKDIR) */
        foe=cq_nearest(e,sd,&d);
        if (hist[i].e!=e || cq29_d2(hist[i].p,p)>=1 || (foe && d<100 && cq14n_clear_melee(e,foe))) {
            memcpy(hist[i].p,p,sizeof p); hist[i].e=e; hist[i].t=now; hist[i].retry=now;
        }
        for (j=1;j<CQ7H_N;++j) {
            const float *a=cq7h_node[j-1],*b=cq7h_node[j];
            float dx=b[0]-a[0],dy=b[1]-a[1],x=p[0]-a[0],y=p[1]-a[1];
            float u=(x*dx+y*dy)/(dx*dx+dy*dy+0.001f);
            u=u<0?0:u>1?1:u; x-=u*dx;y-=u*dy;
            if (x*x+y*y<625) {cq19_route[i]=1;break;}
        }
        if (now-hist[i].t<5000u) continue;
        cq19_idle[i]=1; ++n; pt=cq2i_pick(e,sd,now,p,&def,&fl);
        if (report) tt_dbg("[CQIDLE] e %08X side %d xyz %.1f %.1f %.1f order %08X target %08X plan %d ms %u st %u brain %u mode %u foe %.1f clear %d pm %d\n",e,sd,p[0],p[1],p[2],MEM32(c+8u),MEM32(c+0x98u),pt,now-hist[i].t,
            MEM32(e+0x408u),MEM32(c+0x58u),MEM32(c+0xACu),foe?sqrtf(d):-1.0f,foe?cq14n_clear_melee(e,foe):0,(int)MEM32(e+0x2ECu));
        if (cqwk_on() && cqwk_go(e,c,i,sd,pt,foe,d,p,now)) continue;   /* (CQWAKE) */
        if (now-hist[i].retry>=6000u && (!foe || d>=100) && pt>=0 && pt<cq45_npoints()) {
            float q[3]; int was=cqx_dir_calling,ok;
            memcpy(q,cq29_points[pt].p,sizeof q); cq7h_route(e,pt,q);
            cqx_dir_calling=1; ok=cq33_move(e,q); cqx_dir_calling=was; hist[i].retry=now;
            tt_dbg("[CQ19B] reorder %08X point %c accepted %d\n",e,'A'+pt,ok);
        }
    }
    if (report) { log=now; tt_dbg("[CQIDLE] total %d\n",n); }
}
/* (CQPATROL, 2026-12-21) "que no esten quietos cuando esten en el punto que vayan paseando sabes? y buscando enemigos": a soldier on
 * his flag (the director's "on the flag, taking it") stood still up to 15 s. Now every 3.5-6.5 s he walks to another spot of the
 * ring (2.5-6.5 u from the flag, inside its 8 u, on the floor, in sight, on the heroes' floor -- ZONA), and when the flag is his
 * side's and a foe is within 30 u of the flag he goes at him (the director brings him back to the flag after). Log [CQPATROL]
 * (first 60); TT_VS_OLDCQPATROL=1: off */
static unsigned cqpat_walks, cqpat_hunts;
static void cqpat_walk(uint32_t e, int k, int point, int sd, uint32_t now, const float *here, uint32_t *ord)
{
    static uint32_t pt[96], seed = 0x9E3779B9u; float r, a, h[3], top, bottom, fr, *fp = cq29_points[point].p; int tries;
    uint32_t foe; float fd2;
    if (k < 0 || k >= 96 || now - pt[k] < 3500u + (uint32_t)((e >> 4) % 4u) * 1000u) return;
    pt[k] = now;
    if (cq29_points[point].owner == (sd ? 1 : -1) && (foe = cq_nearest(e, sd, &fd2)) && fd2 < 900.0f) {
        float q[3]; sv26_xyz26(foe, q);
        if (cq29_d2(q, fp) < 900.0f && cq_engage(e, foe, now)) {
            ++cqpat_hunts; *ord = now;
            if (cqpat_hunts <= 60u || getenv("TT_VS_CQLOG")) tt_dbg("[CQPATROL] t %u side %d %08X on %c: goes at %08X %.1f u off (hunts %u)\n", now, sd, e, 'A' + point, foe, sqrtf(fd2), cqpat_hunts);
            return;
        }
    }
    for (tries = 0; tries < 4; ++tries) {
        seed = seed * 1664525u + 1013904223u + e; a = (float)(seed >> 8) * (6.2831853f / 16777216.0f);
        seed = seed * 1664525u + 1013904223u; r = 2.5f + (float)(seed >> 8) * (4.0f / 16777216.0f);
        if (r > cq29_radius - 1.5f) r = cq29_radius - 1.5f;
        h[0] = fp[0] + r * cosf(a); h[1] = fp[1] + r * sinf(a); top = fp[2] + 3.0f; bottom = fp[2] - 6.0f;
        fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
        if (!(fr >= 0.0f && fr < 1.0f)) continue;
        h[2] = top + (bottom - top) * fr + 0.05f;
        if (vs_union_walk(h[0], h[1]) != 1 || fabsf(h[2] - fp[2]) > 1.6f || zona_reject(h[0], h[1], h[2])) continue;
        if (vs_ray(here[0], here[1], here[2] + 1.0f, h[0], h[1], h[2] + 1.0f) < 0.97f) continue;
        cqx_dir_calling = 1; cq33_move(e, h); cqx_dir_calling = 0; *ord = now; ++cqpat_walks;
        if (cqpat_walks <= 60u || getenv("TT_VS_CQLOG")) tt_dbg("[CQPATROL] t %u side %d %08X on %c: walks to %.1f %.1f (walks %u)\n", now, sd, e, 'A' + point, h[0], h[1], cqpat_walks);
        return;
    }
}
static void cq_frame(uint32_t now)
{
    cq12_lean_init();   /* (CQ12L) */
    static unsigned level;
    static int initialized, ticked;
    static uint32_t last_tick, last_log, last_reinf, reinf_k;
    static int ordered[2], reinforcements;
    struct cq_candidate { uint32_t actor, target; float distance2; } candidates[256];
    int standing[2] = { 0, 0 }, with_target[2] = { 0, 0 };
    int cap, side, i, reinf_ms, have_base, hero_ground = 0, far_off = getenv("TT_VS_CQNOFAR") != NULL;
    float range, base[3];
    const char *s;
    if (!cq_on()) { cq29_ready = 0; initialized = 0; return; }
    if (cq19u_on()) cq19u_select(now);
    if (getenv("TT_VS_CQFOEKILL") && cq29_ready && vs_state == 0) {   /* (C34T) test: fell an enemy every N s */
        static uint32_t c34_last, c34_t0; uint32_t every = (uint32_t)atoi(getenv("TT_VS_CQFOEKILL")) * 1000u;
        if (!c34_t0) c34_t0 = now;
        if (every && now - c34_t0 > 20000u && now - c34_last > every && coop_va_ok(coop_first_char, 0x500u)) {
            int k; uint32_t best = 0; float bd = 1e30f, me[3], q[3]; int foe = cq_player_villain() ? 1 : 0;
            sv26_xyz26(coop_first_char, me);
            for (k = 0; k < coop_nchars; ++k) { uint32_t e = coop_chars[k]; float d;
                if (!cq_soldier(e, foe) || (int32_t)MEM32(e + 0x2FCu) <= 0) continue;
                sv26_xyz26(e, q); d = cq29_d2(q, me); if (d < bd) { bd = d; best = e; } }
            if (best) { c34_last = now; sv26_xyz26(best, q);
                tt_dbg("[C34T] t %u fell enemy %08X at %.1f %.1f %.1f (%.0f u from P1)\n", now, best, q[0], q[1], q[2], sqrtf(bd));
                MEM32(best + 0x2FCu) = 0; tt_gcall(0x000838E0u, best, 0, NULL); }
        }
    }
    if (cq44_simple()) {
        if (vs_state == 3 && cq44_epoch != vs_t) {
            cq44_epoch = vs_t; cq44_wait_live = 1; cq29_ready = 0; initialized = 0;
        }
        if (cq44_wait_live && vs_state != 0) return;
        if (coop_va_ok(coop_p2, 0x500u)) {
            if (!coop_down[1]) { coop_down[1] = 1; coop_down_t[1] = now; }
            MEM32(coop_p2 + 0x2FCu) = 1u; vs_fell[1] = 0; vs_show(coop_p2, 0);
            {   int k; for (k = 0; k < coop_nchars; ++k) {   /* (C7I2) nobody fights the hidden one */
                uint32_t e = coop_chars[k], c;
                if (!coop_va_ok(e, 0x500u)) continue;
                c = MEM32(e + 0x494u);
                if (coop_va_ok(c, 0x240u) && MEM32(c + 4u) == e && MEM32(c + 0x98u) == coop_p2) { MEM32(c + 0x98u) = 0; MEM32(c + 0x9Cu) = 0; }
            } }
        }
    }
    cq48_safety(now);
    cq29_frame(now);   /* (B29) per-frame deaths, hold, respawn; capture at 1 Hz */
    if (cq19_classes()) cq19_run(now);
    c7k_frame(now);   /* (C7C1) opt-in probe, before any 1 Hz early return */
    cq_unstick(now);   /* (C7T6) */
    {   /* (CQX)(CQXF) Amon Hen's soldiers start in the level's holding place under the map (z -212) and fall: every frame,
         * one below z -100 goes to his own side's base (C7H4's rescue put them at the nearest node: Rohan's base) */
        extern int tt_cqx_on(void); static int kf[2], lgf;
        if (tt_cqx_on() && !getenv("TT_VS_OLDCQXF") && (cq29_bases[0][0] != 0.0f || cq29_bases[1][0] != 0.0f)) {
            int kk;
            for (kk = 0; kk < coop_nchars; ++kk) {
                uint32_t e = coop_chars[kk], r; int sd; float p[3];
                if (!coop_va_ok(e, 0x500u) || e == coop_first_char || e == coop_p2 || cq_party_actor(e)) continue;
                if (!(MEMF(e + 0xF8u) < -100.0f) || (int32_t)MEM32(e + 0x2FCu) <= 0) continue;
                r = MEM32(e + 0x114u); sd = r == 3u ? 0 : (r == 2u || r == 23u) ? 1 : -1;
                if (sd < 0 || !cql2_spot(sd, kf[sd]++, p)) continue;
                if (!getenv("TT_VS_OLDCQ2B") && cq7h_on() && now - cq44_start > 15000u && MEMF(e + 0xF8u) > -150.0f) {   /* (CQ2B) a fall
                    * in the match (the holding place is at z -212): 16-25+ a match (the log stops at 40) off the river path between B
                    * and C (270-430, -100..-130, no pathmap there), standing or fighting, and every one went back to his base, 200 u
                    * behind: the fight by the river lost its men. Now onto the path's nearest node (80 u at most), on ground; CQ2R's
                    * base for a foe by a player stays. TT_VS_OLDCQ2B=1: the base */
                    static int lgb; int j2, bj = -1; float bd = 6400.0f, fx = MEMF(e + 0xF0u), fy = MEMF(e + 0xF4u), g[3];
                    for (j2 = 0; j2 < CQ7H_N; ++j2) { float dx = cq7h_node[j2][0] - fx, dy = cq7h_node[j2][1] - fy, dd = dx * dx + dy * dy; if (dd < bd && (cq7h_node[j2][0] != 0.0f || cq7h_node[j2][1] != 0.0f)) { bd = dd; bj = j2; } }
                    if (bj >= 0) {
                        memcpy(g, cq7h_node[bj], sizeof g); cqx_jit(e, g);
                        if (cqx_ground_near(g)) {
                            if (lgb++ < 80) tt_dbg("[CQ2B] t %u %08X side %d fell at %.1f %.1f %.1f -> node %d %.1f %.1f %.1f (%.0f u), not the base\n",
                                now, e, sd, fx, fy, MEMF(e + 0xF8u), bj, g[0], g[1], g[2], sqrtf(bd));
                            memcpy(p, g, sizeof g);
                        }
                    }
                }
                if (cq2_on() && !getenv("TT_VS_OLDCQ2R") && now - cq44_start > 5000u && cq2_actor_hostile(e) && cq2_player_d(p) < CQ2_SPAWN_MIN) {   /* (CQ2R) */
                    float q2[3]; if (cqx_base_spawn(sd ? 1 : -1, q2)) memcpy(p, q2, sizeof q2); }
                if (lgf++ < 40) tt_dbg("[CQXF] t %u %08X side %d under the map at %.1f %.1f %.1f -> its base %.1f %.1f %.1f\n",
                    now, e, sd, MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u), p[0], p[1], p[2]);
                if (!getenv("TT_VS_OLDCQXF2")) {   /* (CQXF2) set as a hero is set (SetPosition and every copy) and his fall stopped:
                    * a Rohan soldier caught from z -212 by sv_put walked on at z -8.24 for two minutes, over ground down to -14,
                    * and went back onto that height after every put (+0x2B4 his fall speed, +0x2B0 what adds to it) */
                    cqgnd_put(e, p);
                } else sv_put(e, p);
                cq48_wake(e);
            }
        }
    }
    cq19_watch(now);
    cq2_watch(now); cq2m_frame(now); cq2u_frame(now); cq2_census(now);   /* (CQ2SP) (CQ2M) (CQ2U) (CQ2C) */
    if (!getenv("TT_VS_OLDCQ19A") && now-cq19a.t>=10000u && cq29_enabled) {
        tt_dbg("[CQNPCHIT] dt %u hits/damage I>R %u/%u R>I %u/%u I>P1 %u/%u R>P1 %u/%u deaths R/I %u/%u refunds %u/%u\n",
            now-cq19a.t,cq19a.hits[0],cq19a.damage[0],cq19a.hits[1],cq19a.damage[1],
            cq19a.hits[2],cq19a.damage[2],cq19a.hits[3],cq19a.damage[3],
            cq19a.deaths[0],cq19a.deaths[1],cq19a.refunds[0],cq19a.refunds[1]);
        tt_dbg("[CQREFUND] back R/I %d/%d, not given %u/%u\n", cqrf_given[0], cqrf_given[1], cqrf_cut[0], cqrf_cut[1]);
        memset(&cq19a,0,sizeof cq19a); cq19a.t=now;
    }
    if (cq29_enabled && cq29_winner) return;
    ct_frame(now, 1);   /* (CQCONTACT) the blows under way */
    cqth_frame(now);   /* (CQTHREAT) the foes at player 1 step in and swing, every frame */
    cqaim_frame(now);   /* (CQAIM/CQSENSE, 2026-12-21) face the foe; turn on player 1 at hand */
    cqd25_frame(now);   /* (CQDUEL, jefes25) and soldier at soldier, with attack tokens */
    cqsi_frame(now);   /* (CQSTEPIN, jefes43) a soldier's own blow takes the missing step */
    cqmr_frame(now);   /* (CQMARCH, jefes43) round the rock they run against */
    cqv25_frame(now);   /* (CQVIA, jefes25) the stuck ones on their way again */
    if (initialized && level == coop_level_n && cqx_dir_on() && !getenv("TT_VS_OLDCQFAST")) {
        /* (CQFAST, 2026-12-21) "tienen muy poco tiempo de reaccion ... estan un poco atontados": the director (CQXD) thinks once a
         * second, so a foe who walked up got an answer 0-1 s later, and a soldier whose foe died stood till the next second. Four
         * times a second now: a soldier with no live foe within 12 u (or none at all), not swinging, turns on the nearest foe
         * within 12 u he can see (cq14n_contact: soldiers, player 1 for the villains). cq_engage keeps its 0.5 s per soldier.
         * Log [CQFAST] (first 60); TT_VS_OLDCQFAST=1: off */
        static uint32_t cqf_t; static unsigned cqf_n;
        if (now - cqf_t >= 250u) {
            cqf_t = now;
            for (i = 0; i < coop_nchars; ++i) {
                uint32_t e = coop_chars[i], c, tg, foe; int sd = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
                if (sd < 0 || cq_party_actor(e) || !cq_alive(e) || coop_is_lurtz(e) || coop_boss_kind(e) || e == cq13h_e[0] || e == cq13h_e[1]) continue;
                c = MEM32(e + 0x494u);
                if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || ords_blow(e, c, 0, now)) continue;
                tg = MEM32(c + 0x98u);
                if (tg >= 0x10000u && tg != e && cq_alive(tg) && cq_distance2(e, tg) < 144.0f) continue;   /* a fight at hand */
                foe = cq14n_contact(e, sd);
                if (!foe || foe == tg) continue;
                if (cq_engage(e, foe, now) && (cqf_n++ < 60u || getenv("TT_VS_CQLOG")))
                    tt_dbg("[CQFAST] t %u side %d %08X turns on %08X at %.1f u (was %08X; n %u)\n", now, sd, e, foe, sqrtf(cq_distance2(e, foe)), tg, cqf_n);
            }
        }
    }

    if (!initialized || level != coop_level_n) {
        initialized = 1;
        level = coop_level_n;
        ticked = 0;
        last_tick = now;
        last_log = now;
        last_reinf = now;
        reinf_k = 0;
        reinforcements = 0;
        ordered[0] = ordered[1] = 0;
        for (i = 0; i < 256; ++i) {
            cq_orders[i].actor = cq_orders[i].target = cq_orders[i].time = 0;
        }
    }
    if (ticked && now - last_tick < 1000u) return;
    last_tick = now;
    /* B48 A1: 1Hz identity-aware samples for observed walking edges. */
    if (cq44_simple() && getenv("TT_VS_CQLOG")) {
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float p48[3]; int side48;
            if (!cq_soldier(e, 0) && !cq_soldier(e, 1)) continue;
            side48 = MEM32(e + 0x114u) == 3u ? 0 : 1; sv26_xyz26(e, p48);
            tt_dbg("[CQ48] walk t %u side %d e %08X name %08X at %.2f %.2f %.2f\n",
                now, side48, e, MEM32(e + 0x18u), p48[0], p48[1], p48[2]);
        }
    }

    if (zona_on() && !cqx_dir_on()) {   /* (ZONA, 2026-12-21) the other maps' soldiers out of the heroes' floor: back (Amon Hen's in the director below) */
        static uint32_t zt;
        if (now - zt >= 100u) { zt = now; zona_learn_heroes();
            for (i = 0; i < coop_nchars; ++i) { uint32_t e = coop_chars[i]; float zp[3];
                if ((!cq_soldier(e, 0) && !cq_soldier(e, 1)) || cq_party_actor(e) || !cq_alive(e)) continue;
                sv26_xyz26(e, zp); zona_guard(e, zp, now, "CQ"); } }
    }
    if (cqx_dir_on()) {   /* (CQXD) Amon Hen CQX: the one director of the soldiers' marches (cq33_move ignores the others) */
        static struct { uint32_t e, t, ord, bad_since; float p[3]; int n; } st[96]; static int nst, lg; static unsigned lv = ~0u;
        int k, np = cq45_npoints();
        zona_learn_heroes();   /* (ZONA) */
        if (np > CQ_MAXPTS) np = CQ_MAXPTS;
        if (lv != coop_level_n) { lv = coop_level_n; nst = 0; }
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i], c, tg, foe; float here[3], q[3], d2, view[3]; int sd, j, point = -1, near = 0, hunt_waypoint = 0; float bn = 1e30f;
            sd = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
            if (sd < 0 || cq_party_actor(e)) continue;
            sv26_xyz26(e, here);
            for (k = 0; k < nst && st[k].e != e; ++k) {}
            if (!getenv("TT_VS_OLDCQXP") && cq_alive(e) && (MEM8(e + 0x3B8u) || (MEM32(e + 0x110u) & 0x9000u) != 0x9000u)) {   /* (CQXP) a live soldier
                 * parked by the native spawner (its pool byte +0x3B8 set, or +0x110 bits 0x1000/0x8000 off): 91-96 % of those samples were
                 * stuck, every march order ignored. Woken as a reinforcement is */
                uint32_t one = 1, f0 = MEM32(e + 0x110u); unsigned b0 = MEM8(e + 0x3B8u);
                if (!(f0 & 0x1000u)) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one);
                MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
                if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXP] t %u side %d %08X at %.1f %.1f parked (f110 %08X b3B8 %u): woken\n", now, sd, e, here[0], here[1], f0, b0);
            }
            if (k == nst) { if (nst >= 96) continue; nst++; memset(&st[k], 0, sizeof st[k]); st[k].e = e; st[k].t = now; memcpy(st[k].p, here, sizeof here); }
            if (cq29_d2(here, st[k].p) > 2.25f || now - st[k].t > 60000u) { st[k].t = now; st[k].n = 0; memcpy(st[k].p, here, sizeof here); }
            c = MEM32(e + 0x494u);
            if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) continue;
            if (cq_alive(e)) {   /* (ZONA) out of the heroes' floor, under or over it: back where he stood; the third time, on his lane */
                int zg = zona_guard(e, here, now, "CQ"); float zl[3];
                if (zg == 2 && cqx_lane_spot(here, zl)) { tt_gcall(0x00053B30u, c, 0, NULL); cqx_reseat(e, zl); }
                if (zg) { sv26_xyz26(e, here); memcpy(st[k].p, here, sizeof here); st[k].t = now; st[k].bad_since = 0; }
            }
            if (cq7h_on()) {
                float ground[3];
                if (!vs_bad_npc_ground(here, (int32_t)(now - st[k].t) >= 3500)) st[k].bad_since = 0;
                else if (!st[k].bad_since) st[k].bad_since = now | 1u;
                else if (cqfl_on() && (int32_t)(now - st[k].bad_since) >= 1200 && cqfl_drop(e, here, sd, now)) { st[k].bad_since = 0; sv26_xyz26(e, here); }   /* (CQFLOAT) */
                else if ((int32_t)(now - st[k].bad_since) >= 1800 && vs_ground_rescue(e, here)) { st[k].bad_since = 0; cqgnd_settle(e); sv26_xyz26(e, here); }   /* (SVGR; CQGND: its vs_set_position left him 1.2 u up) */
                else if ((int32_t)(now - st[k].bad_since) >= 1800 && cqx_lane_spot(here, ground)) {
                    tt_gcall(0x00053B30u, c, 0, NULL);
                    cqx_reseat(e, ground);
                    tt_dbg("[CQXGROUND] side %d %08X t %u from %.1f %.1f %.1f to %.1f %.1f %.1f\n",
                        sd, e, now, here[0], here[1], here[2], ground[0], ground[1], ground[2]);
                    sv26_xyz26(e, here);
                    memcpy(st[k].p, here, sizeof here);
                    st[k].t = now; st[k].ord = st[k].bad_since = 0; st[k].n = 0;
                }
            }
            int cq2i_p, cq2i_def = 0, cq2i_flank = 0;   /* (CQ2I) his squad's flag (-1 the hunt, -3 none: the old choice) */
            cq2i_p = cq2i_pick(e, sd, now, here, &cq2i_def, &cq2i_flank);
                if (!getenv("TT_VS_OLDCQ19A")) {
                    uint32_t close=cq14n_contact(e,sd);
                    if (close && close!=coop_first_char) { cq_engage(e,close,now); continue; }
                }
            tg = MEM32(c + 0x98u);
            if (tg >= 0x10000u && cq_alive(tg) && cq_distance2(e, tg) < (cq2i_flank ? 64.0f : 625.0f)) { if (now - st[k].t < 6000u) continue; }   /* a fight on (CQ2I: one bound for another flag passes a fight 8 u off) */
            foe = cq_nearest(e, sd, &d2);
            if (foe && d2 < (cq2i_flank ? 64.0f : getenv("TT_VS_OLDCQHUNT") ? 400.0f : 784.0f) && cq14n_clear_melee(e, foe)) {   /* (CQHUNT) 28 u, was 20 */
                if (cq_engage(e, foe, now) && (lg++ < 80 || getenv("TT_VS_CQLOG")))
                    tt_dbg("[CQXD] t %u side %d %08X at %.1f %.1f fights %08X at %.1f u\n", now, sd, e, here[0], here[1], foe, sqrtf(d2));
                if (now - st[k].t < 6000u) continue;
                if (!getenv("TT_VS_OLDCQXK")) {   /* (CQXK) a foe at hand: never a march to the flag over the chase (it cancelled it in the
                     * same second); the chase stops 3-8 u short, so stuck 6 s: walk at him; stuck 14 s: a 2 u step at him */
                    if (d2 > (getenv("TT_VS_OLDCQ2U") ? 9.0f : 20.25f) && now - st[k].ord >= 2000u) {   /* (CQ2U) 3-4.5 u is a blow's reach: no walk then */
                        float fp[3]; sv26_xyz26(foe, fp);
                        if (now - st[k].t >= 14000u) {
                            float dx = fp[0] - here[0], dy = fp[1] - here[1], l = sqrtf(dx * dx + dy * dy), h[3], top, bottom, fr;
                            h[0] = here[0] + dx / l * 2.0f; h[1] = here[1] + dy / l * 2.0f; top = here[2] + 3.0f; bottom = here[2] - 5.0f;
                            fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
                            if (fr >= 0.0f && fr < 1.0f && vs_ray(here[0], here[1], here[2] + 1.0f, h[0], h[1], here[2] + 1.0f) >= 0.97f) {
                                h[2] = top + (bottom - top) * fr + 0.05f;
                                if (vs_union_walk(h[0], h[1]) != 1 || fabsf(h[2] - here[2]) > 1.8f) continue;
                                cqx_reseat(e, h); cq_engage(e, foe, now);
                                if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXK] t %u side %d %08X stuck at %.1f %.1f: step at %08X (%.1f u)\n", now, sd, e, here[0], here[1], foe, sqrtf(d2));
                            }
                        } else {
                            if (!getenv("TT_VS_OLDCQ2U")) { float wx = fp[0] - here[0], wy = fp[1] - here[1], wl = sqrtf(wx * wx + wy * wy); if (wl > 2.5f) { fp[0] -= wx / wl * 2.0f; fp[1] -= wy / wl * 2.0f; } }   /* (CQ2U) to 2 u short of him, not into him */
                            cqx_dir_calling = 1; cq33_move(e, fp); cqx_dir_calling = 0;
                            if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXK] t %u side %d %08X stuck at %.1f %.1f: walks at %08X (%.1f u)\n", now, sd, e, here[0], here[1], foe, sqrtf(d2));
                        }
                        st[k].ord = now;
                    }
                    continue;
                }
            }
            if (cq2i_p > -3) point = cq2i_p;   /* (CQ2I) the squads: no CQ2S third, no CQXDEF half (the share-out holds the flags) */
            else {
            if (sd) { for (j = 0; j < np; ++j) if (cq29_points[j].owner != 1) { point = j; break; } }
            else { for (j = np - 1; j >= 0; --j) if (cq29_points[j].owner != -1) { point = j; break; } }
            if (point >= 0 && cq2_on() && !getenv("TT_VS_OLDCQ2S") && k % 3 == 2) {   /* (CQ2S) the whole army on the one next flag:
                * a third goes on to the flag after it, so two fights for two flags and the map's three flags all seen to change */
                int nx = point + (sd ? 1 : -1);
                if (nx >= 0 && nx < np && cq29_points[nx].owner != (sd ? 1 : -1)) point = nx;
            }
            if (!getenv("TT_VS_OLDCQXDEF")) {   /* (CQXDEF) nobody defended: a point of ours with foes on it still counted as ours, so all
                * went on to the next one and met the whole enemy army on the way (11-14 uruks on A against 6-8); now half the
                * army (and anyone within 120 u) turns back to the nearest point of ours under attack */
                int own = sd ? 1 : -1, dp = -1; float bd = 1e30f; static signed char dkeep[96];   /* (CQXDEF2) the last point he defended, +1 */
                for (j = 0; j < np; ++j) {
                    int foes = sd ? cq29_points[j].v : cq29_points[j].h, mine = sd ? cq29_points[j].h : cq29_points[j].v; float dd;
                    if (cq29_points[j].owner != own || foes <= 0 || mine > foes) continue;
                    dd = cq29_d2(here, cq29_points[j].p);
                    if (dd < bd) { bd = dd; dp = j; }
                }
                static uint32_t cq2q_held[96]; int cq2q_keep = 0;
                if (dp < 0 && dkeep[k] > 0 && dkeep[k] - 1 < np && !getenv("TT_VS_OLDCQ2Q")) {   /* (CQ2Q) the foes on the point he
                    * goes to defend come and go out of its ring, so the call went on and off: L6_L_cq_r4 had 382 changes of point in
                    * 22 min, 41 there and back inside 20 s, one uruk ordered B, A, B, A every 2-3 s from 180 u off and never at
                    * either. Now he keeps on to it 8 s after the last foe was seen there, while it is still ours */
                    int kp = dkeep[k] - 1;
                    if (cq29_points[kp].owner == own && kp != point && now - cq2q_held[k] < 8000u) { dp = kp; bd = cq29_d2(here, cq29_points[kp].p); cq2q_keep = 1; }
                }
                if (dp >= 0 && dp != point && (cq2q_keep || (k & 1) || bd < 14400.0f
                    || (dkeep[k] == dp + 1 && bd < 25600.0f && !getenv("TT_VS_OLDCQXDEF2")))) {   /* (CQXDEF2) one at 119-121 u went A, B, A, B
                    * every second: once on his way back, he keeps on to 160 u */
                    dkeep[k] = (signed char)(dp + 1);
                    if (!cq2q_keep) cq2q_held[k] = now;   /* (CQ2Q) */
                    static int lgd;
                    if (lgd++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXDEF] t %u side %d %08X at %.1f %.1f: defends %c (%.0f u) instead of %c\n",
                        now, sd, e, here[0], here[1], 'A' + dp, sqrtf(bd), point < 0 ? '-' : 'A' + point);
                    point = dp;
                } else dkeep[k] = 0;
            }
            }   /* (CQ2I) */
            if (point >= 0 && cq29_in(e, point) && now - st[k].t < 15000u) {   /* on the flag, taking it */
                if (!getenv("TT_VS_OLDCQPATROL")) cqpat_walk(e, k, point, sd, now, here, &st[k].ord);   /* (CQPATROL) */
                continue;
            }
            if (now - st[k].ord < 3000u && now - st[k].t < 4000u) continue;   /* ordered, and walking */
            if (getenv("TT_VS_CQXSLOW") && now - st[k].ord < (uint32_t)atoi(getenv("TT_VS_CQXSLOW"))) continue;   /* (test) fewer re-orders */
            if (point >= 0) {
                memcpy(q, cq29_points[point].p, sizeof q);
                if (cq7h_on() && !cq7h_route(e, point, q)) memcpy(q, cq29_points[point].p, sizeof q);
                if (q[0] == cq29_points[point].p[0] && q[1] == cq29_points[point].p[1]) cqx_jit(e, q);   /* (CQXJ) */
            } else if (foe) {
                sv26_xyz26(foe, q);
                if (cq7h_on() && d2 > 1600.0f && !getenv("TT_VS_OLDCQXH")) {   /* (CQXH) all three flags ours: the hunt of a foe 400 u off went
                    * in a straight line, no path from the base pit, and he stood there; along the chain to the foe's node instead */
                    int nh = 0, nf = 0, nx; float bh = 1e30f, bf = 1e30f;
                    for (j = 0; j < CQ7H_N; ++j) { float a = cq29_d2(here, cq7h_node[j]), b = cq29_d2(q, cq7h_node[j]); if (a < bh) { bh = a; nh = j; } if (b < bf) { bf = b; nf = j; } }
                    if (nh != nf) {
                        nx = nh + (nf > nh ? 1 : -1);
                        if (bh < 225.0f && nx != nf) nx += nf > nx ? 1 : -1;
                        if (nx != nf) {
                            memcpy(q, cq7h_node[nx], sizeof q);
                            hunt_waypoint = 1;
                        }
                    }
                }
            } else continue;
            if (hunt_waypoint && (int32_t)(now - st[k].t) >= 8000 && !getenv("TT_VS_OLDCQXZ")) {
                float ground[3];
                memcpy(ground, q, sizeof ground);
                cqx_jit(e, ground);
                if (cqx_ground_near(ground)) {
                    tt_gcall(0x00053B30u, c, 0, NULL);
                    cqx_reseat(e, ground);
                    tt_dbg("[CQXHUNT] side %d %08X t %u stuck at %.1f %.1f -> %.1f %.1f\n",
                        sd, e, now, here[0], here[1], ground[0], ground[1]);
                    sv26_xyz26(e, here);
                    memcpy(st[k].p, here, sizeof here);
                    st[k].t = now; st[k].ord = st[k].bad_since = 0; st[k].n = 0;
                    continue;
                }
            }
            if (now - st[k].t >= 4000u && st[k].n == 1 && foe && d2 < 625.0f
                && cq14n_clear_melee(e, foe) && !getenv("TT_VS_OLDCQXD2")) {   /* (CQXD2) stuck twice: the chase walks where the march does not */
                st[k].n = 2; st[k].ord = now;
                if (cq_engage(e, foe, now) && (lg++ < 80 || getenv("TT_VS_CQLOG")))
                    tt_dbg("[CQXD2] t %u side %d %08X stuck at %.1f %.1f: hunts %08X %.1f u off\n", now, sd, e, here[0], here[1], foe, sqrtf(d2));
                continue;
            }
            int cq2z_need = 3;   /* (CQ2Z) a known trap: the same spot (8 u) put on toward the same node twice this match already. The logs:
                * one soldier jumped 12 times from 225,-120 (L7_L_cq_r4), 22 of 24 men 5+ times (L6), the base pit at 557,-332 every match;
                * the game walks them back onto the same spot, so they stood 12-30 s there each time. There: one stuck order is enough
                * (still unseen, or the CQ2V wait in sight). TT_VS_OLDCQ2Z=1: 3 orders always */
            if (point >= 0 && cq7h_on() && !getenv("TT_VS_OLDCQ2Z")) {
                int z, zn = 0; for (j = 0; j < CQ7H_N; ++j) { float dd = cq29_d2(here, cq7h_node[j]); if (dd < cq29_d2(here, cq7h_node[zn])) zn = j; }
                if (cq2z_ep == cq44_start) for (z = 0; z < CQ2Z_N; ++z)
                    if (cq2z_trap[z].n >= 2 && cq2z_trap[z].from == zn && cq29_d2(here, cq2z_trap[z].p) < 64.0f) { cq2z_need = 1; break; }
            }
            if (now - st[k].t >= 4000u && ++st[k].n >= cq2z_need && cq7h_on() && point >= 0) {   /* stuck 3 orders running: one node on, unseen */
                for (j = 0; j < CQ7H_N; ++j) { float dd = cq29_d2(here, cq7h_node[j]); if (dd < bn) { bn = dd; near = j; } }
                if (near != cq7h_at[point]) {
                    float r2[3]; memcpy(r2, cq7h_node[near + (cq7h_at[point] > near ? 1 : -1)], sizeof r2);
                    memcpy(view, here, sizeof view); view[2] += 1.0f;
                    if (!sv26_seen(view)) { memcpy(view, r2, sizeof view); view[2] += 1.0f; }
                    uint32_t zs = getenv("TT_VS_OLDCQXZ2") ? 40000u : getenv("TT_CQXZS") ? (uint32_t)atoi(getenv("TT_CQXZS")) : 12000u;
                    if (!getenv("TT_VS_OLDCQ2V") && zs < 30000u && coop_va_ok(coop_first_char, 0x500u)) {   /* (CQ2V) a jump in sight by player 1:
                        * 107-289 "put a node on" a match (L6_L_cq_r4 289), 12 s stuck in sight was enough, so men vanished and came out
                        * 20 u on before his eyes. Within 35 u of him (here or the node): 30 s first. TT_VS_OLDCQ2V=1: 12 s */
                        float px = MEMF(coop_first_char + 0xF0), py = MEMF(coop_first_char + 0xF4), ax = here[0] - px, ay = here[1] - py, bx = r2[0] - px, by = r2[1] - py;
                        if (ax * ax + ay * ay < 1225.0f || bx * bx + by * by < 1225.0f) zs = 30000u;
                    }
                    int cq2a_near = cq2_on() && !getenv("TT_VS_OLDCQ2A") && cq2_actor_hostile(e) && cq2_player_d(r2) < CQ2_RESEAT_MIN;
                    if (cq2a_near) {   /* (CQ2A) the jump landed a foe 15-27 u from a player, unseen (node 12 -> 11, 66 u, at 411,-118:
                        * L4/L7/L8_L_cq_r4 each), so he turned round and an uruk stood there; and CQ2X now sends any such jump back to
                        * the base. Not while the node is within 40 u of a player: he waits stuck (TT_VS_OLDCQ2A=1: as before) */
                        static uint32_t cq2a_t[96]; static int cq2a_lg;
                        if (now - cq2a_t[k] > 10000u && (cq2a_lg++ < 40 || getenv("TT_VS_CQLOG"))) { cq2a_t[k] = now;
                            tt_dbg("[CQ2A] t %u side %d %08X stuck at %.1f %.1f: no jump to %.1f %.1f, %.1f u from a player\n", now, sd, e, here[0], here[1], r2[0], r2[1], cq2_player_d(r2)); }
                        float hp[3]; static uint32_t hop_t[96]; static unsigned hop_n, hop_no;
                        if (cqhop_on() && now - hop_t[k] >= 4000u) {   /* (CQHOP) not left there */
                            hop_t[k] = now;
                            if (!cqhop_spot(here, r2, now - st[k].t, hp)) ++hop_no;
                            else {
                                tt_gcall(0x00053B30u, c, 0, NULL);
                                cqx_reseat(e, hp);
                                if (!getenv("TT_VS_OLDCQ2A")) { int z; for (z = 0; z < cq2_ntr; ++z) if (cq2_tr[z].e == e) { memcpy(cq2_tr[z].p, hp, sizeof hp); break; } }
                                if (++hop_n <= 60u || hop_n % 20u == 0) tt_dbg("[CQHOP] t %u side %d %08X stuck %u ms at %.1f %.1f %.1f, node held by a player: %.1f u on to %.1f %.1f %.1f (n %u, no spot %u)\n",
                                    now, sd, e, now - st[k].t, here[0], here[1], here[2], sqrtf(cq29_d2(here, hp)), hp[0], hp[1], hp[2], hop_n, hop_no);
                                st[k].n = 0; st[k].t = now; memcpy(st[k].p, hp, sizeof hp); memcpy(here, hp, sizeof hp);
                                memcpy(q, cq29_points[point].p, sizeof q); cq7h_route(e, point, q);
                            }
                        }
                    }
                    if (!cq2a_near && (!sv26_seen(view) || (now - st[k].t >= zs && !getenv("TT_VS_OLDCQXZ")))) {   /* (CQXZ) 40 s stuck: even in sight. (CQXZ2) 12 s: there every order dies at once (no path from that spot), it never walks out */
                        const char *why = ""; int got = -1;
                        cqx_jit(e, r2);
                        int ok = cqx_ground_near(r2);
                            if (ok && !getenv("TT_VS_OLDCQ19B") && !sv_pm_walk25(MEM32(e+0x2ECu),r2[0],r2[1])) ok=0;
                        if (!ok && !getenv("TT_VS_OLDC33A")) {   /* (C33A) */
                            got = cqx_rescue_spot(e,near, cq7h_at[point], r2, &why);
                            if (got < 0) { static uint32_t fl[96]; if (now - fl[k] > 10000u) { fl[k] = now;
                                tt_dbg("[C33A] t %u side %d %08X stuck at %.1f %.1f (near %d goal %d): no ground for a rescue (%s)\n", now, sd, e, here[0], here[1], near, cq7h_at[point], why);
                                { static int dumped; int nj = near + (cq7h_at[point] > near ? 1 : -1); if (dumped < 6 && nj >= 0 && nj < CQ7H_N) { ++dumped;
                                  cqx_pm_any(cq7h_node[nj][0], cq7h_node[nj][1], cq7h_node[nj][2], 1); } } } }
                            else tt_dbg("[C33A] t %u side %d %08X stuck at %.1f %.1f: next node had no ground, node %d at %.1f %.1f %.1f\n", now, sd, e, here[0], here[1], got, r2[0], r2[1], r2[2]);
                        } else got = ok ? 1 : -1;
                        if (got >= 0) {
                            tt_gcall(0x00053B30u, c, 0, NULL);
                            cqx_reseat(e, r2);   /* (CQXJ) */
                            if (!getenv("TT_VS_OLDCQ2A")) { int z; for (z = 0; z < cq2_ntr; ++z) if (cq2_tr[z].e == e) { memcpy(cq2_tr[z].p, r2, sizeof r2); break; } }   /* (CQ2A) our own jump: not one for CQ2X to send back to the base */
                            if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXD] t %u side %d %08X stuck at %.1f %.1f: put a node on to %.1f %.1f (point %c)\n",
                                now, sd, e, here[0], here[1], r2[0], r2[1], 'A' + point);
                            if (!getenv("TT_VS_OLDCQ2Z")) {   /* (CQ2Z) remember the spot */
                                int z, slot = -1, old = 0;
                                if (cq2z_ep != cq44_start) { memset(cq2z_trap, 0, sizeof cq2z_trap); cq2z_ep = cq44_start; }
                                for (z = 0; z < CQ2Z_N; ++z) {
                                    if (cq2z_trap[z].n && cq2z_trap[z].from == near && cq29_d2(here, cq2z_trap[z].p) < 64.0f) { slot = z; break; }
                                    if (!cq2z_trap[z].n || cq2z_trap[z].t < cq2z_trap[old].t) old = z;
                                }
                                if (slot < 0) { slot = old; memcpy(cq2z_trap[slot].p, here, sizeof cq2z_trap[slot].p); cq2z_trap[slot].from = near; cq2z_trap[slot].n = 0; }
                                if (cq2z_trap[slot].n < 255) ++cq2z_trap[slot].n;
                                cq2z_trap[slot].t = now;
                                if (cq2z_trap[slot].n == 2) tt_dbg("[CQ2Z] t %u trap at %.1f %.1f (node %d): next one stuck there goes on at the first stuck order\n",
                                    now, here[0], here[1], near);
                            }
                            st[k].n = 0; st[k].t = now; memcpy(st[k].p, r2, sizeof r2); memcpy(here, r2, sizeof r2);
                            memcpy(q, cq29_points[point].p, sizeof q); cq7h_route(e, point, q);
                        }
                    }
                } else if (!getenv("TT_VS_OLDCQXZ3") && cq29_d2(here, q) > 9.0f) {   /* (CQXZ3) stuck by the point itself (its nearest node is the point's):
                    * the node rescue never came, one sat 11 u from B for 60 s+; same rule, onto his spot by the point */
                    float r3[3]; memcpy(r3, q, sizeof r3);
                    memcpy(view, here, sizeof view); view[2] += 1.0f;
                    if (!sv26_seen(view)) { memcpy(view, r3, sizeof view); view[2] += 1.0f; }
                    if (!sv26_seen(view) || now - st[k].t >= (getenv("TT_CQXZS") ? (uint32_t)atoi(getenv("TT_CQXZS")) : 12000u)) {
                        cqx_jit(e, r3);
                        if (cqx_ground_near(r3)) {
                            tt_gcall(0x00053B30u, c, 0, NULL);
                            cqx_reseat(e, r3);
                            if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXZ3] t %u side %d %08X stuck at %.1f %.1f by point %c: put on %.1f %.1f\n",
                                now, sd, e, here[0], here[1], 'A' + point, r3[0], r3[1]);
                            st[k].n = 0; st[k].t = now; memcpy(st[k].p, r3, sizeof r3); memcpy(here, r3, sizeof r3);
                        }
                    }
                }
            }
            if (cq29_d2(here, q) < 2.25f && !getenv("TT_VS_OLDCQXJ")) continue;   /* (CQXJ) already there */
            if (getenv("TT_CQXRESET") && st[k].n >= 1) {   /* (test) a stuck soldier's combat leftovers reset, by bits */
                unsigned rb = (unsigned)atoi(getenv("TT_CQXRESET")); static int rl;
                if (rl++ < 60) tt_dbg("[CQXRESET] t %u %08X n %d 120 %08X 4EC %08X 4AC %08X 440 %08X 49C %08X 3E0 %08X 3F0 %08X lock %08X b30 %08X b44 %08X\n", now, e, st[k].n,
                    MEM32(e + 0x120u), MEM32(e + 0x4ECu), MEM32(e + 0x4ACu), MEM32(e + 0x440u), MEM32(e + 0x49Cu), MEM32(e + 0x3E0u), MEM32(e + 0x3F0u), MEM32(c + 0x98u), MEM32(c + 0x30u), MEM32(c + 0x44u));
                if (rb & 1u) MEM32(e + 0x120u) = 0;
                if (rb & 2u) { MEM32(e + 0x4ECu) = 0; MEM32(e + 0x4ACu) = 0xFFFFFFFFu; MEM32(e + 0x440u) = 0xFFFFFFFFu; }
                if (rb & 4u) MEM32(e + 0x49Cu) &= ~0x80u;
                if (rb & 8u) { MEM32(c + 0x98u) = 0; MEM32(c + 0x9Cu) = 0; }
                if (rb & 16u) { MEM32(e + 0x3E0u) = 0; MEM32(e + 0x3E8u) = 0; MEM32(e + 0x3F0u) = 0; MEM32(e + 0x3F4u) = 0; }
            }
            if ((getenv("TT_CQXWAKE") || !getenv("TT_VS_OLDCQXW")) && st[k].n >= (getenv("TT_CQXWAKEN") ? atoi(getenv("TT_CQXWAKEN")) : 0) && MEM32(c + 0x58u) <= 2u) {   /* (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0->1) and 6 (1/2->hub 8) */
                const char *s = getenv("TT_CQXWAKE") ? getenv("TT_CQXWAKE") : "22,6"; char *en; unsigned fl = getenv("TT_CQXWAKEF") ? (unsigned)atoi(getenv("TT_CQXWAKEF")) : 4u, s0 = MEM32(c + 0x58u); static int wl;
                if (fl & 1u) MEM32(c + 0x38u) &= ~0x20u;
                if (fl & 8u) sv_gdump25(c);   /* (CQXW8) the Conquest brain graph, once per graph */
                if (fl & 2u) tt_gcall(0x00053B30u, c, 0, NULL);
                if (fl & 4u) { MEM32(c + 0x30u) &= ~0x00200000u; MEM32(c + 0x38u) &= ~0x00200000u; }   /* (CQXW4) input 21 leads to idle 0/1 */
                while (*s) { uint32_t in = (uint32_t)strtoul(s, &en, 0); if (en == s) break; tt_gcall(0x00055C70u, c + 0x20u, 1, &in); s = *en == ',' ? en + 1 : en; }
                if (wl++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXW] t %u %08X n %d state %u -> %u b30 %08X b38 %08X\n", now, e, st[k].n, s0, MEM32(c + 0x58u), MEM32(c + 0x30u), MEM32(c + 0x38u));
            }
            if (!getenv("TT_VS_OLDCQXW10") && st[k].n >= 1 && (MEM32(c + 0x58u) == 10u || MEM32(c + 0x58u) == 9u)
                && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) == (getenv("TT_CQXW10N") ? (uint32_t)atoi(getenv("TT_CQXW10N")) : 28u)) {   /* (CQXW10)
                 * the Uruk graph (28 states): its hub 8 drops to 10 (t45) whenever input 6 is not held, and 10 has no way back on a march:
                 * 55 % of the stuck samples. Input 5 takes 10 back to the hub (t102), 6 keeps it there */
                const char *s = getenv("TT_CQXWAKE10") ? getenv("TT_CQXWAKE10") : "5,6"; char *en; unsigned s0 = MEM32(c + 0x58u); static int wl10;
                while (*s) { uint32_t in = (uint32_t)strtoul(s, &en, 0); if (en == s) break; tt_gcall(0x00055C70u, c + 0x20u, 1, &in); s = *en == ',' ? en + 1 : en; }
                if (wl10++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXW10] t %u %08X n %d state %u -> %u b30 %08X\n", now, e, st[k].n, s0, MEM32(c + 0x58u), MEM32(c + 0x30u));
            }
            cqx_dir_calling = 1; cq33_move(e, q); cqx_dir_calling = 0; st[k].ord = now;
            if (getenv("TT_CQXDUMP2")) {   /* (CQXDUMP2) actor and brain words: 3 walking soldiers, 3 stuck 6 orders running */
                static int nd[2]; static uint32_t dw[64], ds[64]; int w = st[k].n >= 3 ? 1 : st[k].t == now && st[k].n == 0 ? 0 : -1, m, seen = 0, done = 0;   /* (CQXDUMP3) the same soldier walking, then stuck */
                for (m = 0; m < nd[0]; ++m) if (dw[m] == e) seen = 1;
                for (m = 0; m < nd[1]; ++m) if (ds[m] == e) done = 1;
                if (w == 0 && (seen || nd[0] >= 64)) w = -1;
                if (w == 1 && (!seen || done || nd[1] >= 64)) w = -1;
                if (w >= 0) {
                    uint32_t o; if (w) ds[nd[1]++] = e; else dw[nd[0]++] = e;
                    for (o = 0; o < 0x500u; o += 32u) tt_dbg("[CQXDUMP2] %s %08X a %03X %08X %08X %08X %08X %08X %08X %08X %08X\n", w ? "stuck" : "walk", e, o,
                        MEM32(e + o), MEM32(e + o + 4u), MEM32(e + o + 8u), MEM32(e + o + 12u), MEM32(e + o + 16u), MEM32(e + o + 20u), MEM32(e + o + 24u), MEM32(e + o + 28u));
                    for (o = 0; o < 0x240u; o += 32u) tt_dbg("[CQXDUMP2] %s %08X b %03X %08X %08X %08X %08X %08X %08X %08X %08X\n", w ? "stuck" : "walk", e, o,
                        MEM32(c + o), MEM32(c + o + 4u), MEM32(c + o + 8u), MEM32(c + o + 12u), MEM32(c + o + 16u), MEM32(c + o + 20u), MEM32(c + o + 24u), MEM32(c + o + 28u));
                }
            }
            if (lg++ < 80 || getenv("TT_VS_CQLOG")) tt_dbg("[CQXD] t %u side %d %08X at %.1f %.1f -> %c via %.1f %.1f (stuck %d) bst %u b30 %08X order %08X st %u f110 %08X f49C %08X b3B8 %u pm %08X wlk %d%d u %d%d pmq %d\n",   /* (CQXDIAG) (CQXPM) wlk = his spot / the node open on his pathmap, u = on any, pmq = the node's pathmap */
                now, sd, e, here[0], here[1], point >= 0 ? 'A' + point : '*', q[0], q[1], st[k].n,
                MEM32(c + 0x58u), MEM32(c + 0x30u), MEM32(c + 8u), MEM32(e + 0x408u), MEM32(e + 0x110u), MEM32(e + 0x49Cu), (unsigned)MEM8(e + 0x3B8u), MEM32(e + 0x2ECu),
                sv_pm_walk25(MEM32(e + 0x2ECu), here[0], here[1]), sv_pm_walk25(MEM32(e + 0x2ECu), q[0], q[1]),
                vs_union_walk(here[0], here[1]), vs_union_walk(q[0], q[1]), cqx_pmq(q));
        }
    }
    s = getenv("TT_VS_CQACTIVE");
    cap = s ? atoi(s) : 16;
    if (cap < 1) cap = 1;
    if (cap > 64) cap = 64;
    s = getenv("TT_VS_CQRANGE");
    range = s ? (float)atof(s) : 60.0f;
    if (!(range >= 5.0f)) range = 5.0f;
    if (range > 500.0f) range = 500.0f;
    s = getenv("TT_VS_CQREINFMS");
    reinf_ms = s ? atoi(s) : 1500;
    if (reinf_ms < 200) reinf_ms = 200;
    if (reinf_ms > 20000) reinf_ms = 20000;
    s = getenv("TT_VS_CQVBASE");
    have_base = s && sscanf(s, "%f,%f,%f", &base[0], &base[1], &base[2]) == 3;
    if (!s && MEM32(0x1BB2A4u) == 9u) { base[0] = 169.0f; base[1] = 107.2f; base[2] = 23.5f; have_base = 1; }   /* (B28) the Deeping Wall: the villains' base, as tried in B27 */
    else if (!s && cq29_enabled) { memcpy(base, cq29_bases[1], sizeof base); have_base = 1; }   /* (B38) the other Conquest maps: their villains' base */
    if (cq29_enabled) {
        int front = cq29_front(-1);
        if (front >= 0) {
            memcpy(base, cq29_points[front].p, sizeof base); have_base = 1;
        }
    }
    if (!ticked) tt_dbg("[CQ] on: level %u, cap %d, range %.0f\n", level, cap, range);
    ticked = 1;

    cq44_recycle(now);
    g8_frame(now);   /* (G8C, G8R) versus_g8.inc */
    cq_hole_admit_troll();
    cq33_frame(now, reinf_ms);   /* B33, after B29 death ledger, before battle orders */
    cqd_frame(now);   /* (C7H3) */
    cq10p3_frame(now);   /* (CQ10P3) soldiers shut in a pocket of the walking graph */
    cqs_frame(now);   /* (C7H4) */
    if (cq29_enabled && cq33_ready && cql2_level != coop_level_n && !getenv("TT_VS_CQNOARMYBASE")) {   /* (C7L2) */
        cql2_level = coop_level_n; cql2_place(now);
    } else if (cq29_enabled && cq33_ready && !getenv("TT_VS_CQNOARMYBASE")) {
        cql2_retry(now);   /* (A9SP) the same level's leftovers, bounded */
    }
    if (cq29_enabled && cq33_ready) a9op_open(now);   /* (A9OP) Amon Hen opening, once per level, after the army/roster are placed */

    /* Optional (TT_VS_CQKEEPOBJ=1): keep the elves (side 23, 'ElvenWarriorObj*') topped up.
     * Off by default: the Eye came from a Fellowship companion of type 2
     * ('variableFellowObj2'), now blocked in cq_block_failcam (b27_t7). */
    s = getenv("TT_VS_CQKEEPOBJ");
    if (s && atoi(s)) {
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i];
            if (cq_alive(e) && MEM32(e + 0x114u) == 23u
                && (int32_t)MEM32(e + 0x2FCu) < (int32_t)MEM32(e + 0x300u))
                MEM32(e + 0x2FCu) = MEM32(e + 0x300u);
        }
    }

    for (side = 0; side < 2; ++side) {
        int count = 0;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i], target;
            float distance2;
            int pos, j;
            if (!cq_soldier(e, side)) continue;
            if (cq_party_actor(e)) continue;
            ++standing[side];
            if (!cqw_held(e, now)) {
                uint32_t rival = cqd25_rival(e);   /* (CQDUEL) the duel's rival first, so the two never pull him two ways */
                if (!rival) rival = cq14n_contact(e, side);
                if (rival) {
                    int accepted = cq_engage(e, rival, now);
                    ordered[side] += accepted;
                    if (accepted && getenv("TT_VS_CQLOG")) tt_dbg("[CQ14N] t %u side %d actor %08X melee %08X distance %.2f\n",
                        now, side, e, rival, sqrtf(cq_distance2(e, rival)));
                    if ((getenv("TT_VS_OLDCQ19A") || cq_distance2(e,rival)<42.25f) && !cqd25_owns(e)) a10cm_swing(e, rival, i, side, now);   /* (A10CM) in contact but not swinging */
                    continue;
                }
            }
            /* The legacy pass transports live enemies to the player when it
             * cannot engage across a pathmap. CQX already assigned their route. */
            if (cqx_dir_on() || cqd_hunting(e, now)) continue;
            if (!side && cq_alive(coop_first_char)
                && MEM32(e + 0x2ECu) == MEM32(coop_first_char + 0x2ECu)
                && fabsf(MEMF(e + 0xF8u) - MEMF(coop_first_char + 0xF8u)) < 4.0f
                && cq_distance2(e, coop_first_char) <= range * range) ++hero_ground;
            if (cq33_pushing(e, now)) {
                int point;
                for (point = 0; point < cq45_npoints(); ++point) {
                    uint32_t rival = cq_point_rival(e, side, point);
                    if (rival) { ordered[side] += cq_engage(e, rival, now); break; }
                }
                continue;
            }
            target = cq_nearest(e, side, &distance2);
            /* (B39) Conquest: villains beyond range may still be picked, so
             * the reinforcement branch below can bring idle far ones in. */
            if (!target || (!(distance2 <= range * range)
                && !(!side && cq29_enabled && have_base && !far_off))) continue;
            /* Keep the closest cap entries, in ascending distance order. */
            pos = 0;
            while (pos < count && candidates[pos].distance2 <= distance2) ++pos;
            if (pos >= cap) continue;
            if (count < cap) ++count;
            for (j = count - 1; j > pos; --j) candidates[j] = candidates[j - 1];
            candidates[pos].actor = e;
            candidates[pos].target = target;
            candidates[pos].distance2 = distance2;
        }
        for (i = 0; i < count; ++i) {
            uint32_t e = candidates[i].actor, target = candidates[i].target;
            if (!side && (!(candidates[i].distance2 <= range * range) || MEM32(e + 0x2ECu) != MEM32(target + 0x2ECu)
                || fabsf(MEMF(e + 0xF8u) - MEMF(target + 0xF8u)) >= 4.0f)) {
                float p[3], from[3];
                if (!have_base || !cq_alive(coop_first_char) || hero_ground >= cap
                    || now - last_reinf < (uint32_t)reinf_ms) continue;
                from[0] = MEMF(e + 0xF0u);
                from[1] = MEMF(e + 0xF4u);
                from[2] = MEMF(e + 0xF8u);
                p[0] = base[0] + (float)(reinf_k % 5u) * 1.5f;
                p[1] = base[1] + (float)(reinf_k / 5u % 5u) * 1.5f;
                p[2] = base[2];
                if (cq7h_on() && cq44_simple() && !getenv("TT_VS_OLDREV3D")) {   /* (REV3D) not a heap on the front's grid */
                    if (sv26_seen(from) || !cq7h_spawn(-1, p)) { ++reinf_k; continue; }
                } else
                if (cq44_simple()) {
                    float view[3];
                    if (sv26_seen(from) || !sv26_ground26(p, 6.0f, 18.0f)) { ++reinf_k; continue; }
                    memcpy(view, p, sizeof view); view[2] += 0.5f;
                    if (!(sv26_distance(view, 0) >= 30.0f) || sv26_seen(view)) { ++reinf_k; continue; }
                } else if (!a9sp_place_ok("cq_frame", now, e, side, 6.0f, 18.0f, p)) {
                    /* (A9SP) legacy (non-simple) CQ: this grid point around the base was never
                     * checked at all before; same final gate as the other five sites. */
                    ++reinf_k; continue;
                }
                sv_put(e, p);
                if (cq44_simple() && getenv("TT_VS_CQLOG")) {
                    float view[3]; sv26_xyz26(e, view);
                    tt_dbg("[CQ44] transport t %u e %08X d1 %.2f screen %d\n", now, e, sv26_distance(view, 0), sv26_seen(view));
                }
                if (!(MEM32(e + 0x110u) & 0x1000u)) {
                    uint32_t one = 1;
                    tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one);
                }
                MEM8(e + 0x3B8u) = 0;
                MEM32(e + 0x110u) |= 0x9000u;
                ordered[side] += cq_engage(e, cq3d_near && cq_alive(coop_first_char) ? coop_first_char : target, now);   /* (REV3D) */
                cq3d_near = 0;
                last_reinf = now;
                ++reinf_k;
                ++reinforcements;
                g2v_note(e, p, side);
                tt_dbg("[CQ] reinforcement e %08X from %.1f %.1f %.1f to %.1f %.1f %.1f front %c\n",
                       e, from[0], from[1], from[2], p[0], p[1], p[2],
                       cq29_enabled && cq29_front(-1) >= 0 ? 'A' + cq29_front(-1) : '-');
                continue;
            }
            ordered[side] += cq_engage(e, target, now);
        }
    }

    if (getenv("TT_VS_CQLOG") && now - last_log >= 5000u) {
        uint32_t side_values[12];
        int side_counts[12] = { 0 }, nsides = 0, hp = 0;
        int in_range = 0, same_pm = 0, near_z = 0, used;
        char sides[384];
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i];
            if (e != coop_first_char && e != coop_p2 && cq_alive(e)) {
                uint32_t value = MEM32(e + 0x114u);
                int j;
                for (j = 0; j < nsides && side_values[j] != value; ++j) {}
                if (j < nsides) ++side_counts[j];
                else if (nsides < 12) {
                    side_values[nsides] = value;
                    side_counts[nsides++] = 1;
                }
            }
            if (cq_soldier(e, 0)) {
                float distance2;
                uint32_t target = cq_nearest(e, 0, &distance2);
                if (target && distance2 <= range * range) {
                    ++in_range;
                    if (MEM32(e + 0x2ECu) == MEM32(target + 0x2ECu)) ++same_pm;
                    if (fabsf(MEMF(e + 0xF8u) - MEMF(target + 0xF8u)) < 4.0f) ++near_z;
                }
            }
            for (side = 0; side < 2; ++side) {
                if (cq_soldier(e, side)) {
                    uint32_t c = MEM32(e + 0x494u);
                    if (coop_va_ok(c, 0x240u) && MEM32(c + 0x98u) != 0) ++with_target[side];
                }
            }
        }
        if (coop_first_char >= 0x10000u && coop_va_ok(coop_first_char, 0x500u))
            hp = (int32_t)MEM32(coop_first_char + 0x2FCu);
        tt_dbg("[CQ] t %u villains %d standing, %d ordered, %d with a target | allies %d standing, %d ordered, %d with a target | P1 hp %d | reinforcements %d\n",
               now, standing[0], ordered[0], with_target[0],
               standing[1], ordered[1], with_target[1], hp, reinforcements);
        used = snprintf(sides, sizeof sides, "[CQ] sides:");
        for (i = 0; i < nsides; ++i)
            used += snprintf(sides + used, sizeof sides - (size_t)used,
                             " v%u=%d", side_values[i], side_counts[i]);
        tt_dbg("%s\n", sides);
        tt_dbg("[CQ] reach: villains in range %d, same pathmap %d, |dz|<4 %d\n",
               in_range, same_pm, near_z);
        ordered[0] = ordered[1] = 0;
        reinforcements = 0;
        last_log = now;
    }
}

int cq_block_end(uint32_t code)
{
    static unsigned count;
    if (cq_on() && code == 5 && coop_first_char >= 0x10000u
        && coop_va_ok(coop_first_char, 0x500u)
        && (int32_t)MEM32(coop_first_char + 0x2FCu) > 0) {
        ++count;
        if (count == 1u || count % 60u == 0u)
            tt_dbg("[CQ] mission end 5 blocked (P1 alive, hp %d) count %u\n",
                   (int32_t)MEM32(coop_first_char + 0x2FCu), count);
        return 1;
    }
    return 0;
}

/* (B27) The mission-failed camera (Eye, mode 20) is prepared by sub_000695F0, called from the
 * damage code (0x843B0) when a protected actor of type 2 dies. In conquest, with P1 alive, skip
 * it (the override pops ret 16 = 20 bytes). Args: [esp+4] the actor that died. */
int cq_block_failcam(void)
{
    static unsigned count;
    uint32_t actor = MEM32(esp + 4u);
    if (!cq_on() || !cq_alive(coop_first_char)) return 0;
    ++count;
    tt_dbg("[CQ] failure camera blocked #%u: actor %08X side %u, caller %08X\n", count, actor,
           coop_va_ok(actor, 0x500u) ? MEM32(actor + 0x114u) : 0xFFFFFFFFu, MEM32(esp));
    return 1;
}

/* (C6S) a point taken or lost: the faction's notice */
/* (CQ9A) domination, kill streaks, captures and defences paying tickets, a warning with no points held */
static uint32_t cq9_epoch, cq9_dom_t, cq9_none_t, cq9_cont[CQ_MAXPTS], cq9_def_t[CQ_MAXPTS];
static int cq9_t0, cq9_streak, cq9_dom_side, cq9_dom_said, cq9_none_on;
static int cq9_on(void) { return !getenv("TT_VS_OLDCQ9A") && cq43_solo(); }
static void cq9_sync(void)   /* a new match: all afresh */
{
    if (cq9_epoch == cq44_start && cq9_t0 > 0) return;
    cq9_epoch = cq44_start;
    cq9_t0 = cq29_tickets[0] > cq29_tickets[1] ? cq29_tickets[0] : cq29_tickets[1];
    cq9_streak = cq9_dom_side = cq9_dom_said = cq9_none_on = 0; cq9_dom_t = cq9_none_t = 0;
    memset(cq9_cont, 0, sizeof cq9_cont); memset(cq9_def_t, 0, sizeof cq9_def_t);
    cqrf_given[0] = cqrf_given[1] = 0; cqrf_cut[0] = cqrf_cut[1] = 0;
}
/* (CQREFUND, 2026-12-22) some 40 rewards give tickets back, nearly all to player 1's side: in Q21A as Isengard 65 men
 * died and 110 tickets came back, so its count stood at 290 of 300 after 15 minutes. Each side now gets back at most half of all it has
 * lost. TT_VS_OLDCQREFUND=1: as before */
static int cqrf_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQREFUND"); tt_dbg("[CQREFUND] %s\n", v ? "on: at most half of the losses comes back" : "off (TT_VS_OLDCQREFUND=1)"); } return v; }
static int cq9_add(int side, int n)   /* tickets given, never past the start */
{
    int room;
    if (cqrf_on() && side >= 0 && side <= 1 && n > 0) {
        cq9_sync();
        room = (cq9_t0 - cq29_tickets[side] + cqrf_given[side]) / 2 - cqrf_given[side];
        if (room < 0) room = 0;
        if (n > room) { cqrf_cut[side] += (unsigned)(n - room); n = room; }
    }
    if (side < 0 || side > 1 || n <= 0 || cq29_tickets[side] <= 0) return 0;
    room = cq9_t0 - cq29_tickets[side]; if (room < 0) room = 0;
    if (n > room) n = room;
    if (!getenv("TT_VS_OLDCQ19A")) cq19a.refunds[side]+=(unsigned)n;
    cq29_tickets[side] += n; cqrf_given[side] += n;
    return n;
}
static void cq9_kill(uint32_t now)
{
    char t[64]; int add;
    if (!cq9_on() || cq29_winner || vs_state != 0) return;
    cq9_sync();
    cq9b_multi(now);   /* (CQ9B) */
    ++cq9_streak;
    ++cq9c_kills; if (cq9_streak > cq9c_bstreak) cq9c_bstreak = cq9_streak;   /* (CQ9C) */
    if (!getenv("TT_VS_OLDCQ10V") && (cq9c_kills == 10 || cq9c_kills % 25 == 0)) {   /* (CQ10V) the kill milestones */
        add = cq9_add(cq_player_villain(), 1); cq_earn_merit(1);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("%d KILLS! +%d TICKET", "%d BAJAS! +%d REFUERZO"), cq9c_kills, add);
        else snprintf(t, sizeof t, tt_mode_text("%d KILLS!", "%d BAJAS!"), cq9c_kills);
        vs_notice_post(t, 1600u, 0, 0xFF40C0FFu, !getenv("TT_VS_OLDCQ10W"));   /* (gold; CQ10W forced) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10V] kill %d t %u tickets +%d\n", cq9c_kills, now - cq44_start, add);
    }
    if (cq9_streak % 7 == 0) cq9g_arm(now);   /* (CQ9G) */
    if (cq9_streak == 3) cq9n_cry(now);   /* (CQ9N) */
    if (cq9_streak == 6) cq9x_mark(now);   /* (CQ9X) */
    if (cq9_streak % 5) return;
    add = cq9_add(cq_player_villain(), cq9_streak >= 10 ? 8 : 4);
    if (add > 0) snprintf(t, sizeof t, cq9_streak >= 10 ? tt_mode_text("UNSTOPPABLE! %d IN A ROW: +%d TICKETS", "IMPARABLE! %d SEGUIDAS: +%d REFUERZOS")
        : tt_mode_text("KILL STREAK %d: +%d TICKETS", "RACHA DE %d: +%d REFUERZOS"), cq9_streak, add);
    else snprintf(t, sizeof t, cq9_streak >= 10 ? tt_mode_text("UNSTOPPABLE! %d IN A ROW", "IMPARABLE! %d SEGUIDAS")
        : tt_mode_text("KILL STREAK %d", "RACHA DE %d"), cq9_streak);
    cq14d_post(t, 2000u, 0, 0xFF40FF80u, CQ14D_STREAK);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] streak t %u kills %d tickets +%d (h %d v %d)\n", now - cq44_start, cq9_streak, add, cq29_tickets[0], cq29_tickets[1]);
}
/* (CQ9O) the dawn: once a match, a side far behind gets its help */
static uint32_t cq9o_epoch; static int cq9o_done;
static int cq9o_on(void) { return !getenv("TT_VS_OLDCQ9O") && cq43_solo(); }
static void cq9o_frame(uint32_t now)
{
    int pv, my, their, add, i, healed = 0, hurt = 0; char t[64];
    if (!cq9o_on()) return;
    if (cq9o_epoch != cq44_start) { cq9o_epoch = cq44_start; cq9o_done = 0; }
    if (cq9o_done || cq29_winner || vs_state != 0 || cq9_t0 <= 0) return;
    if (now - cq44_start < 90000u || now - cq44_start + 30000u >= cq_match_ms()) return;
    pv = cq_player_villain(); my = cq29_tickets[pv]; their = cq29_tickets[!pv];
    if (my <= 0 || my * 100 > cq9_t0 * 35 || (their - my) * 4 < cq9_t0) return;
    cq9o_done = 1;
    add = cq9_add(pv, 8);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; int32_t mx, hp;
        if (cq_soldier(e, !pv)) {   /* (his own: to full) */
            mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
            if (mx > 0 && mx <= 100000 && hp > 0 && hp < mx) { MEM32(e + 0x2FCu) = (uint32_t)mx; ++healed; }
        } else if (cq_soldier(e, pv) && !cq_hole_troll(e)) {   /* (the enemy falters) */
            hp = (int32_t)MEM32(e + 0x2FCu);
            if (hp > 1) { hp -= hp * 3 / 10; MEM32(e + 0x2FCu) = (uint32_t)(hp < 1 ? 1 : hp); ++hurt; }
        }
    }
    if (!pv) snprintf(t, sizeof t, tt_mode_text("LOOK TO THE EAST AT DAWN! +%d TICKETS", "AL ALBA, MIRAD AL ESTE! +%d REFUERZOS"), add);
    else snprintf(t, sizeof t, tt_mode_text("THE NAZGUL FLY OVER THE FIELD! +%d", "LOS NAZGUL SOBREVUELAN EL CAMPO! +%d"), add);
    if (add <= 0 && !getenv("TT_VS_OLDREV4N")) snprintf(t, sizeof t, "%s", !pv ? tt_mode_text("LOOK TO THE EAST AT DAWN!", "AL ALBA, MIRAD AL ESTE!")
        : tt_mode_text("THE NAZGUL FLY OVER THE FIELD!", "LOS NAZGUL SOBREVUELAN EL CAMPO!"));   /* (REV4N) not "+0" */
    vs_notice_post(t, 3200u, 1, 0xFF40C0FFu, 1);   /* (gold, ABGR) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9O] dawn t %u tickets %d vs %d start %d: +%d healed %d enemies hurt %d\n", now - cq44_start, my, their, cq9_t0, add, healed, hurt);
}
/* (CQ9P) the spawn screen: where player 1 comes back */
static int cq9p_on(void) { return !getenv("TT_VS_OLDCQ9P") && cq43_solo() && cq44_simple() && !getenv("TT_VS_CQNOPOSTSPAWN"); }
static int cq9p_down(void) { return cq19_menu || coop_down[0] || vs_fell[0]; }
static int cq9p_get(void)
{
    if (!cq9p_on() || cq9p_epoch != cq44_start) return -1;
    if (cq9p_pick == -3) return cq9t_ok() ? -3 : -1;   /* (CQ9T) */
    if (cq9p_pick == -2) return -2;
    if (cq9p_pick < 0 || cq9p_pick >= cq45_npoints() || cq9p_pick >= CQ_MAXPTS) return -1;
    if (cq29_points[cq9p_pick].owner != (cq_player_villain() ? -1 : 1)) return -1;
    return cq9p_pick;
}
static void cq9p_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu;
    uint32_t press;
    int opt[3 + CQ_MAXPTS], n = 0, i, cur = 0, own;
    if (!cq9p_on()) return;
    if (cq9p_epoch != cq44_start) { cq9p_epoch = cq44_start; cq9p_pick = -1; prev = 0xFFFFFFFFu; }
    if (!cq9p_down() || cq29_winner || vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    if (cq9p_get() != cq9p_pick) cq9p_pick = cq19_hero()?-2:-1;   /* (the point lost meanwhile) */
    press = vs_respawn_buttons(cq19_menu_on() ? &cq_spawn_buttons : &prev);
    if (cq19_menu_on() && (press & 16u)) cq_spawn_confirmed = 1;
    if (cq19_menu!=1 && cq19_menu_on() && (press & 3u)) {
        extern int tt_vs_no_ranged(void);
        int available[4], nclass = 1, index = 0;
        if (cq19_classes()) {
            available[0]=0; available[nclass++]=3; available[nclass++]=1;
        } else {
        available[0] = cq3_cls() == 1 ? 1 : 0;   /* (CQ3) the menu's class is the body: no switching it here, only to the hero */
        if (!tt_vs_no_ranged() && cq3_cls() < 0) available[nclass++] = 1;
        }
        if (cq_merit >= 5 && cq_asc_on()) available[nclass++] = 2;
        for (i = 0; i < nclass; ++i) if (available[i] == cq_spawn_class) index = i;
        cq_spawn_class = available[(index + ((press & 2u) ? 1 : nclass - 1)) % nclass];
        if (cq19_classes()) tt_dbg("[CQCLASS] pick %d (0 sword 3 pike 1 bow 2 hero)\n",cq_spawn_class);
    }
    if (!(press & 12u)) return;
    own = cq_player_villain() ? -1 : 1;
    if (!cq19_hero()) opt[n++] = -1; opt[n++] = -2;
    if (!cq19_hero() && cq9t_ok()) opt[n++] = -3;   /* (CQ9T) */
    for (i = 0; i < cq45_npoints() && i < CQ_MAXPTS; ++i) if (cq29_points[i].owner == own) opt[n++] = i;
    for (i = 0; i < n; ++i) if (opt[i] == cq9p_pick) cur = i;
    cur = (press & 8u) ? (cur + 1) % n : (cur + n - 1) % n;
    cq9p_pick = opt[cur];
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9P] spawn pick %d of %d t %u\n", cq9p_pick, n, now - cq44_start);
}
static void cq9p_hud(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el; char t[96], w[24]; int pk; uint32_t now = coop_now(), left = 0;
    if (cq19u_on() && !cq9p_down() && (cq19_offer || cq19u_loading_bow()) && coop_va_ok(tmpl,0xDCu)) {
        const char *hint=cq19_offer?tt_mode_text("BECOME A HERO? R3 YES","QUIERES SER HEROE? R3 SI"):"";
        if (!el) el=xbox_ContiguousAlloc(0xDCu,16u);
        snprintf(t,sizeof t,"%s%s%s",hint,cq19_offer && cq19u_loading_bow()?" / ":"",
                 cq19u_loading_bow()?tt_mode_text("RELOADING","RECARGANDO"):"");
        cq19u_hint(5,0xFF80FFFFu,t);
        return;
    }
    if (cq19_offer && !cq9p_down() && !cq29_winner && vs_state==0 && coop_va_ok(tmpl,0xDCu)) {
        if (!el) el=xbox_ContiguousAlloc(0xDCu,16u);
        if (el) cq_hud_text(el,tmpl,80,184,480,26,0xFF80FFFFu,
            tt_mode_text("BECOME A HERO? R3 YES / KEEP PLAYING TO SAVE","QUIERES SER HEROE? R3 SI / SIGUE PARA GUARDAR"));
        return;
    }
    if (!cq9p_on() || cq9p_epoch != cq44_start || !cq9p_down() || cq29_winner || vs_state != 0 || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    pk = cq9p_get();
    if (pk >= 0) snprintf(w, sizeof w, "%c", 'A' + pk);
    else snprintf(w, sizeof w, "%s", pk == -3 ? tt_mode_text("THE BANNER", "EL ESTANDARTE") : pk == -2 ? tt_mode_text("BASE", "LA BASE") : tt_mode_text("THE FRONT", "EL FRENTE"));   /* (CQ9T) */
    if (coop_down[0] && (int32_t)(now - coop_down_t[0]) >= 0) {
        uint32_t wait = cq19_menu_on() ? 9000u : 5000u;
        uint32_t age = now - coop_down_t[0];
        if (age < wait) left = (wait - age + 999u) / 1000u;
    }
    if (cq19_menu_on()) {
        static uint32_t detail;
        const char *role = cq_spawn_class == 2 ? tt_mode_text("HERO", "HEROE")
            : cq_spawn_class == 1 ? tt_mode_text("ARCHER", "ARQUERO") : cq3_cls() == 2 ? tt_mode_text("PIKEMAN", "LANCERO") : tt_mode_text("SOLDIER", "SOLDADO");
        if (cq19_classes() && cq_spawn_class!=2)
            role=cq_spawn_class==1?tt_mode_text("ARCHER","ARQUERO"):cq_spawn_class==3?tt_mode_text("PIKE","PICAS"):tt_mode_text("SWORD","ESPADA");
        if (!detail) detail = xbox_ContiguousAlloc(0xDCu, 16u);
        if (detail) {
            snprintf(t, sizeof t, tt_mode_text("%d TEAM TICKETS | HERO %d/5 MERIT", "%d VIDAS DEL EQUIPO | HEROE %d/5 MERITO"),
                cq29_tickets[cq_player_villain()], cq_merit);
            cq_hud_text(detail, tmpl, 80, cq19u_on()?262:265, 480, 32, 0xFFFFFFFFu, t);
        }
        { static uint32_t cls_el; const char *cl = cqb_class_line();   /* (CQCLASS) what the class does */
          if (cl && !cls_el) cls_el = xbox_ContiguousAlloc(0xDCu, 16u);
          if (cl && cls_el) cq_hud_text(cls_el, tmpl, 60, cq19u_on()?228:233, 520, 32, cq19_classes() && !cq19_body(cq_spawn_class,NULL)?0xFF909090u:0xFF80FFFFu, cl); }
        if (cq19_menu) snprintf(t,sizeof t,"^v %s | <> %s | X OK",role,w);
        else
        snprintf(t, sizeof t, "^v %s | <> %s | X (%us)", role, w, left);
    } else if (left) snprintf(t, sizeof t, tt_mode_text("RESPAWN AT %s (%u)  D-PAD", "REAPARECER EN %s (%u)  CRUCETA"), w, left);
    else snprintf(t, sizeof t, tt_mode_text("RESPAWN AT %s  D-PAD", "REAPARECER EN %s  CRUCETA"), w);
    cq_hud_text(el, tmpl, cq19u_on() && getenv("TT_VS_CQDEBUG")?76:120, 300, 400, 32, 0xFF40C0FFu, t);   /* (gold, ABGR) */
}
/* (CQ9Z) where a blow on player 1 came from: a red mark at the side of the screen, the foe out of sight */
static int cq9z_on(void) { return cq43_solo() && !getenv("TT_VS_OLDCQ9Z"); }
static int cq9z_edge(float ox, float oy, float px, float py, float rx, float ry, float *hx, float *hy, float *ahead)
{   /* the bearing of (px, py) from (ox, oy) as the camera faces, on an ellipse rx by ry round the screen's middle */
    uint32_t cm = MEM32(0x43B164u); float fx, fy, n, dx, dy, x, z;
    if (cm < 0x10000u || cm >= 0x88000000u) return 0;
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54);
    n = sqrtf(fx * fx + fy * fy); if (!(n > 1e-4f)) return 0;
    fx /= n; fy /= n;
    dx = px - ox; dy = py - oy;
    x = dx * fy - dy * fx; z = dx * fx + dy * fy;   /* (right as coop_project has it: forward x up) */
    if (getenv("TT_COOP_TAGFLIP")) x = -x;
    n = sqrtf(x * x + z * z); if (!(n > 1e-3f)) return 0;
    *hx = 320.0f + rx * x / n; *hy = 250.0f - ry * z / n;
    if (*hy > 280.0f && !getenv("TT_VS_OLDFIN8")) { if (*hx < 240.0f) *hx = 240.0f; if (*hx > 400.0f) *hx = 400.0f; }   /* (FIN8) low: between the corner gauges */
    if (ahead) *ahead = z / n;
    return 1;
}
static int cq9z_damage(uint32_t victim, uint32_t source, int damage)
{
    uint32_t attacker = source;
    if (damage <= 0 || victim != coop_first_char || !cq9z_on() || cq29_winner || vs_state != 0) return damage;
    if (source != coop_first_char && !cq_party_actor(source) && !cq_soldier(source, 0) && !cq_soldier(source, 1) && coop_va_ok(source, 0x120u))
        attacker = MEM32(source + 0x11Cu);
    if (!coop_va_ok(attacker, 0x500u) || attacker == victim || cq_party_actor(attacker)) return damage;
    cq9z_e = attacker; cq9z_p[0] = MEMF(attacker + 0xF0); cq9z_p[1] = MEMF(attacker + 0xF4); cq9z_p[2] = MEMF(attacker + 0xF8);
    cq9z_t = coop_now() | 1u;
    cq10j_hurt = cq9z_t;   /* (CQ10J) */
    return damage;
}
static void cq9z_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern int tt_split_on_now(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, age, a = cq9z_e; float px, py, pz, fx, fy, hx, hy, fw = 0.0f; const char *t;
    if (!cq9z_on() || !cq9z_t || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    age = now - cq9z_t;
    if (age >= 1300u) { cq9z_t = 0; return; }
    if (age >= 900u && ((now / 100u) & 1u)) return;   /* (going) */
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0]) return;
    px = cq9z_p[0]; py = cq9z_p[1]; pz = cq9z_p[2];
    if (a && coop_va_ok(a, 0x500u) && cq_alive(a)) { px = MEMF(a + 0xF0); py = MEMF(a + 0xF4); pz = MEMF(a + 0xF8); }
    if (coop_project(px, py, pz + 1.5f, &fx, &fy) && fx >= 40.0f && fx <= 600.0f && fy >= 30.0f && fy <= 450.0f) return;   /* (in sight) */
    if (!cq9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), px, py, 190.0f, 140.0f, &hx, &hy, &fw)) return;
    t = fw < -0.6f ? tt_mode_text("! BEHIND !", "! DETRAS !") : hx > 330.0f ? "! >>" : hx < 310.0f ? "<< !" : "!";
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    cq_hud_wtext(el, tmpl, (int)hx - 70, (int)hy - 12, 140, 24, 0xFF3030FFu, t);   /* (red) */
}
/* (CQ10D) capture the flag: snatch the foe's pennant by his point and carry it into one of yours */
#define CQ10D_LIE 45000u
#define CQ10D_CARRY 60000u
#define CQ10D_DROP 20000u
enum { CQ10D_NONE, CQ10D_STANDS, CQ10D_CARRIED, CQ10D_DROPPED };
/* (CQ10G) the event director: one big event at a time, 25 s between starts */
static uint32_t cqdir_last, cqdir_epoch;
static int cqdir_wait(uint32_t now, int self)   /* 1: hold this start back; self 1 pennant, 2 messenger, 0 other, -1 objective (no spacing) */
{
    if (getenv("TT_VS_OLDCQ10G")) return 0;
    if (cqdir_epoch != cq44_start) { cqdir_epoch = cq44_start; cqdir_last = 0; }
    if (self != 1 && cq10d_epoch == cq44_start && cq10d_state != CQ10D_NONE) return 1;
    if (self != 2 && cq10e_epoch == cq44_start && cq10e_to >= 0) return 1;
    if (self >= 0 && cqdir_last && now - cqdir_last < 25000u) return 1;
    return 0;
}
static void cqdir_mark(uint32_t now) { cqdir_epoch = cq44_start; cqdir_last = now | 1u; }
static int cq10d_on(void) { return cq43_solo() && cq44_simple() && cq45_npoints() >= 2 && !getenv("TT_VS_OLDCQ10D"); }
static int cq10d_own(void) { return cq_player_villain() ? -1 : 1; }
static int cq10d_damage(uint32_t victim, uint32_t source, int damage)
{
    int64_t r;
    (void)source;
    if (damage <= 0 || victim != coop_first_char || !cq10d_on() || cq10d_epoch != cq44_start || cq10d_state != CQ10D_CARRIED || cq29_winner || vs_state != 0) return damage;
    r = (int64_t)damage * 120 / 100; if (r <= damage) r = damage + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static int cq10d_goal(float x, float y, float *d2out)   /* his nearest own point, or -1 */
{
    int j, best = -1, own = cq10d_own(); float bd = 1e30f;
    for (j = 0; j < cq45_npoints(); ++j) {
        float dx, dy, d2;
        if (cq29_points[j].owner != own) continue;
        dx = cq29_points[j].p[0] - x; dy = cq29_points[j].p[1] - y; d2 = dx * dx + dy * dy;
        if (d2 < bd) { bd = d2; best = j; }
    }
    if (d2out) *d2out = bd;
    return best;
}
static void cq10d_end(uint32_t now, int state_lost, const char *why)
{
    cq10d_state = CQ10D_NONE; cq10d_t = 0; cq10d_next = now + 100000u;
    if (state_lost) ++cq10d_lost;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10D] over t %u why %s caps %d lost %d (h %d v %d)\n", now - cq44_start, why, cq10d_caps, cq10d_lost, cq29_tickets[0], cq29_tickets[1]);
}
static int cq10d_place(uint32_t now)
{
    uint32_t p1 = coop_first_char; int j, k, best = -1, foe = -cq10d_own(); float bd = -1.0f, x0, y0;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return 0;
    x0 = MEMF(p1 + 0xF0); y0 = MEMF(p1 + 0xF4);
    for (j = 0; j < cq45_npoints(); ++j) {
        float dx, dy, d2;
        if (cq29_points[j].owner != foe) continue;
        dx = cq29_points[j].p[0] - x0; dy = cq29_points[j].p[1] - y0; d2 = dx * dx + dy * dy;
        if (d2 > bd) { bd = d2; best = j; }
    }
    if (best < 0 || cq10d_goal(x0, y0, NULL) < 0) return 0;   /* (he needs one of his and one of theirs) */
    memcpy(cq10d_p, cq29_points[best].p, sizeof cq10d_p);
    for (k = 0; k < 8; k++) {
        float a = 0.785f * (float)k + (float)(now % 628u) * 0.01f, r = 3.0f + (float)(k & 3), p[3];
        p[0] = cq29_points[best].p[0] + r * cosf(a); p[1] = cq29_points[best].p[1] + r * sinf(a); p[2] = cq29_points[best].p[2];
        if (!sv26_ground26(p, 2.0f, 4.0f) || fabsf(p[2] - cq29_points[best].p[2]) >= 4.0f) continue;
        memcpy(cq10d_p, p, sizeof p);
        break;
    }
    cq10d_home = best; cq10d_state = CQ10D_STANDS; cq10d_t = now | 1u; ++cq10d_n;
    {   char t[72];
        snprintf(t, sizeof t, tt_mode_text("THE FOE'S PENNANT AT %c: SNATCH IT!", "PENDON ENEMIGO EN %c: ROBALO!"), 'A' + best);
        vs_notice_post(t, 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10D] pennant t %u n %d by point %d at %.1f %.1f %.1f\n", now - cq44_start, cq10d_n, best, cq10d_p[0], cq10d_p[1], cq10d_p[2]);
    return 1;
}
static void cq10d_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int i, foe, alive, pv = cq_player_villain() ? 1 : 0; float dx, dy, dz, px = 0.0f, py = 0.0f, pz = 0.0f; char t[72];
    if (!cq10d_on()) return;
    if (cq10d_epoch != cq44_start) {
        cq10d_epoch = cq44_start; cq10d_state = CQ10D_NONE; cq10d_t = 0; cq10d_next = cq44_start + 100000u; cq10d_tick = 0;
        cq10d_home = -1; cq10d_n = cq10d_caps = cq10d_lost = 0;
    }
    if (cq29_winner || vs_state != 0) { cq10d_state = CQ10D_NONE; return; }
    alive = !cq9p_down() && p1 >= 0x10000u && coop_va_ok(p1, 0x500u) && !coop_down[0] && !vs_fell[0] && cq_alive(p1);
    if (alive) { px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8); }
    if (cq10d_state == CQ10D_NONE) {
        if ((int32_t)(now - cq10d_next) < 0) return;
        if (cq_match_ms() > now - cq44_start && cq_match_ms() - (now - cq44_start) < 75000u) { cq10d_next = now + 600000u; return; }   /* (not with the clock nearly out) */
        if (cqdir_wait(now, 1)) { cq10d_next = now + 10000u; return; }   /* (CQ10G) */
        if (!cq10d_place(now)) cq10d_next = now + 20000u;
        else cqdir_mark(now);
        return;
    }
    if (cq10d_state == CQ10D_CARRIED) {
        float gd2; int g;
        if (!alive) {   /* (down with it: it falls where he fell) */
            if (p1 >= 0x10000u && coop_va_ok(p1, 0x500u)) { cq10d_p[0] = MEMF(p1 + 0xF0); cq10d_p[1] = MEMF(p1 + 0xF4); cq10d_p[2] = MEMF(p1 + 0xF8); }
            cq10d_state = CQ10D_DROPPED; cq10d_t = now | 1u;
            vs_notice_post(tt_mode_text("YOU DROPPED THE PENNANT", "SE TE CAYO EL PENDON"), 1600u, 0, 0xFF40A0FFu, 1);   /* (orange) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10D] dropped t %u at %.1f %.1f %.1f\n", now - cq44_start, cq10d_p[0], cq10d_p[1], cq10d_p[2]);
            return;
        }
        cq10d_p[0] = px; cq10d_p[1] = py; cq10d_p[2] = pz;
        if (now - cq10d_t >= CQ10D_CARRY) {
            vs_notice_post(tt_mode_text("THE PENNANT IS LOST", "EL PENDON SE PIERDE"), 1400u, 0, 0xFF909090u, 1);
            cq10d_end(now, 1, "carry time");
            return;
        }
        g = cq10d_goal(px, py, &gd2);
        if (g >= 0 && gd2 <= cq29_radius * cq29_radius && fabsf(pz - cq29_points[g].p[2]) < 6.0f) {
            int add = cq9_add(pv, 6), cut = 0, f = pv ? 0 : 1;
            while (cut < 6 && cq29_tickets[f] > 1) { --cq29_tickets[f]; ++cut; }
            cq_earn_merit(1); cq_earn_merit(1); ++cq10d_caps;
            snprintf(t, sizeof t, tt_mode_text("PENNANT TAKEN! +%d / FOE -%d", "PENDON CAPTURADO! +%d / ENEMIGO -%d"), add > 0 ? add : 0, cut);
            vs_notice_post(t, 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10D] captured t %u at point %d +%d -%d\n", now - cq44_start, g, add, cut);
            cq10d_end(now, 0, "captured");
            return;
        }
        if (now - cq10d_tick >= 2000u) {   /* (the foes near run at the bearer) */
            int sent = 0;
            cq10d_tick = now; foe = cq9k_foe();
            for (i = 0; i < coop_nchars && sent < 4; i++) {
                uint32_t a = coop_chars[i];
                if (!cq_soldier(a, foe) || !cq_alive(a)) continue;
                dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py;
                if (dx * dx + dy * dy > 40.0f * 40.0f || dx * dx + dy * dy < 4.0f * 4.0f) continue;
                if (cq33_move(a, cq10d_p)) ++sent;
            }
        }
        return;
    }
    /* (it stands by their point, or lies where he fell) */
    if (now - cq10d_t >= (cq10d_state == CQ10D_DROPPED ? CQ10D_DROP : CQ10D_LIE)) {
        vs_notice_post(tt_mode_text("THE PENNANT GOES HOME", "EL PENDON VUELVE A SU CAMPO"), 1400u, 0, 0xFF909090u, 1);
        cq10d_end(now, 1, "time");
        return;
    }
    if (alive) {
        dx = px - cq10d_p[0]; dy = py - cq10d_p[1]; dz = pz - cq10d_p[2];
        if (dx * dx + dy * dy <= 6.25f && dz * dz <= 9.0f) {
            float gd2; int g = cq10d_goal(px, py, &gd2);
            cq10d_state = CQ10D_CARRIED; cq10d_t = now | 1u; cq10d_tick = now;
            if (g >= 0) snprintf(t, sizeof t, tt_mode_text("YOU HAVE THE PENNANT: TO %c IN 60 S!", "TIENES EL PENDON: A %c EN 60 S!"), 'A' + g);
            else snprintf(t, sizeof t, "%s", tt_mode_text("YOU HAVE THE PENNANT: TAKE A POINT!", "TIENES EL PENDON: TOMA UN PUNTO!"));
            vs_notice_post(t, 2000u, 1, 0xFF40FF80u, 1);   /* (green) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10D] snatched t %u goal %d\n", now - cq44_start, g);
            return;
        }
    }
    if (cq10d_state == CQ10D_DROPPED) {   /* (a foe on it sends it home) */
        foe = cq9k_foe();
        for (i = 0; i < coop_nchars; i++) {
            uint32_t a = coop_chars[i];
            if (!cq_soldier(a, foe) || !cq_alive(a)) continue;
            dx = MEMF(a + 0xF0) - cq10d_p[0]; dy = MEMF(a + 0xF4) - cq10d_p[1]; dz = MEMF(a + 0xF8) - cq10d_p[2];
            if (dx * dx + dy * dy > 6.25f || dz * dz > 9.0f) continue;
            vs_notice_post(tt_mode_text("THE FOE TOOK HIS PENNANT BACK", "EL ENEMIGO RECUPERO SU PENDON"), 1400u, 0, 0xFF909090u, 1);
            cq10d_end(now, 1, "returned");
            return;
        }
    }
}
static void cq10d_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el, el2;
    uint32_t now = coop_now(), p1 = coop_first_char, life, left; float pm[5], kk, x, y, dx, dy, at[3]; char t[32]; int g = -1; uint32_t col;
    if (!cq10d_on() || cq10d_epoch != cq44_start || cq10d_state == CQ10D_NONE || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    life = cq10d_state == CQ10D_CARRIED ? CQ10D_CARRY : cq10d_state == CQ10D_DROPPED ? CQ10D_DROP : CQ10D_LIE;
    if (now - cq10d_t >= life) return;
    left = life - (now - cq10d_t);
    if (!el2) el2 = xbox_ContiguousAlloc(0xDCu, 16u);
    if (el2) {
        snprintf(t, sizeof t, tt_mode_text("PENNANT %u", "PENDON %u"), left / 1000u + 1u);
        cqhl_fixing = 1;   /* (CQHL) a fixed banner */
        if (cq19u_on()) cq19u_hint(2,0xFF40FF80u,t);
        else cq_hud_wtext(el2, tmpl, 262, 204, 116, 24, cq10d_state == CQ10D_CARRIED ? 0xFF40FF80u : 0xFF40C0FFu, t);
        cqhl_fixing = 0;
    }
    if (cq10d_state == CQ10D_CARRIED) {
        g = cq10d_goal(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), NULL);
        if (g < 0) return;
        memcpy(at, cq29_points[g].p, sizeof at); col = 0xFF40FF80u;   /* (green: where to) */
    } else {
        if (left < 5000u && ((now / 200u) & 1u)) return;
        memcpy(at, cq10d_p, sizeof at); col = 0xFF40C0FFu;   /* (gold) */
    }
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = at[0] - MEMF(p1 + 0xF0); dy = at[1] - MEMF(p1 + 0xF4);
    if (g >= 0) snprintf(t, sizeof t, tt_mode_text("DELIVER %c %d", "ENTREGA %c %d"), 'A' + g, (int)sqrtf(dx * dx + dy * dy));
    else snprintf(t, sizeof t, tt_mode_text("PENNANT %d", "PENDON %d"), (int)sqrtf(dx * dx + dy * dy));
    if (coop_project(at[0], at[1], at[2] + 2.0f, &x, &y) && x >= 30.0f && x <= 610.0f && y >= 20.0f && y <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
    } else if (!cq9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), at[0], at[1], 245.0f, 180.0f, &x, &y, NULL)) return;   /* (out of sight: at the edge, its way) */
    cq9q_avoid(x, &y, 80.0f);   /* (U203H) */
    cq_hud_wtext(el, tmpl, (int)x - 80, (int)y - 12, 160, 24, col, t);
}
/* (CQ10F) the catapults: three stones at a time, told 3 s ahead -- the foe's at player 1, ours at the foes' knot */
#define CQ10F_R 7.0f
#define CQ10F_WARN 3000u
static int cq10f_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10F"); }
static uint32_t cq10f_hash(uint32_t now)
{
    uint32_t x = now * 2654435761u ^ (uint32_t)cq10f_n * 40503u ^ (uint32_t)cq10f_k * 977u;
    x ^= x >> 13; x *= 0x5BD1E995u; x ^= x >> 15;
    return x;
}
static int cq10f_aim(uint32_t now)   /* the next stone's place; 0: none to aim at */
{
    uint32_t p1 = coop_first_char; float px, py, pz; int i, j, foe = cq9k_foe(), best = -1, bn = 0;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return 0;
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8);
    if (!cq10f_ours) {   /* (theirs: where he stands now, give or take) */
        uint32_t h;
        if (cq9p_down() || !cq_alive(p1)) return 0;
        h = cq10f_hash(now);
        cq10f_p[0] = px + ((float)(h % 1000u) / 500.0f - 1.0f) * 2.5f;
        cq10f_p[1] = py + ((float)((h >> 10) % 1000u) / 500.0f - 1.0f) * 2.5f;
        cq10f_p[2] = pz;
    } else {   /* (ours: the foe with most foes within the stone's reach, 10-45 u off) */
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t a = coop_chars[i]; float dx, dy, d2; int n = 0;
            if (!cq_soldier(a, foe) || coop_is_lurtz(a) || coop_boss_kind(a)) continue;
            dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py; d2 = dx * dx + dy * dy;
            if (d2 < 10.0f * 10.0f || d2 > 45.0f * 45.0f || fabsf(MEMF(a + 0xF8) - pz) > 12.0f) continue;
            for (j = 0; j < coop_nchars; ++j) {
                uint32_t b = coop_chars[j]; float ex, ey;
                if (!cq_soldier(b, foe)) continue;
                ex = MEMF(b + 0xF0) - MEMF(a + 0xF0); ey = MEMF(b + 0xF4) - MEMF(a + 0xF4);
                if (ex * ex + ey * ey <= CQ10F_R * CQ10F_R) ++n;
            }
            if (n > bn) { bn = n; best = i; }
        }
        if (best < 0) return 0;
        cq10f_p[0] = MEMF(coop_chars[best] + 0xF0); cq10f_p[1] = MEMF(coop_chars[best] + 0xF4); cq10f_p[2] = MEMF(coop_chars[best] + 0xF8);
    }
    cq10f_t = (now + CQ10F_WARN) | 1u;
    return 1;
}
static void cq10f_land(uint32_t now)
{
    int i, foe = cq9k_foe(), hf = 0, ho = 0, me = 0; char t[64];
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz; int32_t mx, hp, d; int hero;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u) || !cq_alive(e) || coop_is_lurtz(e) || coop_boss_kind(e)) continue;
        hero = e == coop_first_char || cq_party_actor(e);
        if (!hero && !cq_soldier(e, 0) && !cq_soldier(e, 1)) continue;
        if (cq10f_ours && !getenv("TT_VS_OLDCQ10H") && (hero || !cq_soldier(e, foe))) continue;   /* (CQ10H) ours spare our own */
        dx = MEMF(e + 0xF0) - cq10f_p[0]; dy = MEMF(e + 0xF4) - cq10f_p[1]; dz = MEMF(e + 0xF8) - cq10f_p[2];
        if (dx * dx + dy * dy > CQ10F_R * CQ10F_R || dz * dz > 36.0f) continue;
        mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
        if (mx <= 0 || mx > 100000 || hp <= 1) continue;
        d = mx * (hero ? 25 : 50) / 100; if (d < 1) d = 1;
        if (hp - d < 1) d = hp - 1;
        MEM32(e + 0x2FCu) = (uint32_t)(hp - d);
        if (e == coop_first_char) me = 1;
        else if (!hero && cq_soldier(e, foe)) ++hf;
        else ++ho;
    }
    cq10f_hf += hf; cq10f_ho += ho + me;
    if (me) vs_notice_post(tt_mode_text("A STONE HIT YOU!", "TE HA DADO UNA PIEDRA!"), 1100u, 0, 0xFF3030FFu, 1);   /* (red) */
    else if (hf) {
        snprintf(t, sizeof t, tt_mode_text("THE STONE FALLS: %d FOES HURT", "CAE LA PIEDRA: %d ENEMIGOS HERIDOS"), hf);
        vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10F] stone %d %s t %u at %.0f %.0f %.0f foes %d ours %d p1 %d\n", cq10f_k + 1, cq10f_ours ? "ours" : "theirs", now - cq44_start, cq10f_p[0], cq10f_p[1], cq10f_p[2], hf, ho, me);
}
static void cq10f_frame(uint32_t now)
{
    if (!cq10f_on()) return;
    if (cq10f_epoch != cq44_start) {
        cq10f_epoch = cq44_start; cq10f_live = 0; cq10f_next = cq44_start + 140000u; cq10f_t = 0;
        cq10f_k = cq10f_n = cq10f_hf = cq10f_ho = 0;
    }
    if (cq29_winner || vs_state != 0) { cq10f_live = 0; return; }
    if (!cq10f_live) {
        if ((int32_t)(now - cq10f_next) < 0) return;
        if (cq_match_ms() > now - cq44_start && cq_match_ms() - (now - cq44_start) < 40000u) { cq10f_next = now + 600000u; return; }   /* (not with the clock nearly out) */
        if (cqdir_wait(now, 0)) { cq10f_next = now + 10000u; return; }   /* (CQ10G) */
        cq10f_k = 0; cq10f_ours = (int)((cq10f_hash(now) >> 7) & 1u);
        if (!cq10f_aim(now)) { cq10f_ours = !cq10f_ours; if (!cq10f_aim(now)) { cq10f_next = now + 15000u; return; } }
        cq10f_live = 1; ++cq10f_n; cqdir_mark(now);
        if (MEM32(0x1BB2A4u) < 9u && !getenv("TT_VS_OLDU203N")) {   /* (U203N) no catapults off Helm's Deep (Amon Hen): a volley */
            if (cq10f_ours) vs_notice_post(tt_mode_text("OUR VOLLEY: THREE AT THE FOE!", "NUESTRA ANDANADA: TRES AL ENEMIGO!"), 2400u, 1, 0xFF40C0FFu, 1);
            else vs_notice_post(tt_mode_text("ENEMY VOLLEY! KEEP MOVING!", "ANDANADA ENEMIGA! MUEVETE!"), 2400u, 1, 0xFF3030FFu, 1);
        } else
        if (cq10f_ours) vs_notice_post(tt_mode_text("OUR CATAPULTS: THREE STONES AT THE FOE!", "NUESTRAS CATAPULTAS: TRES PIEDRAS AL ENEMIGO!"), 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
        else vs_notice_post(tt_mode_text("THE FOE'S CATAPULTS! KEEP MOVING!", "CATAPULTAS ENEMIGAS! NO TE QUEDES QUIETO!"), 2400u, 1, 0xFF3030FFu, 1);   /* (red) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10F] barrage %d %s t %u\n", cq10f_n, cq10f_ours ? "ours" : "theirs", now - cq44_start);
        return;
    }
    if ((int32_t)(now - cq10f_t) < 0) return;   /* (the stone in the air) */
    cq10f_land(now);
    if (++cq10f_k >= 3 || !cq10f_aim(now)) {
        cq10f_live = 0; cq10f_next = now + 100000u;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10F] barrage %d over t %u stones %d foes hurt %d ours hurt %d\n", cq10f_n, now - cq44_start, cq10f_k, cq10f_hf, cq10f_ho);
    }
}
static void cq10f_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, left, col; float pm[5], kk, x, y, dx, dy; char t[32];
    if (!cq10f_on() || cq10f_epoch != cq44_start || !cq10f_live || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || (int32_t)(now - cq10f_t) >= 0) return;
    left = cq10f_t - now;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = cq10f_p[0] - MEMF(p1 + 0xF0); dy = cq10f_p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy <= CQ10F_R * CQ10F_R && !cq9p_down()) snprintf(t, sizeof t, tt_mode_text("GET CLEAR! %u", "APARTATE! %u"), left / 1000u + 1u);
    else snprintf(t, sizeof t, tt_mode_text("STONE %u", "PIEDRA %u"), left / 1000u + 1u);
    if (coop_project(cq10f_p[0], cq10f_p[1], cq10f_p[2] + 0.5f, &x, &y) && x >= 30.0f && x <= 610.0f && y >= 20.0f && y <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
    } else if (!cq9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), cq10f_p[0], cq10f_p[1], 245.0f, 180.0f, &x, &y, NULL)) return;   /* (out of sight: at the edge, its way) */
    cq9q_avoid(x, &y, 80.0f);   /* (U203H) */
    col = cq10f_ours ? 0xFF40C0FFu : (now / 150u) & 1u ? 0xFF3030FFu : 0xFF40A0FFu;   /* (gold; theirs: red and orange, quick) */
    cq_hud_wtext(el, tmpl, (int)x - 70, (int)y - 12, 140, 24, col, t);
}
/* (CQ10E) the messenger: an allied soldier runs for a point not his -- see him there */
#define CQ10E_LIFE 90000u
static int cq10e_on(void) { return cq43_solo() && cq44_simple() && cq45_npoints() >= 2 && !getenv("TT_VS_OLDCQ10E"); }
static int cq10e_is(uint32_t e, uint32_t now)
{
    (void)now;
    return e && e == cq10e_e && cq10e_to >= 0 && cq10e_epoch == cq44_start && cq10e_on();
}
static int cq10e_damage(uint32_t victim, uint32_t source, int damage)
{
    int r;
    (void)source;
    if (damage <= 1 || !cq10e_is(victim, 0u) || cq29_winner || vs_state != 0) return damage;
    r = damage * 70 / 100; if (r < 1) r = 1;
    return r;
}
static void cq10e_end(uint32_t now, const char *why)
{
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10E] over t %u why %s n %d done %d lost %d (h %d v %d)\n", now - cq44_start, why, cq10e_n, cq10e_done, cq10e_lost, cq29_tickets[0], cq29_tickets[1]);
    cq10e_e = 0; cq10e_to = -1; cq10e_t = 0; cq10e_next = now + 120000u;
    cq33_push = now - 4001u;   /* (back to the point orders at once) */
}
static int cq10e_start(uint32_t now)
{
    uint32_t p1 = coop_first_char, best = 0; int i, j, to = -1, own = cq_player_villain() ? -1 : 1, side = cq_player_villain() ? 0 : 1;
    float px, py, pz, bd = 30.0f * 30.0f, td = 1e30f, mx, my; char t[72];
    if (cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1)) return 0;
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t a = coop_chars[i]; float dx, dy, d2;
        if (!cq_soldier(a, side) || !coop_va_ok(a, 0x500u) || cq_party_actor(a) || cqd_hunting(a, now) || cq10b_follows(a, now)) continue;
        dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py; d2 = dx * dx + dy * dy;
        if (d2 < 3.0f * 3.0f || d2 > bd || fabsf(MEMF(a + 0xF8) - pz) > 12.0f) continue;
        bd = d2; best = a;
    }
    if (!best) return 0;
    mx = MEMF(best + 0xF0); my = MEMF(best + 0xF4);
    for (j = 0; j < cq45_npoints(); ++j) {
        float dx, dy, d2;
        if (cq29_points[j].owner == own) continue;
        dx = cq29_points[j].p[0] - mx; dy = cq29_points[j].p[1] - my; d2 = dx * dx + dy * dy;
        if (d2 < 20.0f * 20.0f || d2 > 160.0f * 160.0f) continue;
        if (d2 < td) { td = d2; to = j; }
    }
    if (to < 0) return 0;
    cq10e_e = best; cq10e_to = to; cq10e_t = now | 1u; cq10e_tick = now - 1500u; cq10e_ftick = now; ++cq10e_n;
    cq33_push = now - 4001u;   /* (out of the point orders at once) */
    snprintf(t, sizeof t, tt_mode_text("A MESSENGER RUNS FOR %c: ESCORT HIM!", "UN MENSAJERO CORRE A %c: ESCOLTALO!"), 'A' + to);
    vs_notice_post(t, 2400u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10E] messenger t %u n %d e %08X to %d at %.0f u\n", now - cq44_start, cq10e_n, best, to, sqrtf(td));
    return 1;
}
static void cq10e_frame(uint32_t now)
{
    uint32_t a; int i, g, foe, pv = cq_player_villain() ? 1 : 0; float dx, dy, dz, p[3]; char t[72];
    if (!cq10e_on()) return;
    if (cq10e_epoch != cq44_start) {
        cq10e_epoch = cq44_start; cq10e_e = 0; cq10e_to = -1; cq10e_t = 0; cq10e_next = cq44_start + 160000u; cq10e_tick = cq10e_ftick = 0;
        cq10e_n = cq10e_done = cq10e_lost = 0;
    }
    if (cq29_winner || vs_state != 0) { if (cq10e_to >= 0) cq10e_end(now, "over"); return; }
    if (cq10e_to < 0) {
        if ((int32_t)(now - cq10e_next) < 0) return;
        if (cq_match_ms() > now - cq44_start && cq_match_ms() - (now - cq44_start) < 75000u) { cq10e_next = now + 600000u; return; }   /* (not with the clock nearly out) */
        if (cqdir_wait(now, 2)) { cq10e_next = now + 10000u; return; }   /* (CQ10G) */
        if (!cq10e_start(now)) cq10e_next = now + 15000u;
        else cqdir_mark(now);
        return;
    }
    a = cq10e_e; g = cq10e_to;
    if (g >= cq45_npoints() || !coop_va_ok(a, 0x500u) || !cq_soldier(a, cq_player_villain() ? 0 : 1)) {
        ++cq10e_lost;
        vs_notice_post(tt_mode_text("THE MESSENGER HAS FALLEN", "EL MENSAJERO HA CAIDO"), 1800u, 0, 0xFF3030FFu, 1);   /* (red) */
        cq10e_end(now, "slain");
        return;
    }
    if (now - cq10e_t >= CQ10E_LIFE) {
        ++cq10e_lost;
        vs_notice_post(tt_mode_text("THE MESSAGE CAME TOO LATE", "EL MENSAJE LLEGO TARDE"), 1400u, 0, 0xFF909090u, 1);   /* (grey) */
        cq10e_end(now, "time");
        return;
    }
    p[0] = MEMF(a + 0xF0); p[1] = MEMF(a + 0xF4); p[2] = MEMF(a + 0xF8);
    dx = p[0] - cq29_points[g].p[0]; dy = p[1] - cq29_points[g].p[1]; dz = p[2] - cq29_points[g].p[2];
    if (dx * dx + dy * dy <= cq29_radius * cq29_radius && fabsf(dz) < 6.0f) {
        int add = cq9_add(pv, 5), cut = 0, f = pv ? 0 : 1;
        while (cut < 3 && cq29_tickets[f] > 1) { --cq29_tickets[f]; ++cut; }
        cq_earn_merit(1); cq_earn_merit(1); ++cq10e_done;
        snprintf(t, sizeof t, tt_mode_text("THE MESSAGE GOT THROUGH! +%d / FOE -%d", "EL MENSAJE HA LLEGADO! +%d / ENEMIGO -%d"), add > 0 ? add : 0, cut);
        vs_notice_post(t, 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
        cq10e_end(now, "arrived");
        return;
    }
    if (now - cq10e_tick >= 1500u) { cq10e_tick = now; cq33_move(a, cq29_points[g].p); }
    if (now - cq10e_ftick >= 3000u) {   /* (the foes near go for him) */
        int sent = 0;
        cq10e_ftick = now; foe = cq9k_foe();
        for (i = 0; i < coop_nchars && sent < 3; i++) {
            uint32_t b = coop_chars[i];
            if (!cq_soldier(b, foe) || !coop_va_ok(b, 0x500u)) continue;
            dx = MEMF(b + 0xF0) - p[0]; dy = MEMF(b + 0xF4) - p[1];
            if (dx * dx + dy * dy > 30.0f * 30.0f || dx * dx + dy * dy < 3.0f * 3.0f) continue;
            if (cq33_move(b, p)) ++sent;
        }
    }
}
static void cq10e_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el, el2;
    uint32_t now = coop_now(), p1 = coop_first_char, a = cq10e_e, left; float pm[5], kk, x, y, dx, dy; char t[32]; int g = cq10e_to;
    if (!cq10e_on() || cq10e_epoch != cq44_start || g < 0 || g >= cq45_npoints() || !a || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(a, 0x500u) || !cq_alive(a)) return;
    if (now - cq10e_t >= CQ10E_LIFE) return;
    left = CQ10E_LIFE - (now - cq10e_t);
    if (!el2) el2 = xbox_ContiguousAlloc(0xDCu, 16u);
    if (el2) {
        snprintf(t, sizeof t, tt_mode_text("MESSENGER %c %u", "MENSAJERO %c %u"), 'A' + g, left / 1000u + 1u);
        cqhl_fixing = 1;   /* (CQHL) a fixed banner */
        if (cq19u_on()) cq19u_hint(2,0xFF40FF80u,t);
        else
        if (getenv("TT_VS_OLDFIN6")) cq_hud_wtext(el2, tmpl, 252, 228, 136, 24, 0xFF40FF80u, t);
        else cq_hud_wtext(el2, tmpl, 236, 228, 168, 24, 0xFF40FF80u, t);   /* (FIN6) wide enough for MENSAJERO B 91 */   /* (green) */
        cqhl_fixing = 0;
    }
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = MEMF(a + 0xF0) - cq29_points[g].p[0]; dy = MEMF(a + 0xF4) - cq29_points[g].p[1];
    snprintf(t, sizeof t, tt_mode_text("MESSENGER %d", "MENSAJERO %d"), (int)sqrtf(dx * dx + dy * dy));
    if (coop_project(MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8) + 3.0f, &x, &y) && x >= 30.0f && x <= 610.0f && y >= 20.0f && y <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
    } else if (!cq9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), MEMF(a + 0xF0), MEMF(a + 0xF4), 245.0f, 180.0f, &x, &y, NULL)) return;   /* (out of sight: at the edge, his way) */
    cq9q_avoid(x, &y, 80.0f);   /* (U203H) */
    cq_hud_wtext(el, tmpl, (int)x - 80, (int)y - 12, 160, 24, (now / 400u) & 1u ? 0xFF40FF80u : 0xFF30C060u, t);   /* (green, a slow pulse) */
}
/* (CQ10B) "follow me": D-pad left, the allied soldiers near player 1 escort him for 25 s */
#define CQ10B_LIFE 25000u
static int cq10b_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10B"); }
static int cq10b_live(uint32_t now) { return cq10b_until && cq10b_epoch == cq44_start && (int32_t)(cq10b_until - now) > 0; }
static int cq10b_follows(uint32_t e, uint32_t now)
{
    int k;
    if (!e || !cq10b_on() || !cq10b_live(now)) return 0;
    for (k = 0; k < CQ10B_N; k++) if (cq10b_e[k] == e) return 1;
    return 0;
}
static int cq10b_damage(uint32_t victim, uint32_t source, int damage)
{
    uint32_t p1 = coop_first_char; float dx, dy; int r;
    (void)source;
    if (damage <= 1 || !cq10b_follows(victim, coop_now()) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return damage;
    dx = MEMF(victim + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(victim + 0xF4) - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 12.0f * 12.0f) return damage;
    r = damage * 85 / 100; if (r < 1) r = 1;
    return r;
}
static void cq10b_end(uint32_t now, const char *why)
{
    int k, kept = 0;
    for (k = 0; k < CQ10B_N; k++) if (cq10b_e[k] && coop_va_ok(cq10b_e[k], 0x500u) && cq_alive(cq10b_e[k])) ++kept;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10B] escort over t %u why %s kept %d\n", now - cq44_start, why, kept);
    cq10b_until = 0; memset(cq10b_e, 0, sizeof cq10b_e);
    cq33_push = now - 4001u;   /* (back to the points at once) */
}
static void cq10b_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu, hint;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; char t[64];
    uint32_t best[CQ10B_N]; float bd[CQ10B_N], px, py, pz; int i, k, nb = 0, side;
    if (!cq10b_on()) return;
    if (cq10b_epoch != cq44_start) { cq10b_epoch = cq44_start; cq10b_until = cq10b_next = 0; cq10b_n = 0; memset(cq10b_e, 0, sizeof cq10b_e); hint = 0; }
    if (cq29_winner || vs_state != 0) { if (cq10b_until) cq10b_end(now, "over"); prev = 0xFFFFFFFFu; return; }
    if (!hint && now - cq44_start >= 75000u) {
        hint = 1;
        vs_notice_post(tt_mode_text("D-PAD LEFT: YOUR SOLDIERS NEAR FOLLOW YOU", "CRUCETA IZQUIERDA: TUS SOLDADOS TE SIGUEN"), 2600u, 0, 0xFF40FF80u, 1);
    }
    if (cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1)) {
        if (cq10b_until) cq10b_end(now, "down");
        prev = 0xFFFFFFFFu; return;
    }
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8);
    if (cq10b_until && !cq10b_live(now)) {
        cq10b_end(now, "time");
        vs_notice_post(tt_mode_text("THE ESCORT GOES BACK", "LA ESCOLTA VUELVE A SUS PUESTOS"), 1000u, 0, 0xFF909090u, 1);
    }
    if (cq10b_live(now) && now - cq10b_tick >= 1200u) {
        int left = 0;
        cq10b_tick = now;
        for (k = 0; k < CQ10B_N; k++) {
            uint32_t a = cq10b_e[k]; float dx, dy, p[3], ang;
            if (!a) continue;
            if (!coop_va_ok(a, 0x500u) || !cq_soldier(a, cq_player_villain() ? 0 : 1)) { cq10b_e[k] = 0; continue; }
            dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py;
            if (dx * dx + dy * dy > 70.0f * 70.0f) { cq10b_e[k] = 0; continue; }   /* (lost: back to the points) */
            ++left;
            if (dx * dx + dy * dy <= 6.0f * 6.0f) continue;   /* (by him: he fights as he will) */
            ang = 1.0472f * (float)k + 0.5f;
            p[0] = px + 3.5f * cosf(ang); p[1] = py + 3.5f * sinf(ang); p[2] = pz;
            if (!sv26_ground26(p, 2.0f, 4.0f) || fabsf(p[2] - pz) >= 4.0f) { p[0] = px; p[1] = py; p[2] = pz; }
            cq33_move(a, p);
        }
        if (!left) cq10b_end(now, "none");
    }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 4u;   /* (D-pad left) */
    press = held & ~prev; prev = held;
    if (!press) return;
    if (cq10b_live(now)) {
        cq10b_end(now, "dismissed");
        if (!cq10b_next || (int32_t)(cq10b_next - (now + 10000u)) > 0) cq10b_next = now + 10000u;
        vs_notice_post(tt_mode_text("BREAK RANKS!", "ROMPED FILAS!"), 1000u, 0, 0xFF909090u, 1);
        return;
    }
    if (cq10b_next && (int32_t)(cq10b_next - now) > 0) {
        snprintf(t, sizeof t, tt_mode_text("FOLLOW ME READY IN %u S", "SIGUEME LISTO EN %u S"), (cq10b_next - now + 999u) / 1000u);
        vs_notice_post(t, 1000u, 0, 0xFF909090u, 1);
        return;
    }
    side = cq_player_villain() ? 0 : 1;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t a = coop_chars[i]; float dx, dy, d2;
        if (!cq_soldier(a, side) || cq_party_actor(a) || cqd_hunting(a, now)) continue;
        dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py; d2 = dx * dx + dy * dy;
        if (d2 > 35.0f * 35.0f || fabsf(MEMF(a + 0xF8) - pz) > 12.0f) continue;
        if (nb < CQ10B_N) { best[nb] = a; bd[nb] = d2; ++nb; }
        else { int w = 0; for (k = 1; k < CQ10B_N; k++) if (bd[k] > bd[w]) w = k; if (d2 < bd[w]) { best[w] = a; bd[w] = d2; } }
    }
    if (!nb) {
        cq10b_next = now + 3000u;
        vs_notice_post(tt_mode_text("NO SOLDIERS NEAR", "NO HAY SOLDADOS CERCA"), 900u, 0, 0xFF909090u, 1);
        return;
    }
    memset(cq10b_e, 0, sizeof cq10b_e);
    for (k = 0; k < nb; k++) cq10b_e[k] = best[k];
    cq10b_until = (now + CQ10B_LIFE) | 1u; cq10b_next = now + 40000u; cq10b_tick = now - 1200u; ++cq10b_n;
    cq33_push = now - 4001u;   /* (out of their point orders at once) */
    snprintf(t, sizeof t, tt_mode_text("FOLLOW ME! %d AT YOUR SIDE", "SIGUEME! %d A TU LADO"), nb);
    vs_notice_post(t, 1400u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10B] follow t %u n %d soldiers %d\n", now - cq44_start, cq10b_n, nb);
}
static void cq10b_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el[CQ10B_N];
    uint32_t now = coop_now(); float pm[5], kk, x, y; int k;
    if (!cq10b_on() || !cq10b_live(now) || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if ((int32_t)(cq10b_until - now) < 3000 && ((now / 200u) & 1u)) return;   /* (wearing off) */
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (k = 0; k < CQ10B_N; k++) {
        uint32_t a = cq10b_e[k];
        if (!a || !coop_va_ok(a, 0x500u) || !cq_alive(a)) continue;
        if (!el[k]) el[k] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el[k]) continue;
        if (!coop_project(MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8) + 3.0f, &x, &y)) continue;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
        if (x < 40.0f || x > 600.0f || y < 60.0f || y > 440.0f) continue;
        cq_hud_wtext(el[k], tmpl, (int)x - 60, (int)y - 12, 120, 24, 0xFF40FF80u, tt_mode_text("ESCORT", "ESCOLTA"));   /* (green) */
    }
}
/* (CQ10A) spotting: D-pad right marks the foes ahead for 10 s -- they take more, and slain they pay */
#define CQ10A_LIFE 10000u
static int cq10a_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10A"); }
static void cq10a_sync(void)
{
    if (cq10a_epoch == cq44_start) return;
    cq10a_epoch = cq44_start; cq10a_until = cq10a_next = 0; cq10a_n = cq10a_slain_n = 0; memset(cq10a_e, 0, sizeof cq10a_e);
}
static int cq10a_marked(uint32_t e)
{
    int k;
    if (!e || !cq10a_until || cq10a_epoch != cq44_start || (int32_t)(cq10a_until - coop_now()) <= 0) return -1;
    for (k = 0; k < CQ10A_N; k++) if (cq10a_e[k] == e) return k;
    return -1;
}
static int cq10a_damage(uint32_t victim, uint32_t source, int damage)
{
    int64_t r;
    (void)source;
    if (damage <= 0 || !cq10a_on() || victim == coop_first_char || cq10a_marked(victim) < 0) return damage;
    r = (int64_t)damage * 115 / 100; if (r <= damage) r = damage + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static void cq10a_slain(uint32_t e)
{
    int k = cq10a_marked(e), add = 0, pv = cq_player_villain() ? 1 : 0; char t[64];
    if (k < 0 || !cq10a_on() || cq29_winner || vs_state != 0) return;
    cq10a_e[k] = 0; ++cq10a_slain_n;
    cq_earn_merit(1);
    if (cq10a_slain_n % 2 == 0) add = cq9_add(pv, 1);
    if (add > 0) snprintf(t, sizeof t, tt_mode_text("MARKED FOE DOWN: +%d TICKET", "MARCADO ABATIDO: +%d REFUERZO"), add);
    else snprintf(t, sizeof t, "%s", tt_mode_text("MARKED FOE DOWN", "MARCADO ABATIDO"));
    if (add > 0 || !cq13n_quiet()) vs_notice_post(t, 900u, 0, 0xFF40A0FFu, 1);   /* (orange; CQ13N: only with a ticket) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10A] marked slain t %u e %08X n %d +%d (h %d v %d)\n", coop_now() - cq44_start, e, cq10a_slain_n, add, cq29_tickets[0], cq29_tickets[1]);
}
static void cq10a_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu, hint;
    uint32_t port, held, press, p1 = coop_first_char, cm = MEM32(0x43B164u); XBOX_INPUT_STATE st; char t[64];
    uint32_t best[CQ10A_N]; float bd[CQ10A_N], fx, fy, n; int i, k, nb = 0, foe;
    if (!cq10a_on()) return;
    cq10a_sync();
    if (cq29_winner || vs_state != 0) { cq10a_until = 0; prev = 0xFFFFFFFFu; return; }
    if (cq10a_epoch == cq44_start && now - cq44_start < 2000u) hint = 0;
    if (cq10a_until && (int32_t)(cq10a_until - now) <= 0) cq10a_until = 0;
    for (k = 0; cq10a_until && k < CQ10A_N; k++) {   /* (slain by another: an assist, toward the ticket) */
        uint32_t a = cq10a_e[k];
        if (!a) continue;
        if (!coop_va_ok(a, 0x500u)) { cq10a_e[k] = 0; continue; }
        if (cq_alive(a)) continue;
        cq10a_e[k] = 0; ++cq10a_slain_n;
        i = cq10a_slain_n % 2 == 0 ? cq9_add(cq_player_villain() ? 1 : 0, 1) : 0;
        if (i > 0) snprintf(t, sizeof t, tt_mode_text("MARK ASSIST: +%d TICKET", "ASISTENCIA DE MARCA: +%d REFUERZO"), i);
        else snprintf(t, sizeof t, "%s", tt_mode_text("MARK ASSIST", "ASISTENCIA DE MARCA"));
        if (i > 0 || !cq13n_quiet()) vs_notice_post(t, 800u, 0, 0xFF40A0FFu, 1);   /* (orange; CQ13N: only with a ticket) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10A] marked slain by another t %u e %08X n %d +%d\n", now - cq44_start, a, cq10a_slain_n, i);
    }
    if (!hint && now - cq44_start >= (cq13n_quiet() ? 85000u : 55000u)) {   /* (CQ13N: not with CQ9U's hint at 55 s) */
        hint = 1;
        vs_notice_post(tt_mode_text("D-PAD RIGHT: MARK THE FOES AHEAD", "CRUCETA DERECHA: MARCA A LOS ENEMIGOS DELANTE"), 2600u, 0, 0xFF40C0FFu, 1);
    }
    if (cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1)) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 8u;   /* (D-pad right) */
    press = held & ~prev; prev = held;
    if (!press) return;
    if (cq10a_next && (int32_t)(cq10a_next - now) > 0) {
        snprintf(t, sizeof t, tt_mode_text("MARK READY IN %u S", "MARCAR LISTO EN %u S"), (cq10a_next - now + 999u) / 1000u);
        vs_notice_post(t, 1000u, 0, 0xFF909090u, 1);
        return;
    }
    if (cm < 0x10000u || cm >= 0x88000000u) return;
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54);
    n = sqrtf(fx * fx + fy * fy); if (!(n > 1e-4f)) return;
    fx /= n; fy /= n;
    foe = cq9k_foe();
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t a = coop_chars[i]; float dx, dy, d2, d;
        if (!cq_soldier(a, foe) || !cq_alive(a)) continue;
        dx = MEMF(a + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(a + 0xF4) - MEMF(p1 + 0xF4); d2 = dx * dx + dy * dy;
        if (d2 > 45.0f * 45.0f || fabsf(MEMF(a + 0xF8) - MEMF(p1 + 0xF8)) > 15.0f) continue;
        d = sqrtf(d2);
        if (d > 3.0f && (dx * fx + dy * fy) < 0.6f * d) continue;   /* (ahead: within about 53 degrees) */
        if (nb < CQ10A_N) { best[nb] = a; bd[nb] = d2; ++nb; }
        else { int w = 0; for (k = 1; k < CQ10A_N; k++) if (bd[k] > bd[w]) w = k; if (d2 < bd[w]) { best[w] = a; bd[w] = d2; } }
    }
    if (!nb) {
        cq10a_next = now + 3000u;
        vs_notice_post(tt_mode_text("NO FOES AHEAD", "NO HAY ENEMIGOS DELANTE"), 900u, 0, 0xFF909090u, 1);
        return;
    }
    memset(cq10a_e, 0, sizeof cq10a_e);
    for (k = 0; k < nb; k++) cq10a_e[k] = best[k];
    cq10a_until = now + CQ10A_LIFE; cq10a_next = now + 15000u; ++cq10a_n;
    snprintf(t, sizeof t, tt_mode_text("%d FOES MARKED", "%d ENEMIGOS MARCADOS"), nb);
    vs_notice_post(t, 1200u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10A] mark t %u n %d foes %d\n", now - cq44_start, cq10a_n, nb);
}
static void cq10a_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el[CQ10A_N];
    uint32_t now = coop_now(); float pm[5], kk, x, y; int k;
    if (!cq10a_on() || !cq10a_until || cq10a_epoch != cq44_start || (int32_t)(cq10a_until - now) <= 0 || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if ((int32_t)(cq10a_until - now) < 2000 && ((now / 200u) & 1u)) return;   /* (wearing off) */
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (k = 0; k < CQ10A_N; k++) {
        uint32_t a = cq10a_e[k];
        if (!a || !coop_va_ok(a, 0x500u) || !cq_alive(a)) continue;
        if (!el[k]) el[k] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el[k]) continue;
        if (!coop_project(MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8) + 3.0f, &x, &y)) continue;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
        if (x < 40.0f || x > 600.0f || y < 60.0f || y > 440.0f) continue;
        cq_hud_wtext(el[k], tmpl, (int)x - 60, (int)y - 12, 120, 24, 0xFF3030FFu, tt_mode_text("MARKED", "MARCADO"));   /* (red) */
    }
}
/* (CQ9Y) Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it */
#define CQ9Y_LIFE 12000u
static int cq9y_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ9Y"); }
static void cq9y_sync(void)
{
    if (cq9y_epoch == cq44_start) return;
    cq9y_epoch = cq44_start; cq9y_got = cq9y_denied = 0; memset(cq9y_t, 0, sizeof cq9y_t);
}
static void cq9y_drop(uint32_t e)
{
    uint32_t now = coop_now(); int k, slot = -1; uint32_t oldest = 0;
    if (!cq9y_on() || cq29_winner || vs_state != 0 || !coop_va_ok(e, 0x500u)) return;
    cq9y_sync();
    for (k = 0; k < CQ9Y_N; k++) {
        if (!cq9y_t[k] || droplife_over(now, cq9y_t[k], CQ9Y_LIFE)) { slot = k; break; }   /* (DROPLIFE) */
        if (slot < 0 || now - cq9y_t[k] > oldest) { oldest = now - cq9y_t[k]; slot = k; }
    }
    if (slot < 0) return;
    cq9y_p[slot][0] = MEMF(e + 0xF0); cq9y_p[slot][1] = MEMF(e + 0xF4); cq9y_p[slot][2] = MEMF(e + 0xF8);
    cq9y_t[slot] = now | 1u;
}
static void cq9y_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int k, i, add, pv = cq_player_villain() ? 1 : 0, foe = cq9k_foe(); char t[64];
    if (!cq9y_on()) return;
    cq9y_sync();
    if (cq29_winner || vs_state != 0) { memset(cq9y_t, 0, sizeof cq9y_t); return; }
    for (k = 0; k < CQ9Y_N; k++) {
        float dx, dy, dz;
        if (!cq9y_t[k]) continue;
        if (droplife_over(now, cq9y_t[k], CQ9Y_LIFE)) { cq9y_t[k] = 0; continue; }
        if (p1 >= 0x10000u && coop_va_ok(p1, 0x500u) && !coop_down[0] && !vs_fell[0] && cq_alive(p1)) {
            dx = MEMF(p1 + 0xF0) - cq9y_p[k][0]; dy = MEMF(p1 + 0xF4) - cq9y_p[k][1]; dz = MEMF(p1 + 0xF8) - cq9y_p[k][2];
            if (dx * dx + dy * dy <= 6.25f && dz * dz <= 9.0f) {
                int32_t h = (int32_t)MEM32(p1 + 0x2FC), mx = (int32_t)MEM32(p1 + 0x300);
                cq9y_t[k] = 0; ++cq9y_got;
                if (mx > 0 && h > 0 && h < mx) { h += mx * 8 / 100; MEM32(p1 + 0x2FC) = (uint32_t)(h > mx ? mx : h); }
                if (cq9y_got % 3 == 0) {
                    add = cq9_add(pv, 2);
                    if (add > 0) snprintf(t, sizeof t, tt_mode_text("3 TOKENS: +%d TICKETS", "3 PRENDAS: +%d REFUERZOS"), add);
                    else snprintf(t, sizeof t, "%s", tt_mode_text("3 TOKENS", "3 PRENDAS"));
                    vs_notice_post(t, 1600u, 0, 0xFF40FF80u, 1);   /* (green) */
                } else {
                    snprintf(t, sizeof t, tt_mode_text("TOKEN %d/3", "PRENDA %d/3"), cq9y_got % 3);
                    if (!cq13n_quiet()) vs_notice_post(t, 800u, 0, 0xFF40C0FFu, 1);   /* (gold; CQ13N: only the third speaks) */
                }
                if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9Y] token picked t %u got %d (h %d v %d)\n", now - cq44_start, cq9y_got, cq29_tickets[0], cq29_tickets[1]);
                continue;
            }
        }
        for (i = 0; i < coop_nchars; i++) {
            uint32_t a = coop_chars[i];
            if (!cq_soldier(a, foe)) continue;
            dx = MEMF(a + 0xF0) - cq9y_p[k][0]; dy = MEMF(a + 0xF4) - cq9y_p[k][1]; dz = MEMF(a + 0xF8) - cq9y_p[k][2];
            if (dx * dx + dy * dy > 6.25f || dz * dz > 9.0f) continue;
            cq9y_t[k] = 0; ++cq9y_denied;
            if (!cq13n_quiet()) vs_notice_post(tt_mode_text("TOKEN DENIED", "PRENDA NEGADA"), 900u, 0, 0xFF909090u, 1);   /* (CQ13N) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9Y] token denied t %u by %08X denied %d\n", now - cq44_start, a, cq9y_denied);
            break;
        }
    }
}
static void cq9y_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el[CQ9Y_N];
    uint32_t now = coop_now(); float pm[5], kk, x, y; int k;
    if (!cq9y_on() || cq9y_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (k = 0; k < CQ9Y_N; k++) {
        uint32_t age;
        if (!cq9y_t[k]) continue;
        age = now - cq9y_t[k];
        if (age >= CQ9Y_LIFE || (age >= CQ9Y_LIFE - 3000u && ((now / 200u) & 1u))) continue;
        if (!el[k]) el[k] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el[k]) continue;
        if (!coop_project(cq9y_p[k][0], cq9y_p[k][1], cq9y_p[k][2] + 1.5f, &x, &y)) continue;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
        if (x < 40.0f || x > 600.0f || y < 60.0f || y > 440.0f) continue;
        cq_hud_wtext(el[k], tmpl, (int)x - 60, (int)y - 12, 120, 24, 0xFF40C0FFu, tt_mode_text("TOKEN", "PRENDA"));   /* (gold) */
    }
}
/* (CQ9X) wanted: 6 in a row puts a price on player 1's head for 30 s */
static int cq9x_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ9X"); }
static int cq9x_live(uint32_t now) { return cq9x_on() && cq9x_until && cq9x_epoch == cq44_start && (int32_t)(cq9x_until - now) > 0; }
static int cq9x_damage(uint32_t victim, uint32_t source, int damage)
{
    int64_t r;
    (void)source;
    if (damage <= 0 || victim != coop_first_char || !cq9x_live(coop_now())) return damage;
    r = (int64_t)damage * 115 / 100; if (r <= damage) r = damage + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static void cq9x_mark(uint32_t now)
{
    if (!cq9x_on() || cq29_winner || vs_state != 0 || cq9x_live(now)) return;
    if (cq_match_ms() > now - cq44_start && cq_match_ms() - (now - cq44_start) < 31000u) return;   /* (not with the clock nearly out) */
    cq9x_until = now + 30000u; cq9x_epoch = cq44_start; cq9x_paid = 0; ++cq9x_n;
    if (cq19u_on()) cq19u_push(tt_mode_text("WANTED! SURVIVE 30 S","BUSCADO! AGUANTA 30 S"),2600u,0,0xFF3030FFu,1);
    else
    vs_notice_post(tt_mode_text("WANTED! A PRICE ON YOUR HEAD: LIVE 30 S", "BUSCADO! HAY PRECIO POR TU CABEZA: AGUANTA 30 S"), 2600u, 1, 0xFF3030FFu, 1);   /* (red) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9X] wanted t %u n %d\n", now - cq44_start, cq9x_n);
}
static void cq9x_frame(uint32_t now)
{
    int pv = cq_player_villain() ? 1 : 0, add; char t[64];
    if (!cq9x_on() || !cq9x_until) return;
    if (cq9x_epoch != cq44_start || cq29_winner || vs_state != 0) { cq9x_until = 0; return; }
    if (coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char)) {   /* (fell: the bounty to them) */
        cq9x_until = 0;
        add = cq9_add(!pv, 4);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("THEY TOOK YOUR HEAD: ENEMY +%d", "COBRARON TU CABEZA: ENEMIGO +%d"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("THEY TOOK YOUR HEAD", "COBRARON TU CABEZA"));
        vs_notice_post(t, 2200u, 0, 0xFF3030FFu, 1);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9X] fell wanted t %u enemy +%d (h %d v %d)\n", now - cq44_start, add, cq29_tickets[0], cq29_tickets[1]);
        return;
    }
    if ((int32_t)(cq9x_until - now) > 0) return;
    cq9x_until = 0; ++cq9x_paid;
    add = cq9_add(pv, 5);
    cq_earn_merit(1);
    if (add > 0) snprintf(t, sizeof t, tt_mode_text("BOUNTY CLAIMED: +%d TICKETS", "RECOMPENSA COBRADA: +%d REFUERZOS"), add);
    else snprintf(t, sizeof t, "%s", tt_mode_text("BOUNTY CLAIMED", "RECOMPENSA COBRADA"));
    vs_notice_post(t, 2200u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9X] survived t %u +%d (h %d v %d)\n", now - cq44_start, add, cq29_tickets[0], cq29_tickets[1]);
}
static void cq9x_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern int tt_split_on_now(void);
    static uint32_t el;
    uint32_t now = coop_now(); char t[48];
    if (cq19u_on()) return; /* single warning, no duplicate over the boss */
    if (!cq9x_live(now) || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    snprintf(t, sizeof t, tt_mode_text("WANTED %u", "BUSCADO %u"), (cq9x_until - now) / 1000u + 1u);
    cqhl_fixing = 1;   /* (CQHL) a fixed banner */
    cq_hud_wtext(el, tmpl, 262, cq6s_on() ? 148 : 120, 250, 32, (now / 300u) & 1u ? 0xFF3030FFu : 0xFF40A0FFu, t);   /* (red / orange) */
    cqhl_fixing = 0;
}
/* (CQ9W) the forge: the middle point of three or more; its holder hits 20 % harder */
static int cq9w_on(void) { return cq43_solo() && cq44_simple() && cq45_npoints() >= 3 && !getenv("TT_VS_OLDCQ9W"); }
static int cq9w_point(void) { return cq45_npoints() / 2; }
static int cq9w_owner(void)
{
    int j = cq9w_point();
    if (!cq9w_on() || j < 0 || j >= cq45_npoints() || j >= CQ_MAXPTS || cq29_winner) return 0;
    return cq29_points[j].owner > 0 ? 1 : cq29_points[j].owner < 0 ? -1 : 0;
}
static int cq9w_damage(uint32_t victim, uint32_t source, int damage)
{
    uint32_t attacker = source; int own = cq9w_owner(), side = 0; int64_t r;
    if (damage <= 0 || !own) return damage;
    if (source != coop_first_char && !cq_party_actor(source) && !cq_soldier(source, 0) && !cq_soldier(source, 1) && coop_va_ok(source, 0x120u))
        attacker = MEM32(source + 0x11Cu);
    if (!coop_va_ok(attacker, 0x500u) || attacker == victim) return damage;
    if (attacker == coop_first_char || cq_party_actor(attacker)) side = cq_player_villain() ? -1 : 1;
    else { uint32_t ta = MEM32(attacker + 0x114u); side = ta == 3u ? -1 : ta == 2u || ta == 23u ? 1 : 0; }
    if (side != own) return damage;
    r = (int64_t)damage * 120 / 100; if (r <= damage) r = damage + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static void cq9w_frame(uint32_t now)
{
    static uint32_t epoch; static int prev, hint;
    int own, ps = cq_player_villain() ? -1 : 1; char t[64];
    if (!cq9w_on()) return;
    if (epoch != cq44_start) { epoch = cq44_start; prev = cq9w_owner(); hint = 0; }
    if (cq29_winner || vs_state != 0) return;
    if (!hint && now - cq44_start >= 20000u) {
        hint = 1;
        snprintf(t, sizeof t, tt_mode_text("THE FORGE (POINT %c): +20%% DAMAGE TO ITS HOLDER", "LA FORJA (PUNTO %c): +20%% DE DANO A SU DUENO"), 'A' + cq9w_point());
        vs_notice_post(t, 2600u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    }
    own = cq9w_owner();
    if (own == prev) return;
    prev = own;
    if (own == ps) vs_notice_post(tt_mode_text("THE FORGE IS YOURS: +20% DAMAGE", "LA FORJA ES VUESTRA: +20% DE DANO"), 2000u, 0, 0xFF40FF80u, 1);
    else if (own) vs_notice_post(tt_mode_text("THE ENEMY HOLDS THE FORGE: +20% TO HIS BLOWS", "EL ENEMIGO TIENE LA FORJA: +20% A SU DANO"), 2000u, 0, 0xFF3030FFu, 1);
    else if (!cq13n_quiet()) vs_notice_post(tt_mode_text("THE FORGE IS NOBODY'S", "LA FORJA QUEDA SIN DUENO"), 1400u, 0, 0xFF909090u, 1);   /* (CQ13N) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9W] forge %c owner %d t %u\n", 'A' + cq9w_point(), own, now - cq44_start);
}
static void cq9w_draw(uint32_t tmpl)
{
    if (cq19u_on()) return; /* ownership changes already have a notice */
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, x, y; const float *q; int own, j = cq9w_point(), ps = cq_player_villain() ? -1 : 1;
    if (!cq9w_on() || j < 0 || j >= cq45_npoints() || j >= CQ_MAXPTS || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    q = cq29_points[j].p;
    if (!coop_project(q[0], q[1], q[2] + 5.0f, &x, &y)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;   /* (the HUD's own placing) */
    if (x < 40.0f || x > 600.0f || y < 60.0f || y > 440.0f) return;
    own = cq9w_owner();
    cq_hud_wtext(el, tmpl, (int)x - 80, (int)y + 14, 160, 24, own == ps ? 0xFF40C0FFu : own ? 0xFF3030FFu : 0xFF909090u,
        tt_mode_text("FORGE +20%", "FORJA +20%"));
}
/* (CQ9V) overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there */
static int cq9v_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ9V"); }
/* (CQTIMEWIN, jefes43) time up: the side with more reinforcements wins, the flags break a tie. It was the flags first: an Isengard
 * with 82 left beat a Rohan with 227 (Q20A, 4 flags to 3), and nobody had said so. The overtime then: only behind by 40 or fewer,
 * and taking that very point wins the match. TT_VS_OLDCQTIMEWIN=1: as before. Log [CQTIMEWIN] */
static uint32_t cqtw_won;   /* the match (cq44_start) player 1 took in overtime */
static int cqtw_on(void) { return !getenv("TT_VS_OLDCQTIMEWIN"); }
static int cqtw_winner(int h, int v)
{
    int f = h != v ? (h > v ? 1 : -1) : 0, k = cq29_tickets[0] != cq29_tickets[1] ? (cq29_tickets[0] > cq29_tickets[1] ? 1 : -1) : 0, w;
    if (!cqtw_on()) return f ? f : k ? k : 2;
    w = cqtw_won && cqtw_won == cq44_start ? (cq_player_villain() ? -1 : 1) : k ? k : f ? f : 2;
    { static uint32_t lt; if (coop_now() - lt >= 5000u) { lt = coop_now(); tt_dbg("[CQTIMEWIN] tickets h %d v %d, points h %d v %d, overtime %d: winner %d (flags first: %d)\n",
        cq29_tickets[0], cq29_tickets[1], h, v, cqtw_won && cqtw_won == cq44_start, w, f ? f : k ? k : 2); } }
    return w;
}
static int cq9v_overtime(uint32_t now, int h, int v)
{
    static uint32_t epoch, start, last_in, said; static int pt;
    int winner, ps = cq_player_villain() ? -1 : 1, in; char t[48];
    if (!cq9v_on()) return 0;
    if (epoch != cq44_start) { epoch = cq44_start; start = last_in = said = 0; }
    if (cqtw_on() && start && pt >= 0 && pt < cq45_npoints() && cq29_points[pt].owner == ps) cqtw_won = cq44_start;   /* (he took it) */
    winner = cqtw_winner(h, v);
    if (winner == ps) {
        if (start && getenv("TT_VS_CQLOG")) tt_dbg("[CQ9V] overtime won t %u after %u ms\n", now - cq44_start, now - start);
        return 0;
    }
    in = cq29_inside >= 0 && cq29_inside < cq45_npoints() && cq29_points[cq29_inside].owner != ps
        && coop_first_char >= 0x10000u && coop_va_ok(coop_first_char, 0x500u) && cq_alive(coop_first_char) && !coop_down[0];
    if (!start) {
        if (!in || (cqtw_on() && abs(cq29_tickets[0] - cq29_tickets[1]) > 40)) return 0;   /* (CQTIMEWIN) */
        start = now | 1u; last_in = said = now; pt = cq29_inside;
        vs_say_big(tt_mode_text("OVERTIME!", "PRORROGA!"), 1600u);
        vs_notice_post(cqtw_on() ? tt_mode_text("TAKE THIS POINT AND YOU WIN", "TOMA ESTE PUNTO Y GANAS") : tt_mode_text("HOLD THE POINT TO TAKE IT", "AGUANTA EN EL PUNTO PARA TOMARLO"), 2200u, 0, 0xFF40C0FFu, 1);   /* (gold) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9V] overtime start t %u point %c owner %d h %d v %d tickets h %d v %d\n", now - cq44_start, 'A' + cq29_inside, cq29_points[cq29_inside].owner, h, v, cq29_tickets[0], cq29_tickets[1]);
        return 1;
    }
    if (!in && last_in == said) {   /* (just off it: say so at once) */
        said = now;
        vs_notice_post(tt_mode_text("BACK TO THE POINT!", "VUELVE AL PUNTO!"), 1400u, 0, 0xFF3030FFu, 1);   /* (red) */
    }
    if (in) last_in = now;
    if (now - start >= 60000u || now - last_in >= 3000u) {
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9V] overtime over t %u after %u ms (%s)\n", now - cq44_start, now - start, in ? "60 s" : "off the point");
        return 0;
    }
    if (now - said >= 5000u) {
        said = now;
        if (in) snprintf(t, sizeof t, tt_mode_text("OVERTIME %u S", "PRORROGA %u S"), (60000u - (now - start)) / 1000u + 1u);
        else snprintf(t, sizeof t, "%s", tt_mode_text("BACK TO THE POINT!", "VUELVE AL PUNTO!"));
        vs_notice_post(t, 1400u, 0, in ? 0xFF40C0FFu : 0xFF3030FFu, 1);
    }
    return 1;
}
/* (CQ9U) the attack order (Battlefront's squad command): D-pad down sends two of three of player 1's soldiers to a point */
#define CQ9U_LIFE 45000u
#define CQ9U_COOL 40000u
static int cq9u_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ9U"); }
static void cq9u_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu, epoch, last, hint; static int done;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; char t[64];
    int j, np = cq45_npoints(), ps = cq_player_villain() ? -1 : 1, best = -1; float bd = 1e18f;
    if (!cq9u_on()) { cq9u_point = -1; return; }
    if (epoch != cq44_start) { epoch = cq44_start; cq9u_point = -1; cq9u_until = last = hint = 0; done = 0; prev = 0xFFFFFFFFu; }
    if (cq29_winner || vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    if (cq9u_point >= 0) {
        if (cq9u_point >= np) cq9u_point = -1;
        else if (cq29_points[cq9u_point].owner == ps) {
            int add = cq9_add(cq_player_villain(), 4);
            cq_earn_merit(1); ++done;
            if (add > 0) snprintf(t, sizeof t, tt_mode_text("ORDER CARRIED OUT! +%d TICKETS", "ORDEN CUMPLIDA! +%d REFUERZOS"), add);
            else snprintf(t, sizeof t, "%s", tt_mode_text("ORDER CARRIED OUT!", "ORDEN CUMPLIDA!"));
            vs_notice_post(t, 2000u, 0, 0xFF40FF80u, 1);   /* (green) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9U] order done t %u point %c in %u ms tickets +%d done %d\n", now - cq44_start, 'A' + cq9u_point, now - (cq9u_until - CQ9U_LIFE), add, done);
            cq9u_point = -1;
        } else if ((int32_t)(now - cq9u_until) >= 0) {
            vs_notice_post(tt_mode_text("THE ORDER LAPSES", "LA ORDEN CADUCA"), 1400u, 0, 0xFF909090u, 1);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9U] order lapsed t %u point %c owner %d\n", now - cq44_start, 'A' + cq9u_point, cq29_points[cq9u_point].owner);
            cq9u_point = -1;
        }
    }
    if (!hint && now - cq44_start >= 55000u) {
        hint = 1;
        vs_notice_post(tt_mode_text("D-PAD DOWN: ORDER AN ATTACK", "CRUCETA ABAJO: ORDENA UN ATAQUE"), 2600u, 0, 0xFF40C0FFu, 1);
    }
    if (cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1)) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 2u;   /* (D-pad down) */
    press = held & ~prev; prev = held;
    if (!press) return;
    if (last && now - last < CQ9U_COOL) {
        snprintf(t, sizeof t, tt_mode_text("ORDER READY IN %u S", "ORDEN LISTA EN %u S"), (CQ9U_COOL - (now - last) + 999u) / 1000u);
        vs_notice_post(t, 1200u, 0, 0xFF909090u, 1);
        return;
    }
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
        float dx, dy, d2;
        if (cq29_points[j].owner == ps) continue;
        dx = cq29_points[j].p[0] - MEMF(p1 + 0xF0u); dy = cq29_points[j].p[1] - MEMF(p1 + 0xF4u);
        d2 = dx * dx + dy * dy;
        if (d2 < bd) { bd = d2; best = j; }
    }
    if (best < 0) {
        vs_notice_post(tt_mode_text("EVERY POINT IS YOURS", "TODOS LOS PUNTOS SON TUYOS"), 1200u, 0, 0xFF909090u, 1);
        return;
    }
    cq9u_point = best; cq9u_until = (now + CQ9U_LIFE) | 1u; last = now | 1u;
    cq33_push = now - 4001u;   /* (the orders pass at once) */
    snprintf(t, sizeof t, tt_mode_text("ORDER: ALL TO POINT %c (%u S)", "ORDEN: TODOS AL PUNTO %c (%u S)"), 'A' + best, CQ9U_LIFE / 1000u);
    vs_notice_post(t, 2200u, 1, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9U] order t %u point %c owner %d d %.0f\n", now - cq44_start, 'A' + best, cq29_points[best].owner, sqrtf(bd));
}
static void cq9u_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, x, y; const float *q; uint32_t now = coop_now(); char t[32];
    if (!cq9u_on() || cq9u_point < 0 || cq9u_point >= cq45_npoints() || (int32_t)(now - cq9u_until) >= 0
        || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    q = cq29_points[cq9u_point].p;
    if (!coop_project(q[0], q[1], q[2] + 9.0f, &x, &y)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;   /* (the HUD's own placing) */
    if (x < 40.0f || x > 600.0f || y < 60.0f || y > 440.0f) return;
    snprintf(t, sizeof t, tt_mode_text("ORDER %u", "ORDEN %u"), (cq9u_until - now) / 1000u + 1u);
    cq_hud_wtext(el, tmpl, (int)x - 80, (int)y - 12, 160, 24, 0xFF40C0FFu, t);
}
/* (CQ9T) the rally banner (Battlefront's squad spawn): D-pad up plants it where player 1 stands */
#define CQ9T_LIFE 90000u
#define CQ9T_COOL 30000u
static int cq9t_on(void) { return cq9p_on() && !getenv("TT_VS_OLDCQ9T"); }
static int cq9t_ok(void) { return cq9t_on() && cq9t_epoch == cq44_start && cq9t_t && coop_now() - cq9t_t < CQ9T_LIFE; }
static void cq9t_fall(const char *en, const char *es, uint32_t col, const char *why, uint32_t now)
{
    vs_notice_post(tt_mode_text(en, es), 1800u, 0, col, 1);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9T] banner %s t %u after %u ms\n", why, now - cq44_start, now - cq9t_t);
    cq9t_t = 0;
}
static void cq9t_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu, hint, look;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; float q[3]; char t[64]; int i, foes, mates, pv;
    if (!cq9t_on()) return;
    if (cq9t_epoch != cq44_start) { cq9t_epoch = cq44_start; cq9t_t = cq9t_last = 0; prev = 0xFFFFFFFFu; hint = look = 0; }
    if (cq29_winner || vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    pv = cq_player_villain();
    if (cq9t_t && now - cq9t_t >= CQ9T_LIFE) cq9t_fall("THE BANNER IS GONE", "EL ESTANDARTE SE RETIRA", 0xFF40A0FFu, "expired", now);
    if (cq9t_t && now - look >= 500u) {   /* (overrun: two foes at it, nobody of yours) */
        look = now; foes = mates = 0;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, dz; int foe = cq_soldier(e, pv);
            if (!foe && !cq_soldier(e, !pv)) continue;
            dx = MEMF(e + 0xF0u) - cq9t_p[0]; dy = MEMF(e + 0xF4u) - cq9t_p[1]; dz = MEMF(e + 0xF8u) - cq9t_p[2];
            if (dx * dx + dy * dy >= 36.0f || fabsf(dz) >= 4.0f) continue;
            if (foe) ++foes; else ++mates;
        }
        if (p1 >= 0x10000u && coop_va_ok(p1, 0x500u) && !cq9p_down() && cq_alive(p1)) {
            float dx = MEMF(p1 + 0xF0u) - cq9t_p[0], dy = MEMF(p1 + 0xF4u) - cq9t_p[1];
            if (dx * dx + dy * dy < 36.0f) ++mates;
        }
        if (foes >= 2 && !mates) cq9t_fall("YOUR BANNER IS TAKEN!", "HAN TOMADO TU ESTANDARTE!", 0xFF3030FFu, "overrun", now);
    }
    if (!hint && now - cq44_start >= 25000u) {
        hint = 1;
        vs_notice_post(tt_mode_text("D-PAD UP: PLANT A RALLY BANNER", "CRUCETA ARRIBA: PLANTA UN ESTANDARTE"), 2600u, 0, 0xFF40C0FFu, 1);
    }
    if (cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1)) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 1u;   /* (D-pad up) */
    press = held & ~prev; prev = held;
    if (!press) return;
    if (cq9t_last && now - cq9t_last < CQ9T_COOL) {
        snprintf(t, sizeof t, tt_mode_text("BANNER READY IN %u S", "ESTANDARTE LISTO EN %u S"), (CQ9T_COOL - (now - cq9t_last) + 999u) / 1000u);
        vs_notice_post(t, 1200u, 0, 0xFF909090u, 1);
        return;
    }
    sv26_xyz26(p1, q);
    if (!sv26_ground26(q, 2.0f, 4.0f) || fabsf(q[2] - MEMF(p1 + 0xF8u)) > 2.0f) {
        vs_notice_post(tt_mode_text("NO GROUND FOR A BANNER HERE", "AQUI NO SE PUEDE PLANTAR"), 1200u, 0, 0xFF909090u, 1);
        return;
    }
    memcpy(cq9t_p, q, sizeof q); cq9t_t = cq9t_last = now | 1u;
    cq9p_pick = -3;   /* (the spawn screen starts on it) */
    snprintf(t, sizeof t, tt_mode_text("BANNER PLANTED: RESPAWN HERE (%u S)", "ESTANDARTE PLANTADO: REAPARECES AQUI (%u S)"), CQ9T_LIFE / 1000u);
    vs_notice_post(t, 2200u, 0, 0xFF40C0FFu, 1);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9T] banner planted t %u at %.1f %.1f %.1f\n", now - cq44_start, q[0], q[1], q[2]);
}
static void cq9t_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, bx, by, tx, ty, dx, dy; uint32_t now = coop_now(), p1 = coop_first_char, col; char t[32]; int ph, fw, fh, x, y;
    if (!cq9t_ok() || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if (CQ9T_LIFE - (now - cq9t_t) < 10000u && ((now / 250u) & 1u)) return;   /* (about to go) */
    if (!el) el = xbox_ContiguousAlloc(3u * 0xDCu, 16u);
    if (!el) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    if (!coop_project(cq9t_p[0], cq9t_p[1], cq9t_p[2], &bx, &by) || !coop_project(cq9t_p[0], cq9t_p[1], cq9t_p[2] + 4.0f, &tx, &ty)) return;
    bx = 320.0f + (bx - 320.0f) * kk; by = 240.0f + (by - 240.0f) / 0.93f;   /* (the HUD's own placing, as C7F's flags) */
    tx = 320.0f + (tx - 320.0f) * kk; ty = 240.0f + (ty - 240.0f) / 0.93f;
    ph = (int)(by - ty); if (ph < 8) ph = 8;
    if (ph > 300 || tx < 40.0f || tx > 560.0f || ty < 100.0f || ty > 450.0f) return;
    col = cq_player_villain() ? 0xFF6060FFu : 0xFFFFB050u;
    fw = ph * 2 / 5; if (fw < 16) fw = 16; if (fw > 48) fw = 48;
    fh = fw * 2 / 3; x = (int)tx; y = (int)ty;
    if (!getenv("TT_VS_OLDREV4H") && rev4a_hide(x - 1, y, fw + 2, fh)) return;   /* (REV4H) not over the notice */
    cq_hud_bar(el, x - 1, y, 2, ph, 0xE0C8C8C8u);
    cq_hud_bar(el + 0xDCu, x + 1, y, fw, fh, (col & 0x00FFFFFFu) | 0xE0000000u);
    dx = cq9t_p[0] - MEMF(p1 + 0xF0); dy = cq9t_p[1] - MEMF(p1 + 0xF4);
    snprintf(t, sizeof t, tt_mode_text("BANNER %d", "ESTANDARTE %d"), (int)sqrtf(dx * dx + dy * dy));
    cq_hud_wtext(el + 2u * 0xDCu, tmpl, x - 80, y - 26, 160, 24, 0xFF40C0FFu, t);
}
/* (CQ9M) the blitz: player 1's captures in a chain */
static uint32_t cq9m_epoch, cq9m_last; static int cq9m_chain, cq9m_best;
static int cq9m_on(void) { return !getenv("TT_VS_OLDCQ9M") && cq43_solo(); }
static void cq9m_capture(int j, uint32_t now)
{
    char t[64]; int add;
    if (!cq9m_on()) return;
    if (cq9m_epoch != cq44_start) { cq9m_epoch = cq44_start; cq9m_last = 0; cq9m_chain = cq9m_best = 0; }
    cq9m_chain = cq9m_last && now - cq9m_last <= 75000u ? cq9m_chain + 1 : 1;
    cq9m_last = now | 1u;
    if (cq9m_chain > cq9m_best) cq9m_best = cq9m_chain;
    if (cq9m_chain < 2) return;
    if (cq9m_chain == 2) {
        add = cq9_add(cq_player_villain(), 3);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("BLITZ! +%d TICKETS", "OFENSIVA RELAMPAGO! +%d REFUERZOS"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("BLITZ!", "OFENSIVA RELAMPAGO!"));
    } else {
        add = cq9_add(cq_player_villain(), 5); cq_earn_merit(1);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("UNSTOPPABLE ASSAULT x%d! +%d", "ASALTO IMPARABLE x%d! +%d"), cq9m_chain, add);
        else snprintf(t, sizeof t, tt_mode_text("UNSTOPPABLE ASSAULT x%d!", "ASALTO IMPARABLE x%d!"), cq9m_chain);
    }
    vs_notice_post(t, 2000u, 1, 0xFF40E0FFu, 1);   /* (yellow, ABGR) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9M] chain %d point %c t %u tickets +%d\n", cq9m_chain, 'A' + j, now - cq44_start, add);
}
static int cq9m_count(void) { return cq9m_on() && cq9m_epoch == cq44_start ? cq9m_best : 0; }
static void cq9_capture(int j, int owner, uint32_t now)
{
    int ps = cq_player_villain() ? -1 : 1, mine = owner == ps && cq29_inside == j, add;
    if (!cq9_on() || cq29_winner || !owner) return;
    cq9_sync();
    add = cq9_add(owner < 0, mine ? 6 : 3);
    if (mine) ++cq9c_caps;   /* (CQ9C) */
    if (mine && add > 0 && !cq13n_quiet()) {   /* (CQ13N: C6S already says the point is ours) */
        char t[48];
        snprintf(t, sizeof t, tt_mode_text("%c TAKEN: +%d TICKETS", "%c TOMADO: +%d REFUERZOS"), 'A' + j, add);
        vs_notice_post(t, 1800u, 0, 0xFF40FF80u, 1);
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] capture t %u point %c owner %d player_on %d tickets +%d (h %d v %d)\n",
        now - cq44_start, 'A' + j, owner, cq29_inside == j, add, cq29_tickets[0], cq29_tickets[1]);
    if (mine) cq9m_capture(j, now);   /* (CQ9M) after the capture's own notice */
}
/* (FIN5) domination needs longer (45 s, 60 s with <=2 points) and can't end a match before 90 s of play */
static uint32_t fin5_need(int np, uint32_t dom_t)
{
    uint32_t need, at;
    if (getenv("TT_VS_OLDFIN5")) return np <= 2 ? 30000u : 20000u;
    uint32_t floor_t = 90000u;
    need = np <= 2 ? 60000u : 45000u;
    if (!getenv("TT_VS_OLDCQDOMFLOOR")) {   /* (CQDOMFLOOR, jefes38) bots J36 cq_i11 (the Patio): Rohan took all three points by
        * 85 s and won by domination at 135 s in 4 of 6 matches -- a match over before the fight. Now domination cannot end a
        * match before a third of its time (5 min of 15) and needs 60 s held (90 s with <=2 points). TT_VS_OLDCQDOMFLOOR=1:
        * 90 s floor, 45 / 60 s as before. Log [CQDOMFLOOR] at a domination's start */
        uint32_t third = cq_match_ms() / 3u;
        if (third > floor_t) floor_t = third;
        need = np <= 2 ? 90000u : 60000u;
    }
    if (np <= 2 && cq_hole_on() && !getenv("TT_VS_OLDCQ2D")) {   /* (CQ2D) the Breached Wall's two points sit each by its side's
        * base (A 6 u from Rohan's), so holding "all" is taking the one foe point: L8_L_cq_r10f won by domination at 150 s in
        * 3 of 5 matches. There 90 s held and not before 5 min of play */
        need = 90000u; floor_t = 300000u;
    }
    if (!getenv("TT_VS_OLDCQDOMFLOOR") && !getenv("TT_VS_OLDCQDOM10")) {   /* (CQDOM10, J38 2026-12-21) cq_i11: Rohan held all
        * three points from 68 s and won both matches at 365 s, the first moment allowed. The user wants matches of about 15 minutes:
        * not before two thirds of the time (10 min of 15). TT_VS_OLDCQDOM10=1: a third, and 5 min on the Breached Wall */
        uint32_t two = cq_match_ms() / 3u * 2u;
        if (two > floor_t) floor_t = two;
    }
    at = dom_t - cq44_start;
    if (at < floor_t) need += floor_t - at;
    return need;
}
static int cq9_frame(uint32_t now, int h, int v)   /* 1: the match won by domination */
{
    int np = cq45_npoints(), ps = cq_player_villain() ? -1 : 1, all, j;
    char t[64];
    if (!cq9_on() || cq29_winner) return 0;
    cq9_sync();
    if (coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char)) cq9_streak = 0;
    cq9c_frame(now);   /* (CQ9C) */
    /* DOMINACION */
    all = np > 0 && h >= np ? 1 : np > 0 && v >= np ? -1 : 0;
    if (all != cq9_dom_side) {
        if (cq9_dom_side && cq9_dom_t) {
            snprintf(t, sizeof t, "%s", cq9_dom_side == ps ? tt_mode_text("DOMINATION LOST", "DOMINACION PERDIDA") : tt_mode_text("DOMINATION BROKEN!", "DOMINACION ROTA!"));
            vs_notice_post(t, 1800u, 0, cq9_dom_side == ps ? 0xFF40E0FFu : 0xFF40FF80u, 1);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] domination broken t %u side %d after %u ms\n", now - cq44_start, cq9_dom_side, now - cq9_dom_t);
        }
        cq9_dom_side = all; cq9_dom_t = all ? now | 1u : 0; cq9_dom_said = 0;
        if (all) {
            unsigned secs = (fin5_need(np, cq9_dom_t) + 999u) / 1000u;
            if (all == ps) snprintf(t, sizeof t, tt_mode_text("ALL POINTS! VICTORY IN %u S", "TODOS LOS PUNTOS! VICTORIA EN %u S"), secs);
            else snprintf(t, sizeof t, tt_mode_text("%s HOLDS ALL! TAKE ONE: %u S", "%s LOS TIENE TODOS! TOMA UNO: %u S"), cq_fac(all < 0), secs);
            if (secs > 120u && !getenv("TT_VS_OLDCQDOM10")) {   /* (CQDOM10) no "590 S" on the screen: the count comes in its last 10 s */
                if (all == ps) snprintf(t, sizeof t, "%s", tt_mode_text("ALL POINTS ARE YOURS! HOLD THEM", "TODOS LOS PUNTOS! AGUANTADLOS"));
                else snprintf(t, sizeof t, tt_mode_text("%s HOLDS ALL! TAKE ONE", "%s LOS TIENE TODOS! TOMA UNO"), cq_fac(all < 0));
            }
            vs_notice_post(t, 2600u, 1, all == ps ? 0xFF40FF80u : 0xFF3030FFu, 1);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] domination start t %u side %d points %d\n", now - cq44_start, all, np);
            if (!getenv("TT_VS_OLDCQDOMFLOOR")) tt_dbg("[CQDOMFLOOR] t %u side %d points %d: win in %u s\n", now - cq44_start, all, np, secs);
        }
    }
    if (all && cq9_dom_t) {
        uint32_t need = fin5_need(np, cq9_dom_t), el = now - cq9_dom_t;
        if (!getenv("TT_VS_OLDCQ14H") && (int32_t)el < 0) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14H] t %u domination just started, stamp %u, need %u ms\n",
                now, cq9_dom_t, need);
            el = 0;
        }
        if (el >= need) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] domination win t %u side %d tickets h %d v %d\n", now - cq44_start, all, cq29_tickets[0], cq29_tickets[1]);
            cq29_end(all, "domination", now);
            return 1;
        }
        if (need - el <= 10000u && cq9_dom_said < 1) {
            cq9_dom_said = 1;
            vs_notice_post(all == ps ? tt_mode_text("VICTORY IN 10 S", "VICTORIA EN 10 S") : tt_mode_text("DEFEAT IN 10 S!", "DERROTA EN 10 S!"),
                1500u, 0, all == ps ? 0xFF40FF80u : 0xFF3030FFu, 1);
        }
        if (need - el <= 5000u && cq9_dom_said < 2) {
            cq9_dom_said = 2;
            vs_notice_post(all == ps ? tt_mode_text("VICTORY IN 5 S", "VICTORIA EN 5 S") : tt_mode_text("DEFEAT IN 5 S!", "DERROTA EN 5 S!"),
                1500u, 1, all == ps ? 0xFF40FF80u : 0xFF3030FFu, 1);
        }
    }
    /* SIN PUNTOS (Battlefront: no command post) */
    {
        int mine = ps > 0 ? h : v, theirs = ps > 0 ? v : h;
        if (!mine && theirs > 0 && all != -ps) {
            if (!cq9_none_on && (!cq9_none_t || now - cq9_none_t >= 45000u)) {
                cq9_none_t = now | 1u;
                vs_notice_post(tt_mode_text("NO POINTS HELD! TAKE ONE BACK", "SIN PUNTOS! RECUPERA UNO"), 2200u, 0, 0xFF3030FFu, 1);
                if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] no points t %u theirs %d\n", now - cq44_start, theirs);
            }
            cq9_none_on = 1;
        } else cq9_none_on = 0;
    }
    cq11c_last(now, h, v);   /* (CQ11C) the last point */
    cq9b_frame(now);   /* (CQ9B) the captain, the last minute */
    cqph_frame(now);   /* (CQPHASE) the battle's five acts */
    cq13h_frame(now);   /* (CQ13H) the AI hero by merit */
    cqb_frame(now);   /* (CQCLASS) the class's health */
    jf_cq_frame(now);   /* (JF3) the boss's own animation set and fight */
    cq9d_frame(now);   /* (CQ9D) the timed objective */
    cq9g_frame(now);   /* (CQ9G) the arrow storm */
    cq9e_frame(now);   /* (CQ9E) healing at your points, the nemesis */
    cq9l_frame(now);   /* (CQ9L) the supply crate */
    cq9o_frame(now);   /* (CQ9O) the dawn */
    if (!cq19_menu_on()) cq9p_frame(now);   /* (CQ9P) the spawn screen */
    cq9t_frame(now);   /* (CQ9T) the rally banner */
    cq9u_frame(now);   /* (CQ9U) the attack order */
    cq9w_frame(now);   /* (CQ9W) the forge */
    cq9x_frame(now);   /* (CQ9X) wanted */
    cq9y_frame(now);   /* (CQ9Y) the tokens */
    cq10a_frame(now);   /* (CQ10A) the marked foes */
    cq10b_frame(now);   /* (CQ10B) the escort */
    cq10d_frame(now);   /* (CQ10D) the foe's pennant */
    cq10e_frame(now);   /* (CQ10E) the messenger */
    cq10f_frame(now);   /* (CQ10F) the catapults */
    cq10i_frame(now);   /* (CQ10I) to the fight */
    cq10l_frame(now);   /* (CQ10L) the horn blower */
    cq10n_frame(now);   /* (CQ10N) the wounded ally */
    cq10o_frame(now);   /* (CQ10O) the enemy healer */
    cq10p_frame(now);   /* (CQ10P) the enemy veteran */
    cq10r_frame(now);   /* (CQ10R) assists */
    cq10s_frame(now);   /* (CQ10S) on the edge */
    cq10t_frame(now);   /* (CQ10T) the lead changes */
    cq10u_frame(now);   /* (CQ10U) the capture's last seconds */
    cq10z_frame(now);   /* (CQ10Z) the half-time report */
    cq11a_frame(now);   /* (CQ11A) the battle's arc */
    cq11b_frame(now);   /* (CQ11B) player 1's lives */
    cq11d_frame(now);   /* (CQ11D) the records that last */
    cq11f_frame(now);   /* (CQ11F) the arrows loosed */
    cq11h_frame(now);   /* (CQ11H) the sweep */
    cq11r_frame(now);   /* (CQ11R) the breather */
    /* DEFENDIDO */
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
        int foe = ps > 0 ? cq29_points[j].v : cq29_points[j].h;
        if (cq29_inside != j || cq29_points[j].owner != ps) { cq9_cont[j] = 0; continue; }
        if (foe > 0) { if (!cq9_cont[j]) cq9_cont[j] = now | 1u; continue; }
        if (cq9_cont[j] && now - cq9_cont[j] >= 3000u && (!cq9_def_t[j] || now - cq9_def_t[j] >= 30000u)) {
            int add = cq9_add(cq_player_villain(), 3);
            cq9_def_t[j] = now | 1u; ++cq9c_defs;   /* (CQ9C) */
            if (add > 0) snprintf(t, sizeof t, tt_mode_text("%c DEFENDED! +%d TICKETS", "%c DEFENDIDO! +%d REFUERZOS"), 'A' + j, add);
            else snprintf(t, sizeof t, tt_mode_text("%c DEFENDED!", "%c DEFENDIDO!"), 'A' + j);
            vs_notice_post(t, 1800u, 0, 0xFF40FF80u, 1);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9A] defended t %u point %c tickets +%d\n", now - cq44_start, 'A' + j, add);
        }
        cq9_cont[j] = 0;
    }
    return 0;
}
/* (CQ9K) player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) */
static int cq9k_foe(void) { return getenv("TT_VS_OLDCQ9K") ? !cq_player_villain() : cq_player_villain(); }
/* (CQ9B) multi-kills, the enemy captain, the last minute */
static uint32_t cq9b_epoch, cq9b_kill_t, cq9b_cap, cq9b_cap_t, cq9b_cap_next, cq9b_lastmin_said;
/* (CQ10Q) one role per foe: is he already the captain, the horn blower, the healer or the veteran? */
static int cq10q_taken(uint32_t e)
{
    if (!e || getenv("TT_VS_OLDCQ10Q")) return 0;
    return e == cq9b_cap || e == cq10l_e || e == cq10o_e || e == cq10p_e || e == cq13h_e[0] || e == cq13h_e[1];   /* (CQ13H) */
}
static int cq9b_chain, cq9b_cap_max0;
static int cq9b_on(void) { return !getenv("TT_VS_OLDCQ9B") && cq43_solo(); }
static void cq9b_sync(void)
{
    if (cq9b_epoch == cq44_start) return;
    cq9b_epoch = cq44_start; cq9b_kill_t = 0; cq9b_chain = 0;
    cq9b_cap = 0; cq9b_cap_t = 0; cq9b_cap_next = cq44_start + 60000u; cq9b_lastmin_said = 0;
}
static int cq9b_last_min(uint32_t now)
{
    uint32_t ms;
    if (!cq9b_on() || cq29_winner) return 0;
    ms = cq_match_ms();
    return now - cq44_start < ms && ms - (now - cq44_start) <= 60000u && ms >= 120000u;
}
static void cq9b_multi(uint32_t now)
{
    char t[48];
    if (!cq9b_on()) return;
    cq9b_sync();
    cq9b_chain = cq9b_kill_t && now - cq9b_kill_t <= 4000u ? cq9b_chain + 1 : 1;
    cq9b_kill_t = now | 1u;
    if (now && cq9b_kill_t != now && !getenv("TT_VS_OLDCQ14J")) {
        cq9b_kill_t = now;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14J] t %u same-tick multikill timing, chain %d\n", now, cq9b_chain);
    }
    if (cq9b_chain > cq9c_bmulti) cq9c_bmulti = cq9b_chain;   /* (CQ9C) */
    if (cq9b_chain < 2) return;
    if (cq9b_chain == 2 && cq13n_quiet()) return;   /* (CQ13N) the double kill changes nothing: from the triple on (a merit) */
    if (cq9b_chain == 2) snprintf(t, sizeof t, "%s", tt_mode_text("DOUBLE KILL!", "DOBLE BAJA!"));
    else if (cq9b_chain == 3) snprintf(t, sizeof t, "%s", tt_mode_text("TRIPLE KILL!", "TRIPLE BAJA!"));
    else snprintf(t, sizeof t, tt_mode_text("MULTI KILL x%d!", "MULTIBAJA x%d!"), cq9b_chain);
    if (cq9b_chain >= 3) cq_earn_merit(1);
    cq14d_post(t, 1100u, 0, 0xFF40E0FFu, CQ14D_STREAK);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9B] multi t %u chain %d\n", now - cq44_start, cq9b_chain);
}
static void cq9b_cap_end(uint32_t now, const char *why)
{
    if (cq9b_cap && coop_va_ok(cq9b_cap, 0x500u) && cq9b_cap_max0 > 0) {   /* his health as before */
        int32_t hp = (int32_t)MEM32(cq9b_cap + 0x2FCu);
        MEM32(cq9b_cap + 0x300u) = (uint32_t)cq9b_cap_max0;
        if (hp > cq9b_cap_max0) MEM32(cq9b_cap + 0x2FCu) = (uint32_t)cq9b_cap_max0;
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9B] captain %08X end t %u (%s)\n", cq9b_cap, now - cq44_start, why);
    cq9b_cap = 0; cq9b_cap_max0 = 0; cq9b_cap_next = now + 75000u;
}
static void cq9b_frame(uint32_t now)
{
    char t[64];
    int enemy = cq9k_foe(), i;   /* (CQ9K) */
    if (!cq9b_on() || cq29_winner || vs_state != 0) return;
    cq9b_sync();
    if (cq9b_chain && now - cq9b_kill_t > 4000u) cq9b_chain = 0;
    /* ULTIMO MINUTO */
    if (!cq9b_lastmin_said && cq9b_last_min(now)) {
        cq9b_lastmin_said = now | 1u;
        vs_notice_post(tt_mode_text("LAST MINUTE! DOUBLE BLEED", "ULTIMO MINUTO! SANGRADO X2"), 2600u, 1, 0xFF40A0FFu, 1);   /* (orange) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9B] last minute t %u tickets h %d v %d\n", now - cq44_start, cq29_tickets[0], cq29_tickets[1]);
    }
    /* CAPITAN */
    if (cq9b_cap) {
        uint32_t c = cq9b_cap;
        if (!coop_va_ok(c, 0x500u)) { cq9b_cap = 0; cq9b_cap_next = now + 75000u; return; }
        if (!cq_alive(c)) {
            int slain = (int32_t)MEM32(c + 0x2FCu) <= 0, mine = slain && MEM32(c + 0x4BCu) == coop_first_char, add = 0;
            if (slain) {
                add = cq9_add(cq_player_villain(), mine ? 5 : 3);
                if (mine) { cq_earn_merit(2); ++cq9c_capk; }   /* (CQ9C) */
                if (mine) snprintf(t, sizeof t, tt_mode_text("CAPTAIN SLAIN! +%d TICKETS", "CAPITAN ABATIDO! +%d REFUERZOS"), add);
                else snprintf(t, sizeof t, tt_mode_text("THE CAPTAIN FELL: +%d TICKETS", "EL CAPITAN HA CAIDO: +%d REFUERZOS"), add);
                if (add <= 0 && !getenv("TT_VS_OLDREV4N")) snprintf(t, sizeof t, "%s", mine ? tt_mode_text("CAPTAIN SLAIN!", "CAPITAN ABATIDO!")
                    : tt_mode_text("THE CAPTAIN FELL!", "EL CAPITAN HA CAIDO!"));   /* (REV4N) not "+0": the tickets were full */
                cq14d_post(t, 2200u, mine, 0xFF40FF80u, CQ14D_CAPTAIN);
            }
            cq9b_cap_end(now, slain ? (mine ? "slain by player 1" : "slain") : "gone");
            return;
        }
        if (now - cq9b_cap_t >= 60000u) {
            vs_notice_post(tt_mode_text("THE CAPTAIN WITHDRAWS", "EL CAPITAN SE RETIRA"), 1600u, 0, 0xFF40E0FFu, 1);
            cq9b_cap_end(now, "time");
        }
        return;
    }
    if (cqph_act() == 0) return;   /* (CQPHASE) the captains come with the second act */
    if ((int32_t)(now - cq9b_cap_next) < 0 || !cq_alive(coop_first_char) || coop_down[0] || vs_fell[0]) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 45000u) return;   /* (not with the match about to end; CQ9V: nor in overtime) */
    {
        uint32_t best = 0; float bd = 1e9f;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, d2; int32_t mx;
            if (!cq_soldier(e, enemy) || coop_is_lurtz(e) || coop_boss_kind(e) || cq10q_taken(e)) continue;   /* (CQ10Q) */
            mx = (int32_t)MEM32(e + 0x300u);
            if (mx <= 0 || mx > 50000) continue;
            dx = MEMF(e + 0xF0) - MEMF(coop_first_char + 0xF0); dy = MEMF(e + 0xF4) - MEMF(coop_first_char + 0xF4);
            d2 = dx * dx + dy * dy;
            if (d2 < 12.0f * 12.0f || d2 > 50.0f * 50.0f) continue;
            if (d2 < bd) { bd = d2; best = e; }
        }
        if (!best) { cq9b_cap_next = now + 5000u; return; }   /* (nobody fit: again in 5 s) */
        cq9b_cap = best; cq9b_cap_t = now | 1u; cq9b_cap_max0 = (int32_t)MEM32(best + 0x300u);
        MEM32(best + 0x300u) = (uint32_t)(cq9b_cap_max0 * 2);
        { int32_t hp = (int32_t)MEM32(best + 0x2FCu); MEM32(best + 0x2FCu) = (uint32_t)(hp > 0 ? hp * 2 : cq9b_cap_max0 * 2); }
        cq14d_post(tt_mode_text("ENEMY CAPTAIN! SLAY HIM: +5 TICKETS", "CAPITAN ENEMIGO! MATALO: +5 REFUERZOS"),
            2600u, 1, 0xFF40C0FFu, CQ14D_CAPTAIN);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9B] captain %08X t %u at %.1f u, health %d x2\n", best, now - cq44_start, sqrtf(bd), cq9b_cap_max0);
    }
}
static void cq9b_draw(uint32_t tmpl)   /* "CAPITAN" over his head, gold */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy; uint32_t c = cq9b_cap, now = coop_now();
    if (c==cq19_marked || !cq9b_on() || !c || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !cq_alive(c)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 50.0f && fx <= 590.0f && fy >= 100.0f && fy <= 460.0f)) return;
    if (!getenv("TT_VS_OLDCQ2L") && fy < 162.0f && fx + 60.0f > 200.0f && fx - 60.0f < 520.0f) fy = 162.0f;   /* (CQ2L) L8_cq_rohan4_jf3x.png:
        * "CAPITAN" on the "OBJETIVO: TOMA C 51 S" banner (y 84/112-144, x 262-512): never above the top HUD's lower edge */
    cq_hud_wtext(el, tmpl, (int)fx - 60, (int)fy - 14, 120, 28, (now / 300u) & 1u ? 0xFF40C0FFu : 0xA040C0FFu, tt_mode_text("CAPTAIN", "CAPITAN"));
}
/* (CQ13H) the AI hero by merit: on each side the AI soldier with the most kills (2 or more) rises as the side's hero --
   ARAGORN for the free folk (side 1), LURTZ for Isengard (side 0): health x3, his blows x1.5, his name over his head.
   Slain by the other side: +5 tickets to it if player 1 did it (and 2 merits), +3 otherwise. Another rises 60 s later.
   Not on player 1's side while he is the ascended hero, nor on Isengard's while the real Lurtz stands.
   The look stays a soldier's: only player 1 has a hidden hero twin to swap with. TT_VS_OLDCQ13H=1 off */
#define CQ13H_SEEN 64
#define CQ13H_KILLERS 32
static uint32_t cq13h_epoch, cq13h_t[2], cq13h_next[2], cq13h_scan, cq13h_seen[CQ13H_SEEN], cq13h_kk[CQ13H_KILLERS];
static int cq13h_mx0[2], cq13h_kills[2], cq13h_up[CQ13H_SEEN], cq13h_kn[CQ13H_KILLERS], cq13h_rises, cq13h_falls;
static int cq13h_on(void) { return !getenv("TT_VS_OLDCQ13H") && cq43_solo(); }
#define CQ13H_MUL ((cqph_k2[s] ? 2 : 1) * CQ13H_MUL0)   /* (CQPHASE) the great one of act 4: twice */
/* (CQHEROEVEN, jefes43) one health for both sides' heroes: x4. It was x6 for the side facing player 1 and x3 for his own: with P1 in
 * Isengard two of Rohan's heroes made 66 of its 127 kills (jefes43_t26). TT_VS_OLDCQHEROEVEN=1: as before */
#define CQ13H_MUL0 (!getenv("TT_VS_OLDCQHEROEVEN") ? 4 : !getenv("TT_VS_OLDCQ19J") && s==cq9k_foe()?6:getenv("TT_VS_OLDC35D") ? 3 : getenv("TT_VS_OLDCQBOSSHP") || getenv("TT_VS_OLDCQBOSS") ? 5 : 3)   /* (CQBOSS: x3 again, his blows taken whole) */   /* (C35D) the AI hero's health: x5 (was x3) */
/* (G4A) the name goes with the look (Gumpolas, 2.0.4: "Aragorn" was a shield orc on the Breached Wall and an elf on the Deeping
 * Wall -- the hero is a soldier raised, his body stays the soldier's). Free folk: an elf is HALDIR (the elves' captain at Helm's
 * Deep), a man of Rohan GAMLING, a turned orc or anyone else THE CAPTAIN; ARAGORN only for Aragorn's own model. Isengard: an
 * Uruk-hai LURTZ, an orc THE ORC CAPTAIN. Picked when he rises (cq13h_look). TT_VS_OLDG4A=1: ARAGORN / LURTZ as before */
static uint32_t cq13h_rec[2], cq13h_gen[2], cq13h_key[2];   /* (A9ID) the title is bound to this reign's actor instance: the
   placement-record snapshot read when he rises (cq13h_rec), a per-side rise counter as its generation (cq13h_gen) and the
   model key kept for the log (cq13h_key). Read in cq13h_frame/cq13h_draw. TT_VS_OLDA9ID=1 skips the instance check */
static int a9id_old(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDA9ID") != NULL; return v; }
static int a9id_n_look, a9id_n_drop;   /* (A9ID) rate-limited log counters: resolutions (rise) and drops (stale instance) */
static int cq13h_look_k[2];
static void cq13h_look(int s, uint32_t e)
{
    extern int tt_cqx_soldier(uint32_t e); extern uint32_t tt_actor_rec(uint32_t e); extern const char *tt_fellow_by_key(uint32_t k);
    char n[40]; int i; const char *src = coop_nm(e); int old = a9id_old();
    for (i = 0; i < 39 && src && src[i]; i++) n[i] = (char)(src[i] | 0x20); n[i] = 0;
    cq13h_key[s] = 0;
    if (getenv("TT_VS_OLDG4A")) { cq13h_look_k[s] = 0; return; }
    if ((s || !old) && !getenv("TT_VS_OLDG4B")) {   /* (G4B) the Deeping Wall's "elf" was variableFellowObj, the fellow the player
         * did not pick (Legolas beside Aragorn): named by the model he wears, from his placement record; TT_VS_OLDG4B=1: by his
         * name. (A9ID) read the key on both sides, not only side 1, unless TT_VS_OLDA9ID=1 */
        uint32_t rec = tt_actor_rec(e), key = coop_va_ok(rec, 0x50u) ? MEM32(rec + 0x44u) : 0; const char *f = tt_fellow_by_key(key);
        cq13h_key[s] = key;
        if (s) tt_dbg("[G4B] side %d hero %08X '%s' record %08X model %08X: %s\n", s, e, n, rec, key, f ? f : "no fellow");
        if (f) { cq13h_look_k[s] = !strcmp(f, "aragorn") ? 0 : !strcmp(f, "legolas") ? 5 : 6; return; }
    }
    if (s && !getenv("TT_VS_OLDG4B") && (strstr(n, "legolas") || strstr(n, "gimli"))) { cq13h_look_k[s] = strstr(n, "gimli") ? 6 : 5; return; }   /* (G4B) Amon Hen's legolasObj was HALDIR */
    if (s) { cq13h_look_k[s] = strstr(n, "aragorn") ? 0 : (MEM32(e + 0x114u) == 23u || strstr(n, "elf") || strstr(n, "elven") || strstr(n, "legolas")) ? 1
        : (strstr(n, "uruk") || strstr(n, "orc")) && !tt_cqx_soldier(e) ? 3 : 2; return; }
    cq13h_look_k[s] = old ? (strstr(n, "uruk") || strstr(n, "lurtz") ? 0 : 4)   /* old (G4): any "uruk"/"lurtz" => LURTZ */
        : (strstr(n, "lurtz") ? 0 : 4);   /* (A9ID) a generic Uruk-hai captain is not Lurtz: EL CAPITAN ORCO unless truly unambiguous */
}
static const char *cq13h_name(int s)
{
    switch (cq13h_look_k[s]) {
    case 1: return "HALDIR";
    case 2: return "GAMLING";
    case 3: return tt_mode_text("THE CAPTAIN", "EL CAPITAN");
    case 4: return tt_mode_text("THE ORC CAPTAIN", "EL CAPITAN ORCO");
    case 5: return "LEGOLAS";
    case 6: return "GIMLI";
    default: return s ? "ARAGORN" : "LURTZ";
    }
}
static void cq13h_restore(int s)   /* his health as before, if he is still the one we raised */
{
    uint32_t c = cq13h_e[s];
    if (c && coop_va_ok(c, 0x500u) && cq13h_mx0[s] > 0 && (int32_t)MEM32(c + 0x300u) == cq13h_mx0[s] * CQ13H_MUL) {
        int32_t hp = (int32_t)MEM32(c + 0x2FCu);
        MEM32(c + 0x300u) = (uint32_t)cq13h_mx0[s];
        if (hp > cq13h_mx0[s]) MEM32(c + 0x2FCu) = (uint32_t)cq13h_mx0[s];
    }
    cq13h_e[s] = 0; cq13h_mx0[s] = 0; cq13h_kills[s] = 0; cq13h_rec[s] = 0;   /* (A9ID) the instance binding goes with him */
}
static void cq13h_sync(uint32_t now)
{
    if (cq13h_epoch == cq44_start) return;
    cq13h_epoch = cq44_start; cq13h_restore(0); cq13h_restore(1);
    cq13h_t[0] = cq13h_t[1] = 0; cq13h_next[0] = cq13h_next[1] = now + 45000u;   /* (the first: 45 s in) */
    cq13h_scan = 0; cq13h_rises = cq13h_falls = 0;
    cq13h_gen[0] = cq13h_gen[1] = 0; cq13h_key[0] = cq13h_key[1] = 0;   /* (A9ID) a new match: fresh generations */
    memset(cq13h_seen, 0, sizeof cq13h_seen); memset(cq13h_up, 0, sizeof cq13h_up);
    memset(cq13h_kk, 0, sizeof cq13h_kk); memset(cq13h_kn, 0, sizeof cq13h_kn);
}
static int cq13h_tally(uint32_t k) { int i; for (i = 0; i < CQ13H_KILLERS; ++i) if (cq13h_kk[i] == k) return cq13h_kn[i]; return 0; }
static void cq13h_credit(uint32_t k)   /* k felled someone: one more on his tally */
{
    int i, free_i = -1, low_i = 0;
    if (k < 0x10000u || k == coop_first_char || k == coop_p2 || !coop_va_ok(k, 0x500u) || !(cq_soldier(k, 0) || cq_soldier(k, 1))) return;
    if (k == cq13h_e[0]) ++cq13h_kills[0];
    if (k == cq13h_e[1]) ++cq13h_kills[1];
    for (i = 0; i < CQ13H_KILLERS; ++i) {
        if (cq13h_kk[i] == k) { ++cq13h_kn[i]; return; }
        if (!cq13h_kk[i] && free_i < 0) free_i = i;
        if (cq13h_kn[i] < cq13h_kn[low_i]) low_i = i;
    }
    i = free_i >= 0 ? free_i : low_i;
    cq13h_kk[i] = k; cq13h_kn[i] = 1;
}
static void cq13h_watch(void)   /* everyone who fights: up -> down, and who did it */
{
    int i, j;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], role; int slot = -1, spare = -1, alive;
        if (e < 0x10000u || !coop_va_ok(e, 0x500u)) continue;
        role = MEM32(e + 0x114u);
        if (e != coop_first_char && e != coop_p2 && role != 2u && role != 3u && role != 23u) continue;
        alive = cq_alive(e);
        for (j = 0; j < CQ13H_SEEN; ++j) {
            if (cq13h_seen[j] == e) { slot = j; break; }
            if (spare < 0 && (!cq13h_seen[j] || !cq13h_up[j])) spare = j;
        }
        if (alive) {
            if (slot < 0 && spare >= 0) slot = spare;
            if (slot >= 0) { cq13h_seen[slot] = e; cq13h_up[slot] = 1; }
            continue;
        }
        if (slot < 0 || !cq13h_up[slot]) continue;
        cq13h_up[slot] = 0;
        if ((int32_t)MEM32(e + 0x2FCu) <= 0) cq13h_credit(MEM32(e + 0x4BCu));
    }
}
static int cq13h_real_lurtz(void)
{
    int i;
    for (i = 0; i < coop_nchars; ++i) if (coop_is_lurtz(coop_chars[i]) && cq_alive(coop_chars[i])) return 1;
    return 0;
}
#include "versus_cqphase.inc"   /* (CQPHASE) */
static void cq13h_frame(uint32_t now)
{
    char t[64]; int s, i, pv, foe, old = getenv("TT_VS_OLDCQ14G") != NULL;
    if (!cq13h_on()) return;
    cq13h_sync(now);
    if (cq29_winner || vs_state != 0) return;
    pv = cq_player_villain() ? 1 : 0; foe = cq9k_foe();   /* (foe: player 1's foes as cq_soldier's side) */
    if ((int32_t)(now - cq13h_scan) >= 0) { cq13h_scan = now + 200u; cq13h_watch(); }
    for (s = 0; s < 2; ++s) {
        uint32_t c = cq13h_e[s];
        if (c) {
            if (!coop_va_ok(c, 0x500u)) { cq13h_e[s] = 0; cq13h_mx0[s] = 0; cq13h_rec[s] = 0; cq13h_next[s] = now + 60000u; continue; }
            if (!a9id_old()) {   /* (A9ID) the title is bound to this instance: if the address now belongs to another actor
                 * (reused), or he switched sides, drop the stale title instead of naming/crediting the wrong actor */
                extern uint32_t tt_actor_rec(uint32_t e);
                uint32_t rec_now = tt_actor_rec(c);
                /* (review) cq_soldier() needs cq_alive(): a dead captain is not a side change -- the death branch below must
                 * still credit him and take the reinforcement. tt_actor_rec() is 0 once his record left its 256-entry ring:
                 * unknown, not "replaced" */
                int side_change = cq_alive(c) && !cq_soldier(c, s), replaced = cq13h_rec[s] != 0 && rec_now != 0 && rec_now != cq13h_rec[s];
                if (side_change || replaced) {
                    if (getenv("TT_VS_A9IDLOG") && a9id_n_drop++ < 60)
                        tt_dbg("[A9ID] drop side %d player %s actor %08X gen %u key %08X native '%s' title '%s' reason %s\n",
                            s, s == foe ? "foe" : "own", c, cq13h_gen[s], cq13h_key[s], coop_nm(c), cq13h_name(s),
                            side_change ? "side-change" : "actor-replaced");
                    cq13h_e[s] = 0; cq13h_mx0[s] = 0; cq13h_rec[s] = 0; cq13h_next[s] = now + 5000u; continue;
                }
            }
            if (!cq_alive(c) && (old || (int32_t)MEM32(c + 0x2FCu) <= 0 || (MEM32(c + 0x110u) & 0x200000u))) {
                uint32_t k = MEM32(c + 0x4BCu);
                int slain = (int32_t)MEM32(c + 0x2FCu) <= 0, mine = slain && k == coop_first_char, add = 0;
                if (slain && s == foe) {   /* theirs: our tickets */
                    add = cq9_add(pv, mine ? 5 : 3);
                    if (mine) cq_earn_merit(2);
                    if (add > 0) snprintf(t, sizeof t, tt_mode_text("%s IS SLAIN! +%d TICKETS", "%s HA CAIDO! +%d REFUERZOS"), cq13h_name(s), add);
                    else snprintf(t, sizeof t, tt_mode_text("%s IS SLAIN!", "%s HA CAIDO!"), cq13h_name(s));
                    vs_notice_post(t, 2400u, mine, 0xFF40FF80u, 1);   /* (green, ABGR) */
                } else if (slain) {   /* ours: their tickets */
                    add = cq9_add(!pv, 3);
                    snprintf(t, sizeof t, tt_mode_text("THEY SLEW %s", "HAN MATADO A %s"), cq13h_name(s));
                    vs_notice_post(t, 2000u, 0, 0xFF3030FFu, 1);   /* (red) */
                }
                ++cq13h_falls;
                tt_dbg("[CQ13H] %s %08X %s t %u, %d kills as hero, +%d tickets to the other side\n", cq13h_name(s), c,
                    slain ? (mine ? "slain by player 1" : "slain") : "gone", now - cq44_start, cq13h_kills[s], add);
                if (old) { cq13h_e[s] = 0; cq13h_mx0[s] = 0; cq13h_kills[s] = 0; }
                else {
                    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14G] t %u reset hero %08X max hp %d -> %d\n",
                        now, c, (int32_t)MEM32(c + 0x300u), cq13h_mx0[s]);
                    cq13h_restore(s);
                }
                cq13h_next[s] = now + 60000u;
                continue;
            }
            if (s != foe && cq_promoted) {   /* player 1 rose: he is his side's hero now */
                cq13h_restore(s); cq13h_next[s] = now + 60000u;
                tt_dbg("[CQ13H] %s stands down: player 1 is the hero\n", cq13h_name(s));
            }
            continue;
        }
        if ((int32_t)(now - cq13h_next[s]) < 0) continue;
        if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 45000u) continue;   /* (not with the match about to end) */
        if (s != foe && cq_promoted) { cq13h_next[s] = now + 5000u; continue; }
        if (cqph_act() >= 0 && !cqph_early[s] && (cqph_act() < 2 || cqph_act() == 4)) continue;   /* (CQPHASE) not before the champions' act, nobody new in the last */
        if (s == 0 && cq13h_real_lurtz() && !(cqph_act() >= 0 && !cqph_rel)) { cq13h_next[s] = now + 5000u; continue; }
        {
            uint32_t best = 0; int bk = cqph_act() >= 0 ? -1 : 1; int32_t bh = 0;   /* (CQPHASE) no kills needed in his act */
            for (i = 0; i < coop_nchars; ++i) {
                uint32_t e = coop_chars[i]; int k; int32_t mx, hp;
                if (!cq_soldier(e, s) || cq_party_actor(e) || cq_hole_companion(e) || cq_hole_troll(e) || coop_is_lurtz(e)
                    || coop_boss_kind(e) || cq10q_taken(e)) continue;
                mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
                if (mx <= 0 || mx > 50000) continue;
                k = cq13h_tally(e);
                if (k > bk || (k == bk && best && hp > bh)) { best = e; bk = k; bh = hp; }
            }
            if (!best || (bk < 2 && cqph_act() < 0)) { cq13h_next[s] = now + 5000u; continue; }   /* (nobody with 2 kills yet: again in 5 s) */
            cqph_early[s] = 0;
            cq13h_e[s] = best; cq13h_t[s] = now | 1u; cq13h_mx0[s] = (int32_t)MEM32(best + 0x300u); cq13h_kills[s] = 0;
            cq13h_look(s, best);   /* (G4A) */
            { extern uint32_t tt_actor_rec(uint32_t e); cq13h_gen[s]++; cq13h_rec[s] = tt_actor_rec(best);   /* (A9ID) bind the
                title to this instance: actor + generation */
              if (getenv("TT_VS_A9IDLOG") && a9id_n_look++ < 60)
                  tt_dbg("[A9ID] rise side %d player %s actor %08X gen %u key %08X native '%s' title '%s' reason ascended\n",
                      s, s == foe ? "foe" : "own", best, cq13h_gen[s], cq13h_key[s], coop_nm(best), cq13h_name(s)); }
            MEM32(best + 0x300u) = (uint32_t)(cq13h_mx0[s] * CQ13H_MUL);
            { int32_t hp = (int32_t)MEM32(best + 0x2FCu) + cq13h_mx0[s] * (CQ13H_MUL - 1);
              MEM32(best + 0x2FCu) = (uint32_t)(hp > cq13h_mx0[s] * CQ13H_MUL ? cq13h_mx0[s] * CQ13H_MUL : hp); }
            ++cq13h_rises;
            if (s == foe) snprintf(t, sizeof t, tt_mode_text("ENEMY HERO: %s! SLAY HIM +5", "HEROE ENEMIGO: %s! MATALO +5"), cq13h_name(s));
            else snprintf(t, sizeof t, tt_mode_text("%s FIGHTS AT YOUR SIDE", "%s LUCHA A TU LADO"), cq13h_name(s));
            vs_notice_post(t, 2600u, s == foe, s == foe ? 0xFF40C0FFu : 0xFF80FF80u, 1);   /* (gold / green) */
            if (!getenv("TT_VS_OLDCQ19J") && s==cq9k_foe())
                tt_dbg("[CQ19J] captain %08X max %u x6\n",best,MEM32(best+0x300u));
            tt_dbg("[CQ13H] %s rises: %08X (%s) t %u, %d kills, health %d x%d\n", cq13h_name(s), best, coop_nm(best), now - cq44_start, bk, cq13h_mx0[s], CQ13H_MUL);
        }
    }
}
static int cq13h_damage(uint32_t victim, uint32_t source, int d)   /* the hero's blows x1.5 */
{
    uint32_t a = source; int64_t r;
    if (!getenv("TT_VS_OLDCQ19J") && source && (source==cq19_guard[0] || source==cq19_guard[1]) &&
        (int32_t)(cq19_guard_until-coop_now())>0 && d>0 && d<100000) d+=d/2;
    if (d <= 0 || !cq13h_on() || cq13h_epoch != cq44_start || cq29_winner || (!cq13h_e[0] && !cq13h_e[1])) return d;
    if (a && a != cq13h_e[0] && a != cq13h_e[1] && coop_va_ok(a, 0x120u) && !cq_soldier(a, 0) && !cq_soldier(a, 1)
        && a != coop_first_char && a != coop_p2) a = MEM32(a + 0x11Cu);   /* (an arrow: its archer) */
    if (!a || (a != cq13h_e[0] && a != cq13h_e[1]) || victim == a) return d;
    r = (int64_t)d * 3 / 2; if (r <= d) r = d + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static int c35d_hero_blow(uint32_t victim, uint32_t source, int d)   /* (C35D) a hero fells a soldier in 2 blows */
{
    extern int coop_is_lurtz(uint32_t e);
    uint32_t a = source; int32_t mx, need; int hero;
    if (d <= 0 || getenv("TT_VS_OLDC35D") || !cq43_solo() || cq29_winner || !coop_va_ok(victim, 0x500u)) return d;
    if (a && a != coop_first_char && coop_va_ok(a, 0x120u) && !cq_soldier(a, 0) && !cq_soldier(a, 1) && !coop_is_lurtz(a))
        a = MEM32(a + 0x11Cu);   /* (an arrow: its archer) */
    if (!a || a == victim || !coop_va_ok(a, 0x500u)) return d;
    hero = (a == coop_first_char && cq_promoted) || a == cq13h_e[0] || a == cq13h_e[1] || coop_is_lurtz(a);
    if (!hero || victim == coop_first_char || victim == coop_p2 || victim == cq13h_e[0] || victim == cq13h_e[1] || coop_is_lurtz(victim)
        || !(cq_soldier(victim, 0) || cq_soldier(victim, 1)) || coop_boss_kind(victim)) return d;
    mx = (int32_t)MEM32(victim + 0x300u);
    if (mx <= 0 || mx > 50000) return d;
    need = mx / 2 + 1;
    if (d >= need) return d;
    { static int n; if (n++ < 12) tt_dbg("[C35D] hero %08X '%s' on soldier %08X: %d -> %d (max %d)\n", a, coop_nm(a), victim, d, need, mx); }
    return need;
}
static void cq13h_draw(uint32_t tmpl)   /* the hero's name over his head: gold for theirs, green for ours */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el[2], bar[2];
    int s, foe; uint32_t now = coop_now();
    if (!cq13h_on() || cq13h_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    foe = cq9k_foe();
    for (s = 0; s < 2; ++s) {
        float pm[5], kk, fx, fy, dx, dy; uint32_t c = cq13h_e[s];
        if (!c || c==cq19_marked || !cq_alive(c) || !cq_alive(coop_first_char)) continue;
        if (!a9id_old()) {   /* (A9ID) do not draw a stale title: cq13h_frame drops it the same tick, this covers any lag */
            extern uint32_t tt_actor_rec(uint32_t e);
            uint32_t rn = tt_actor_rec(c);
            if (!cq_soldier(c, s) || (cq13h_rec[s] && rn && rn != cq13h_rec[s])) continue;
        }
        dx = MEMF(c + 0xF0) - MEMF(coop_first_char + 0xF0); dy = MEMF(c + 0xF4) - MEMF(coop_first_char + 0xF4);
        if (dx * dx + dy * dy > 90.0f * 90.0f) continue;   /* (near enough to matter) */
        if (!el[s]) el[s] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el[s]) continue;
        if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) continue;
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
        if (!(fx >= 50.0f && fx <= 590.0f && fy >= 100.0f && fy <= 460.0f)) continue;
        cq_hud_wtext(el[s], tmpl, (int)fx - 60, (int)fy - 14, 120, 28,
            s == foe ? ((now / 300u) & 1u ? 0xFF40C0FFu : 0xA040C0FFu) : 0xFF80FF80u, cq13h_name(s));
        if (!getenv("TT_VS_OLDC35D")) {   /* (C35D) his health bar under the name */
            int32_t hp = (int32_t)MEM32(c + 0x2FCu), mx = (int32_t)MEM32(c + 0x300u); int w;
            if (!bar[s]) bar[s] = xbox_ContiguousAlloc(2u * 0xDCu, 16u);
            if (bar[s] && mx > 0 && hp > 0 && !rev4a_hide((int)fx - 40, (int)fy + 14, 80, 5)) {
                w = (int)((int64_t)(hp > mx ? mx : hp) * 78 / mx); if (w < 1) w = 1;
                cq_hud_bar(bar[s], (int)fx - 40, (int)fy + 14, 80, 6, 0xC0101010u);
                cq_hud_bar(bar[s] + 0xDCu, (int)fx - 39, (int)fy + 15, w, 4, s == foe ? 0xFF2020E0u : 0xFF40D040u);   /* (ABGR: red / green) */
            }
        }
    }
}
/* (CQ10L) the enemy horn blower: a foe with a war horn and his seconds over him; alive 20 s he sounds it -- the foes hit
   player 1 25 % harder for 15 s and their side gets 3 tickets. Kill him first */
#define CQ10L_FUSE 20000u
#define CQ10L_RAGE 15000u
static int cq10l_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10L"); }
static void cq10l_sync(uint32_t now)
{
    if (cq10l_epoch == cq44_start) return;
    cq10l_epoch = cq44_start; cq10l_e = 0; cq10l_t0 = cq10l_until = 0; cq10l_next = now + 150000u;   /* (the first: 2.5 min in) */
    cq10l_n = cq10l_slain = cq10l_blown = cq10l_mine = 0;
}
static int cq10l_damage(uint32_t victim, uint32_t source, int damage)
{
    int64_t r;
    (void)source;
    if (damage <= 0 || victim != coop_first_char || !cq10l_on() || cq10l_epoch != cq44_start || !cq10l_until
        || (int32_t)(cq10l_until - coop_now()) <= 0 || cq29_winner || vs_state != 0) return damage;
    r = (int64_t)damage * 125 / 100; if (r <= damage) r = damage + 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
static void cq10l_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    char t[48]; int pv = cq_player_villain() ? 1 : 0, enemy = cq9k_foe(), i, add;
    if (!cq10l_on()) return;
    cq10l_sync(now);
    if (cq29_winner || vs_state != 0) { cq10l_e = 0; cq10l_until = 0; return; }
    if (cq10l_until && (int32_t)(now - cq10l_until) >= 0) {
        cq10l_until = 0;
        vs_notice_post(tt_mode_text("THE HORN FADES", "EL CUERNO CALLA"), 1000u, 0, 0xFF909090u, 1);   /* (grey) */
    }
    if (cq10l_e) {
        uint32_t c = cq10l_e;
        if (!coop_va_ok(c, 0x500u)) { cq10l_e = 0; cq10l_next = now + 90000u; return; }
        if (!cq_alive(c)) {
            int slain = (int32_t)MEM32(c + 0x2FCu) <= 0, mine = slain && MEM32(c + 0x4BCu) == coop_first_char;
            cq10l_e = 0; cq10l_next = now + 90000u;
            if (slain) {
                ++cq10l_slain;
                add = cq9_add(pv, mine ? 4 : 2);
                if (mine) { cq_earn_merit(1); ++cq10l_mine; }   /* (CQ10M) */
                if (add > 0) snprintf(t, sizeof t, tt_mode_text("HORN SILENCED! +%d TICKETS", "CORNETA ACALLADO! +%d REFUERZOS"), add);
                else snprintf(t, sizeof t, "%s", tt_mode_text("HORN SILENCED!", "CORNETA ACALLADO!"));
                vs_notice_post(t, 1800u, mine, 0xFF40FF80u, 1);   /* (green) */
            }
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10L] blower %08X %s t %u after %u ms\n", c, slain ? (mine ? "slain by player 1" : "slain") : "gone", now - cq44_start, now - cq10l_t0);
            return;
        }
        if (now - cq10l_t0 < CQ10L_FUSE) return;
        cq10l_e = 0; cq10l_next = now + 90000u; ++cq10l_blown; cq10l_until = (now + CQ10L_RAGE) | 1u;
        add = cq9_add(!pv, 3);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("THE HORN SOUNDS! THEY HIT HARDER, +%d", "SUENA EL CUERNO! PEGAN MAS, ENEMIGO +%d"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("THE HORN SOUNDS! THEY HIT HARDER", "SUENA EL CUERNO! PEGAN MAS FUERTE"));
        vs_notice_post(t, 2400u, 1, 0xFF3030FFu, 1);   /* (red) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10L] horn sounded t %u enemy +%d (h %d v %d)\n", now - cq44_start, add, cq29_tickets[0], cq29_tickets[1]);
        return;
    }
    if (cq10l_until || (int32_t)(now - cq10l_next) < 0 || !cq_alive(coop_first_char) || coop_down[0] || vs_fell[0]) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 50000u) return;   /* (not near the end, nor in overtime) */
    if (cqdir_wait(now, 0)) { cq10l_next = now + 10000u; return; }   /* (CQ10G) */
    {
        uint32_t best = 0; float bd = 1e9f;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, d2;
            if (!cq_soldier(e, enemy) || coop_is_lurtz(e) || coop_boss_kind(e) || e == cq9b_cap || cq10q_taken(e) || !cq_alive(e)) continue;   /* (CQ10Q) */
            dx = MEMF(e + 0xF0) - MEMF(coop_first_char + 0xF0); dy = MEMF(e + 0xF4) - MEMF(coop_first_char + 0xF4);
            d2 = dx * dx + dy * dy;
            if (d2 < 12.0f * 12.0f || d2 > 45.0f * 45.0f) continue;
            if (d2 < bd) { bd = d2; best = e; }
        }
        if (!best) { cq10l_next = now + 6000u; return; }   /* (nobody fit: again in 6 s) */
        cq10l_e = best; cq10l_t0 = now | 1u; ++cq10l_n; cqdir_mark(now);
        vs_notice_post(tt_mode_text("HORN BLOWER! SLAY HIM BEFORE HE SOUNDS IT", "CORNETA ENEMIGO! MATALO ANTES DE QUE TOQUE"), 2600u, 1, 0xFF40A0FFu, 1);   /* (orange) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10L] blower %08X t %u at %.1f u n %d\n", best, now - cq44_start, sqrtf(bd), cq10l_n);
    }
}
static void cq10l_draw(uint32_t tmpl)   /* "CORNETA n" over his head, orange; at the screen's edge when out of sight */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy; uint32_t c = cq10l_e, now = coop_now(), left; char t[32];
    if (!cq10l_on() || !c || cq10l_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !coop_va_ok(c, 0x500u) || !cq_alive(c)) return;
    left = now - cq10l_t0 < CQ10L_FUSE ? (CQ10L_FUSE - (now - cq10l_t0) + 999u) / 1000u : 0u;
    if (left <= 5u && ((now / 200u) & 1u)) return;   /* (about to sound) */
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    fx = fx < 80.0f ? 80.0f : fx > 560.0f ? 560.0f : fx;
    fy = fy < 110.0f ? 110.0f : fy > 440.0f ? 440.0f : fy;
    snprintf(t, sizeof t, tt_mode_text("HORN %u", "CORNETA %u"), left);
    cq_hud_wtext(el, tmpl, (int)fx - 70, (int)fy - 14, 140, 28, 0xFF40A0FFu, t);
}
/* (CQ10N) the wounded ally (Battlefront's revive): an allied soldier near player 1, low on health, marked for 25 s; he
   takes half damage while marked. Player 1 by him for 2.5 s in all heals him to full: +2 tickets and a merit */
#define CQ10N_TIME 25000u
#define CQ10N_NEED 2500u
#define CQ10N_R 4.0f
static int cq10n_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10N"); }
static void cq10n_sync(uint32_t now)
{
    if (cq10n_epoch == cq44_start) return;
    cq10n_epoch = cq44_start; cq10n_e = 0; cq10n_t0 = cq10n_held = cq10n_last = 0; cq10n_next = now + 100000u;   /* (the first: 100 s in) */
    cq10n_n = cq10n_mine = cq10n_lost = 0;
}
static int cq10n_damage(uint32_t victim, uint32_t source, int damage)   /* (the wounded one takes half: time to reach him) */
{
    (void)source;
    if (damage <= 1 || !cq10n_e || victim != cq10n_e || !cq10n_on() || cq10n_epoch != cq44_start) return damage;
    return damage / 2;
}
static void cq10n_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    char t[48]; int pv = cq_player_villain() ? 1 : 0, mine = !cq9k_foe(), i, add; uint32_t p1 = coop_first_char;
    if (!cq10n_on()) return;
    cq10n_sync(now);
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq10n_e = 0; return; }
    if (cq10n_e) {
        uint32_t c = cq10n_e, dt = cq10n_last ? now - cq10n_last : 0u; float dx, dy, dz; int32_t mx;
        cq10n_last = now;
        if (!coop_va_ok(c, 0x500u) || !cq_alive(c) || (int32_t)MEM32(c + 0x2FCu) <= 0) {
            cq10n_e = 0; cq10n_next = now + 75000u; ++cq10n_lost;
            vs_notice_post(tt_mode_text("THE WOUNDED ALLY FELL", "EL ALIADO HERIDO HA CAIDO"), 1200u, 0, 0xFF909090u, 1);   /* (grey) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10N] wounded %08X fell t %u held %u ms\n", c, now - cq44_start, cq10n_held);
            return;
        }
        if (now - cq10n_t0 >= CQ10N_TIME) {
            cq10n_e = 0; cq10n_next = now + 75000u; ++cq10n_lost;
            vs_notice_post(tt_mode_text("TOO LATE FOR THE WOUNDED", "NO LLEGASTE A TIEMPO AL HERIDO"), 1200u, 0, 0xFF909090u, 1);   /* (grey) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10N] wounded %08X timed out t %u held %u ms\n", c, now - cq44_start, cq10n_held);
            return;
        }
        if (!cq_alive(p1) || coop_down[0] || vs_fell[0]) return;
        dx = MEMF(c + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(c + 0xF4) - MEMF(p1 + 0xF4); dz = MEMF(c + 0xF8) - MEMF(p1 + 0xF8);
        if (dx * dx + dy * dy <= CQ10N_R * CQ10N_R && dz * dz <= 36.0f && dt < 500u) cq10n_held += dt;
        if (cq10n_held < CQ10N_NEED) return;
        mx = (int32_t)MEM32(c + 0x300u);
        if (mx > 0 && mx <= 100000) MEM32(c + 0x2FCu) = (uint32_t)mx;
        cq10n_e = 0; cq10n_next = now + 75000u; ++cq10n_mine; cq_earn_merit(1);
        add = cq9_add(pv, 2);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("ALLY SAVED! +%d TICKETS", "ALIADO SALVADO! +%d REFUERZOS"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("ALLY SAVED!", "ALIADO SALVADO!"));
        vs_notice_post(t, 1800u, 1, 0xFF40FF80u, 1);   /* (green) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10N] wounded %08X saved t %u after %u ms add %d (h %d v %d)\n", c, now - cq44_start, now - cq10n_t0, add, cq29_tickets[0], cq29_tickets[1]);
        return;
    }
    if ((int32_t)(now - cq10n_next) < 0 || !cq_alive(p1) || coop_down[0] || vs_fell[0]) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 40000u) return;   /* (not near the end, nor in overtime) */
    if (cqdir_wait(now, 0)) { cq10n_next = now + 10000u; return; }   /* (CQ10G) */
    {
        uint32_t best = 0; float bd = 1e9f;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, dz, d2; int32_t mx, hp;
            if (!cq_soldier(e, mine) || coop_is_lurtz(e) || coop_boss_kind(e) || !cq_alive(e)) continue;
            mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
            if (mx <= 0 || mx > 100000 || hp <= 0 || (int64_t)hp * 100 > (int64_t)mx * 45) continue;
            dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4); dz = MEMF(e + 0xF8) - MEMF(p1 + 0xF8);
            d2 = dx * dx + dy * dy;
            if (d2 < 8.0f * 8.0f || d2 > 35.0f * 35.0f || dz * dz > 144.0f) continue;
            if (d2 < bd) { bd = d2; best = e; }
        }
        if (!best) { cq10n_next = now + 8000u; return; }   /* (nobody hurt near: again in 8 s) */
        cq10n_e = best; cq10n_t0 = now | 1u; cq10n_held = 0; cq10n_last = now; ++cq10n_n; cqdir_mark(now);
        vs_notice_post(tt_mode_text("WOUNDED ALLY! STAND BY HIM TO SAVE HIM", "ALIADO HERIDO! VE A SU LADO PARA SALVARLO"), 2400u, 1, 0xFF40FF80u, 1);   /* (green) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10N] wounded %08X t %u at %.1f u n %d\n", best, now - cq44_start, sqrtf(bd), cq10n_n);
    }
}
static void cq10n_draw(uint32_t tmpl)   /* "HERIDO n" over him, green; "SALVANDO n%" while player 1 is by him; at the edge out of sight */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy, dx, dy; uint32_t c = cq10n_e, now = coop_now(), left, p1 = coop_first_char; char t[32];
    if (!cq10n_on() || !c || cq10n_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !coop_va_ok(c, 0x500u) || !cq_alive(c)) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    left = now - cq10n_t0 < CQ10N_TIME ? (CQ10N_TIME - (now - cq10n_t0) + 999u) / 1000u : 0u;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    fx = fx < 80.0f ? 80.0f : fx > 560.0f ? 560.0f : fx;
    fy = fy < 110.0f ? 110.0f : fy > 440.0f ? 440.0f : fy;
    dx = MEMF(c + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(c + 0xF4) - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy <= CQ10N_R * CQ10N_R) snprintf(t, sizeof t, tt_mode_text("SAVING %u%%", "SALVANDO %u%%"), cq10n_held * 100u / CQ10N_NEED);
    else snprintf(t, sizeof t, tt_mode_text("WOUNDED %u", "HERIDO %u"), left);
    cq_hud_wtext(el, tmpl, (int)fx - 70, (int)fy - 14, 140, 28, left <= 5u && ((now / 200u) & 1u) ? 0xFF909090u : 0xFF40FF80u, t);   /* (green; grey blinks at the end) */
}
/* (CQ10O) the enemy healer (F10O's shaman): every 2 s he heals the foes round him -- a target to reach first */
#define CQ10O_R 10.0f
#define CQ10O_TICK 2000u
#define CQ10O_LIFE 90000u
static int cq10o_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10O"); }
static void cq10o_sync(uint32_t now)
{
    if (cq10o_epoch == cq44_start) return;
    cq10o_epoch = cq44_start; cq10o_e = 0; cq10o_t0 = cq10o_tick = cq10o_glow = 0; cq10o_next = now + 200000u;   /* (the first: 200 s in) */
    cq10o_n = cq10o_slain = cq10o_heals = 0;
}
static void cq10o_heal(uint32_t now, int enemy)
{
    uint32_t c = cq10o_e; int i, n = 0; float x0 = MEMF(c + 0xF0), y0 = MEMF(c + 0xF4), z0 = MEMF(c + 0xF8);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz; int32_t mx, hp, add;
        if (e == c || !cq_soldier(e, enemy) || coop_boss_kind(e) || !cq_alive(e)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
        if (dx * dx + dy * dy > CQ10O_R * CQ10O_R || dz * dz > 36.0f) continue;
        mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
        if (mx <= 0 || mx > 100000 || hp <= 0 || hp >= mx) continue;
        add = mx / 10; if (add < 1) add = 1;
        MEM32(e + 0x2FCu) = (uint32_t)(hp + add > mx ? mx : hp + add); ++n;
    }
    if (!n) return;
    cq10o_heals += n; cq10o_glow = (now + 600u) | 1u;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10O] healer %08X healed %d t %u\n", c, n, now - cq44_start);
}
static void cq10o_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    char t[48]; int pv = cq_player_villain() ? 1 : 0, enemy = cq9k_foe(), i, add; uint32_t p1 = coop_first_char;
    if (!cq10o_on()) return;
    cq10o_sync(now);
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq10o_e = 0; return; }
    if (cq10o_e) {
        uint32_t c = cq10o_e;
        if (!coop_va_ok(c, 0x500u)) { cq10o_e = 0; cq10o_next = now + 100000u; return; }
        if (!cq_alive(c)) {
            int slain = (int32_t)MEM32(c + 0x2FCu) <= 0, mine = slain && MEM32(c + 0x4BCu) == p1;
            cq10o_e = 0; cq10o_next = now + 100000u;
            if (slain) {
                ++cq10o_slain;
                add = cq9_add(pv, mine ? 3 : 1);
                if (mine) cq_earn_merit(1);
                if (add > 0) snprintf(t, sizeof t, pv ? tt_mode_text("HEALER SLAIN! +%d TICKETS", "CURANDERO ABATIDO! +%d REFUERZOS")
                    : tt_mode_text("SHAMAN SLAIN! +%d TICKETS", "CHAMAN ABATIDO! +%d REFUERZOS"), add);
                else snprintf(t, sizeof t, "%s", pv ? tt_mode_text("HEALER SLAIN!", "CURANDERO ABATIDO!") : tt_mode_text("SHAMAN SLAIN!", "CHAMAN ABATIDO!"));
                vs_notice_post(t, 1800u, mine, 0xFF40FF80u, 1);   /* (green) */
            }
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10O] healer %08X %s t %u after %u ms, %d heals\n", c, slain ? (mine ? "slain by player 1" : "slain") : "gone", now - cq44_start, now - cq10o_t0, cq10o_heals);
            return;
        }
        if (now - cq10o_t0 >= CQ10O_LIFE) {
            cq10o_e = 0; cq10o_next = now + 100000u;
            vs_notice_post(pv ? tt_mode_text("THE HEALER WITHDRAWS", "EL CURANDERO SE RETIRA") : tt_mode_text("THE SHAMAN WITHDRAWS", "EL CHAMAN SE RETIRA"), 1000u, 0, 0xFF909090u, 1);   /* (grey) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10O] healer %08X withdrew t %u, %d heals\n", c, now - cq44_start, cq10o_heals);
            return;
        }
        if ((int32_t)(now - cq10o_tick) >= 0) { cq10o_tick = now + CQ10O_TICK; cq10o_heal(now, enemy); }
        return;
    }
    if ((int32_t)(now - cq10o_next) < 0 || !cq_alive(p1) || coop_down[0] || vs_fell[0]) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 50000u) return;   /* (not near the end, nor in overtime) */
    if (cqdir_wait(now, 0)) { cq10o_next = now + 10000u; return; }   /* (CQ10G) */
    {
        uint32_t best = 0; float bd = 1e9f;
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, d2;
            if (!cq_soldier(e, enemy) || coop_is_lurtz(e) || coop_boss_kind(e) || e == cq9b_cap || e == cq10l_e || cq10q_taken(e) || !cq_alive(e)) continue;   /* (CQ10Q) */
            dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4);
            d2 = dx * dx + dy * dy;
            if (d2 < 15.0f * 15.0f || d2 > 45.0f * 45.0f) continue;
            if (d2 < bd) { bd = d2; best = e; }
        }
        if (!best) { cq10o_next = now + 8000u; return; }   /* (nobody fit: again in 8 s) */
        cq10o_e = best; cq10o_t0 = now | 1u; cq10o_tick = now + CQ10O_TICK; cq10o_heals = 0; ++cq10o_n; cqdir_mark(now);
        vs_notice_post(pv ? tt_mode_text("ROHAN HEALER! KILL HIM FIRST", "CURANDERO DE ROHAN! MATALO PRIMERO")
            : tt_mode_text("ORC SHAMAN! KILL HIM FIRST", "CHAMAN ORCO! MATALO PRIMERO"), 2400u, 1, 0xFFFF60C0u, 1);   /* (purple) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10O] healer %08X t %u at %.1f u n %d\n", best, now - cq44_start, sqrtf(bd), cq10o_n);
    }
}
static void cq10o_draw(uint32_t tmpl)   /* "CHAMAN" over him, purple (pale while he heals); at the screen's edge out of sight */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy; uint32_t c = cq10o_e, now = coop_now();
    if (!cq10o_on() || !c || cq10o_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !coop_va_ok(c, 0x500u) || !cq_alive(c)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    fx = fx < 80.0f ? 80.0f : fx > 560.0f ? 560.0f : fx;
    fy = fy < 110.0f ? 110.0f : fy > 440.0f ? 440.0f : fy;
    cq_hud_wtext(el, tmpl, (int)fx - 70, (int)fy - 14, 140, 28, cq10o_glow && (int32_t)(cq10o_glow - now) > 0 ? 0xFFFFC0FFu : 0xFFFF60C0u,
        cq_player_villain() ? tt_mode_text("HEALER", "CURANDERO") : tt_mode_text("SHAMAN", "CHAMAN"));
}
/* (CQ10P) the enemy veteran: the foe who slays 3 of ours is marked, tougher, and worth tickets */
#define CQ10P_SEEN 96
#define CQ10P_KILLERS 16
#define CQ10P_LIFE 120000u
static uint32_t cq10p_seen[CQ10P_SEEN]; static unsigned char cq10p_up[CQ10P_SEEN];
static uint32_t cq10p_kk[CQ10P_KILLERS]; static int cq10p_kn[CQ10P_KILLERS];
static int cq10p_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10P"); }
static void cq10p_sync(uint32_t now)
{
    if (cq10p_epoch == cq44_start) return;
    cq10p_epoch = cq44_start; cq10p_e = 0; cq10p_t0 = cq10p_scan = 0; cq10p_mx0 = 0; cq10p_next = now + 90000u;   /* (the first: 90 s in) */
    cq10p_vk = cq10p_n = cq10p_mine = 0;
    memset(cq10p_seen, 0, sizeof cq10p_seen); memset(cq10p_up, 0, sizeof cq10p_up);
    memset(cq10p_kk, 0, sizeof cq10p_kk); memset(cq10p_kn, 0, sizeof cq10p_kn);
}
static void cq10p_restore(void)   /* his health as before */
{
    uint32_t c = cq10p_e;
    if (c && coop_va_ok(c, 0x500u) && cq10p_mx0 > 0) {
        int32_t hp = (int32_t)MEM32(c + 0x2FCu);
        MEM32(c + 0x300u) = (uint32_t)cq10p_mx0;
        if (hp > cq10p_mx0) MEM32(c + 0x2FCu) = (uint32_t)cq10p_mx0;
    }
    cq10p_e = 0; cq10p_mx0 = 0;
}
static void cq10p_credit(uint32_t k, int enemy)   /* one of ours fell to k */
{
    int i, free_i = -1, low_i = 0;
    if (k < 0x10000u || !coop_va_ok(k, 0x500u) || !cq_soldier(k, enemy) || !cq_alive(k)) return;
    if (k == cq10p_e) {   /* the veteran's tally grows; a quarter of his health back */
        int32_t mx = (int32_t)MEM32(k + 0x300u), hp = (int32_t)MEM32(k + 0x2FCu);
        ++cq10p_vk;
        if (mx > 0 && mx <= 150000 && hp > 0) MEM32(k + 0x2FCu) = (uint32_t)(hp + mx / 4 > mx ? mx : hp + mx / 4);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10P] veteran %08X slew another: %d\n", k, cq10p_vk);
        return;
    }
    for (i = 0; i < CQ10P_KILLERS; ++i) {
        if (cq10p_kk[i] == k) { ++cq10p_kn[i]; return; }
        if (!cq10p_kk[i] && free_i < 0) free_i = i;
        if (cq10p_kn[i] < cq10p_kn[low_i]) low_i = i;
    }
    i = free_i >= 0 ? free_i : low_i;
    cq10p_kk[i] = k; cq10p_kn[i] = 1;
}
static void cq10p_watch(int enemy)   /* our soldiers: up -> down, and who did it */
{
    int i, j, ally = !enemy;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; int slot = -1, spare = -1, alive;
        if (e < 0x10000u || e == coop_first_char || !cq_soldier(e, ally)) continue;
        alive = cq_alive(e);
        for (j = 0; j < CQ10P_SEEN; ++j) {
            if (cq10p_seen[j] == e) { slot = j; break; }
            if (spare < 0 && (!cq10p_seen[j] || !cq10p_up[j])) spare = j;
        }
        if (alive) {
            if (slot < 0 && spare >= 0) slot = spare;
            if (slot >= 0) { cq10p_seen[slot] = e; cq10p_up[slot] = 1; }
            continue;
        }
        if (slot < 0 || !cq10p_up[slot]) continue;
        cq10p_up[slot] = 0;
        if ((int32_t)MEM32(e + 0x2FCu) <= 0) cq10p_credit(MEM32(e + 0x4BCu), enemy);
    }
}
static void cq10p_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    char t[48]; int pv = cq_player_villain() ? 1 : 0, enemy = cq9k_foe(), i, add; uint32_t p1 = coop_first_char;
    if (!cq10p_on()) return;
    cq10p_sync(now);
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { if (cq10p_e) cq10p_restore(); return; }
    if ((int32_t)(now - cq10p_scan) >= 0) { cq10p_scan = now + 250u; cq10p_watch(enemy); }
    if (cq10p_e) {
        uint32_t c = cq10p_e;
        if (!coop_va_ok(c, 0x500u)) { cq10p_e = 0; cq10p_mx0 = 0; cq10p_next = now + 90000u; return; }
        if (!cq_alive(c)) {
            int slain = (int32_t)MEM32(c + 0x2FCu) <= 0, mine = slain && MEM32(c + 0x4BCu) == p1, bounty = cq10p_vk < 3 ? 3 : cq10p_vk > 6 ? 6 : cq10p_vk;
            cq10p_restore(); cq10p_next = now + 90000u;
            if (slain) {
                add = cq9_add(pv, mine ? bounty : 1);
                if (mine) { cq_earn_merit(1); ++cq10p_mine; }
                if (add > 0) snprintf(t, sizeof t, tt_mode_text("VETERAN SLAIN! +%d TICKETS", "VETERANO ABATIDO! +%d REFUERZOS"), add);
                else snprintf(t, sizeof t, "%s", tt_mode_text("VETERAN SLAIN!", "VETERANO ABATIDO!"));
                vs_notice_post(t, 1800u, mine, 0xFF40FF80u, 1);   /* (green) */
            }
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10P] veteran %08X %s t %u, tally %d\n", c, slain ? (mine ? "slain by player 1" : "slain") : "gone", now - cq44_start, cq10p_vk);
            return;
        }
        if (now - cq10p_t0 >= CQ10P_LIFE) {
            cq10p_restore(); cq10p_next = now + 90000u;
            vs_notice_post(tt_mode_text("THE VETERAN SLIPS AWAY", "EL VETERANO SE ESCABULLE"), 1000u, 0, 0xFF909090u, 1);   /* (grey) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10P] veteran %08X slipped away t %u, tally %d\n", c, now - cq44_start, cq10p_vk);
        }
        return;
    }
    if ((int32_t)(now - cq10p_next) < 0 || !cq_alive(p1) || coop_down[0] || vs_fell[0]) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 40000u) return;   /* (not near the end, nor in overtime) */
    {
        int bi = -1;
        for (i = 0; i < CQ10P_KILLERS; ++i) {
            uint32_t k = cq10p_kk[i];
            if (!k || cq10p_kn[i] < 3) continue;
            if (!coop_va_ok(k, 0x500u) || !cq_soldier(k, enemy) || !cq_alive(k) || coop_is_lurtz(k) || coop_boss_kind(k)
                || k == cq9b_cap || k == cq10l_e || k == cq10o_e) { cq10p_kk[i] = 0; cq10p_kn[i] = 0; continue; }
            if (bi < 0 || cq10p_kn[i] > cq10p_kn[bi]) bi = i;
        }
        if (bi < 0) return;
        if (cqdir_wait(now, 0)) { cq10p_next = now + 10000u; return; }   /* (CQ10G) */
        {
            uint32_t k = cq10p_kk[bi]; int32_t mx = (int32_t)MEM32(k + 0x300u);
            if (mx <= 0 || mx > 100000) { cq10p_kk[bi] = 0; cq10p_kn[bi] = 0; return; }
            cq10p_e = k; cq10p_t0 = now | 1u; cq10p_vk = cq10p_kn[bi]; cq10p_mx0 = mx; ++cq10p_n; cqdir_mark(now);
            cq10p_kk[bi] = 0; cq10p_kn[bi] = 0;
            MEM32(k + 0x300u) = (uint32_t)(mx + mx / 2); MEM32(k + 0x2FCu) = (uint32_t)(mx + mx / 2);
            snprintf(t, sizeof t, tt_mode_text("ENEMY VETERAN! HE SLEW %d OF OURS", "VETERANO ENEMIGO! YA LLEVA %d DE LOS NUESTROS"), cq10p_vk);
            vs_notice_post(t, 2400u, 1, 0xFF4060FFu, 1);   /* (red-orange) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10P] veteran %08X t %u tally %d health %d x1.5 n %d\n", k, now - cq44_start, cq10p_vk, mx, cq10p_n);
        }
    }
}
static void cq10p_draw(uint32_t tmpl)   /* "VETERANO n" over him, red-orange; at the screen's edge out of sight */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    char t[24]; float pm[5], kk, fx, fy; uint32_t c = cq10p_e, now = coop_now();
    if (!cq10p_on() || !c || cq10p_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !coop_va_ok(c, 0x500u) || !cq_alive(c)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    fx = fx < 80.0f ? 80.0f : fx > 560.0f ? 560.0f : fx;
    fy = fy < 110.0f ? 110.0f : fy > 440.0f ? 440.0f : fy;
    snprintf(t, sizeof t, tt_mode_text("VETERAN %d", "VETERANO %d"), cq10p_vk);
    cq_hud_wtext(el, tmpl, (int)fx - 70, (int)fy - 14, 140, 28, (now / 300u) & 1u ? 0xFF4060FFu : 0xA04060FFu, t);
}
/* (CQ10R) assists (Battlefront's assist points): a foe player 1 hurt who falls to an ally of ours within 8 s counts;
   every third pays a ticket and a merit */
#define CQ10R_SEEN 96
static uint32_t cq10r_e[CQ10R_SEEN], cq10r_hit[CQ10R_SEEN]; static int32_t cq10r_hp[CQ10R_SEEN];
static int cq10r_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10R"); }
static void cq10r_assist(uint32_t e, uint32_t k, uint32_t now)
{
    char t[48]; int add, pv = cq_player_villain() ? 1 : 0;
    ++cq10r_n;
    if (cq10r_n % 3) {
        snprintf(t, sizeof t, tt_mode_text("ASSIST %d/3", "ASISTENCIA %d/3"), cq10r_n % 3);
        vs_notice_post(t, 800u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    } else {
        add = cq9_add(pv, 1); cq_earn_merit(1); ++cq10r_paid;
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("3 ASSISTS: +%d TICKET", "3 ASISTENCIAS: +%d REFUERZO"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("3 ASSISTS: A MERIT", "3 ASISTENCIAS: UN MERITO"));
        vs_notice_post(t, 1300u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10R] assist %d on %08X, slain by %08X t %u, paid %d\n", cq10r_n, e, k, now - cq44_start, cq10r_paid);
}
static void cq10r_frame(uint32_t now)
{
    int i, j, enemy; uint32_t p1 = coop_first_char;
    if (!cq10r_on()) return;
    if (cq10r_epoch != cq44_start) {
        cq10r_epoch = cq44_start; cq10r_scan = 0; cq10r_n = cq10r_paid = 0;
        memset(cq10r_e, 0, sizeof cq10r_e); memset(cq10r_hit, 0, sizeof cq10r_hit); memset(cq10r_hp, 0, sizeof cq10r_hp);
    }
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if ((int32_t)(now - cq10r_scan) < 0) return;
    cq10r_scan = now + 200u;
    enemy = cq9k_foe();
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], k; int slot = -1, spare = -1; int32_t hp;
        if (e < 0x10000u || e == p1 || !coop_va_ok(e, 0x500u) || !cq_soldier(e, enemy)) continue;
        for (j = 0; j < CQ10R_SEEN; ++j) {
            if (cq10r_e[j] == e) { slot = j; break; }
            if (spare < 0 && !cq10r_e[j]) spare = j;
        }
        hp = (int32_t)MEM32(e + 0x2FCu); k = MEM32(e + 0x4BCu);
        if (slot < 0) {
            if (!cq_alive(e) || hp <= 0) continue;
            if (spare < 0) spare = (int)(cq10r_rr++ % CQ10R_SEEN);
            cq10r_e[spare] = e; cq10r_hp[spare] = hp; cq10r_hit[spare] = 0;
            continue;
        }
        if (hp < cq10r_hp[slot] && k == p1) cq10r_hit[slot] = now | 1u;   /* (player 1 hurt him) */
        if (!cq_alive(e) || hp <= 0) {
            if (hp <= 0 && cq10r_hit[slot] && now - cq10r_hit[slot] <= 8000u && k != p1
                && k >= 0x10000u && coop_va_ok(k, 0x500u) && cq_soldier(k, !enemy))
                cq10r_assist(e, k, now);
            cq10r_e[slot] = 0; cq10r_hit[slot] = 0;
            continue;
        }
        cq10r_hp[slot] = hp;
    }
}
/* (CQ10S) on the edge: player 1 at 20 % or less who climbs back over half or slays 2 foes within 20 s, alive,
   earns a ticket and a merit; and a warning when 4 foes close round him */
#define CQ10S_WIN 20000u
static uint32_t cq10s_who, cq10s_t, cq10s_paid_t, cq10s_ring_t, cq10s_scan; static int cq10s_st, cq10s_k0;
static int cq10s_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10S"); }
static void cq10s_pay(uint32_t now, int why)
{
    char t[48]; int add = cq9_add(cq_player_villain() ? 1 : 0, 1);
    cq_earn_merit(1); ++cq10s_n; cq10s_st = 2; cq10s_paid_t = now | 1u;
    if (add > 0) snprintf(t, sizeof t, tt_mode_text("CLOSE CALL! +%d TICKET", "POR LOS PELOS! +%d REFUERZO"), add);
    else snprintf(t, sizeof t, "%s", tt_mode_text("CLOSE CALL! A MERIT", "POR LOS PELOS! UN MERITO"));
    vs_notice_post(t, 1500u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10S] close call (%s) after %u ms t %u n %d add %d\n", why ? "kills" : "health", now - cq10s_t, now - cq44_start, cq10s_n, add);
}
static void cq10s_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int32_t hp, mx; int i, n = 0, enemy; float x0, y0, z0;
    if (!cq10s_on()) return;
    if (cq10s_epoch != cq44_start) { cq10s_epoch = cq44_start; cq10s_n = cq10s_st = 0; cq10s_who = 0; cq10s_paid_t = cq10s_ring_t = cq10s_scan = 0; }
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq10s_st = 0; return; }
    if (p1 != cq10s_who) { cq10s_who = p1; cq10s_st = 0; }   /* (a new body: start over) */
    hp = (int32_t)MEM32(p1 + 0x2FCu); mx = (int32_t)MEM32(p1 + 0x300u);
    if (!cq_alive(p1) || hp <= 0) { if (cq10s_st == 1 && getenv("TT_VS_CQLOG")) tt_dbg("[CQ10S] fell on the edge t %u\n", now - cq44_start); cq10s_st = 2; return; }
    if (mx > 0 && mx <= 100000) {
        if (cq10s_st == 2) { if (hp * 5 > mx * 2) cq10s_st = 0; }   /* (spent: ready again over 40 %) */
        else if (cq10s_st == 0) {
            if (hp * 5 <= mx && (!cq10s_paid_t || now - cq10s_paid_t > 60000u)) { cq10s_st = 1; cq10s_t = now; cq10s_k0 = cq9c_kills; }
        } else if (now - cq10s_t > CQ10S_WIN) cq10s_st = 2;
        else if (hp * 2 >= mx) cq10s_pay(now, 0);
        else if (cq9c_kills - cq10s_k0 >= 2) cq10s_pay(now, 1);
    }
    if ((int32_t)(now - cq10s_scan) < 0 || (cq10s_ring_t && now - cq10s_ring_t < 30000u)) return;
    cq10s_scan = now + 400u;
    enemy = cq9k_foe(); x0 = MEMF(p1 + 0xF0); y0 = MEMF(p1 + 0xF4); z0 = MEMF(p1 + 0xF8);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz;
        if (e < 0x10000u || e == p1 || !coop_va_ok(e, 0x500u) || !cq_soldier(e, enemy) || !cq_alive(e)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
        if (dx * dx + dy * dy <= 36.0f && dz * dz <= 16.0f) ++n;
    }
    if (n < 4) return;
    cq10s_ring_t = now | 1u;
    vs_notice_post(tt_mode_text("SURROUNDED! BREAK OUT!", "TE RODEAN! ABRETE PASO!"), 1300u, 0, 0xFF4060FFu, !getenv("TT_VS_OLDCQ10W"));   /* (red-orange; CQ10W forced) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10S] surrounded by %d t %u\n", n, now - cq44_start);
}
/* (CQ10T) the lead changes, called: by 3 tickets or more, 25 s apart at least */
static uint32_t cq10t_epoch, cq10t_said; static int cq10t_lead, cq10t_n;
static void cq10t_frame(uint32_t now)
{
    int pv, gap, lead; uint32_t t, left; char m[48];
    if (!cq43_solo() || getenv("TT_VS_OLDCQ10T")) return;
    if (cq10t_epoch != cq44_start) { cq10t_epoch = cq44_start; cq10t_lead = 0; cq10t_n = 0; cq10t_said = 0; }
    if (cq29_winner || vs_state != 0 || cq9_t0 <= 0) return;
    pv = cq_player_villain() ? 1 : 0;
    gap = cq29_tickets[pv] - cq29_tickets[!pv];
    lead = gap >= 3 ? 1 : gap <= -3 ? -1 : 0;
    if (!lead || lead == cq10t_lead) return;
    t = now - cq44_start;
    if (!cq10t_lead || t < 30000u) { cq10t_lead = lead; return; }   /* (the first lead: quiet) */
    if (cq10t_said && now - cq10t_said < 25000u) return;   /* (wait; it is said when it holds) */
    cq10t_lead = lead; cq10t_said = now | 1u; ++cq10t_n;
    left = cq_match_ms() > t ? cq_match_ms() - t : 0u;
    if (lead > 0) snprintf(m, sizeof m, "%s", left <= 120000u ? tt_mode_text("WE TAKE THE LEAD! HOLD ON", "VAMOS POR DELANTE! AGUANTAD")
        : tt_mode_text("WE TAKE THE LEAD!", "VAMOS POR DELANTE!"));
    else snprintf(m, sizeof m, "%s", left <= 120000u ? tt_mode_text("THE FOE LEADS! TAKE IT BACK", "EL ENEMIGO VA DELANTE! REMONTAD")
        : tt_mode_text("THE FOE TAKES THE LEAD!", "EL ENEMIGO SE PONE POR DELANTE!"));
    vs_notice_post(m, 1800u, 0, lead > 0 ? 0xFF40FF80u : 0xFF3030FFu, !getenv("TT_VS_OLDCQ10W"));   /* (green / red; CQ10W forced) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10T] lead %s t %u tickets %d vs %d changes %d\n", lead > 0 ? "ours" : "theirs", t, cq29_tickets[pv], cq29_tickets[!pv], cq10t_n);
}
/* (CQ10U) the capture's last seconds: one of ours falling (red), one almost ours (green) */
static uint32_t cq10u_epoch, cq10u_fall_t[CQ_MAXPTS]; static int cq10u_near[CQ_MAXPTS], cq10u_n;
static void cq10u_frame(uint32_t now)
{
    int j, ps, own, foe, b; char m[48];
    if (!cq43_solo() || !cq44_simple() || getenv("TT_VS_OLDCQ10U")) return;
    if (cq10u_epoch != cq44_start) { cq10u_epoch = cq44_start; memset(cq10u_fall_t, 0, sizeof cq10u_fall_t); memset(cq10u_near, 0, sizeof cq10u_near); cq10u_n = 0; }
    if (cq29_winner || vs_state != 0 || now - cq44_start < 15000u) return;
    ps = cq_player_villain() ? -1 : 1;
    for (j = 0; j < cq45_npoints() && j < CQ_MAXPTS; ++j) {
        own = ps > 0 ? cq29_points[j].h : cq29_points[j].v;
        foe = ps > 0 ? cq29_points[j].v : cq29_points[j].h;
        b = cq29_points[j].bar * ps;   /* (100 = all ours, -100 = all theirs) */
        if (cq29_points[j].owner == ps && foe > 0 && own == 0 && b <= 50 && (!cq10u_fall_t[j] || now - cq10u_fall_t[j] >= 30000u)) {
            cq10u_fall_t[j] = now | 1u; ++cq10u_n;
            snprintf(m, sizeof m, tt_mode_text("%c IS FALLING! DEFEND IT", "%c SE PIERDE! DEFENDEDLO"), 'A' + j);
            vs_notice_post(m, 1800u, 0, 0xFF3030FFu, 1);   /* (red) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10U] t %u point %c falling bar %d foes %d\n", now - cq44_start, 'A' + j, cq29_points[j].bar, foe);
        }
        if (cq29_points[j].owner == ps || b < 20) cq10u_near[j] = 0;   /* (taken, or pushed back: a new capture) */
        else if (!cq10u_near[j] && own > 0 && foe == 0 && b >= 60) {
            cq10u_near[j] = 1; ++cq10u_n;
            snprintf(m, sizeof m, tt_mode_text("%c ALMOST OURS! HOLD ON", "%c CASI NUESTRO! AGUANTAD"), 'A' + j);
            vs_notice_post(m, 1600u, 0, 0xFF40FF80u, !getenv("TT_VS_OLDCQ10W"));   /* (green; CQ10W forced) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10U] t %u point %c almost ours bar %d own %d\n", now - cq44_start, 'A' + j, cq29_points[j].bar, own);
        }
    }
}
/* (CQ10Z) the half-time report: tickets and points held, once, at half the battle */
static uint32_t cq10z_epoch; static int cq10z_said;
static void cq10z_frame(uint32_t now)
{
    int pv, ps, j, np, mine = 0, gap; uint32_t half; char m[48];
    if (!cq43_solo() || getenv("TT_VS_OLDCQ10Z")) return;
    if (cq10z_epoch != cq44_start) { cq10z_epoch = cq44_start; cq10z_said = 0; }
    if (cq10z_said || cq29_winner || vs_state != 0) return;
    half = cq_match_ms() / 2u;
    if (half < 60000u || now - cq44_start < half) return;
    cq10z_said = 1;
    pv = cq_player_villain() ? 1 : 0; ps = pv ? -1 : 1;
    np = cq45_npoints();
    for (j = 0; j < np && j < CQ_MAXPTS; j++) if (cq29_points[j].owner == ps) ++mine;
    gap = cq29_tickets[pv] - cq29_tickets[!pv];
    snprintf(m, sizeof m, tt_mode_text("HALF TIME: %d-%d, POINTS %d/%d", "MITAD DE BATALLA: %d-%d, PUNTOS %d/%d"),
        cq29_tickets[pv], cq29_tickets[!pv], mine, np);
    vs_notice_post(m, 2400u, 0, gap >= 3 ? 0xFF40FF80u : gap <= -3 ? 0xFF3030FFu : 0xFFFFFFFFu, 1);   /* (green / red / white) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ10Z] half time t %u tickets %d vs %d points %d/%d\n", now - cq44_start, cq29_tickets[pv], cq29_tickets[!pv], mine, np);
}
/* (CQ11A) the battle's arc: the widest lead and the deepest hole in tickets, for the results */
static uint32_t cq11a_epoch; static int cq11a_best, cq11a_worst, cq11a_seen;
static void cq11a_frame(uint32_t now)
{
    int pv, gap;
    (void)now;
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11A")) return;
    if (cq11a_epoch != cq44_start) { cq11a_epoch = cq44_start; cq11a_best = cq11a_worst = 0; cq11a_seen = 0; }
    if (cq29_winner || vs_state != 0) return;
    pv = cq_player_villain() ? 1 : 0;
    gap = cq29_tickets[pv] - cq29_tickets[!pv];
    if (gap > cq11a_best) cq11a_best = gap;
    if (gap < cq11a_worst) cq11a_worst = gap;
    cq11a_seen = 1;
}
static int cq11a_ok(void) { return !getenv("TT_VS_OLDCQ11A") && cq11a_seen && cq11a_epoch == cq44_start; }
/* (CQ11B) player 1's lives: time alive in play, the 3 and 6 minute marks, the longest and the average for the results */
static uint32_t cq11b_epoch, cq11b_prev, cq11b_cur, cq11b_best, cq11b_sum; static int cq11b_lives, cq11b_alive, cq11b_mark;
static void cq11b_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char, d; int down;
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11B")) return;
    if (cq11b_epoch != cq44_start) {
        cq11b_epoch = cq44_start; cq11b_prev = 0; cq11b_cur = cq11b_best = cq11b_sum = 0; cq11b_lives = 0; cq11b_alive = 0; cq11b_mark = 0;
    }
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq11b_prev = 0; return; }
    down = coop_down[0] || vs_fell[0] || !cq_alive(p1);
    d = cq11b_prev ? now - cq11b_prev : 0;
    cq11b_prev = now | 1u;
    if (d > 1000u) d = 0;   /* (a stall or a pause: not counted) */
    if (down) {
        if (cq11b_alive) {   /* a life ends */
            if (cq11b_cur > cq11b_best) cq11b_best = cq11b_cur;
            cq11b_sum += cq11b_cur; ++cq11b_lives;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11B] life %d ended after %u ms t %u\n", cq11b_lives, cq11b_cur, now - cq44_start);
        }
        cq11b_alive = 0; cq11b_cur = 0; cq11b_mark = 0;
        return;
    }
    if (!cq11b_alive) { cq11b_alive = 1; cq11b_cur = 0; cq11b_mark = 0; return; }
    cq11b_cur += d;
    if (cq11b_mark < 2 && cq11b_cur >= (cq11b_mark ? 360000u : 180000u)) {
        ++cq11b_mark;
        cq_earn_merit(1);
        vs_notice_post(cq11b_mark == 1 ? tt_mode_text("3 MINUTES WITHOUT FALLING!", "3 MINUTOS SIN CAER!")
            : tt_mode_text("6 MINUTES WITHOUT FALLING!", "6 MINUTOS SIN CAER!"), 1800u, 0, 0xFF40C0FFu, 1);   /* (gold) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11B] mark %d t %u\n", cq11b_mark, now - cq44_start);
    }
}
static int cq11b_ok(void) { return !getenv("TT_VS_OLDCQ11B") && cq11b_epoch == cq44_start && (cq11b_lives > 0 || cq11b_alive); }
static void cq11b_line(char *t, int n)
{
    uint32_t cur = cq11b_alive ? cq11b_cur : 0, best = cq11b_best > cur ? cq11b_best : cur;
    int k = cq11b_lives + (cq11b_alive ? 1 : 0);
    uint32_t avg = k > 0 ? (cq11b_sum + cur) / (uint32_t)k : 0;
    snprintf(t, (size_t)n, tt_mode_text("LONGEST LIFE %u:%02u   AVERAGE %u:%02u", "VIDA MAS LARGA %u:%02u   MEDIA %u:%02u"),
        best / 60000u, best / 1000u % 60u, avg / 60000u, avg / 1000u % 60u);
}
/* (CQ11C) the last point: one short of domination, either way -- told 2.5 s late, 40 s between two of a kind */
static uint32_t cq11c_epoch, cq11c_due, cq11c_said[2]; static int cq11c_kind;
static void cq11c_last(uint32_t now, int h, int v)
{
    int np = cq45_npoints(), ps = cq_player_villain() ? -1 : 1, mine = ps > 0 ? h : v, theirs = ps > 0 ? v : h, k = 0, j, own;
    char t[48];
    if (getenv("TT_VS_OLDCQ11C") || vs_state != 0) return;
    if (cq11c_epoch != cq44_start) { cq11c_epoch = cq44_start; cq11c_due = 0; cq11c_said[0] = cq11c_said[1] = 0; cq11c_kind = 0; }
    if (np >= 3 && mine == 1 && theirs == np - 1) k = 1;   /* (ours the last) */
    else if (np >= 3 && theirs == 1 && mine == np - 1) k = 2;   /* (theirs the last) */
    if (k != cq11c_kind) { cq11c_kind = k; cq11c_due = k ? (now + 2500u) | 1u : 0; }
    if (!k || !cq11c_due || (int32_t)(now - cq11c_due) < 0) return;
    cq11c_due = 0;
    if (cq11c_said[k - 1] && now - cq11c_said[k - 1] < 40000u) return;
    own = k == 1 ? ps : -ps;
    for (j = 0; j < np && cq29_points[j].owner != own; j++) ;
    if (j >= np) return;
    cq11c_said[k - 1] = now | 1u;
    if (k == 1) snprintf(t, sizeof t, tt_mode_text("ONLY %c LEFT: HOLD IT!", "SOLO NOS QUEDA %c: DEFIENDELO!"), 'A' + j);
    else snprintf(t, sizeof t, tt_mode_text("TAKE %c FOR ALL POINTS!", "TOMA %c Y SERAN TODOS!"), 'A' + j);
    vs_notice_post(t, 2000u, 0, k == 1 ? 0xFF40A0FFu : 0xFF40C0FFu, 1);   /* (orange, gold) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11C] %s last point %c t %u (h %d v %d)\n", k == 1 ? "our" : "their", 'A' + j, now - cq44_start, h, v);
}
/* (CQ9N) the war cry: player 1's third kill in a row heals his soldiers near and fires them up */
static uint32_t cq9n_epoch, cq9n_until, cq9n_last; static int cq9n_hits;
static int cq9n_on(void) { return !getenv("TT_VS_OLDCQ9N") && cq43_solo(); }
static void cq9n_cry(uint32_t now)
{
    uint32_t p1 = coop_first_char; int i, mine, healed = 0;
    if (!cq9n_on() || cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if (cq9n_epoch != cq44_start) { cq9n_epoch = cq44_start; cq9n_until = cq9n_last = 0; cq9n_hits = 0; }
    if (cq9n_last && now - cq9n_last < 45000u) return;
    mine = !cq9k_foe();
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz; int32_t mx, hp, add;
        if (!cq_soldier(e, mine)) continue;
        dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4); dz = MEMF(e + 0xF8) - MEMF(p1 + 0xF8);
        if (!(dx * dx + dy * dy <= 25.0f * 25.0f) || dz * dz > 144.0f) continue;
        mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
        if (mx <= 0 || mx > 100000 || hp <= 0 || hp >= mx) continue;
        add = mx / 2; MEM32(e + 0x2FCu) = (uint32_t)(hp + add > mx ? mx : hp + add); ++healed;
    }
    cq9n_last = now | 1u; cq9n_until = (now + 15000u) | 1u; cq9n_hits = 0;
    vs_notice_post(tt_mode_text("WAR CRY! ALLIES HEALED, +40% DAMAGE", "GRITO DE GUERRA! ALIADOS CURADOS Y +40% DANO"), 2200u, 1, 0xFF40FF80u, 1);   /* (green, ABGR) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9N] war cry t %u healed %d\n", now - cq44_start, healed);
}
static int cq9n_damage(uint32_t victim, uint32_t attacker, int d)   /* (in cq9c_damage: the blow's maker already found) */
{
    int foe; int64_t r;
    if (d <= 0 || !cq9n_on() || !cq9n_until || cq9n_epoch != cq44_start) return d;
    if ((int32_t)(coop_now() - cq9n_until) >= 0) {
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9N] war cry over: %d boosted blows\n", cq9n_hits);
        cq9n_until = 0; return d;
    }
    foe = cq9k_foe();
    if (attacker == coop_first_char || !cq_soldier(attacker, !foe) || !cq_soldier(victim, foe)) return d;
    ++cq9n_hits;
    r = (int64_t)d * 7 / 5; return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ9C) the spawn shield, the last stand, the end's stats */
static uint32_t cq9c_epoch, cq9c_prot_until, cq9c_up_t, cq9c_last, cq9c_ls_said;
static int cq9c_was_down, cq9c_ls;
static int cq9c_on(void) { return !getenv("TT_VS_OLDCQ9C") && cq43_solo(); }
static void cq9c_sync(void)
{
    if (cq9c_epoch == cq44_start) return;
    cq9c_epoch = cq44_start;
    cq9c_kills = cq9c_falls = cq9c_bstreak = cq9c_bmulti = cq9c_caps = cq9c_defs = cq9c_capk = 0;
    cq9c_prot_until = 0; cq9c_up_t = cq44_start | 1u; cq9c_last = cq44_start; cq9c_ls_said = 0;
    cq9c_was_down = 0; cq9c_ls = 0;
}
static void cq9c_frame(uint32_t now)
{
    int down, pv, my, their;
    if (!cq9c_on()) return;
    cq9c_sync();
    cq9c_last = now;
    down = coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char);
    if (down && !cq9c_was_down) {
        if (now - cq9c_up_t >= 1500u) ++cq9c_falls;   /* (not the safe-landing flicker) */
        cq9c_prot_until = 0;
    } else if (!down && cq9c_was_down) {
        cq9c_up_t = now | 1u; cq9c_prot_until = now + 3000u;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9C] shield t %u\n", now - cq44_start);
    }
    cq9c_was_down = down;
    /* ULTIMA RESISTENCIA */
    pv = cq_player_villain(); my = cq29_tickets[pv]; their = cq29_tickets[!pv];
    if (cq9_t0 <= 0 || vs_state != 0) return;
    if (!cq9c_ls && my > 0 && my * 4 <= cq9_t0 && (their - my) * 5 >= cq9_t0) {
        cq9c_ls = 1;
        if (!cq9c_ls_said || now - cq9c_ls_said >= 60000u) {
            cq9c_ls_said = now | 1u;
            vs_notice_post(tt_mode_text("LAST STAND! DAMAGE +30%", "ULTIMA RESISTENCIA! DANO +30%"), 2600u, 1, 0xFF40A0FFu, 1);   /* (orange, ABGR) */
        }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9C] last stand on t %u tickets %d vs %d start %d\n", now - cq44_start, my, their, cq9_t0);
    } else if (cq9c_ls && (my * 20 > cq9_t0 * 7 || (their - my) * 10 < cq9_t0 || my <= 0)) {
        cq9c_ls = 0;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9C] last stand off t %u tickets %d vs %d\n", now - cq44_start, my, their);
    }
}
static int cq9c_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t attacker = source; int pv, enemy; int64_t r;
    if (d <= 0 || !cq9c_on() || cq29_winner) return d;
    if (source != coop_first_char && !cq_party_actor(source) && !cq_soldier(source, 0) && !cq_soldier(source, 1) && coop_va_ok(source, 0x120u))
        attacker = MEM32(source + 0x11Cu);
    pv = cq_player_villain(); enemy = cq9k_foe(); (void)pv;   /* (CQ9K) */
    if (victim == coop_first_char && attacker != coop_first_char && cq_soldier(attacker, enemy)) {
        if (cq9c_prot_until && (int32_t)(coop_now() - cq9c_prot_until) < 0) return 0;   /* the shield */
        if (cq9c_ls) { r = (int64_t)d * 4 / 5; return r < 1 ? 1 : (int)r; }
        return d;
    }
    if (attacker == coop_first_char && victim != coop_first_char && cq_soldier(victim, enemy)) {
        cq9c_prot_until = 0;   /* (striking ends the shield) */
        if (cq9c_ls) { r = (int64_t)d * 13 / 10; return r > 2147483647 ? 2147483647 : (int)r; }
    }
    return cq9n_damage(victim, attacker, d);   /* (CQ9N) the war cry */
}
static int cq9e_rev, cq9f_retaken;
static int cq9l_mine; static uint32_t cq9l_epoch;   /* (CQ9L2) the crates taken (defined with CQ9L) */
static int cq9l_count(void) { return !getenv("TT_VS_OLDCQ9L") && cq9l_epoch == cq44_start ? cq9l_mine : 0; }
static uint32_t cq9f_medals(char *t, int n)   /* (CQ9F) "MEDALLAS: A, B, C" or 0 */
{
    const char *m[3]; int k = 0, w;
    if (getenv("TT_VS_OLDCQ9F") || !cq43_solo() || n < 24) return 0;
    if (cq9o_on() && cq9o_done && cq9o_epoch == cq44_start && cq29_winner && cq29_winner != 2
        && (cq29_winner < 0) == cq_player_villain() && k < 3) m[k++] = tt_mode_text("COMEBACK", "REMONTADA");   /* (CQ9O2) */
    if (cq9c_falls == 0 && cq9c_kills >= 10 && k < 3) m[k++] = tt_mode_text("UNTOUCHABLE", "INTOCABLE");
    if (cq9c_bstreak >= 10 && k < 3) m[k++] = tt_mode_text("UNSTOPPABLE", "IMPARABLE");
    if (cq9c_capk >= 2 && k < 3) m[k++] = tt_mode_text("CAPTAIN SLAYER", "MATACAPITANES");
    if (cq9c_caps >= 5 && k < 3) m[k++] = tt_mode_text("CONQUEROR", "CONQUISTADOR");
    if (cq9c_defs >= 4 && k < 3) m[k++] = tt_mode_text("GUARDIAN", "GUARDIAN");
    if (cq9d_done >= 3 && k < 3) m[k++] = tt_mode_text("STRATEGIST", "ESTRATEGA");
    if (!getenv("TT_VS_OLDCQ10H") && cq10d_epoch == cq44_start && cq10d_caps >= 1 && k < 3) m[k++] = tt_mode_text("STANDARD-BEARER", "ABANDERADO");   /* (CQ10H) */
    if (!getenv("TT_VS_OLDCQ10H") && cq10e_epoch == cq44_start && cq10e_done >= 2 && k < 3) m[k++] = tt_mode_text("HERALD", "HERALDO");
    if (!getenv("TT_VS_OLDCQ10M") && cq10l_epoch == cq44_start && cq10l_mine >= 2 && k < 3) m[k++] = tt_mode_text("HORN SILENCER", "ACALLACUERNOS");   /* (CQ10M) */
    if (!getenv("TT_VS_OLDCQ10N") && cq10n_epoch == cq44_start && cq10n_mine >= 2 && k < 3) m[k++] = tt_mode_text("MEDIC", "SANADOR");   /* (CQ10N) */
    if (!getenv("TT_VS_OLDCQ10P") && cq10p_epoch == cq44_start && cq10p_mine >= 2 && k < 3) m[k++] = tt_mode_text("VETERAN SLAYER", "MATAVETERANOS");   /* (CQ10P) */
    if (!getenv("TT_VS_OLDCQ10R") && cq10r_epoch == cq44_start && cq10r_n >= 6 && k < 3) m[k++] = tt_mode_text("SHIELD-BROTHER", "HERMANO DE ARMAS");   /* (CQ10R) */
    if (!getenv("TT_VS_OLDCQ10S") && cq10s_epoch == cq44_start && cq10s_n >= 2 && k < 3) m[k++] = tt_mode_text("AGAINST THE ODDS", "CONTRA TODO");   /* (CQ10S) */
    if (!getenv("TT_VS_OLDCQ10V") && cq9c_kills >= 40 && k < 3) m[k++] = tt_mode_text("WARLORD", "CAUDILLO");   /* (CQ10V) */
    if (cq9l_count() >= 2 && k < 3) m[k++] = tt_mode_text("QUARTERMASTER", "INTENDENTE");   /* (CQ9L2) */
    if (cq9m_count() >= 3 && k < 3) m[k++] = tt_mode_text("LIGHTNING", "RELAMPAGO");   /* (CQ9M) */
    if (cq9e_rev >= 2 && k < 3) m[k++] = tt_mode_text("AVENGER", "VENGADOR");
    if (cq9f_retaken >= 2 && k < 3) m[k++] = tt_mode_text("UNYIELDING", "INQUEBRANTABLE");
    if (cq9c_bmulti >= 3 && k < 3) m[k++] = tt_mode_text("BUTCHER", "CARNICERO");
    if (!k) return 0;
    w = snprintf(t, (size_t)n, "%s %s%s%s%s%s", tt_mode_text("MEDALS:", "MEDALLAS:"), m[0], k > 1 ? ", " : "", k > 1 ? m[1] : "", k > 2 ? ", " : "", k > 2 ? m[2] : "");
    if (w < 0) t[0] = 0;
    else if (w > 38 && !getenv("TT_VS_OLDFIN6"))   /* (FIN6) too wide for the line: drop the title */
        snprintf(t, (size_t)n, "%s%s%s%s%s", m[0], k > 1 ? ", " : "", k > 1 ? m[1] : "", k > 2 ? ", " : "", k > 2 ? m[2] : "");
    return 0xFF40E0FFu;   /* (yellow, ABGR) */
}
/* (CQ10Y) the battle rating: a grade from player 1's work; its letter, and the score in *sc */
/* (CQ11D) records that last: tt_conquest_records.txt beside the exe, one line a map */
#define CQ11D_MAX 32
static struct { uint32_t lv; int kills, score, wins, played; } cq11d_rec[CQ11D_MAX];
static int cq11d_n, cq11d_pk = -1, cq11d_saved, cq11d_told, cq11d_newscore; static uint32_t cq11d_epoch; static char cq11d_path[300];
static char cq10y_grade(int *sc);
static void cq11d_parse(const char *line)
{
    unsigned lv; int k, sc, w, p;
    if (cq11d_n >= CQ11D_MAX || sscanf(line, "CQ11D %u %d %d %d %d", &lv, &k, &sc, &w, &p) != 5) return;
    if (k < 0 || k > 99999 || sc < -9999 || sc > 99999 || w < 0 || p < 0 || p > 999999 || w > p) return;
    cq11d_rec[cq11d_n].lv = lv; cq11d_rec[cq11d_n].kills = k; cq11d_rec[cq11d_n].score = sc;
    cq11d_rec[cq11d_n].wins = w; cq11d_rec[cq11d_n].played = p; ++cq11d_n;
}
static int cq11d_io(int save)   /* 0: read the file (none: an empty table); 1: write it whole. 1 if it went well */
{
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#endif
    TT_LIBC(void *fopen(const char *, const char *))
    TT_LIBC(int fclose(void *))
    TT_LIBC(size_t fread(void *, size_t, size_t, void *))
    TT_LIBC(size_t fwrite(const void *, size_t, size_t, void *))
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
    void *f; char line[96]; unsigned char b[1024]; size_t c, j, used = 0; int i, len, ok = 1;
    if (!cq11d_path[0]) {
#if defined(_WIN32)
        extern unsigned long GetModuleFileNameA(void *, char *, unsigned long);
        unsigned long count = GetModuleFileNameA(NULL, cq11d_path, (unsigned long)sizeof cq11d_path);
        char *sl;
        if (!count || count >= (unsigned long)sizeof cq11d_path) { cq11d_path[0] = 0; return 0; }
        sl = strrchr(cq11d_path, '\\'); if (!sl) sl = strrchr(cq11d_path, '/');
        if (!sl || (size_t)(sl - cq11d_path) + 26u >= sizeof cq11d_path) { cq11d_path[0] = 0; return 0; }
        strcpy(sl + 1, "tt_conquest_records.txt");
#endif
        if (!cq11d_path[0]) return 0;
    }
    if (!save) {
        cq11d_n = 0;
        f = fopen(cq11d_path, "rb");
        if (!f) return 1;
        while ((c = fread(b, 1u, sizeof b, f)) != 0u) {
            for (j = 0; j < c; ++j) {
                if (b[j] == '\n') { line[used] = 0; cq11d_parse(line); used = 0; }
                else if (b[j] != '\r' && used < sizeof line - 1u) line[used++] = (char)b[j];
            }
        }
        if (used) { line[used] = 0; cq11d_parse(line); }
        fclose(f);
        return 1;
    }
    f = fopen(cq11d_path, "wb");
    if (!f) return 0;
    for (i = 0; i < cq11d_n; i++) {
        len = snprintf(line, sizeof line, "CQ11D %u %d %d %d %d\n", cq11d_rec[i].lv, cq11d_rec[i].kills, cq11d_rec[i].score, cq11d_rec[i].wins, cq11d_rec[i].played);
        if (len <= 0 || fwrite(line, 1u, (size_t)len, f) != (size_t)len) ok = 0;
    }
    if (fclose(f)) ok = 0;
    return ok;
}
static int cq11d_find(uint32_t lv, int make)
{
    int i;
    for (i = 0; i < cq11d_n; i++) if (cq11d_rec[i].lv == lv) return i;
    if (!make || cq11d_n >= CQ11D_MAX) return -1;
    memset(&cq11d_rec[cq11d_n], 0, sizeof cq11d_rec[0]); cq11d_rec[cq11d_n].lv = lv; cq11d_rec[cq11d_n].score = -9999;
    return cq11d_n++;
}
static int cq11d_kills(void) { return cq9c_epoch == cq44_start ? cq9c_kills : 0; }
static void cq11d_frame(uint32_t now)
{
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11D")) return;
    if (cq11d_epoch != cq44_start) {
        int i;
        cq11d_epoch = cq44_start; cq11d_saved = cq11d_told = cq11d_newscore = 0; cq11d_pk = -1;
        if (cq11d_io(0)) { i = cq11d_find(MEM32(0x1BB2A4u), 0); cq11d_pk = i >= 0 ? cq11d_rec[i].kills : 0; }
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11D] level %u kill record %d (%d maps) path %s\n", MEM32(0x1BB2A4u), cq11d_pk, cq11d_n, cq11d_path);
    }
    if (cq29_winner || vs_state != 0 || cq11d_told || cq11d_pk < 5 || cq11d_kills() <= cq11d_pk) return;
    {
        char t[48];
        cq11d_told = 1;
        snprintf(t, sizeof t, tt_mode_text("NEW RECORD: %d KILLS!", "NUEVO RECORD: %d BAJAS!"), cq11d_kills());
        vs_notice_post(t, 2000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11D] kill record passed %d > %d t %u\n", cq11d_kills(), cq11d_pk, now - cq44_start);
    }
}
static void cq11d_end(int winner)
{
    int i, sc = 0, k = cq11d_kills(), ok;
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11D") || cq11d_saved || cq11d_epoch != cq44_start || cq11d_pk < 0) return;
    cq11d_saved = 1;
    cq10y_grade(&sc);
    i = cq11d_find(MEM32(0x1BB2A4u), 1);
    if (i < 0) return;
    ++cq11d_rec[i].played;
    if (winner != 2 && (winner < 0) == (cq_player_villain() != 0)) ++cq11d_rec[i].wins;
    if (k > cq11d_rec[i].kills) cq11d_rec[i].kills = k;
    if (sc > cq11d_rec[i].score) { if (cq11d_rec[i].played > 1) cq11d_newscore = 1; cq11d_rec[i].score = sc; }
    ok = cq11d_io(1);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11D] saved level %u kills %d score %d (best %d %d) wins %d of %d ok %d\n", MEM32(0x1BB2A4u), k, sc,
        cq11d_rec[i].kills, cq11d_rec[i].score, cq11d_rec[i].wins, cq11d_rec[i].played, ok);
}
static int cq11d_ok(void) { return !getenv("TT_VS_OLDCQ11D") && cq11d_epoch == cq44_start && cq11d_pk >= 0; }
/* (CQ11E) first blood: the battle's first death, told once */
static uint32_t cq11e_epoch;
static void cq11e_first(uint32_t e, int oldside)
{
    uint32_t k = 0, now = coop_now(); int ours;
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11E") || cq11e_epoch == cq44_start || cq29_winner || vs_state != 0) return;
    if (now - cq44_start < 2000u) return;   /* (a leftover of the last battle) */
    cq11e_epoch = cq44_start;
    if (e != coop_first_char && coop_va_ok(e, 0x500u)) k = cq9e_who(MEM32(e + 0x4BCu));
    ours = oldside != (cq_player_villain() ? 1 : 0);   /* (an enemy fell: the blood is ours) */
    if (ours && k == coop_first_char) {
        cq_earn_merit(1);
        vs_notice_post(tt_mode_text("FIRST BLOOD! A MERIT", "PRIMERA SANGRE! UN MERITO"), 2000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    } else if (ours) vs_notice_post(tt_mode_text("FIRST BLOOD IS OURS", "PRIMERA SANGRE PARA LOS NUESTROS"), 1600u, 0, 0xFFC8E0E8u, 1);   /* (pale) */
    else vs_notice_post(tt_mode_text("FIRST BLOOD TO THE ENEMY", "PRIMERA SANGRE PARA EL ENEMIGO"), 1600u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11E] first blood t %u dead %08X side %d by %08X ours %d p1 %d\n", now - cq44_start, e, oldside, k, ours,
        k == coop_first_char);
}
/* (CQ11F) the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay
   arrows and a ticket (a merit at 6, 12...); a bow kill 20 u off is a long shot (45 s apart) */
static int cq11f_am = -1, cq11f_run; static uint32_t cq11f_shot, cq11f_long, cq11f_epoch;
static int cq11f_on(void) { extern int tt_vs_no_ranged(void); return cq43_solo() && !getenv("TT_VS_OLDCQ11F") && !tt_vs_no_ranged(); }
static void cq11f_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int am;
    if (!cq11f_on()) return;
    if (cq11f_epoch != cq44_start) { cq11f_epoch = cq44_start; cq11f_run = 0; cq11f_shot = cq11f_long = 0; cq11f_am = -1; }
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq11f_am = -1; return; }
    am = (int)(MEM32(p1 + 0x304) & 0xFFFFu);
    if (vs_state == 0 && !cq29_winner && cq11f_am > am && cq11f_am - am <= 3) cq11f_shot = now | 1u;   /* (an arrow loosed) */
    cq11f_am = am;
}
static void cq11f_slain(uint32_t e)
{
    uint32_t p1 = coop_first_char, now = coop_now(); float dx, dy, d2; char t[48]; int k, add = 0, h;
    if (!cq11f_on() || cq11f_epoch != cq44_start || cq29_winner || vs_state != 0) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || e < 0x10000u || !coop_va_ok(e, 0x500u)) return;
    dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4); d2 = dx * dx + dy * dy;
    if (!cq11f_shot || now - cq11f_shot > 3000u || d2 < 49.0f) {   /* (the blade's: the run ends) */
        if (cq11f_run >= 3 && getenv("TT_VS_CQLOG")) tt_dbg("[CQ11F] bow run %d ended t %u\n", cq11f_run, now - cq44_start);
        cq11f_run = 0;
        return;
    }
    k = ++cq11f_run;
    if (k % 3 == 0) {
        h = (int)(MEM32(p1 + 0x304) & 0xFFFFu) + 2; if (h > 99) h = 99;
        MEM32(p1 + 0x304) = (MEM32(p1 + 0x304) & 0xFFFF0000u) | (uint32_t)h; cq11f_am = h;
        if (k % 6 == 0) {
            cq_earn_merit(1);
            snprintf(t, sizeof t, tt_mode_text("HAWKEYE x%d! A MERIT, +2 ARROWS", "OJO DE HALCON x%d! UN MERITO, +2 FLECHAS"), k);
        } else if ((add = cq9_add(cq_player_villain(), 1)) > 0)
            snprintf(t, sizeof t, tt_mode_text("HAWKEYE x%d! +%d TICKET, +2 ARROWS", "OJO DE HALCON x%d! +%d REFUERZO, +2 FLECHAS"), k, add);
        else snprintf(t, sizeof t, tt_mode_text("HAWKEYE x%d! +2 ARROWS", "OJO DE HALCON x%d! +2 FLECHAS"), k);
        vs_notice_post(t, 1800u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    } else if (d2 >= 400.0f && (!cq11f_long || now - cq11f_long >= 45000u)) {
        cq11f_long = now | 1u;
        if ((add = cq9_add(cq_player_villain(), 1)) > 0) snprintf(t, sizeof t, tt_mode_text("LONG SHOT! +%d TICKET", "TIRO LARGO! +%d REFUERZO"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("LONG SHOT!", "TIRO LARGO!"));
        vs_notice_post(t, 1500u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11F] bow kill %08X at %.1f u, %u ms after the arrow, run %d tickets +%d t %u\n", e, sqrtf(d2),
        now - cq11f_shot, k, add, now - cq44_start);
}
/* (CQ11G) the flank (as SV's F11D): player 1's own blow on an enemy soldier still whole, struck from behind (its
   back to him, 6 u or nearer), lands twice; every 5th pays a ticket */
static int cq11g_n; static uint32_t cq11g_epoch;
static int cq11g_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; int32_t hp, mx; float fx, fy, dx, dy, fn, dn; char t[48]; int add = 0; int64_t r;
    if (d <= 0 || source != p1 || victim == p1 || !cq43_solo() || getenv("TT_VS_OLDCQ11G") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    if (cq11g_epoch != cq44_start) { cq11g_epoch = cq44_start; cq11g_n = 0; }
    hp = (int32_t)MEM32(victim + 0x2FC); mx = (int32_t)MEM32(victim + 0x300);
    if (hp <= 0 || mx <= 0 || mx > 2000000000 || hp < mx) return d;   /* (not the first blow) */
    fx = MEMF(victim + 0x70); fy = MEMF(victim + 0x74);
    dx = MEMF(p1 + 0xF0) - MEMF(victim + 0xF0); dy = MEMF(p1 + 0xF4) - MEMF(victim + 0xF4);
    fn = sqrtf(fx * fx + fy * fy); dn = sqrtf(dx * dx + dy * dy);
    if (fn < 0.5f || fn > 2.0f || dn < 0.01f || dn > 6.0f || (fx * dx + fy * dy) / (fn * dn) > -0.4f) return d;   /* (its back to him) */
    ++cq11g_n;
    if (cq11g_n % 5 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("FROM BEHIND x%d! +%d TICKET", "POR LA ESPALDA x%d! +%d REFUERZO"), cq11g_n, add);
    else if (cq11g_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("FROM BEHIND! DOUBLE DAMAGE", "POR LA ESPALDA! DANO DOBLE"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1400u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11G] blow from behind on %08X at %.1f u: %d doubled, hp %d, n %d tickets +%d t %u\n",
        victim, dn, d, hp, cq11g_n, add, coop_now() - cq44_start);
    r = (int64_t)d * 2; return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11H) the sweep (as SV's F11E): 3 or more enemy soldiers player 1's own blows land on, 6 u or nearer, within
   0.4 s of the first; 4 or more pay a ticket (30 s apart) */
static int cq11h_k, cq11h_n; static uint32_t cq11h_t0, cq11h_e[8], cq11h_paid, cq11h_epoch;
static int cq11h_on(void) { return cq43_solo() && !getenv("TT_VS_OLDCQ11H"); }
static int cq11h_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; float dx, dy; int j;
    if (d <= 0 || source != p1 || victim == p1 || !cq11h_on() || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    if (cq11h_epoch != cq44_start) { cq11h_epoch = cq44_start; cq11h_k = cq11h_n = 0; cq11h_t0 = cq11h_paid = 0; }
    dx = MEMF(victim + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(victim + 0xF4) - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 36.0f) return d;
    if (!cq11h_t0) { cq11h_t0 = coop_now() | 1u; cq11h_k = 0; }
    for (j = 0; j < cq11h_k; j++) if (cq11h_e[j] == victim) return d;
    if (cq11h_k < 8) cq11h_e[cq11h_k++] = victim;
    return d;
}
static void cq11h_frame(uint32_t now)
{
    int k, add = 0; char t[48];
    if (!cq11h_on() || !cq11h_t0 || cq11h_epoch != cq44_start || now - cq11h_t0 < 400u) return;
    k = cq11h_k; cq11h_t0 = 0; cq11h_k = 0;
    if (k < 3 || vs_state != 0 || cq29_winner) return;
    ++cq11h_n;
    if (k >= 4 && (!cq11h_paid || now - cq11h_paid >= 30000u) && (add = cq9_add(cq_player_villain(), 1)) > 0) {
        cq11h_paid = now | 1u;
        snprintf(t, sizeof t, tt_mode_text("SWEEP x%d! +%d TICKET", "BARRIDO x%d! +%d REFUERZO"), k, add);
    } else snprintf(t, sizeof t, tt_mode_text("SWEEP x%d!", "BARRIDO x%d!"), k);
    vs_notice_post(t, 1500u, 0, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11H] sweep x%d tickets +%d (n %d) t %u\n", k, add, cq11h_n, now - cq44_start);
}
/* (CQ11I) adrenaline (as SV's F11F): player 1 at a quarter of his health or less strikes half again as hard */
static int cq11i_n; static uint32_t cq11i_last, cq11i_epoch;
static int cq11i_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; int32_t hp, mx; int64_t r;
    if (d <= 0 || source != p1 || victim == p1 || !cq43_solo() || getenv("TT_VS_OLDCQ11I") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    hp = (int32_t)MEM32(p1 + 0x2FC); mx = (int32_t)MEM32(p1 + 0x300);
    if (hp <= 0 || mx <= 0 || mx > 2000000000 || hp > mx / 4) return d;   /* (a quarter or less) */
    if (cq11i_epoch != cq44_start) { cq11i_epoch = cq44_start; cq11i_n = 0; cq11i_last = 0; }
    now = coop_now();
    if (!cq11i_last || now - cq11i_last >= 20000u)
        vs_notice_post(tt_mode_text("ADRENALINE! DAMAGE +50%", "ADRENALINA! DANO +50%"), 1600u, 0, 0xFF4040FFu, 1);   /* (red) */
    cq11i_last = now | 1u; ++cq11i_n;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11I] adrenaline (hp %d of %d) on %08X: %d -> %d, n %d t %u\n",
        hp, mx, victim, d, d + d / 2 + (d < 2), cq11i_n, now - cq44_start);
    r = (int64_t)d + d / 2 + (d < 2); return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11J) the counter (as SV's F11G): the one whose blow just landed on player 1, struck back by him within 1.5 s,
   takes the blow twice; one counter a blow taken; every 10th pays a ticket */
static int cq11j_n; static uint32_t cq11j_e, cq11j_t, cq11j_used, cq11j_epoch;
static int cq11j_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; char t[48]; int add = 0; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11J") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || source < 0x10000u || victim < 0x10000u || source == victim || !coop_va_ok(p1, 0x500u)) return d;
    if (cq11j_epoch != cq44_start) { cq11j_epoch = cq44_start; cq11j_n = 0; cq11j_e = cq11j_t = cq11j_used = 0; }
    now = coop_now();
    if (victim == p1) {   /* (a blow taken: note its maker) */
        if (coop_va_ok(source, 0x500u)) { cq11j_e = source; cq11j_t = now | 1u; }
        return d;
    }
    if (source != p1 || victim != cq11j_e || !cq11j_t || now - cq11j_t > 1500u || cq11j_used == cq11j_t) return d;
    if (!coop_va_ok(victim, 0x500u) || (int32_t)MEM32(victim + 0x2FC) <= 0) return d;
    cq11j_used = cq11j_t; ++cq11j_n;
    if (cq11j_n % 10 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("COUNTER x%d! +%d TICKET", "CONTRAATAQUE x%d! +%d REFUERZO"), cq11j_n, add);
    else if (cq11j_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("COUNTER! DOUBLE DAMAGE", "CONTRAATAQUE! DANO DOBLE"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1400u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11J] counter on %08X %u ms after its blow: %d doubled, n %d tickets +%d t %u\n",
        victim, now - cq11j_t, d, cq11j_n, add, now - cq44_start);
    r = (int64_t)d * 2; return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11K) the finishing blow (as SV's F11H): player 1's own blow that would leave an enemy soldier at 15 % of its
   health or less finishes it; every 25th pays a ticket */
static int cq11k_n; static uint32_t cq11k_epoch;
static int cq11k_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; int32_t hp, mx, left; char t[48]; int add = 0;
    if (d <= 0 || source != p1 || victim == p1 || !cq43_solo() || getenv("TT_VS_OLDCQ11K") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    hp = (int32_t)MEM32(victim + 0x2FC); mx = (int32_t)MEM32(victim + 0x300);
    if (hp <= 0 || mx <= 0 || mx > 2000000000) return d;
    left = hp - d;
    if (left <= 0 || (int64_t)left * 100 > (int64_t)mx * 15) return d;   /* (it dies anyway, or keeps more than 15 %) */
    if (cq11k_epoch != cq44_start) { cq11k_epoch = cq44_start; cq11k_n = 0; }
    ++cq11k_n;
    if (cq11k_n % 25 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("FINISHED x%d! +%d TICKET", "REMATES x%d! +%d REFUERZO"), cq11k_n, add);
    else if (cq11k_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("FINISHED!", "REMATE!"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1200u, 0, 0xFFFFFFFFu, 1);   /* (white) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11K] finished %08X: hp %d of %d, blow %d -> %d, n %d tickets +%d t %u\n",
        victim, hp, mx, d, hp + 10, cq11k_n, add, coop_now() - cq44_start);
    return hp + 10;
}
/* (CQ11L) the clean rhythm (as SV's F11I): every 8th blow player 1 lands on enemy soldiers in a row without taking
   one himself lands twice; every 10th critical pays a ticket */
static int cq11l_n, cq11l_chain; static uint32_t cq11l_epoch;
static int cq11l_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; char t[48]; int add = 0; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11L") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || source == victim || !coop_va_ok(p1, 0x500u)) return d;
    if (cq11l_epoch != cq44_start) { cq11l_epoch = cq44_start; cq11l_n = cq11l_chain = 0; }
    if (victim == p1) { cq11l_chain = 0; return d; }   /* (a blow taken: the chain breaks) */
    if (source != p1 || !coop_va_ok(victim, 0x500u) || (int32_t)MEM32(victim + 0x2FC) <= 0 || !cq_soldier(victim, cq9k_foe())) return d;
    if (++cq11l_chain % 8) return d;
    ++cq11l_n;
    if (cq11l_n % 10 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("CRITICALS x%d! +%d TICKET", "CRITICOS x%d! +%d REFUERZO"), cq11l_n, add);
    else if (cq11l_n <= 3) {
        if (getenv("TT_VS_OLDCQ14C"))
            snprintf(t, sizeof t, "%s", tt_mode_text("CRITICAL! 8 CLEAN HITS", "GOLPE CRITICO! 8 SIN DANO"));
        else {
            snprintf(t, sizeof t, "%s", tt_mode_text("CRITICAL: 8 HITS WITHOUT TAKING DAMAGE",
                "CRITICO: 8 GOLPES SIN RECIBIR DANO"));
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ14C] t %u notice %s\n", coop_now(), t);
        }
    }
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1300u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11L] critical on %08X (chain %d): %d doubled, n %d tickets +%d t %u\n",
        victim, cq11l_chain, d, cq11l_n, add, coop_now() - cq44_start);
    r = (int64_t)d * 2; return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11M) the bastion: inside a point his own side holds, player 1 takes a quarter less and strikes a quarter harder */
static int cq11m_said = -1; static uint32_t cq11m_epoch;
static int cq11m_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; int j = cq29_inside, ps = cq_player_villain() ? -1 : 1; char t[48]; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11M") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || source == victim || !coop_va_ok(p1, 0x500u)) return d;
    if (cq11m_epoch != cq44_start) { cq11m_epoch = cq44_start; cq11m_said = -1; }
    if (j < 0 || j >= cq45_npoints() || cq29_points[j].owner != ps) { cq11m_said = -1; return d; }   /* (not in a held point) */
    if (victim == p1) {   /* (a blow taken in the bastion: a quarter less, never below 1) */
        r = (int64_t)d * 3 / 4; if (r < 1) r = 1;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11M] bastion %c: blow taken %d -> %d t %u\n", 'A' + j, d, (int)r, coop_now() - cq44_start);
        return (int)r;
    }
    if (source != p1 || !coop_va_ok(victim, 0x500u) || (int32_t)MEM32(victim + 0x2FC) <= 0 || !cq_soldier(victim, cq9k_foe())) return d;
    if (cq11m_said != j) {
        cq11m_said = j;
        snprintf(t, sizeof t, tt_mode_text("BASTION %c: DAMAGE +25%% TAKEN -25%%", "BASTION %c: DANO +25%% RECIBIDO -25%%"), 'A' + j);
        vs_notice_post(t, 1500u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    }
    r = (int64_t)d * 5 / 4; if (r <= d) r = (int64_t)d + 1;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11M] bastion %c: blow on %08X %d -> %d t %u\n", 'A' + j, victim, d, (int)r, coop_now() - cq44_start);
    return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11N) the opening blow (as SV's F11K): player 1's first blow on an untouched enemy soldier lands half again as
   hard; every 30th pays a ticket */
static int cq11n_n; static uint32_t cq11n_epoch;
static int cq11n_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char; int32_t hp, mx; char t[48]; int add = 0; int64_t r;
    if (d <= 0 || source != p1 || victim == p1 || !cq43_solo() || getenv("TT_VS_OLDCQ11N") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || !coop_va_ok(p1, 0x500u) || !coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    hp = (int32_t)MEM32(victim + 0x2FC); mx = (int32_t)MEM32(victim + 0x300);
    if (hp <= 0 || mx <= 0 || mx > 2000000000 || (int64_t)hp * 100 < (int64_t)mx * 98) return d;   /* (touched already) */
    if (cq11n_epoch != cq44_start) { cq11n_epoch = cq44_start; cq11n_n = 0; }
    ++cq11n_n;
    r = (int64_t)d * 3 / 2; if (r <= d) r = (int64_t)d + 1;
    if (cq11n_n % 30 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("OPENINGS x%d! +%d TICKET", "APERTURAS x%d! +%d REFUERZO"), cq11n_n, add);
    else if (cq11n_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("OPENING BLOW! +50%", "GOLPE DE APERTURA! +50%"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11N] opened on %08X: hp %d of %d, blow %d -> %d, n %d tickets +%d t %u\n",
        victim, hp, mx, d, (int)r, cq11n_n, add, coop_now() - cq44_start);
    return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11O) the pincer (as SV's F11L): player 1's blow on an enemy soldier one of his own soldiers struck less than
   1.5 s ago lands 30 % harder; every 30th pays a ticket */
static int cq11o_n, cq11o_k; static uint32_t cq11o_epoch, cq11o_v[8], cq11o_t[8];
static int cq11o_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; char t[48]; int add = 0, i, foe, hit = 0; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11O") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || source < 0x10000u || source == victim || victim == p1) return d;
    if (cq11o_epoch != cq44_start) { cq11o_epoch = cq44_start; cq11o_n = cq11o_k = 0; memset(cq11o_v, 0, sizeof cq11o_v); }
    if (!coop_va_ok(victim, 0x500u) || !coop_va_ok(source, 0x500u)) return d;
    foe = cq9k_foe(); now = coop_now();
    if (!cq_soldier(victim, foe)) return d;
    if (source != p1) {   /* (an allied blow: remembered) */
        if (cq_soldier(source, !foe)) { cq11o_v[cq11o_k] = victim; cq11o_t[cq11o_k] = now; cq11o_k = (cq11o_k + 1) & 7; }
        return d;
    }
    for (i = 0; i < 8; ++i) if (cq11o_v[i] == victim && now - cq11o_t[i] < 1500u) { hit = 1; cq11o_v[i] = 0; }
    if (!hit) return d;
    ++cq11o_n;
    r = (int64_t)d * 13 / 10; if (r <= d) r = (int64_t)d + 1;
    if (cq11o_n % 30 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("PINCERS x%d! +%d TICKET", "PINZAS x%d! +%d REFUERZO"), cq11o_n, add);
    else if (cq11o_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("PINCER ATTACK! +30%", "ATAQUE EN PINZA! +30%"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11O] pincer on %08X: blow %d -> %d, n %d tickets +%d t %u\n",
        victim, d, (int)r, cq11o_n, add, now - cq44_start);
    return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11P) in formation (as SV's F11M): with 2 or more of his own soldiers within 6 units, a blow on player 1 lands
   15 % softer */
static int cq11p_near, cq11p_said; static uint32_t cq11p_epoch, cq11p_scan, cq11p_said_t;
static int cq11p_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; int i, n = 0, own; float x0, y0, z0; int64_t r;
    if (d <= 0 || victim != p1 || source == victim || !cq43_solo() || getenv("TT_VS_OLDCQ11P") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return d;
    now = coop_now();
    if (cq11p_epoch != cq44_start) { cq11p_epoch = cq44_start; cq11p_near = cq11p_said = 0; cq11p_scan = 0; cq11p_said_t = 0; }
    if (!cq11p_scan || (int32_t)(now - cq11p_scan) >= 0) {
        cq11p_scan = (now + 400u) | 1u;
        own = !cq9k_foe(); x0 = MEMF(p1 + 0xF0); y0 = MEMF(p1 + 0xF4); z0 = MEMF(p1 + 0xF8);
        for (i = 0; i < coop_nchars; ++i) {
            uint32_t e = coop_chars[i]; float dx, dy, dz;
            if (e < 0x10000u || e == p1 || !coop_va_ok(e, 0x500u) || !cq_soldier(e, own) || !cq_alive(e)) continue;
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
            if (dx * dx + dy * dy <= 36.0f && dz * dz <= 16.0f) ++n;
        }
        cq11p_near = n;
        if (!n) cq11p_said = 0;   /* (alone: re-armed) */
    }
    if (cq11p_near < 2) return d;
    if (!cq11p_said && (!cq11p_said_t || now - cq11p_said_t > 30000u)) {
        cq11p_said = 1; cq11p_said_t = now;
        vs_notice_post(tt_mode_text("IN FORMATION! DAMAGE TAKEN -15%", "EN FORMACION! DANO -15%"), 1400u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    r = (int64_t)d * 85 / 100; if (r < 1) r = 1;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11P] in formation (%d near): blow on P1 %d -> %d t %u\n", cq11p_near, d, (int)r, now - cq44_start);
    return (int)r;
}
/* (CQ11Q) no let up (as SV's F11N): player 1's third and later blow in a row on the same enemy soldier (less than 2 s
   apart) lands 20 % harder; every 40th pays a ticket */
static int cq11q_n, cq11q_c; static uint32_t cq11q_epoch, cq11q_e, cq11q_t;
static int cq11q_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; char t[48]; int add = 0; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11Q") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || source != p1 || victim < 0x10000u || victim == p1) return d;
    if (cq11q_epoch != cq44_start) { cq11q_epoch = cq44_start; cq11q_n = cq11q_c = 0; cq11q_e = 0; }
    if (!coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    now = coop_now();
    if (cq11q_e == victim && now - cq11q_t < 2000u) ++cq11q_c; else cq11q_c = 1;
    cq11q_e = victim; cq11q_t = now;
    if (cq11q_c < 3) return d;
    ++cq11q_n;
    r = (int64_t)d * 6 / 5; if (r <= d) r = (int64_t)d + 1;
    if (cq11q_n % 40 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0)
        snprintf(t, sizeof t, tt_mode_text("NO LET UP x%d! +%d TICKET", "SIN SOLTARLO x%d! +%d REF."), cq11q_n, add);
    else if (cq11q_n <= 3) snprintf(t, sizeof t, "%s", tt_mode_text("NO LET UP! +20%", "SIN SOLTARLO! +20%"));
    else t[0] = 0;
    if (t[0]) vs_notice_post(t, 1000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11Q] blow %d in a row on %08X: %d -> %d, n %d tickets +%d t %u\n",
        cq11q_c, victim, d, (int)r, cq11q_n, add, now - cq44_start);
    return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11R) the breather (as SV's F11O): player 1 below half health, no blow for 8 s and no enemy soldier within 10 units:
   1 % of his health back a second, up to half */
static int cq11r_told; static int32_t cq11r_hp; static uint32_t cq11r_epoch, cq11r_hit, cq11r_tick;
static void cq11r_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int32_t h, mx, add; int i, foe, near = 0; float x0, y0, z0;
    if (!cq43_solo() || getenv("TT_VS_OLDCQ11R") || cq29_winner || vs_state != 0) return;
    if (cq11r_epoch != cq44_start) { cq11r_epoch = cq44_start; cq11r_told = 0; cq11r_hp = 0; cq11r_hit = 0; cq11r_tick = 0; }
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    h = (int32_t)MEM32(p1 + 0x2FC); mx = (int32_t)MEM32(p1 + 0x300);
    if (h <= 0 || mx <= 0 || mx > 100000 || !cq_alive(p1)) { cq11r_hp = h; cq11r_hit = now; return; }
    if (h < cq11r_hp || !cq11r_hit) cq11r_hit = now;   /* (a blow: the 8 s start again) */
    cq11r_hp = h;
    if (h * 2 >= mx || now - cq11r_hit < 8000u || (int32_t)(now - cq11r_tick) < 0) return;
    cq11r_tick = now + 1000u;
    foe = cq9k_foe(); x0 = MEMF(p1 + 0xF0); y0 = MEMF(p1 + 0xF4); z0 = MEMF(p1 + 0xF8);
    for (i = 0; i < coop_nchars && !near; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz;
        if (e < 0x10000u || e == p1 || !coop_va_ok(e, 0x500u) || !cq_soldier(e, foe) || !cq_alive(e)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
        if (dx * dx + dy * dy <= 100.0f && dz * dz <= 36.0f) near = 1;
    }
    if (near) return;
    add = mx / 100; if (add < 1) add = 1;
    h = h + add > mx / 2 ? mx / 2 : h + add;
    MEM32(p1 + 0x2FC) = (uint32_t)h; cq11r_hp = h;
    if (!cq11r_told) {
        cq11r_told = 1;
        vs_notice_post(tt_mode_text("BREATHER: HEALTH BACK UP TO 50%", "RESPIRO: RECUPERAS VIDA HASTA 50%"), 1800u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11R] breather: hp %d/%d t %u\n", h, mx, now - cq44_start);
}
/* (CQ11S) the charge (as SV's F11P): player 1's first blow on an enemy soldier in each life opens 10 s in which his
   blows land 25 % harder */
static int cq11s_life = -1; static uint32_t cq11s_epoch, cq11s_until;
static int cq11s_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; int life; int64_t r;
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11S") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || source != p1 || victim < 0x10000u || victim == p1) return d;
    if (cq11s_epoch != cq44_start) { cq11s_epoch = cq44_start; cq11s_life = -1; cq11s_until = 0; }
    if (!coop_va_ok(victim, 0x500u) || !cq_soldier(victim, cq9k_foe())) return d;
    now = coop_now();
    life = cq11b_epoch == cq44_start ? cq11b_lives : 0;
    if (cq11s_life != life) {   /* (this life's first blow: the charge) */
        cq11s_life = life; cq11s_until = (now + 10000u) | 1u;
        vs_notice_post(tt_mode_text("CHARGE! +25% FOR 10 S", "A LA CARGA! +25% DURANTE 10 S"), 1300u, 0, 0xFF40A0FFu, 1);   /* (orange) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11S] life %d: first blow, the charge t %u\n", life, now - cq44_start);
    }
    if (!cq11s_until || (int32_t)(now - cq11s_until) >= 0) return d;
    r = (int64_t)d * 5 / 4; if (r <= d) r = (int64_t)d + 1;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11S] charge blow on %08X: %d -> %d life %d\n", victim, d, (int)r, life);
    return r > 2147483647 ? 2147483647 : (int)r;
}
/* (CQ11T) grit (as SV's F11Q): player 1 struck 3 times with less than 1.5 s between blows takes half damage for 3 s
   (then 10 s before it can come again) */
static int cq11t_c, cq11t_n; static uint32_t cq11t_epoch, cq11t_t, cq11t_until, cq11t_said;
static int cq11t_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; int64_t r;
    if (d <= 0 || victim != p1 || source == victim || !cq43_solo() || getenv("TT_VS_OLDCQ11T") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return d;
    now = coop_now();
    if (cq11t_epoch != cq44_start) { cq11t_epoch = cq44_start; cq11t_c = cq11t_n = 0; cq11t_t = cq11t_until = cq11t_said = 0; }
    if (cq11t_until && (int32_t)(now - cq11t_until) < 0) goto half;   /* (its 3 s) */
    if (cq11t_until && now - cq11t_until < 10000u) return d;   /* (the 10 s after) */
    if (cq11t_t && now - cq11t_t < 1500u) ++cq11t_c; else cq11t_c = 1;
    cq11t_t = now;
    if (cq11t_c < 3) return d;
    cq11t_c = 0; cq11t_until = (now + 3000u) | 1u; ++cq11t_n;
    if (!cq11t_said || now - cq11t_said >= 15000u) {
        cq11t_said = now | 1u;
        vs_notice_post(tt_mode_text("GRIT! DAMAGE -50% FOR 3 S", "AGUANTE! DANO -50% DURANTE 3 S"), 1300u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11T] P1 struck 3 times fast: grit for 3 s, n %d t %u\n", cq11t_n, now - cq44_start);
half:
    r = (int64_t)d / 2; if (r < 1) r = 1;
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11T] grit: blow on P1 %d -> %d\n", d, (int)r);
    return (int)r;
}
/* (CQ11U) covering fire (as SV's F11R): player 1's blow on an enemy soldier that struck one of his side's soldiers in
   the last 3 s lands 30 % harder */
static int cq11u_n, cq11u_k; static uint32_t cq11u_epoch, cq11u_be[8], cq11u_t[8], cq11u_said;
static int cq11u_damage(uint32_t victim, uint32_t source, int d)
{
    uint32_t p1 = coop_first_char, now; int k, foe, add = 0; int64_t r; char t[48];
    if (d <= 0 || !cq43_solo() || getenv("TT_VS_OLDCQ11U") || cq29_winner || vs_state != 0) return d;
    if (p1 < 0x10000u || victim < 0x10000u || source < 0x10000u || source == victim) return d;
    if (cq11u_epoch != cq44_start) { cq11u_epoch = cq44_start; cq11u_n = cq11u_k = 0; cq11u_said = 0; memset(cq11u_be, 0, sizeof cq11u_be); memset(cq11u_t, 0, sizeof cq11u_t); }
    if (!coop_va_ok(victim, 0x500u) || !coop_va_ok(source, 0x500u)) return d;
    foe = cq9k_foe(); now = coop_now();
    if (source != p1) {   /* (an enemy soldier striking one of ours: noted) */
        if (victim != p1 && cq_soldier(source, foe) && cq_soldier(victim, !foe)) {
            for (k = 0; k < 8; ++k) if (cq11u_be[k] == source) break;
            if (k == 8) { k = cq11u_k; cq11u_k = (cq11u_k + 1) & 7; }
            cq11u_be[k] = source; cq11u_t[k] = now | 1u;
        }
        return d;
    }
    if (!cq_soldier(victim, foe)) return d;
    for (k = 0; k < 8; ++k) if (cq11u_be[k] == victim && cq11u_t[k] && now - cq11u_t[k] < 3000u) break;
    if (k == 8) return d;
    ++cq11u_n;
    r = (int64_t)d * 13 / 10; if (r <= d) r = (int64_t)d + 1;
    if (cq11u_n % 30 == 0 && (add = cq9_add(cq_player_villain(), 1)) > 0) {
        snprintf(t, sizeof t, tt_mode_text("COVERING YOU x%d! +%d TICKET", "TE CUBRO x%d! +%d REF."), cq11u_n, add);
        vs_notice_post(t, 1200u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    } else if (!cq11u_said || now - cq11u_said >= 12000u) {
        cq11u_said = now | 1u;
        vs_notice_post(tt_mode_text("COVERING YOU! +30%", "TE CUBRO! +30%"), 1000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ11U] P1 covers an ally on %08X: %d -> %d, n %d tickets +%d t %u\n",
        victim, d, (int)r, cq11u_n, add, now - cq44_start);
    return r > 2147483647 ? 2147483647 : (int)r;
}
static char cq10y_grade(int *sc)
{
    int v = cq9c_kills + 5 * cq9c_caps + 4 * cq9c_defs + 5 * cq9c_capk + 4 * cq9d_done + 2 * cq9e_rev - 3 * cq9c_falls;
    if (cq29_winner && cq29_winner != 2 && (cq29_winner < 0) == cq_player_villain()) v += 10;   /* (a win) */
    if (sc) *sc = v;
    return v >= 60 ? 'S' : v >= 40 ? 'A' : v >= 25 ? 'B' : v >= 12 ? 'C' : 'D';
}
static uint32_t cq9c_line(int i, char *t, int n)   /* the results' i-th line: its colour, 0 past the last */
{
    uint32_t ms;
    if (!cq9c_on() || cq9c_epoch != cq44_start) return 0;
    switch (i) {
    case 0:
        if (cq11d_ok()) {   /* (CQ11D) the map's record beside */
            snprintf(t, (size_t)n, tt_mode_text("KILLS %d   FALLS %d   RECORD %d", "BAJAS %d   CAIDAS %d   RECORD %d"), cq9c_kills, cq9c_falls,
                cq9c_kills > cq11d_pk ? cq9c_kills : cq11d_pk);
            return 0xFFFFFFFFu;
        }
        snprintf(t, (size_t)n, tt_mode_text("KILLS %d   FALLS %d", "BAJAS %d   CAIDAS %d"), cq9c_kills, cq9c_falls); return 0xFFFFFFFFu;
    case 1: snprintf(t, (size_t)n, tt_mode_text("BEST STREAK %d   MULTI KILL x%d", "MEJOR RACHA %d   MULTIBAJA x%d"), cq9c_bstreak, cq9c_bmulti < 1 && cq9c_kills ? 1 : cq9c_bmulti); return 0xFFFFFFFFu;
    case 2:
        if (cq9l_count() > 0) snprintf(t, (size_t)n, tt_mode_text("TAKEN %d  DEFENDED %d  SUPPLIES %d", "TOMADOS %d  DEFENDIDOS %d  SUMINISTROS %d"), cq9c_caps, cq9c_defs, cq9l_count());   /* (CQ9L2) */
        else snprintf(t, (size_t)n, tt_mode_text("POINTS TAKEN %d   DEFENDED %d", "PUNTOS TOMADOS %d   DEFENDIDOS %d"), cq9c_caps, cq9c_defs);
        return 0xFFFFFFFFu;
    case 3: snprintf(t, (size_t)n, tt_mode_text("CAPTAINS %d  OBJECTIVES %d  REVENGES %d", "CAPITANES %d  OBJETIVOS %d  VENGANZAS %d"), cq9c_capk, cq9d_done, cq9e_rev); return 0xFF40C0FFu;
    case 4: ms = cq9c_last - cq44_start;
        if (!getenv("TT_VS_OLDCQ10Y")) {   /* (CQ10Y) the grade */
            char g = cq10y_grade(0);
            snprintf(t, (size_t)n, tt_mode_text("TIME %u:%02u   RATING %c%s", "TIEMPO %u:%02u   VALORACION %c%s"), ms / 60000u, ms / 1000u % 60u, g,
                cq11d_ok() && cq11d_newscore ? "   RECORD!" : "");   /* (CQ11D) */
            return g == 'S' ? 0xFF40C0FFu : g == 'A' ? 0xFF40FF80u : g == 'B' ? 0xFFFFFFFFu : g == 'C' ? 0xFFC8E0E8u : 0xFF909090u;   /* (gold, green, white, pale, grey) */
        }
        snprintf(t, (size_t)n, tt_mode_text("TIME %u:%02u", "TIEMPO %u:%02u"), ms / 60000u, ms / 1000u % 60u); return 0xFFC8E0E8u;
    case 5: case 6: case 7: {   /* (CQ11A) the arc, (CQ11B) the lives, then the medals */
        int k = i - 5;
        if (cq11a_ok() && k-- == 0) {
            snprintf(t, (size_t)n, tt_mode_text("MARGIN +%d / %d   LEAD CHANGES %d", "MARGEN +%d / %d   CAMBIOS DE LIDER %d"),
                cq11a_best, cq11a_worst, cq10t_epoch == cq44_start ? cq10t_n : 0);
            return 0xFFC8E0E8u;   /* (pale) */
        }
        if (cq11b_ok() && k-- == 0) { cq11b_line(t, n); return 0xFFC8E0E8u; }   /* (pale) */
        return k == 0 ? cq9f_medals(t, n) : 0;   /* (CQ9F) */
    }
    default: return 0;
    }
}
/* (CQ9G) the arrow storm */
static uint32_t cq9g_epoch, cq9g_t;
static int cq9g_volley;
static int cq9g_on(void) { return !getenv("TT_VS_OLDCQ9G") && cq43_solo(); }
static void cq9g_sync(void) { if (cq9g_epoch != cq44_start) { cq9g_epoch = cq44_start; cq9g_volley = 0; cq9g_t = 0; } }
static void cq9g_arm(uint32_t now)
{
    if (!cq9g_on() || cq29_winner || vs_state != 0) return;
    cq9g_sync();
    if (cq9g_volley) return;
    cq9g_volley = 1; cq9g_t = (now + 1200u) | 1u;
    vs_notice_post(cq_player_villain() ? tt_mode_text("7 IN A ROW: BLACK ARROW STORM!", "RACHA DE 7: LLUVIA DE FLECHAS NEGRAS!")
        : tt_mode_text("7 IN A ROW: ELVEN ARROW STORM!", "RACHA DE 7: LLUVIA DE FLECHAS ELFICAS!"), 2200u, 1, 0xFF40C0FFu, 1);   /* (gold, ABGR) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9G] storm armed t %u\n", now - cq44_start);
}
static void cq9g_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int enemy = cq9k_foe(), i, hit = 0;   /* (CQ9K) */
    if (!cq9g_on()) return;
    cq9g_sync();
    if (!cq9g_volley || (int32_t)(now - cq9g_t) < 0) return;
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) { cq9g_volley = 0; return; }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy, dz; int32_t mx, hp, d;
        if (!cq_soldier(e, enemy) || coop_is_lurtz(e) || coop_boss_kind(e) || !cq_alive(e)) continue;
        dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4); dz = MEMF(e + 0xF8) - MEMF(p1 + 0xF8);
        if (!(dx * dx + dy * dy <= 24.0f * 24.0f) || dz * dz > 144.0f) continue;
        mx = (int32_t)MEM32(e + 0x300u); hp = (int32_t)MEM32(e + 0x2FCu);
        if (mx <= 0 || mx > 100000 || hp <= 1) continue;
        d = mx / 4; if (d < 1) d = 1;
        if (hp - d < 1) d = hp - 1;
        MEM32(e + 0x2FCu) = (uint32_t)(hp - d); ++hit;
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9G] volley %d t %u hit %d\n", cq9g_volley, now - cq44_start, hit);
    if (cq9g_volley == 1) {
        char t[48];
        if (hit > 0) snprintf(t, sizeof t, tt_mode_text("THE ARROWS FALL: %d HIT", "CAEN LAS FLECHAS: %d HERIDOS"), hit);
        else snprintf(t, sizeof t, "%s", tt_mode_text("THE ARROWS FALL", "CAEN LAS FLECHAS"));
        vs_notice_post(t, 1400u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (++cq9g_volley > 3) cq9g_volley = 0;
    else cq9g_t = (now + 1000u) | 1u;
}
/* (CQ9D) the timed objective */
static uint32_t cq9d_epoch, cq9d_next, cq9d_t, cq9d_limit;
static int cq9d_point = -1;
/* (CQ9F) the counter-attack: a lost point to take back */
static int cq9d_kind, cq9f_prev[CQ_MAXPTS], cq9f_retaken;
static uint32_t cq9f_end;
static int cq9f_on(void) { return !getenv("TT_VS_OLDCQ9F") && cq43_solo(); }
static int cq9f_watch(int np, int ps)   /* a point of ps' lost since the last frame, or -1 */
{
    int j, lost = -1;
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
        int o = cq29_points[j].owner;
        if (cq9f_prev[j] != 0x7F7F7F7F && cq9f_prev[j] == ps && o != ps && lost < 0) lost = j;
        cq9f_prev[j] = o;
    }
    return lost;
}
static int cq9d_on(void) { return !getenv("TT_VS_OLDCQ9D") && cq43_solo(); }
static void cq9d_sync(void)
{
    if (cq9d_epoch == cq44_start) return;
    cq9d_epoch = cq44_start; cq9d_next = cq44_start + 40000u; cq9d_point = -1; cq9d_done = 0;
    cq9d_kind = 0; cq9f_end = 0; cq9f_retaken = 0; memset(cq9f_prev, 0x7F, sizeof cq9f_prev);   /* (CQ9F) */
}
static uint32_t cq14l_objective_stamp(uint32_t now)
{
    if (!now || getenv("TT_VS_OLDCQ14L")) return now | 1u;
    if (!(now & 1u) && getenv("TT_VS_CQLOG")) tt_dbg("[CQ14L] t %u objective countdown starts at full duration\n", now);
    return now;
}

/* (CQ2O) a failed objective: the next one another point if there is one. L8_L_cq_r4 had 7 of its 8 objectives "failed C"
 * (C by the foe's base, always the nearest not ours), L10 r10 8 "failed B": the same order every 45 s, never done.
 * TT_VS_OLDCQ2O=1: always the nearest, as before */
static int cq2o_bad = -1; static uint32_t cq2o_ep;
static void cq9d_frame(uint32_t now)
{
    int np = cq45_npoints(), ps = cq_player_villain() ? -1 : 1, j, best = -1;
    char t[64]; float bd = 1e18f;
    if (!cq9d_on() || cq29_winner || vs_state != 0) return;
    cq9d_sync();
    {   /* (CQ9F) a point lost: the counter-attack */
        int lost = cq9f_watch(np, ps); uint32_t el9 = now - cq44_start;
        if (lost >= 0 && cq9d_point < 0 && cq9f_on() && (!cq9f_end || now - cq9f_end >= 20000u)
            && el9 < cq_match_ms() && cq_match_ms() - el9 >= 70000u) {
            cq9d_point = lost; cq9d_t = cq14l_objective_stamp(now); cq9d_limit = 60000u; cq9d_kind = 1;
            snprintf(t, sizeof t, tt_mode_text("COUNTER-ATTACK: RETAKE %c IN 60 S", "CONTRAATAQUE: RECUPERA %c EN 60 S"), 'A' + lost);
            cq14d_post(t, 2600u, 1, 0xFF40A0FFu, CQ14D_OBJECTIVE);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9F] counter-attack t %u point %c owner %d\n", el9, 'A' + lost, cq29_points[lost].owner);
            return;
        }
    }
    if (cq9d_point >= 0) {
        if (cq9d_point >= np) { cq9d_point = -1; return; }
        if (cq29_points[cq9d_point].owner == ps) {
            int add = cq9_add(cq_player_villain(), 5);
            cq_earn_merit(1); ++cq9d_done; if (cq9d_kind) ++cq9f_retaken;
            if (cq9d_kind && add > 0) snprintf(t, sizeof t, tt_mode_text("POINT RETAKEN! +%d TICKETS", "PUNTO RECUPERADO! +%d REFUERZOS"), add);   /* (CQ9F) */
            else if (cq9d_kind) snprintf(t, sizeof t, "%s", tt_mode_text("POINT RETAKEN!", "PUNTO RECUPERADO!"));
            else if (add > 0) snprintf(t, sizeof t, tt_mode_text("OBJECTIVE DONE! +%d TICKETS", "OBJETIVO CUMPLIDO! +%d REFUERZOS"), add);
            else snprintf(t, sizeof t, "%s", tt_mode_text("OBJECTIVE DONE!", "OBJETIVO CUMPLIDO!"));
            cq14d_post(t, 2200u, 1, 0xFF40FF80u, CQ14D_OBJECTIVE);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9D] done t %u point %c in %u ms tickets +%d\n", now - cq44_start, 'A' + cq9d_point, now - cq9d_t, add);
            cq9d_point = -1; cq9d_next = now + 45000u; cq9f_end = now | 1u; cq9d_kind = 0; cq2o_bad = -1;
        } else if (now - cq9d_t >= cq9d_limit) {
            if (!cq9d_kind) { cq2o_bad = cq9d_point; cq2o_ep = cq44_start; }   /* (CQ2O) */
            vs_notice_post(tt_mode_text("OBJECTIVE FAILED", "OBJETIVO FALLIDO"), 1600u, 0, 0xFF3030FFu, 1);   /* (red) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9D] failed t %u point %c\n", now - cq44_start, 'A' + cq9d_point);
            cq9d_point = -1; cq9d_next = now + 45000u; cq9f_end = now | 1u; cq9d_kind = 0;
        }
        return;
    }
    if ((int32_t)(now - cq9d_next) < 0 || coop_down[0] || vs_fell[0] || !cq_alive(coop_first_char)) return;
    if (now - cq44_start >= cq_match_ms() || cq_match_ms() - (now - cq44_start) < 100000u) return;
    if (cqdir_wait(now, -1)) { cq9d_next = now + 10000u; return; }   /* (CQ10G) not over the pennant or the messenger */
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
        float dx, dy, d2;
        if (cq29_points[j].owner == ps) continue;
        dx = cq29_points[j].p[0] - MEMF(coop_first_char + 0xF0); dy = cq29_points[j].p[1] - MEMF(coop_first_char + 0xF4);
        d2 = dx * dx + dy * dy;
        if (j == cq2o_bad && cq2o_ep == cq44_start && !getenv("TT_VS_OLDCQ2O")) d2 += 1e12f;   /* (CQ2O) last only */
        if (d2 < bd) { bd = d2; best = j; }
    }
    if (best < 0) { cq9d_next = now + 10000u; return; }   /* (all ours: again in 10 s) */
    if (bd >= 1e12f) { bd -= 1e12f; if (bd < 0.0f) bd = 0.0f; }
    cq9d_point = best; cq9d_t = cq14l_objective_stamp(now); cq9d_limit = 90000u; cq9d_kind = 0;
    snprintf(t, sizeof t, tt_mode_text("OBJECTIVE: TAKE %c IN %u S", "OBJETIVO: TOMA %c EN %u S"), 'A' + best, cq9d_limit / 1000u);
    cq14d_post(t, 2600u, 1, 0xFF40C0FFu, CQ14D_OBJECTIVE);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9D] objective t %u point %c owner %d at %.1f u\n", now - cq44_start, 'A' + best, cq29_points[best].owner, sqrtf(bd));
}
static void cq9d_hud(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el; char t[40]; uint32_t now = coop_now(), el9, left;
    if (!cq9d_on() || cq9d_point < 0 || cq9d_epoch != cq44_start || cq29_winner || vs_state != 0 || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    el9 = now - cq9d_t; left = el9 < cq9d_limit ? (cq9d_limit - el9 + 999u) / 1000u : 0u;
    if (cq9d_kind) snprintf(t, sizeof t, tt_mode_text("RETAKE %c  %u S", "RECUPERA %c  %u S"), 'A' + cq9d_point, left);   /* (CQ9F) */
    else snprintf(t, sizeof t, tt_mode_text("OBJECTIVE: TAKE %c  %u S", "OBJETIVO: TOMA %c  %u S"), 'A' + cq9d_point, left);
    if (cq19u_on()) { if (!vs_text[0] || (int32_t)(vs_banner_until-now)<=0 || cq19u_rank(vs_text)!=3) cq19u_hint(1,left<=15u?0xFF3030FFu:0xFF40C0FFu,t); return; }
    cqhl_fixing = 1;   /* (CQHL) a fixed banner */
    cq_hud_wtext(el, tmpl, 262, cq6s_on() ? 112 : 84, 250, 32, left <= 15u && ((now / 300u) & 1u) ? 0xFF3030FFu : cq9d_kind ? 0xFF40A0FFu : 0xFF40C0FFu, t);
    cqhl_fixing = 0;
}
/* (CQ10I) to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight */
static uint32_t cq10i_epoch, cq10i_away, cq10i_tick; static int cq10i_pt = -1, cq10i_up, cq10i_said; static float cq10i_p[3];
static int cq10i_on(void) { return cq43_solo() && cq44_simple() && !getenv("TT_VS_OLDCQ10I"); }
static void cq10i_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char, nb = 0; int i, j, foe, ps, best = -1; float px, py, nd = 1e30f, bs = -1.0f;
    if (!cq10i_on()) return;
    if (cq10i_epoch != cq44_start) { cq10i_epoch = cq44_start; cq10i_away = cq10i_tick = 0; cq10i_up = 0; cq10i_pt = -1; cq10i_said = 0; }
    if (cq29_winner || vs_state != 0 || cq9p_down() || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || !cq_alive(p1) || coop_down[0] || vs_fell[0]
        || (cq9d_point >= 0 && cq9d_epoch == cq44_start)) { cq10i_away = 0; cq10i_up = 0; return; }   /* (the objective has its own mark) */
    if (now - cq10i_tick < 500u) return;
    cq10i_tick = now;
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4);
    foe = cq9k_foe(); ps = cq_player_villain() ? -1 : 1;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t a = coop_chars[i]; float dx, dy, d2;
        if (!cq_soldier(a, foe)) continue;
        dx = MEMF(a + 0xF0) - px; dy = MEMF(a + 0xF4) - py; d2 = dx * dx + dy * dy;
        if (d2 < nd) { nd = d2; nb = a; }
    }
    if (nd <= 25.0f * 25.0f || (!getenv("TT_VS_OLDCQ10J") && ((cq10j_hurt && now - cq10j_hurt < 6000u)
        || (cq29_inside >= 0 && cq29_inside < cq45_npoints() && cq29_points[cq29_inside].owner != ps)))) { cq10i_away = 0; cq10i_up = 0; return; }   /* (CQ10J) hurt under 6 s ago (a captain, a hero), or taking a point */
    if (!cq10i_away) { cq10i_away = now | 1u; return; }
    if (now - cq10i_away < 12000u) return;
    for (j = 0; j < cq45_npoints() && j < CQ_MAXPTS; ++j) {   /* (the fight: foes in a point, both sides there worth more, the near first) */
        int f = ps > 0 ? cq29_points[j].v : cq29_points[j].h, o = ps > 0 ? cq29_points[j].h : cq29_points[j].v; float dx, dy, sc;
        if (f <= 0) continue;
        dx = cq29_points[j].p[0] - px; dy = cq29_points[j].p[1] - py;
        sc = (float)(f + (o > 0 ? 2 * (f < o ? f : o) : 0)) * 100.0f / (40.0f + sqrtf(dx * dx + dy * dy));
        if (sc > bs) { bs = sc; best = j; }
    }
    if (best >= 0) { cq10i_pt = best; memcpy(cq10i_p, cq29_points[best].p, sizeof cq10i_p); }
    else if (nb) { cq10i_pt = -1; cq10i_p[0] = MEMF(nb + 0xF0); cq10i_p[1] = MEMF(nb + 0xF4); cq10i_p[2] = MEMF(nb + 0xF8); }
    else { cq10i_up = 0; return; }
    if (!cq10i_up && getenv("TT_VS_CQLOG")) tt_dbg("[CQ10I] to the fight t %u point %d nearest foe %.0f u\n", now - cq44_start, cq10i_pt, nb ? sqrtf(nd) : -1.0f);
    if (!cq10i_up && !cq10i_said) {
        cq10i_said = 1;
        vs_notice_post(tt_mode_text("NO FOES NEAR: FOLLOW THE MARK TO THE FIGHT", "SIN ENEMIGOS CERCA: SIGUE LA MARCA A LA LUCHA"), 2000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    cq10i_up = 1;
}
static void cq10i_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char; float pm[5], kk, x, y, dx, dy; char t[40]; int d;
    if (!cq10i_on() || cq10i_epoch != cq44_start || !cq10i_up || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || cq10i_pt >= cq45_npoints()) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = cq10i_p[0] - MEMF(p1 + 0xF0); dy = cq10i_p[1] - MEMF(p1 + 0xF4); d = (int)sqrtf(dx * dx + dy * dy);
    if (cq10i_pt >= 0) snprintf(t, sizeof t, tt_mode_text("FIGHT AT %c %d", "LUCHA EN %c %d"), 'A' + cq10i_pt, d);
    else snprintf(t, sizeof t, tt_mode_text("FOES %d", "ENEMIGOS %d"), d);
    if (coop_project(cq10i_p[0], cq10i_p[1], cq10i_p[2] + 6.0f, &x, &y) && x >= 30.0f && x <= 610.0f && y >= 20.0f && y <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        x = 320.0f + (x - 320.0f) * kk; y = 240.0f + (y - 240.0f) / 0.93f;
    } else if (!cq9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), cq10i_p[0], cq10i_p[1], 245.0f, 180.0f, &x, &y, NULL)) return;   /* (out of sight: at the edge, its way) */
    if (cq10i_pt >= 0) y -= 28.0f;   /* (over the point's own letter) */
    if (!getenv("TT_VS_OLDREV4H") && y < 126.0f) y = 126.0f;   /* (REV4H) not up among the swords and the score box */
    cq9q_avoid(x, &y, 75.0f);   /* (U203H) */
    cq_hud_wtext(el, tmpl, (int)x - 75, (int)y - 12, 150, 24, (now / 500u) & 1u ? 0xFF40E0FFu : 0xFF40A0FFu, t);   /* (yellow and orange, slow) */
}
/* (CQ9E) healing at your points, the nemesis */
static uint32_t cq9e_epoch, cq9e_tick, cq9e_nem, cq9e_nem_t, cq9e_nem_name;
static int cq9e_was_down, cq9e_said;
static int cq9e_on(void) { return !getenv("TT_VS_OLDCQ9E") && cq43_solo(); }
static void cq9e_sync(void)
{
    if (cq9e_epoch == cq44_start) return;
    cq9e_epoch = cq44_start; cq9e_tick = 0; cq9e_nem = cq9e_nem_t = 0; cq9e_was_down = 0; cq9e_said = 0; cq9e_rev = 0;
}
static uint32_t cq9e_who(uint32_t src)   /* a blow's maker: an arrow's, its owner */
{
    if (src < 0x10000u || !coop_va_ok(src, 0x500u)) return 0;
    if (src != coop_first_char && !cq_party_actor(src) && !cq_soldier(src, 0) && !cq_soldier(src, 1)) src = MEM32(src + 0x11Cu);
    return src >= 0x10000u && coop_va_ok(src, 0x500u) ? src : 0;
}
static void cq9e_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int down, pv, ps, j, enemy_in; int32_t mx, cap, hp, add;
    if (!cq9e_on()) return;
    cq9e_sync();
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    pv = cq_player_villain(); ps = pv ? -1 : 1;
    down = coop_down[0] || vs_fell[0] || !cq_alive(p1);
    if (down && !cq9e_was_down) {   /* felled: who did it */
        uint32_t k = cq9e_who(MEM32(p1 + 0x4BCu));
        cq9e_nem = 0;
        if (k && k != p1 && cq_soldier(k, cq9k_foe()) && cq_alive(k)) {   /* (CQ9K) */
            cq9e_nem = k; cq9e_nem_name = MEM32(k + 0x18u); cq9e_nem_t = 0;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9E] nemesis %08X t %u\n", k, now - cq44_start);
        }
    }
    cq9e_was_down = down;
    if (cq9e_nem) {
        if (!coop_va_ok(cq9e_nem, 0x500u) || MEM32(cq9e_nem + 0x18u) != cq9e_nem_name || !cq_alive(cq9e_nem)) cq9e_nem = 0;
        else if (!down && !cq9e_nem_t) {
            static uint32_t said;   /* (CQ13N) the nemesis said at most once in 2 minutes */
            cq9e_nem_t = now | 1u;
            if (!cq13n_quiet() || !said || now - said >= 120000u) said = now | 1u, vs_notice_post(tt_mode_text("YOUR SLAYER IS MARKED: REVENGE!", "TU VERDUGO ESTA MARCADO: VENGATE!"), 1800u, 0, 0xFF40A0FFu, 1);   /* (orange, ABGR) */
        } else if (cq9e_nem_t && now - cq9e_nem_t >= 45000u) {
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9E] nemesis %08X gone unavenged t %u\n", cq9e_nem, now - cq44_start);
            cq9e_nem = 0;
        }
    }
    /* the healing */
    j = cq29_inside;
    if (down || j < 0 || j >= cq45_npoints() || cq29_points[j].owner != ps) { cq9e_tick = 0; return; }
    enemy_in = pv ? cq29_points[j].h : cq29_points[j].v;
    if (enemy_in > 0) { cq9e_tick = 0; return; }
    if (!cq9e_tick) { cq9e_tick = now | 1u; return; }
    if (now - cq9e_tick < 500u) return;
    cq9e_tick = now | 1u;
    mx = (int32_t)MEM32(p1 + 0x300u); hp = (int32_t)MEM32(p1 + 0x2FCu);
    cap = cq_merit_enabled() && !cq_promoted ? mx / 2 : mx;   /* (the soldier's cap, as cq29's) */
    if (mx <= 0 || mx >= 50000 || hp <= 0 || hp >= cap) return;
    add = cap / 50; if (add < 1) add = 1;
    MEM32(p1 + 0x2FCu) = (uint32_t)(hp + add > cap ? cap : hp + add);
    if (!cq9e_said) {
        cq9e_said = 1;
        vs_notice_post(tt_mode_text("YOUR POINT HEALS YOU", "TU PUNTO TE CURA"), 1600u, 0, 0xFF40FF80u, 1);   /* (green) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9E] healing at %c t %u hp %d of %d\n", 'A' + j, now - cq44_start, hp, cap);
    }
}
static void cq9e_slain(uint32_t e)   /* an enemy player 1 slew */
{
    char t[64]; int add;
    cq9y_drop(e);   /* (CQ9Y) */
    cq10a_slain(e);   /* (CQ10A) */
    cq11f_slain(e);   /* (CQ11F) the bow */
    if (!cq9e_on() || !cq9e_nem || e != cq9e_nem || cq29_winner || vs_state != 0 || cq9e_epoch != cq44_start) return;
    cq9e_nem = 0; ++cq9e_rev;
    add = cq9_add(cq_player_villain(), 3); cq_earn_merit(1);
    if (add > 0) snprintf(t, sizeof t, tt_mode_text("REVENGE! +%d TICKETS", "VENGANZA! +%d REFUERZOS"), add);
    else snprintf(t, sizeof t, "%s", tt_mode_text("REVENGE!", "VENGANZA!"));
    vs_notice_post(t, 2000u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9E] revenge on %08X t %u tickets +%d\n", e, coop_now() - cq44_start, add);
}
static void cq9e_draw(uint32_t tmpl)   /* "VENGANZA" over the nemesis, red */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy, up; uint32_t c = cq9e_nem, now = coop_now();
    if (!cq9e_on() || !c || !cq9e_nem_t || cq9e_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu)
        || !coop_va_ok(c, 0x500u) || !cq_alive(c)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    up = c == cq9b_cap ? 9.5f : 7.5f;   /* (above the captain's mark when it is him) */
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + up, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 50.0f && fx <= 590.0f && fy >= 100.0f && fy <= 460.0f)) return;
    cq_hud_wtext(el, tmpl, (int)fx - 60, (int)fy - 14, 120, 28, (now / 300u) & 1u ? 0xFF3030FFu : 0xA03030FFu, tt_mode_text("REVENGE", "VENGANZA"));
}
/* (CQ9R) low health: where to heal */
static void cq9r_hud(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el; char t[56]; uint32_t p1 = coop_first_char, now = coop_now(), col = 0xFF3030FFu;   /* (red, ABGR) */
    int32_t hp, mx, cap; int pv, ps, j, best = -1, np = cq45_npoints(); float bd = 1e18f;
    if (cq19u_on() && (cq19u_menu() || cq19_offer || cq19u_loading_bow())) return;
    if (getenv("TT_VS_OLDCQ9R") || !cq43_solo() || cq29_winner || vs_state != 0 || !coop_va_ok(tmpl, 0xDCu)
        || p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0] || !cq_alive(p1)) return;
    mx = (int32_t)MEM32(p1 + 0x300u); hp = (int32_t)MEM32(p1 + 0x2FCu);
    cap = cq_merit_enabled() && !cq_promoted ? mx / 2 : mx;   /* (the soldier's cap, as CQ9E's) */
    if (mx <= 0 || mx >= 50000 || cap <= 0 || hp <= 0 || hp * 4 > cap) return;
    pv = cq_player_villain(); ps = pv ? -1 : 1;
    snprintf(t, sizeof t, "%s", tt_mode_text("LOW HEALTH", "VIDA BAJA"));
    if (cq9e_on()) {
        j = cq29_inside;
        if (j >= 0 && j < np && j < CQ_MAXPTS && cq29_points[j].owner == ps) {
            if ((pv ? cq29_points[j].h : cq29_points[j].v) > 0) snprintf(t, sizeof t, "%s", tt_mode_text("LOW HEALTH - CLEAR THE POINT", "VIDA BAJA - LIMPIA EL PUNTO"));
            else { snprintf(t, sizeof t, "%s", tt_mode_text("LOW HEALTH - HEALING", "VIDA BAJA - CURANDOTE")); col = 0xFF40FF80u; }   /* (green) */
        } else {
            for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
                float dx, dy, d2;
                if (cq29_points[j].owner != ps) continue;
                dx = cq29_points[j].p[0] - MEMF(p1 + 0xF0); dy = cq29_points[j].p[1] - MEMF(p1 + 0xF4); d2 = dx * dx + dy * dy;
                if (d2 < bd) { bd = d2; best = j; }
            }
            if (best >= 0) snprintf(t, sizeof t, tt_mode_text("LOW HEALTH - HEAL AT %c (%d)", "VIDA BAJA - CURATE EN %c (%d)"), 'A' + best, (int)sqrtf(bd));
        }
    }
    if (col != 0xFF40FF80u && (now % 700u) >= 450u) return;   /* (blinking, mostly on) */
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (cq19u_on()) cq19u_hint(4,col,t);
    else cq_hud_text(el, tmpl, 100, 340, 440, 32, col, t);
}
/* (CQ9L) the supply crate */
#define CQ9L_LIFE 60000u
static uint32_t cq9l_epoch, cq9l_t, cq9l_next; static float cq9l_p[3]; static int cq9l_up, cq9l_n, cq9l_mine;
static int cq9l_on(void) { return !getenv("TT_VS_OLDCQ9L") && cq43_solo() && cq44_simple() && cq45_npoints() >= 2; }
static int cq9l_place(uint32_t now)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int n = cq45_npoints(), a, b, k; float m[2], p[3], dx, dy, d2, x0, y0; uint32_t p1 = coop_first_char;
    if (n < 2 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return 0;
    x0 = MEMF(p1 + 0xF0); y0 = MEMF(p1 + 0xF4);
    a = (int)((now >> 6) % (uint32_t)n);
    for (b = 0; b < n; ++b) if (b != a && cq29_points[b].owner != cq29_points[a].owner) break;   /* (between two sides' points if it can) */
    if (b >= n) b = (a + 1) % n;
    m[0] = (cq29_points[a].p[0] + cq29_points[b].p[0]) * 0.5f; m[1] = (cq29_points[a].p[1] + cq29_points[b].p[1]) * 0.5f;
    for (k = 0; k < 12; ++k) {
        if (!tt_vs_spot_from(m[0], m[1], 0.0f, 4.0f + 3.0f * (float)k, 40.0f, p)) continue;
        if (!sv26_ground26(p, 2.0f, 4.0f) || vs_union_walk(p[0], p[1]) != 1 || sv_f4h_reach(p, 0) == 0) continue;
        dx = p[0] - x0; dy = p[1] - y0; d2 = dx * dx + dy * dy;
        if (d2 < 20.0f * 20.0f || d2 > 120.0f * 120.0f) continue;
        memcpy(cq9l_p, p, sizeof p);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9L] crate between %c and %c at %.1f %.1f %.1f, %.0f u from P1, try %d\n", 'A' + a, 'A' + b, p[0], p[1], p[2], sqrtf(d2), k);
        return 1;
    }
    if (!getenv("TT_VS_OLDCQ2K")) {   /* (CQ2K) Amon Hen's points are ~170 u apart: the one midpoint 20-120 u from P1 failed
         * 67 times in L8_L_cq_r4 (63 in L6_L_cq_i4), one crate in 22 min. Then every pair's midpoint, every point, and the
         * way from P1 to the nearest point; a second pass up to 180 u. TT_VS_OLDCQ2K=1: the one midpoint, as before */
        float c[CQ_MAXPTS * CQ_MAXPTS + CQ_MAXPTS + 1][2]; int nc = 0, pass, near = -1, i, j; float nd = 1e30f;
        if (n > CQ_MAXPTS) n = CQ_MAXPTS;
        for (i = 0; i < n; ++i) for (j = i + 1; j < n; ++j) { c[nc][0] = (cq29_points[i].p[0] + cq29_points[j].p[0]) * 0.5f; c[nc][1] = (cq29_points[i].p[1] + cq29_points[j].p[1]) * 0.5f; ++nc; }
        for (i = 0; i < n; ++i) {
            c[nc][0] = cq29_points[i].p[0]; c[nc][1] = cq29_points[i].p[1]; ++nc;
            dx = cq29_points[i].p[0] - x0; dy = cq29_points[i].p[1] - y0; d2 = dx * dx + dy * dy;
            if (d2 < nd) { nd = d2; near = i; }
        }
        if (near >= 0) { c[nc][0] = (cq29_points[near].p[0] + x0) * 0.5f; c[nc][1] = (cq29_points[near].p[1] + y0) * 0.5f; ++nc; }
        for (pass = 0; pass < 2; ++pass) {
            float hi = pass ? 180.0f : 120.0f; int start = (int)((now >> 8) % (uint32_t)nc), q;
            for (q = 0; q < nc; ++q) {
                int ci = (start + q) % nc;
                for (k = 0; k < 6; ++k) {
                    if (!tt_vs_spot_from(c[ci][0], c[ci][1], 0.0f, 6.0f + 5.0f * (float)k, 40.0f, p)) continue;
                    if (!sv26_ground26(p, 2.0f, 4.0f) || vs_union_walk(p[0], p[1]) != 1 || sv_f4h_reach(p, 0) == 0) continue;
                    dx = p[0] - x0; dy = p[1] - y0; d2 = dx * dx + dy * dy;
                    if (d2 < 20.0f * 20.0f || d2 > hi * hi) continue;
                    memcpy(cq9l_p, p, sizeof p);
                    tt_dbg("[CQ2K] crate at %.1f %.1f %.1f, %.0f u from P1 (centre %d of %d, pass %d)\n", p[0], p[1], p[2], sqrtf(d2), ci, nc, pass);
                    return 1;
                }
            }
        }
    }
    return 0;
}
static void cq9l_frame(uint32_t now)
{
    uint32_t p1 = coop_first_char; int i, pv, foe, add; char t[64]; float dx, dy, dz;
    if (!cq9l_on()) return;
    if (cq9l_epoch != cq44_start) { cq9l_epoch = cq44_start; cq9l_up = 0; cq9l_n = cq9l_mine = 0; cq9l_next = (cq44_start + 120000u) | 1u; }
    if (cq29_winner || vs_state != 0 || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    pv = cq_player_villain(); foe = cq9k_foe();
    if (!cq9l_up && cqpr_is(CQPR_CRATES) && (int32_t)(cq9l_next - now) > 45000) cq9l_next = (now + 45000u) | 1u;   /* (CQPROF) */
    if (!cq9l_up) {
        if ((int32_t)(now - cq9l_next) < 0 || now - cq44_start + 75000u >= cq_match_ms()) return;
        if (cqdir_wait(now, 0)) { cq9l_next = (now + 10000u) | 1u; return; }   /* (CQ10G) */
        if (!cq9l_place(now)) {
            cq9l_next = (now + 10000u) | 1u;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9L] no spot for the crate t %u\n", now - cq44_start);
            return;
        }
        cq9l_up = 1; cq9l_t = now | 1u; ++cq9l_n; cqdir_mark(now);
        vs_notice_post(tt_mode_text("SUPPLIES DROPPED: RUN!", "SUMINISTROS LANZADOS: CORRE!"), 2400u, 1, 0xFF40C0FFu, 1);   /* (gold, ABGR) */
        return;
    }
    if (now - cq9l_t >= CQ9L_LIFE) {
        cq9l_up = 0; cq9l_next = (now + cqpr_gap(CQPR_CRATES, 150000u)) | 1u;
        vs_notice_post(tt_mode_text("THE SUPPLIES ARE LOST", "LOS SUMINISTROS SE PIERDEN"), 1400u, 0, 0xFF40E0FFu, 1);
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9L] crate lost t %u\n", now - cq44_start);
        return;
    }
    if (cq_alive(p1) && !coop_down[0] && !vs_fell[0]) {
        dx = MEMF(p1 + 0xF0) - cq9l_p[0]; dy = MEMF(p1 + 0xF4) - cq9l_p[1]; dz = MEMF(p1 + 0xF8) - cq9l_p[2];
        if (dx * dx + dy * dy <= 3.5f * 3.5f && dz * dz <= 16.0f) {
            int32_t mx = (int32_t)MEM32(p1 + 0x300u), hp = (int32_t)MEM32(p1 + 0x2FCu), cap = cq_merit_enabled() && !cq_promoted ? mx / 2 : mx;
            if (mx > 0 && mx < 50000 && hp > 0 && hp < cap) MEM32(p1 + 0x2FCu) = (uint32_t)cap;
            add = cq9_add(pv, 5); cq_earn_merit(1); ++cq9l_mine;
            if (add > 0) snprintf(t, sizeof t, tt_mode_text("SUPPLIES! FULL LIFE +%d TICKETS", "SUMINISTROS! VIDA LLENA +%d REFUERZOS"), add);
            else snprintf(t, sizeof t, "%s", tt_mode_text("SUPPLIES! FULL LIFE", "SUMINISTROS! VIDA LLENA"));
            vs_notice_post(t, 2200u, 1, 0xFF40FF80u, 1);   /* (green) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9L] P1 took the crate t %u after %u ms tickets +%d\n", now - cq44_start, now - cq9l_t, add);
            cq9l_up = 0; cq9l_next = (now + cqpr_gap(CQPR_CRATES, 150000u)) | 1u;
            return;
        }
    }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i];
        if (!cq_soldier(e, foe)) continue;
        dx = MEMF(e + 0xF0) - cq9l_p[0]; dy = MEMF(e + 0xF4) - cq9l_p[1]; dz = MEMF(e + 0xF8) - cq9l_p[2];
        if (dx * dx + dy * dy > 9.0f || dz * dz > 16.0f) continue;
        add = cq9_add(!pv, 3);
        if (add > 0) snprintf(t, sizeof t, tt_mode_text("THE ENEMY TOOK THE SUPPLIES: +%d", "EL ENEMIGO SE LLEVO LOS SUMINISTROS: +%d"), add);
        else snprintf(t, sizeof t, "%s", tt_mode_text("THE ENEMY TOOK THE SUPPLIES", "EL ENEMIGO SE LLEVO LOS SUMINISTROS"));
        vs_notice_post(t, 2000u, 0, 0xFF3030FFu, 1);   /* (red) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9L] enemy %08X took the crate t %u tickets +%d\n", e, now - cq44_start, add);
        cq9l_up = 0; cq9l_next = (now + cqpr_gap(CQPR_CRATES, 150000u)) | 1u;
        return;
    }
}
static void cq9l_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy, hx, hy, dx, dy; uint32_t now = coop_now(), p1 = coop_first_char; char t[32];
    if (!cq9l_on() || !cq9l_up || cq9l_epoch != cq44_start || cq29_winner || vs_state != 0 || tt_split_on_now()
        || !coop_va_ok(tmpl, 0xDCu) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if (now - cq9l_t + 15000u >= CQ9L_LIFE && ((now / 250u) & 1u)) return;   /* (about to go) */
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    if (!coop_project(cq9l_p[0], cq9l_p[1], cq9l_p[2] + 2.0f, &fx, &fy)) { hx = 320.0f; hy = 420.0f; }   /* (behind: at the bottom) */
    else {
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        hx = hx < 90.0f ? 90.0f : hx > 550.0f ? 550.0f : hx;   /* (off screen: at its edge) */
        hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    }
    dx = cq9l_p[0] - MEMF(p1 + 0xF0); dy = cq9l_p[1] - MEMF(p1 + 0xF4);
    snprintf(t, sizeof t, tt_mode_text("SUPPLIES %d", "SUMINISTROS %d"), (int)sqrtf(dx * dx + dy * dy));
    cq_hud_wtext(el, tmpl, (int)hx - 80, (int)hy - 12, 160, 24, 0xFF40C0FFu, t);
}
/* (CQ9J) the key point */
#define CQ9J_LIFE 90000u
static uint32_t cq9j_epoch, cq9j_t, cq9j_next; static int cq9j_pt = -1, cq9j_prev = -1, cq9j_n;
static int cq9j_on(void) { return !getenv("TT_VS_OLDCQ9J") && cq43_solo() && cq44_simple() && cq45_npoints() >= 3; }
static void cq9j_update(uint32_t now)
{
    int n = cq45_npoints(), j; char t[48];
    if (!cq9j_on()) { cq9j_pt = -1; return; }
    if (cq9j_epoch != cq44_start) { cq9j_epoch = cq44_start; cq9j_pt = cq9j_prev = -1; cq9j_n = 0; cq9j_next = (cq44_start + 90000u) | 1u; }
    if (cq29_winner || vs_state != 0) return;
    if (cq9j_pt >= 0 && now - cq9j_t >= CQ9J_LIFE) {
        snprintf(t, sizeof t, tt_mode_text("%c IS NO LONGER KEY", "%c YA NO ES CLAVE"), 'A' + cq9j_pt);
        if (!cq13n_quiet()) vs_notice_post(t, 1400u, 0, 0xFF40E0FFu, 1);   /* (yellow, ABGR; CQ13N: the mark just goes) */
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9J] t %u point %c key over (owner %d)\n", now - cq44_start, 'A' + cq9j_pt, cq29_points[cq9j_pt].owner);
        cq9j_prev = cq9j_pt; cq9j_pt = -1; cq9j_next = (now + cqpr_gap(CQPR_KEY, 30000u)) | 1u;
    }
    if (cq9j_pt < 0 && cqpr_is(CQPR_KEY) && (int32_t)(cq9j_next - now) > 15000) cq9j_next = (now + 15000u) | 1u;   /* (CQPROF) */
    if (cq9j_pt >= 0 || (int32_t)(now - cq9j_next) < 0) return;
    if (now - cq44_start + 60000u >= cq_match_ms()) return;   /* (not in the last minute) */
    if (cq13n_quiet() && cqdir_wait(now, 0)) { cq9j_next = (now + 10000u) | 1u; return; }   /* (CQ13N) not on top of another event */
    if (cq13n_quiet()) cqdir_mark(now);
    j = (int)((now >> 5) % (uint32_t)n);
    if (j == cq9j_prev) j = (j + 1 + (int)((now >> 9) & 1u)) % n;
    if (j == cq9j_prev) j = (j + 1) % n;
    cq9j_pt = j; cq9j_t = now | 1u; ++cq9j_n;
    snprintf(t, sizeof t, tt_mode_text("KEY POINT: %c COUNTS DOUBLE (90 S)", "PUNTO CLAVE: %c CUENTA DOBLE (90 S)"), 'A' + j);
    vs_notice_post(t, 2400u, 1, 0xFF40E0FFu, 1);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9J] t %u point %c key n %d (owner %d)\n", now - cq44_start, 'A' + j, cq9j_n, cq29_points[j].owner);
}
static int cq9j_extra(int side)
{
    if (!cq9j_on() || cq9j_epoch != cq44_start || cq9j_pt < 0 || cq9j_pt >= cq45_npoints() || cq29_winner) return 0;
    return cq29_points[cq9j_pt].owner == side ? 1 : 0;
}
static void cq9j_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy, dx, dy; uint32_t now = coop_now(), p1 = coop_first_char; int j;
    cq9j_update(now);
    j = cq9j_pt;
    if (!cq9j_on() || j < 0 || j >= cq45_npoints() || cq29_winner || vs_state != 0 || tt_split_on_now()
        || !coop_va_ok(tmpl, 0xDCu) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    if (now - cq9j_t + 10000u >= CQ9J_LIFE && ((now / 250u) & 1u)) return;   /* (about to move) */
    dx = cq29_points[j].p[0] - MEMF(p1 + 0xF0); dy = cq29_points[j].p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 200.0f * 200.0f) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(cq29_points[j].p[0], cq29_points[j].p[1], cq29_points[j].p[2] + 10.0f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 60.0f && fx <= 580.0f && fy >= 140.0f && fy <= 460.0f)) return;
    cq_hud_wtext(el, tmpl, (int)fx - 75, (int)fy - 42, 150, 26, 0xFF40E0FFu, tt_mode_text("KEY X2", "CLAVE X2"));
}
/* (CQ9I) the fortified points */
static uint32_t cq9i_epoch, cq9i_until[CQ_MAXPTS];
static int cq9i_stand[CQ_MAXPTS], cq9i_n;
static int cq9i_on(void) { return !getenv("TT_VS_OLDCQ9I") && cq43_solo(); }
static void cq9i_sync(void)
{
    if (cq9i_epoch != cq44_start) { cq9i_epoch = cq44_start; memset(cq9i_until, 0, sizeof cq9i_until); memset(cq9i_stand, 0, sizeof cq9i_stand); cq9i_n = 0; }
}
static int cq9i_bar(int j, int bar, uint32_t now)   /* once a second, each point: the bar it moves to */
{
    int ps = cq_player_villain() ? -1 : 1, old, foes, own, d;
    if (!cq9i_on() || j < 0 || j >= CQ_MAXPTS) return bar;
    cq9i_sync();
    old = cq29_points[j].bar; foes = ps > 0 ? cq29_points[j].v : cq29_points[j].h; own = ps > 0 ? cq29_points[j].h : cq29_points[j].v;
    if (cq29_points[j].owner != ps) {   /* (not his: nothing to fortify, and lost ends it) */
        if (cq9i_until[j] && getenv("TT_VS_CQLOG")) tt_dbg("[CQ9I] t %u point %c fortification lost\n", now - cq44_start, 'A' + j);
        cq9i_until[j] = 0; cq9i_stand[j] = 0; return bar;
    }
    if (cq9i_until[j] && (int32_t)(now - cq9i_until[j]) >= 0) {
        cq9i_until[j] = 0;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9I] t %u point %c fortification over\n", now - cq44_start, 'A' + j);
    }
    if (cq29_inside == j && !foes && own > 0 && !cq29_winner && vs_state == 0) {
        if (cq9i_until[j]) cq9i_until[j] = (now + 90000u) | 1u;   /* (standing on it keeps it) */
        else if (++cq9i_stand[j] >= 6) {
            char t[48];
            cq9i_stand[j] = 0; cq9i_until[j] = (now + 90000u) | 1u; ++cq9i_n;
            snprintf(t, sizeof t, tt_mode_text("%c FORTIFIED: THEY TAKE IT AT HALF SPEED", "%c FORTIFICADO: LO TOMAN A MITAD DE RITMO"), 'A' + j);
            vs_notice_post(t, 2000u, 0, 0xFFE0C0A0u, 1);   /* (steel, ABGR) */
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ9I] t %u point %c fortified n %d\n", now - cq44_start, 'A' + j, cq9i_n);
        }
    } else cq9i_stand[j] = 0;
    if (!cq9i_until[j]) return bar;
    d = bar - old;
    if ((ps > 0 && d < 0) || (ps < 0 && d > 0)) bar = old + d / 2;
    return bar;
}
static void cq9i_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t els;
    float pm[5], kk; uint32_t p1 = coop_first_char; int j, m = 0, n = cq45_npoints();
    if (!cq9i_on() || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    cq9i_sync();
    for (j = 0; j < n && j < CQ_MAXPTS; ++j) if (cq9i_until[j]) break;
    if (j >= n || j >= CQ_MAXPTS) return;
    if (!els) els = xbox_ContiguousAlloc((uint32_t)CQ_MAXPTS * 0xDCu, 16u);
    if (!els) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (j = 0; j < n && j < CQ_MAXPTS; ++j) {
        float fx, fy, dx, dy;
        if (!cq9i_until[j]) continue;
        dx = cq29_points[j].p[0] - MEMF(p1 + 0xF0); dy = cq29_points[j].p[1] - MEMF(p1 + 0xF4);
        if (dx * dx + dy * dy > 150.0f * 150.0f) continue;
        if (!coop_project(cq29_points[j].p[0], cq29_points[j].p[1], cq29_points[j].p[2] + 10.0f, &fx, &fy)) continue;
        fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
        if (!(fx >= 60.0f && fx <= 580.0f && fy >= 100.0f && fy <= 440.0f)) continue;
        cq_hud_wtext(els + (uint32_t)m++ * 0xDCu, tmpl, (int)fx - 75, (int)fy + 16, 150, 24, 0xFFE0C0A0u, tt_mode_text("FORTIFIED", "FORTIFICADO"));
    }
}
/* (CQ9H) the objective's mark in the world */
static void cq9h_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern void xbox_PresentMap(float m[5]);
    extern int tt_split_on_now(void);
    static uint32_t el;
    float pm[5], kk, fx, fy, dx, dy; uint32_t now = coop_now(), p1 = coop_first_char, el9, col; int j = cq9d_point; char t[32];
    if (getenv("TT_VS_OLDCQ9H") || !cq9d_on() || j < 0 || j >= cq45_npoints() || cq9d_epoch != cq44_start || cq29_winner || vs_state != 0
        || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || p1 < 0x10000u || !coop_va_ok(p1, 0x500u)) return;
    el9 = now - cq9d_t;
    if (el9 + 15000u >= cq9d_limit && ((now / 250u) & 1u)) return;   /* (time running out) */
    dx = cq29_points[j].p[0] - MEMF(p1 + 0xF0); dy = cq29_points[j].p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 200.0f * 200.0f) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(cq29_points[j].p[0], cq29_points[j].p[1], cq29_points[j].p[2] + 10.0f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 60.0f && fx <= 580.0f && fy >= 120.0f && fy <= 460.0f)) return;
    snprintf(t, sizeof t, cq9d_kind ? tt_mode_text("RETAKE %d", "RECUPERA %d") : tt_mode_text("OBJECTIVE %d", "OBJETIVO %d"), (int)sqrtf(dx * dx + dy * dy));
    col = cq9d_kind ? 0xFF40A0FFu : 0xFF40C0FFu;   /* (orange, gold; ABGR) */
    cq_hud_wtext(el, tmpl, (int)fx - 75, (int)fy - 14, 150, 28, col, t);
}
static void cq6s_capture(int j, int previous, int owner)
{
    char t[64]; int side = owner ? owner : previous, vil = side < 0;
    if (!side) return;
    if (owner) snprintf(t, sizeof t, tt_mode_text("%s TAKES %c", "%s TOMA %c"), cq_fac(vil), 'A' + j);
    else snprintf(t, sizeof t, tt_mode_text("%s LOSES %c", "%s PIERDE %c"), cq_fac(vil), 'A' + j);
    cq14d_post(t, 1800u, owner != 0, vil ? 0xFF6060FFu : 0xFFFFB050u, CQ14D_CAPTURE);
    if (getenv("TT_VS_CQLOG")) tt_dbg("[C6S] %s\n", t);
}
/* (C6S) a quarter of the tickets left: once per side */
static void cq6s_low_check(void)
{
    int s;
    for (s = 0; s < 2; ++s)
        if (!cq6s_low[s] && cq6s_t0 > 0 && cq29_tickets[s] > 0 && cq29_tickets[s] * 4 <= cq6s_t0) {
            char t[64];
            cq6s_low[s] = 1;
            if (!vs_strip_on() && s == cq_player_villain()) c6v_event(C6V_LOW, s);   /* (C6V) his own side's */
            snprintf(t, sizeof t, tt_mode_text("%s: LOW ON REINFORCEMENTS", "%s: POCOS REFUERZOS"), cq_fac(s));
            vs_notice_post(t, 2200u, 1, s ? 0xFF6060FFu : 0xFFFFB050u, 1);
            if (getenv("TT_VS_CQLOG")) tt_dbg("[C6S] %s (%d of %d)\n", t, cq29_tickets[s], cq6s_t0);
        }
}
#include "versus_cqboss.inc"   /* (CQBOSS, CQCLASS, BOSSBAR) */

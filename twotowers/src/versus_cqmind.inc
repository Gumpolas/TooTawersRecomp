/* (CQMIND23) Individual Conquest soldier minds and local unstacking.
 * Every CPU soldier gets a persistent Hunter (30 %), Conqueror (45 %) or
 * Defender (25 %) personality. A mind keeps an enemy or flag target with
 * 7 s hysteresis, remembers the last enemy blow, and uses cq_engage/cq33_move
 * so CQFLANK, CQROLES, player orders, retreats and captain groups keep priority.
 * A stack of at least three soldiers within 1.2 u for 0.7 s gets one grounded
 * 1.5-2.5 u sidestep, at most once per 3 s. CPU soldiers take 75 % damage.
 * TT_VS_OLDCQMIND=1 disables all parts. TT_VS_OLDCQMINDA, U and H disable
 * personalities, unstacking and tough soldiers separately. [CQMIND] logs the
 * first 150 choices (or all with TT_VS_CQLOG), unstack events, tough once per
 * match, and a 60 s personality/target summary.
 */
#define CQM_N (COOP_MAXCHARS * 2)
static int cqd25_dir_flag(uint32_t e, int side, uint32_t now, int personality, uint32_t target, int kind);   /* (CQDIR2, jefes25) versus_cqduel.inc */

struct cqm_mind {
    uint32_t e, name, chosen, sent, last_step, last_hit, last_hit_t;
    int side, personality, target_kind, flag, alive_last;
    uint32_t target;
};
static struct cqm_mind cqm_tab[CQM_N];
static uint32_t cqm_epoch, cqm_rng_state[2], cqm_tick, cqm_summary_t;
static uint32_t cqm_target_ms, cqm_target_n, cqm_choices, cqm_changes;
static uint32_t cqm_unstack_since[COOP_MAXCHARS], cqm_unstack_last[COOP_MAXCHARS];
static unsigned cqm_personality_n[3], cqm_unstack_logs;
static int cqm_no_route, cqm_tough_said, cqm_started;


static int cqm_all_on(void) { return !getenv("TT_VS_OLDCQMIND"); }
static int cqm_a_on(void) { return cqm_all_on() && !getenv("TT_VS_OLDCQMINDA"); }
static int cqm_u_on(void) { return cqm_all_on() && !getenv("TT_VS_OLDCQMINDU"); }
static int cqm_h_on(void) { return cqm_all_on() && !getenv("TT_VS_OLDCQMINDH"); }
static uint32_t cqm_rand(int side)
{
    uint32_t x = cqm_rng_state[side];
    x = x * 1664525u + 1013904223u;
    cqm_rng_state[side] = x;
    return x;
}
static void cqm_reset(uint32_t now)
{
    if (cqm_started && cqm_epoch == cq44_start) return;
    memset(cqm_tab, 0, sizeof cqm_tab);
    memset(cqm_unstack_since, 0, sizeof cqm_unstack_since);
    memset(cqm_unstack_last, 0, sizeof cqm_unstack_last);
    cqm_epoch = cq44_start; cqm_started = 1;
    cqm_rng_state[0] = cq44_start ^ 0xC0A12345u ^ MEM32(0x1BB2A4u);
    cqm_rng_state[1] = cq44_start ^ 0xC0B6789Au ^ MEM32(0x1BB2A4u);
    cqm_tick = now; cqm_summary_t = now; cqm_target_ms = cqm_target_n = 0;
    cqm_choices = cqm_changes = 0; cqm_personality_n[0] = cqm_personality_n[1] = cqm_personality_n[2] = 0;
    cqm_unstack_logs = 0; cqm_no_route = cqm_tough_said = 0;
}
static struct cqm_mind *cqm_bind(uint32_t e, int side, uint32_t now)
{
    int i, free_slot = -1; uint32_t name = MEM32(e + 0x18u);
    (void)now;
    for (i = 0; i < CQM_N; ++i) {
        if (cqm_tab[i].e == e && cqm_tab[i].name == name) {
            if (!cqm_tab[i].alive_last || cqm_tab[i].side != side) {
                if (cqm_tab[i].personality >= 0 && cqm_tab[i].personality < 3 && cqm_personality_n[cqm_tab[i].personality]) --cqm_personality_n[cqm_tab[i].personality];
                memset(&cqm_tab[i], 0, sizeof cqm_tab[i]);
                cqm_tab[i].e = e; cqm_tab[i].name = name; cqm_tab[i].side = side;
                cqm_tab[i].personality = (int)(cqm_rand(side) % 100u < 30u ? 0 : cqm_rand(side) % 70u < 45u ? 1 : 2);
                ++cqm_personality_n[cqm_tab[i].personality];
            }
            cqm_tab[i].alive_last = 1;
            return &cqm_tab[i];
        }
        if (free_slot < 0 && !cqm_tab[i].e) free_slot = i;
    }
    if (free_slot < 0) free_slot = (int)(cqm_rand(side) % CQM_N);
    if (cqm_tab[free_slot].e && cqm_tab[free_slot].personality >= 0 && cqm_tab[free_slot].personality < 3 && cqm_personality_n[cqm_tab[free_slot].personality]) --cqm_personality_n[cqm_tab[free_slot].personality];
    memset(&cqm_tab[free_slot], 0, sizeof cqm_tab[free_slot]);
    cqm_tab[free_slot].e = e; cqm_tab[free_slot].name = name; cqm_tab[free_slot].side = side;
    cqm_tab[free_slot].personality = (int)(cqm_rand(side) % 100u < 30u ? 0 : cqm_rand(side) % 70u < 45u ? 1 : 2);
    cqm_tab[free_slot].alive_last = 1;
    ++cqm_personality_n[cqm_tab[free_slot].personality];
    return &cqm_tab[free_slot];
}
static int cqm_enemy(uint32_t e, int side)
{
    return e == coop_first_char && side == cq_player_villain() && cq_alive(e);
}
static int cqm_is_enemy(uint32_t e, int side)
{
    return cqm_enemy(e, side) || cq_soldier(e, !side);
}
static uint32_t cqm_enemy_count_for(uint32_t target, int side)
{
    int i; uint32_t n = 0;
    for (i = 0; i < CQM_N; ++i)
        if (cqm_tab[i].e && cqm_tab[i].side == side && cqm_tab[i].personality == 0
            && cqm_tab[i].target_kind == 1 && cqm_tab[i].target == target && cqm_tab[i].alive_last) ++n;
    return n;
}
static uint32_t cqm_pick_enemy(struct cqm_mind *m, uint32_t avoid)
{
    uint32_t best = 0; float best_score = -1.0f; int i;
    for (i = -1; i < coop_nchars; ++i) {
        uint32_t t = i < 0 ? coop_first_char : coop_chars[i];
        float d2, ratio, s;
        if (!cqm_is_enemy(t, m->side) || t == avoid || t == m->e) continue;
        d2 = cq_distance2(m->e, t);
        ratio = (float)MEM32(t + 0x300u) > 0.0f ? (float)MEM32(t + 0x2FCu) / (float)MEM32(t + 0x300u) : 1.0f;
        if (ratio < 0.0f) ratio = 0.0f; if (ratio > 1.0f) ratio = 1.0f;
        s = 1.0f / (1.0f + sqrtf(d2)) * (1.0f + 1.5f * (1.0f - ratio));
        if (cqm_enemy_count_for(t, m->side) >= 2u) s *= 0.35f;
        if (m->last_hit == t && m->last_hit_t && coop_now() - m->last_hit_t < 30000u) s *= 1.35f;
        s *= 0.85f + 0.30f * (float)(cqm_rand(m->side) % 100u) / 100.0f;
        if (s > best_score) { best_score = s; best = t; }
    }
    return best;
}
static int cqm_flag_foes(int side, int point) { return side ? cq29_points[point].v : cq29_points[point].h; }
static int cqm_pick_flag(struct cqm_mind *m, int avoid, int own_only)
{
    int i, n = cq45_npoints(), own = m->side ? 1 : -1, best = -1; float bs = -1.0f, here[3];
    sv26_xyz26(m->e, here);
    for (i = 0; i < n && i < CQ_MAXPTS; ++i) {
        float d = sqrtf(cq29_d2(here, cq29_points[i].p));
        int enemy = cq29_points[i].owner != own, contested = cqm_flag_foes(m->side, i) > 0;
        float s;
        if (i == avoid || (own_only && cq29_points[i].owner != own)) continue;
        if (own_only) s = contested ? 4.0f : 2.0f;
        else s = enemy ? 5.0f : contested ? 4.0f : 2.0f;
        s += 1.0f / (1.0f + d) + 0.15f * (float)(cqm_rand(m->side) % 100u) / 100.0f;
        if (cq29_points[i].owner == own && !contested && !own_only) s -= 2.0f;
        if (s > bs) { bs = s; best = i; }
    }
    return best;
}
static void cqm_log_choice(struct cqm_mind *m, uint32_t now, const char *why)
{
    const char *p = m->personality == 0 ? "Hunter" : m->personality == 1 ? "Conqueror" : "Defender";
    if (cqm_choices < 150u || getenv("TT_VS_CQLOG")) tt_dbg("[CQMIND] t %u side %d %08X %s -> enemy %08X / flag %c (%s)\n",
        now, m->side, m->e, p, m->target_kind == 1 ? m->target : 0u,
        m->target_kind == 2 && m->flag >= 0 ? 'A' + m->flag : '-', why);
}
static void cqm_choose(struct cqm_mind *m, uint32_t now, int kind, uint32_t target, int flag, const char *why)
{
    if (m->target_kind && m->chosen && now >= m->chosen) { cqm_target_ms += now - m->chosen; ++cqm_target_n; ++cqm_changes; }
    m->target_kind = kind; m->target = target; m->flag = flag; m->chosen = now ? now : 1u; m->sent = 0;
    ++cqm_choices; cqm_log_choice(m, now, why);
}
static int cqm_crowded(struct cqm_mind *m)
{
    int i, n = 0;
    if (!m->target_kind) return 0;
    for (i = 0; i < CQM_N; ++i)
        if (cqm_tab[i].e && cqm_tab[i].e != m->e && cqm_tab[i].side == m->side && cqm_tab[i].target_kind == m->target_kind
            && (m->target_kind == 1 ? cqm_tab[i].target == m->target : cqm_tab[i].flag == m->flag)
            && cqm_tab[i].alive_last && cq_distance2(m->e, cqm_tab[i].e) < 64.0f) ++n;
    return n >= 3;
}
static int cqm_priority(struct cqm_mind *m, uint32_t now)
{
    int player_side = cq_player_villain() ? 0 : 1;
    if (m->side == player_side && cq9u_on() && cq9u_point >= 0 && (int32_t)(now - cq9u_until) < 0) return 1;
    return cq14ae_other_order(m->e, now);
}
static int cqm_target_valid(struct cqm_mind *m)
{
    int own = m->side ? 1 : -1;
    if (!m->target_kind) return 0;
    if (m->target_kind == 1) return cqm_is_enemy(m->target, m->side);
    if (m->flag < 0 || m->flag >= cq45_npoints()) return 0;
    if (m->personality == 2) return cq29_points[m->flag].owner == own;
    return cq29_points[m->flag].owner != own || cqm_flag_foes(m->side, m->flag) > 0;
}
static int cqm_route_flag(struct cqm_mind *m, uint32_t now)
{
    float p[3];
    if (m->flag < 0 || !cq14e_reinforce_route(m->e, m->flag, now, p)) {
        if (!cqm_no_route) { cqm_no_route = 1; tt_dbg("[CQMIND] t %u no route mechanism for CQ mind flags\n", now); }
        return 0;
    }
    return cq33_move(m->e, p);
}
static int cqm_near_enemy(struct cqm_mind *m, uint32_t *foe)
{
    uint32_t f = 0; float bd = 100.0f; int i;
    for (i = -1; i < coop_nchars; ++i) {
        uint32_t t = i < 0 ? coop_first_char : coop_chars[i]; float d;
        if (!cqm_is_enemy(t, m->side)) continue;
        d = cq_distance2(m->e, t); if (d < bd && cq14n_clear_melee(m->e, t)) { bd = d; f = t; }
    }
    if (f) { *foe = f; return 1; }
    return 0;
}
static int cqm_send_enemy(struct cqm_mind *m, uint32_t now)
{
    float p[3]; int was;
    if (!cqm_is_enemy(m->target, m->side)) return 0;
    if (cq_distance2(m->e, m->target) <= 144.0f && cq14n_clear_melee(m->e, m->target)) return cq_engage(m->e, m->target, now);
    sv26_xyz26(m->target, p); { int old = cqx_dir_calling; cqx_dir_calling = 1; was = cq33_move(m->e, p); cqx_dir_calling = old; }
    return was;
}
static int cqm_attacking(uint32_t e)
{
    uint32_t c = MEM32(e + 0x494u);
    return !coop_va_ok(c, 0x240u) ? 0 : MEM32(c + 0x108u) != 0u || MEM32(c + 0x58u) == 4u;
}
static void cqm_unstack(uint32_t now)
{
    float p[COOP_MAXCHARS][3]; int sd[COOP_MAXCHARS], i, j, n = coop_nchars < COOP_MAXCHARS ? coop_nchars : COOP_MAXCHARS;
    if (!cqm_u_on() || now - cqm_tick < 250u) return;
    for (i = 0; i < n; ++i) { uint32_t e = coop_chars[i]; sd[i] = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1; if (sd[i] >= 0) sv26_xyz26(e, p[i]); }
    for (i = 0; i < n; ++i) {
        uint32_t e = coop_chars[i]; int count = 0, first = -1, k, ok = 0;
        float dx = 0.0f, dy = 0.0f;
        if (sd[i] < 0 || e == coop_first_char || e == coop_p2 || cq_party_actor(e) || coop_boss_kind(e) || cqm_attacking(e)) { cqm_unstack_since[i] = 0; continue; }
        for (j = 0; j < n; ++j) if (j != i && sd[j] >= 0 && fabsf(p[j][2] - p[i][2]) <= 2.0f) {
            dx = p[i][0] - p[j][0]; dy = p[i][1] - p[j][1]; if (dx * dx + dy * dy < 1.44f) { ++count; if (first < 0) first = j; }
        }
        if (count < 2) { cqm_unstack_since[i] = 0; continue; }
        if (!cqm_unstack_since[i]) cqm_unstack_since[i] = now | 1u;
        if (now - cqm_unstack_since[i] < 700u || now - cqm_unstack_last[i] < 3000u) continue;
        { struct cqm_mind *m = cqm_bind(e, sd[i], now); float tx = 0.0f, ty = 0.0f, l, a, h[3];
          if (m->target_kind == 1 && cqm_is_enemy(m->target, sd[i])) { tx = MEMF(m->target + 0xF0u) - p[i][0]; ty = MEMF(m->target + 0xF4u) - p[i][1]; }
          else if (m->target_kind == 2 && m->flag >= 0 && m->flag < cq45_npoints()) { tx = cq29_points[m->flag].p[0] - p[i][0]; ty = cq29_points[m->flag].p[1] - p[i][1]; }
          else if (first >= 0) { tx = p[first][0] - p[i][0]; ty = p[first][1] - p[i][1]; }
          l = sqrtf(tx * tx + ty * ty); a = l > 0.05f ? atan2f(ty, tx) + 1.570796f : (float)i * 2.39996f;
          for (k = 0; k < 8 && !ok; ++k) { float q = a + (float)(k / 2) * 0.785398f * (k & 1 ? -1.0f : 1.0f), top, bottom, fr, step = 2.0f;
              h[0] = p[i][0] + step * cosf(q); h[1] = p[i][1] + step * sinf(q); top = p[i][2] + 3.0f; bottom = p[i][2] - 5.0f;
              fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom); if (fr >= 0.0f && fr < 1.0f) { h[2] = top + (bottom - top) * fr + 0.05f;
                  if (fabsf(h[2] - p[i][2]) <= 1.8f && vs_union_walk(h[0], h[1]) == 1 && vs_ray(p[i][0], p[i][1], p[i][2] + 1.0f, h[0], h[1], p[i][2] + 1.0f) >= 0.97f) ok = 1; }
          }
          cqm_unstack_since[i] = 0; if (!ok) continue; cqx_reseat(e, h); cqm_unstack_last[i] = now;
          if (cqm_unstack_logs++ < 100u || getenv("TT_VS_CQLOG")) tt_dbg("[CQMIND] unstack t %u side %d %08X with %d nearby -> %.1f %.1f\n", now, sd[i], e, count, h[0], h[1]);
        }
    }
}
static void cqm_apply(struct cqm_mind *m, uint32_t now)
{
    uint32_t foe;
    if (cqm_priority(m, now) || now - m->sent < 1800u) return;
    if (cqm_near_enemy(m, &foe) && (m->personality != 0 || cq_distance2(m->e, foe) < 9.0f)) { cq_engage(m->e, foe, now); m->sent = now; return; }   /* (Claude 23) a Hunter does not walk out of a melee to chase his own target */
    if (m->target_kind == 1) { if (cqm_send_enemy(m, now)) m->sent = now; }
    else if (m->target_kind == 2 && cqm_route_flag(m, now)) m->sent = now;
}
static void cqm_frame(uint32_t now)
{
    int i;
    if (!cqm_all_on() || !cq_on() || !cq29_enabled || cq29_winner || vs_state != 0) return;
    cqm_reset(now);
    for (i = 0; i < CQM_N; ++i) if (cqm_tab[i].e && (!cq_alive(cqm_tab[i].e) || MEM32(cqm_tab[i].e + 0x18u) != cqm_tab[i].name)) cqm_tab[i].alive_last = 0;
    cqm_unstack(now);
    if (now - cqm_tick < 250u) return;
    cqm_tick = now;
    if (cqm_a_on()) for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i], foe; int side; struct cqm_mind *m; int due = 0;
        side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (side < 0 || e == coop_first_char || e == coop_p2 || cq_party_actor(e) || coop_boss_kind(e)) continue;
        m = cqm_bind(e, side, now);
        int hunts = 0;
        { int dpt = cqd25_dir_flag(e, side, now, m->personality, m->target, m->target_kind);   /* (CQDIR2) the side's share-out first */
          if (dpt >= 0) { if (m->target_kind != 2 || m->flag != dpt) cqm_choose(m, now, 2, 0, dpt, "director"); cqm_apply(m, now); continue; }
          hunts = dpt == -4; }   /* (CQHUNTALL) */
        if (m->personality == 0 || hunts) {
            if (!cqm_target_valid(m) || (hunts && m->target_kind != 1) || (now - m->chosen >= 7000u && (cq_distance2(e, m->target) > 3600.0f || now - m->chosen >= 25000u)) || (now - m->chosen >= 7000u && cqm_crowded(m))) due = 1;
            if (due) foe = cqm_pick_enemy(m, m->target); if (due && foe) cqm_choose(m, now, 1, foe, -1, m->target ? "renew" : "first");
        } else if (m->personality == 1) {
            if (!cqm_target_valid(m) || (now - m->chosen >= 7000u && cqm_crowded(m))) { int f = cqm_pick_flag(m, m->flag, 0); if (f >= 0) cqm_choose(m, now, 2, 0, f, m->target_kind ? "flag" : "first"); }
        } else if (!cqm_target_valid(m)) { int f = cqm_pick_flag(m, -1, 1); if (f < 0) f = cqm_pick_flag(m, -1, 0); if (f >= 0) cqm_choose(m, now, 2, 0, f, m->target_kind ? "lost" : "first"); }
        cqm_apply(m, now);
    }
    if (now - cqm_summary_t >= 60000u) {
        cqm_summary_t = now;
        tt_dbg("[CQMIND] summary t %u Hunter %u Conqueror %u Defender %u avg_target_ms %u changes %u\n", now,
            cqm_personality_n[0], cqm_personality_n[1], cqm_personality_n[2], cqm_target_n ? cqm_target_ms / cqm_target_n : 0u, cqm_changes);
    }
}
static int cqm_damage(uint32_t victim, uint32_t source, int damage)
{
    int side = cq_soldier(victim, 0) ? 0 : cq_soldier(victim, 1) ? 1 : -1; int64_t r;
    if (damage <= 0 || !cqm_h_on() || side < 0 || victim == coop_first_char || victim == coop_p2 || coop_boss_kind(victim)) return damage;
    if (cqm_a_on()) { int i; for (i = 0; i < CQM_N; ++i) if (cqm_tab[i].e == victim && cqm_tab[i].name == MEM32(victim + 0x18u)) {
        if (source == coop_first_char || cq_soldier(source, !side)) { cqm_tab[i].last_hit = source; cqm_tab[i].last_hit_t = coop_now(); } break; } }
    if (!cqm_tough_said) { cqm_tough_said = 1; tt_dbg("[CQMIND] tough factor 0.75 for CPU soldiers\n"); }
    r = (int64_t)damage * 75 / 100; if (r < 1) r = 1; if (r > 2147483647) r = 2147483647;
    return (int)r;
}
/* The128ReBits mod, hits block 1: a blow the engine's weapon test let through.
 * The fighters keep about 4.05 apart (their bodies), the edge of the blade's reach, and the engine tests a box only while
 * its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in
 * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach
 * in front, untouched; in Rohan's arena 97 per cent of every player's. Two remedies, each with its own switch:
 *  - TT_VS_NOATKFLAG: the flag no longer held up for players 2-4 while their box is tested (sub_000BE0D0);
 *  - TT_VS_NOASSIST: no blow given when the window ends with a foe passed in reach and in front, untouched.
 * The given blow keeps the old judge's rules: a step back dodges it (reach + 1), the guard parries it, one on the ground
 * is passed over, a hurt striker's swing is lost, the kill move takes 40 per cent at most. Kicks are left to the engine. */
static int vs_hit_assist_on(void) { static int on = -1; if (on < 0) on = !getenv("TT_VS_NOASSIST"); return on; }
static int vs_hit_flag_on(void) { static int on = -1; if (on < 0) on = !getenv("TT_VS_NOATKFLAG"); return on; }
/* sub_000BE0D0: player 2-4's box tested with the flag up (1), to be put back after (vs_hit_flag_end) */
static int vs_hit_flag_begin(uint32_t box, uint32_t a)
{
    VsCombatProbe *p = &vs_b3_probe[(box >> 4) & 127]; int w;
    if (!vs_hit_flag_on() || !vs_b3_native() || vs_state != 0 || a < 0x10000u || MEM8(a + 0x466)) return 0;
    if (p->box != box || p->actor != a || (w = p->who) < 1 || w >= vs_nslots() || !vs4_alive(w)) return 0;
    if (MEM32(a + 0x408) != p->state || (vs_hurt_t[w] && (int32_t)(vs_hurt_t[w] - p->born) > 0)) return 0;   /* (his swing cut short) */
    MEM8(a + 0x466) = 1;
    { static int n; if (n++ < 4) tt_dbg("[HITS1] P%d's box %08X tested with his attack flag up\n", w + 1, box); }
    return 1;
}
static void vs_hit_flag_end(uint32_t a, int on) { if (on && a >= 0x10000u && MEM8(a + 0x466) == 1) MEM8(a + 0x466) = 0; }
static void vs_hit_assist_end(VsCombatProbe *p)
{
    uint32_t now = coop_now(), a, f; unsigned m; int v, w, n = vs_nslots(), dmg; float dx, dy, d, rr;
    if (!p->box || p->assisted) return;
    p->assisted = 1; m = p->nearm & ~p->hits; w = p->who;
    if (!m || !vs_hit_assist_on() || !vs_b3_native() || vs_state != 0 || p->round != vs_round || p->k4 == 3 || w < 0 || w >= n || !vs4_alive(w)) return;
    a = vs_actor(w); if (a < 0x10000u || a != p->actor) return;
    if (vs_hurt_t[w] && (int32_t)(vs_hurt_t[w] - p->born) > 0) { static int k; if (k++ < 20) tt_dbg("[HITS1] P%d's swing cut short (hurt): no blow given\n", w + 1); return; }
    if (p->dmg <= 0 || p->dmg > 1000) return;
    for (v = 0; v < n; v++) if (m >> v & 1u) {
        f = vs_actor(v); dmg = p->dmg;
        if (f < 0x10000u || !vs4_alive(v) || vs_down_abs(v) || vs_fell[v] || vs_on_ground(f)) continue;
        dx = MEMF(f + 0xF0) - MEMF(a + 0xF0); dy = MEMF(f + 0xF4) - MEMF(a + 0xF4); d = sqrtf(dx * dx + dy * dy);
        rr = vs4_reach(w) + vs4_body(v) + 1.0f;
        if (d > rr) { static int k; if (k++ < 30) tt_dbg("[HITS1] DODGE t=%u P%d->P%d d=%.2f\n", now, w + 1, v + 1, d); continue; }
        {   /* his guard held, facing the striker: parried (as vs4_swings_due) */
            uint32_t g = vs4_guard_t(v); float gx = MEMF(f + 0x70), gy = MEMF(f + 0x74), gn = sqrtf(gx * gx + gy * gy);
            if (g && now - g < 200u && gn > 1e-3f && d > 1e-3f && -(gx * dx + gy * dy) / (gn * d) > 0.2f && !getenv("TT_VS_NOGUARD4")) {
                int lim = getenv("TT_VS_GUARDN") ? atoi(getenv("TT_VS_GUARDN")) : 4;
                if (now - vs4_guard_last[v] > 3000u) vs4_guard_n[v] = 0;
                vs4_guard_last[v] = now;
                if (++vs4_guard_n[v] <= lim) { vs_clang(f); p->hits |= 1u << v; tt_dbg("[HITS1] PARRY t=%u P%d->P%d (%d)\n", now, w + 1, v + 1, vs4_guard_n[v]); continue; }
                vs4_guard_n[v] = 0; dmg = (int32_t)MEM32(f + 0x300) * (getenv("TT_VS_GUARDPCT") ? atoi(getenv("TT_VS_GUARDPCT")) : 6) / 100;
            }
        }
        if (p->k2 == 6) { int cap = (int32_t)MEM32(f + 0x300) * (getenv("TT_VS_STABPCT") ? atoi(getenv("TT_VS_STABPCT")) : 40) / 100; if (dmg > cap) dmg = cap; }
        p->hits |= 1u << v;
        tt_dbg("[HITS1] ASSIST t=%u round=%d P%d->P%d d=%.2f kind=%d/%d dmg=%d box_age_ms=%u\n", now, vs_round, w + 1, v + 1, d, p->k2, p->k4, dmg, now - p->born);
        vs4_hurt_inp = vs_heavy_kind(p->k2, p->k4) ? 2 : 5; v8_hurt(v, dmg, now, w); vs4_hurt_inp = 5;
    }
}

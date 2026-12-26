/* ---- The128ReBits mod, block 5: the CPU's targets, its swing cue and the techniques traced in the sweep (versus_ai_probe.inc)
 * - the target (3-4 players): a score, not the nearest -- distance, the line of sight on the pathmaps, who hurt it, his health
 *   (Hard, Expert), a human (Hard, Expert: above all one whom no CPU fights) -- and a cap of CPUs on one target (Easy 1,
 *   Normal 2, Hard and Expert none). [B5] TARGET on each change.
 * - his swing a miss (the cue to run in, Hard and Expert): only a swing with no one of his foes in his reach. A swing at a
 *   third player, or at it from his reach, is not a miss ([B5] CUE); the old count stays in [B5] SWINGSEEN (TT_VS_B5LOG).
 * - the string's next button only while he is in reach (clim + 0.5); out of it, it walks up first ([B5] STRWAIT).
 * - Hard and Expert: no rest after a run of blows ([B5] NOREST).
 * - the techniques, traced: the back jump (Black: state 59, Hard and Expert), the kill move (RT on him lying, his state
 *   47/48: state 31, Expert) and the devastating attack (Y held 950 ms: state 17, Expert). A press is counted as done only
 *   once the game's state shows it; the kill move also as landed once its thrust reaches him (two players: the stab rule)
 *   ([B5] TECH, [B5] ROUNDTECH a round's sums).
 * - an arrow: player 1's Aragorn fired projectile 15 (50) where players 2-4 fire 13 (40) -- the same hero, the same arrow now.
 * - (build 7) the techniques' states per body, from the input sweeps on each hero (TT_VS_B5SWEEP): Aragorn's moves (Aragorn,
 *   Isildur, Boromir and the guests, who play on them), Legolas's (back jump 58, kill move 30, devastating 8>9) and Gimli's
 *   (back jump 59, kill move 30, devastating 9>10); Gimli's never counted as done before ([B5] BODY once per player and hero).
 * - (build 7) the guard on his swing: each decision logged ([B5] GUARD, TT_VS_B5LOG); from Hard up it is also raised
 *   mid-string once its own blow is out (its last press 250 ms back), the rest of the string left.
 * - (builds 16-21) the side bias: in CPU mirrors player 1 took 38 rounds to 11. Player 2 sat 15-53 degrees off him through
 *   its strings, where the mid-string aim (under fcos 0.6) never pushed, and the game takes no stick under ~30 %. Now the aim
 *   from 25 degrees off (fcos 0.9) and a turn on him pushed to 61 % (vs_b5_dz, TT_VS_NODZ). After: mirrors 7-5, Hard over
 *   Normal 4-0 as player 1, 3-2 as player 2 (bots, 150 s each). [B5] AID / NEAR: the traces (TT_VS_B5LOG).
 * TT_VS_OLD5: all as before. */
static int vs_b5_tgt[VS_MAXP] = { -1, -1, -1, -1, -1, -1, -1, -1 };
static struct { int kind, seen, after; uint32_t t0, gate, cool[4]; } vs_b5_tq[VS_MAXP];
static int vs_b5_rl[VS_MAXP];   /* (a round's kill moves landed) */
static int vs_b5_rn[VS_MAXP][4], vs_b5_ra[VS_MAXP][4], vs_b5_rseen = -1;   /* (a round's techniques: done, tried) */
static const char *const vs_b5_tnm[4] = { "-", "back_jump", "kill_move", "devastating" };
/* each body's states (the input sweeps ai5sw6_*, ai5sw2-5 on Aragorn): want -- the back jump (Black), the kill move (RT on him
 * lying), the devastating attack (Y held: its last state, not the light Y's); calm -- its stance; busy -- a press under way
 * and its own moves (B, Y, the techniques, its parry 33/37), no technique from there (nor from its falls 44-52) */
typedef struct { const char *nm; uint32_t want[4], calm[2], busy[11]; } VsB5Body;
static const VsB5Body vs_b5_bodies[3] = {
    { "Aragorn's", { 0, 59, 31, 17 }, { 1, 2 }, { 55, 56, 33, 37, 18, 31, 59, 11, 12, 16, 17 } },   /* (press 55; B 18; Y 11>14>15, held 11>12>17) */
    { "Legolas's", { 0, 58, 30, 9 },  { 1, 2 }, { 59, 58, 33, 37, 16, 30, 8, 9, 11, 12, 13 } },     /* (press 59; B 16; Y 8>11>12, held 8>9) */
    { "Gimli's",   { 0, 59, 30, 10 }, { 2, 3 }, { 60, 59, 33, 37, 17, 30, 9, 10, 12, 13, 14 } } };  /* (press 60; B 17; Y 9>12>13, held 9>10) */
static const VsB5Body *vs_b5_body(int p)
{
    static char seen[VS_MAXP][24]; const char *k = vs_skin_abs(p); int b = k && !strcmp(k, "legolas") ? 1 : k && !strcmp(k, "gimli") ? 2 : 0;
    if (p >= 0 && p < VS_MAXP && strncmp(seen[p], k ? k : "?", 23)) { strncpy(seen[p], k ? k : "?", 23);
        tt_dbg("[B5] BODY P%d %s: %s moves (back jump %u, kill move %u, devastating %u)\n", p + 1, k ? k : "?", vs_b5_bodies[b].nm, vs_b5_bodies[b].want[1], vs_b5_bodies[b].want[2], vs_b5_bodies[b].want[3]); }
    return vs_b5_bodies + b;
}
static int vs_b5_busy(const VsB5Body *b, uint32_t ms) { int i; if (ms >= 44u && ms <= 52u) return 1; for (i = 0; i < 11; i++) if (b->busy[i] == ms) return 1; return 0; }
extern int tt_vs_cpu(int pl);
static int vs_b5_off(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLD5") != NULL; if (v) tt_dbg("[B5] TT_VS_OLD5: block 5's CPU as before\n"); } return v; }
static int vs_b5_human(int p) { return tt_vs_cpu(p) == 0; }
static int vs_b5_b24(void) { static int v = -1; if (v < 0) { v = !vs_b5_off() && !getenv("TT_VS_OLD24"); if (!v) tt_dbg("[B5] TT_VS_OLD24: build 24's CPU changes off\n"); } return v; }
/* the ground between them: points on the pathmaps (off them: a wall, a gap), and a step up or down */
static int vs_b5_los(uint32_t a, uint32_t b)
{
    int i, n = 0; float ax = MEMF(a + 0xF0), ay = MEMF(a + 0xF4), bx = MEMF(b + 0xF0), by = MEMF(b + 0xF4);
    for (i = 1; i <= 3; i++) { float t = (float)i * 0.25f; if (vs_union_walk(ax + (bx - ax) * t, ay + (by - ay) * t) != 1) n++; }
    if (fabsf(MEMF(b + 0xF8) - MEMF(a + 0xF8)) > 4.0f) n++;
    if (vs_ray(ax, ay, MEMF(a + 0xF8) + 2.0f, bx, by, MEMF(b + 0xF8) + 2.0f) < 0.98f) n++;
    return n;
}
/* CQ14AD: nearby pad polls share the same line-of-sight probes for
 * this pair. Refresh early if either fighter moves to another spot. */
static int vs14ad_los(int me, int p, uint32_t a, uint32_t b, uint32_t now)
{
    struct LosCache { uint32_t a, b, at; unsigned level; int los; float ax, ay, az, bx, by, bz; };
    static struct LosCache cache[VS_MAXP][VS_MAXP];
    struct LosCache *entry = &cache[me][p];
    static unsigned tested, reused;
    static uint32_t printed;
    float ax = MEMF(a + 0xF0u), ay = MEMF(a + 0xF4u), az = MEMF(a + 0xF8u);
    float bx = MEMF(b + 0xF0u), by = MEMF(b + 0xF4u), bz = MEMF(b + 0xF8u);
    float dx = ax - entry->ax, dy = ay - entry->ay;
    float ex = bx - entry->bx, ey = by - entry->by;
    if (entry->a == a && entry->b == b && entry->level == coop_level_n &&
        now - entry->at < 120u && dx * dx + dy * dy < 0.64f && ex * ex + ey * ey < 0.64f &&
        fabsf(az - entry->az) < 0.5f && fabsf(bz - entry->bz) < 0.5f) {
        ++reused;
        return entry->los;
    }
    entry->a = a;
    entry->b = b;
    entry->at = now;
    entry->level = coop_level_n;
    entry->ax = ax; entry->ay = ay; entry->az = az;
    entry->bx = bx; entry->by = by; entry->bz = bz;
    entry->los = vs_b5_los(a, b);
    ++tested;
    if (!printed) printed = now;
    if (now - printed >= 10000u && getenv("TT_VS_B5LOG")) {
        printed = now;
        tt_dbg("[CQ14AD] t %u Versus LOS ran %u reused %u\n", now, tested, reused);
        tested = reused = 0;
    }
    return entry->los;
}

static int vs_b5_pick(int me, uint32_t prev, uint32_t *foe, int lvl)
{
    int n = vs_ai_n(), p, q, best = -1, hb, cap = lvl == 1 ? 1 : lvl == 2 ? 2 : 99,   /* (C2h: vs_ai_n) */ free_h = 0, bl = 0, bh = 0, bon = 0;
    float bs = 1e18f, bd = 0.0f; uint32_t sa = vs_actor(me), now = coop_now();
    if (vs_b5_off() || n <= 2 || me < 0 || me >= VS_MAXP) return vs_pick_foe(me, prev, foe);
    int cached_los = !getenv("TT_VS_OLDCQ14AD");
    if (cached_los && !coop_va_ok(sa, 0x500u)) { *foe = 0; return -1; }
    if (cached_los && n > VS_MAXP) n = VS_MAXP;
    hb = now - vs_hurt_t[me] < 3000u ? vs_hurt_by[me] : -1;
    for (p = 0; p < n; p++) if (vs4_foes(me, p) && vs4_alive(p) && vs_b5_human(p)) {   /* (a human standing whom no CPU fights) */
        int on = 0; for (q = 0; q < n; q++) if (q != me && q != p && vs4_alive(q) && !vs_b5_human(q) && vs_b5_tgt[q] == p && vs9_counts(me, q)) on++;
        if (!on) free_h = 1; }
    for (p = 0; p < n; p++) { uint32_t a = vs_actor(p); float dx, dy, d, s; int los, on = 0, hp, mx, hu;
        if (!vs4_foes(me, p) || a < 0x10000u || (cached_los && !coop_va_ok(a, 0x500u)) || a == sa || !vs4_alive(p) || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - MEMF(sa + 0xF0); dy = MEMF(a + 0xF4) - MEMF(sa + 0xF4); d = sqrtf(dx * dx + dy * dy);
        los = cached_los ? vs14ad_los(me, p, sa, a, now) : vs_b5_los(sa, a); hp = (int32_t)MEM32(a + 0x2FC); mx = (int32_t)MEM32(a + 0x300); hu = vs_b5_human(p);
        for (q = 0; q < n; q++) if (q != me && q != p && vs4_alive(q) && !vs_b5_human(q) && vs_b5_tgt[q] == p && vs9_counts(me, q)) on++;
        s = d + 2.0f * (float)los;
        if (vs_on_ground(a)) s += vs_b5_b24() ? 10.0f : 5.0f;   /* (one on the ground: another standing first; build 24: 10, it stood by him lying) */
        if (p == hb) s -= 4.0f;           /* (the one who just hurt it: it hits back, as before) */
        if (a == prev) s -= 3.0f;         /* (the one it had: kept while he is not much further, as before) */
        if (lvl >= 3 && mx > 0) s -= 4.0f * (1.0f - (float)(hp < mx ? hp : mx) / (float)mx);   /* (the weakest) */
        if (lvl >= 3 && hu) s -= (lvl >= 4 ? 4.0f : 2.0f) + (free_h ? 3.0f : 0.0f);           /* (the human, and one left free) */
        s -= vs9_guard(me, p, lvl) + vs9_finish(lvl, hp, mx);   /* (block 9: the foe on its human; one under a quarter) */
        if (vs9_full(me, p, lvl, on, cap, hu, hp, mx)) s += 100.0f;       /* (enough on him already: another, if there is one; block 9: its side's) */
        if (best < 0 || (lvl >= 3 && !!los != !!bl ? !los : s < bs)) {
            bs = s; best = p; bd = d; bl = los; bh = hu; bon = on;
        } }
    if (best != vs_b5_tgt[me] && best >= 0) { uint32_t a = vs_actor(best); int hp = (int32_t)MEM32(a + 0x2FC), mx = (int32_t)MEM32(a + 0x300);
        tt_dbg("[B5] TARGET t=%u P%d (lvl %d) -> P%d score=%.1f d=%.1f los=%d hurt_by=%d hp=%d%% human=%d on=%d cap=%d (was P%d)\n", now, me + 1, lvl, best + 1, bs, bd, bl,
               best == hb, mx > 0 ? hp * 100 / mx : 0, bh, bon, cap > 4 ? 0 : cap, vs_b5_tgt[me] + 1); }
    vs_b5_tgt[me] = best; *foe = best >= 0 ? vs_actor(best) : 0;
    return best;
}
/* the lock and a shot's homing for a CPU (vs4_other): the one it fights, not the nearest (its bow waits for its lock on him) */
static int vs_b5_lock(int me, uint32_t *foe)
{
    if (vs_b5_off() || me < 0 || me >= VS_MAXP || vs_b5_human(me) || vs_b5_tgt[me] < 0 || !vs4_alive(vs_b5_tgt[me]) || !vs4_foes(me, vs_b5_tgt[me])) return 0;
    *foe = vs_actor(vs_b5_tgt[me]); return *foe >= 0x10000u;
}
/* his swing seen from df: 1 a miss to run in on (no one of his foes in his reach); else logged, no run in */
static int vs_b5_cue(int me, int fi, float df, float reach)
{
    int n = vs_nslots(), p, near = -1; uint32_t s; float nd = 1e9f, rr;
    if (vs_b5_off()) return 1;
    if (fi < 0 || fi >= n || (s = vs_actor(fi)) < 0x10000u) return 1;
    for (p = 0; p < n; p++) { uint32_t a = vs_actor(p); float dx, dy, d;
        if (p == fi || a < 0x10000u || vs_down_abs(p) || (int32_t)MEM32(a + 0x2FC) <= 0 || !vs4_foes(fi, p)) continue;
        dx = MEMF(a + 0xF0) - MEMF(s + 0xF0); dy = MEMF(a + 0xF4) - MEMF(s + 0xF4); d = sqrtf(dx * dx + dy * dy);
        if (d < nd) { nd = d; near = p; } }
    rr = (n > 2 ? vs4_reach(fi) : reach) + (near >= 0 ? vs4_body(near) : 0.0f) + 1.0f;   /* (the same reach as [B5] SWINGSEEN's classes) */
    if (near < 0 || nd >= rr) return 1;
    { static int nl; if (nl++ < 10 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B5] CUE t=%u P%d: P%d's swing is at %s (P%d %.1f from him, his reach %.1f) -- not a miss, no run in (%.1f away)\n",
                                                                    coop_now(), me + 1, fi + 1, near == me ? "it" : "another", near + 1, nd, rr, df); }
    return 0;
}
/* mid-string, the next button: while he is in reach (before: up to reach + 2.5, a third of those at the air) */
static int vs_b5_strgo(VsCpu *c, int ma, int fi, float df, float reach, float clim)
{
    static uint32_t lg[VS_MAXP];
    if (vs_b5_off()) return df < reach + 2.5f;
    if (df < clim + 0.5f) return 1;
    if (df < reach + 2.5f && lg[ma & 7] != c->step_t) { static int nl; lg[ma & 7] = c->step_t;
        if (nl++ < 10 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B5] STRWAIT t=%u P%d: P%d %.1f away (reach %.1f) -- the next button of %s waits, it walks up\n", coop_now(), ma + 1, fi + 1, df, clim + 0.5f, c->c ? c->c : "-"); }
    return 0;
}
/* Hard and Expert: no rest after a run of blows. 1: none */
static int vs_b5_norest(int ma, int lvl, int chain)
{
    if (vs_b5_off() || lvl < 3) return 0;
    { static int nl; if (nl++ < 10 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B5] NOREST t=%u P%d (lvl %d): %d blows in a row -- no rest\n", coop_now(), ma + 1, lvl, chain); }
    return 1;
}
/* a projectile's id for its damage: player 1's non-caster 15 as the others' 13 */
static uint32_t vs_b5_pid(int who, uint32_t pid)
{
    const char *k = vs_skin_abs(who);
    if (vs_b5_off() || who != 0 || pid != 15u || (k && (!strcmp(k, "saruman") || !strcmp(k, "gandalf") || !strcmp(k, "gandalfwhite") || !strcmp(k, "sauron")))) return pid;
    { static int nl; if (nl++ < 4) tt_dbg("[B5] ARROWPID P1 (%s): projectile 15 judged as 13, as players 2-4 fire with the same hero\n", k ? k : "?"); }
    return 13u;
}
/* (log, TT_VS_B5LOG) two players: each hit that counts */
static void vs_b5_hit1(int victim, int dmg, int ranged)
{
    uint32_t v = victim ? coop_p2 : coop_first_char, a = victim ? coop_first_char : coop_p2;
    if (getenv("TT_VS_B5LOG")) tt_dbg("[B5] HIT1 t=%u round=%d P%d->P%d dmg=%d ranged=%d his_state=%u its_state=%u\n", coop_now(), vs_round, (victim ^ 1) + 1, victim + 1, dmg, ranged,
                                      a >= 0x10000u ? MEM32(a + 0x408) : 0u, v >= 0x10000u ? MEM32(v + 0x408) : 0u);
}
/* (log, TT_VS_B5LOG) two players: a round's end, its winner and its length */
static void vs_b5_round1(int win, uint32_t ms)
{
    if (getenv("TT_VS_B5LOG")) tt_dbg("[B5] ROUND1 t=%u round=%d winner=P%d ms=%u P1 %s lvl %d hp %d, P2 %s lvl %d hp %d\n", coop_now(), vs_round, win + 1, ms, vs_skin_name(0), tt_vs_cpu(0),
                                      (int32_t)MEM32(coop_first_char + 0x2FC), vs_skin_name(1), tt_vs_cpu(1), coop_p2 >= 0x10000u ? (int32_t)MEM32(coop_p2 + 0x2FC) : 0);
}
/* a round's sums of the techniques, once it is over (the next round's first CPU frame) */
static void vs_b5_round_tick(void)
{
    int p, t, d;
    if (vs_round == vs_b5_rseen) return;
    if (vs_b5_rseen >= 0) for (p = 0; p < vs_nslots() && p < VS_MAXP; p++) { if (vs_b5_human(p)) continue;
        for (d = 0, t = 1; t < 4; t++) d += vs_b5_rn[p][t] > 0;
        tt_dbg("[B5] ROUNDTECH round=%d P%d (lvl %d) back_jump=%d/%d kill_move=%d/%d (landed %d) devastating=%d/%d distinct=%d\n", vs_b5_rseen, p + 1, tt_vs_cpu(p),
               vs_b5_rn[p][1], vs_b5_ra[p][1], vs_b5_rn[p][2], vs_b5_ra[p][2], vs_b5_rl[p], vs_b5_rn[p][3], vs_b5_ra[p][3], d); }
    memset(vs_b5_rn, 0, sizeof vs_b5_rn); memset(vs_b5_ra, 0, sizeof vs_b5_ra); memset(vs_b5_rl, 0, sizeof vs_b5_rl); vs_b5_rseen = vs_round;
}
/* (log) a kill move's thrust reached him (two players: from the stab rule, before its guard and cap) */
static void vs_b5_stab(int a, int w)
{
    if (vs_b5_off() || a < 0 || a > 1) return;
    vs_b5_round_tick(); vs_b5_rl[a]++;
    tt_dbg("[B5] TECH t=%u round=%d P%d kill_move landed on P%d (his state %u)\n", coop_now(), vs_round, a + 1, w + 1, MEM32((w ? coop_p2 : coop_first_char) + 0x408));
}
/* his swing seen: the guard (its reaction after). Its level's chance, as before; from Hard up also mid-string once its own blow is
 * out -- its last press 250 ms back or more: a player sees the swing coming and leaves the rest of the string (before: no guard
 * at all mid-string, and Hard and Expert, in strings most of the time, seldom raised it). 1: raised. [B5] GUARD each decision */
static int vs_b5_guard(VsCpu *c, int ma, int fi, int lvl, float df, float reach, int midstr, int bp, uint32_t now)
{
    const char *why; int up = 0, roll = -1;
    if (df >= reach + 2.0f) why = "far";
    else if (c->will_block) why = "already";
    else if (now < c->block_cool) why = "cool_down";
    else if (midstr && lvl < 3) why = "mid_string";
    else if (midstr && now - c->last < 250u) why = "own_blow";
    else { roll = (int)(vs_cpu_rand(c) % 100u); up = roll < bp; why = !up ? "chance" : midstr ? "raised_mid_string" : "raised"; }
    if (up && midstr) { c->c = 0; c->ck = 0; c->waitk = 0; }   /* (the string left) */
    { static int nl; if (getenv("TT_VS_B5LOG") || nl++ < 10) tt_dbg("[B5] GUARD t=%u round=%d P%d (lvl %d): P%d's swing %.1f away -- %s (chance %d, roll %d)\n", now, vs_round, ma + 1, lvl, fi + 1, df, why, bp, roll); }
    return up;
}
/* (build 24) the bow: with more than two, a lock on any of its foes counts (the cone's best was seldom the one it fights: it
 * aimed up to 2.9 s for nothing, standing -- a playtest: "it stands still, then reacts"); given up with no lock 0.8 s after LT,
 * after two arrows, or one of its foes within 4.5 (a blade at hand), then no bow for 2.5 s. 1: given up. [B5] BOW */
static uint32_t vs_b5_nobow[VS_MAXP];
static void vs_b5_nobow_for(int ma, uint32_t now, uint32_t ms) { if ((int32_t)(now + ms - vs_b5_nobow[ma & 7]) > 0) vs_b5_nobow[ma & 7] = now + ms; }
/* (2.0.4) arrows (axes, stones) left: its count (+0x304), as player 2's bot reads it. TT_VS_OLDAMMO: not looked at */
static int vs_cpu_ammo(uint32_t self) { return getenv("TT_VS_OLDAMMO") || (self >= 0x10000u && (int16_t)MEM16(self + 0x304) > 0); }
static int vs_b5_bow_ok(int ma, uint32_t now) { return (int32_t)(now - vs_b5_nobow[ma & 7]) >= 0; }   /* (2.0.4: the no-bow time whatever the build) */
static int vs_b5_bow_quit(VsCpu *c, int ma, int *locked, uint32_t cm, uint32_t now)
{
    static uint32_t lt[VS_MAXP]; static int s0[VS_MAXP]; int k = ma & 7, n = vs_ai_n(), p; const char *why = 0; uint32_t sa = vs_actor(ma);   /* (C2i: vs_ai_n) */
    if (!vs_b5_b24()) return 0;
    if (lt[k] != c->lt_t) { lt[k] = c->lt_t; s0[k] = c->shots; }
    if (!*locked && (n > 2 || !getenv("TT_VS_OLDC2I")) && cm >= 0x10000u) {   /* (C2i: two players too -- the lock on his twin) */ int lp = vs4_slot_of(MEM32(cm + 0x98)); *locked = lp >= 0 && lp != ma && vs4_foes(ma, lp) && vs4_alive(lp); }
    if (!*locked && now - c->lt_t >= 800u) why = "no lock";
    else if (c->shots - s0[k] >= 2 && now - c->shot_t >= 300u) why = "two arrows";
    else if (sa >= 0x10000u) for (p = 0; p < n; p++) { uint32_t a = vs_actor(p);
        if (p != ma && vs4_foes(ma, p) && vs4_alive(p) && a >= 0x10000u && hypotf(MEMF(a + 0xF0) - MEMF(sa + 0xF0), MEMF(a + 0xF4) - MEMF(sa + 0xF4)) < (vs_style(vs_skin_abs(ma))->kite && !getenv("TT_VS_OLDC2I") ? 3.8f : 4.5f)) { why = "a foe at hand"; break; } }   /* (C2i: an archer's 3.8, as plan 2's) */
    if (!why) return 0;
    vs_b5_nobow[k] = now + (getenv("TT_VS_OLDNOBOW") ? 2500u : 5000u); c->beat = 0;   /* (2.0.4: 5 s -- at him with the blade between, not arrow after arrow) */
    if (getenv("TT_VS_B5LOG")) tt_dbg("[B5] BOW t=%u P%d gives up the bow: %s (%u ms, %d arrows)\n", now, ma + 1, why, now - c->lt_t, c->shots - s0[k]);
    return 1;
}
/* (build 24, from the game's own enemies: they come at a hero from round him, not in a file) two or more CPUs on one foe with
 * more than two players: the further one (14 off at most) goes for his side away from the nearer one's -- round him on its own
 * side -- not up behind the other's back. TT_VS_NOFLANK: off. [B5] FLANK now and then */
static void vs_b5_flank(VsCpu *c, int ma, int fi, uint32_t self, float approach)
{
    int n = vs_nslots(), q, best = -1; uint32_t f, a; float fx, fy, md, bd = 1e9f, ax, ay, an, px, py, s, gx, gy;
    if (!vs_b5_b24() || n <= 2 || fi < 0 || fi >= n || (f = vs_actor(fi)) < 0x10000u || getenv("TT_VS_NOFLANK")) return;
    fx = MEMF(f + 0xF0); fy = MEMF(f + 0xF4); md = hypotf(MEMF(self + 0xF0) - fx, MEMF(self + 0xF4) - fy);
    if (md < approach + 1.5f || md > 14.0f) return;
    for (q = 0; q < n; q++) { float d; a = vs_actor(q);
        if (q == ma || q == fi || a < 0x10000u || !vs4_alive(q) || vs_b5_human(q) || vs_b5_tgt[q] != fi) continue;
        d = hypotf(MEMF(a + 0xF0) - fx, MEMF(a + 0xF4) - fy); if (d < md && d < bd) { bd = d; best = q; } }
    if (best < 0 || bd > approach + 3.0f) return;
    a = vs_actor(best); ax = fx - MEMF(a + 0xF0); ay = fy - MEMF(a + 0xF4); an = hypotf(ax, ay);
    if (an < 1e-3f) return;
    ax /= an; ay /= an; px = -ay; py = ax; s = (MEMF(self + 0xF0) - fx) * px + (MEMF(self + 0xF4) - fy) * py < 0.0f ? -1.0f : 1.0f;
    gx = fx + (px * s * 0.8f + ax * 0.6f) * approach; gy = fy + (py * s * 0.8f + ay * 0.6f) * approach;
    if (!vs_edge_ok(gx, gy, MEMF(self + 0xF8), 1)) return;
    c->gx = gx; c->gy = gy;
    { static uint32_t lg[VS_MAXP]; if (getenv("TT_VS_B5LOG") && coop_now() - lg[ma & 7] > 3000u) { lg[ma & 7] = coop_now();
        tt_dbg("[B5] FLANK t=%u P%d on P%d (%.1f away) with P%d at him (%.1f): to his side, %.1f %.1f\n", coop_now(), ma + 1, fi + 1, md, best + 1, bd, gx, gy); } }
}
/* (build 24) off a ledge to him: the edge check held it 1.5 s within half a unit (turned back or stopped at every way down),
 * him 2-12 units under it and 16 off at most -- 1.2 s with no edge check (a bot test: Legolas on a ledge of Balin's Tomb,
 * 4.8 over the others, stood ~40 s). TT_VS_NODROP: off. 1: no edge check this frame. [B5] DROP */
static int vs_b5_drop(VsCpu *c, int ma, uint32_t self, uint32_t foe, uint32_t now)
{
    static uint32_t since[VS_MAXP], seen[VS_MAXP], until[VS_MAXP]; static int lastn[VS_MAXP]; static float px[VS_MAXP], py[VS_MAXP]; int k = ma & 7; float sx, sy, dz, d;
    if (!vs_b5_b24() || foe < 0x10000u || self < 0x10000u || getenv("TT_VS_NODROP")) return 0;
    if ((int32_t)(until[k] - now) > 0) return 1;
    sx = MEMF(self + 0xF0); sy = MEMF(self + 0xF4);
    if (c->nedge != lastn[k]) { lastn[k] = c->nedge;   /* (the edge check acted the frame before) */
        if (!since[k] || now - seen[k] > 250u || (sx - px[k]) * (sx - px[k]) + (sy - py[k]) * (sy - py[k]) > 0.25f) { since[k] = now; px[k] = sx; py[k] = sy; }
        seen[k] = now; }
    else if (now - seen[k] > 250u) since[k] = 0;
    if (!since[k] || now - since[k] < 1500u) return 0;
    dz = MEMF(foe + 0xF8) - MEMF(self + 0xF8); d = hypotf(MEMF(foe + 0xF0) - sx, MEMF(foe + 0xF4) - sy);
    if (dz > -2.0f || dz < -12.0f || d > 16.0f) return 0;
    until[k] = now + 1200u; since[k] = 0;
    if (getenv("TT_VS_B5LOG")) tt_dbg("[B5] DROP t=%u P%d at %.1f %.1f %.1f: held by the edge, him %.1f under and %.1f off -- down to him\n", now, ma + 1, sx, sy, MEMF(self + 0xF8), -dz, d);
    return 1;
}
/* a technique under way: its buttons, and the game's state watched for it. 1: the frame is its */
static int vs_b5_tech_run(VsCpu *c, CoopPad *o, int ma, int fi, uint32_t self, uint32_t now)
{
    int k = ma & 7; uint32_t st, el, want, len; const VsB5Body *b;
    if (vs_b5_off()) return 0;
    vs_b5_round_tick();
    if (!vs_b5_tq[k].kind) return 0;
    st = MEM32(self + 0x408); el = now - vs_b5_tq[k].t0;
    b = vs_b5_body(ma); want = b->want[vs_b5_tq[k].kind]; len = vs_b5_tq[k].kind == 1 ? 1300u : 2400u;   /* (before: Aragorn's 59, 31, 17 for all) */
    if (vs_b5_b24() && b == vs_b5_bodies + 2 && vs_b5_tq[k].kind == 2) want = 31u;   /* (build 24: Gimli's kill move, 31 -- it stood in it 2.4 s, "not taken") */
    if (st == want && !vs_b5_tq[k].seen) { uint32_t f = vs_actor(fi); vs_b5_tq[k].seen = 1; vs_b5_rn[k][vs_b5_tq[k].kind]++;
        tt_dbg("[B5] TECH t=%u round=%d P%d %s done (state %u at %u ms; P%d %.1f away, his state %u)\n", now, vs_round, ma + 1, vs_b5_tnm[vs_b5_tq[k].kind], st, el, fi + 1,
               f >= 0x10000u ? sqrtf((MEMF(f + 0xF0) - MEMF(self + 0xF0)) * (MEMF(f + 0xF0) - MEMF(self + 0xF0)) + (MEMF(f + 0xF4) - MEMF(self + 0xF4)) * (MEMF(f + 0xF4) - MEMF(self + 0xF4))) : -1.0f,
               f >= 0x10000u ? MEM32(f + 0x408) : 0u); }
    /* (build 24) not taken by the game: let go once its state is no move of its own (back jump 0.45 s, kill move 1 s, devastating
     * 1.1 s -- its Y held 0.95 s) -- before, no button to the end of its window, and it stood (a playtest: "still, then it reacts") */
    if (vs_b5_b24() && !vs_b5_tq[k].seen && el >= (vs_b5_tq[k].kind == 1 ? 450u : vs_b5_tq[k].kind == 2 ? 1000u : 1100u) && !vs_b5_busy(b, st)) len = el;
    if (el >= len || (vs_b5_tq[k].seen && st != want)) {   /* (its window, or its state over) */
        if (!vs_b5_tq[k].seen) tt_dbg("[B5] TECH t=%u round=%d P%d %s not taken (state %u)\n", now, vs_round, ma + 1, vs_b5_tnm[vs_b5_tq[k].kind], st);
        if (vs_b5_tq[k].after == 4) { c->plan = 4; c->beat = now; c->fire_until = now + 1300u; }   /* (an archer: off a few steps more, then the bow) */
        vs_b5_tq[k].kind = 0; vs_b5_tq[k].after = 0; c->next = now + 150u; c->c = 0; c->ck = 0; c->waitk = 0;
        return 0;
    }
    if (vs_b5_tq[k].kind == 1) { if (el < 100u) o->analog[4] = 255; }
    else if (vs_b5_tq[k].kind == 2) { if (el < 100u) o->analog[7] = 255; }   /* (RT: the thrust, him lying) */
    else if (el < 950u) o->analog[3] = 255;
    return 1;
}
/* a technique's start (Hard: the back jump; Expert: all three), once per 400 ms at most, in reach between strings. 1: started */
static int vs_b5_tech_pick(VsCpu *c, CoopPad *o, int ma, int fi, int lvl, uint32_t self, uint32_t foe, float df, float reach, float fcos,
                           int midstr, int fgnd, uint32_t f_sw, uint32_t f_gd, uint32_t now)
{
    extern int tt_vs_no_ranged(void);
    int k = ma & 7, t = 0, n = vs_nslots(), p, crowd = 0, quota; uint32_t r, rt = now - vs_round_t0, fs, ms = MEM32(self + 0x408); const char *why = "";
    int32_t mhp = (int32_t)MEM32(self + 0x2FC), mmx = (int32_t)MEM32(self + 0x300), fhp = (int32_t)MEM32(foe + 0x2FC); const VsB5Body *b;
    if (vs_b5_off() || lvl < 3) return 0;
    vs_b5_round_tick();
    if (vs_b5_tq[k].kind || midstr || now < c->next || now < c->hold || (c->c && c->ck < (int)strlen(c->c)) || now - vs_b5_tq[k].gate < 400u) return 0;
    vs_b5_tq[k].gate = now; r = vs_cpu_rand(c) % 100u; fs = MEM32(foe + 0x408);
    /* (its own fall and rise 44-52, its parry 33/37, a press under way, a move of its own -- the knock down, the kill move, the back jump, the
     * devastating attack -- no technique: the game takes none from there; each body's states, vs_b5_bodies) */
    b = vs_b5_body(ma);
    if (vs_b5_busy(b, ms)) {
        static int nb; if (nb++ < 10 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B5] TECH t=%u round=%d P%d held: its own state %u\n", now, vs_round, ma + 1, ms);
        return 0; }
    for (p = 0; p < n; p++) { uint32_t a = vs_actor(p); if (p != ma && vs4_foes(ma, p) && vs4_alive(p) && a >= 0x10000u &&
        hypotf(MEMF(a + 0xF0) - MEMF(self + 0xF0), MEMF(a + 0xF4) - MEMF(self + 0xF4)) < 5.0f) crowd++; }
    /* the back jump: out of a crowd after its string, losing and hurt, (Expert) his swing coming; a round with none yet (Expert) */
    quota = lvl >= 4 && rt > 6000u;
    if (fgnd) {   /* (him lying: the kill move only, Expert; nothing else reaches him there) */
        int b24 = vs_b5_b24();   /* (build 24: him lying (48, not falling 47), in reach, facing him, 40% -- it came 0.9-1.6 s on, him up again, and landed none) */
        if (lvl >= 4 && now >= vs_b5_tq[k].cool[2] && df <= (b24 ? reach : reach + 0.5f) && fcos >= (b24 ? 0.8f : 0.5f) && (!b24 || fs == 48u)
            && (r < (b24 ? 40u : 70u) || (quota && !vs_b5_rn[k][2]))) { t = 2; why = "on_ground"; }
        else return 0;
    }
    if (!t && now >= vs_b5_tq[k].cool[1]) {
        if (crowd >= 2 && now - c->step_t < 900u && r < 60u) { t = 1; why = "crowd"; }
        else if (mmx > 0 && mhp * 100 < mmx * 35 && fhp > mhp && df < reach + 1.0f && r < 30u) { t = 1; why = "hurt"; }
        else if (lvl >= 4 && now - f_sw < 150u && df < reach && r < 35u) { t = 1; why = "his_swing"; }
        else if (quota && !vs_b5_rn[k][1] && r < 40u) { t = 1; why = "round_quota"; }
        if (t == 1) { float fx = MEMF(self + 0x70), fy = MEMF(self + 0x74), fn = sqrtf(fx * fx + fy * fy), sx = MEMF(self + 0xF0), sy = MEMF(self + 0xF4), sz = MEMF(self + 0xF8);
            if (fn < 1e-3f || !vs_edge_ok(sx - fx / fn * 4.0f, sy - fy / fn * 4.0f, sz, 1) || !vs_edge_ok(sx - fx / fn * 8.0f, sy - fy / fn * 8.0f, sz, 1)) {
                static int nl; if (nl++ < 10 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B5] TECH t=%u round=%d P%d back_jump held: no ground behind it\n", now, vs_round, ma + 1);
                t = 0; vs_b5_tq[k].cool[1] = now + 1500u; } }
    }
    /* Expert: the devastating attack (a calm stance, in reach, his swing not coming; it throws him down: the kill move next) */
    if (!t && lvl >= 4 && fs != 47u && fs != 48u) {
        int calm = ms == b->calm[0] || ms == b->calm[1], qd = quota && !vs_b5_rn[k][3];   /* (from 6 the game seldom took it; Gimli stands in 2/3) */
        if (now >= vs_b5_tq[k].cool[3] && calm && df <= reach + 0.2f && now - f_sw > (qd ? 300u : 600u) && ((r >= 80u && r < 92u) || (qd && r < 60u))) { t = 3; why = qd ? "round_quota" : "chance"; }
    }
    if (!t) return 0;
    vs_b5_tq[k].kind = t; vs_b5_tq[k].seen = 0; vs_b5_tq[k].t0 = now; vs_b5_tq[k].cool[t] = now + (t == 1 ? 2500u : t == 2 ? 3000u : 4000u); vs_b5_ra[k][t]++;
    vs_b5_tq[k].after = t == 1 && vs_style(vs_skin_abs(ma))->kite && c->shots < 10 && !tt_vs_no_ranged() ? 4 : 0;
    c->c = 0; c->ck = 0; c->waitk = 0; c->rest_until = 0;
    tt_dbg("[B5] TECH t=%u round=%d P%d (lvl %d) %s pressed (%s; P%d %.1f away, facing %.2f, crowd %d, hp %d/%d, its state %u)\n", now, vs_round, ma + 1, lvl, vs_b5_tnm[t], why, fi + 1, df, fcos, crowd, mhp, fhp, MEM32(self + 0x408));
    return vs_b5_tech_run(c, o, ma, fi, self, now);
}

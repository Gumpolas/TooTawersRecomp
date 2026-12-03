/* ---- The128ReBits mod, block 9: the CPU as a team mate (tools/codex/ESTUDIO_IA_B9.md)
 * 1 the split: with sides, the cap of CPUs on one foe counts its own side's only -- ceil(its side standing / his side
 *   standing): 2 vs 2, one each; one more on one under 30 % (Hard, Expert); one on a human (Easy). All against all: as
 *   before, but a cap of 2 for Hard and Expert (they had none). [B9] SPLIT. TT_VS_NO9SPLIT
 * 2 its human: the foe on the human of its side nearest it (he hurt him in the last 3 s, or a CPU after him within 7, a
 *   human within 4.5) comes first -- Easy 2, Normal 4, Hard 6, Expert 7 points off his score. [B9] GUARDHUMAN.
 *   TT_VS_NO9HUMAN
 * 3 room: off a team mate nearer than 2.2, and 450 ms off the line of a team mate's blow on their foe (it stood between
 *   them, his body in his way). [B9] SEP. TT_VS_NO9SEP
 * 4 low health (Hard under 25 %, Expert under 30 %) with its foe not on it yet: to its team mate, once a round; back to the
 *   fight there, once he is low or has two on him, once its foe catches it, or after 6 s. [B9] RETREAT / RETURN.
 *   TT_VS_NO9RETREAT
 * 5 tactics: Normal runs in on a swing at the air too (40 %; its log [B9] TACTIC, not "his swing missed"), one under a
 *   quarter first (Normal up), circling where it would stand (Normal up), an archer's bow on a foe its team mate fights
 *   (2.5 times the chance). [B9] TACTIC. TT_VS_NO9TACT
 * 6 the levels: vs9_levels below, beside block 5's table (its reaction, beat and chances unchanged).
 * [STATS] each round and each match, per player: won, knockouts, falls, damage dealt and taken, time standing, swings and
 * swings at the air (no foe of his within his reach + 1), piles (two CPUs or more on him), the mean distance to the
 * nearest team mate, and its [B9] counts -- log only, on with TT_VS_OLD9 too (the baseline). TT_VS_NOSTATS: none.
 * TT_VS_OLD9=1 (or TT_VS_OLD5): block 9's CPU off, as build 8's. */
extern int tt_vs_teams(void);
typedef struct { const char *name; int protect, retreat_pct, punish_pct, finish, circle; } Vs9Level;
static const Vs9Level vs9_levels[5] = {   /* (index 0: Normal, as vs_b5_levels) */
    { "Normal", 4, 0, 40, 1, 1 }, { "Easy", 2, 0, 0, 0, 0 }, { "Normal", 4, 0, 40, 1, 1 }, { "Hard", 6, 25, 100, 1, 1 }, { "Expert", 7, 30, 100, 1, 1 } };
static const Vs9Level *vs9_lv(int lvl) { return vs9_levels + (lvl < 0 || lvl > 4 ? 0 : lvl); }
static int vs9_off(void)
{
    static int v = -1;
    if (v < 0) { const char *e = getenv("TT_VS_OLD9"), *const k[5] = { "TT_VS_NO9SPLIT", "TT_VS_NO9HUMAN", "TT_VS_NO9SEP", "TT_VS_NO9RETREAT", "TT_VS_NO9TACT" }; int i;
        v = (e && atoi(e) == 1) || vs_b5_off();
        tt_dbg("[B9] team play: %s\n", v ? "off (TT_VS_OLD9=1 or TT_VS_OLD5: build 8's CPU)" : "on");
        for (i = 0; i < 5 && !v; i++) if (getenv(k[i])) tt_dbg("[B9] %s: that part off\n", k[i]); }
    return v;
}
static int vs9_part(const char *k) { return !vs9_off() && !getenv(k); }
typedef struct { int won, kos, downs, dmg, taken, swings, air, piled, sep, retreat, guard; uint32_t up_ms, ad_n; float ad_sum; } Vs9St;
static Vs9St vs9_r[VS_MAXP], vs9_m[VS_MAXP];
static float vs9_dist(int a, int b)
{
    uint32_t x = vs_actor(a), y = vs_actor(b);
    if (x < 0x10000u || y < 0x10000u) return 1e9f;
    return hypotf(MEMF(x + 0xF0) - MEMF(y + 0xF0), MEMF(x + 0xF4) - MEMF(y + 0xF4));
}
static int vs9_pct(int p) { uint32_t a = vs_actor(p); int hp, mx; if (a < 0x10000u) return 0; hp = (int32_t)MEM32(a + 0x2FC); mx = (int32_t)MEM32(a + 0x300); return mx > 0 ? (hp < 0 ? 0 : hp) * 100 / mx : 100; }
static int vs9_mate(int a, int b) { return a != b && tt_vs_teams() && !vs4_foes(a, b); }
static int vs9_piled(int p) { int n = vs_nslots(), q, k = 0; for (q = 0; q < n && q < VS_MAXP; q++) if (q != p && vs4_foes(q, p) && vs4_alive(q) && !vs_b5_human(q) && vs_b5_tgt[q] == p) k++; return k; }
/* 1 the split: does q count on a target of me's (with sides, its own side only) */
static int vs9_counts(int me, int q) { if (!vs9_part("TT_VS_NO9SPLIT") || !tt_vs_teams()) return 1; return !vs4_foes(me, q); }
/* 1 enough on p already (on: those counted, cap5: block 5's cap) */
static int vs9_full(int me, int p, int lvl, int on, int cap5, int hu, int hp, int mx)
{
    int n = vs_nslots(), q, mine = 0, foes = 0, cap, full;
    if (!vs9_part("TT_VS_NO9SPLIT")) return on >= cap5;
    if (tt_vs_teams()) {
        for (q = 0; q < n && q < VS_MAXP; q++) if (vs4_alive(q) || q == me) { if (vs4_foes(me, q)) foes++; else mine++; }   /* (its side standing, itself in; his) */
        cap = foes > 0 ? (mine + foes - 1) / foes : 1; if (cap < 1) cap = 1;
        if (lvl >= 3 && mx > 0 && hp * 10 < mx * 3) cap++;   /* (one under 30 %: one more, to finish him) */
        if (lvl == 1 && hu) cap = 1;
    } else cap = lvl == 1 ? 1 : 2;
    full = on >= cap;
    if (full != (on >= cap5)) { static uint32_t lg[VS_MAXP][VS_MAXP]; uint32_t now = coop_now(); int k = me & 7, j = p & 7;
        if (now - lg[k][j] > 3000u) { lg[k][j] = now; tt_dbg("[B9] SPLIT t=%u P%d (lvl %d) on P%d: %d of %s on him, cap %d (build 8's cap %d) -- %s\n", now, me + 1, lvl, p + 1, on,
                                                              tt_vs_teams() ? "its side" : "the CPUs", cap, cap5 > 4 ? 0 : cap5, full ? "another first" : "him too"); } }
    return full;
}
/* 2 its human: points off foe p's score (p after the human of its side nearest it) */
static float vs9_guard(int me, int p, int lvl)
{
    int n = vs_nslots(), h, hb = -1, on; float hd = 1e9f, ph; uint32_t now = coop_now();
    if (!vs9_part("TT_VS_NO9HUMAN") || !tt_vs_teams() || me < 0 || me >= VS_MAXP || vs_b5_human(me)) return 0.0f;
    for (h = 0; h < n && h < VS_MAXP; h++) if (vs9_mate(me, h) && vs_b5_human(h) && vs4_alive(h)) { float d = vs9_dist(me, h); if (d < hd) { hd = d; hb = h; } }
    if (hb < 0) return 0.0f;
    ph = vs9_dist(p, hb);
    on = (now - vs_hurt_t[hb] < 3000u && vs_hurt_by[hb] == p) || (vs_b5_human(p) ? ph < 4.5f : vs_b5_tgt[p] == hb && ph < 7.0f);
    if (!on) return 0.0f;
    { static uint32_t lg[VS_MAXP][VS_MAXP]; int k = me & 7, j = p & 7;
        if (now - lg[k][j] > 3000u) { lg[k][j] = now; vs9_r[k].guard++;
            tt_dbg("[B9] GUARDHUMAN t=%u P%d (lvl %d): P%d on its human P%d (%.1f from him%s) -- %d points his way\n", now, me + 1, lvl, p + 1, hb + 1, ph,
                   now - vs_hurt_t[hb] < 3000u && vs_hurt_by[hb] == p ? ", he hurt him" : "", vs9_lv(lvl)->protect); } }
    return (float)vs9_lv(lvl)->protect;
}
/* 5 one under a quarter: points off his score (Normal up) */
static float vs9_finish(int lvl, int hp, int mx)
{
    if (!vs9_part("TT_VS_NO9TACT") || !vs9_lv(lvl)->finish || mx <= 0 || hp * 4 >= mx) return 0.0f;
    return lvl == 2 ? 2.5f : 1.5f;   /* (Hard and Expert weigh his health already) */
}
/* 3 room: off a team mate too near, off the line of his blow. Its stick only, never its buttons, nor mid-string */
static void vs9_sep(CoopPad *o, int ma, uint32_t self, int fi, int midstr, uint32_t now)
{
    static uint32_t until[VS_MAXP], lg[VS_MAXP]; static float ux[VS_MAXP], uy[VS_MAXP]; static int near_was[VS_MAXP];
    int n = vs_nslots(), q, k = ma & 7, btn = o->analog[0] | o->analog[1] | o->analog[2] | o->analog[3], near = 0; float sx, sy, rx = 0.0f, ry = 0.0f, fx = 0.0f, fy = 0.0f; uint32_t f;
    if (!vs9_part("TT_VS_NO9SEP") || n <= 2 || !tt_vs_teams() || self < 0x10000u || midstr) return;
    sx = MEMF(self + 0xF0); sy = MEMF(self + 0xF4);
    f = fi >= 0 && fi < n ? vs_actor(fi) : 0;
    if (f >= 0x10000u) { fx = MEMF(f + 0xF0); fy = MEMF(f + 0xF4); }
    for (q = 0; q < n && q < VS_MAXP; q++) { uint32_t a = vs_actor(q); float ax, ay, d;
        if (!vs9_mate(ma, q) || !vs4_alive(q) || a < 0x10000u) continue;
        ax = sx - MEMF(a + 0xF0); ay = sy - MEMF(a + 0xF4); d = hypotf(ax, ay);
        if (d < 2.2f && d > 1e-3f) { rx += ax / d * (2.2f - d) / 2.2f; ry += ay / d * (2.2f - d) / 2.2f; near = 1; }
        if (f >= 0x10000u && (int32_t)(until[k] - now) <= 0) {   /* (in front of his blow: both on that foe, it between them) */
            int on_him = vs_b5_human(q) ? vs9_dist(q, fi) < vs4_reach(q) + vs4_body(fi) + 2.0f : vs_b5_tgt[q] == fi;
            float lx = fx - MEMF(a + 0xF0), ly = fy - MEMF(a + 0xF4), ll = hypotf(lx, ly);
            if (on_him && ll > 1e-3f && ll < vs4_reach(q) + vs4_body(fi) + 2.0f) {
                float t = ((sx - MEMF(a + 0xF0)) * lx + (sy - MEMF(a + 0xF4)) * ly) / (ll * ll), cx = MEMF(a + 0xF0) + lx * t, cy = MEMF(a + 0xF4) + ly * t, pd = hypotf(sx - cx, sy - cy);
                if (t > 0.1f && t < 0.9f && pd < 1.4f) { float nx = -ly / ll, ny = lx / ll;
                    if ((sx - cx) * nx + (sy - cy) * ny < 0.0f) { nx = -nx; ny = -ny; }
                    until[k] = now + 450u; ux[k] = nx; uy[k] = ny; vs9_r[k].sep++;
                    if (now - lg[k] > 1500u) { lg[k] = now; tt_dbg("[B9] SEP t=%u P%d: between its team mate P%d and P%d (%.1f off his line, %.0f%% along) -- off the line\n", now, ma + 1, q + 1, fi + 1, pd, t * 100.0f); } } } } }
    if (near && !near_was[k]) { vs9_r[k].sep++; if (now - lg[k] > 1500u) { lg[k] = now; tt_dbg("[B9] SEP t=%u P%d: a team mate within 2.2 -- room\n", now, ma + 1); } }
    near_was[k] = near;
    if (btn) return;
    if ((int32_t)(until[k] - now) > 0) { float dx = fx - sx, dy = fy - sy, dn = hypotf(dx, dy); if (dn > 1e-3f) { dx /= dn; dy /= dn; } else dx = dy = 0.0f;
        vs_cpu_stick(o, ux[k] + dx * 0.25f, uy[k] + dy * 0.25f, 26000.0f); vs_b5_why[k] = 's'; return; }
    if (near) { float m = vs_b5_want[vs_b5_me][2];
        if (m > 0.0f) vs_cpu_stick(o, vs_b5_want[vs_b5_me][0] + rx * 1.5f, vs_b5_want[vs_b5_me][1] + ry * 1.5f, m > 14000.0f ? m : 14000.0f);
        else if (hypotf(rx, ry) > 0.2f) vs_cpu_stick(o, rx, ry, 14000.0f); }
}
/* 4 low health: to its team mate. 1: the frame is the retreat's */
static int vs9_retreat(VsCpu *c, CoopPad *o, int ma, int lvl, uint32_t self, float df, float reach, int32_t mhp, int midstr, uint32_t now)
{
    static uint32_t t0[VS_MAXP]; static int done_r[VS_MAXP] = { -1, -1, -1, -1, -1, -1, -1, -1 }, mate[VS_MAXP] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    int k = ma & 7, n = vs_nslots(), q, best = -1, mx = self >= 0x10000u ? (int32_t)MEM32(self + 0x300) : 0, pct = mx > 0 ? mhp * 100 / mx : 100; float bd = 1e9f; const char *why = 0; uint32_t a;
    const Vs9Level *L9 = vs9_lv(lvl);
    if (!vs9_part("TT_VS_NO9RETREAT") || n <= 2 || !tt_vs_teams() || L9->retreat_pct <= 0 || self < 0x10000u) return 0;
    if (t0[k] && done_r[k] != vs_round) t0[k] = 0;   /* (a new round) */
    if (!t0[k]) {
        if (done_r[k] == vs_round || midstr || pct >= L9->retreat_pct || df < reach + 1.0f) return 0;
        for (q = 0; q < n && q < VS_MAXP; q++) { float d; if (!vs9_mate(ma, q) || !vs4_alive(q) || vs9_pct(q) < 35 || vs9_piled(q) >= 2) continue;
            d = vs9_dist(ma, q); if (d > 5.0f && d < bd) { bd = d; best = q; } }
        if (best < 0) return 0;
        t0[k] = now | 1u; mate[k] = best; done_r[k] = vs_round; vs9_r[k].retreat++;
        tt_dbg("[B9] RETREAT t=%u P%d (lvl %d): health %d%% (under %d%%), its foe %.1f away -- to its team mate P%d %.1f away\n", now, ma + 1, lvl, pct, L9->retreat_pct, df, best + 1, bd);
    }
    q = mate[k];
    if (q < 0 || !vs4_alive(q)) why = "its team mate is down";
    else if (vs9_dist(ma, q) < 3.5f) why = "with its team mate";
    else if (vs9_pct(q) < 35) why = "its team mate is low";
    else if (vs9_piled(q) >= 2) why = "its team mate has two on him";
    else if (df < reach) why = "its foe caught it";
    else if (now - t0[k] > 6000u) why = "6 s";
    else if (pct >= 40) why = "its health back";
    if (why) { tt_dbg("[B9] RETURN t=%u P%d: %s (%u ms) -- back to the fight\n", now, ma + 1, why, now - t0[k]); t0[k] = 0; return 0; }
    a = vs_actor(q);
    coop_bot_go(&c->k, o, self, MEMF(a + 0xF0), MEMF(a + 0xF4), 2.5f); c->plan = 0;
    return 1;
}
/* 5 his swing at the air: Normal runs in too (40 %); Hard and Expert always, as before. 1: in */
static int vs9_cue_lvl(VsCpu *c, int ma, int lvl, float df)
{
    if (lvl >= 3) return 1;
    if (lvl < 2 || !vs9_part("TT_VS_NO9TACT") || (int)(vs_cpu_rand(c) % 100u) >= vs9_lv(lvl)->punish_pct) return 0;
    { static int nl; if (nl++ < 20 || getenv("TT_VS_COMBATLOG")) tt_dbg("[B9] TACTIC t=%u P%d (lvl %d): his swing at the air %.1f away -- in on him (Normal's punish)\n", coop_now(), ma + 1, lvl, df); }
    return 1;
}
static int vs9_cue_on(int lvl) { return lvl >= 3 || (lvl == 2 && !vs9_off()); }
/* 5 where it would stand (its plan "hold"), near him: circling him (Normal up). 1: the stick set */
static int vs9_hold(CoopPad *o, int ma, int lvl, float dx, float dy, float df, float approach, uint32_t now)
{
    float ux, uy, s, r;
    if (!vs9_part("TT_VS_NO9TACT") || !vs9_lv(lvl)->circle || df < 1e-3f || df > approach + 4.0f) return 0;
    ux = dx / df; uy = dy / df; s = (((now / 1500u) + (uint32_t)ma) & 1u) ? 1.0f : -1.0f; r = (df - approach) / approach;
    vs_cpu_stick(o, -uy * s + ux * r, ux * s + uy * r, 16000.0f); vs_b5_why[ma & 7] = 'c';
    { static uint32_t lg[VS_MAXP]; if (now - lg[ma & 7] > 3000u) { lg[ma & 7] = now; tt_dbg("[B9] TACTIC t=%u P%d (lvl %d): circling him %.1f away -- not standing\n", now, ma + 1, lvl, df); } }
    return 1;
}
/* 5 an archer's bow on a foe its team mate fights: its chance times 2.5 */
static float vs9_rp(int ma, int fi, const char *nm)
{
    int n = vs_nslots(), q;
    if (!vs9_part("TT_VS_NO9TACT") || n <= 2 || !tt_vs_teams() || fi < 0 || fi >= n || vs_cpu_ranged_pref(nm) < 1.3f) return 1.0f;
    for (q = 0; q < n && q < VS_MAXP; q++) if (vs9_mate(ma, q) && vs4_alive(q) && vs9_dist(q, fi) < 5.5f) {
        static uint32_t lg[VS_MAXP]; uint32_t now = coop_now();
        if (now - lg[ma & 7] > 3000u) { lg[ma & 7] = now; tt_dbg("[B9] TACTIC t=%u P%d %s: P%d fights its team mate P%d -- the bow first\n", now, ma + 1, nm ? nm : "?", fi + 1, q + 1); }
        return 2.5f; }
    return 1.0f;
}
/* [STATS] a new press of an attack button (vs_pad_rules): at the air when no foe of his is within his reach + 1 */
static void vs9_swing(int who)
{
    int n = vs_nslots(), p = who == 0 ? 0 : n > 2 ? vs_cur_slot : 1, q, air = 1;
    if (vs_state != 0 || p < 0 || p >= VS_MAXP || vs_actor(p) < 0x10000u) return;
    for (q = 0; q < n && q < VS_MAXP; q++) if (q != p && vs4_foes(p, q) && vs4_alive(q) && vs9_dist(p, q) < vs4_reach(p) + vs4_body(q) + 1.0f) { air = 0; break; }
    vs9_r[p].swings++; vs9_r[p].air += air;
}
static void vs9_add(Vs9St *m, const Vs9St *r)
{
    m->won += r->won; m->kos += r->kos; m->downs += r->downs; m->dmg += r->dmg; m->taken += r->taken; m->swings += r->swings; m->air += r->air;
    m->piled += r->piled; m->sep += r->sep; m->retreat += r->retreat; m->guard += r->guard; m->up_ms += r->up_ms; m->ad_n += r->ad_n; m->ad_sum += r->ad_sum;
}
static void vs9_print(const char *what, int num, const Vs9St *S, int w, uint32_t ms, int rounds)
{
    int n = vs_nslots(), p; char wb[24];
    if (w < 0) snprintf(wb, sizeof wb, "none"); else snprintf(wb, sizeof wb, tt_vs_teams() ? "TEAM %d" : "P%d", w + 1);
    tt_dbg("[STATS] %s %d over: winner %s, %u ms, %d rounds, %d players%s, team play %s\n", what, num, wb, ms, rounds, n, tt_vs_teams() ? " in two teams" : "", vs9_off() ? "off" : "on");
    for (p = 0; p < n && p < VS_MAXP; p++) { const Vs9St *s = S + p;
        tt_dbg("[STATS] %s %d P%d %s lvl=%d team=%d won=%d ko=%d down=%d dmg=%d taken=%d up_ms=%u swings=%d air=%d piled=%d ally_d=%.1f sep=%d retreat=%d guard=%d\n",
               what, num, p + 1, vs_skin_abs(p), tt_vs_cpu(p), tt_vs_teams() ? (p & 1) + 1 : p + 1, s->won, s->kos, s->downs, s->dmg, s->taken, s->up_ms, s->swings, s->air, s->piled,
               s->ad_n ? s->ad_sum / (float)s->ad_n : -1.0f, s->sep, s->retreat, s->guard); }
}
static int vs9_winner(void)
{
    int n = vs_nslots(), p, s0 = 0, s1 = 0, up = 0, last = -1;
    if (n <= 2) return vs_last_win;
    for (p = 0; p < n && p < VS_MAXP; p++) if (vs4_alive(p)) { up++; last = p; if (p & 1) s1++; else s0++; }
    if (tt_vs_teams()) return s0 && !s1 ? 0 : s1 && !s0 ? 1 : -1;
    return up == 1 ? last : -1;
}
/* [STATS] every Versus frame (vs_frame): the round's sums; its lines once the round is over, the match's once it is won */
/* (block 9b) a fighter lying in the fight (state 50, the death's end) with health and not KO'd: stood up as the round
 * start does players 1 and 2 (47, block mask cleared, INP_RESSURECT 28). Seen: P3 Legolas, down at a round's end in 57,
 * revived, then the death ran on to 50 and he lay there, hits doing nothing, and the round never ended (Balin, build 8
 * too). TT_VS_NOUPFIX=1: off. */
static void vs9_upfix(uint32_t now)
{
    static uint32_t since[VS_MAXP]; static int nfix; int n = vs_nslots(), p;
    extern int tt_vs_on(void);
    if (!tt_vs_on() || getenv("TT_VS_NOUPFIX")) return;
    if (n > VS_MAXP) n = VS_MAXP;
    for (p = 0; p < n; p++) { uint32_t a = vs_actor(p), st; int32_t hp;
        if (a < 0x10000u || vs_state != 0 || now - vs_round_t0 < 1500u || vs_down_abs(p) || vs_fell[p]) { since[p] = 0; continue; }
        st = MEM32(a + 0x408); hp = (int32_t)MEM32(a + 0x2FC);
        if (hp <= 0 || st != 50u) { since[p] = 0; continue; }
        if (!since[p]) { since[p] = now | 1u; continue; }
        if (now - since[p] < 1000u) continue;
        since[p] = 0;
        MEM32(a + 0x3D8 + 0x50) = 0; MEM32(a + 0x3D8 + 0x54) = 0;
        MEM32(a + 0x49C) &= ~0x40u; MEM32(a + 0x110) |= 0x20u;
        MEM32(a + 0x408) = 47; MEMF(a + 0x420) = 0.0f; coop_hero_state(a, 28u);
        if (nfix++ < 20) tt_dbg("[B9] UPFIX t=%u round=%d P%d lay in state 50 with %d health in the fight: stood up (-> %u)\n", now, vs_round, p + 1, (int)hp, MEM32(a + 0x408));
    }
}
static void vs9_stats_frame(uint32_t now)
{
    static uint32_t last, samp, r0, m0; static int st_was = -1, out_was[VS_MAXP], pile_was[VS_MAXP], round_seen, rounds, match_n; static int32_t hp_was[VS_MAXP]; static unsigned lv = ~0u;
    int n = vs_nslots(), p, q; uint32_t dt;
    extern int tt_vs_on(void);
    if (!tt_vs_on() || getenv("TT_VS_NOSTATS")) return;
    if (n > VS_MAXP) n = VS_MAXP;
    if (lv != coop_level_n) { lv = coop_level_n; memset(vs9_m, 0, sizeof vs9_m); rounds = 0; m0 = now; st_was = -1; round_seen = 0; }
    if (vs_round < round_seen) { if (rounds) tt_dbg("[STATS] match reset after %d rounds (a restart)\n", rounds); memset(vs9_m, 0, sizeof vs9_m); rounds = 0; m0 = now; }
    round_seen = vs_round;
    dt = last && now - last < 200u ? now - last : 0u; last = now;
    if (vs_state == 0 && st_was != 0) {   /* (a round starts) */
        memset(vs9_r, 0, sizeof vs9_r); r0 = now; samp = now;
        if (!rounds) m0 = now;
        for (p = 0; p < n; p++) { uint32_t a = vs_actor(p); hp_was[p] = a >= 0x10000u ? (int32_t)MEM32(a + 0x2FC) : 0; out_was[p] = !vs4_alive(p); pile_was[p] = 0; } }
    if (vs_state == 0 || st_was == 0) {
        for (p = 0; p < n; p++) { uint32_t a = vs_actor(p); int32_t hp; int out;
            if (a < 0x10000u) continue;
            hp = (int32_t)MEM32(a + 0x2FC);
            if (hp < hp_was[p] && hp_was[p] - hp < 5000) { int d = hp_was[p] - hp, by = n <= 2 ? (p ^ 1) : now - vs_hurt_t[p] < 1500u ? vs_hurt_by[p] : -1;
                vs9_r[p].taken += d; if (by >= 0 && by < n && by != p) vs9_r[by].dmg += d; }
            hp_was[p] = hp;
            out = !vs4_alive(p);
            if (out && !out_was[p]) { int k = n <= 2 ? (p ^ 1) : vs_fell[p] ? vs4_kicker[p] : vs4_by[p]; vs9_r[p].downs++; if (k >= 0 && k < n && k != p) vs9_r[k].kos++; }
            out_was[p] = out;
            if (!out && vs_state == 0) vs9_r[p].up_ms += dt;
            if (n > 2) { int c = vs9_piled(p); if (c >= 2 && !pile_was[p]) vs9_r[p].piled++; pile_was[p] = c >= 2; } }
        if (n > 2 && tt_vs_teams() && now - samp >= 250u) { samp = now;
            for (p = 0; p < n; p++) { float bd = 1e9f; if (!vs4_alive(p)) continue;
                for (q = 0; q < n; q++) if (vs9_mate(p, q) && vs4_alive(q)) { float d = vs9_dist(p, q); if (d < bd) bd = d; }
                if (bd < 1e8f) { vs9_r[p].ad_sum += bd; vs9_r[p].ad_n++; } } } }
    if (st_was == 0 && vs_state != 0) {   /* (the round over) */
        int w = vs9_winner();
        for (p = 0; p < n; p++) vs9_r[p].won = w >= 0 && (tt_vs_teams() ? (p & 1) == w : p == w);
        rounds++;
        vs9_print(vs_state == 3 ? "round (restarted)" : "round", vs_round, vs9_r, w, now - r0, 1);
        for (p = 0; p < n; p++) vs9_add(vs9_m + p, vs9_r + p);
        if (vs_state == 2) { vs9_print("match", ++match_n, vs9_m, w, now - m0, rounds); memset(vs9_m, 0, sizeof vs9_m); rounds = 0; } }
    st_was = vs_state;
}

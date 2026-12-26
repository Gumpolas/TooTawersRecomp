/* (G8) Survival / Conquest balance, 2.0.4 (twotowers_manual.c includes this after versus_conquest.inc)
 *
 * G8C  combos earned, not owned from minute 1. In Survival and Conquest the move pickers (0x99A90, 0x9A1F0-0x9C37E) asked
 *      0x9CAB0 "is upgrade N bought?" and got 1 for every move (Conquest, Versus' fixed loadouts) or the save's answer
 *      (Survival: a finished save = every combo at wave 1). Now each player starts with 1-2 combos and learns the next one
 *      per Survival wave cleared, per shop COMBO bought, or every 4 kills in Conquest. The order is the upgrade id (the
 *      campaign shop's cheap ones first: 11, 12, 13, 15; then the hero's six named combos 27-32; then 36, 37), ids seen asked
 *      by the pickers but not in the list after them. Health and bow upgrades are not touched. Versus 1v1 is not touched.
 *      Log [G8C]. OFF by default (experimental): TT_VS_G8C=1 turns it on, TT_VS_OLDG8C=1 forces it off.
 *      G8C2: only the combo recognizer 0x9A1F0 is gated now (ids 11/12, 27-32, 36; the variant pickers keep "bought").
 *      It crashed in bots (Westfold, 34 s to 4 min): an enemy attack box's target (sub_000BAD10, [box+0x28]) was garbage
 *      and sub_0005ADB0 read it. Not G8C's own doing: G8P (moves untouched) crashed the same way -- slower kills, more
 *      orcs swinging at once, a latent bad box. G8G (twotowers_manual.c, sub_000BAD10) ends such boxes now.
 * G8P  combo power earned instead (default): every combo from minute 1, but a player's hit within 1.2 s of one of his
 *      combo inputs (INP_COMBO1-4: 24, 39, 54, 56) does 50 % of its damage at the start, +6.25 % a step, 100 % at step 8.
 *      Steps as G8C's: Survival 1 + a wave cleared (easy 2), Conquest 2 + one per 4 kills (easy 3, hard 5 kills), the
 *      shop's COMBO one more. The moves and their animations are not touched. Log [G8P], switch TT_VS_OLDG8P=1.
 *      G8P2: players 3 and 4 of a Conquest co-op get their steps too (g8_frame stopped at 2: player 3 stayed at 50 %).
 *      Switch TT_VS_OLDG8P2=1.
 * G8R  the hit orc answers. An enemy a player hurt (and still standing) turns on him 0.3 s later: walks in, or swings at once
 *      when within 4.5 u, without waiting for its turn (native turn-taking let a hero cut through a circle of 10 one by one).
 *      Up to 1 neighbour within 8 u of the hero joins (2 on the hard difficulty, none on easy). Each enemy at most once
 *      per 1.8 s. Log [G8R], switch TT_VS_OLDG8R=1.
 * G8D  the menu difficulty now also sets how many orcs swing together in Survival (F4F): hard +2 and 30 % less wait,
 *      easy -1 and 30 % more. Switch TT_VS_OLDG8D=1. (versus_survival.inc, sv_hunt)
 * G8G  (twotowers_manual.c, sub_000BAD10) an enemy attack box whose attacker (+8) or target (+0x28) is not a game address
 *      is ended (flag 0x40, as C35G does) instead of read: the crash at 0xBAEC3. Log [G8G], switch TT_VS_OLDG8G=1.
 * A9CB G8R's queue/cooldown no longer share state across queue entries or survive a level/round change: the cooldown
 *      cache is an exact address match now (no (e>>4)&63 hash two actors 0x400 apart could evict each other's), each
 *      response gets its own neighbour budget (none if the leader didn't act, none repeated this frame), and an
 *      enemy's 1.8 s cooldown is marked only once it actually swings or walks in. G8P/G8C get a correlation log
 *      ([A9CB], rate-limited, J1-J4 counted apart) instead of changed attribution, since the hit's player (+0x4BC)
 *      is not proven wrong by reading the code alone. Switch TT_VS_OLDA9CB=1 keeps g8s's behaviour exactly. */

extern int tt_vs_conquest(void);
#define G8C_IDS 40
static unsigned char g8c_have[4][G8C_IDS], g8c_seen[G8C_IDS], g8c_told[4][G8C_IDS];
static int g8c_n[4], g8c_kills[4], g8c_bought[4], g8c_quiet[4];
static unsigned g8c_level = ~0u; static uint32_t g8c_vst; static int g8c_vs_state = -1;
/* (G8C2) only the combo recognizer sub_0009A1F0 is gated (11 and 12 open the same INP_COMBO3: learned together);
   the move pickers that choose a move's variant keep "bought" -- a partial set of variants crashed in sub_0005ADB0 */
static const unsigned char g8c_order[] = { 11, 27, 28, 29, 30, 31, 32, 36 };

/* ---------------- A9CB (shared) ---------------- */
/* TT_VS_OLDA9CB=1: keep g8s's G8R (shared budget, hashed cooldown cache, cooldown marked before acting, queue never
   cleared on its own) exactly, for before/after comparison. Default (0): the fixes below. */
static int a9cb_old(void)
{
    static int v = -1;
    if (v < 0) { v = getenv("TT_VS_OLDA9CB") != NULL;
        tt_dbg("[A9CB] G8R events isolated per actor/match, per-response budget, cooldown marked after acting: %s\n",
            v ? "off (TT_VS_OLDA9CB=1): g8s's shared budget/hashed cache/early mark kept" : "on"); }
    return v;
}
static int g8p_last_in[4]; static int32_t g8p_last_dmg[4];   /* (A9CB) last combo input and last hit seen per player, for the [A9CB] log only */
static unsigned a9cb_rate[4];
/* one [A9CB] log line, rate-limited and counted apart per player (J1-J4); -1 in a field means "not applicable here" */
static void a9cb_log(const char *tag, uint32_t leader, uint32_t target, int busy, int joined, int mode_cq, int player, int in, int pct, int32_t dmg)
{
    unsigned *c = &a9cb_rate[player >= 1 && player <= 4 ? player - 1 : 0];
    if ((*c)++ & 31u) return;
    tt_dbg("[A9CB] %s leader %08X target %08X occupied %d joined %d mode %s player %d input %d pct %d dmg %d (n %u)\n",
        tag, leader, target, busy, joined, mode_cq ? "CQ" : "SV", player, in, pct, (int)dmg, *c);
}

static int g8_mode(void) { return tt_vs_on() && (tt_vs_survival() || tt_vs_conquest()); }
static int g8c_on(void)
{
    static int v = -1;
    if (v < 0) { v = getenv("TT_VS_G8C") && !getenv("TT_VS_OLDG8C") && !getenv("TT_VS_OWNUPGRADES") && !getenv("TT_COOP_TESTALLMOVES");
        tt_dbg("[G8C] Survival/Conquest combos earned: %s\n", v ? "on (TT_VS_G8C=1, experimental)" : "off (G8C2: crashes; TT_VS_G8C=1 to try)"); }
    return v && g8_mode();
}
static int g8p_on(void)
{
    static int v = -1;
    if (v < 0) { v = !getenv("TT_VS_OLDG8P") && !getenv("TT_VS_OWNUPGRADES") && !getenv("TT_COOP_TESTALLMOVES");
        tt_dbg("[G8P] Survival/Conquest combo power earned: %s\n", v ? "on" : "off (TT_VS_OLDG8P=1)"); }
    return v && !g8c_on() && g8_mode();
}
static int g8_prog(void) { return g8c_on() || g8p_on(); }   /* (G8C or G8P: the steps are counted) */
static int g8p_lv[4], g8p_hits[2], g8p_all;
static uint32_t g8p_t[4];
static int g8p_pct(int p);   /* (A9CB) forward declaration: g8r_frame's [A9CB] log below reads a player's current step before G8P's own section */
static void g8r_reset(const char *why);   /* (A9CB, review) forward declaration: g8c_newgame calls it before the G8R section */
static int g8r_on(void)
{
    static int v = -1;
    if (v < 0) { v = getenv("TT_VS_OLDG8R") == NULL; tt_dbg("[G8R] Survival/Conquest hit enemies answer: %s\n", v ? "on" : "off (TT_VS_OLDG8R=1)"); }
    return v && g8_mode();
}
static int g8_diff(void)   /* (Conquest: its menu difficulty -- cq41_diff sits in the B44 archive, #if 0) */
{
    extern int tt_vs_mode_diff42(int mode); const char *s; int d;
    if (tt_vs_survival()) return sv41_diff();
    s = getenv("TT_VS_CQDIFF"); d = s ? atoi(s) : tt_vs_mode_diff42(3);
    return d >= 0 && d <= 2 ? d : 1;
}
static int g8c_total(void)
{
    int n = (int)sizeof g8c_order;
    return n;
}
static int g8c_next(int p)
{
    int i;
    for (i = 0; i < (int)sizeof g8c_order; i++) if (!g8c_have[p][g8c_order[i]]) return g8c_order[i];
    return -1;
}
static void g8c_reset(const char *why)
{
    memset(g8c_have, 0, sizeof g8c_have); memset(g8c_told, 0, sizeof g8c_told);
    memset(g8c_n, 0, sizeof g8c_n); memset(g8p_lv, 0, sizeof g8p_lv); memset(g8p_t, 0, sizeof g8p_t); memset(g8c_kills, 0, sizeof g8c_kills); memset(g8c_bought, 0, sizeof g8c_bought);
    g8c_quiet[0] = g8c_quiet[1] = g8c_quiet[2] = g8c_quiet[3] = 1;   /* (the start's own: no message) */
    tt_dbg("[G8C] reset (%s) level %u\n", why, coop_level_n);
}
/* how many combos player p has earned so far */
static int g8c_goal(int p)
{
    int d = g8_diff(), g;
    if (tt_vs_survival()) g = (d == 0 ? 2 : 1) + (sv_wave > 1 ? sv_wave - 1 : 0);
    else g = (d == 0 ? 3 : 2) + g8c_kills[p] / (d == 2 ? 5 : 4);
    { static int st = -1; if (st < 0) { const char *s = getenv("TT_G8C_START"); st = s ? atoi(s) : 0; } g += st; }   /* (test) start with more */
    return g + g8c_bought[p];
}
static void g8c_catchup(int p, uint32_t now)
{
    int goal = g8c_goal(p), id, said = 0;
    while (g8c_n[p] < goal && (id = g8c_next(p)) >= 0) {
        g8c_have[p][id] = 1; g8c_n[p]++; if (id == 11) g8c_have[p][12] = 1;
        tt_dbg("[G8C] t %u player %d learns upgrade %d: %d/%d (goal %d, wave %d, kills %d, bought %d)\n",
            now, p + 1, id, g8c_n[p], g8c_total(), goal, sv_wave, g8c_kills[p], g8c_bought[p]);
        if (!g8c_quiet[p] && !said) {
            char t[48];
            if (p) snprintf(t, sizeof t, tt_mode_text("P%d: NEW COMBO! %d/%d", "J%d: COMBO NUEVO! %d/%d"), p + 1, g8c_n[p], g8c_total());
            else snprintf(t, sizeof t, tt_mode_text("NEW COMBO! %d/%d", "COMBO NUEVO! %d/%d"), g8c_n[p], g8c_total());
            vs_notice_post(t, 2200u, 1, 0xFF30D0FFu, 1); said = 1;
        }
    }
    g8c_quiet[p] = 0;
}
/* sub_0009CAB0: the answer for a move picker's ask, or -1 (leave it) */
static int g8c_answer(uint32_t blk, uint32_t id, uint32_t ret)
{
    int p;
    if (id >= G8C_IDS || blk < 0x4AC5B0u + 0x50u || blk >= 0x4AC5B0u + 5u * 0x50u || (blk - 0x4AC5B0u) % 0x50u) return -1;
    if (!(ret >= 0x9A1F0u && ret < 0x9A594u)) {   /* (G8C2) not the combo recognizer: leave "bought" */
        static int all = -1; if (all < 0) all = getenv("TT_G8C_ALLPICKERS") != NULL;   /* (test) the G8C way: every picker gated (crashes) */
        if (!all || !((ret >= 0x99A90u && ret < 0x99AABu) || (ret >= 0x9AA90u && ret < 0x9B170u)
            || (ret >= 0x9B4D0u && ret < 0x9BE96u) || (ret >= 0x9BFD0u && ret < 0x9C37Eu))) return -1;
    }
    if (!g8c_on()) return -1;
    p = coop_depth ? coop_slot_cur + 1 : 0; if (p < 0 || p > 3) p = 0;
    if (!g8c_seen[id]) { g8c_seen[id] = 1; tt_dbg("[G8C] move upgrade %u seen (from %06X)\n", id, ret); }
    if (!g8c_have[p][id] && !g8c_told[p][id]) { g8c_told[p][id] = 1; tt_dbg("[G8C] t %u player %d: upgrade %u locked (from %06X), has %d\n", coop_now(), p + 1, id, ret, g8c_n[p]); }
    { static int fz = -2; if (fz == -2) { const char *s = getenv("TT_G8C_FORCE"); fz = s ? atoi(s) : -1; }   /* (test) every picker answer fixed */
      if (fz >= 0) return fz; }
    if (!a9cb_old()) a9cb_log("G8C", blk, ret, -1, -1, tt_vs_conquest(), p + 1, (int)id, -1, -1);   /* (A9CB) correlation only: who asked, which upgrade; the recognizer-only gate above is untouched */
    return g8c_have[p][id];
}
/* the Survival shop's COMBO: one more combo (1: done, 0: none left) */
static void g8p_catchup(int p, uint32_t now);
static int g8c_shop(void) { return g8_prog(); }
static int g8c_buy(int p)
{
    if (g8c_on() ? g8c_next(p) < 0 : g8c_goal(p) >= 8) return 0;
    g8c_bought[p]++; if (g8c_on()) g8c_catchup(p, coop_now()); else g8p_catchup(p, coop_now());
    return 1;
}
/* (from sv10s_reset) a new Survival game */
static void g8c_newgame(void) { if (g8_mode()) { g8c_reset("new game"); if (!a9cb_old() && g8r_on()) g8r_reset("new game"); } }   /* (A9CB) isolate G8R by match too */

/* ---------------- G8R ---------------- */
#define G8R_Q 16
#define G8R_CD 64
static struct { uint32_t e, h, due; } g8r_q[G8R_Q];
static struct { uint32_t e, t; } g8r_cd[G8R_CD];
static unsigned g8r_n, g8r_nn;
/* (A9CB) G8R's own level/round tracking: independent of g8c_level/g8c_vst, so the queue and cooldown cache
   are cleared on a level or round change even with both G8C and G8P off (g8c_reset was never called then) */
static uint32_t g8r_level = ~0u, g8r_vst; static int g8r_vs_state = -1;
static void g8r_reset(const char *why)
{
    memset(g8r_q, 0, sizeof g8r_q); memset(g8r_cd, 0, sizeof g8r_cd); g8r_n = g8r_nn = 0;
    tt_dbg("[A9CB] G8R queue and cooldown cache cleared (%s)\n", why);
}
/* (A9CB) e's cooldown: an exact address match (replaces (e>>4)&63, where two actors 0x400 apart could evict
   each other's entry and lose the cooldown early). mark=1 only when the caller is about to actually emit the
   swing/walk-in (see g8r_react below), not merely to check. */
static int g8r_cool(uint32_t e, uint32_t now, int mark)
{
    if (a9cb_old()) {   /* (g8s, kept for TT_VS_OLDA9CB=1) */
        unsigned k = (e >> 4) & 63u;
        if (g8r_cd[k].e == e && now - g8r_cd[k].t < 1800u) return 1;
        if (mark) { g8r_cd[k].e = e; g8r_cd[k].t = now; }
        return 0;
    }
    { unsigned i, oldest = 0; uint32_t oldest_t = ~0u;
      for (i = 0; i < G8R_CD; i++) {
          if (g8r_cd[i].e == e) { int cooling = now - g8r_cd[i].t < 1800u; if (mark && !cooling) g8r_cd[i].t = now; return cooling; }
          if (g8r_cd[i].t < oldest_t) { oldest = i; oldest_t = g8r_cd[i].t; }
      }
      if (mark) { g8r_cd[oldest].e = e; g8r_cd[oldest].t = now; }   /* not found: evict the oldest slot */
      return 0;
    }
}
static int g8_foe(uint32_t e)
{
    if (tt_vs_survival()) return sv26_on() ? sv26_foe26(e) && sv_standing(e) : sv_standing(e);
    return cq_soldier(e, cq_player_villain() ? 1 : 0);
}
static int g8r_react(uint32_t e, uint32_t h, uint32_t now, float d)
{
    uint32_t c = MEM32(e + 0x494u); int old = a9cb_old();
    if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & (0x60000u | 0x8000u))) return 0;
    if (old) { if (g8r_cool(e, now, 1)) return 0; }   /* (g8s: marked here, even when the swing below turns out "already swinging") */
    else if (g8r_cool(e, now, 0)) return 0;   /* (A9CB) check only; mark once the action below is actually issued */
    if (MEM32(c + 0x98u) != h) { uint32_t hh = h; tt_gcall(0x00053F20u, c, 1, &hh); }
    if (d <= 4.5f) {
        if (MEM32(c + 0x108u) != 0u) return 0;   /* (already swinging) */
        { uint32_t in = 0x14u; MEM32(c + 0xA0u) = h; tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
        if (!old) g8r_cool(e, now, 1);   /* (A9CB) cooldown marked now that the swing was actually issued */
        return 2;
    }
    if (!old) g8r_cool(e, now, 1);   /* (A9CB) cooldown marked now that the walk-in was actually issued */
    ia1_chase(c, e, h, 0, 1u);
    return 1;
}
/* sub_00084220, after the hit: kills for G8C, the hurt enemy for G8R */
static void g8_hit(uint32_t self, int32_t hb)
{
    uint32_t a; int p, hp; unsigned i;
    if (vs_state != 0 || self < 0x10000u || !g8_mode() || !coop_va_ok(self, 0x500u)) return;
    a = MEM32(self + 0x4BCu);
    if (a == self || !coop_va_ok(a, 0x500u) || tt_coop_player_of(self)) return;
    p = tt_coop_player_of(a) - 1; if (p < 0 || p > 3) return;
    hp = (int32_t)MEM32(self + 0x2FCu);
    if (hb > 0 && hp <= 0) { if (g8_prog() && MEM32(self + 0x114u) != MEM32(a + 0x114u)) g8c_kills[p]++; return; }
    if (hp <= 0 || hb <= hp || !g8r_on() || !g8_foe(self)) return;
    for (i = 0; i < G8R_Q; i++) if (g8r_q[i].e == self) return;
    for (i = 0; i < G8R_Q && g8r_q[i].e; i++) ;
    if (i == G8R_Q) return;
    g8r_q[i].e = self; g8r_q[i].h = a; g8r_q[i].due = coop_now() + 300u;
}
static void g8r_frame(uint32_t now)
{
    unsigned i; int k, old = a9cb_old();
    int extra = g8_diff() == 2 ? 2 : g8_diff() == 0 ? 0 : 1;   /* (g8s: one counter shared by every entry below, when old) */
    uint32_t used[G8R_Q * 3]; unsigned used_n = 0;   /* (A9CB) actors that already answered this frame: no duplicates across events */
    for (i = 0; i < G8R_Q; i++) {
        uint32_t e = g8r_q[i].e, h = g8r_q[i].h; float dx, dy, d; int r, joined = 0, budget, busy = -1;
        if (!e || (int32_t)(now - g8r_q[i].due) < 0) continue;
        g8r_q[i].e = 0;
        if (!coop_va_ok(e, 0x500u) || !coop_va_ok(h, 0x500u) || (int32_t)MEM32(h + 0x2FCu) <= 0 || !g8_foe(e)) continue;
        if (!old) { unsigned m; int dup = 0; for (m = 0; m < used_n; m++) if (used[m] == e) { dup = 1; break; } if (dup) continue; }
        dx = MEMF(e + 0xF0u) - MEMF(h + 0xF0u); dy = MEMF(e + 0xF4u) - MEMF(h + 0xF4u); d = sqrtf(dx * dx + dy * dy);
        if (d > 12.0f || fabsf(MEMF(e + 0xF8u) - MEMF(h + 0xF8u)) > 3.0f) continue;   /* (an arrow from afar: the hunt's own business) */
        r = g8r_react(e, h, now, d);
        if (!old && r && used_n < G8R_Q * 3) used[used_n++] = e;
        budget = old ? extra : (g8_diff() == 2 ? 2 : g8_diff() == 0 ? 0 : 1);   /* (A9CB) a fresh per-event budget, max 2 on hard */
        if (tt_vs_survival()) { busy = sv_f4c_busy(h); if (busy >= 6) { if (old) extra = 0; else budget = 0; } }   /* (A9CB) only this event loses its budget, not the whole frame */
        if (!old && !r) budget = 0;   /* (A9CB) the leader didn't act: no neighbour joins this response */
        if (tt_vs_survival()) {
            for (k = 0; k < sv_nf && joined < budget; k++) { uint32_t o = sv_f[k].e;
                if (o == e || !coop_va_ok(o, 0x500u) || !g8_foe(o)) continue;
                if (!old) { unsigned m; int dup = 0; for (m = 0; m < used_n; m++) if (used[m] == o) { dup = 1; break; } if (dup) continue; }
                dx = MEMF(o + 0xF0u) - MEMF(h + 0xF0u); dy = MEMF(o + 0xF4u) - MEMF(h + 0xF4u);
                if (dx * dx + dy * dy > 64.0f || fabsf(MEMF(o + 0xF8u) - MEMF(h + 0xF8u)) > 3.0f) continue;
                if (g8r_react(o, h, now, sqrtf(dx * dx + dy * dy))) { joined++; if (!old && used_n < G8R_Q * 3) used[used_n++] = o; } }
        } else {
            for (k = 0; k < coop_nchars && joined < budget; k++) { uint32_t o = coop_chars[k];
                if (o == e || !coop_va_ok(o, 0x500u) || !g8_foe(o)) continue;
                if (!old) { unsigned m; int dup = 0; for (m = 0; m < used_n; m++) if (used[m] == o) { dup = 1; break; } if (dup) continue; }
                dx = MEMF(o + 0xF0u) - MEMF(h + 0xF0u); dy = MEMF(o + 0xF4u) - MEMF(h + 0xF4u);
                if (dx * dx + dy * dy > 64.0f || fabsf(MEMF(o + 0xF8u) - MEMF(h + 0xF8u)) > 3.0f) continue;
                if (g8r_react(o, h, now, sqrtf(dx * dx + dy * dy))) { joined++; if (!old && used_n < G8R_Q * 3) used[used_n++] = o; } }
        }
        g8r_n += r != 0; g8r_nn += (unsigned)joined;
        if (r && !(g8r_n & 15u)) tt_dbg("[G8R] t %u e %08X answers %08X at %.1f u: %s, %d joined (n %u, joined %u)\n",
            now, e, h, d, r == 2 ? "swing" : "walk in", joined, g8r_n, g8r_nn);
        if (!old) {   /* (A9CB) one correlation line per response: G8R's event plus the target player's G8P state */
            int pl = tt_coop_player_of(h); if (pl < 1 || pl > 4) pl = 1;
            a9cb_log("G8R", e, h, busy, joined, tt_vs_conquest(), pl, g8p_last_in[pl - 1], g8p_on() ? g8p_pct(pl - 1) : -1, g8p_last_dmg[pl - 1]);
        }
    }
}

/* (sv_frame, cq_frame) */
/* ---------------- G8P ---------------- */
static int g8p_pct(int p) { int lv = g8p_lv[p] < 8 ? g8p_lv[p] : 8; return 50 + lv * 50 / 8; }
static void g8p_catchup(int p, uint32_t now)
{
    int goal = g8c_goal(p);
    if (goal > 8) goal = 8;
    if (goal <= g8p_lv[p]) { g8c_quiet[p] = 0; return; }
    int svpace_was = g8p_lv[p];   /* (SVPACE) in Survival: said at 75 % and at 100 % only */
    g8p_lv[p] = goal;
    tt_dbg("[G8P] t %u player %d combo power step %d: %d %% (wave %d, kills %d, bought %d; combo hits so far %d of %d)\n",
        now, p + 1, goal, g8p_pct(p), sv_wave, g8c_kills[p], g8c_bought[p], g8p_hits[0], g8p_all);
    if (!g8c_quiet[p] && !(tt_vs_survival() && !getenv("TT_VS_OLDSVPACE") && !(svpace_was < 4 && goal >= 4) && goal < 8)) {
        char t[48];
        if (p) snprintf(t, sizeof t, tt_mode_text("P%d: COMBOS AT %d%%", "J%d: COMBOS AL %d%%"), p + 1, g8p_pct(p));
        else snprintf(t, sizeof t, tt_mode_text("COMBOS STRONGER: %d%%", "COMBOS MAS FUERTES: %d%%"), g8p_pct(p));
        vs_notice_post(t, 2200u, 1, 0xFF30D0FFu, 1);
    }
    g8c_quiet[p] = 0;
}
/* (sub_00053090) a player's machine gets INP_COMBO1-4 */
static void g8p_note(uint32_t a, uint32_t in)
{
    int pl;
    if ((in != 24u && in != 39u && in != 54u && in != 56u) || a < 0x10000u || !g8p_on()) return;
    pl = tt_coop_player_of(a); if (pl < 1 || pl > 4) return;
    g8p_t[pl - 1] = coop_now() | 1u;
    g8p_last_in[pl - 1] = (int)in;   /* (A9CB) for the [A9CB] correlation log */
    if (!a9cb_old()) a9cb_log("G8P_IN", a, 0, -1, -1, tt_vs_conquest(), pl, (int)in, g8p_pct(pl - 1), -1);
}
/* (sub_00084220, before the hurt) a player's combo hit on an enemy: its damage at the earned power */
static int32_t g8p_dmg(uint32_t self, int32_t d)
{
    uint32_t a; int p, pct; int32_t d2;
    if (d <= 0 || vs_state != 0 || self < 0x10000u || !g8p_on() || !coop_va_ok(self, 0x500u) || tt_coop_player_of(self)) return d;
    a = MEM32(self + 0x4BCu);
    if (a == self || !coop_va_ok(a, 0x500u)) return d;
    p = tt_coop_player_of(a) - 1; if (p < 0 || p > 3) return d;
    g8p_all++;
    if (!g8p_t[p] || coop_now() - g8p_t[p] > 1200u) {
        if (!a9cb_old()) a9cb_log("G8P_ORD", self, a, -1, -1, tt_vs_conquest(), p + 1, g8p_last_in[p], -1, (int)d);   /* (A9CB) an ordinary hit outside the window: registered, not scaled */
        return d;
    }
    pct = g8p_pct(p); g8p_hits[0]++;
    if (pct >= 100) { g8p_last_dmg[p] = d; if (!a9cb_old()) a9cb_log("G8P_FULL", self, a, -1, -1, tt_vs_conquest(), p + 1, g8p_last_in[p], pct, (int)d); return d; }
    d2 = d * pct / 100; if (d2 < 1) d2 = 1;
    g8p_last_dmg[p] = d2;
    if ((g8p_hits[1]++ & 31) == 0) tt_dbg("[G8P] t %u player %d combo hit %d -> %d (%d %%; %d of %d hits were combo hits)\n", coop_now(), p + 1, d, d2, pct, g8p_hits[0], g8p_all);
    /* (A9CB) this hit fell inside the 1.2 s window and was scaled like a combo hit; the code here cannot tell
       whether it was really the combo's own hit or an ordinary swing that happened to share the window with a
       combo input -- registered for study (G8P_WIN), the scaling itself (G8P's own design) is left unchanged
       because no code path proves the player attribution (self+0x4BC) is wrong. */
    if (!a9cb_old()) a9cb_log("G8P_WIN", self, a, -1, -1, tt_vs_conquest(), p + 1, g8p_last_in[p], pct, (int)d2);
    return d2;
}
static void g8_frame(uint32_t now)
{
    int p; int old = a9cb_old();
    if (!g8_mode()) return;
    if (g8c_level != coop_level_n) { g8c_level = coop_level_n; if (g8_prog()) g8c_reset("level"); }
    if (tt_vs_conquest() && vs_state == 3 && (g8c_vs_state != 3 || g8c_vst != vs_t) && g8_prog()) { g8c_vst = vs_t; g8c_reset("round"); }
    g8c_vs_state = vs_state;
    if (!old && g8r_on()) {   /* (A9CB) G8R's queue/cooldown cache cleared on level or round change too, even with G8C and G8P both off */
        if (g8r_level != coop_level_n) { g8r_level = coop_level_n; g8r_reset("level"); }
        if (tt_vs_conquest() && vs_state == 3 && (g8r_vs_state != 3 || g8r_vst != vs_t)) { g8r_vst = vs_t; g8r_reset("round"); }
        g8r_vs_state = vs_state;
    }
    if (vs_state != 0) return;
    if (g8_prog()) for (p = 0; p < 4; p++) {
        /* (G8P2) players 2-4: slot p-1's actor (Conquest co-op has up to 4; it stopped at 2, so player 3 stayed at 50 %) */
        if (p && !coop_va_ok(getenv("TT_VS_OLDG8P2") ? (p == 1 ? coop_p2 : 0u) : coop_slot_actor(p - 1), 0x500u)) { g8c_quiet[p] = 1; continue; }
        if (g8c_on()) g8c_catchup(p, now); else g8p_catchup(p, now);
    }
    if (g8r_on()) g8r_frame(now);
}

/* (CQDUEL + CQHITFIX + CQPERSON, jefes25, 2026-12-21) soldier against soldier.
 * The Conquest video of 02:21 and its log: half the soldier-seconds stood still, 32-41 % of them with a foe within 6 u, and
 * in 7.5 minutes Rohan's soldiers landed 5 blows on Isengard's (Isengard's 85 on Rohan). Only player 1's foes are made to
 * swing every frame (CQTHREAT); between soldiers there was A10CM's push, once a second, after 1.5 s, from where they stood:
 * half its pushes went off at 4-6 u (a blow reaches 3.6 u), into the air. Nobody walked them into reach.
 * Now, every frame, for each melee soldier (no archer, boss or player-1 party):
 *   - his rival (every 0.3 s): the one he aims at if he is a foe soldier within 9 u in clear sight, else the nearest such
 *     foe with the fewest attackers; player 1 is left to CQTHREAT;
 *   - attack tokens: at most 2 at one rival (3 on hard); the rest wait their turn where they stand (the native ring);
 *   - with a token, 3.3-8 u off: he steps in at 3 u/s on the floor (no wall, no drop), at most 3 u a go, to 2.8 u;
 *   - within 3.6 u: past his patience he turns to the rival and swings (the graph's attack edge and the forced blow, as
 *     CQTHREAT's); patience 1.5/1.1/0.8 s by difficulty, times 0.6-1.4 by his own temper (CQPERSON: each soldier his
 *     own, from his address and name), at least 0.45 s between his swings.
 * CQHITFIX: a forced swing that did not reach the rival's damage within 0.9 s while the two still stand within 4 u (the
 * game drops most blows of the Rohan copies of Uruk-hai) lands as a blow of the side's mean native damage (40-300) through
 * the native damage call (sub_84220), so the class, shield and log rules all see it.
 * [CQDUEL] in the log every 10 s. TT_VS_OLDCQDUEL=1: as before (A10CM's push between soldiers again).
 * TT_VS_OLDCQHITFIX=1: no fallback blow. TT_VS_OLDCQPERSON=1: one patience for all. */
static struct { uint32_t e, rival, scan, act, push, pushr, hit, near_t; float moved; int eng, side; int ang; unsigned nsw; uint32_t chg, chn, chw;  uint32_t still, nears, nearr; } cqd25[COOP_MAXCHARS];
static unsigned cqd25_sw[2], cqd25_land[2], cqd25_fix[2], cqd25_steps[2], cqd25_blk, cqd25_dn[2];
static double cqd25_dsum[2];
/* (CQDUELWHY, J36 2026-12-21) why a soldier with a rival does not swing, frames by side, in the 10 s line:
 * cq_i11 (P1 Isengard) Isengard swung 37 times in 25 min (landed 0) after 308 steps in; cq_r4 (P1 Rohan) 425 (landed 92).
 * Only counts, no change of behaviour. TT_VS_OLDCQDUELWHY=1: no line */
static unsigned cqdw[2][8];
/* (CQALLYHIT, J36 2026-12-21) player 1 of Isengard: his Uruk-hai were no army. cq_i11 (Amon Hen, 25 min):
 * Isengard -> Rohan 5 native blows, Rohan -> Isengard 262 (59 orcs dead, Rohan 13/13 alive all match); the duel's 52 forced
 * swings landed 0 and CQHITFIX saved 9: the rivals are player 1's foes walking at him (CQTHREAT's step in, the native chase),
 * gone past 4 u when CQHITFIX looks at 0.9 s although they stood in reach at the blow's contact. Now the nearest the two came
 * 250-600 ms after the swing (the blow's contact) counts too: within 3.6 u there and no native hit, the blow lands as
 * CQHITFIX's. Both sides (P1 of Rohan: Rohan's swings at the orcs walking at him, 8 landed of 314 in cq_r4).
 * TT_VS_OLDCQALLYHIT=1: CQHITFIX's 4 u at 0.9 s only */
static float cqah_min[COOP_MAXCHARS];
static unsigned cqah_n[2];
static int cqah_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQALLYHIT"); tt_dbg("[CQALLYHIT] contact window 250-600 ms: %s\n", v ? "on" : "off (TT_VS_OLDCQALLYHIT=1)"); } return v; }
static uint32_t cqd25_log_t, cqd25_prev;
static int cqd25_on(void)
{
    static int v = -1;
    if (v < 0) { v = !getenv("TT_VS_OLDCQDUEL"); tt_dbg("[CQDUEL] soldier duels: %s\n", v ? "on (tokens, step in, forced blow in reach)" : "TT_VS_OLDCQDUEL=1, off"); }
    return v && cq43_solo();
}
static int cqd25_fixon(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQHITFIX"); return v; }
static uint32_t cqd25_hash(uint32_t x) { x ^= x >> 16; x *= 0x7FEB352Du; x ^= x >> 15; x *= 0x846CA68Bu; x ^= x >> 16; return x; }
static void cqd25_hit(uint32_t v, uint32_t a, int d)   /* from cq19_hit: a soldier's blow reached v's damage */
{
    int i, s;
    if (!cqd25_on()) return;
    s = cq_soldier(a, 0) ? 0 : 1;
    if (d > 0 && d < 5000) { cqd25_dsum[s] += d; ++cqd25_dn[s]; if (cqd25_dn[s] > 400u) { cqd25_dsum[s] *= 0.5; cqd25_dn[s] /= 2u; } }
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i)
        if (cqd25[i].e == a) { if (cqd25[i].pushr == v) cqd25[i].hit = coop_now() | 1u; break; }
}
static int cqd25_dmg(int side)
{
    int d = cqd25_dn[side] >= 3u ? (int)(cqd25_dsum[side] / cqd25_dn[side]) : cqd25_dn[!side] >= 3u ? (int)(cqd25_dsum[!side] / cqd25_dn[!side]) : 110;
    return d < 40 ? 40 : d > 300 ? 300 : d;
}
/* (CQDUEL2, J38 2026-12-21) cq_r4 (Amon Hen, P1 Rohan): most of the duel's time was "far": a man stepped in 3 u at
 * most, or was blocked once, and then stood 3.3-8 u from his rival for good (never again at that rival). Every blow took its kind
 * from one count for all, so a man alone gave the same blow for minutes; and a Rohan blow CQHITFIX saved took 47, an Isengard one
 * 102 (172 hits / 18255 against 103 / 5151). Now he steps in again, 2.2 s after he first stood off,, 50 degrees to one side and then the
 * other when the straight way was blocked; each man has his own run of blows, begun by his temper; and a saved blow takes the
 * mean of both sides. TT_VS_OLDCQDUEL2=1: as before. Log [CQDUEL2] every 10 s */
static unsigned cqd2_again[2], cqd2_side[2];
static int cqd2_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQDUEL2"); tt_dbg("[CQDUEL2] %s\n", v ? "on: steps in again, round a block, his own run of blows, saved blows even" : "off (TT_VS_OLDCQDUEL2)"); } return v; }
static int cqd2_dmg(int side)   /* a saved blow */
{
    return cqd2_on() ? (cqd25_dmg(0) + cqd25_dmg(1)) / 2 : cqd25_dmg(side);
}
/* (CQCHARGE, J38 2026-12-21) P1 of Isengard, cq_i11: 13 blows of his Uruk-hai on Rohan against 321. 40 s of the
 * running game: Rohan's 11 men began 465 swings, the Uruk-hai 22; with their rival held at 4-6 u they stood in state 10 of their
 * graph (28 states) 60-95 % of the time, mode 2. Only the attack edge 0x14 takes them from 8/9/10 to the charge (state 4), and
 * its blows (5, 6, 27) want input 6 with it; nobody sent either to a man fighting a man (player 1's foes get them from CQTHREAT).
 * Now one with his token and a rival 3.3-9 u off charges him, every 1.4-2.8 s by his temper, in attack mode with input 6 held
 * while he runs; come within 3.3 u he may give his blow at once; if the charge brings him no nearer in 1 s, CQDUEL's step does.
 * Both sides' Uruk graph; the other graphs swing by themselves. TT_VS_OLDCQCHARGE=1: as before. Log [CQCHARGE] every 10 s */
static unsigned cqch_n[2], cqch_took[2], cqch_in[2];
static int cqch_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQCHARGE"); tt_dbg("[CQCHARGE] %s\n", v ? "on: the Uruk-hai charge their rivals" : "off (TT_VS_OLDCQCHARGE)"); } return v; }
static int cqd25_attackers(uint32_t r)
{
    int i, n = 0;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (cqd25[i].e && cqd25[i].eng && cqd25[i].rival == r) ++n;
    return n;
}
static int cqd25_fit(uint32_t e, uint32_t r, int side)
{
    if (!r || r == coop_first_char || r == coop_p2 || !cq_soldier(r, !side) || cq_party_actor(r)) return 0;
    if (coop_is_lurtz(r) || coop_boss_kind(r) || r == cq13h_e[0] || r == cq13h_e[1]) return 0;   /* (the bosses and AI heroes: the player's fight) */
    if (cq_distance2(e, r) >= 81.0f || fabsf(MEMF(e + 0xF8u) - MEMF(r + 0xF8u)) > 3.0f) return 0;
    return cq14n_clear_melee(e, r);
}
static uint32_t cqd25_pick(uint32_t e, uint32_t c, int side)
{
    uint32_t r = MEM32(c + 0x98u), best = 0; int i; float bs = 1e9f;
    if (cqd25_fit(e, r, side)) return r;
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t q = coop_chars[i]; float sc;
        if (q == e || !cq_soldier(q, !side) || cq_party_actor(q) || coop_is_lurtz(q) || coop_boss_kind(q) || q == cq13h_e[0] || q == cq13h_e[1]) continue;
        sc = cq_distance2(e, q); if (sc >= 81.0f) continue;
        sc += 12.0f * (float)cqd25_attackers(q);   /* (the one with fewer attackers first) */
        if (sc < bs && cqd25_fit(e, q, side)) { bs = sc; best = q; }
    }
    return best;
}
static float cqd25_spd = 3.0f;
static void cqd25_step(uint32_t e, uint32_t r, float d, uint32_t dt, int i, int side)
{
    float h[3], n[3], st = cqd25_spd * (float)dt / 1000.0f, f0, f1, g0, g1, px = MEMF(r + 0xF0u), py = MEMF(r + 0xF4u);
    h[0] = MEMF(e + 0xF0u); h[1] = MEMF(e + 0xF4u); h[2] = MEMF(e + 0xF8u);
    if (st > d - 2.8f) st = d - 2.8f;
    if (st <= 0.0f || d < 0.01f) return;
    {   /* (CQDUEL2) round a block: 50 degrees off the straight way */
        float ux = (px - h[0]) / d, uy = (py - h[1]) / d;
        if (cqd2_on() && cqd25[i].ang) { float s = cqd25[i].ang > 0 ? 0.766f : -0.766f, vx = ux * 0.643f - uy * s; uy = ux * s + uy * 0.643f; ux = vx; }
        n[0] = h[0] + ux * st; n[1] = h[1] + uy * st;
    }
    if (vs_union_walk(n[0], n[1]) != 1 || zona_reject(n[0], n[1], h[2])) { ++cqd25_blk; cqd25[i].moved = 9.0f; return; }   /* (ZONA) */
    f0 = vs_ray(h[0], h[1], h[2] + 1.5f, h[0], h[1], h[2] - 2.5f);
    f1 = vs_ray(n[0], n[1], h[2] + 1.5f, n[0], n[1], h[2] - 2.5f);
    if (!(f0 >= 0.0f && f0 < 1.0f && f1 >= 0.0f && f1 < 1.0f)) { ++cqd25_blk; cqd25[i].moved = 9.0f; return; }
    g0 = h[2] + 1.5f - 4.0f * f0; g1 = h[2] + 1.5f - 4.0f * f1;
    if (fabsf(g1 - g0) > 0.6f || vs_ray(h[0], h[1], h[2] + 1.0f, n[0], n[1], h[2] + 1.0f) < 0.97f) { ++cqd25_blk; cqd25[i].moved = 9.0f; return; }
    n[2] = h[2] + (g1 - g0);
    MEMF(e + 0xF0u) = n[0]; MEMF(e + 0xF4u) = n[1]; MEMF(e + 0xF8u) = n[2];
    MEMF(e + 0x90u) = n[0]; MEMF(e + 0x94u) = n[1];
    if (cqd25[i].moved < 0.75f && cqd25[i].moved + st >= 0.75f) ++cqd25_steps[side];
    cqd25[i].moved += st;
}
static void cqd25_face(uint32_t e, uint32_t r)
{
    float dx = MEMF(r + 0xF0u) - MEMF(e + 0xF0u), dy = MEMF(r + 0xF4u) - MEMF(e + 0xF4u), d = sqrtf(dx * dx + dy * dy);
    if (d < 0.05f) return;
    dx /= d; dy /= d;
    aim_face(e, dx, dy);   /* (AIMYAW) */
}
static int cqd25_owns(uint32_t e)   /* the duel has this soldier: A10CM's push leaves him */
{
    int i;
    if (!cqd25_on()) return 0;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (cqd25[i].e == e) return coop_chars[i] == e && cqd25[i].rival != 0;
    return 0;
}
static uint32_t cqd25_rival(uint32_t e)
{
    int i;
    if (!cqd25_on()) return 0;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (cqd25[i].e == e && coop_chars[i] == e) return cqd25[i].rival;
    return 0;
}
/* (CQRUN, jefes43) soldiers that arrive. The five-act match of jefes43_t17, Rohan's side, 7 minutes: 190 charges asked for, 139 taken by
 * the brain, 36 came within reach. A charge (state 4) got no help in its first second and then 3 u a go, one go every 2.2 s,
 * while the rival walked off; 15 against 15 made one blow every 4 s. Now, from the rival's 9 u to 3 u, what his own run lacks of
 * 5 u/s towards the rival (4 u/s out of the charge) is added every frame, on the same checked floor, with no 3 u limit; a blocked one
 * goes round after 0.7 s (was 2.2); and he strikes from 3 u, not from the edge of his reach (3.3-3.6 u), unless he is blocked.
 * Both sides alike. TT_VS_OLDCQRUN=1: as before. Log [CQRUN] every 10 s */
static struct { uint32_t e, r, lt, t0; float x, y, d0, nat, ast; } cqrn[COOP_MAXCHARS];
static unsigned cqrn_n[2], cqrn_in[2], cqrn_ms[2]; static float cqrn_nat[2], cqrn_ast[2]; static uint32_t cqrn_lt;
static int cqrn_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQRUN"); tt_dbg("[CQRUN] %s\n", v ? "on: a soldier's run reaches his rival" : "off (TT_VS_OLDCQRUN)"); } return v; }
static void cqrn_go(uint32_t e, uint32_t r, float d, uint32_t dt, int i, int side, float want, uint32_t now)
{
    float x = MEMF(e + 0xF0u), y = MEMF(e + 0xF4u), nat = 0.0f, a; side &= 1;
    if (!dt || d < 0.01f) return;
    if (cqrn[i].e != e || cqrn[i].r != r || now - cqrn[i].lt > 400u) {
        memset(&cqrn[i], 0, sizeof cqrn[i]); cqrn[i].e = e; cqrn[i].r = r; cqrn[i].t0 = now; cqrn[i].d0 = d; ++cqrn_n[side];
    } else nat = ((x - cqrn[i].x) * (MEMF(r + 0xF0u) - x) + (y - cqrn[i].y) * (MEMF(r + 0xF4u) - y)) / d;
    a = want - nat * 1000.0f / (float)dt;
    if (a > want) a = want;
    if (nat > 0.0f && nat < 1.0f) { cqrn[i].nat += nat; cqrn_nat[side] += nat; }
    if (a > 0.05f && cqd25[i].moved < 9.0f) {
        float mx = cqd25[i].moved; cqd25[i].moved = 0.0f; cqd25_spd = a; cqd25_step(e, r, d, dt, i, side); cqd25_spd = 3.0f;
        if (cqd25[i].moved < 9.0f) { cqrn[i].ast += cqd25[i].moved; cqrn_ast[side] += cqd25[i].moved; if (mx < 0.75f && mx + cqd25[i].moved >= 0.75f) ++cqd25_steps[side]; cqd25[i].moved = fminf(mx + cqd25[i].moved, 2.9f); }
        else cqd25[i].near_t = now | 1u;
    }
    cqrn[i].lt = now; cqrn[i].x = MEMF(e + 0xF0u); cqrn[i].y = MEMF(e + 0xF4u);
}
static void cqrn_there(uint32_t e, uint32_t r, int i, int side, uint32_t now)   /* he is at his rival */
{
    if (cqrn[i].e != e || cqrn[i].r != r || now - cqrn[i].lt > 400u) { cqrn[i].e = 0; return; }
    ++cqrn_in[side & 1]; cqrn_ms[side & 1] += now - cqrn[i].t0; cqrn[i].e = 0;
}
static void cqd25_frame(uint32_t now)
{
    int i, diff, cap; uint32_t dt, base;
    if (!cqd25_on() || vs_state != 0 || cq29_winner) return;
    dt = now - cqd25_prev; cqd25_prev = now; if (dt > 100u) dt = 100u;
    diff = cqth_diff(); cap = diff == 2 ? 3 : 2;
    base = diff == 0 ? 1500u : diff == 2 ? 800u : 1100u;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {   /* the rivals, every 0.3 s each */
        uint32_t e = coop_chars[i], c, r; int side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (side < 0 || cq_party_actor(e) || ia4_archer(e) || coop_boss_kind(e) || coop_is_lurtz(e)) { if (cqd25[i].e != e) memset(&cqd25[i], 0, sizeof cqd25[i]); else cqd25[i].eng = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) { cqd25[i].eng = 0; continue; }
        if ((MEM32(c + 0x98u) == coop_first_char || (coop_p2 && MEM32(c + 0x98u) == coop_p2)) && cq_distance2(e, MEM32(c + 0x98u)) < 81.0f) {   /* (CQTHREAT's) */
            if (cqd25[i].e == e) { cqd25[i].eng = 0; cqd25[i].rival = 0; } continue;
        }
        if (cqd25[i].e != e) { memset(&cqd25[i], 0, sizeof cqd25[i]); cqd25[i].e = e; cqd25[i].act = now; cqd25[i].scan = now - 1000u; }
        cqd25[i].side = side;
        if (now - cqd25[i].scan >= 300u) {
            cqd25[i].scan = now | 1u;
            r = cqd25_pick(e, c, side);
            if (r != cqd25[i].rival) { cqd25[i].rival = r; cqd25[i].eng = 0; cqd25[i].moved = 0.0f; cqd25[i].near_t = 0; }
        } else if (cqd25[i].rival && !cq_soldier(cqd25[i].rival, !side)) { cqd25[i].rival = 0; cqd25[i].eng = 0; }
    }
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i)   /* the tokens: who has one keeps it, the rest by turn */
        if (cqd25[i].e == coop_chars[i] && cqd25[i].rival && !cqd25[i].eng && cqd25_attackers(cqd25[i].rival) < cap) cqd25[i].eng = 1;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], r = cqd25[i].rival, c, pat; float d2; int side = cqd25[i].side;
        if (cqd25[i].e != e || !e) continue;
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u)) continue;
        if (cqd25[i].push && now - cqd25[i].push >= 250u && now - cqd25[i].push <= 600u && cqah_on()
            && coop_va_ok(cqd25[i].pushr, 0x500u)) {   /* (CQALLYHIT) the nearest at the blow's contact */
            float cd = cq_distance2(e, cqd25[i].pushr); if (cd < cqah_min[i]) cqah_min[i] = cd;
        }
        if (cqd25[i].push && now - cqd25[i].push >= 900u) {   /* (CQHITFIX) the forced blow's outcome */
            uint32_t pr = cqd25[i].pushr;
            int nearnow = cq_distance2(e, pr) <= 16.0f, contact = cqah_on() && cqah_min[i] <= 12.96f;   /* (CQALLYHIT) */
            if (cqd25[i].hit && cqd25[i].hit - cqd25[i].push < 0x80000000u) ++cqd25_land[side];
            else if (cqd25_fixon() && cq_alive(e) && cq_soldier(pr, !side) && (nearnow || contact)) {
                if (!nearnow) ++cqah_n[side];
                int32_t args[2]; args[0] = cqd2_dmg(side); args[1] = 0;
                MEM32(pr + 0x4BCu) = e; tt_gcall(0x00084220u, pr, 2, (uint32_t *)args);
                ++cqd25_fix[side];
                { static unsigned n; if (n++ < 30u || getenv("TT_VS_CQLOG")) tt_dbg("[CQHITFIX] t %u side %d %08X blow on %08X dropped by the game: %d taken, hp now %d\n",
                    now, side, e, pr, args[0], (int32_t)MEM32(pr + 0x2FCu)); }
            }
            cqd25[i].push = 0;
        }
        if (cqd25[i].rival && cq_distance2(e, cqd25[i].rival) < 6.25f) { if (!cqd25[i].nears || cqd25[i].nearr != cqd25[i].rival) { cqd25[i].nears = now | 1u; cqd25[i].nearr = cqd25[i].rival; } }
        else cqd25[i].nears = 0;   /* (jefes43) the wait is counted from when he came near, not from his last blow */
        if (cqd25[i].nears && !cqd25[i].push && now - cqd25[i].act >= 5000u && now - cqd25[i].nears >= 5000u && now - cqd25[i].still >= 5000u) {
            static unsigned fzn; cqd25[i].still = now | 1u;   /* (ORDSTALE) near his rival 5 s and no blow: what holds him */
            if (fzn++ < 60u || getenv("TT_VS_CQLOG")) tt_dbg("[CQFROZEN] t %u side %d %08X rival %08X %.2f u, no blow for %u ms: token %d order %X renewed %u state %u weapon %u mode %u flags %X target %08X\n",
                now, side, e, cqd25[i].rival, sqrtf(cq_distance2(e, cqd25[i].rival)), now - cqd25[i].act < now - cqd25[i].nears ? now - cqd25[i].act : now - cqd25[i].nears, cqd25[i].eng, MEM32(c + 0x108u), MEM8(c + 0x23Du), MEM32(c + 0x58u), MEM8(e + 0x466u), MEM32(c + 0xACu), MEM32(c), MEM32(c + 0x98u));
        }
        if (!r || !cqd25[i].eng) { if (r) ++cqdw[side & 1][0]; continue; }
        if (MEM32(c + 0x58u) != 4u) cqd25[i].chg = 0;
        if (cqch_on() && MEM32(c + 0x58u) == 4u && !MEM32(c + 0x108u) && !MEM8(e + 0x466u) && !(MEM32(c) & 0x68000u) && MEM32(c + 0x98u) == r && w10h_uruk(c)) {   /* (CQCHARGE) on his way */
            uint32_t in6 = 6u;
            if (!cqd25[i].chg) { cqd25[i].chg = now | 1u; if (cqd25[i].chw && now - cqd25[i].chw < 500u) ++cqch_took[side & 1]; }
            MEM32(c + 0xACu) = 3u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in6);
            if (cqrn_on() && cqd25[i].moved < 9.0f && cq_distance2(e, r) > 9.0f && cq_distance2(e, r) < 81.0f && (int32_t)(now - cqd25[i].chg) < 4000) {   /* (CQRUN) */
                cqd25_face(e, r); cqrn_go(e, r, sqrtf(cq_distance2(e, r)), dt, i, side, 5.0f, now); ++cqdw[side & 1][2]; continue; }
            if (cq_distance2(e, r) > 10.89f) { if ((int32_t)(now - cqd25[i].chg) < 1000) { ++cqdw[side & 1][2]; continue; } }
            else if (cqd25[i].chw) { cqd25[i].chw = 0; ++cqch_in[side & 1]; }
        }
        else if (ords_blow(e, c, 1, now)) { ++cqdw[side & 1][MEM32(c + 0x108u) ? 1 : MEM32(c + 0x58u) == 4u ? 2 : 3]; cqd25[i].act = now; continue; }   /* swinging now (CQDUELWHY: 1 +108, 2 state 4, 3 +466) */
        if (MEM32(c) & 0x68000u) { ++cqdw[side & 1][4]; continue; }
        d2 = cq_distance2(e, r);
        if (d2 >= 81.0f) { cqd25[i].eng = 0; continue; }
        if (MEM32(c + 0x98u) != r) cq_engage(e, r, now);
        if (d2 > (cqrn_on() && cqd25[i].moved < 9.0f ? 9.0f : 10.89f)) {
            if (!cqd25[i].near_t) cqd25[i].near_t = now | 1u;
            if (cqch_on() && w10h_uruk(c) && MEM32(c + 0x58u) >= 8u && MEM32(c + 0x58u) <= 10u && MEM32(c + 0x98u) == r
                && (!cqd25[i].chn || (int32_t)(now - cqd25[i].chn) >= 0)) {   /* (CQCHARGE) */
                uint32_t in6 = 6u, in14 = 0x14u;
                cqd25[i].chn = (now + 1400u + (cqd25_hash(e ^ MEM32(e + 0x18u)) & 1023u) * 1400u / 1024u) | 1u; cqd25[i].chw = now | 1u; ++cqch_n[side & 1];
                MEM32(c + 0xA0u) = r; MEM32(c + 0xACu) = 3u; MEM32(c + 0x38u) &= ~((1u << 0x14) | (1u << 6));
                tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); tt_gcall(0x00055C70u, c + 0x20u, 1, &in14);
                cqd25_face(e, r); ++cqdw[side & 1][5]; continue;
            }
            if (cqd2_on() && cqd25[i].moved >= 3.0f && now - cqd25[i].near_t >= (cqrn_on() ? 700u : 2200u)) {   /* (CQDUEL2) again; blocked (9): by a side */
                if (cqd25[i].moved >= 9.0f) { cqd25[i].ang = cqd25[i].ang ? -cqd25[i].ang : (cqd25_hash(e) & 1u) ? 1 : -1; ++cqd2_side[side & 1]; }
                else cqd25[i].ang = 0;
                cqd25[i].moved = 0.0f; cqd25[i].near_t = now | 1u; ++cqd2_again[side & 1];
            }
            if (cqrn_on()) { if (now - cqd25[i].near_t >= 300u && cqd25[i].moved < 9.0f) cqrn_go(e, r, sqrtf(d2), dt, i, side, 4.0f, now); }   /* (CQRUN) */
            else if (d2 < 64.0f && now - cqd25[i].near_t >= 300u && cqd25[i].moved < 3.0f) cqd25_step(e, r, sqrtf(d2), dt, i, side);
            ++cqdw[side & 1][5]; continue;
        }
        if (cqrn_on()) cqrn_there(e, r, i, side, now);
        cqd25[i].near_t = 0; cqd25[i].moved = 0.0f; cqd25[i].ang = 0;
        if (d2 > 12.96f || cqd25[i].push) { ++cqdw[side & 1][6]; continue; }
        pat = base;
        if (!getenv("TT_VS_OLDCQPERSON")) pat = (uint32_t)((float)base * (0.6f + 0.8f * (float)(cqd25_hash(e ^ MEM32(e + 0x18u)) & 255u) / 255.0f));
        if (pat < 450u) pat = 450u;
        if (now - cqd25[i].act < pat) { ++cqdw[side & 1][7]; continue; }
        {
            uint32_t in = 0x14u, ty = (cqd25_sw[0] + cqd25_sw[1]) & 1u;
            if (cqd2_on()) { ty = (cqd25_hash(e ^ (cqd25[i].nsw / 2u) * 0x9E3779B9u) >> (cqd25[i].nsw & 1u)) & 1u; ++cqd25[i].nsw; }   /* (CQDUEL2) his own run */
            cqd25_face(e, r); ct_blow(e, r, now, 1);   /* (CQCONTACT) */
            MEM32(c + 0xA0u) = r; tt_gcall(0x00055C70u, c + 0x20u, 1, &in);
            tt_gcall(0x00080410u, e, 1, &ty);
            cqd25[i].act = cqd25[i].push = now | 1u; cqd25[i].pushr = r; cqd25[i].hit = 0; cqah_min[i] = 1e9f;   /* (CQALLYHIT) */
            ++cqd25_sw[side];
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQDUEL] t %u side %d %08X swings at %08X from %.2f u (patience %u)\n", now, side, e, r, sqrtf(d2), pat);
        }
    }
    if (cqrn_on() && now - cqrn_lt >= 10000u) { cqrn_lt = now;
        tt_dbg("[CQRUN] t %u runs I/R %u/%u, arrived %u/%u in %u/%u ms, own way %.0f/%.0f u, helped %.0f/%.0f u\n", now, cqrn_n[0], cqrn_n[1], cqrn_in[0], cqrn_in[1],
            cqrn_in[0] ? cqrn_ms[0] / cqrn_in[0] : 0u, cqrn_in[1] ? cqrn_ms[1] / cqrn_in[1] : 0u, cqrn_nat[0], cqrn_nat[1], cqrn_ast[0], cqrn_ast[1]); }
    if (now - cqd25_log_t >= 10000u) {
        int eng[2] = { 0, 0 };
        for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (cqd25[i].e == coop_chars[i] && cqd25[i].eng) ++eng[cqd25[i].side & 1];
        tt_dbg("[CQDUEL] t %u swings I/R %u/%u landed %u/%u fixed %u/%u steps in %u/%u blocked %u in duel %d/%d mean blow %d/%d\n",
            now, cqd25_sw[0], cqd25_sw[1], cqd25_land[0], cqd25_land[1], cqd25_fix[0], cqd25_fix[1], cqd25_steps[0], cqd25_steps[1],
            cqd25_blk, eng[0], eng[1], cqd25_dmg(0), cqd25_dmg(1));
        if (cqch_on()) tt_dbg("[CQCHARGE] t %u charges I/R %u/%u, taken %u/%u, come within reach %u/%u\n", now, cqch_n[0], cqch_n[1], cqch_took[0], cqch_took[1], cqch_in[0], cqch_in[1]);
        if (cqd2_on()) tt_dbg("[CQDUEL2] t %u steps in again I/R %u/%u, by a side %u/%u, saved blow %d\n", now, cqd2_again[0], cqd2_again[1], cqd2_side[0], cqd2_side[1], cqd2_dmg(0));
        if (!getenv("TT_VS_OLDCQDUELWHY")) {   /* (CQDUELWHY) frames: no token / +108 / state 4 / +466 / brain off / out of reach / waiting the blow / patience */
            int k;
            tt_dbg("[CQDUELWHY] t %u I: token %u +108 %u st4 %u +466 %u off %u far %u wait %u pat %u | R: token %u +108 %u st4 %u +466 %u off %u far %u wait %u pat %u\n", now,
                cqdw[0][0], cqdw[0][1], cqdw[0][2], cqdw[0][3], cqdw[0][4], cqdw[0][5], cqdw[0][6], cqdw[0][7],
                cqdw[1][0], cqdw[1][1], cqdw[1][2], cqdw[1][3], cqdw[1][4], cqdw[1][5], cqdw[1][6], cqdw[1][7]);
            for (k = 0; k < 8; ++k) cqdw[0][k] = cqdw[1][k] = 0;
            if (cqah_on()) tt_dbg("[CQALLYHIT] t %u blows landed at the contact, gone past 4 u by 0.9 s: I %u R %u (P1 %s)\n", now, cqah_n[0], cqah_n[1], cq_player_villain() ? "Isengard" : "Rohan");
        }
        cqd25_log_t = now;
    }
}

/* (CQVIA, jefes25) the stuck soldiers. In the 02:21 video soldiers stood 85-153 s in the same spot, most by the march node at
 * 280,-95, and CQXD's own stuck count read 0: it starts again whenever a man drifts 1.5 u, and men pushed about in a crowd or
 * swaying in place always drift that much. Here the measure is 3 u in 8 s: a man of a CQ2I flag job (not a player's party,
 * a held squad, a boss), not swinging, no foe within 4.5 u and not yet in his flag's ring, who has not left a 3 u circle in 8 s:
 *   8 s: his route again (the next node to his flag), and his brain woken from idle (inputs 22,6) or from the Uruk graph's
 *        dead end (5,6), as CQXW/CQXW10;
 *   16 s and every 8 s on: a 2.5 u step on the floor towards that node (5 u past 30 s), sideways if straight is blocked.
 * [CQVIA] logs the first 120 and a count every 30 s. TT_VS_OLDCQVIA=1: off. */
static struct { uint32_t e, since, last, swing; float a[3]; int lvl; } cqv25[COOP_MAXCHARS];
static unsigned cqv25_n[3], cqv25_lg;
static uint32_t cqv25_t, cqv25_log_t;
static int cqv25_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQVIA"); return v && cq43_solo(); }
static int cqv25_ground(const float *from, float ang, float step, float *h)
{
    float top, bottom, fr;
    h[0] = from[0] + step * cosf(ang); h[1] = from[1] + step * sinf(ang); top = from[2] + 3.0f; bottom = from[2] - 5.0f;
    fr = vs_ray(h[0], h[1], top, h[0], h[1], bottom);
    if (!(fr >= 0.0f && fr < 1.0f)) return 0;
    h[2] = top + (bottom - top) * fr + 0.05f;
    return fabsf(h[2] - from[2]) <= 1.8f && vs_union_walk(h[0], h[1]) == 1 && vs_ray(from[0], from[1], from[2] + 1.0f, h[0], h[1], from[2] + 1.0f) >= 0.97f;
}
static void cqv25_frame(uint32_t now)
{
    int i;
    if (!cqv25_on() || vs_state != 0 || cq29_winner || now - cqv25_t < 500u) return;
    cqv25_t = now;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], c, foe; int side, pt, def = 0, fl = 0; float h[3], d2, p[3];
        side = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (side < 0 || cq_party_actor(e) || coop_boss_kind(e) || coop_is_lurtz(e) || cqw_held(e, now)) { cqv25[i].e = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e) { cqv25[i].e = 0; continue; }
        sv26_xyz26(e, h);
        if (cqv25[i].e != e) { memset(&cqv25[i], 0, sizeof cqv25[i]); cqv25[i].e = e; cqv25[i].since = now; memcpy(cqv25[i].a, h, sizeof h); continue; }
        if (ords_blow(e, c, 1, now)) cqv25[i].swing = now;   /* (ORDSTALE) */
        if (cq29_d2(h, cqv25[i].a) > 9.0f || now - cqv25[i].swing < 3000u) { cqv25[i].since = now; cqv25[i].lvl = 0; memcpy(cqv25[i].a, h, sizeof h); continue; }
        foe = cq_nearest(e, side, &d2);
        if (foe && d2 < (ia4_archer(e) && !getenv("TT_VS_OLDCQVIABOW") ? 484.0f : 20.25f)) {   /* (CQVIABOW: a bowman shooting from 22 u is not stuck) */
            if (d2 >= 20.25f) { static unsigned nb; if (getenv("TT_VS_CQLOG") && (nb++ < 20u || nb % 200u == 0))
                tt_dbg("[CQVIABOW] t %u bowman %08X foe at %.1f u: not stuck (n %u)\n", now, e, sqrtf(d2), nb); }
            cqv25[i].since = now; cqv25[i].lvl = 0; continue; }
        pt = cq2i_pick(e, side, now, h, &def, &fl);
        if (pt < 0 || pt >= cq45_npoints()) continue;
        if (cq29_d2(h, cq29_points[pt].p) < (cq29_radius + 4.0f) * (cq29_radius + 4.0f)) { cqv25[i].since = now; cqv25[i].lvl = 0; continue; }
        if (now - cqv25[i].since < 8000u || now - cqv25[i].last < 7500u) continue;
        if (!cq14e_reinforce_route(e, pt, now, p)) memcpy(p, cq29_points[pt].p, sizeof p);
        cqv25[i].last = now;
        if (!cqv25[i].lvl) {
            uint32_t in22 = 22u, in6 = 6u, in5 = 5u, s0 = MEM32(c + 0x58u);
            if (s0 <= 2u) { MEM32(c + 0x30u) &= ~0x00200000u; MEM32(c + 0x38u) &= ~0x00200000u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in22); tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); }
            else if (s0 == 9u || s0 == 10u) { tt_gcall(0x00055C70u, c + 0x20u, 1, &in5); tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); }
            { int old = cqx_dir_calling; cqx_dir_calling = 1; cq33_move(e, p); cqx_dir_calling = old; }
            cqv25[i].lvl = 1; ++cqv25_n[0];
            if (cqv25_lg++ < 120u || getenv("TT_VS_CQLOG")) tt_dbg("[CQVIA] t %u side %d %08X still 8 s at %.1f %.1f (state %u) for %c: routed again via %.1f %.1f\n",
                now, side, e, h[0], h[1], s0, 'A' + pt, p[0], p[1]);
        } else {
            float dx = p[0] - h[0], dy = p[1] - h[1], a = (dx * dx + dy * dy > 0.01f) ? atan2f(dy, dx) : (float)i * 2.39996f, n[3];
            float step = now - cqv25[i].since >= 30000u ? 5.0f : 2.5f; int k, ok = 0;
            for (k = 0; k < 7 && !ok; ++k) ok = cqv25_ground(h, a + (float)((k + 1) / 2) * 0.6f * (k & 1 ? 1.0f : -1.0f), step, n);
            if (ok) {
                cqx_reseat(e, n); memcpy(cqv25[i].a, n, sizeof n);
                { int old = cqx_dir_calling; cqx_dir_calling = 1; cq33_move(e, p); cqx_dir_calling = old; }
                ++cqv25_n[1];
                if (cqv25_lg++ < 120u || getenv("TT_VS_CQLOG")) tt_dbg("[CQVIA] t %u side %d %08X still %u s at %.1f %.1f for %c: %.1f u step to %.1f %.1f\n",
                    now, side, e, (now - cqv25[i].since) / 1000u, h[0], h[1], 'A' + pt, step, n[0], n[1]);
            } else ++cqv25_n[2];
        }
    }
    if (now - cqv25_log_t >= 30000u) {
        cqv25_log_t = now;
        tt_dbg("[CQVIA] t %u rerouted %u, stepped %u, no floor to step on %u\n", now, cqv25_n[0], cqv25_n[1], cqv25_n[2]);
    }
}

/* (CQDIR2, jefes25) one director. CQ2I shares each side's men out over the flags every 2 s (the flags held under attack
 * first, then the front, a cap per flag), and CQXD and cq33 march them by it; but CQMIND's Conquerors and Defenders chose
 * their own flag, and every 1.8 s sent the man there too: two orders a second apart, to two flags, and the man turned between
 * them (73 % of Rohan's and 61 % of Isengard's men were near no flag and no base). Now a mind whose man has a CQ2I flag takes
 * that flag; a Hunter keeps his foe while it is within 20 u, and hunts freely only when CQ2I says the hunt.
 * TT_VS_OLDCQDIR2=1: each mind its own flag again. */
static int cqd25_dir_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQDIR2"); tt_dbg("[CQDIR2] minds follow the CQ2I share-out: %s\n", v ? "on" : "off"); } return v; }
static int cqd25_dir_flag(uint32_t e, int side, uint32_t now, int personality, uint32_t target, int kind)
{
    float h[3]; int def = 0, fl = 0, pt;
    if (!cqd25_dir_on()) return -2;
    sv26_xyz26(e, h);
    pt = cq2i_pick(e, side, now, h, &def, &fl);
    if (pt == -1) {   /* (CQHUNTALL, jefes43) every flag is his side's: a Conqueror had none to take and chose another each second (355 of 900 choices
                       * in the match of t17), so he turned about on the spot. The spare men hunt the nearest foes. TT_VS_OLDCQHUNTALL=1: as before */
        static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQHUNTALL"); tt_dbg("[CQHUNTALL] %s\n", v ? "on: with every flag held the spare men hunt" : "off"); }
        return v ? -4 : -2;
    }
    if (pt < 0 || pt >= cq45_npoints()) return -2;
    if (personality == 0 && kind == 1 && target && cqm_is_enemy(target, side) && cq_distance2(e, target) < 400.0f) return -2;
    return pt;
}
/* (CQSWEEP, 2026-12-22, counts only) where the soldiers' blows go. The contact handler (sub_000BE0D0) has two ways: an attacker with
 * +0x49C bit 0x100 (awake) sweeps his weapon, and only while his +0x466 (@FlagAttacking) is up; one without it throws a die (0.4)
 * once a box at his brain's target, at any distance. Per side (I/R): boxes begun, by the die, never with the flag up, with a contact */
static uint32_t cqsw_near(uint32_t a, int s, float *d)   /* the nearest living foe (soldier or hero), flat distance; 0 = none in 12 u */
{
    uint32_t best = 0; float bd = 144.0f; int i;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i]; float dx, dy;
        if (e == a || !coop_va_ok(e, 0x500u) || (int32_t)MEM32(e + 0x2FCu) <= 0) continue;
        if (!cq_soldier(e, !s) && MEM32(e + 0x114u) != (s ? 3u : 1u) && MEM32(e + 0x114u) != (s ? 3u : 2u)) continue;
        if (fabsf(MEMF(e + 0xF8u) - MEMF(a + 0xF8u)) > 4.0f) continue;
        dx = MEMF(e + 0xF0u) - MEMF(a + 0xF0u); dy = MEMF(e + 0xF4u) - MEMF(a + 0xF4u);
        if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; best = e; }
    }
    *d = sqrtf(bd); return best;
}
static unsigned cqsw_arch[2], cqsw_cd[2][6];   /* contacts by the distance to who was touched: <2.5, <3.6, <5, <6, <8, more */
static void cqsw_count(uint32_t box, uint32_t a)
{
    static struct { uint32_t box, a, t, foe; float d; int s, aw, fl, hit; uint32_t f110, f2a4, typ; float cs; } r[64];
    static unsigned n[2][10]; static uint32_t lt; static int next, shown[2];
    uint32_t now, foe; int i, s; float d;
    if (box < 0x10000u || a < 0x10000u || !tt_vs_conquest()) return;
    s = cq_soldier(a, 0) ? 0 : cq_soldier(a, 1) ? 1 : -1;
    if (s < 0 || cq_party_actor(a) || coop_boss_kind(a)) return;
    if (ia4_archer(a)) { static uint32_t lb[2]; if (lb[s] != box) { lb[s] = box; ++cqsw_arch[s]; } return; }   /* (an archer's: apart) */
    now = coop_now();
    for (i = 0; i < 64; ++i) if (r[i].box == box && r[i].a == a && now - r[i].t < 400u) break;
    if (i == 64) {
        i = next; next = (next + 1) & 63;
        if (r[i].a && !r[i].hit) {   /* the old one ended with no contact: why */
            int q = r[i].s;
            if (r[i].d > 6.0f) ++n[q][5]; else if (r[i].d > 3.6f) ++n[q][6]; else if (r[i].cs < 0.5f) ++n[q][7];
            else if ((r[i].f110 & 0x5020u) != 0x5020u) ++n[q][8]; else {
                ++n[q][9];
                if (shown[q] < 40) { ++shown[q]; tt_dbg("[CQSWEEP] miss side %d %08X -> %08X d %.1f cos %.2f foe 110 %08X 2A4 %08X box type %u r %.2f mask %08X flag %d awake %d\n", q, r[i].a, r[i].foe, r[i].d, r[i].cs, r[i].f110, r[i].f2a4, r[i].typ & 0xFFu, (double)MEMF(r[i].box + 0x20u), MEM32(r[i].box + 0x4Cu), r[i].fl, r[i].aw); }
            }
        }
        memset(&r[i], 0, sizeof r[i]);
        r[i].box = box; r[i].a = a; r[i].s = s; r[i].aw = (MEM32(a + 0x49Cu) & 0x100u) != 0; r[i].d = 99.0f; r[i].typ = MEM32(box + 0x24u); ++n[s][0]; if (!r[i].aw) ++n[s][1]; ++n[s][2];
    }
    r[i].t = now;
    if (MEM8(a + 0x466u) && !r[i].fl) { r[i].fl = 1; --n[s][2]; }
    if (MEM32(box + 0x28u) && !r[i].hit) { uint32_t v = MEM32(box + 0x2Cu); r[i].hit = 1; ++n[s][3]; if (!r[i].aw) ++n[s][4];
        if (coop_va_ok(v, 0x530u) && v != a) { float q = cq_distance2(a, v); ++cqsw_cd[s][q < 6.25f ? 0 : q < 12.96f ? 1 : q < 25.0f ? 2 : q < 36.0f ? 3 : q < 64.0f ? 4 : 5]; } }
    if (!r[i].hit && (foe = cqsw_near(a, s, &d)) != 0 && d < r[i].d) {
        float dx = MEMF(foe + 0xF0u) - MEMF(a + 0xF0u), dy = MEMF(foe + 0xF4u) - MEMF(a + 0xF4u);
        r[i].d = d; r[i].foe = foe; r[i].f110 = MEM32(foe + 0x110u); r[i].f2a4 = MEM32(foe + 0x2A4u);
        r[i].cs = d > 0.1f ? (dx * MEMF(a + 0x70u) + dy * MEMF(a + 0x74u)) / d : 1.0f;
    }
    if (now - lt >= 30000u) { lt = now; tt_dbg("[CQSWEEP] archers' boxes I/R %u/%u\n", cqsw_arch[0], cqsw_arch[1]);
        tt_dbg("[CQSWEEPD] t %u contact at <2.5 <3.6 <5 <6 <8 more: Isengard %u %u %u %u %u %u, Rohan %u %u %u %u %u %u\n", now, cqsw_cd[0][0], cqsw_cd[0][1], cqsw_cd[0][2], cqsw_cd[0][3], cqsw_cd[0][4], cqsw_cd[0][5],
               cqsw_cd[1][0], cqsw_cd[1][1], cqsw_cd[1][2], cqsw_cd[1][3], cqsw_cd[1][4], cqsw_cd[1][5]);
        tt_dbg("[CQSWEEP] t %u boxes I/R %u/%u by the die %u/%u flag never up %u/%u contact %u/%u (die %u/%u); no contact: nobody in 6 u %u/%u, 3.6-6 u %u/%u, not in front %u/%u, foe not hittable %u/%u, foe right there %u/%u\n", now, n[0][0], n[1][0], n[0][1], n[1][1], n[0][2], n[1][2], n[0][3], n[1][3], n[0][4], n[1][4],
               n[0][5], n[1][5], n[0][6], n[1][6], n[0][7], n[1][7], n[0][8], n[1][8], n[0][9], n[1][9]); }
}
/* (CQSTEPIN, jefes43) "un soldado pega solo si esta a su alcance y de frente; si no, da el paso que falta". CQSWEEP's count, Isengard's side,
 * first minutes: of Rohan's 204 blows 79 touched someone and 61 ended with the nearest foe 3.6-6 u off; of Isengard's 135, 69 and 9. The
 * duel's own blows close in (ct_frame); those a soldier's brain begins by itself did not. Now, as an Amon Hen soldier's brain goes
 * into a blow (states 5, 6, 27) outside the duel's, the blow gets the same help: at the foe he aims at, or the nearest in clear
 * sight if that one is gone or past 6.5 u; he turns to him and closes in until the weapon is live. Both sides alike; blows at the heroes
 * keep their own turns (CQTHREAT). TT_VS_OLDCQSTEPIN=1: as before. Log [CQSTEPIN] every 30 s */
static struct { uint32_t e, st, t, hold, m0; unsigned run, tot; int s; } cqsi[COOP_MAXCHARS];
/* (CQFLURRY, jefes43) the soldiers' own graph goes round blow - decision - blow (5/27, 24, 5) while a foe is near and his mode is "fight" (3);
 * with P1 in Rohan its men made 1,975 blows of their own in one match (jefes43_t27) to Isengard's 3, 761 of them with nobody within reach. Now three
 * in a row and he goes back to choosing a place; with nobody within 6.5 u, after the one he has begun. Only the "fight" input
 * is kept from him till he leaves the blow; his clip ends as it is. Both sides alike. TT_VS_OLDCQFLURRY=1: as before. Log [CQFLURRY] */
static unsigned cqfu_n[2][5];   /* begun from the decision (24), from the march (3, 4), from elsewhere, stopped at three, stopped with nobody near */
static int cqfu_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQFLURRY"); tt_dbg("[CQFLURRY] %s\n", v ? "on: three blows in a row at most" : "off (TT_VS_OLDCQFLURRY)"); } return v; }
static void cqfu_hold(int i, uint32_t c, uint32_t now) { if (!cqfu_on() || cqsi[i].hold) return; cqsi[i].m0 = MEM32(c + 0xACu); cqsi[i].hold = now | 1u; }
static unsigned cqsi_n[2][6];   /* own blows, already the duel's, at his foe, at another, at a hero, nobody near */
static int cqsi_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDCQSTEPIN"); tt_dbg("[CQSTEPIN] %s\n", v ? "on: a soldier's own blow takes the missing step" : "off (TT_VS_OLDCQSTEPIN)"); } return v; }
static int cqsi_fit(uint32_t e, uint32_t h)
{
    return coop_va_ok(h, 0x530u) && (int32_t)MEM32(h + 0x2FCu) > 0 && cq_distance2(e, h) < 42.25f
        && fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) < 2.5f && cq14n_clear_melee(e, h);
}
static void cqsi_frame(uint32_t now)
{
    static uint32_t lt; int i, k;
    if (!cqsi_on() || vs_state != 0 || cq29_winner) return;
    for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) {
        uint32_t e = coop_chars[i], c, st, h, was; int s; float d;
        if (!coop_va_ok(e, 0x530u) || (int32_t)MEM32(e + 0x2FCu) <= 0) { cqsi[i].e = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!w10h_uruk(c) || MEM32(c + 4u) != e) { cqsi[i].e = 0; continue; }
        st = MEM32(c + 0x58u); if (cqsi[i].e != e) { memset(&cqsi[i], 0, sizeof cqsi[i]); cqsi[i].st = 0xFFu; } was = cqsi[i].st; cqsi[i].e = e; cqsi[i].st = st;
        if (cqsi[i].hold) {
            if ((st == 5u || st == 6u || st == 27u || st == 24u) && now - cqsi[i].hold < 3000u) { if (MEM32(c + 0xACu) == 3u) MEM32(c + 0xACu) = 1u; }
            else { if (MEM32(c + 0xACu) == 1u) MEM32(c + 0xACu) = cqsi[i].m0; cqsi[i].hold = 0; cqsi[i].run = 0; }
        }
        if (was == 0xFFu || st == was || (st != 5u && st != 6u && st != 27u) || (MEM32(c) & 0x68000u)) continue;
        s = cq_soldier(e, 0) ? 0 : cq_soldier(e, 1) ? 1 : -1;
        if (s < 0 || cq_party_actor(e) || coop_boss_kind(e) || coop_is_lurtz(e) || ia4_archer(e)) continue;
        for (k = 0; k < CT_N && ct_tab[k].e != e; ++k) ;
        if (k < CT_N) { ++cqsi_n[s][1]; continue; }
        ++cqsi_n[s][0]; h = MEM32(c + 0x98u);
        ++cqfu_n[s][was == 24u ? 0 : was == 3u || was == 4u ? 1 : 2]; ++cqsi[i].tot; cqsi[i].s = s;
        cqsi[i].run = now - cqsi[i].t < 2500u ? cqsi[i].run + 1u : 1u; cqsi[i].t = now;
        if (cqsi[i].run >= 3u && !cqsi[i].hold) { ++cqfu_n[s][3]; cqfu_hold(i, c, now); }
        if (h && (h == coop_first_char || h == coop_p2)) { ++cqsi_n[s][4]; continue; }
        if (cqsi_fit(e, h)) ++cqsi_n[s][2];
        else {
            h = cqsw_near(e, s, &d);
            if (!h || h == coop_first_char || h == coop_p2 || !cqsi_fit(e, h)) { ++cqsi_n[s][5]; if (!cqsi[i].hold) { ++cqfu_n[s][4]; cqfu_hold(i, c, now); } continue; }
            cq_engage(e, h, now); if (MEM32(c + 0x98u) != h) MEM32(c + 0x98u) = h;
            ++cqsi_n[s][3];
        }
        MEM32(c + 0xA0u) = h; ct_blow(e, h, now, 1);
        for (k = 0; k < CT_N; ++k) if (ct_tab[k].e == e) { ct_tab[k].again = 1; break; }   /* (his clip has begun: not asked for again) */
    }
    if (now - lt >= 30000u) { int b[2] = { -1, -1 }; lt = now;
        for (i = 0; i < coop_nchars && i < COOP_MAXCHARS; ++i) if (cqsi[i].e && cqsi[i].tot && (b[cqsi[i].s & 1] < 0 || cqsi[i].tot > cqsi[b[cqsi[i].s & 1]].tot)) b[cqsi[i].s & 1] = i;
        tt_dbg("[CQFLURRY] t %u I/R from the decision %u/%u, from the march %u/%u, else %u/%u; stopped at three %u/%u, with nobody near %u/%u; most: %08X %u, %08X %u\n", now, cqfu_n[0][0], cqfu_n[1][0], cqfu_n[0][1], cqfu_n[1][1],
               cqfu_n[0][2], cqfu_n[1][2], cqfu_n[0][3], cqfu_n[1][3], cqfu_n[0][4], cqfu_n[1][4], b[0] < 0 ? 0u : cqsi[b[0]].e, b[0] < 0 ? 0u : cqsi[b[0]].tot, b[1] < 0 ? 0u : cqsi[b[1]].e, b[1] < 0 ? 0u : cqsi[b[1]].tot);
        tt_dbg("[CQSTEPIN] t %u own blows I/R %u/%u (the duel's %u/%u): at his foe %u/%u, at another %u/%u, at a hero %u/%u, nobody near %u/%u\n", now, cqsi_n[0][0], cqsi_n[1][0],
               cqsi_n[0][1], cqsi_n[1][1], cqsi_n[0][2], cqsi_n[1][2], cqsi_n[0][3], cqsi_n[1][3], cqsi_n[0][4], cqsi_n[1][4], cqsi_n[0][5], cqsi_n[1][5]); }
}

/* (CQ2) Conquest rework, Dec 2026 ("los enemigos reaparecen JUSTO EN TU CARA y no van a A, B o C"):
 *  - CQ2SP: every enemy that comes back to life or jumps more than 15 u in one frame is logged with its distance to the
 *    players and whether a camera sees it (the measure of "in your face", whatever placed it);
 *  - CQ2R: an enemy soldier is never placed nearer than 50 u to a player or in a camera's view when anywhere else will do;
 *  - CQ2G: the stuck rescues' teleports (cqx_reseat) of an enemy into a player's view within 40 u are refused;
 *  - CQ2C: a census every 5 s -- where each side stands (A, B, C, base, elsewhere) and player 1's spot.
 * TT_VS_OLDCQ2: all of it off; TT_VS_OLDCQ2R / OLDCQ2G each piece. */
static int cq2_on(void) { extern int tt_cqx_on(void); return tt_cqx_on() && cq44_simple() && !getenv("TT_VS_OLDCQ2"); }
/* (CQ2W) the watch and its put-back (CQ2J) on every simple Conquest: Amon Hen as Isengard and the other maps too */
static int cq2w_on(void) { return cq_on() && cq44_simple() && !getenv("TT_VS_OLDCQ2") && !getenv("TT_VS_OLDCQ2W"); }
#define CQ2_SPAWN_MIN 50.0f
#define CQ2_RESEAT_MIN 40.0f
/* the nearest human player to p */
static float cq2_player_d(const float *p)
{
    float d = 1e9f, q;
    if (coop_va_ok(coop_first_char, 0x500u)) {
        float dx = p[0] - MEMF(coop_first_char + 0xF0u), dy = p[1] - MEMF(coop_first_char + 0xF4u), dz = p[2] - MEMF(coop_first_char + 0xF8u);
        d = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    if (!cq43_solo() && coop_va_ok(coop_p2, 0x500u) && (int32_t)MEM32(coop_p2 + 0x2FCu) > 1) {
        float dx = p[0] - MEMF(coop_p2 + 0xF0u), dy = p[1] - MEMF(coop_p2 + 0xF4u), dz = p[2] - MEMF(coop_p2 + 0xF8u);
        q = sqrtf(dx * dx + dy * dy + dz * dz); if (q < d) d = q;
    }
    return d;
}
/* owner as the spawns have it (+1 Rohan, -1 Isengard): the players' foes? */
static int cq2_owner_hostile(int owner) { return cq_player_villain() ? owner > 0 : owner < 0; }
/* an actor of the players' foes (by its side, alive or not) */
static int cq2_actor_hostile(uint32_t e)
{
    uint32_t r;
    if (!coop_va_ok(e, 0x500u) || e == coop_first_char || e == coop_p2 || cq_party_actor(e)) return 0;
    r = MEM32(e + 0x114u);
    return cq_player_villain() ? (r == 2u || r == 23u) : r == 3u;
}
/* a spot fit for a foe's spawn: far from every player and (strict) out of every camera's view */
static int cq2_spawn_fit(const float *p, int strict)
{
    float view[3];
    if (cq19_risk(p)) return 0;
    if (cq2_player_d(p) < CQ2_SPAWN_MIN) return 0;
    if (!strict) return 1;
    memcpy(view, p, sizeof view); view[2] += 0.5f;
    return !sv26_seen(view);
}
/* (CQ2G) a rescue's teleport of a foe: 0 when it would land in front of a player */
static int cq2_reseat_ok(uint32_t actor, const float *ground)
{
    static int lg; float here[3], view[3];
    if (!cq2_on() || getenv("TT_VS_OLDCQ2G") || !cq2_actor_hostile(actor)) return 1;
    sv26_xyz26(actor, here);
    if (cq29_d2(here, ground) < 64.0f) return 1;   /* a step, not a jump */
    if (cq2_player_d(ground) >= CQ2_RESEAT_MIN) return 1;
    memcpy(view, ground, sizeof view); view[2] += 0.5f;
    if (!sv26_seen(view)) return 1;
    if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQ2G] rescue of %08X from %.1f %.1f %.1f to %.1f %.1f %.1f refused: %.1f u from a player, in view\n",
        actor, here[0], here[1], here[2], ground[0], ground[1], ground[2], cq2_player_d(ground));
    return 0;
}
/* (CQ2SP) the watch on the foes' appearances */
#define CQ2_TRACK 160
static int cqx_base_spawn(int owner, float *p); static void cq48_wake(uint32_t e); static int c34r_ground(float *p);   /* (below) */
/* (CQGND, 2026-12-20) the soldiers in the air (jefes15, a playtest video: "estan en el aire los enemigos"). vs_set_position sets
 * an actor 1.2 u over the ground (TT_VS_PLACEUP: a short drop, for a hero, who falls it); a soldier does not: he walked on at
 * that height. jefes15: 81F58E80 put on node 11 at -15.85 (the node -17), 100 u on still at -15.85 over a floor at -22.70;
 * CQFLOAT set him down to -22.65 and vs_set_position put him at -21.58 again, and he glided on at that (CQFLOAT 4 times for
 * him, ~60 in the match). Now a soldier placed by Conquest is set (SetPosition and every copy) 0.1 u over the floor right under
 * him (TT_CQGNDUP: another height); none within 6 u: as vs_set_position left him. Players never. TT_VS_OLDCQGND=1: as before */
static int cqgnd_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQGND"); return v; }
static uint32_t cqgnd_n, cqgnd_skip;
static void cqgnd_settle(uint32_t e)   /* down onto the floor right under him */
{
    static int lg; float x, y, z, f, gz, up;
    if (!cqgnd_on() || e == coop_first_char || e == coop_p2) return;
    x = MEMF(e + 0xF0u); y = MEMF(e + 0xF4u); z = MEMF(e + 0xF8u);
    if (!(x == x && y == y && z == z)) return;
    f = vs_ray(x, y, z + 0.3f, x, y, z - 5.7f);
    if (!(f >= 0.0f && f < 1.0f)) { ++cqgnd_skip; return; }
    up = getenv("TT_CQGNDUP") ? (float)atof(getenv("TT_CQGNDUP")) : 0.1f;
    gz = (z + 0.3f) - 6.0f * f + up;
    if (z - gz < 0.2f) return;   /* (on it already) */
    {   /* as vs_set_position does it, at the floor's height */
        uint32_t a3[3], sp = esp, r0 = eax, r1 = ecx, r2 = edx, b = MEM32(e + 0x494u); int k;
        memcpy(&a3[0], &x, 4); memcpy(&a3[1], &y, 4); memcpy(&a3[2], &gz, 4);
        tt_gcall(0x000865D0u, e, 3, a3);
        esp = sp; eax = r0; ecx = r1; edx = r2;
        for (k = 0; k < 3; k++) {
            MEM32(e + 0x90u + 4u * k) = MEM32(e + 0x130u + 4u * k) = MEM32(e + 0x140u + 4u * k) = a3[k]; vs_put628(e, (uint32_t)k, a3[k]);
            if (b >= 0x80000000u && b < 0x88000000u) MEM32(b + 0xE8u + 4u * k) = a3[k];
        }
    }
    MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
    ++cqgnd_n;
    if (lg++ < 40 || getenv("TT_VS_CQLOG")) tt_dbg("[CQGND] %08X '%s' set at %.1f %.1f: z %.2f -> %.2f (floor + %.2f; %u so far, %u no floor)\n",
        e, coop_nm(e), x, y, z, gz, up, cqgnd_n, cqgnd_skip);
}
static void cqov_spread(uint32_t e, float *p);   /* (CQOV) versus_conquest.inc: not on top of another soldier */
static void cqgnd_put(uint32_t e, const float *p0)
{
    float p[3];
    memcpy(p, p0, sizeof p); cqov_spread(e, p);   /* (CQOV) */
    if (cq19_risk(p) && !cq19_safe_spawn(p)) return;
    vs_set_position(e, p);
    MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
    cqgnd_settle(e);
}
static int cq2j_n;
static struct { uint32_t e; float p[3]; int hp; float dp[3]; uint32_t rt; } cq2_tr[CQ2_TRACK];   /* (CQSP2) dp: where he died, rt: revived at */
static int cq2_ntr, cq2_sp_n, cq2_sp_near, cq2_sp_seen, cq2_sp_face;
static uint32_t cq2_epoch;
static void cq2_watch(uint32_t now)
{
    static int lg; int k, i;
    if (!cq2w_on() || vs_state != 0) return;
    if (cq2_epoch != cq44_start) { cq2_epoch = cq44_start; cq2_ntr = 0; cq2_sp_n = cq2_sp_near = cq2_sp_seen = cq2_sp_face = 0; lg = 0; }
    for (k = 0; k < coop_nchars; ++k) {
        uint32_t e = coop_chars[k]; int hp, slot = -1, kind = 0; float p[3];
        if (!cq2_actor_hostile(e)) continue;
        hp = (int32_t)MEM32(e + 0x2FCu); sv26_xyz26(e, p);
        for (i = 0; i < cq2_ntr; ++i) if (cq2_tr[i].e == e) { slot = i; break; }
        if (slot < 0) {
            if (cq2_ntr >= CQ2_TRACK) continue;
            slot = cq2_ntr++; cq2_tr[slot].e = e; memcpy(cq2_tr[slot].p, p, sizeof p); cq2_tr[slot].hp = hp; cq2_tr[slot].rt = 0;
            continue;   /* first sight: the level's own placing, not counted */
        }
        if (p[2] < -100.0f) { cq2_tr[slot].hp = hp; continue; }   /* the holding place under the map */
        if (cq2_tr[slot].hp <= 0 && hp > 0) { kind = 1; memcpy(cq2_tr[slot].dp, cq2_tr[slot].p, sizeof p); cq2_tr[slot].rt = now | 1u; }   /* (CQSP2) */
        else if (hp > 0 && cq29_d2(p, cq2_tr[slot].p) > 225.0f && cq2_tr[slot].p[2] > -100.0f) kind = 2;
        if (kind == 2 && !getenv("TT_VS_OLDCQSP2G") && cq2_tr[slot].rt && now - cq2_tr[slot].rt < 30000u
            && cq29_d2(p, cq2_tr[slot].dp) < 36.0f && cq29_d2(p, cq2_tr[slot].p) > 400.0f) {   /* (CQSP2) back onto his death spot: undone */
            static int snl; float back[3];
            memcpy(back, cq2_tr[slot].p, sizeof back);
            if (snl++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQSP2] t %u snap %08X '%s' %u ms after his revive jumped onto his death spot %.1f %.1f %.1f (%.1f u from a player): back to %.1f %.1f %.1f\n",
                now - cq44_start, e, coop_nm(e), now - cq2_tr[slot].rt, p[0], p[1], p[2], cq2_player_d(p), back[0], back[1], back[2]);
            cqgnd_put(e, back); cq48_wake(e);
            sv26_xyz26(e, p); kind = 0;   /* (rt kept: a second snap in the window is undone too) */
        }
        if (kind && now - cq44_start > 3000u) {
            float d = cq2_player_d(p), view[3]; int seen;
            memcpy(view, p, sizeof view); view[2] += 0.5f; seen = sv26_seen(view);
            int j10 = 0; float jd = 0.0f;
            ++cq2_sp_n; if (d < 40.0f) ++cq2_sp_near; if (seen) ++cq2_sp_seen; if (d < 40.0f && seen) ++cq2_sp_face;
            if (kind == 2 && !getenv("TT_VS_OLDCQ2X")) {   /* (CQ2X) the Breached Wall's bots (L8_L_cq_r10): archers and bombers stuck in a
                * pocket by Isengard's base (pm 0, pathmap 0) jumped 70-90 u in one frame, unlogged (native), onto point A and Rohan's
                * base, beside P1 but often unseen -- CQ2J only took the seen ones. A jump of 30 u or more is no walk: it goes back
                * when it lands within 40 u of a player (seen or not: 1) or by the players' own base from afar (2) */
                jd = sqrtf(cq29_d2(p, cq2_tr[slot].p));
                if (jd >= 30.0f) {
                    const float *hb = cq29_bases[cq_player_villain() ? 1 : 0];
                    if (d < CQ2_RESEAT_MIN && !seen) j10 = 1;
                    else if ((hb[0] != 0.0f || hb[1] != 0.0f) && cq29_d2(p, hb) < 625.0f && cq29_d2(cq2_tr[slot].p, hb) > 2500.0f) j10 = 2;
                }
            }
            if ((d < CQ2_RESEAT_MIN && seen && !getenv("TT_VS_OLDCQ2J")) || j10) {   /* (CQ2J) whoever put him there (a jump no code of ours logs:
                * Isengard's soldiers stuck at their base, pm 7, came out 10-20 u from P1 in his view), he goes back to his side's spawn */
                float q[3]; int owner = MEM32(e + 0x114u) == 3u ? -1 : 1, got = cqx_base_spawn(owner, q);
                if (!got) {   /* (CQ2W) no CQX base spawn (Amon Hen as Isengard, the other maps): his side's base spot, a little apart */
                    const float *b = cq29_bases[owner > 0 ? 0 : 1]; static uint32_t kb; float a = (float)(kb++) * 2.39996f;
                    if (b[0] != 0.0f || b[1] != 0.0f) {
                        q[0] = b[0] + 2.0f * cosf(a); q[1] = b[1] + 2.0f * sinf(a); q[2] = b[2] + 0.3f;
                        got = c34r_ground(q);
                        if (!got) { memcpy(q, b, sizeof q); got = c34r_ground(q); }
                    }
                }
                if (got && cq2_player_d(q) >= CQ2_RESEAT_MIN && j10) {
                    static int l10;
                    if (l10++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQ2X] t %u %08X '%s' jumped %.1f u from %.1f %.1f to %.1f %.1f (%.1f u from a player, seen %d, %s): back to %.1f %.1f %.1f\n",
                        now - cq44_start, e, coop_nm(e), jd, cq2_tr[slot].p[0], cq2_tr[slot].p[1], p[0], p[1], d, seen,
                        j10 == 1 ? "by a player" : "into the players' base", q[0], q[1], q[2]);
                    cqgnd_put(e, q); cq48_wake(e);
                    memcpy(p, q, sizeof q); if (d < 40.0f && seen) --cq2_sp_face;
                } else if (got && cq2_player_d(q) >= CQ2_RESEAT_MIN) {
                    if (cq2j_n++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQ2J] t %u %08X '%s' %s %.1f u from P1 in view: back to %.1f %.1f %.1f (%.1f u)\n",
                        now - cq44_start, e, coop_nm(e), kind == 1 ? "revived" : "jumped", d, q[0], q[1], q[2], cq2_player_d(q));
                    cqgnd_put(e, q); cq48_wake(e);
                    memcpy(p, q, sizeof q); --cq2_sp_face;
                }
            }
            if (lg++ < 300 || getenv("TT_VS_CQLOG"))
                tt_dbg("[CQ2SP] t %u %s %08X '%s' at %.1f %.1f %.1f from %.1f %.1f %.1f: %.1f u from a player, seen %d%s\n",
                    now - cq44_start, kind == 1 ? "revived" : "jumped", e, coop_nm(e), p[0], p[1], p[2],
                    cq2_tr[slot].p[0], cq2_tr[slot].p[1], cq2_tr[slot].p[2], d, seen, d < 40.0f && seen ? " IN THE FACE" : "");
        }
        memcpy(cq2_tr[slot].p, p, sizeof p); cq2_tr[slot].hp = hp;
    }
}
/* (CQ2M) a rematch starts on the battlefield as the last match left it (no level load: L8_L_cq_r10f, matches 3-6 opened
 * with all 6 Rohan men standing on B, Isengard's point, and won by domination at 150 s, the earliest). At each match's
 * start every soldier on a point his side does not hold (25 u) or by the foe's base (30 u) goes back to his own base's
 * spawn. TT_VS_OLDCQ2M=1: as before */
static int cq2m_home(int owner, float *q)
{
    int got = cqx_base_spawn(owner, q);
    if (!got) {
        const float *b = cq29_bases[owner > 0 ? 0 : 1]; static uint32_t kb; float a = (float)(kb++) * 2.39996f;
        if (b[0] == 0.0f && b[1] == 0.0f) return 0;
        q[0] = b[0] + 2.0f * cosf(a); q[1] = b[1] + 2.0f * sinf(a); q[2] = b[2] + 0.3f;
        got = c34r_ground(q);
        if (!got) { memcpy(q, b, 3 * sizeof *q); got = c34r_ground(q); }
    }
    return got;
}
static uint32_t cq2m_epoch = 1u;
static void cq2m_frame(uint32_t now)
{
    static int lg; int k, j, np, moved = 0;
    if (!cq2w_on() || vs_state != 0 || getenv("TT_VS_OLDCQ2M") || cq2m_epoch == cq44_start) return;
    cq2m_epoch = cq44_start;
    if (now - cq44_start > 5000u) return;   /* (not a match's start) */
    np = cq45_npoints();
    for (k = 0; k < coop_nchars; ++k) {
        uint32_t e = coop_chars[k]; int owner, bad = 0; float p[3], q[3]; const float *eb;
        if (!coop_va_ok(e, 0x500u) || cq_party_actor(e)) continue;
        if (cq_soldier(e, 0)) owner = -1; else if (cq_soldier(e, 1)) owner = 1; else continue;
        sv26_xyz26(e, p);
        if (p[2] < -100.0f) continue;   /* (the holding place under the map) */
        eb = cq29_bases[owner > 0 ? 1 : 0];
        if ((eb[0] != 0.0f || eb[1] != 0.0f) && cq29_d2(p, eb) < 900.0f) bad = 1;
        for (j = 0; j < np && !bad; ++j) if (cq29_points[j].owner == -owner && cq29_d2(p, cq29_points[j].p) < 625.0f) bad = 1;
        if (!bad || !cq2m_home(owner, q)) continue;
        if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQ2M] t %u new match: %08X '%s' side %d from %.1f %.1f %.1f back to %.1f %.1f %.1f\n",
            now - cq44_start, e, coop_nm(e), owner, p[0], p[1], p[2], q[0], q[1], q[2]);
        cqgnd_put(e, q); cq48_wake(e);
        ++moved;
    }
    if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ2M] t %u new match: %d soldiers back to their bases\n", now - cq44_start, moved);
}
/* (CQ2C) the census */
static void cq2_census(uint32_t now)
{
    static uint32_t last; int sd, k, j, np = cq45_npoints();
    if (!cq2w_on() || vs_state != 0 || now - last < 5000u) return;
    last = now;
    for (sd = 0; sd < 2; ++sd) {
        int at[CQ_MAXPTS + 2] = { 0 }, n = 0;
        int idle=0,route=0;
        char t[128]; int w = 0;
        for (k = 0; k < coop_nchars; ++k) {
            uint32_t e = coop_chars[k]; float p[3]; int where = np + 1;
            if (!cq_soldier(e, sd)) continue;
            sv26_xyz26(e, p); ++n;
            for (j = 0; j < np && j < CQ_MAXPTS; ++j) if (cq29_d2(p, cq29_points[j].p) < (cq29_radius + 6.0f) * (cq29_radius + 6.0f)) { where = j; break; }
            if (where > np && cq29_d2(p, cq29_bases[sd ? 0 : 1]) < 1600.0f) where = np;
            if (cq7h_on() && !getenv("TT_VS_OLDCQ19B") && k<COOP_MAXCHARS) {
                if (cq19_idle[k]) { ++idle; continue; }
                if (where>np && cq19_route[k]) { ++route; continue; }
            }
            at[where]++;
        }
        for (j = 0; j < np && j < CQ_MAXPTS; ++j) w += snprintf(t + w, sizeof t - (size_t)w, "%c %d (%+d) ", 'A' + j, at[j], cq29_points[j].owner);
        if (cq7h_on() && !getenv("TT_VS_OLDCQ19B"))
            tt_dbg("[CQ2C] t %u side %d alive %d: %sbase %d route %d idle %d elsewhere %d\n",now-cq44_start,sd,n,t,at[np],route,idle,at[np+1]);
        else
        tt_dbg("[CQ2C] t %u side %d alive %d: %sbase %d elsewhere %d\n", now - cq44_start, sd, n, t, at[np], at[np + 1]);
    }
    if (coop_va_ok(coop_first_char, 0x500u))
        tt_dbg("[CQ2C] t %u P1 at %.1f %.1f %.1f hp %d | foes' appearances %d, within 40 u %d, seen %d, both %d | tickets h %d v %d\n",
            now - cq44_start, MEMF(coop_first_char + 0xF0u), MEMF(coop_first_char + 0xF4u), MEMF(coop_first_char + 0xF8u),
            (int32_t)MEM32(coop_first_char + 0x2FCu), cq2_sp_n, cq2_sp_near, cq2_sp_seen, cq2_sp_face, cq29_tickets[0], cq29_tickets[1]);
}
/* (CQ2R) a player camps the side's base: the foe comes back by another point the side holds, far from the players and
 * out of view, the one nearest the side's own base first (behind its lines) */
static int cq2_anchor_spawn(int owner, float *p)
{
    static uint32_t ka; int order[CQ_MAXPTS], n = 0, i, j, pass, np = cq45_npoints();
    const float *b = cq29_bases[owner > 0 ? 0 : 1];
    for (i = 0; i < np && i < CQ_MAXPTS; ++i) {
        int foes = owner > 0 ? cq29_points[i].v : cq29_points[i].h;
        if (cq29_points[i].owner != (owner > 0 ? 1 : -1) || foes > 0) continue;
        order[n++] = i;
    }
    for (i = 1; i < n; ++i) for (j = i; j > 0 && cq29_d2(cq29_points[order[j]].p, b) < cq29_d2(cq29_points[order[j - 1]].p, b); --j) {
        int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t; }
    for (pass = 0; pass < 2; ++pass) for (i = 0; i < n; ++i) {
        const float *from = cq29_points[order[i]].p;
        for (j = 0; j < 24; ++j) {
            float a = (float)(ka + (uint32_t)j) * 2.39996f, r = cq29_radius + 4.0f + (float)((ka + (uint32_t)j) % 5u) * 2.0f,
                top = from[2] + 6.0f, bottom = from[2] - 6.0f, f;
            p[0] = from[0] + r * cosf(a); p[1] = from[1] + r * sinf(a);
            f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            p[2] = top + (bottom - top) * f + 0.05f;
            if (vs_union_walk(p[0], p[1]) != 1 || fabsf(p[2] - from[2]) > 3.0f) continue;
            if (!cq2_spawn_fit(p, pass == 0)) continue;
            ka += (uint32_t)j + 1u;
            if (getenv("TT_VS_CQLOG")) tt_dbg("[CQ2R] spawn owner %d by its point %c (base camped): %.1f %.1f %.1f, %.0f u from a player (pass %d)\n",
                owner, 'A' + order[i], p[0], p[1], p[2], cq2_player_d(p), pass);
            return 1;
        }
    }
    return 0;
}
/* (CQ2I) squads per flag, like players: the whole army went to the one front flag (in L4-L8 0-0.2 men on A on
 * average, the far flag never attacked), the CQ2S third was caught by the fight on the way and CQXDEF pulled half
 * back. Now each side shares its men out every 2 s: one stays on each flag it holds (2-3 when foes are on it, at
 * most 30 % of the side), the rest split over the flags still to take (even in the first 40 s, then 3:2:1 from the
 * front one; a squad under 2 goes to the front); each man keeps his job 20 s, the nearest are the ones moved, a flag
 * taken frees its squad for the next one (one of them stays on it). A man bound for another flag passes the fights
 * on the way (8 u, not 20). TT_VS_OLDCQ2I=1: as before; TT_VS_OLDCQ2IR=1: no spawns by the flags. Log [CQ2I] [CQ2IR] */
#define CQ2I_N 64
static struct { uint32_t e, name, since; signed char pt, def; } cq2i_a[2][CQ2I_N];
static int cq2i_na[2], cq2i_front[2] = { -1, -1 }, cq2i_planned, cq2i_lg;
static uint32_t cq2i_last, cq2i_ep;
static char cq2i_sum[2][128];
static int cq2i_on(void)
{
    static int v = -1;
    if (v < 0) v = !getenv("TT_VS_OLDCQ2I") && !getenv("TT_VS_OLDCQ2");
    return v && cq_on() && cq44_simple();
}
/* (CQ2IS, 2026-12-20) a small squad's flag stays its flag for its 20 s: with 5-7 villains alive the second flag's quota went
 * 0 <-> 2 at every death or spawn (a squad under 2 goes to the front), and the whole squad turned back and forth (jefes7:
 * A 0+2 -> 0+0 -> 0+2 at t 42/44/52 s). Now an attacker whose flag is still to take keeps it 20 s even when its quota
 * drops to 0 (as the "too many" rule already did). TT_VS_OLDCQ2IS=1: as before */
static int cq2is_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQ2IS"); return v; }
/* (CQPUSH, 2026-12-22) one side held six flags for five minutes with 6-7 men on the other's last one (Q19A i4: deaths 65
 * and 70, tickets 228 to 2: all of it the flags' drain) and the cornered side split its few men over two flags. Now, until
 * the last charge: with 2+ flags more than the foe the side keeps half its men on what it holds (two on the flag nearest
 * the fight); with 2+ fewer it first clears its own flags with everyone, then goes out as one body to the nearest flag.
 * TT_VS_OLDCQPUSH=1: as before. Log [CQPUSH] */
static int cqpush_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQPUSH"); return v; }
static int cqpush_was[2];
static int cq2i_foes_on(int sd, int j) { return sd ? cq29_points[j].v : cq29_points[j].h; }
static void cq2i_plan(int sd, uint32_t now)
{
    int own = sd ? 1 : -1, np = cq45_npoints(), i, j, k, n, nt = 0, no = 0, used = 0, na, dcap, opening, hunt = 0, w = 0, push = 0;
    int tgt[CQ_MAXPTS], ownd[CQ_MAXPTS], qa[CQ_MAXPTS] = { 0 }, qd[CQ_MAXPTS] = { 0 }, ha[CQ_MAXPTS] = { 0 }, hd[CQ_MAXPTS] = { 0 };
    signed char oldpt[CQ2I_N], olddef[CQ2I_N];
    float pos[CQ2I_N][3]; char s[128];
    const float *base = cq29_bases[sd ? 0 : 1];
    if (np > CQ_MAXPTS) np = CQ_MAXPTS;
    if (np <= 0) return;
    for (k = 0; k < cq2i_na[sd]; ) {   /* the roster: the dead and gone out, the new ones in (no job yet) */
        uint32_t e = cq2i_a[sd][k].e;
        if (cq_soldier(e, sd) && !cq_party_actor(e) && MEM32(e + 0x18u) == cq2i_a[sd][k].name && !cqph_held(e)) { ++k; continue; }
        cq2i_a[sd][k] = cq2i_a[sd][--cq2i_na[sd]];
    }
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t e = coop_chars[i];
        if (!cq_soldier(e, sd) || cq_party_actor(e) || cqph_held(e)) continue;
        for (k = 0; k < cq2i_na[sd] && cq2i_a[sd][k].e != e; ++k) {}
        if (k < cq2i_na[sd] || cq2i_na[sd] >= CQ2I_N) continue;
        cq2i_a[sd][k].e = e; cq2i_a[sd][k].name = MEM32(e + 0x18u); cq2i_a[sd][k].since = now;
        cq2i_a[sd][k].pt = -2; cq2i_a[sd][k].def = 0; ++cq2i_na[sd];
    }
    n = cq2i_na[sd];
    for (k = 0; k < n; ++k) { sv26_xyz26(cq2i_a[sd][k].e, pos[k]); oldpt[k] = cq2i_a[sd][k].pt; olddef[k] = cq2i_a[sd][k].def; }
    for (j = 0; j < np; ++j) {   /* the flags to take, the nearest to the base first; the flags held */
        float d;
        if (cq29_points[j].owner == own) { ownd[no++] = j; continue; }
        d = cq29_d2(base, cq29_points[j].p);
        for (i = nt; i > 0 && cq29_d2(base, cq29_points[tgt[i - 1]].p) > d; --i) tgt[i] = tgt[i - 1];
        tgt[i] = j; ++nt;
    }
    cq2i_front[sd] = nt ? tgt[0] : -1;
    for (i = 1; i < no; ++i) for (j = i; j > 0; --j) {   /* held: foes on it first, then the nearest to the front */
        int a = ownd[j - 1], b = ownd[j], fa = cq2i_foes_on(sd, a), fb = cq2i_foes_on(sd, b);
        float da = nt ? cq29_d2(cq29_points[a].p, cq29_points[tgt[0]].p) : 0.0f, db = nt ? cq29_d2(cq29_points[b].p, cq29_points[tgt[0]].p) : 0.0f;
        if (fb > fa || (fb == fa && db < da)) { ownd[j - 1] = b; ownd[j] = a; } else break;
    }
    if (cqpush_on() && cqph_act() != 4 && nt && now - cq44_start >= 40000u) {
        int foe = 0;
        for (j = 0; j < np; ++j) foe += cq29_points[j].owner == -own;
        push = no - foe >= 2 ? 1 : foe - no >= 2 ? -1 : 0;
    }
    if (push != cqpush_was[sd]) {
        cqpush_was[sd] = push;
        if (getenv("TT_VS_CQLOG")) tt_dbg("[CQPUSH] t %u side %d holds %d of %d, men %d: %s\n", now - cq44_start, sd, no, np, n,
            push > 0 ? "ahead, half stay on the flags" : push < 0 ? "cornered, all as one body" : "even");
    }
    dcap = push > 0 ? n / 2 : push < 0 ? n : !nt ? n : cqph_act() == 4 ? (n >= 8 ? 1 : 0) : n >= 4 ? (n * 30 + 50) / 100 : n >= 2 ? 1 : 0;   /* (CQPHASE) the last charge: all but one */
    for (i = 0; i < no; ++i) {
        int f = cq2i_foes_on(sd, ownd[i]), need = f > 0 ? (f >= 3 ? 3 : 2) : (nt && n < 4 ? 0 : 1);
        if (push > 0 && !i && need < 2) need = 2;   /* (CQPUSH) the flag nearest the fight */
        if (push < 0) need = f > 0 ? f + 2 : (!i && n >= 6 ? 1 : 0);   /* (CQPUSH) clear the own flag first, then leave one */
        if (need > dcap - used) need = dcap - used;
        if (need < 0) need = 0;
        qd[ownd[i]] = need; used += need;
    }
    na = n - used; opening = now - cq44_start < 40000u;
    if (nt && na > 0) {
        int wt[CQ_MAXPTS], wsum = 0, given = 0, m = na < 4 ? 1 : nt;
        if (cq7h_on() && !getenv("TT_VS_OLDCQ19B")) {
            int fronts=(na+2)/4; if (fronts<1) fronts=1;
            if (m>fronts) m=fronts;
            opening=1; /* even shares over the contested front */
        }
        if (push < 0) m = 1;   /* (CQPUSH) one flag */
        for (i = 0; i < m; ++i) { wt[i] = opening ? 1 : i == 0 ? 3 : i == 1 ? 2 : 1; wsum += wt[i]; }
        for (i = 0; i < m; ++i) { qa[tgt[i]] = na * wt[i] / wsum; given += qa[tgt[i]]; }
        qa[tgt[0]] += na - given;
        for (i = 1; i < m; ++i) if (qa[tgt[i]] < 2) { qa[tgt[0]] += qa[tgt[i]]; qa[tgt[i]] = 0; }
    }
    for (k = 0; k < n; ++k) {   /* a job that no longer is: free */
        int pt = cq2i_a[sd][k].pt, def = cq2i_a[sd][k].def;
        if (pt >= np || pt < -1) pt = -2;
        else if (pt == -1) pt = -2;   /* the hunters too: a flag under attack may need them */
        else if (def) { if (cq29_points[pt].owner != own || !qd[pt]) pt = -2; }
        else if (cq29_points[pt].owner == own || (!qa[pt] && !(cq2is_on() && now - cq2i_a[sd][k].since < 20000u))) pt = -2;   /* (CQ2IS) */
        cq2i_a[sd][k].pt = (signed char)pt;
        if (pt >= 0) { if (def) ++hd[pt]; else ++ha[pt]; }
    }
    for (j = 0; j < np; ++j) {   /* too many on a job: the farthest freed (an attacker only after his 20 s) */
        int pass;
        for (pass = 0; pass < 2; ++pass) {
            int *h = pass ? ha : hd, q = pass ? qa[j] : qd[j];
            while (h[j] > q) {
                int far = -1; float fd = -1.0f;
                for (k = 0; k < n; ++k) if (cq2i_a[sd][k].pt == j && cq2i_a[sd][k].def == !pass && (!pass || now - cq2i_a[sd][k].since >= 20000u)) {
                    float d = cq29_d2(pos[k], cq29_points[j].p);
                    if (d > fd) { fd = d; far = k; }
                }
                if (far < 0) break;
                cq2i_a[sd][far].pt = -2; --h[j];
            }
        }
    }
    for (i = 0; i < no + nt; ++i) {   /* the jobs short of men, the flags held first: the nearest free man; a flag under attack takes one from a squad of 2+ */
        int def = i < no, j2 = def ? ownd[i] : tgt[i - no], *h = def ? hd : ha, q = def ? qd[j2] : qa[j2], urgent = def && cq2i_foes_on(sd, j2) > 0;
        while (h[j2] < q) {
            int best = -1; float bd = 1e30f;
            for (k = 0; k < n; ++k) {
                int pk = cq2i_a[sd][k].pt; float d;
                if (pk != -2 && !(urgent && pk >= 0 && !cq2i_a[sd][k].def && ha[pk] > 1)) continue;
                d = cq29_d2(pos[k], cq29_points[j2].p);
                if (pk != -2) d = d * 4.0f + 10000.0f;
                if (d < bd) { bd = d; best = k; }
            }
            if (best < 0) break;
            if (cq2i_a[sd][best].pt >= 0) --ha[cq2i_a[sd][best].pt];
            cq2i_a[sd][best].pt = (signed char)j2; cq2i_a[sd][best].def = (signed char)def; ++h[j2];
        }
    }
    for (k = 0; k < n; ++k) if (cq2i_a[sd][k].pt == -2) {   /* the rest: the front flag, or the hunt with all held */
        cq2i_a[sd][k].def = 0; cq2i_a[sd][k].pt = (signed char)(nt ? tgt[0] : -1);
    }
    memset(ha, 0, sizeof ha); memset(hd, 0, sizeof hd);
    for (k = 0; k < n; ++k) {
        int pt = cq2i_a[sd][k].pt;
        if (pt >= 0) { if (cq2i_a[sd][k].def) ++hd[pt]; else ++ha[pt]; } else ++hunt;
        if (pt == oldpt[k] && cq2i_a[sd][k].def == olddef[k]) continue;
        cq2i_a[sd][k].since = now;
        if (oldpt[k] != -2 && (cq2i_lg++ < 150 || getenv("TT_VS_CQLOG")))
            tt_dbg("[CQ2I] t %u side %d %08X at %.1f %.1f: %s %c -> %s %c\n", now - cq44_start, sd, cq2i_a[sd][k].e, pos[k][0], pos[k][1],
                olddef[k] ? "defends" : "takes", oldpt[k] < 0 ? '-' : 'A' + oldpt[k], cq2i_a[sd][k].def ? "defends" : "takes", pt < 0 ? '-' : 'A' + pt);
    }
    for (j = 0; j < np && w < 100; ++j) w += snprintf(s + w, sizeof s - (size_t)w, "%c %d+%d ", 'A' + j, hd[j], ha[j]);
    if (w < 110) snprintf(s + w, sizeof s - (size_t)w, "hunt %d", hunt);
    if (strcmp(s, cq2i_sum[sd]) && (cq2i_lg++ < 400 || getenv("TT_VS_CQLOG")))
        tt_dbg("[CQ2I] t %u side %d men %d front %c%s (defend+take): %s\n", now - cq44_start, sd, n, nt ? 'A' + tgt[0] : '-', opening ? " opening" : "", s);
    memcpy(cq2i_sum[sd], s, sizeof s);
}
/* (CQ2I) his job: the flag (-1 the hunt, -3 none: the old orders); def 1 to hold it; flank 1 when bound for a flag
 * that is not the front one and still 40+ u from it */
static int cq2i_pick(uint32_t e, int sd, uint32_t now, const float *here, int *def, int *flank)
{
    int k, pt;
    *def = *flank = 0;
    if (!cq2i_on() || sd < 0 || sd > 1) return -3;
    if (cqph_held(e)) { *def = 1; return cqph_home(sd); }   /* (CQPHASE) Lurtz by his flag until his act */
    if (cq2i_ep != cq44_start) { cq2i_ep = cq44_start; cq2i_na[0] = cq2i_na[1] = 0; cq2i_planned = 0; cq2i_front[0] = cq2i_front[1] = -1; cq2i_sum[0][0] = cq2i_sum[1][0] = 0; }
    if (!cq2i_planned || now - cq2i_last >= 2000u) { cq2i_planned = 1; cq2i_last = now; cq2i_plan(0, now); cq2i_plan(1, now); }
    for (k = 0; k < cq2i_na[sd] && cq2i_a[sd][k].e != e; ++k) {}
    if (k == cq2i_na[sd] || cq2i_a[sd][k].pt < -1) return -3;
    pt = cq2i_a[sd][k].pt; *def = cq2i_a[sd][k].def;
    if (!*def && pt >= 0 && pt != cq2i_front[sd] && here && cq29_d2(here, cq29_points[pt].p) > 1600.0f) *flank = 1;
    return pt;
}
/* (CQ2IR) a fallen man back by the flag of his side's nearest the front (held 10 s, no foe on it or within 40 u,
 * nearer the front than the base), out of the ring like CQ2R; the players' foes 50+ u from them and unseen.
 * Every spawn was at the base, 150-200 u from the fights */
static int cq2i_spawn(int owner, float *p)
{
    static uint32_t ka; static int lg;
    int sd = owner > 0 ? 1 : 0, np = cq45_npoints(), cand[CQ_MAXPTS], nc = 0, i, j, c, pass, hostile = cq2_owner_hostile(owner);
    uint32_t now = coop_now();
    const float *base = cq29_bases[sd ? 0 : 1], *aim;
    if (!cq2i_on() || getenv("TT_VS_OLDCQ2IR") || !cq2i_planned || cq2i_ep != cq44_start) return 0;
    if (np > CQ_MAXPTS) np = CQ_MAXPTS;
    if (cq2i_front[sd] < 0 || cq2i_front[sd] >= np) return 0;
    aim = cq29_points[cq2i_front[sd]].p;
    for (j = 0; j < np; ++j) {
        float dj;
        if (cq29_points[j].owner != owner || cq2i_foes_on(sd, j) > 0 || now - cq45_owned[j] < 10000u) continue;
        dj = cq29_d2(cq29_points[j].p, aim);
        if (dj >= 0.64f * cq29_d2(base, aim)) continue;
        for (i = 0; i < coop_nchars; ++i) if (cq_soldier(coop_chars[i], !sd)) {
            float f[3]; sv26_xyz26(coop_chars[i], f);
            if (cq29_d2(f, cq29_points[j].p) < 1600.0f) break;
        }
        if (i < coop_nchars) continue;
        for (i = nc; i > 0 && cq29_d2(cq29_points[cand[i - 1]].p, aim) > dj; --i) cand[i] = cand[i - 1];
        cand[i] = j; ++nc;
    }
    for (c = 0; c < nc; ++c) for (pass = 0; pass < (hostile ? 1 : 2); ++pass) {
        const float *from = cq29_points[cand[c]].p;
        for (j = 0; j < 24; ++j) {
            float a = (float)(ka + (uint32_t)j) * 2.39996f, r = cq29_radius + 4.0f + (float)((ka + (uint32_t)j) % 5u) * 2.0f,
                top = from[2] + 6.0f, bottom = from[2] - 6.0f, f;
            p[0] = from[0] + r * cosf(a); p[1] = from[1] + r * sinf(a);
            f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            p[2] = top + (bottom - top) * f + 0.05f;
            if (vs_union_walk(p[0], p[1]) != 1 || fabsf(p[2] - from[2]) > 3.0f) continue;
            if ((hostile || pass == 0) && !cq2_spawn_fit(p, 1)) continue;
            if (!rsok(1, "flag spawn", p)) continue;   /* (RESPAWNOK) */
            ka += (uint32_t)j + 1u;
            if (lg++ < 60 || getenv("TT_VS_CQLOG")) tt_dbg("[CQ2IR] t %u spawn owner %d by its flag %c (front %c): %.1f %.1f %.1f, %.0f u from a player\n",
                now - cq44_start, owner, 'A' + cand[c], 'A' + cq2i_front[sd], p[0], p[1], p[2], cq2_player_d(p));
            return 1;
        }
    }
    return 0;
}

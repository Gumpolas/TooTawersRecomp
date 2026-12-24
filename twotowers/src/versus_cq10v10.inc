/* (CQ10V10) bigger battles where they fit (RESTO, phase 3). Conquest's waves bring the fallen back at one a second while
 * a wave is open (2 s of every 10 s), so at most 2 a side a wave: on the Hornburg's yard (11) Isengard started 10 and
 * stood at 2-4 for most of the match (rs_wd1_cqr11: [CQ46] census 2-4, dead ones "ready" in [G7R] for 20+ s), and the
 * Rohan allies were capped at the 7 alive at the start of a roster of 10. Here, on the yard and Amon Hen (4) -- and on the
 * Deeping Wall (9) only with TT_VS_CQ10V10WALL=1, an experiment: its necks are 5-8 u --:
 *   + a wave takes back by pressure: up to 2 when 1-2 are missing, 3 when 3-5, 4 when 6 or more (2 in one call at most);
 *   + the yard's (and the Wall experiment's) ally cap is the side's preset (10, or TT_VS_CQ10V10N) within its roster;
 *   + the Wall experiment keeps 10 orcs (the army cut, twotowers_manual.c vs_cq_army_cut).
 * Amon Hen's sizes stay the Versus menu's "Army" (10/15). The Breached Wall (10) is untouched: its narrow default stays.
 * TT_VS_CQARMY / TT_VS_CQALLIES / TT_VS_CQACAP still win where they apply. TT_VS_OLDCQ10V10=1: as before. Log [CQ10V10]. */
static int cq10v10_on(void)
{
    unsigned l = MEM32(0x1BB2A4u);
    if (getenv("TT_VS_OLDCQ10V10") || !cq43_solo()) return 0;
    return l == 11u || l == 4u || (l == 9u && getenv("TT_VS_CQ10V10WALL"));
}
static int cq10v10_preset(void)
{
    const char *s = getenv("TT_VS_CQ10V10N"); int v = s ? atoi(s) : 10;
    return v < 4 ? 4 : v > 15 ? 15 : v;
}
static uint32_t cqv_wave_id[2] = { ~0u, ~0u };
static int cqv_wave_q[2] = { 4, 4 }, cqv_wave_n[2], cqv_alive[2] = { -1, -1 }, cqv_cap[2], cqv_max[2], cqv_burst_n[2];
static unsigned cqv_samples, cqv_seven[2], cqv_waves[2], cqv_admitted[2], cqv_level = ~0u;
static uint32_t cqv_census_t;
static uint32_t cqv_id(int side, uint32_t now) { return cqw_on() ? cqw_id(side, now) : now / 10000u; }
static int cqv_quota(int deficit) { return deficit >= 6 ? 4 : deficit >= 3 ? 3 : 2; }
static void cqv_reset_level(void)
{
    if (cqv_level == coop_level_n) return;
    cqv_level = coop_level_n;
    cqv_wave_id[0] = cqv_wave_id[1] = ~0u; cqv_wave_n[0] = cqv_wave_n[1] = 0;
    cqv_alive[0] = cqv_alive[1] = -1; cqv_cap[0] = cqv_cap[1] = cqv_max[0] = cqv_max[1] = 0;
    cqv_samples = cqv_seven[0] = cqv_seven[1] = cqv_waves[0] = cqv_waves[1] = cqv_admitted[0] = cqv_admitted[1] = 0;
    cqv_burst_n[0] = cqv_burst_n[1] = 0; cqv_census_t = 0;
}
/* one taken back (side as cq_soldier's: 0 Isengard, 1 Rohan); in_call = how many this call has taken so far, this one
 * included. 1: the caller may take another in the same call */
static int cq10v10_more(int side, int alive, int cap, int in_call, uint32_t now)
{
    uint32_t id; int deficit, quota;
    if (!cq10v10_on()) return 0;
    cqv_reset_level();
    id = cqv_id(side, now);
    if (id != cqv_wave_id[side]) { cqv_wave_id[side] = id; cqv_wave_n[side] = 0; ++cqv_waves[side]; }
    ++cqv_wave_n[side]; ++cqv_admitted[side];
    deficit = cap - alive; quota = cqv_quota(deficit + cqv_wave_n[side]); cqv_wave_q[side] = quota;   /* the wave's quota from its start's deficit */
    if (in_call >= 2 || cqv_wave_n[side] >= quota || alive >= cap) return 0;
    ++cqv_burst_n[side];
    tt_dbg("[CQ10V10] t %u side %d burst: wave %u taken %d quota %d alive %d cap %d\n", now, side, id, cqv_wave_n[side], quota, alive, cap);
    return 1;
}
/* may a wave still take one more (the old rule took one a call; the quota is checked here for the first of a call too) */
static int cq10v10_open(int side, uint32_t now)
{
    if (!cq10v10_on()) return 1;
    cqv_reset_level();
    if (cqv_id(side, now) != cqv_wave_id[side]) return 1;
    return cqv_wave_n[side] < cqv_wave_q[side];
}
static void cq10v10_census(int side, int alive, int cap, uint32_t now)
{
    if (!cq10v10_on()) return;
    cqv_reset_level();
    cqv_alive[side] = alive; cqv_cap[side] = cap;
    if (alive > cqv_max[side]) cqv_max[side] = alive;
    if (side != 0 || cqv_alive[1] < 0) return;
    if (!cqv_census_t) cqv_census_t = now;
    if (now - cqv_census_t < 5000u) return;
    cqv_census_t = now; ++cqv_samples;
    if (cqv_alive[0] >= 7) ++cqv_seven[0];
    if (cqv_alive[1] >= 7) ++cqv_seven[1];
    tt_dbg("[CQ10V10] census t %u level %u alive v %d/%d h %d/%d max v %d h %d at_7 v %u h %u of %u waves v %u h %u taken v %u h %u bursts v %d h %d tickets v %d h %d\n",
        now, MEM32(0x1BB2A4u), cqv_alive[0], cqv_cap[0], cqv_alive[1], cqv_cap[1], cqv_max[0], cqv_max[1],
        cqv_seven[0], cqv_seven[1], cqv_samples, cqv_waves[0], cqv_waves[1], cqv_admitted[0], cqv_admitted[1],
        cqv_burst_n[0], cqv_burst_n[1], cq29_tickets[1], cq29_tickets[0]);
}
/* the yard's ally cap: the preset within the roster (the men not alive at the start come in as reinforcements) */
static int cq10v10_ally_cap(int cap, int roster)
{
    unsigned l = MEM32(0x1BB2A4u); int want;
    if (!cq10v10_on() || getenv("TT_VS_CQACAP") || l == 4u) return cap;
    want = cq10v10_preset(); if (want > roster) want = roster;
    if (want > cap) { tt_dbg("[CQ10V10] level %u ally cap %d -> %d (roster %d)\n", l, cap, want, roster); return want; }
    return cap;
}

/* (RESPAWNOK, 2026-12-22) the one last question every site of Survival and Conquest is asked before an actor is put there: is it
 * floor a hero can reach, and does a body fit. Until now each chooser had its own tests and none asked the heroes' floor of the
 * Blender export (versus_zona.inc, only the pulls did) nor for room round the body: soldiers and orcs came up past the map's
 * edge, on ledges and with half the body in a wall. Not asked here: distance, sight, occupation, side (each chooser's own).
 *   - the heroes' floor: zona_check 0 or no data (-1), or a hero there;
 *   - room: 8 rays of 1.2 u at 1.5 u of height, and 5 u free above.
 * The floor is never given up. The room is, when a mode has had no site for 8 s (a wave must not hang on it).
 * TT_VS_OLDRESPAWNOK=1: as before. Log [RESPAWNOK] */
static int rsok_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDRESPAWNOK"); tt_dbg("[RESPAWNOK] %s\n", v ? "on: every site needs the heroes' floor and room for a body" : "off (TT_VS_OLDRESPAWNOK)"); } return v; }
static unsigned rsok_n[2], rsok_zone[2], rsok_room[2], rsok_given[2]; static uint32_t rsok_since[2], rsok_last[2];
/* 0 fits, 1 a wall by him, 2 a roof on him */
static int rsok_room_at(const float *p)
{
    static const float d[8][2] = { { 1.2f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 1.2f }, { 0.0f, -1.2f }, { 0.85f, 0.85f }, { -0.85f, 0.85f }, { 0.85f, -0.85f }, { -0.85f, -0.85f } };
    int k; float f;
    for (k = 0; k < 8; k++) { f = vs_ray(p[0], p[1], p[2] + 1.5f, p[0] + d[k][0], p[1] + d[k][1], p[2] + 1.5f); if (f >= 0.0f && f < 1.0f) return 1; }
    f = vs_ray(p[0], p[1], p[2] + 0.5f, p[0], p[1], p[2] + 5.0f);
    return f >= 0.0f && f < 1.0f ? 2 : 0;
}
static int rsok(int cq, const char *what, const float *p)
{
    static const char *why[] = { "", "off the heroes' floor", "under the floor", "over the floor" }; int z, r; uint32_t now;
    if (!rsok_on()) return 1;
    cq = cq != 0; now = coop_now() | 1u;
    if (rsok_last[cq] && now - rsok_last[cq] > 20000u) rsok_since[cq] = 0;   /* (nobody asked for a while: not a drought) */
    rsok_last[cq] = now;
    z = zona_check(p[0], p[1], p[2]);
    if (z > 0 && !zona_hero_near(p[0], p[1], p[2])) {
        ++rsok_zone[cq]; if (!rsok_since[cq]) rsok_since[cq] = now;
        if (rsok_zone[cq] <= 40u || rsok_zone[cq] % 200u == 0) tt_dbg("[RESPAWNOK] t %u %s %.1f %.1f %.1f refused: %s (%u ok, %u off the floor, %u no room, %u given)\n",
            now, what, p[0], p[1], p[2], why[z & 3], rsok_n[cq], rsok_zone[cq], rsok_room[cq], rsok_given[cq]);
        return 0;
    }
    r = rsok_room_at(p);
    if (r) {
        if (rsok_since[cq] && now - rsok_since[cq] > 8000u) { ++rsok_given[cq];
            if (rsok_given[cq] <= 40u) tt_dbg("[RESPAWNOK] t %u %s %.1f %.1f %.1f taken without room (%s): no site for %u ms\n", now, what, p[0], p[1], p[2], r == 1 ? "a wall" : "a roof", now - rsok_since[cq]);
            rsok_since[cq] = 0; return 1; }
        ++rsok_room[cq]; if (!rsok_since[cq]) rsok_since[cq] = now;
        if (rsok_room[cq] <= 40u || rsok_room[cq] % 200u == 0) tt_dbg("[RESPAWNOK] t %u %s %.1f %.1f %.1f refused: %s (%u ok, %u off the floor, %u no room, %u given)\n",
            now, what, p[0], p[1], p[2], r == 1 ? "a wall within 1.2 u" : "a roof within 5 u", rsok_n[cq], rsok_zone[cq], rsok_room[cq], rsok_given[cq]);
        return 0;
    }
    rsok_since[cq] = 0;
    if (++rsok_n[cq] % 100u == 0) tt_dbg("[RESPAWNOK] t %u %s: %u ok, %u off the floor, %u no room, %u given\n", now, cq ? "CQ" : "SV", rsok_n[cq], rsok_zone[cq], rsok_room[cq], rsok_given[cq]);
    return 1;
}

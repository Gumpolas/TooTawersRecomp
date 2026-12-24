/* (ZONA, 2026-12-21) where a hero can be, from the Blender collision export (versus_zona_data.h, bake_oob.py).
 * The playtest of jefes31: "los enemigos y aliados pasan por zonas en las que el jugador no tiene permitido pasar como esquinas
 * del mapa y tambien volando y debajo del suelo" (Survival and Conquest). The game's ray misses floors on Amon Hen (SVGRZ keeps
 * those orcs as they are) and the pathmap union holds the campaign's climbers' and scripts' cells, so neither tells where a hero
 * can walk. The Blender export does: its floor, flood-filled from the heroes' starts, the flags and the Survival seeds (2 u
 * cells), with the lowest/highest floor of every 4 u block. Cells a hero has stood on this level count too (doors, bridges,
 * ladders: not in the static collision).
 *   zona_check: 0 inside, 1 off the heroes' floor, 2 under it (4.5 u), 3 over it (6 u); -1 no data (another map).
 *   zona_reject: a place our code would put an actor (the pulls and slides): 1 = not there.
 *   zona_guard: an actor of the mode that was inside and is out 0.9 s (over: 1.5 s; a hero within 6 u at his height: never) goes
 *   back to where he stood inside about a second before; the third time in 20 s the caller sends him away (SV: parked, CQ: put
 *   on his lane). Log tag [ZONA]. TT_VS_OLDZONA=1: all off */
#include "versus_zona_data.h"
static int zona_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDZONA"); return v; }
/* (ZONA2, jefes33) from jefes32's playtest log: two cells of slack, falls only below 30 u, and no put-back to a spot more than
 * 16 u away (a soldier the game moved, a respawn, a rescue: one went back 263 u). TT_VS_OLDZONA2=1: as jefes32 */
static int zona2_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDZONA2"); tt_dbg("[ZONA2] %s\n", v ? "on" : "off (TT_VS_OLDZONA2)"); } return v; }
/* (ZONA3) zona_guard kept each fighter in slot (e >> 4) & 127 of 128: two fighters on one slot wiped each other's
 * record every frame (good_t 0 = "never inside lately"), so neither was ever put back -- with 60 fighters about a third of them
 * had no guard at all. Now 256 slots, open addressing, a slot unseen for 30 s taken again. TT_VS_OLDZONA3=1: as jefes33 */
static unsigned zona3_n;
static int zona3_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDZONA3"); tt_dbg("[ZONA3] %s\n", v ? "on" : "off (TT_VS_OLDZONA3)"); } return v; }
static unsigned char *zona_learn; static int zona_learn_w, zona_learn_h; static unsigned zona_puts, zona_sends, zona_rejects;
static const oob_map_t *zona_map(void)
{
    static unsigned lv = ~0u; static const oob_map_t *m;
    extern uint32_t tt_vs_level_index(void);
    if (lv != coop_level_n) {
        int li = (int)tt_vs_level_index(), k;
        lv = coop_level_n; m = NULL;
        for (k = 0; k < (int)(sizeof oob_maps / sizeof oob_maps[0]); ++k) if (oob_maps[k].level == li) m = &oob_maps[k];
        free(zona_learn); zona_learn = NULL; zona_learn_w = zona_learn_h = 0;
        if (m) { zona_learn = (unsigned char *)calloc((size_t)(m->w * m->h + 7) / 8, 1); zona_learn_w = m->w; zona_learn_h = m->h; }
        tt_dbg("[ZONA] level %d: %s\n", li, m ? "the heroes' floor known" : "no data, off");
    }
    return m;
}
static int zona_bit(const oob_map_t *m, int i, int j)
{
    int b;
    if (i < 0 || j < 0 || i >= m->w || j >= m->h) return 0;
    b = j * m->w + i;
    return ((m->bits[b >> 3] >> (b & 7)) & 1) || (zona_learn && zona_learn_w == m->w && ((zona_learn[b >> 3] >> (b & 7)) & 1));
}
static void zona_learn_heroes(void)   /* the cells the heroes stand on (alive, on the floor: not in a jump) */
{
    const oob_map_t *m = zona_map(); int h;
    if (!m || !zona_learn) return;
    for (h = 0; h < vs_nslots(); h++) {
        uint32_t a = vs_actor(h); int i, j, b;
        if (a < 0x10000u || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        i = (int)floorf((MEMF(a + 0xF0) - m->x0) * 0.5f); j = (int)floorf((MEMF(a + 0xF4) - m->y0) * 0.5f);
        if (i < 0 || j < 0 || i >= m->w || j >= m->h) continue;
        b = j * m->w + i; zona_learn[b >> 3] |= (unsigned char)(1u << (b & 7));
    }
}
static int zona_check(float x, float y, float z)
{
    const oob_map_t *m = zona_map(); int i, j, bi, bj, a, b, zw, zh, lo = 999, hi = -999, in = 0;
    if (!m) return -1;
    i = (int)floorf((x - m->x0) * 0.5f); j = (int)floorf((y - m->y0) * 0.5f);
    { int sl = zona2_on() ? 2 : 1;   /* (ZONA2: two cells of slack, the edge of the export is ragged: jefes32's [ZONA] put back orcs 5 u from the floor) */
      for (a = -sl; a <= sl && !in; ++a) for (b = -sl; b <= sl && !in; ++b) if (abs(a) + abs(b) <= sl) in = zona_bit(m, i + a, j + b); }
    if (!in) return 1;
    zw = (m->w + 1) / 2; zh = (m->h + 1) / 2; bi = i >> 1; bj = j >> 1;
    for (a = -1; a <= 1; ++a) for (b = -1; b <= 1; ++b) {
        int u = bi + a, v = bj + b; unsigned l, hh;
        if (u < 0 || v < 0 || u >= zw || v >= zh) continue;
        l = m->zlo[v * zw + u]; hh = m->zhi[v * zw + u];
        if (l == 255u) continue;
        if ((int)l < lo) lo = (int)l;
        if ((int)hh > hi) hi = (int)hh;
    }
    if (lo == 999) return 0;
    if (z < (float)(m->zbase + lo) - (zona2_on() ? 30.0f : 12.0f)) return 2;   /* ZONA2: Amon Hen's villain base is 15 u under the export: only the true falls (to -90) */
    if (z > (float)(m->zbase + hi) + 10.0f) return 3;
    return 0;
}
static int zona_hero_near(float x, float y, float z)   /* a hero within 6 u at that height: he is there, so it is floor */
{
    int h;
    for (h = 0; h < vs_nslots(); h++) {
        uint32_t a = vs_actor(h); float dx, dy;
        if (a < 0x10000u || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - x; dy = MEMF(a + 0xF4) - y;
        if (dx * dx + dy * dy < 36.0f && fabsf(MEMF(a + 0xF8) - z) < 2.5f) return 1;
    }
    return 0;
}
static int zona_reject(float x, float y, float z)
{
    int r;
    if (!zona_on()) return 0;
    r = zona_check(x, y, z);
    if (r <= 0 || zona_hero_near(x, y, z)) return 0;
    if (zona_rejects++ < 40u || !(zona_rejects % 500u)) tt_dbg("[ZONA] t %u not put at %.1f %.1f %.1f: %s (%u so far)\n", coop_now(), x, y, z,
        r == 1 ? "off the heroes' floor" : r == 2 ? "under the floor" : "over the floor", zona_rejects);
    return 1;
}
static int zona_guard(uint32_t e, const float *p, uint32_t now, const char *mode)   /* 0 as he is, 1 put back, 2 put back the third time (send him away) */
{
    static struct { uint32_t e, bad_t, good_t, mark_t, strike_t, seen_t; float g[3], g1[3]; int n; } t[256];
    int k, why;
    if (!zona_on() || e < 0x10000u || !zona_map()) return 0;
    if (zona3_on()) {   /* (ZONA3) open table: the first slot of his chain holding him, else an empty or forgotten one */
        unsigned h = ((e >> 4) ^ (e >> 12)) & 255u, q; int fk = -1, ok = -1; uint32_t oa = 0;
        k = -1;
        for (q = 0; q < 256u; ++q) { int s = (int)((h + q) & 255u);
            if (t[s].e == e) { k = s; break; }
            if (!t[s].e) { if (fk < 0) fk = s; break; }   /* (slots are never emptied: he is not past an empty one) */
            if (fk < 0 && now - t[s].seen_t > 30000u) fk = s;
            if (now - t[s].seen_t >= oa) { oa = now - t[s].seen_t; ok = s; } }
        if (k < 0) { k = fk >= 0 ? fk : ok >= 0 ? ok : (int)h; memset(&t[k], 0, sizeof t[k]); t[k].e = e;
            if (zona3_n++ < 20u || !(zona3_n % 500u)) tt_dbg("[ZONA3] t %u %s e %08X gets guard slot %d (%u so far)\n", now, mode, e, k, zona3_n); }
        t[k].seen_t = now | 1u;
    } else {
    k = (int)((e >> 4) & 127u);
    if (t[k].e != e) { memset(&t[k], 0, sizeof t[k]); t[k].e = e; }
    }
    why = zona_check(p[0], p[1], p[2]);
    if (why <= 0) {   /* inside: the spot a second ago is where he goes back to */
        if (!t[k].mark_t || now - t[k].mark_t >= 800u) { memcpy(t[k].g, t[k].mark_t ? t[k].g1 : p, sizeof t[k].g); memcpy(t[k].g1, p, sizeof t[k].g1); t[k].mark_t = now | 1u; }
        t[k].good_t = now | 1u; t[k].bad_t = 0; return 0;
    }
    if (zona_hero_near(p[0], p[1], p[2])) { t[k].bad_t = 0; return 0; }
    if (!t[k].good_t || now - t[k].good_t > 20000u) { t[k].bad_t = 0; return 0; }   /* (never inside lately: coming in from his spawn, not ours) */
    if (zona2_on()) {   /* (ZONA2: the spot is far: he was moved, not walking out: forget it) */
        float dx = p[0] - t[k].g[0], dy = p[1] - t[k].g[1];
        if (dx * dx + dy * dy > 256.0f) {
            static unsigned lg2; if (lg2++ < 40u) tt_dbg("[ZONA2] t %u %s e %08X at %.1f %.1f %.1f: his last spot inside is %.0f u away, moved: not put back\n",
                now, mode, e, p[0], p[1], p[2], sqrtf(dx * dx + dy * dy));
            t[k].good_t = 0; t[k].bad_t = 0; t[k].mark_t = 0; return 0;
        }
    }
    if (!t[k].bad_t) { t[k].bad_t = now | 1u; return 0; }
    if (now - t[k].bad_t < (why == 3 ? 1500u : 900u)) return 0;
    if (now - t[k].strike_t > 20000u) t[k].n = 0;
    ++t[k].n; t[k].strike_t = now | 1u; t[k].bad_t = 0;
    { extern void tt_vs_set_pm(uint32_t a, float x, float y);
      sv_settle_at(e, t[k].g[0], t[k].g[1], t[k].g[2]); MEMF(e + 0xF0) = t[k].g[0]; MEMF(e + 0xF4) = t[k].g[1]; MEMF(e + 0xF8) = t[k].g[2];
      tt_vs_set_pm(e, t[k].g[0], t[k].g[1]); }
    if (t[k].n >= 3) ++zona_sends; else ++zona_puts;
    { static unsigned lg; if (lg++ < 120u || !(lg % 200u)) tt_dbg("[ZONA] t %u %s e %08X at %.1f %.1f %.1f %s: back to %.1f %.1f %.1f (%d in 20 s%s; %u put back, %u sent away)\n",
        now, mode, e, p[0], p[1], p[2], why == 1 ? "off the heroes' floor" : why == 2 ? "under the floor" : "over the floor",
        t[k].g[0], t[k].g[1], t[k].g[2], t[k].n, t[k].n >= 3 ? ", sent away" : "", zona_puts, zona_sends); }
    if (t[k].n >= 3) { t[k].n = 0; t[k].good_t = 0; return 2; }
    return 1;
}

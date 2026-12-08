/* (The128ReBits v2, B19) Survival: P1 and P2 together against the level's own orcs (vs_keep_enemy keeps them all, up to
 * TT_VS_SURVN (8)), wave on wave; at most 4 + N standing at once. Wave N: 4 + 3N kills. The slain get up again far from the heroes (the level's own points)
 * while kills are still wanted, sooner each wave; more health each wave (+20 %), harder blows (50 + 10N).
 * So that no two games are alike, each wave is drawn from a few kinds (the first plain, every fifth the captains'):
 *   THE HORDE (more of them, weaker, back sooner), BRUTES (fewer, much tougher), BERSERKERS (harder blows, back sooner),
 *   AMBUSH (they get up close by), THE HUNT (elite orcs among them: twice the health and more, harder blows, a reward when slain).
 * From the third wave any orc may get up an elite. Between waves, by chance, a boon for the wave (40 arrows, half damage,
 * kills heal, a quick revive, weaker orcs). A slain orc now and then leaves a reward, as the game's mechanics allow: the
 * arrows full, health, the fallen one up, or WRATH (10 s: every orc falls at a blow). Eight kills without a hit: health.
 * A fallen hero stays down till the wave ends -- or till the other stands by him 3 s. Both down: the end, the waves
 * survived and the best on record ([Versus] survival_best).
 * No friendly fire: the heroes' blows, shots and kicks on each other do nothing (tt_vs_hit_by_foe, the judged hits).
 * TT_VS_SURVIVAL=1 a test run in the mode; TT_VS_SVWAVE the first wave; TT_VS_SVLOG more lines.
 * (B20) The slain got up idle (a playtest: "the second wave, nothing comes"): the game's death had marked them for their
 * spawner's pool (+0x3B8) and put them to sleep (+0x110 bits 0x1000 and 0x8000 off: the records of the same orc before his
 * death and after, compared) -- both undone now. No countdown after the first wave. Each wave somewhere else on the map
 * (the heroes taken to another of the level's points, the orcs about them; TT_VS_SVSTAY: where they are). Alone (the
 * menu's Solo, [Versus] survival_solo, TT_VS_SVSOLO=1): P2 out of the game. The first wave from the menu ([Versus]
 * survival_start: 1, 5, 10, 15, 20). TT_VS_OLD20=1: as in B19. */
extern int tt_vs_survival(void);
extern int tt_vs_sv_solo(void), tt_vs_sv_start(void);
static void vs_show(uint32_t h, int on);
static int sv_old20(void) { const char *e = getenv("TT_VS_OLD20"); return e && atoi(e) == 1; }
extern int tt_vs_random_spot(float *p, uint32_t seed);
extern int tt_vs_surv_best(int waves);   /* (options.c) the best on record before; a better one kept */
static void vs_res_line(int *n, uint32_t tmpl, int x, int y, int w, const char *t, uint32_t col);
static void sv_spot_add(uint32_t e);
static void sv_spot_add_pt(const float *q);
#define SV_MAXF 128   /* (C34H) was 48: the horde */
int tt_sv_horde(void); int tt_sv_horde_clone(uint32_t e);   /* (C34H) twotowers_manual.c */

/* B26: all decisions below share the run's latched policy. */
static int sv26_on(void);
static int sv26_zone(const float *p);
static int sv26_open_point(const float *p);
static int sv26_enemy_point26(const float *p);
static int sv26_active(uint32_t e);
static int sv26_count(void);
static int sv26_cap(void);
static int sv26_option26(const char *key, int def, int lo, int hi);
static int sv26_gate26(void);
static int sv26_checkpoint26(void);
static int sv26_credit(uint32_t e);
static void sv26_reset(void);
static void sv26_round26(int fresh);
static void sv26_hit26(int w);
static void sv26_invalidate26(int w);
static void sv26_place(int zone, int heal);
static void sv26_tick(uint32_t now);
static int vs_bad_npc_ground(const float *p, int check_cell);
static void sv26_wall(void);
static void sv26_complete(void);
static void sv30_reset(void);
static void sv26_hud(char *t, size_t n);
static int sv26_seen(const float *p);
static int sv26_sound(uint32_t e, const float *p);
static float sv26_distance(const float *p, int w);

enum { SVM_PLAIN, SVM_HORDE, SVM_BRUTES, SVM_FURY, SVM_AMBUSH, SVM_HUNT, SVM_CAPTAINS, SVM_HOLD };
enum { SVB_NONE, SVB_QUIVER, SVB_IRON, SVB_LEECH, SVB_SWIFT, SVB_WEAK };
static const char *const sv_mod_name[8] = { "", "THE HORDE", "BRUTES", "BERSERKERS", "AMBUSH", "THE HUNT", "CAPTAINS", "HOLD THE GROUND" };
static const char *const sv_mod_desc[8] = { "", "more of them, weaker", "fewer, much tougher", "they hit harder", "they get up close by", "elite orcs among them", "every orc a captain", "stay within 6 units for 30 seconds" };
/* (B23) each said plainly (a playtest: "I don't know what the boons and the drawbacks do"); the short names stay on the wave's line */
static const char *const sv_mod_says[8] = { "", "THE HORDE: MORE ORCS, BUT WEAKER", "BRUTES: FEWER ORCS, BUT TOUGHER", "BERSERKERS: ORCS HIT 1.5X HARDER",
    "AMBUSH: ORCS RISE CLOSE BY", "THE HUNT: MORE ELITE ORCS", "CAPTAINS: EVERY ORC IS AN ELITE", "HOLD THE GROUND: 30 S INSIDE THE CIRCLE" };
static const char *const sv_boon_says[6] = { "", "BOON - FULL QUIVER: 40 ARROWS", "BOON - IRON SKIN: HALF DAMAGE", "BOON - BLOODLUST: KILLS HEAL YOU",
    "BOON - QUICK HANDS: REVIVE IN 1 S", "BOON - BROKEN SPEARS: WEAKER ORCS" };
static const char *const sv_boon_short[6] = { "", "FULL QUIVER", "IRON SKIN", "BLOODLUST", "QUICK HANDS", "BROKEN SPEARS" };
static const char *const sv_mod_short[8] = { "", "HORDE", "BRUTES", "BERSERK", "AMBUSH", "HUNT", "CAPTAINS", "HOLD" };   /* (B23) the HUD line's end */
static const char *const sv_boon_name[6] = { "", "FULL QUIVER: 40 ARROWS", "IRON SKIN: HALF DAMAGE", "BLOODLUST: KILLS HEAL", "QUICK HANDS: FAST REVIVE", "BROKEN SPEARS: WEAKER ORCS" };
/* (F10P) the same in Spanish, and the pick between the two */
static const char *const sv_mod_says_es[8] = { "", "LA HORDA: MAS ORCOS, PERO MAS DEBILES", "BRUTOS: MENOS ORCOS, PERO MAS DUROS", "BERSERKERS: LOS ORCOS PEGAN 1,5X MAS",
    "EMBOSCADA: LOS ORCOS SURGEN CERCA", "LA CACERIA: MAS ORCOS DE ELITE", "CAPITANES: TODOS LOS ORCOS SON ELITE", "RESISTE: 30 S DENTRO DEL CIRCULO" };
static const char *const sv_boon_says_es[6] = { "", "DON - CARCAJ LLENO: 40 FLECHAS", "DON - PIEL DE HIERRO: MITAD DE DANO", "DON - SED DE SANGRE: MATAR TE CURA",
    "DON - MANOS RAPIDAS: REANIMA EN 1 S", "DON - LANZAS ROTAS: ORCOS MAS DEBILES" };
static const char *const sv_boon_short_es[6] = { "", "CARCAJ LLENO", "PIEL DE HIERRO", "SED DE SANGRE", "MANOS RAPIDAS", "LANZAS ROTAS" };
static const char *const sv_mod_short_es[8] = { "", "HORDA", "BRUTOS", "BERSERK", "EMBOSCADA", "CACERIA", "CAPITANES", "RESISTE" };
static const char *sv10p(const char *en, const char *es) { return getenv("TT_VS_OLDF10P") ? en : tt_mode_text(en, es); }
static struct { uint32_t e, dead_t, far_t; int32_t hp0, last_hp; int elite; uint32_t stall_t, st, pose; float sx, sy; } sv_f[SV_MAXF]; static int sv_nf; static unsigned sv_lv = ~0u;
static int sv_base, sv_wave, sv_kills, sv_need, sv_pk[2], sv_elk[2], sv_revs[2], sv_streak[2], sv_bstreak[2], sv_mod, sv_boon, sv_lastmod = -1, sv_over, sv_best;
enum { SVU_TOUGH, SVU_LEECH, SVU_ARCHER, SVU_QUICK };
static int sv_up[2][4];
static uint32_t sv_fury_until, sv_double_until;
static int sv_fury_who, sv_double_who;
static unsigned sv_fury_damage, sv_double_extra;
static int sv_cleared(void) { return sv_wave - 1 > sv_base ? sv_wave - 1 : 0; }   /* (B20) the last wave cleared; none: 0 */
static int sv_far_ok, sv_last_ok; static uint32_t sv_far_t; static float sv_last[2];
/* (The128ReBits v2, B21) Something happening in the wave now and then, as the lore has it (from the second wave; at most
 * three a wave, one at a time, 18-35 s in and 30-50 s apart; now and then nothing):
 *   A PATROL heard the fighting -- 25 s: more of them, getting up close by at once;
 *   A NAZGUL CRIES overhead -- 12 s: dread, their blows half again as hard (the Shadow's side: the traitors quail, half);
 *   A VOLLEY from archers off the field -- 3 s to move: the one who stands still loses a fifth of his health;
 *   THE BANNER-BEARER -- an orc marked (!): slain in 25 s, full health, 40 arrows and 6 s of WRATH; else he brings a patrol;
 *   A CACHE on the ground, marked (V) -- athelas (in Fangorn ent-draught; the Shadow's: orc-draught): reached in 30 s,
 *   health for both and the fallen one up.
 * The Shadow's side (P1 a villain): the level's orcs have turned on their master -- Mordor's on the White Hand, Isengard's
 * on the Eye (the quarrel of Ugluk's and Grishnakh's); the archers are Lorien's elves. Past wave 20 health, blows and the
 * kills wanted grow slower (the first wave may be 50). TT_VS_SVEV=k the event each time (1-5), TT_VS_SVEVT the first one's
 * time (ms), TT_VS_SVSIDE the side (0, 1 Isengard, 2 Mordor), TT_VS_SVCACHED the cache that far from P1 (a test).
 * TT_VS_OLD21=1: as in B20. */
enum { SVE_NONE, SVE_PATROL, SVE_DREAD, SVE_VOLLEY, SVE_BANNER, SVE_CACHE };
extern int tt_vs_sv_side(void);
static int sv_old21(void) { const char *e = getenv("TT_VS_OLD21"); return sv_old20() || (e && atoi(e) == 1); }
/* (B22) the whole map (no arena profile), a new wave anywhere on it, and lives: a fall with no one to stand by you spends one,
 * up again at a random point of the map. TT_VS_OLD22=1: as in B21; TT_VS_SVARENA=1: the arena kept; TT_VS_SVLIVES: how many (2) */
static int sv_old22(void) { const char *e = getenv("TT_VS_OLD22"); return sv_old21() || (e && atoi(e) == 1); }
int tt_vs_sv_whole(void) { return tt_vs_survival() && !sv_old22() && !getenv("TT_VS_SVARENA"); }
/* (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most;
 * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 */
static int sv_old23(void) { const char *e = getenv("TT_VS_OLD23"); return sv_old22() || (e && atoi(e) == 1); }
static int sv_old24(void) { const char *e = getenv("TT_VS_OLD24"); return sv_old23() || (e && atoi(e) == 1); }
/* (B25) leave all earlier opt-outs intact, including their historical behaviour. */
static int sv_old25(void) { const char *e = getenv("TT_VS_OLD25"); return sv_old24() || (e && atoi(e) == 1); }
static int sv_oldhunt25(void) { const char *e = getenv("TT_VS_SVOLDHUNT"); return sv_old25() || (e && atoi(e) == 1); }
static int sv_move25(void) { const char *e = getenv("TT_VS_SVMOVE"); return !sv26_on() && (sv_old25() || (e && atoi(e) == 1)); }
static struct { uint32_t e, c, hero, t; float distance; uint32_t keep, oe, ot, bt; float od; uint32_t pend; } sv_chase25[SV_MAXF];
static unsigned sv_keeps25, sv_wakes25, sv_moves25, sv_blows25, sv_exits25;   /* (B25) 0x53F20 again on near orcs whose A0 the game cleared */
static uint32_t sv_fetch_t25; static int sv_fetch_cursor25;
/* B25 events: indices 0..6 retain their old meaning; HOLD is 7. */
#include "../../xboxrecomp-0.12.0/src/apu/apu.h"
static int sv_event25, sv_batches25, sv_hold_in25, sv_hold_prev25;
static uint32_t sv_event_t25, sv_event_log25, sv_event_deadline25, sv_hold_t25, sv_hold_ms25;
static uint32_t sv_event_used25[SV_MAXF];
static float sv_event_dir25[2], sv_hold_p25[3];
static uint32_t sv_hunt_group25[3];
static uint32_t sv_hold_start25; static int sv_event_why25;
static unsigned sv_hunt_dead25;
static int sv_event_enabled25(int mod)
{
    static const char *const keys[8] = { "", "TT_VS_SVNOEV_HORDE", "TT_VS_SVNOEV_BRUTES", "TT_VS_SVNOEV_FURY",
        "TT_VS_SVNOEV_AMBUSH", "TT_VS_SVNOEV_HUNT", "TT_VS_SVNOEV_CAPTAINS", "TT_VS_SVNOEV_HOLD" };
    const char *e;
    if (sv26_on() || sv_old25() || mod <= SVM_PLAIN || mod > SVM_HOLD) return 0;
    e = getenv(keys[mod]); return !(e && atoi(e) == 1);
}
static int sv_hold_active25(void)
{ return sv_event25 == SVM_HOLD && sv_event_enabled25(SVM_HOLD) && sv_hold_ms25 < 30000u; }
#define SV_GONE(e) (!sv_old24() && (MEM32((e) + 0x110) & 0x200000u))   /* (B24) in his spawner's ready list: hidden, not run, whatever his health */
/* (B24 mech3) boss identity belongs to the entity, never to a recycled slot. */
static uint32_t sv_boss_e, sv_boss_t0, sv_boss_missing_t;
static int32_t sv_boss_hp;
static int sv_boss_required, sv_boss_missing, sv_boss_announce;
static int sv_zone_said, sv_zone_pending;
static int sv_zones(void) { const char *e = getenv("TT_VS_SVNOZONES"); return !sv_old24() && MEM32(0x1BB2A4u) == 4u && !(e && atoi(e) == 1); }
static int sv_zone_open(const float *p)
{
    float dx, dy; int zone;
    if (sv26_on()) return sv26_open_point(p);
    if (!sv_zones()) return 1;
    dx = p[0] - 246.1f; dy = p[1] + 404.3f;
    zone = dx * dx + dy * dy <= 60.0f * 60.0f ? 3 : p[0] < 150.0f ? 1 : 2;
    return zone <= (sv_wave >= 10 ? 3 : sv_wave >= 5 ? 2 : 1);
}
static int sv_gate_open(void)
{
    if (sv26_on()) return sv26_gate26();
    if (sv_old24() || getenv("TT_VS_SVGATES")) return 1;
    return MEM32(0x1BB2A4u) == 4u && (!sv_zones() || sv_wave >= 10);
}
static int sv_lives; static uint32_t sv_rise_t;
static int sv_rise_row, sv_alt_unlocked, sv_alt_active;
static char sv_rise_line[116];
static unsigned sv_alt_level;
static uint32_t sv_rise_buttons;
static int sv_rise_swap(uint32_t now);
static const char *vs_skin_name(int w);
extern int tt_vs_cpu(int pl);
static int sv_ev, sv_ev_n, sv_ev_last, sv_ev_hit, sv_side; static uint32_t sv_ev_until, sv_ev_next, sv_ev_e, sv_patrol_until, sv_dread_until; static float sv_ev_p[3], sv_ev_at[2][2];
static int sv_evil(void) { return sv_side != 0; }
static void sv_say_ev(const char *t, int good);
static int sv_patrol(void) { return sv_patrol_until && (int32_t)(coop_now() - sv_patrol_until) < 0; }
static uint32_t sv_rev_t[2], sv_up_t, sv_msg_until, sv_hud_t, sv_wrath_until, sv_seed, sv_elite_said;
static uint32_t sv_rand(void) { if (!sv_seed) sv_seed = (uint32_t)GetTickCount() * 2654435761u | 1u; sv_seed = sv_seed * 1103515245u + 12345u; return sv_seed >> 8; }
static int sv_on(void) { return tt_vs_on() && tt_vs_survival() && vs_nslots() <= 2; }
static int sv_solo(void) { return sv_on() && tt_vs_sv_solo(); }   /* (B20) alone: P2 out */
/* B25 fixes: selection is valid before vs_have/countdown/placed_lv. */
static int sv_fix25(const char *off)
{ const char *v = getenv(off); return sv_on() && !sv_old25() && !(v && atoi(v) == 1); }
static int sv_p2_block25(uint32_t e, const char *where)
{
    static unsigned lv = ~0u; static uint32_t last; static int logged;
    if (!sv_fix25("TT_VS_SVNOP2FIX") || !sv_solo() || e == coop_first_char || !coop_va_ok(e, 0x500u)
        || (e != coop_p2 && e != coop_twin)) return 0;
    if (lv != coop_level_n) { lv = coop_level_n; logged = 0; }
    if (where && (!logged || coop_now() - last >= 1000u)) {
        logged = 1; last = coop_now(); tt_dbg("[SURV] p2 reshow blocked %s\n", where); }
    return 1;
}
static void sv_p2_hide25(uint32_t e)
{
    static unsigned lv = ~0u; int i;
    if (!sv_p2_block25(e, NULL)) return;
    vs_show(e, 0);
    /* Also cover copies not yet present in the world's weapon list. */
    for (i = 0; i < coop_np2w; i++) { uint32_t q = coop_p2w[i];
        if (coop_va_ok(q, 0x120u) && MEM32(q) == 0x174980u) MEM32(q + 0x110) &= ~0x20000u; }
    if (lv != coop_level_n) { lv = coop_level_n; tt_dbg("[SURV] p2 hidden\n"); }
}
static int sv_ally25(uint32_t e)
{
    uint32_t li = MEM32(0x1BB2A4u);
    return sv_fix25("TT_VS_SVNOALLYFIX") && li >= 9u && li <= 11u && coop_va_ok(e, 0x500u)
        && MEM32(e) == 0x1741C0u && MEM32(e + 0x114) == 2u
        && e != coop_first_char && e != coop_p2 && e != coop_twin;
}
static void sv_allies25(void)
{
    extern uint32_t coop_wobjs[]; extern int coop_nwobjs;
    static unsigned lv = ~0u; static int said = -1; int i, n = 0;
    if (!sv_fix25("TT_VS_SVNOALLYFIX")) return;
    if (lv != coop_level_n) { lv = coop_level_n; said = -1; }
    for (i = 0; i < coop_nchars; i++) { uint32_t e = coop_chars[i], z = 0, c; int j;
        if (!sv_ally25(e)) continue;
        n++;
        if (MEM32(e + 0x110) & 0x1000u) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &z);
        c = MEM32(e + 0x494);
        if (coop_va_ok(c, 0x240u) && !(MEM32(c) & 0x8000u)) {
            tt_gcall(0x00053B30u, c, 0, NULL); tt_gcall(0x00053C20u, c, 0, NULL); }
        tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, &e);
        MEM32(e + 0x110) &= ~(0x100u | 0x9000u); vs_show(e, 0);
        for (j = 0; j < coop_nwobjs; j++) { uint32_t q = coop_wobjs[j];
            if (!coop_va_ok(q, 0x120u) || MEM32(q) != 0x174980u || MEM32(q + 0x11C) != e) continue;
            tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, &q);
            MEM32(q + 0x110) &= ~(0x100u | 0x9000u | 0x20000u); }
    }
    if (MEM32(0x1BB2A4u) >= 9u && MEM32(0x1BB2A4u) <= 11u && n != said) {
        said = n; tt_dbg("[SURV] allies hidden %d\n", n); }
}
/* Names come from local placement/actor objects, never a donor model.
 * Captain admission is conservative: only a run starting on a boss wave.
 * At most VARMAX distinct actors per wave; survival never recycles variants. */
static int sv_variant_kind25(const char *name)
{
    char n[48]; int i, start; uint32_t li = MEM32(0x1BB2A4u);
    if (!name) return 0;
    for (i = 0; i < 47 && name[i]; i++) n[i] = (char)(name[i] | 0x20); n[i] = 0;
    if (strstr(n, "lurtz") || strstr(n, "ugluk") || strstr(n, "sharku")) return -1;
    if (strstr(n, "captain")) {
        if (!strstr(n, "uruk") && !strstr(n, "orc")) return -1;
        start = getenv("TT_VS_SVWAVE") ? atoi(getenv("TT_VS_SVWAVE")) : tt_vs_sv_start();
        return start > 0 && start % 5 == 0 ? 3 : -1;
    }
    if (strstr(n, "boss")) return -1;
    if (strstr(n, "archer")) return li == 4u && strstr(n, "uruk") ? 1 : -1;
    if (strstr(n, "berserk")) return li == 5u || (li >= 9u && li <= 11u) ? 2 : -1;
    return 0;
}
static int sv_variant_actor25(uint32_t e)
{
    uint32_t n;
    if (!coop_va_ok(e, 0x500u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114) != 3u) return 0;
    n = MEM32(e + 0x18u); return coop_va_ok(n, 48u) ? sv_variant_kind25((const char *)XBOX_PTR(n)) : 0;
}
static int sv_variant_ok25(uint32_t e)
{
    static unsigned lv = ~0u; static int wave = -1, used;
    static uint32_t admitted[32]; static int spent[32]; int k, kind, max;
    if (!sv_fix25("TT_VS_SVNOVAR")) return 1;
    kind = sv_variant_actor25(e); if (!kind) return 1; if (kind < 0) return 0;
    if (kind == 3 && sv_lv == coop_level_n && sv_wave > 0 && (!sv_boss_required || (sv_boss_e && sv_boss_e != e))) return 0;
    if (lv != coop_level_n || wave != sv_wave) { lv = coop_level_n; wave = sv_wave; used = 0; }
    for (k = 0; k < used; k++) if (admitted[k] == e) {
        if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u)) spent[k] = 1;
        return !spent[k] || (int32_t)MEM32(e + 0x2FC) <= 0;
    }
    max = getenv("TT_VS_SVVARMAX") ? atoi(getenv("TT_VS_SVVARMAX")) : 2;
    if (max < 0) max = 0; if (max > 32) max = 32;
    if (used >= max) return 0;
    admitted[used] = e; spent[used++] = 0;
    tt_dbg("[SURV] variant %.47s e %08X\n", (const char *)XBOX_PTR(MEM32(e + 0x18u)), e);
    return 1;
}
static void sv_variants25(void)
{
    int i;
    if (!sv_fix25("TT_VS_SVNOVAR")) return;
    for (i = 0; i < coop_nchars; i++) { uint32_t e = coop_chars[i], z = 0, c;
        if (!sv_variant_actor25(e) || sv_variant_ok25(e)) continue;
        if (MEM32(e + 0x110) & 0x1000u) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &z);
        c = MEM32(e + 0x494);
        if (coop_va_ok(c, 0x240u) && !(MEM32(c) & 0x8000u)) tt_gcall(0x00053C20u, c, 0, NULL);
        tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, &e);
        MEM32(e + 0x110) &= ~(0x100u | 0x9000u); vs_show(e, 0);
    }
}
static int sv_noup(void) { const char *e = getenv("TT_VS_SVNOUP"); return sv_old24() || (e && atoi(e) == 1); }
static int sv_noloot(void) { const char *e = getenv("TT_VS_SVNOLOOT"); return sv_old24() || (e && atoi(e) == 1); }
static int sv_standing(uint32_t e);
static int sv_dn(int w) { return coop_down[w] && !(w == 1 && sv_solo()); }   /* down in the game (alone, P2's own downing is no fall) */
static void sv_bench(uint32_t now)   /* (B20) alone: P2 out of the game -- held down (his hits off), not drawn, set far off at each wave */
{
    uint32_t a = coop_p2;
    if (!sv_solo() || a < 0x10000u) return;
    if (!coop_down[1]) { coop_down[1] = 1; coop_down_t[1] = now; }
    MEM32(a + 0x2FC) = 1u; vs_fell[1] = 0; vs_show(a, 0);
    { static uint32_t mv; uint32_t f = coop_first_char; float dx, dy;   /* (the round's own placing sets him by P1 again: away) */
        if (f >= 0x10000u && now - mv > 1000u) { dx = MEMF(a + 0xF0) - MEMF(f + 0xF0); dy = MEMF(a + 0xF4) - MEMF(f + 0xF4);
            if (dx * dx + dy * dy < 80.0f * 80.0f) { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); float p[3]; mv = now;
                if (tt_vs_spot_from(MEMF(f + 0xF0), MEMF(f + 0xF4), 120.0f, 600.0f, 5000.0f, p)) { vs_set_position(a, p); tt_dbg("[SURV] alone: P2 by P1 again, set away at %.1f %.1f\n", p[0], p[1]); } } } }
}
static void sv_bench_away(void)
{
    extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); float p[3];
    if (!sv_solo() || coop_p2 < 0x10000u || coop_first_char < 0x10000u) return;
    sv_bench(coop_now());
    if (tt_vs_spot_from(MEMF(coop_first_char + 0xF0), MEMF(coop_first_char + 0xF4), 120.0f, 600.0f, 5000.0f, p)) { vs_set_position(coop_p2, p); tt_dbg("[SURV] alone: P2 out of the game, set at %.1f %.1f\n", p[0], p[1]); }
}
static void sv_msg(const char *t, uint32_t ms) { vs_say(t, ms); sv_msg_until = coop_now() + ms; }
static int sv_find(uint32_t e) { int i; for (i = 0; i < sv_nf; i++) if (sv_f[i].e == e) return i; return -1; }
static int sv_is_foe(uint32_t e) { return e >= 0x10000u && e != coop_first_char && e != coop_p2 && MEM32(e + 0x114) == 3u && sv_variant_ok25(e); }
/* No camera/frustum test: an ordinary orc behind the camera still speaks.
 * Only the caller with a proven actor in ESI may call this predicate.
 * This prevents NEW emissions; already-started voices have no actor handle here. */
static int tt_sv_mute_emitter(uint32_t e)
{
    const char *off = getenv("TT_VS_SVNOMUTE"); uint32_t f, now; static uint32_t last; static int logged;
    if (sv26_on()) return 0;
    if (!sv_on() || sv_old25() || (off && atoi(off) == 1) || !coop_va_ok(e, 0x500u)) return 0;
    if (e == coop_first_char || e == coop_p2 || MEM32(e) != 0x1741C0u || !sv_is_foe(e)) return 0;
    f = MEM32(e + 0x110);
    if (!SV_GONE(e) && !(f & 0x200000u) && (f & 0x20000u) && (f & 0x1000u) && (f & 0x8000u) && !MEM8(e + 0x3B8)) return 0;
    now = coop_now();
    if (!logged || now - last >= 1000u) { logged = 1; last = now;
        tt_dbg("[SURV] muted e %08X id %u\n", e, MEM32(esp + 4)); }
    return 1;
}

/* B44: experimental gameplay requires an explicit exact value of 1. */
static int sv44_play(void)
{
    const char *s = getenv("TT_VS_SV41PLAY");
    return s && !strcmp(s, "1");
}
static uint32_t sv44_epoch, sv44_notice_until;
static char sv44_notice_text[96];
static int sv44_notice(const char *text, uint32_t ms)
{
    if (!sv_on()) return 0;
    /* A single slot, no backlog. The normal HUD keeps its own surface. */
    if (!text) return 1;
    if (ms <= 400u) return 0; /* recurring HUD/revive status, not a transient notice */
    if (strncmp(text, "OLEADA", 6u) && strncmp(text, "WAVE", 4u)
        && !strstr(text, "BOSS") && !strstr(text, "JEFE")
        && !strstr(text, "FALLEN") && !strstr(text, "PUNTUACION") && !strstr(text, "SCORE")) return 1;
    if (ms < 2000u) ms = 2000u;
    if (ms > 4000u) ms = 4000u;
    if (strstr(text, "SUPERADA") || strstr(text, "CLEARED"))
        snprintf(sv44_notice_text, sizeof sv44_notice_text, "%s", tt_mode_text("WAVE CLEARED", "OLEADA SUPERADA"));   /* (F10P) */
    else if (!strncmp(text, "OLEADA ", 7u) || !strncmp(text, "WAVE ", 5u)) {
        int wave = 0;
        if (sscanf(text, "OLEADA %d", &wave) != 1) (void)sscanf(text, "WAVE %d", &wave);
        snprintf(sv44_notice_text, sizeof sv44_notice_text, tt_mode_text("WAVE %d%s", "OLEADA %d%s"), wave,
            strstr(text, "PROXIMA") || strstr(text, "NEXT:") ? tt_mode_text(" | NEXT: BOSS", " | PROXIMA: JEFE") : "");   /* (F10P) */
    } else if (strstr(text, "BOSS") || strstr(text, "JEFE"))
        snprintf(sv44_notice_text, sizeof sv44_notice_text, "%s",
            strstr(text, "SLAIN") || strstr(text, "VENCIDO") ? tt_mode_text("BOSS SLAIN", "JEFE VENCIDO") : tt_mode_text("BOSS WARNING", "AVISO DE JEFE"));   /* (F10P) */
    else snprintf(sv44_notice_text, sizeof sv44_notice_text, "%.40s", text);
    sv44_notice_until = coop_now() + ms;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV44] notice t %u text %s\n", coop_now(), sv44_notice_text);
    return 1;
}
/* B41: score is separate from the spendable B30 wallet and legacy INI. */
static unsigned sv41_score, sv41_record, sv41_saved;
static unsigned sv41_level = ~0u;
static int sv41_newrecord, sv41_hurt, sv41_boss_bonus;
static int32_t sv41_health_before[2];
static char sv41_record_path[1024];
static int sv41_on(const char *off)
{
    const char *s = getenv("TT_VS_SVNO41"), *v = off ? getenv(off) : NULL;
    if (off && (!strcmp(off, "TT_VS_SVNOCURVE") || !strcmp(off, "TT_VS_SVNOGAPS")
        || !strcmp(off, "TT_VS_SVNODROUGHT") || !strcmp(off, "TT_VS_SVNOBOSS42")) && !sv44_play()) return 0;
    return sv_on() && !(s && atoi(s) == 1) && !(v && atoi(v) == 1);
}
static int sv41_diff(void)
{
    extern int tt_vs_mode_diff42(int mode);
    const char *s = getenv("TT_VS_SVDIFF");
    int d = s ? atoi(s) : tt_vs_mode_diff42(2);
    return sv41_on("TT_VS_SVNOCURVE") && d >= 0 && d <= 2 ? d : 1;
}
/* B42A safety has its own rollback, independent from score and pace. */
static int sv42_safe(void) { return sv41_on("TT_VS_SVNO42A"); }
static int sv41_cap(void)
{
    int wave = sv_wave > 0 ? sv_wave : 1;
    int cap, d = sv41_diff();
    if (sv42_safe() && wave > 20000) wave = 20000;
    cap = (sv_solo() ? 8 : 12) + 2 * ((wave - 1) / 2);
    if (cap > (sv_solo() ? 24 : 32)) cap = sv_solo() ? 24 : 32;
    if (sv_mod == SVM_HORDE) cap += 2;
    if (sv_mod == SVM_BRUTES) cap -= 2;
    if (d == 0) cap = cap * 4 / 5;
    if (d == 2) cap = (cap * 6 + 4) / 5;
    return cap < 1 ? 1 : cap > SV_MAXF ? SV_MAXF : cap;
}
static int sv26_count(void);
static int sv_f4d(void) { return !getenv("TT_VS_OLDF4D") && !sv44_play(); }   /* (F4D) the 5.4 curve in normal play */
static int sv_f4d_wave(void) { return sv_wave < 1 ? 1 : sv_wave > 200 ? 200 : sv_wave; }
static int sv41_refill(void)
{
    int ms, d = sv41_diff();
    if (!sv41_on("TT_VS_SVNOCURVE") && sv_f4d()) {   /* (F4D) 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up */
        int f8e = !getenv("TT_VS_OLDF8E") && sv_mod == SVM_AMBUSH;   /* (F8E) the ambush: they pour in */
        if (sv26_count() < (f8e ? 10 : getenv("TT_VS_OLDF4F") ? 3 : 6)) return f8e ? 250 : 400;   /* (F4F) quick until 6 are up (was 3) */
        ms = (int)(2000.0f * powf(0.95f, (float)(sv_f4d_wave() - 1)));
        if (f8e) ms = ms * 3 / 5;
        return ms < (f8e ? 200 : 300) ? (f8e ? 200 : 300) : ms;
    }
    if (!sv41_on("TT_VS_SVNOCURVE")) return 400;
    ms = sv_wave < 3 ? 650 : sv_wave < 6 ? 550 : sv_wave < 10 ? 450 : 400;
    if (sv_mod == SVM_HORDE || sv_mod == SVM_AMBUSH) ms = ms * 4 / 5;
    if (sv_mod == SVM_BRUTES) ms = ms * 6 / 5;
    if (sv_mod == SVM_FURY) ms = ms * 9 / 10;
    if (d == 0) ms = ms * 5 / 4;
    if (d == 2) ms = ms * 4 / 5;
    return ms;
}
/* At most 64 distinct arena keys; never discard another arena to compact. */
static struct { unsigned arena, best; } sv42_records[64];
static unsigned sv42_nrecords, sv42_lines, sv42_bytes;
static int sv42_incomplete;
static int sv42_number(const char **cursor, unsigned *value)
{
    const char *p = *cursor; unsigned n = 0; int digits = 0;
    if (!sv42_safe()) return 0;
    while (*p >= '0' && *p <= '9') {
        unsigned d = (unsigned)(*p - '0');
        if (n > (2000000000u - d) / 10u) return 0;
        n = n * 10u + d; ++p; digits = 1;
    }
    if (!digits) return 0;
    *cursor = p; *value = n; return 1;
}
static int sv42_record_line(const char *line, unsigned *arena, unsigned *score)
{
    const char *p = line;
    if (!sv42_safe() || strncmp(p, "SV41 ", 5u)) return 0;
    p += 5;
    if (!sv42_number(&p, arena) || *p != ' ') return 0;
    while (*p == ' ') ++p;
    if (!sv42_number(&p, score)) return 0;
    while (*p == ' ' || *p == '\t') ++p;
    return *p == 0;
}
static void sv42_record_merge(unsigned arena, unsigned score)
{
    unsigned i;
    if (!sv42_safe()) return;
    for (i = 0; i < sv42_nrecords && sv42_records[i].arena != arena; ++i) {}
    if (i == sv42_nrecords) {
        if (i == 64u) { sv42_incomplete = 1; return; }
        sv42_records[i].arena = arena; sv42_records[i].best = 0; ++sv42_nrecords;
    }
    if (score > sv42_records[i].best) sv42_records[i].best = score;
}
static int sv42_compact(void *(*open_file)(const char *, const char *),
    size_t (*write_file)(const void *, size_t, size_t, void *), int (*close_file)(void *))
{
    char temporary[1056], line[96]; void *f; unsigned i; int ok = 1, length;
    if (!sv42_safe() || sv42_incomplete || !sv41_record_path[0]) return 0;
    {
        static unsigned serial;
#if defined(_WIN32)
        extern unsigned long GetCurrentProcessId(void);
        unsigned long process = GetCurrentProcessId();
#else
        unsigned long process = 0ul;
#endif
        length = snprintf(temporary, sizeof temporary, "%s.b44.%lu.%u.tmp", sv41_record_path, process, ++serial);
    }
    if (length < 0 || (size_t)length >= sizeof temporary) return 0;
    f = open_file(temporary, "wbx"); /* exclusive; failure leaves the original intact */
    if (!f) ok = 0;
    else {
        for (i = 0; i < sv42_nrecords; ++i) {
            length = snprintf(line, sizeof line, "SV41 %u %u\n", sv42_records[i].arena, sv42_records[i].best);
            if (length < 0 || (size_t)length >= sizeof line || write_file(line, 1u, (size_t)length, f) != (size_t)length) { ok = 0; break; }
        }
        if (close_file(f)) ok = 0;
    }
#if defined(_WIN32)
    if (ok) {
        extern int MoveFileExA(const char *, const char *, unsigned long);
        ok = MoveFileExA(temporary, sv41_record_path, 9ul) != 0; /* replace, write through, same volume */
    }
#else
    ok = 0; /* no guessed path or non-atomic remove+rename */
#endif
    if (ok) sv42_lines = sv42_nrecords;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] records compact entries %u ok %d\n", sv42_nrecords, ok);
    return ok;
}
static void sv44_records_impl(int save)
{
    /* The host intentionally uses opaque FILE handles (stdio.h conflicts). */
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#endif
    TT_LIBC(void *fopen(const char *, const char *))
    TT_LIBC(int fclose(void *))
    TT_LIBC(size_t fread(void *, size_t, size_t, void *))
    TT_LIBC(size_t fwrite(const void *, size_t, size_t, void *))
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
    void *f; char line[96]; unsigned arena, score; char extra; int length, ok;
    if (!sv41_on("TT_VS_SVNOSCORE") || !sv41_on("TT_VS_SVNOREC")) return;
    if (!save) {
        sv41_record_path[0] = 0;
#if defined(_WIN32)
        {
            extern unsigned long GetModuleFileNameA(void *, char *, unsigned long);
            unsigned long count = GetModuleFileNameA(NULL, sv41_record_path, (unsigned long)sizeof sv41_record_path);
            char *slash;
            if (!count || count >= (tt_dword)sizeof sv41_record_path) { sv41_record_path[0] = 0; return; }
            slash = strrchr(sv41_record_path, '\\');
            if (!slash) slash = strrchr(sv41_record_path, '/');
            if (!slash || (size_t)(slash - sv41_record_path) + 26u >= sizeof sv41_record_path) {
                sv41_record_path[0] = 0; return;
            }
            strcpy(slash + 1, "tt_survival_records.txt");
        }
#endif
        if (!sv41_record_path[0]) return;
        if (sv42_safe()) {
            sv42_nrecords = sv42_lines = sv42_bytes = 0; sv42_incomplete = 0;
            memset(sv42_records, 0, sizeof sv42_records);
        }
        f = fopen(sv41_record_path, "rb");
        if (f) {
            unsigned char bytes[4096]; size_t count, j, used = 0; int overflow = 0;
            while ((count = fread(bytes, 1u, sizeof bytes, f)) != 0u) {
                if (sv42_safe()) {
                    sv42_bytes += (unsigned)count;
                    if (sv42_bytes > 16777216u) { sv42_incomplete = 1; break; }
                }
                for (j = 0; j < count; ++j) {
                    if (bytes[j] == '\n') {
                        line[used] = 0;
                        if (sv42_safe()) {
                            ++sv42_lines;
                            if (!overflow && sv42_record_line(line, &arena, &score)) {
                                sv42_record_merge(arena, score);
                                if (arena == MEM32(0x1BB2A4u) && score > sv41_record) sv41_record = score;
                            }
                        } else if (!overflow && sscanf(line, "SV41 %u %u %c", &arena, &score, &extra) == 2
                            && arena == MEM32(0x1BB2A4u) && score <= 2000000000u && score > sv41_record) sv41_record = score;
                        used = 0; overflow = 0;
                    } else if (bytes[j] != '\r') {
                        if (bytes[j] == 0) overflow = 1; /* binary/corrupt line */
                        if (used < sizeof line - 1u) line[used++] = (char)bytes[j]; else overflow = 1;
                    }
                }
            }
            if (sv42_safe()) {
                extern int sv42_io_error(void *) __asm__("ferror");
                if (sv42_io_error(f)) sv42_incomplete = 1;
            }
            if (sv42_safe() && used && !sv42_incomplete) {
                ++sv42_lines; line[used] = 0;
                if (!overflow && sv42_record_line(line, &arena, &score)) {
                    sv42_record_merge(arena, score);
                    if (arena == MEM32(0x1BB2A4u) && score > sv41_record) sv41_record = score;
                }
            }
            if (fclose(f) && sv42_safe()) sv42_incomplete = 1;
            if (sv42_safe() && sv42_lines > 64u && !sv42_incomplete) sv42_compact(fopen, fwrite, fclose);
            if (sv42_safe() && sv42_incomplete && getenv("TT_VS_SVLOG"))
                tt_dbg("[SV42] records readonly bytes %u entries %u\n", sv42_bytes, sv42_nrecords);
        } else if (sv42_safe()) {
#if defined(_WIN32)
            extern unsigned long GetFileAttributesA(const char *);
            extern unsigned long GetLastError(void);
            unsigned long attr = GetFileAttributesA(sv41_record_path), error = attr == 0xFFFFFFFFul ? GetLastError() : 0ul;
            /* Missing file is a new table. Any other read failure is readonly. */
            if (attr != 0xFFFFFFFFul || (error != 2ul && error != 3ul)) sv42_incomplete = 1;
#else
            sv42_incomplete = 1;
#endif
            if (sv42_incomplete && getenv("TT_VS_SVLOG")) tt_dbg("[SV42] records readonly open_failed 1\n");
        }
        sv41_saved = sv41_record;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] record load arena %u best %u\n", MEM32(0x1BB2A4u), sv41_record);
        return;
    }
    if (!sv41_record_path[0] || sv41_record <= sv41_saved) return;
    if (sv42_safe()) {
        if (sv42_incomplete) return;
        sv42_record_merge(MEM32(0x1BB2A4u), sv41_record);
        if (sv42_incomplete) return;
        if (sv42_lines + 2u > 64u) {
            if (sv42_compact(fopen, fwrite, fclose)) sv41_saved = sv41_record;
            return; /* failed compact never grows the original further */
        }
    }
    length = snprintf(line, sizeof line, "\nSV41 %u %u\n", MEM32(0x1BB2A4u), sv41_record);
    f = fopen(sv41_record_path, "ab");
    ok = 0;
    if (f) { ok = fwrite(line, 1u, (size_t)length, f) == (size_t)length; if (fclose(f)) ok = 0; }
    if (ok) { sv41_saved = sv41_record; if (sv42_safe()) sv42_lines += 2u; }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] record save arena %u best %u ok %d\n", MEM32(0x1BB2A4u), sv41_record, ok);
}
static void sv41_records(int save)
{
#if defined(_WIN32)
    extern unsigned long GetModuleFileNameA(void *, char *, unsigned long);
    extern void *CreateFileA(const char *, unsigned long, unsigned long, void *, unsigned long, unsigned long, void *);
    extern int CloseHandle(void *);
    char lockpath[1056], *slash; unsigned long length; void *lock;
    unsigned requested = sv41_record;
    if (!sv41_on("TT_VS_SVNOSCORE") || !sv41_on("TT_VS_SVNOREC")) return;
    length = GetModuleFileNameA(NULL, lockpath, (unsigned long)sizeof lockpath);
    if (!length || length >= sizeof lockpath) return;
    slash = strrchr(lockpath, '\\'); if (!slash) slash = strrchr(lockpath, '/');
    if (!slash || (size_t)(slash - lockpath) + 36u >= sizeof lockpath) return;
    strcpy(slash + 1, "tt_survival_records.b44.lock");
    lock = CreateFileA(lockpath, 0xC0000000ul, 0ul, NULL, 4ul, 0x80ul, NULL);
    if (lock == (void *)(intptr_t)-1) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV44] records lock unavailable; retry next boundary\n");
        return;
    }
    if (save) {
        sv41_record = 0; sv44_records_impl(0);
        if (requested > sv41_record) sv41_record = requested;
    }
    sv44_records_impl(save);
    CloseHandle(lock);
#else
    sv44_records_impl(save);
#endif
}

static int sv10u_near;   /* (F10U) "in sight" said this run */
static void sv41_award(unsigned amount, const char *why)
{
    int crossed = 0; unsigned old10u = sv41_record;
    if (!sv41_on("TT_VS_SVNOSCORE")) return;
    if (amount > 2000000000u - sv41_score) amount = 2000000000u - sv41_score;
    sv41_score += amount;
    if (sv41_on("TT_VS_SVNOREC") && sv41_score > sv41_record) {
        crossed = !sv41_newrecord; sv41_newrecord = 1; sv41_record = sv41_score;
    }
    if (!getenv("TT_VS_OLDF10U") && sv41_on("TT_VS_SVNOREC") && !sv_over && old10u >= 2000u) {   /* (F10U) the record, live */
        char t10u[48];
        if (crossed) {
            vs_notice_post(tt_mode_text("NEW RECORD! KEEP GOING", "NUEVO RECORD! SIGUE ASI"), 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10U] record %u passed at %u wave %d\n", old10u, sv41_score, sv_wave);
        } else if (getenv("TT_VS_OLDSV13E") && !sv10u_near && !sv41_newrecord   /* (SV13E) "record in sight": a notice that changes nothing, off */ && sv41_score < old10u && (unsigned long long)sv41_score * 10u >= (unsigned long long)old10u * 9u) {
            sv10u_near = 1;
            snprintf(t10u, sizeof t10u, tt_mode_text("RECORD IN SIGHT: %u TO GO", "RECORD A LA VISTA: FALTAN %u"), old10u - sv41_score);
            vs_notice_post(t10u, 1800u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10U] record %u in sight at %u wave %d\n", old10u, sv41_score, sv_wave);
        }
    }
    if (getenv("TT_VS_SVLOG") && strncmp(why, "clear", 5u)) tt_dbg("[SV41] score wave %d event %s add %u total %u new_record %d\n",
        sv_wave, why, amount, sv41_score, crossed);
}
static void sv41_begin(int fresh)
{
    int w;
    if (!sv41_on(NULL)) return;
    if (fresh || sv41_level != coop_level_n
        || (sv_wave <= sv_base + 1 && sv44_epoch != vs_t)) {
        sv41_level = coop_level_n;
        sv41_score = sv41_record = sv41_saved = 0; sv41_newrecord = 0; sv10u_near = 0;   /* (F10U) */
        sv41_record_path[0] = 0; sv41_records(0);
        if (sv26_on() && sv41_on("TT_VS_SVNOCURVE") && !getenv("TT_VS_SVLIVES") && !sv_old22())
            sv_lives = sv41_diff() == 0 ? 3 : sv41_diff() == 2 ? 1 : 2;
    }
    sv44_epoch = vs_t; sv44_notice_until = 0; sv44_notice_text[0] = 0;
    sv41_hurt = sv41_boss_bonus = 0;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char;
        sv41_health_before[w] = coop_va_ok(h, 0x500u) ? (int32_t)MEM32(h + 0x2FCu) : 0;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] wave start arena %u wave %d type %d diff %d cap %d refill %d lives %d score %u need %d\n",
        MEM32(0x1BB2A4u), sv_wave, sv_mod, sv41_diff(), sv26_cap(),
        sv26_option26("TT_VS_SV26REFILL", sv41_refill(), 50, 60000), sv_lives, sv41_score, sv_need);
}
static void sv41_health(void)
{
    int w;
    if (!sv41_on("TT_VS_SVNOSCORE")) return;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; int32_t hp;
        if (!coop_va_ok(h, 0x500u)) { sv41_hurt = 1; continue; }
        hp = (int32_t)MEM32(h + 0x2FCu);
        if (hp < sv41_health_before[w] || coop_down[w] || vs_fell[w]) sv41_hurt = 1;
        sv41_health_before[w] = hp;
    }
}
static void sv41_clear(char *t, size_t n)
{
    unsigned bonus;
    if (!sv41_on(NULL)) return;
    sv41_health();
    bonus = 250u + 50u * (unsigned)(sv42_safe() && sv_wave < 0 ? 0 : sv_wave < 20000 ? sv_wave : 20000);
    if (!sv41_hurt) bonus += 250u;
    sv41_award(bonus, sv41_hurt ? "clear" : "clear_flawless"); sv41_records(1);
    if (sv41_on("TT_VS_SVNOWARN")) {
        if (sv41_on("TT_VS_SVNOSCORE")) snprintf(t, n, tt_mode_text("WAVE CLEARED +%u", "OLEADA SUPERADA +%u"), bonus);
        else snprintf(t, n, tt_mode_text("WAVE %d CLEARED", "OLEADA %d SUPERADA"), sv_wave);
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] wave clear wave %d flawless %d bonus %u total %u\n",
        sv_wave, !sv41_hurt, sv41_on("TT_VS_SVNOSCORE") ? bonus : 0u, sv41_score);
}
static void sv_note(void)   /* the level's enemies as they are first seen standing: their own health kept */
{
    int i;
    if (sv26_on()) return;
    if (sv_lv != coop_level_n) { sv_lv = coop_level_n; sv_nf = 0; }
    for (i = 0; i < coop_nchars && sv_nf < SV_MAXF; i++) { uint32_t e = coop_chars[i];
        if (!sv_is_foe(e) || (int32_t)MEM32(e + 0x2FC) <= 0 || sv_find(e) >= 0) continue;
        sv_f[sv_nf].e = e; sv_f[sv_nf].hp0 = (int32_t)MEM32(e + 0x300) > 0 ? (int32_t)MEM32(e + 0x300) : (int32_t)MEM32(e + 0x2FC);
        sv_f[sv_nf].dead_t = 0; sv_f[sv_nf].far_t = 0; sv_f[sv_nf].elite = 0; if (!sv_old24()) sv_f[sv_nf].last_hp = (int32_t)MEM32(e + 0x2FC); sv_nf++; sv_spot_add(e); }
}
static uint32_t sv_owner(uint32_t e)   /* (B24) the spawner whose ready list holds him (a node: +4 the next, +0xC the character), or 0 */
{
    extern uint32_t tt_spawners[]; extern int tt_nspawners; int k, n; uint32_t nd;
    for (k = 0; k < tt_nspawners; k++) { uint32_t sp = tt_spawners[k]; if (sp < 0x10000u || MEM32(sp) != 0x174B60u) continue;
        for (nd = MEM32(sp + 0x3D4), n = 0; nd >= 0x10000u && nd < 0x88000000u && n < 512; nd = MEM32(nd + 4), n++) if (MEM32(nd + 0xC) == e) return sp; }
    return 0;
}
static int32_t sv_hp_for(int i)   /* an orc's health this wave */
{
    float m = sv_old21() || sv_wave <= 20 ? 1.0f + 0.2f * (float)(sv_wave - 1) : 4.8f + 0.08f * (float)(sv_wave - 20);   /* (B21: slower past 20) */
    if (sv26_on() && sv41_on("TT_VS_SVNOCURVE")) {
        int wave = sv_wave > 0 ? sv_wave : 1, d = sv41_diff();
        m = wave <= 20 ? 1.0f + 0.12f * (float)(wave - 1) : 3.28f + 0.05f * (float)(wave - 20);
        if (d == 0) m *= 0.85f;
        if (d == 2) m *= 1.15f;
    }
    else if (sv26_on() && sv_f4d()) {   /* (F4D) x(1+0.12(R-1)) to R10, then x1.06 a round, at most x5 */
        int wave = sv_f4d_wave();
        m = wave <= 10 ? 1.0f + 0.12f * (float)(wave - 1) : 2.08f * powf(1.06f, (float)(wave - 10));
        if (m > 5.0f) m = 5.0f;
    }
    if (sv_mod == SVM_HORDE) m *= 0.6f; else if (sv_mod == SVM_BRUTES) m *= 1.8f; else if (sv_mod == SVM_CAPTAINS) m *= 1.6f;
    if (sv_boon == SVB_WEAK) m *= 0.75f;
    if (sv_f[i].elite) m *= sv_mod == SVM_CAPTAINS ? 1.0f : 2.2f;   /* (the captains: their own health already) */
    if (sv42_safe() && sv44_play()) {
        double health = (double)sv_f[i].hp0 * (double)m;
        int32_t h;
        if (!(health >= 1.0)) health = 1.0;
        if (health > 500000000.0) health = 500000000.0;
        h = (int32_t)(health + 0.5);
        return !sv_old24() && sv_boss_required && sv_f[i].e == sv_boss_e ? h * 4 : h;
    }
    { int32_t h = (int32_t)((float)sv_f[i].hp0 * m + 0.5f) > 1 ? (int32_t)((float)sv_f[i].hp0 * m + 0.5f) : 1;
      return !sv_old24() && sv_boss_required && sv_f[i].e == sv_boss_e ? h * 4 : h; }
}
/* B42B: no new resources, actor classes, teleports or animation offsets. */
static uint32_t sv42_boss_actor, sv42_boss_order, sv42_escort_actor[4];
static int sv42_boss_rage, sv42_boss_notice, sv42_escorts, sv42_escort_goal;
static int sv42_boss_on(void) { return sv41_on("TT_VS_SVNOBOSS42") && sv26_on() && !sv_old24(); }
static void sv42_boss_say(const char *text, int good)
{
    if (!sv42_boss_on()) return;
    vs_big_next = good ? 0xFF40FF80u : 0xFF4040FFu;
    vs_say_big(text, 2600u); sv_msg_until = coop_now() + 2600u;
}
/* (SV12B) the boss waves: every third wave played (TT_VS_OLDSV12B=1: every fifth wave) */
static int sv12b_boss_wave(int w)
{
    int played = w - sv_base;
    if (getenv("TT_VS_OLDSV12B")) return w > 0 && w % 5 == 0;
    return played > 0 && played % 3 == 0;
}
static int sv12b_boss_n(void) { return getenv("TT_VS_OLDSV12B") ? sv_wave / 5 : (sv_wave - sv_base) / 3; }   /* (SV12B) which boss of the run: 1, 2... */
static const char *sv42_boss_name(void)
{
    static const char *const names[4] = { "GARRA NEGRA", "DIENTE DE HIERRO", "SOMBRA ROJA", "ROMPEESCUDOS" };
    unsigned n = sv_wave > 0 ? (unsigned)sv12b_boss_n() : 1u;   /* (SV12B) */
    return sv42_boss_on() ? names[(n ? n - 1u : 0u) % 4u] : "JEFE";
}
static void sv42_boss_reset(void)
{
    sv42_boss_actor = sv42_boss_order = 0; sv42_boss_rage = sv42_boss_notice = 0;
    memset(sv42_escort_actor, 0, sizeof sv42_escort_actor);
    sv42_escorts = sv42_escort_goal = sv42_boss_on() && sv_boss_required ? 2 + ((sv12b_boss_n() > 0 ? sv12b_boss_n() : 1) - 1) % 3 : 0;   /* (SV12B) */
}
static int sv42_boss_percent(void)
{
    int64_t pct;
    if (!sv42_boss_on() || !sv_boss_required || !coop_va_ok(sv_boss_e, 0x530u) || sv_boss_hp <= 0) return -1;
    pct = (int64_t)(int32_t)MEM32(sv_boss_e + 0x2FCu) * 100 / sv_boss_hp;
    return pct < 0 ? 0 : pct > 100 ? 100 : (int)pct;
}
static void sv42_escort(int i, uint32_t e)
{
    int k, n;
    if (!sv42_boss_on() || !sv_boss_required || !sv_boss_e || e == sv_boss_e || sv42_escorts <= 0
        || i < 0 || i >= sv_nf || i >= SV_MAXF || sv_f[i].e != e || !coop_va_ok(e, 0x530u)) return;
    n = sv42_escort_goal - sv42_escorts;
    if (n < 0 || n >= 4) return;
    for (k = 0; k < n; ++k) if (sv42_escort_actor[k] == e) return;
    sv42_escort_actor[n] = e; sv_f[i].elite = 1; --sv42_escorts;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] escort t %u wave %d e %08X remaining %d goal %d\n", coop_now(), sv_wave, e, sv42_escorts, sv42_escort_goal);
}
static int sv9f_trait(uint32_t e);   /* (F9F) an elite's trait, or -1 */
static void sv9j_blow(uint32_t be);   /* (F9J) */
static float sv9n_foe_mult(void);   /* (F9N) the pact: the orcs hit harder */
static float sv9v_absorb(int victim, float d);   /* (F9V) the shield of Rohan soaks some */
static float sv9x_guard(int victim, float d);   /* (F9X) the Ent-draught */
static int sv9y_wave[2] = { -100, -100 }, sv9y_heal[2], sv9y_n, sv9y_told; static uint32_t sv9y_until[2];   /* (F9Y) the last breath */
static float sv9y_last(int victim, float d);
static uint32_t sv9z_t[2], sv9z_e[2]; static float sv9z_p[2][3];   /* (F9Z) the last blow's maker, where, when */
static void sv9z_note(uint32_t be, int victim, float d);
static int sv10a_lit, sv10a_up, sv10a_wave = -1, sv10a_gave = -1, sv10a_told; static uint32_t sv10a_ch, sv10a_off_t; static float sv10a_p[3];   /* (F10A) the beacons */
static void sv10a_frame(uint32_t now);
static uint32_t sv10b_until, sv10b_tick; static int sv10b_wave = -100, sv10b_n, sv10b_hits, sv10b_slain, sv10b_told;   /* (F10B) the archers */
static void sv10b_frame(uint32_t now);
static int sv10j_up, sv10j_wave = -100, sv10j_gave = -100, sv10j_told, sv10j_n, sv10j_tot, sv10j_ammo, sv10j_hits, sv10j_slain, sv10j_flash_n;   /* (F10J) the ballista */
static uint32_t sv10j_on_t, sv10j_shot_t, sv10j_off_t, sv10j_flash_t; static float sv10j_p[3];
static void sv10j_frame(uint32_t now);
static uint32_t sv10l_e, sv10l_t0, sv10l_until; static int sv10l_wave = -100, sv10l_n, sv10l_slain, sv10l_blown;   /* (F10L) the horn blower */
static void sv10l_frame(uint32_t now);
static void sv10l_kill(uint32_t e, int who);
static float sv10l_foe_mult(void);
static uint32_t sv10n_t; static int sv10n_wave = -100, sv10n_live, sv10n_k, sv10n_who, sv10n_n, sv10n_hits, sv10n_orcs; static float sv10n_p[3];   /* (F10N) the volleys */
static void sv10n_frame(uint32_t now);
static uint32_t sv10o_e, sv10o_t0, sv10o_tick, sv10o_glow; static int sv10o_wave = -100, sv10o_n, sv10o_slain, sv10o_heals, sv10o_told;   /* (F10O) the shaman */
static void sv10o_frame(uint32_t now);
static void sv10o_kill(uint32_t e, int who);
static int sv10s_n;   /* (F10S) close calls paid */
static void sv10s_frame(uint32_t now);
static void sv11o_frame(uint32_t now);   /* (F11O) the breather */
static int sv11o_told; static int32_t sv11o_hp[2]; static uint32_t sv11o_hit[2], sv11o_tick[2];   /* (F11O) */
static void sv10s_reset(void);
static int sv10t_n;   /* (F10T) swift waves */
static int sv11a_run, sv11a_best, sv11a_falls, sv11a_fell, sv11a_was[2];   /* (F11A) waves without falling */
static uint32_t sv11b_e, sv11b_t, sv11b_best, sv11b_due; static int sv11b_n; static char sv11b_text[48];   /* (F11B) the boss on the clock */
static int sv11c_run[2], sv11c_best, sv11c_n, sv11c_long, sv11c_lw = -1, sv11c_am[2] = { -1, -1 }; static uint32_t sv11c_shot[2];   /* (F11C) the bow */
static int sv11d_n;   /* (F11D) blows from behind */
static int sv11e_n, sv11e_best, sv11e_k[2]; static uint32_t sv11e_t0[2], sv11e_e[2][8];   /* (F11E) the sweep */
static int sv11f_n, sv11f_wave[2] = { -100, -100 };   /* (F11F) adrenaline */
static int sv11g_n; static uint32_t sv11g_used[2];   /* (F11G) the counter */
static int sv11h_n;   /* (F11H) the finishing blow */
static int sv11i_n, sv11i_chain[2]; static int32_t sv11i_hp[2];   /* (F11I) the clean rhythm */
static int sv11j_n, sv11j_said[2];   /* (F11J) the last one standing */
static int sv11k_n;   /* (F11K) the opening blow */
static int sv11l_n; static uint32_t sv11l_e[2], sv11l_t[2];   /* (F11L) the pincer */
static int sv11n_n, sv11n_c[2]; static uint32_t sv11n_e[2], sv11n_t[2];   /* (F11N) no let up */
static int sv11p_wave = -100; static uint32_t sv11p_until;   /* (F11P) the charge */
static int sv11q_c[2], sv11q_n; static uint32_t sv11q_t[2], sv11q_until[2], sv11q_said;   /* (F11Q) grit */
static int sv11r_n, sv11r_k; static uint32_t sv11r_be[8], sv11r_t[8], sv11r_said; static int sv11r_vic[8];   /* (F11R) covering fire */
static int sv10z_said = -100;   /* (F10Z) the wave whose next one was warned */
static uint32_t sv10y_t0, sv10y_end;   /* (F10Y) the run's clock: start, end (0 = still running) */
static int sv10w_lead;   /* (F10W) who leads the kills in co-op: 0 nobody yet, 1 P1, 2 P2 */
static void sv10t_wave_done(uint32_t now);
static void sv11c_kill(uint32_t e, int who);   /* (F11C) the bow */
static void sv11c_watch(uint32_t now);
static int32_t sv11d_hit(int i, uint32_t e, int32_t h);   /* (F11D) the flank */
static void sv11e_note(uint32_t e, int w, uint32_t now);   /* (F11E) the sweep */
static int32_t sv11f_hit(uint32_t e, int32_t last, int32_t h);   /* (F11F) adrenaline */
static int32_t sv11g_hit(uint32_t e, int32_t last, int32_t h, uint32_t now);   /* (F11G) the counter */
static int32_t sv11h_hit(uint32_t e, int32_t last, int32_t h);   /* (F11H) the finishing blow */
static int32_t sv11i_hit(uint32_t e, int32_t last, int32_t h);   /* (F11I) the clean rhythm */
static int32_t sv11j_hit(uint32_t e, int32_t last, int32_t h);   /* (F11J) the last one standing */
static int32_t sv11k_hit(uint32_t e, int32_t last, int32_t h);   /* (F11K) the opening blow */
static int32_t sv11l_hit(uint32_t e, int32_t last, int32_t h);   /* (F11L) the pincer */
static int32_t sv11n_hit(uint32_t e, int32_t last, int32_t h);   /* (F11N) no let up */
static int32_t sv11p_hit(uint32_t e, int32_t last, int32_t h);   /* (F11P) the charge */
static float sv11q_grit(int victim, float d);   /* (F11Q) grit */
static void sv11r_note(uint32_t be, int victim);   /* (F11R) covering fire */
static int32_t sv11r_hit(uint32_t e, int32_t last, int32_t h);
static float sv11m_close(int victim, float d);   /* (F11M) back to back */
static void sv11e_hit(uint32_t e, uint32_t now);
static int32_t sv_rev1_full;   /* (REV1B) the health before this blow, for F11K */
static int32_t sv_rev1_last(int32_t last, int32_t h0, int32_t h, int32_t b0)   /* (REV1) the bonuses' base: the blow as
  * struck, not as grown by the bonuses before; all of them add at most the blow once more, then 1 */
{
    int32_t room;
    if (getenv("TT_VS_OLDREV1") || b0 <= 0 || last <= h) return last;
    room = b0 - (h0 - h);
    if (room > b0) room = b0;
    if (room < 1) room = 1;
    return h + room;
}
static void sv11e_frame(uint32_t now);
static void sv11b_slain(void);
static void sv11a_wave_done(void);
static void sv10v_kill(int who);   /* (F10V) the kill milestones */
static int sv10b_on(void);
static uint32_t sv10d_e; static int sv10d_lvl, sv10d_name = -1, sv10d_epi = -1, sv10d_due = -100, sv10d_seen = -100, sv10d_was[2], sv10d_born, sv10d_slain, sv10d_back;   /* (F10D) the named nemesis */
static void sv10d_frame(uint32_t now);
static void sv10d_kill(uint32_t e, int who);
static void sv10d_draw(uint32_t tmpl);
static float sv10d_foe_mult(uint32_t be);
static int sv10e_kind = -1, sv10e_last = -1, sv10e_wave = -100, sv10e_n, sv10e_goal, sv10e_won, sv10e_lost; static uint32_t sv10e_t0, sv10e_dur;   /* (F10E) the wave's challenge */
static void sv10e_frame(uint32_t now);
static void sv10e_kill(uint32_t e, int who);
static void sv10e_hit(int victim);
static void sv10e_draw(uint32_t tmpl);
static void sv9y_frame(uint32_t now);
static double sv9n_pts_mult(void);   /* (F9N) the pact: the points doubled */
static int sv_foe_dmg(uint32_t be, int victim)   /* (tt_vs_hit_by_foe) an orc's blow on a hero this wave */
{
    float d = sv_old21() || sv_wave <= 20 ? 50.0f + 10.0f * (float)sv_wave : 250.0f + 4.0f * (float)(sv_wave - 20); int i = sv_find(be);   /* (B21: slower past 20) */
    if (getenv("TT_VS_FOEDMG")) d = (float)atoi(getenv("TT_VS_FOEDMG"));
    if (sv_mod == SVM_FURY) d *= 1.5f; else if (sv_mod == SVM_BRUTES) d *= 1.25f;
    if (i >= 0 && sv_f[i].elite) d *= 1.5f;
    if (i >= 0 && sv_f[i].elite && sv9f_trait(be) == 2) d *= 1.4f;   /* (F9F) FURIOSO */
    sv9j_blow(be);   /* (F9J) he does fight */
    if (!sv_old24() && sv_boss_required && be == sv_boss_e) d *= 1.5f;
    if (sv42_boss_on() && sv42_boss_rage && be == sv42_boss_actor && be == sv_boss_e) d *= 1.35f;
    d *= sv9n_foe_mult();   /* (F9N) the pact */
    d *= sv10d_foe_mult(be);   /* (F10D) the nemesis */
    d *= sv10l_foe_mult();   /* (F10L) the horn sounded */
    if (sv_boon == SVB_IRON) d *= 0.5f;
    if (sv_dread_until && (int32_t)(coop_now() - sv_dread_until) < 0) d *= sv_evil() ? 0.5f : 1.5f;   /* (B21: a Nazgul's cry) */
    if (!sv_old24() && !sv_noup() && victim >= 0 && victim < 2) d *= 1.0f - 0.1f * (float)sv_up[victim][SVU_TOUGH];   /* (B24) TOUGHER: the one hit */
    d = sv11m_close(victim, d);   /* (F11M) back to back */
    d = sv11q_grit(victim, d);   /* (F11Q) grit */
    sv11r_note(be, victim);   /* (F11R) covering fire */
    d = sv9x_guard(victim, d);   /* (F9X) */
    d = sv9v_absorb(victim, d);   /* (F9V) */
    if (sv42_boss_on()) {
        if (!(d >= 0.0f)) d = 0.0f;
        if (d > 2000000000.0f) d = 2000000000.0f;
    }
    d = sv9y_last(victim, d);   /* (F9Y) last of all */
    sv9z_note(be, victim, d);   /* (F9Z) where it came from */
    return (int)(d + 0.5f);
}
static int sv_alive(void) { int i, n = 0; if (sv26_on()) return sv26_count(); for (i = 0; i < sv_nf; i++) if ((int32_t)MEM32(sv_f[i].e + 0x2FC) > 0 && !(MEM32(sv_f[i].e + 0x49C) & 0x40u) && !SV_GONE(sv_f[i].e) && sv_variant_ok25(sv_f[i].e)) n++; return n; }
/* Where the slain get up: ground a character has stood on -- the orcs where the level put them, then where orcs and heroes
 * walked (every 2.5 s, 3 units apart at least, 64 kept). (The arenas' few points of their own put them all on one spot,
 * and a random point of the level now and then where an orc fell again at once.) */
static float sv_sp[64][3]; static int sv_nsp; static unsigned sv_sp_lv = ~0u; static uint32_t sv_sp_t;
static void sv_spot_add_pt(const float *q)
{
    float x = q[0], y = q[1], z = q[2]; int k;
    if (sv_sp_lv != coop_level_n) { sv_sp_lv = coop_level_n; sv_nsp = 0; }
    if (!(x == x) || !(y == y) || !(z == z) || fabsf(x) > 5000.0f || fabsf(y) > 5000.0f || fabsf(z) > 5000.0f || (x == 0.0f && y == 0.0f)) return;
    for (k = 0; k < sv_nsp; k++) if ((sv_sp[k][0] - x) * (sv_sp[k][0] - x) + (sv_sp[k][1] - y) * (sv_sp[k][1] - y) < 9.0f) return;
    k = sv_nsp < 64 ? sv_nsp++ : (int)(sv_rand() % 64u);
    sv_sp[k][0] = x; sv_sp[k][1] = y; sv_sp[k][2] = z;
}
static void sv_spot_add(uint32_t e) { float q[3]; q[0] = MEMF(e + 0xF0); q[1] = MEMF(e + 0xF4); q[2] = MEMF(e + 0xF8); sv_spot_add_pt(q); }
static void sv_spot_sample(uint32_t now)
{
    int i;
    if (now - sv_sp_t < 2500u) return;
    sv_sp_t = now;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, st = MEM32(e + 0x408);
        if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u) && st != 47u && st != 48u && st != 49u && st != 52u) sv_spot_add(e); }
    if (coop_first_char >= 0x10000u && !coop_down[0]) sv_spot_add(coop_first_char);
    if (coop_p2 >= 0x10000u && !coop_down[1]) sv_spot_add(coop_p2);
}
static int sv_spot_pick(float *p, float lo, float hi, int zones)   /* a place lo..hi from the nearer hero, at random (else the nearest to lo past lo/2) */
{
    int k, n = 0, pick[64], bk = -1; float bd = 1e9f;
    if (sv_sp_lv != coop_level_n) sv_nsp = 0;
    for (k = 0; k < sv_nsp; k++) { float d = 1e9f; int w;
        if (!sv_old24() && zones && !sv_zone_open(sv_sp[k])) continue;
        for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy; if (h < 0x10000u || coop_down[w]) continue;
            dx = sv_sp[k][0] - MEMF(h + 0xF0); dy = sv_sp[k][1] - MEMF(h + 0xF4); if (dx * dx + dy * dy < d) d = dx * dx + dy * dy; }
        d = sqrtf(d);
        if (d >= lo && d <= hi) pick[n++] = k;
        else if (d >= lo * 0.5f && fabsf(d - lo) < bd) { bd = fabsf(d - lo); bk = k; } }
    k = sv_old20() ? (n ? pick[sv_rand() % (uint32_t)n] : bk) : n >= 3 ? pick[sv_rand() % (uint32_t)n] : -1;   /* (B20: under three in range -- the level's own points first, then those, the nearest-to-range last) */
    if (k < 0) {   /* (B20) none learnt there yet (a new place): one of the level's own points about the first hero standing */
        extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); int w;
        if (sv_old20()) return 0;
        for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; if (h < 0x10000u || coop_down[w]) continue;
            { float q[6][3]; int j, m = 0;   /* (up to six places about him, one of them at random) */
                for (j = 0; j < 6; j++) { int dup = 0, i2; if (!tt_vs_spot_from(MEMF(h + 0xF0), MEMF(h + 0xF4), lo, lo + (hi - lo) * (float)j / 5.0f, hi * 1.5f, q[m])) continue;
                    if (!sv_old24() && zones && !sv_zone_open(q[m])) continue;
                    for (i2 = 0; i2 < m; i2++) if (q[i2][0] == q[m][0] && q[i2][1] == q[m][1]) dup = 1;
                    if (!dup) { sv_spot_add_pt(q[m]); m++; } }
                if (m) { j = (int)(sv_rand() % (uint32_t)m); p[0] = q[j][0]; p[1] = q[j][1]; p[2] = q[j][2]; return 1; } } }
        if (n) k = pick[sv_rand() % (uint32_t)n]; else if (bk < 0) return 0; else k = bk;
    }
    p[0] = sv_sp[k][0]; p[1] = sv_sp[k][1]; p[2] = sv_sp[k][2]; return 1;
}
static int sv_spot(float *p, float lo, float hi)
{
    if (!sv_old24() && sv_zones()) {
        if (sv_spot_pick(p, lo, hi, 1)) return 1;
        if (!sv_spot_pick(p, lo, hi, 0)) return 0;
        if (sv_wave < 10) { float dx = p[0] - 246.1f, dy = p[1] + 404.3f; if (dx * dx + dy * dy <= 60.0f * 60.0f) return 0; }   /* (never into the closed ruins) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d zones: no open spawn spot, a closed one on this side of the river\n", sv_wave);
        return 1;
    }
    return sv_spot_pick(p, lo, hi, 0);
}
static int sv_pm_walk25(uint32_t pm, float x, float y)   /* (B25) walkable cell (0 or 2, as tt_vs_set_pm) on pathmap pm */
{
    uint32_t q; float sz; int c, r, v;
    if (pm >= 256u) return 0;
    q = MEM32(0x41F428u + 0x1088u + 4u * pm); if (!vs_pm_ok(q)) return 0;
    sz = (float)(int32_t)MEM32(q + 0x68); if (!(sz > 0.0f)) return 0;
    c = (int)floorf((x - MEMF(q + 0x48)) / sz); r = (int)floorf((y - MEMF(q + 0x4C)) / sz);
    if (c < 0 || r < 0 || c >= (int)MEM32(q + 0x70) || r >= (int)MEM32(q + 0x74)) return 0;
    v = (MEM8(MEM32(q + 0x6Cu) + (uint32_t)((int)MEM32(q + 0x70) * r + c)) >> 2) & 3;
    return v == 0 || v == 2;
}
static uint32_t sv_pm_near25(const float *p)   /* (B25) the pathmap of the hero nearest p (~0: none) */
{
    int w; float best = 1e18f; uint32_t pm = ~0u;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy;
        if (h < 0x10000u || h >= 0x88000000u) continue;
        dx = p[0] - MEMF(h + 0xF0); dy = p[1] - MEMF(h + 0xF4);
        if (dx * dx + dy * dy < best) { best = dx * dx + dy * dy; pm = MEM32(h + 0x2ECu); } }
    return pm;
}
static int sv_pm_ok25(const float *p)   /* (B25) on the hero's pathmap (any spot when he has none) */
{ uint32_t pm = sv_pm_near25(p); return sv_old25() || !getenv("TT_VS_SVPM") || pm >= 256u || sv_pm_walk25(pm, p[0], p[1]); }
static void sv_gdump25(uint32_t c)   /* (B25 research, TT_VS_SVGRAPH) one dump per brain graph */
{
    static uint32_t seen[16]; static int ns; uint32_t g = MEM32(c + 0x50), nd, d; unsigned i, n, k; int s;
    if (!coop_va_ok(g, 0x480u)) return;
    for (s = 0; s < ns; s++) if (seen[s] == g) return;
    if (ns >= 16) return; seen[ns++] = g;
    tt_dbg("[GRAPH] G %08X vt %08X states %u groups %u (c %08X e %08X)\n", g, MEM32(g), MEM32(g + 0x170), MEM32(g + 0x174), c, MEM32(c + 4));
    tt_dbg("[GRAPH] filters 19CA08 %08X:%08X 19CA10 %08X:%08X 19CA18 %08X:%08X block c+48 %08X:%08X\n", MEM32(0x19CA0Cu), MEM32(0x19CA08u), MEM32(0x19CA14u), MEM32(0x19CA10u), MEM32(0x19CA1Cu), MEM32(0x19CA18u), MEM32(c + 0x4C), MEM32(c + 0x48));
    n = MEM32(g + 0x170); if (n > 64u) n = 64u;
    for (i = 0; i < n; i++) { uint32_t p = MEM32(g + 0x178u + 4u * i);
        if (coop_va_ok(p, 16u)) tt_dbg("[GRAPH]  state %u desc %08X: %08X %08X %08X %08X\n", i, p, MEM32(p), MEM32(p + 4), MEM32(p + 8), MEM32(p + 12)); }
    n = MEM32(g + 0x174); if (n > 64u) n = 64u;
    for (i = 0; i < n; i++) tt_dbg("[GRAPH]  group %u mask %08X:%08X\n", i, MEM32(g + 0x27Cu + 8u * i), MEM32(g + 0x278u + 8u * i));
    for (nd = MEM32(g + 0x478), k = 0; coop_va_ok(nd, 0x34u) && k < 400u; nd = MEM32(nd + 0x30), k++) {
        char b[600]; int m = 0; unsigned j;
        m += snprintf(b + m, sizeof b - m, "[GRAPH]  t%u from %08X:%08X if", k, MEM32(nd + 4), MEM32(nd));
        for (j = 0; j < 32u; j++) m += snprintf(b + m, sizeof b - m, " %02X", MEM8(nd + 0x0Cu + j));
        m += snprintf(b + m, sizeof b - m, " ->");
        for (d = MEM32(nd + 0x2C), j = 0; coop_va_ok(d, 0x10u) && j < 16u && m < 560; d = MEM32(d + 0xC), j++)
            m += snprintf(b + m, sizeof b - m, " %d(%.2f)", (int32_t)MEM32(d), MEMF(d + 8));
        tt_dbg("%s\n", b); }
}
static void sv_put(uint32_t e, const float *p)
{
    MEMF(e + 0xF0) = p[0]; MEMF(e + 0xF4) = p[1]; MEMF(e + 0xF8) = p[2] + 0.5f;
    if (!getenv("TT_VS_OLDCQXPUT")) {   /* (CQXPUT) and the other copies of his place, as vs_set_position writes them: a Rohan soldier
        * by B put 60 u on was back where he stood the next second, twice running (his move starts from +0x90/+0x130/+0x140) */
        uint32_t b = MEM32(e + 0x494u), k;
        for (k = 0; k < 3u; k++) {
            MEM32(e + 0x90u + 4u * k) = MEM32(e + 0x130u + 4u * k) = MEM32(e + 0x140u + 4u * k) = MEM32(e + 0x628u + 4u * k) = MEM32(e + 0xF0u + 4u * k);
            if (b >= 0x80000000u && b < 0x88000000u) MEM32(b + 0xE8u + 4u * k) = MEM32(e + 0xF0u + 4u * k);
        }
    }
    { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, p[0], p[1]); }
    if (!sv_old25() && !!getenv("TT_VS_SVPM")) { uint32_t pm = sv_pm_near25(p); if (pm < 256u && MEM32(e + 0x2ECu) < 256u && sv_pm_walk25(pm, p[0], p[1])) MEM32(e + 0x2ECu) = pm; }   /* (B25) */
    if (getenv("TT_VS_SVPUT865")) { uint32_t xyz[3]; float z5 = p[2] + 0.5f; memcpy(&xyz[0], &p[0], 4); memcpy(&xyz[1], &p[1], 4); memcpy(&xyz[2], &z5, 4); tt_gcall(0x000865D0u, e, 3, xyz); }   /* (B25 research) */
    if (getenv("TT_VS_SVPUTRESET")) { uint32_t c = MEM32(e + 0x494), k;   /* (B25 research) the running order and path, cancelled as 0x53C50 does */
        if (coop_va_ok(c, 0x240u)) for (k = 8u; k <= 0xCu; k += 4u) { uint32_t op = MEM32(c + k); if (coop_va_ok(op, 0x10u) && !(MEM8(op) & 0x3Fu) && !MEM32(op + 8)) MEM32(op) |= 0x40u; } }
    if (getenv("TT_VS_SVPUTHOME")) { uint32_t c = MEM32(e + 0x494);   /* (B25 research) the point c+10.. goes with the orc */
        if (coop_va_ok(c, 0x240u)) { tt_dbg("[SURV] home %08X %.1f %.1f %.1f -> %.1f %.1f %.1f\n", e, MEMF(c + 0x10), MEMF(c + 0x14), MEMF(c + 0x18), p[0], p[1], p[2]); MEMF(c + 0x10) = p[0]; MEMF(c + 0x14) = p[1]; MEMF(c + 0x18) = p[2]; } }
}
/* (B25) use the same pathmaps, sector checks, learned ground and zone rules
 * as sv_spot/tt_vs_spot_from. Ring candidates additionally need a ground ray;
 * their Z is never guessed from the hero or a pathmap's bounding box. */
static int vs_spot_ok(float x, float y, float z);
static int coop_project(float wx, float wy, float wz, float *fx, float *fy);
static int sv_ruins_ok25(const float *p)   /* (B25) heroes stay put now: only the closed ruins are kept out, not the zones */
{ float dx = p[0] - 246.1f, dy = p[1] + 404.3f; if (sv26_on()) return sv26_enemy_point26(p); return !sv_zones() || sv_wave >= 10 || dx * dx + dy * dy > 60.0f * 60.0f; }
static float sv_distance25(const float *p)
{
    int w; float best = 1e9f;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d;
        if (h < 0x10000u || h >= 0x88000000u) continue;
        dx = p[0] - MEMF(h + 0xF0); dy = p[1] - MEMF(h + 0xF4); d = sqrtf(dx * dx + dy * dy);
        if (d < best) best = d;
    }
    return best;
}
static int sv_ground25(const float *p)
{
    if (!(p[0] == p[0]) || !(p[1] == p[1]) || !(p[2] == p[2]) || fabsf(p[0]) > 5000.0f || fabsf(p[1]) > 5000.0f || fabsf(p[2]) > 5000.0f) return 0;
    if (!sv_ruins_ok25(p) || (vs_arena.kill_ok && p[2] < vs_arena.kill_z + 2.0f)) return 0;
    return vs_union_walk(p[0], p[1]) == 1 && vs_spot_ok(p[0], p[1], p[2]);
}
static int sv_hidden25(const float *p, float *maxdot)
{
    uint32_t cm = MEM32(0x43B164u); int w, live = 0; float fx, fy;
    *maxdot = -1.0f;
    if (cm < 0x10000u || cm >= 0x88000000u) { *maxdot = 1.0f; return 0; }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, vx, vy, dn, vn, dot;
        if (h < 0x10000u || h >= 0x88000000u) continue;
        if (!coop_down[w]) live++;
        dx = p[0] - MEMF(h + 0xF0); dy = p[1] - MEMF(h + 0xF4);
        vx = MEMF(h + 0xF0) - MEMF(cm + 0x50); vy = MEMF(h + 0xF4) - MEMF(cm + 0x54);
        dn = sqrtf(dx * dx + dy * dy); vn = sqrtf(vx * vx + vy * vy);
        if (!(dn > 0.01f) || !(vn > 0.01f)) { *maxdot = 1.0f; return 0; }
        dot = (dx * vx + dy * vy) / (dn * vn);
        if (!(dot == dot)) { *maxdot = 1.0f; return 0; }
        if (dot > *maxdot) *maxdot = dot;
    }
    if (!live || *maxdot >= -0.2f) return 0;
    /* Also reject a point that projects on screen: shared/very distant cameras
     * can see a point behind a hero. Check feet and head, with a screen margin. */
    if (coop_project(p[0], p[1], p[2] + 0.5f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) return 0;
    if (coop_project(p[0], p[1], p[2] + 6.0f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) return 0;
    return 1;
}
static int sv_candidate25(const float *p, float lo, float hi, float *dot)
{
    float d = sv_distance25(p); int i;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float dx, dy;   /* (not on top of another orc) */
        if (!sv_standing(e)) continue;
        dx = MEMF(e + 0xF0) - p[0]; dy = MEMF(e + 0xF4) - p[1]; if (dx * dx + dy * dy < 25.0f) return 0; }
    return d >= lo && d <= hi && sv_ground25(p) && sv_pm_ok25(p) && sv_hidden25(p, dot);
}
static int sv_spot25(float *p, float lo, float hi, int fallback, int *visible, float *dot)
{
    extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p);
    int k, w, start; float q[3];
    *visible = 0; *dot = 1.0f;
    /* Exhaust the learned sites, not just repeated random draws of one site. */
    if (sv_sp_lv == coop_level_n && sv_nsp) {
        start = (int)(sv_rand() % (uint32_t)sv_nsp);
        for (k = 0; k < sv_nsp; k++) { int j = (start + k) % sv_nsp;
            if (sv_candidate25(sv_sp[j], lo, hi, dot)) { p[0] = sv_sp[j][0]; p[1] = sv_sp[j][1]; p[2] = sv_sp[j][2]; return 1; }
        }
    }
    /* Query the level's own valid sites at several distances, as sv_spot does. */
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char;
        if (h < 0x10000u || h >= 0x88000000u || coop_down[w]) continue;
        for (k = 0; k < 9; k++) {
            if (!tt_vs_spot_from(MEMF(h + 0xF0), MEMF(h + 0xF4), lo, lo + (hi - lo) * (float)k / 8.0f, hi, q)) continue;
            if (sv_candidate25(q, lo, hi, dot)) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; sv_spot_add_pt(p); return 1; }
        }
    }
    /* Sparse/new ground: probe the rear semicircle itself, at three radii.
     * Use the camera->hero direction, never the hero's facing/animation. */
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char, cm = MEM32(0x43B164u); float vx, vy, vn; int r;
        if (h < 0x10000u || h >= 0x88000000u || coop_down[w] || cm < 0x10000u || cm >= 0x88000000u) continue;
        vx = MEMF(h + 0xF0) - MEMF(cm + 0x50); vy = MEMF(h + 0xF4) - MEMF(cm + 0x54); vn = sqrtf(vx * vx + vy * vy);
        if (!(vn > 0.01f)) continue;
        vx /= vn; vy /= vn; start = (int)(sv_rand() % 25u);
        for (r = 0; r < 3; r++) for (k = 0; k < 25; k++) {
            float a = ((float)((start + k) % 25) - 12.0f) * 0.10f, ca = cosf(a), sa = sinf(a), d = lo + (hi - lo) * (float)r * 0.5f;
            float top = MEMF(h + 0xF8) + 12.0f, bottom = MEMF(h + 0xF8) - 24.0f, f;
            q[0] = MEMF(h + 0xF0) - d * (vx * ca - vy * sa); q[1] = MEMF(h + 0xF4) - d * (vx * sa + vy * ca); q[2] = MEMF(h + 0xF8);
            d = sv_distance25(q);
            if (d < lo || d > hi || !sv_ruins_ok25(q) || vs_union_walk(q[0], q[1]) != 1 || !sv_hidden25(q, dot)) continue;
            f = vs_ray(q[0], q[1], top, q[0], q[1], bottom);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            q[2] = top + (bottom - top) * f + 0.05f;
            if (sv_candidate25(q, lo, hi, dot)) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; sv_spot_add_pt(p); return 1; }
        }
    }
    /* Only live far-fetch may use the explicit visible fallback. sv_spot can
     * return lo/2 or hi*1.5: recheck its actual distance and zones, always. */
    if (fallback) for (k = 0; k < 12; k++) { float d;
        if (!sv_spot(q, lo, hi)) continue;
        d = sv_distance25(q);
        if (d < lo || d > hi || d < 20.0f || !sv_ground25(q) || !sv_pm_ok25(q)) continue;
        if (!sv_old25()) { float fx, fy;   /* (B25) never on screen, even as the last resort */
            if (coop_project(q[0], q[1], q[2] + 0.5f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) continue;
            if (coop_project(q[0], q[1], q[2] + 6.0f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) continue; }
        *visible = !sv_hidden25(q, dot); p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; return 1;
    }
    return 0;   /* risers wait for hidden ground; never rise on screen */
}
static unsigned sv_fetchnone25;   /* (B25) fetch rounds with no spot found */
static void sv_fetch25(uint32_t now)
{
    int j, moved = 0, start = sv_fetch_cursor25;
    if (now - sv_fetch_t25 < 500u || !sv_nf) return;
    sv_fetch_t25 = now;
    for (j = 0; j < sv_nf && moved < 3; j++) { int i = (start + j) % sv_nf, visible; uint32_t e = sv_f[i].e, state; float q[3], p[3], before, dot;
        sv_fetch_cursor25 = (i + 1) % sv_nf;
        if (!sv_standing(e) || coop_is_lurtz(e) || e == sv_boss_e) continue;
        state = MEM32(e + 0x408);
        if (state == 47u || state == 48u || state == 49u || state == 52u) continue;   /* same falling/down states excluded by sv_spot_sample */
        q[0] = MEMF(e + 0xF0); q[1] = MEMF(e + 0xF4); q[2] = MEMF(e + 0xF8); before = sv_distance25(q);
        if (before <= 40.0f || before >= 1e9f) continue;
        if (!sv_spot25(p, 26.0f, 34.0f, 1, &visible, &dot)) { sv_fetchnone25++; continue; }
        if (visible && !getenv("TT_VS_SVFETCHVIEW")) { sv_fetchnone25++; continue; }   /* (B25) never in front of a hero */
        sv_put(e, p); sv_f[i].far_t = 0; sv_chase25[i].e = 0; moved++;
        tt_dbg(visible ? "[SURV] fetched in view e %08X t %u batch %d distance %.1f->%.1f dot %.3f\n" : "[SURV] fetched behind e %08X t %u batch %d distance %.1f->%.1f dot %.3f\n",
            e, now, moved, before, sv_distance25(p), dot);
    }
}
static int sv_onscreen25(const float *p);
static int sv_fin3_spot(float *p)   /* (FIN3) by a hero, behind him if it can, on ground a ray finds at his height and his pathmap */
{
    static const float ang[8] = { 3.1416f, 2.6f, -2.6f, 2.0f, -2.0f, 1.4f, -1.4f, 0.0f }; static const float rad[3] = { 22.0f, 16.0f, 30.0f };
    int w, a, r, pass;
    for (pass = 0; pass < 2; pass++)
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char; float hx, hy, hz, yaw;
        if (h < 0x10000u || h >= 0x88000000u || coop_down[w]) continue;
        hx = MEMF(h + 0xF0); hy = MEMF(h + 0xF4); hz = MEMF(h + 0xF8); { float fx = MEMF(h + 0x70), fy = MEMF(h + 0x74); yaw = (fx * fx + fy * fy > 1e-6f) ? atan2f(fx, fy) : 0.0f; }   /* (its facing, as twotowers_manual.c reads it) */
        for (r = 0; r < 3; r++) for (a = 0; a < 8; a++) { float q[3], f, top = hz + 6.0f, bot = hz - 6.0f;
            q[0] = hx + rad[r] * sinf(yaw + ang[a]); q[1] = hy + rad[r] * cosf(yaw + ang[a]);
            if (vs_union_walk(q[0], q[1]) != 1) continue;
            f = vs_ray(q[0], q[1], top, q[0], q[1], bot);
            if (!(f >= 0.0f && f < 1.0f)) continue;
            q[2] = top + (bot - top) * f + 0.05f;
            if (!pass && sv_onscreen25(q)) continue;   /* first out of sight; then anywhere by him */
            p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; return 1; } }
    return 0;
}
static struct { uint32_t e, t; float z; } sv_fall203[SV_MAXF];
static void sv_u203w(uint32_t now)   /* (U203W) an orc dropping through the floor (Westfold) goes back to a hidden spot at once */
{
    int i, w; float low = 1e9f;
    if (getenv("TT_VS_OLDU203W") || !sv_nf) return;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char;
        if (h < 0x10000u || h >= 0x88000000u) continue;
        if (MEMF(h + 0xF8) < low) low = MEMF(h + 0xF8); }
    if (low >= 1e9f) return;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) { uint32_t e = sv_f[i].e; float z, p[3], dot; int visible;
        if (!e || !sv_standing(e) || e == sv_boss_e || (int32_t)MEM32(e + 0x2FC) <= 0) { sv_fall203[i].e = 0; continue; }
        z = MEMF(e + 0xF8);
        if (sv_fall203[i].e != e || now - sv_fall203[i].t > 2000u) { sv_fall203[i].e = e; sv_fall203[i].t = now; sv_fall203[i].z = z; continue; }
        if (now - sv_fall203[i].t < 400u) continue;
        if (z < low - 30.0f && sv_fall203[i].z - z > 8.0f) {
            if (getenv("TT_VS_OLDFIN3") ? sv_spot25(p, 26.0f, 34.0f, 1, &visible, &dot) : sv_fin3_spot(p)) { sv_put(e, p); sv_f[i].far_t = 0; sv_chase25[i].e = 0;
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] U203W fall rescue e %08X z %.1f heroes %.1f -> %.1f %.1f %.1f\n", e, z, low, p[0], p[1], p[2]); } }
        sv_fall203[i].t = now; sv_fall203[i].z = MEMF(e + 0xF8);
    }
}
static struct { uint32_t e, t, on; float d; } sv_pull_st25[SV_MAXF];
static uint32_t sv_pull_t25; static unsigned sv_pulls25, sv_pullseen25, sv_pullwalk25, sv_pullray25, sv_pullz25;
static int sv_onscreen25(const float *p)
{
    float fx, fy;
    if (coop_project(p[0], p[1], p[2] + 0.5f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) return 1;
    if (coop_project(p[0], p[1], p[2] + 6.0f, &fx, &fy) && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) return 1;
    return 0;
}
static void sv_pull25(uint32_t now)   /* (B25) an orc that does not come is walked to the hero by us, off screen only */
{
    int i; uint32_t dt = now - sv_pull_t25; float speed = getenv("TT_VS_SVPULLSPEED") ? (float)atof(getenv("TT_VS_SVPULLSPEED")) : 3.5f;
    sv_pull_t25 = now;
    if (!dt || dt > 1000u || !sv_nf) return;
    if (dt > 100u) dt = 100u;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) { uint32_t e = sv_f[i].e, state, h, best = 0; float p[3], q[3], d, bd = 1e9f, dx, dy, step, top, bottom, f; int w;
        if (!sv_standing(e) || coop_is_lurtz(e) || e == sv_boss_e) { sv_pull_st25[i].e = 0; continue; }
        state = MEM32(e + 0x408);
        if (state == 47u || state == 48u || state == 49u || state == 52u) { sv_pull_st25[i].e = 0; continue; }
        p[0] = MEMF(e + 0xF0); p[1] = MEMF(e + 0xF4); p[2] = MEMF(e + 0xF8);
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) { h = w ? coop_p2 : coop_first_char;
            if (h < 0x10000u || h >= 0x88000000u || coop_down[w]) continue;
            dx = MEMF(h + 0xF0) - p[0]; dy = MEMF(h + 0xF4) - p[1]; d = sqrtf(dx * dx + dy * dy);
            if (d < bd) { bd = d; best = h; } }
        if (!best || bd < (getenv("TT_VS_SVPULLNEAR") ? (float)atof(getenv("TT_VS_SVPULLNEAR")) : 2.5f) || bd > 40.0f) { sv_pull_st25[i].e = 0; continue; }
        if (sv_pull_st25[i].e != e) { sv_pull_st25[i].e = e; sv_pull_st25[i].t = now; sv_pull_st25[i].d = bd; sv_pull_st25[i].on = 0; continue; }
        if (!sv_pull_st25[i].on) {
            if (sv_pull_st25[i].d - bd >= 1.0f) { sv_pull_st25[i].t = now; sv_pull_st25[i].d = bd; continue; }   /* it comes by itself */
            if (now - sv_pull_st25[i].t < 1500u) continue; }
        { int hid = sv26_on() || !!getenv("TT_VS_SVPULLHIDDEN"), seen = sv26_on() ? sv26_seen(p) : sv_onscreen25(p);   /* (B25) on screen too, unless TT_VS_SVPULLHIDDEN */
          if (seen && hid) { if (sv_pull_st25[i].on) { sv_pull_st25[i].on = 0; sv_pull_st25[i].t = now; sv_pull_st25[i].d = bd; } continue; }
          if (seen) sv_pullseen25++; }
        dx = (MEMF(best + 0xF0) - p[0]) / bd; dy = (MEMF(best + 0xF4) - p[1]) / bd; step = speed * (float)dt / 1000.0f;
        { static const float turn[7] = { 0.0f, 0.5f, -0.5f, 1.0f, -1.0f, 1.5f, -1.5f }; int k, ok = 0;   /* (B25) slide along walls */
          for (k = 0; k < 7 && !ok; k++) { float ca = cosf(turn[k]), sa = sinf(turn[k]);
              q[0] = p[0] + (dx * ca - dy * sa) * step; q[1] = p[1] + (dx * sa + dy * ca) * step; q[2] = p[2];
              ok = vs_union_walk(q[0], q[1]) == 1 && sv_ruins_ok25(q); }
          if (!ok && vs_union_walk(p[0], p[1]) != 1) { q[0] = p[0] + dx * step; q[1] = p[1] + dy * step; q[2] = p[2]; ok = sv_ruins_ok25(q); }
          if (!ok) { sv_pullwalk25++; continue; } }
        top = p[2] + 1.5f; bottom = p[2] - 3.0f; f = vs_ray(q[0], q[1], top, q[0], q[1], bottom);
        if (!(f >= 0.0f && f < 1.0f)) { sv_pullray25++; q[2] = p[2]; }   /* (B25) walkable already: keep Z */
        else q[2] = top + (bottom - top) * f + 0.05f;
        if (fabsf(q[2] - p[2]) > 2.0f && ++sv_pullz25) continue;
        if ((sv26_on() && sv26_seen(q)) || (getenv("TT_VS_SVPULLHIDDEN") && sv_onscreen25(q))) continue;
        MEMF(e + 0xF0) = q[0]; MEMF(e + 0xF4) = q[1]; MEMF(e + 0xF8) = q[2];
        { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, q[0], q[1]); }
        if (!sv_pull_st25[i].on) { sv_pull_st25[i].on = 1; sv_pulls25++;
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] pulled e %08X t %u d %.1f state %u\n", e, now, bd, MEM32(MEM32(e + 0x494) + 0x58)); }
    }
}
static uint32_t sv_wtrace_t25;
static void sv_walktrace25(uint32_t now)   /* (B25 research, B25_CAMINAR.md 8) */
{
    int i, tr = !!getenv("TT_VS_SVWALKTRACE"), fix = !!getenv("TT_VS_SVWALK19");
    if (!tr && !fix) return;
    if (now - sv_wtrace_t25 < 100u) return;
    sv_wtrace_t25 = now;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c, op, p;
        if (!sv_standing(e)) continue;
        c = MEM32(e + 0x494); if (!coop_va_ok(c, 0x240u) || MEM32(c + 4) != e) continue;
        op = MEM32(c + 8); if (!coop_va_ok(op, 0x50u) || (MEM32(op) & 0x3Fu) != 8u) continue;
        p = MEM32(c + 0xC);
        if (fix && (MEM32(op) & 0xC0u) == 0x80u && (MEM32(e + 0x428) & 0x02000000u)) { uint32_t n = 0x19u;
            MEM32(e + 0x428) &= ~0x02000000u; tt_gcall(0x00053090u, e + 0x3D8u, 1, &n);
            if (tr) tt_dbg("[WALK] %u e %08X unmasked 19 -> 3E0 %08X\n", now, e, MEM32(e + 0x3E0)); }
        if (tr) tt_dbg("[WALK] %u e %08X st %u op %08X [%08X o18 %08X o8 %08X o1C %08X tol %.1f b44 %u b45 %u b46 %u wp %.1f %.1f] p %08X [%08X b44 %u] 428 %08X:%08X 3E0 %08X 408 %u 41C %08X E8 %.2f F0 %.1f %.1f 140 %.1f %.1f c10 %.1f %.1f 110 %08X 124 %08X c0 %08X\n",
            now, e, MEM32(c + 0x58), op, MEM32(op), MEM32(op + 0x18), MEM32(op + 8), MEM32(op + 0x1C), MEMF(op + 0x40), MEM8(op + 0x44), MEM8(op + 0x45), MEM8(op + 0x46), MEMF(op + 0x30), MEMF(op + 0x34),
            p, coop_va_ok(p, 0x50u) ? MEM32(p) : 0u, coop_va_ok(p, 0x50u) ? MEM8(p + 0x44) : 0xFFu,
            MEM32(e + 0x428), MEM32(e + 0x42C), MEM32(e + 0x3E0), MEM32(e + 0x408), MEM32(e + 0x41C), MEMF(e + 0xE8), MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0x140), MEMF(e + 0x144), MEMF(c + 0x10), MEMF(c + 0x14), MEM32(e + 0x110), MEM32(e + 0x124), MEM32(c));
    }
}
static void sv_heal(int w, int pct)
{
    uint32_t a = w ? coop_p2 : coop_first_char; int32_t mx, h;
    if (a < 0x10000u || coop_down[w]) return;
    mx = (int32_t)MEM32(a + 0x300); h = mx * pct / 100;
    if (sv30_enabled("TT_VS_SVNOHALFHEAL")) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] direct heal P%d pct %d hp %d -> %d\n", w + 1, pct, h, h / 2);
        h /= 2;
    }
    h += (int32_t)MEM32(a + 0x2FC); MEM32(a + 0x2FC) = (uint32_t)(h > mx ? mx : h);
}
static void sv_ammo(int w, int n)
{
    uint32_t a = w ? coop_p2 : coop_first_char; extern int tt_vs_no_ranged(void);
    if (a < 0x10000u || tt_vs_no_ranged()) return;
    if ((int)(MEM32(a + 0x304) & 0xFFFF) < n) MEM32(a + 0x304) = (MEM32(a + 0x304) & 0xFFFF0000u) | (uint32_t)(n & 0xFFFF);
}
static void sv_ammo_add(int w, int n)
{
    uint32_t a = w ? coop_p2 : coop_first_char; int h; extern int tt_vs_no_ranged(void);
    if (sv_old24() || a < 0x10000u || (w == 1 && sv_solo()) || tt_vs_no_ranged()) return;
    h = (int)(MEM32(a + 0x304) & 0xFFFFu) + n; if (h > 99) h = 99;
    MEM32(a + 0x304) = (MEM32(a + 0x304) & 0xFFFF0000u) | (uint32_t)h;
}
static void sv9_bonus(double pts);
static int sv9_pts_ok(void);
static void sv_revive(int w, int by)   /* a fallen hero up, at half health */
{
    uint32_t a = w ? coop_p2 : coop_first_char; char t[48];
    if (a < 0x10000u || !coop_down[w]) return;
    sv26_invalidate26(w);
    coop_respawn(w); MEM32(a + 0x2FC) = MEM32(a + 0x300) / 2u; vs_fell[w] = 0;
    if (by >= 0) { sv_revs[by]++; if (!getenv("TT_VS_OLDF9C") && sv26_on() && sv9_pts_ok()) sv9_bonus(100.0);   /* (F9C) BO: points for the revive */
        snprintf(t, sizeof t, tt_mode_text("P%d REVIVED BY P%d", "P%d REANIMADO POR P%d"), w + 1, by + 1); } else snprintf(t, sizeof t, tt_mode_text("P%d IS UP AGAIN", "P%d VUELVE AL COMBATE"), w + 1);
    vs_big_next = vs10_col(w); vs_say_big(t, 2000u); sv_msg_until = coop_now() + 2000u;
}
static void sv_rise(uint32_t now)   /* (B22) a life spent: the fallen up again at a random point of the map, away from the orcs */
{
    float p[3], best[3], bd = -1.0f, x0 = coop_first_char >= 0x10000u ? MEMF(coop_first_char + 0xF0) : 0.0f, y0 = coop_first_char >= 0x10000u ? MEMF(coop_first_char + 0xF4) : 0.0f; int k, i, w, got = 0; char t[64];
    if (sv26_on()) { sv26_place(sv26_checkpoint26(), 1); return; }
    for (k = 0; k < 14; k++) { float d = 1e9f;
        if (!tt_vs_random_spot(p, sv_rand() ^ ((uint32_t)k * 2246822519u))) continue;
        for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float dx, dy; if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u) || SV_GONE(e)) continue;
            dx = MEMF(e + 0xF0) - p[0]; dy = MEMF(e + 0xF4) - p[1]; if (dx * dx + dy * dy < d) d = dx * dx + dy * dy; }
        if ((p[0] - x0) * (p[0] - x0) + (p[1] - y0) * (p[1] - y0) < 40.0f * 40.0f) d *= 0.25f;   /* (not where he fell) */
        if (d > bd) { bd = d; best[0] = p[0]; best[1] = p[1]; best[2] = p[2]; got = 1; }
        if (d > 35.0f * 35.0f && k >= 3) break; }
    if (!got) { best[0] = x0; best[1] = y0; best[2] = coop_first_char >= 0x10000u ? MEMF(coop_first_char + 0xF8) : 0.0f; }
    for (w = 0; w < 2; w++) { uint32_t a = w ? coop_p2 : coop_first_char; float q[3];
        if (a < 0x10000u || (w == 1 && sv_solo())) continue;
        if (coop_down[w]) coop_respawn(w);
        MEM32(a + 0x2FC) = MEM32(a + 0x300) / 2u; vs_fell[w] = 0;
        q[0] = best[0]; q[1] = best[1]; q[2] = best[2];
        if (w == 1) { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); if (!tt_vs_spot_from(best[0], best[1], 3.0f, 5.0f, 14.0f, q)) { q[0] = best[0] + 3.0f; q[1] = best[1]; q[2] = best[2]; } }
        vs_safe[w][0] = q[0]; vs_safe[w][1] = q[1]; vs_safe[w][2] = q[2]; vs_safe_ok[w] = 1;
        q[2] += vs_lift() * 0.5f; vs_set_position(a, q); }
    for (k = 0; k < 8; k++) { float d = 16.0f + 5.0f * (float)k, q[3]; extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); if (tt_vs_spot_from(best[0], best[1], d - 4.0f, d, d + 6.0f, q)) sv_spot_add_pt(q); }
    if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("BACK ELSEWHERE - %d %s LEFT", "REAPARECES - QUEDAN %d %s"), sv_lives, sv_lives == 1 ? tt_mode_text("LIFE", "VIDA") : tt_mode_text("LIVES", "VIDAS"));
    else snprintf(t, sizeof t, tt_mode_text("BOTH BACK ELSEWHERE - %d %s LEFT", "REAPARECEIS - QUEDAN %d %s"), sv_lives, sv_lives == 1 ? tt_mode_text("LIFE", "VIDA") : tt_mode_text("LIVES", "VIDAS"));
    vs_big_next = 0xFF40FF80u; vs_say_big(t, 2600u); sv_msg_until = now + 2600u;
    tt_dbg("[SURV] a life spent: up again at %.1f %.1f %.1f, %.0f from the nearest orc, %.0f from where he fell (%d left)\n", best[0], best[1], best[2], bd >= 0 ? sqrtf(bd) : -1.0f,
           sqrtf((best[0] - x0) * (best[0] - x0) + (best[1] - y0) * (best[1] - y0)), sv_lives);
}
/* (SV12A) the lean Survival: the F9-F11 specials off through their own switches; TT_VS_OLDSV12=1 all on as before */
static void sv12_lean_init(void)
{
    static int done; static char kv[48][32]; static const char *const cut[] = { "F9B", "F9E", "F9G", "F9I", "F9K", "F9N", "F9L", "F9Y", "F9V", "F9M", "F9W", "F10A", "F10B", "F10D", "F10E", "F10F", "F10J", "F10L", "F10N", "F10O", "F10S", "F10T", "F10V", "F10W", "F11A", "F11C", "F11D", "F11E", "F11F", "F11G", "F11H", "F11I", "F11J", "F11K", "F11L", "F11M", "F11N", "F11O", "F11P", "F11Q", "F11R", "F11S" };
    int i, n = 0;
    if (done) return;
    done = 1;
    if (getenv("TT_VS_OLDSV12")) { tt_dbg("[SV12A] lean Survival off (TT_VS_OLDSV12)\n"); return; }
    for (i = 0; i < (int)(sizeof cut / sizeof cut[0]) && i < 48; ++i) {
        char k[32]; snprintf(k, sizeof k, "TT_VS_OLD%s", cut[i]);
        if (getenv(k)) continue;
        snprintf(kv[i], sizeof kv[i], "%s=1", k); _putenv(kv[i]); ++n;
    }
    tt_dbg("[SV12A] lean Survival: %d invented specials off (TT_VS_OLDSV12=1 to keep them)\n", n);
}
/* (F9A) Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off */
static int sv9_on(void) { sv12_lean_init(); return !getenv("TT_VS_OLDF9A") && !sv_old24() && !sv_noloot(); }
enum { SV9_FURY, SV9_HORN, SV9_ARROWS, SV9_DOUBLE, SV9_IRA, SV9_BONUS, SV9_ATHELAS, SV9_CAPA, SV9_BLESS, SV9_FAIR, SV9_HUORN, SV9_KINDS };   /* (F10K) the huorns */   /* (F9R) the cloak */
#define SV9_LIFE 25000u
#define SV9_MAXD 6
static struct { float p[3]; int kind; uint32_t t; } sv9_drop[SV9_MAXD];
static int sv9_nd, sv9_wave_n, sv9_wave_at = -1, sv9_force = -1, sv9_prev, sv9_hurt_wave = -1, sv9_ira_kills;
static unsigned sv9_lv = ~0u;
static uint32_t sv9_from, sv9_ira_until;
static uint32_t sv9r_until;   /* (F9R) the elven cloak's end */
static uint32_t sv9t_until; static int sv9t_left;   /* (F9T) the fair's end, its cheap rolls left */
static int sv10k_wave = -1, sv10k_n, sv10k_slain;   /* (F10K) the huorns: the wave they came, times, orcs felled */
#define SV10K_R 20.0f
static int sv30_enabled(const char *off);   /* (F9T) */
static void sv_loot(int who, int elite);
static void sv9_bonus(double pts);   /* defined after sv30_xp */
static int sv9e_up(int w);   /* (F9S) defined with the relics */
static void sv_sfx25(int kind);   /* (F9S) */
static int sv9_pts_ok(void);
static void sv9b_kill(int who);   /* (F9B) combos and the wave's trial */
static void sv9b_wave_start(void);
static void sv9b_wave_done(uint32_t now);
static void sv9b_frame(uint32_t now);
static int sv9b_hud(char *t, int n, uint32_t now);
static int sv9c_bcombo[2], sv9c_trials, sv9c_boxes;   /* (F9C) the end's stats */
static int sv9c_on(void) { sv12_lean_init(); return !getenv("TT_VS_OLDF9C"); }
static int sv9d_sharp, sv9d_carriers;   /* (F9D) the blade's level (player 1), carriers slain */
static uint32_t sv9d_car, sv9d_car_t;
static int sv9d_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9D"); }
static void sv9d_frame(uint32_t now);
static void sv9d_kill(uint32_t e, int who);
static void sv9e_frame(uint32_t now);   /* (F9E) */
static int sv9e_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9E"); }
static int sv9e_n, sv9e_last = -100, sv9e_done;
static int32_t sv9f_hit(int i, uint32_t e, int32_t h, uint32_t now);   /* (F9F) */
static void sv9g_frame(uint32_t now);   /* (F9G) */
static void sv9g_kill(int who);
static int sv9g_hud(char *t, int n);
static int sv9g_told, sv9g_up, sv9g_sum;
static void sv9i_frame(uint32_t now);   /* (F9I) */
static void sv9i_kill(uint32_t e, int who);
static void sv9j_frame(uint32_t now);   /* (F9J) */
static void sv9k_frame(uint32_t now);   /* (F9K) */
static void sv9l_frame(uint32_t now);   /* (F9L) */
static void sv9m_frame(uint32_t now);   /* (F9M) */
static void sv9n_frame(uint32_t now);   /* (F9N) the Palantir's pact */
static void sv9n_wave_start(void);
static void sv9n_wave_done(void);
static int sv9n_hud(char *t, int n, uint32_t now);
static int sv9n_last = -100, sv9n_kept, sv9n_broken, sv9n_pact = -1;
static void sv9m_kill(uint32_t e, int who);
static int sv9u_charge, sv9u_used;   /* (F9U) the phial: its charge (100 full), times spent */
static void sv9u_kill(int who, int el, int boss);
static void sv9u_frame(uint32_t now);
static int sv9v_parts, sv9v_owner = -1, sv9v_wave = -1; static float sv9v_dur, sv9v_dur0, sv9v_p[3]; static uint32_t sv9v_until;   /* (F9V) */
static void sv9v_kill(uint32_t e, int el, int boss);
static void sv9v_frame(uint32_t now);
static uint32_t sv9w_e, sv9w_fuse_t; static int sv9w_wave = -1, sv9w_n, sv9w_pend, sv9w_self; static float sv9w_p[3];   /* (F9W) the sapper */
static void sv9w_kill(uint32_t e, int who);
static void sv9w_frame(uint32_t now);
static int sv9x_have = -1, sv9x_kind = -1, sv9x_gwave = -1, sv9x_used; static uint32_t sv9x_until, sv9x_regen_t;   /* (F9X) the elixirs: held, drunk */
static void sv9x_frame(uint32_t now);
static int sv9x_on(void);
static const char *sv9x_short(int k);
static uint32_t sv9m_e; static int sv9m_wave = -1, sv9m_n;
/* (F10Q) one role per orc: is he already a special (carrier, banner, sapper, named nemesis, horn, shaman)? */
static int sv10q_taken(uint32_t e)
{
    if (!e || getenv("TT_VS_OLDF10Q")) return 0;
    return e == sv9d_car || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || e == sv10o_e;
}
static int sv9l_hud(char *t, int n, uint32_t now);
static uint32_t sv9l_until; static int sv9l_n;
static void sv9k_wave_start(void);
static int sv9k_hud(char *t, int n, uint32_t now);
static int sv9k_done, sv9k_offer = -100;
static int sv9i_rev;
static int sv9f_told, sv9f_slain;
static uint32_t sv9e_gone;
static int sv_fix25(const char *off);
static int32_t sv9d_hit(uint32_t e, int32_t dealt, int32_t h)   /* a blow player 1 landed: the blade's extra; the health after */
{
    uint32_t args[2]; int32_t extra;
    if (!sv9d_on() || sv9d_sharp <= 0 || dealt <= 0 || h <= 0 || !sv_fix25("TT_VS_SVNOFURYKILL")) return h;
    if (coop_lastdmg_who(e) != 1 || coop_first_char < 0x10000u || MEM32(e + 0x4BC) != coop_first_char) return h;
    extra = (int32_t)((int64_t)dealt * 30 * sv9d_sharp / 100); if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, 1);
    tt_gcall(0x00084220u, e, 2, args);
    return (int32_t)MEM32(e + 0x2FC);
}
static int32_t sv9x_hit(uint32_t e, int32_t dealt, int32_t h)   /* (F9X) MIRUVOR: a blow player 1 landed +50 %; the health after */
{
    uint32_t args[2]; int32_t extra;
    if (!sv9x_on() || sv9x_kind != 2 || (int32_t)(sv9x_until - coop_now()) <= 0 || dealt <= 0 || h <= 0 || !sv_fix25("TT_VS_SVNOFURYKILL")) return h;
    if (coop_lastdmg_who(e) != 1 || coop_first_char < 0x10000u || MEM32(e + 0x4BC) != coop_first_char) return h;
    extra = dealt / 2; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, 1);
    tt_gcall(0x00084220u, e, 2, args);
    return (int32_t)MEM32(e + 0x2FC);
}
static const char *sv9_name(int k)
{
    static const char *const en[SV9_KINDS] = { "FURY", "HORN", "ARROWS", "POINTS X2", "WRATH", "BOUNTY", "ATHELAS", "ELVEN CLOAK", "BLESSING", "FAIR", "HUORNS" };
    static const char *const es[SV9_KINDS] = { "FURIA", "CUERNO", "FLECHAS", "PUNTOS X2", "IRA", "BOTIN", "ATHELAS", "CAPA ELFICA", "BENDICION", "FERIA", "HUORNOS" };
    if (k == SV9_HUORN && sv_evil()) return tt_mode_text("NAZGUL SCREAM", "GRITO NAZGUL");   /* (F10K) */
    return k >= 0 && k < SV9_KINDS ? tt_mode_text(en[k], es[k]) : "";
}
static uint32_t sv9_col(int k)   /* ABGR */
{
    static const uint32_t c[SV9_KINDS] = { 0xFF3030FFu, 0xFF40A0FFu, 0xFFFFE040u, 0xFF40E0FFu, 0xFFFF50C0u, 0xFF40C0FFu, 0xFF40FF80u, 0xFFE8E0A0u, 0xFFA0FFFFu, 0xFF60FFFFu, 0xFF30B050u };   /* (F10K) huorns: deep green */
    return k >= 0 && k < SV9_KINDS ? c[k] : 0xFFFFFFFFu;
}
static int sv9_ok(int k)
{
    extern int tt_vs_no_ranged(void);
    if (k == SV9_ARROWS) return !tt_vs_no_ranged();
    if (k == SV9_DOUBLE) return !sv26_on() || sv9_pts_ok();
    if (k == SV9_BONUS) return sv26_on() && sv9_pts_ok();
    if (k == SV9_CAPA) return !getenv("TT_VS_OLDF9R");   /* (F9R) */
    if (k == SV9_HUORN) return !getenv("TT_VS_OLDF10K") && sv_wave - sv_base >= 4 && sv10k_wave != sv_wave;   /* (F10K) late, one a wave */
    if (k == SV9_FAIR)   /* (F9T) the box for sale, from the 3rd wave, one fair at a time */
        return !getenv("TT_VS_OLDF9T") && sv9c_on() && sv30_enabled("TT_VS_SVNOSHOP") && sv_wave - sv_base >= 2 && !sv9t_until;
    if (k == SV9_BLESS) {   /* (F9S) late, and something left to give */
        int w, u, room = 0;
        if (getenv("TT_VS_OLDF9S") || sv_noup() || sv_wave - sv_base < 4) return 0;
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) for (u = 0; u < 4; u++) if (sv_up[w][u] < 3 && (u != SVU_QUICK || !sv_solo())) room = 1;
        return room;
    }
    return 1;
}
static int sv9_roll(void)
{
    static const int w[SV9_KINDS] = { 16, 12, 14, 16, 12, 16, 14, 10, 6, 8, 5 };
    int k = SV9_FURY, tries, tot, r, j, dup;
    for (tries = 0; tries < 3; tries++) {
        for (tot = 0, k = 0; k < SV9_KINDS; k++) if (sv9_ok(k)) tot += w[k];
        if (tot <= 0) return SV9_FURY;
        r = (int)(sv_rand() % (uint32_t)tot);
        for (k = 0; k < SV9_KINDS; k++) { if (!sv9_ok(k)) continue; if (r < w[k]) break; r -= w[k]; }
        if (k >= SV9_KINDS) k = SV9_FURY;
        for (dup = 0, j = 0; j < sv9_nd; j++) if (sv9_drop[j].kind == k) dup = 1;
        if (!dup) break;
    }
    return k;
}
static void sv9_spawn(int who, int elite)   /* the loot laid where the orc fell */
{
    extern int tt_split_marks_views(void);
    uint32_t e = sv9_from, now = coop_now(); int k, i;
    sv9_from = 0;
    if (sv9_lv != coop_level_n) { sv9_lv = coop_level_n; sv9_nd = 0; }
    if (sv9_wave_at != sv_wave) { sv9_wave_at = sv_wave; sv9_wave_n = 0; }
    if (sv9_wave_n >= (elite ? 8 : 4)) return;   /* (BO: a few a round; elites up to 8) */
    k = sv9_roll();
    if (!coop_va_ok(e, 0x500u) || tt_split_marks_views()) { sv9_force = k; sv_loot(who, 1); return; }   /* nowhere to show it: at once */
    if (sv9_nd < SV9_MAXD) i = sv9_nd++;
    else { int j; for (i = 0, j = 1; j < sv9_nd; j++) if (now - sv9_drop[j].t > now - sv9_drop[i].t) i = j; }   /* the oldest gives way */
    sv9_drop[i].p[0] = MEMF(e + 0xF0); sv9_drop[i].p[1] = MEMF(e + 0xF4); sv9_drop[i].p[2] = MEMF(e + 0xF8);
    sv9_drop[i].kind = k; sv9_drop[i].t = now | 1u;
    sv9_wave_n++;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] drop %s at %.1f %.1f %.1f wave %d (%d this wave)\n", sv9_name(k), sv9_drop[i].p[0], sv9_drop[i].p[1], sv9_drop[i].p[2], sv_wave, sv9_wave_n);
}
static void sv9_frame(uint32_t now)   /* taken by stepping on it; gone after 25 s */
{
    int i, w;
    if (!sv9_on()) { sv9_nd = 0; return; }
    if (sv9_lv != coop_level_n) { sv9_lv = coop_level_n; sv9_nd = 0; }
    for (i = 0; i < sv9_nd; ) {
        int took = -1;
        if (now - sv9_drop[i].t >= SV9_LIFE) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] drop %s gone untaken\n", sv9_name(sv9_drop[i].kind));
            sv9_drop[i] = sv9_drop[--sv9_nd]; continue;
        }
        for (w = 0; w < (sv_solo() ? 1 : 2) && took < 0; w++) {
            uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
            if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
            dx = MEMF(a + 0xF0) - sv9_drop[i].p[0]; dy = MEMF(a + 0xF4) - sv9_drop[i].p[1]; dz = MEMF(a + 0xF8) - sv9_drop[i].p[2];
            if (dx * dx + dy * dy <= 9.0f && dz * dz < 16.0f) took = w;
        }
        if (took >= 0) {
            int k = sv9_drop[i].kind;
            sv9_drop[i] = sv9_drop[--sv9_nd];
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] P%d took %s\n", took + 1, sv9_name(k));
            sv9_force = k; sv_loot(took, 1);
            continue;
        }
        i++;
    }
}
static void sv9_apply_new(int who, int k)   /* the kinds Black Ops lent: WRATH, BOUNTY, ATHELAS */
{
    uint32_t now = coop_now(); char t[64]; int i, w;
    if (k == SV9_IRA) {
        sv9_ira_until = now + 10000u; sv9_ira_kills = 0;
        for (i = 0; i < sv_nf; i++) sv_f[i].last_hp = sv_standing(sv_f[i].e) ? (int32_t)MEM32(sv_f[i].e + 0x2FC) : 0;
        snprintf(t, sizeof t, "%s", tt_mode_text("WRATH! 10 S: EVERY BLOW KILLS", "IRA! 10 S: CADA GOLPE MATA"));
    } else if (k == SV9_BONUS) {
        int b = 150 + 30 * sv_wave; if (b > 600) b = 600;
        sv9_bonus((double)b);
        snprintf(t, sizeof t, tt_mode_text("BOUNTY! +%d POINTS", "BOTIN! +%d PUNTOS"), b);
    } else if (k == SV9_FAIR) {   /* (F9T) */
        sv9t_until = (now + 30000u) | 1u; sv9t_left = 3;
        snprintf(t, sizeof t, "%s", tt_mode_text("FAIR! MYSTERY BOX AT 100 (30 S)", "FERIA! COFRE A 100 PUNTOS (30 S)"));
        sv_sfx25(3);
    } else if (k == SV9_BLESS) {   /* (F9S) */
        static const char *const un[4] = { "TOUGHER", "LIFE LEECH", "ARCHER", "QUICK REVIVER" };
        static const char *const ue[4] = { "RESISTENCIA", "ROBO DE VIDA", "ARQUERO", "REANIMACION RAPIDA" };
        int got = -1, n = 0, u;
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) if ((u = sv9e_up(w)) >= 0) { ++n; if (got < 0) got = u; }
        if (sv_solo() && got >= 0) snprintf(t, sizeof t, tt_mode_text("BLESSING! FREE %s (%d/3)", "BENDICION! %s GRATIS (%d/3)"), tt_mode_text(un[got], ue[got]), sv_up[0][got]);
        else if (n > 0) snprintf(t, sizeof t, "%s", tt_mode_text("BLESSING! A FREE UPGRADE EACH", "BENDICION! UNA MEJORA GRATIS CADA UNO"));
        else { sv_heal(0, 200); if (!sv_solo()) sv_heal(1, 200); snprintf(t, sizeof t, "%s", tt_mode_text("BLESSING! FULL HEALTH", "BENDICION! VIDA LLENA")); }
        sv_sfx25(3);
    } else if (k == SV9_HUORN) {   /* (F10K) BO's NUKE: the orcs round the hero fall */
        uint32_t a = who ? coop_p2 : coop_first_char; int slain = 0, hit = 0;
        sv10k_wave = sv_wave; ++sv10k_n;
        for (i = 0; a >= 0x10000u && i < sv_nf && i < SV_MAXF; i++) {
            uint32_t e = sv_f[i].e, args[2]; float dx, dy, dz; int32_t h, mx;
            if (!sv_standing(e) || e == sv_boss_e || !coop_va_ok(e, 0x530u) || (h = (int32_t)MEM32(e + 0x2FC)) <= 0) continue;
            dx = MEMF(e + 0xF0) - MEMF(a + 0xF0); dy = MEMF(e + 0xF4) - MEMF(a + 0xF4); dz = MEMF(e + 0xF8) - MEMF(a + 0xF8);
            if (dx * dx + dy * dy > SV10K_R * SV10K_R || dz * dz > 64.0f) continue;
            mx = (int32_t)MEM32(e + 0x300); if (mx < h) mx = h;
            args[0] = (uint32_t)(sv_f[i].elite ? mx * 6 / 10 + 1 : h + 10); args[1] = 0;   /* (an elite: 60 %) */
            MEM32(e + 0x4BC) = a; MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who + 1);
            tt_gcall(0x00084220u, e, 2, args);
            h = (int32_t)MEM32(e + 0x2FC);
            sv_f[i].last_hp = h > 0 ? h : 0;   /* (no blade's or wrath's extras on it) */
            ++hit; if (h <= 0) ++slain;
        }
        sv10k_slain += slain;
        sv_sfx25(2);
        snprintf(t, sizeof t, sv_evil() ? tt_mode_text("NAZGUL SCREAM! %d FELL", "GRITO NAZGUL! %d CAIDOS")
            : tt_mode_text("HUORNS! %d ORCS FELL", "HUORNOS! %d ORCOS CAIDOS"), slain);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10K] P%d huorns hit %d slain %d wave %d run %d\n", who + 1, hit, slain, sv_wave, sv10k_slain);
    } else if (k == SV9_CAPA) {   /* (F9R) */
        sv9r_until = (now + 8000u) | 1u;
        snprintf(t, sizeof t, "%s", sv_solo() ? tt_mode_text("ELVEN CLOAK! 8 S UNHARMED", "CAPA ELFICA! 8 S SIN DANO")
            : tt_mode_text("ELVEN CLOAKS! 8 S UNHARMED", "CAPAS ELFICAS! 8 S SIN DANO"));
    } else {
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) { if (sv_dn(w)) sv_revive(w, -1); else sv_heal(w, 50); }
        snprintf(t, sizeof t, "%s", sv_solo() ? tt_mode_text("ATHELAS! HEALTH", "ATHELAS! CURACION") : tt_mode_text("ATHELAS! HEALTH FOR ALL", "ATHELAS! CURACION PARA TODOS"));
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] P%d loot: %s\n", who + 1, sv9_name(k));
    vs_big_next = vs10_col(who); vs_say_big(t, 2200u); sv_msg_until = now + 2200u;
}
/* Finish timed loot also on replacement, wave reset and run end: no lost measurements. */
static void sv_loot_end(int fury)
{
    if (sv_old24()) return;
    if (fury && sv_fury_until) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d loot: %s extra damage %u\n", sv_fury_who + 1, "FURY", sv_fury_damage);
        sv_fury_until = 0; sv_fury_damage = 0; }
    if (!fury && sv_double_until) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d loot: %s extra kills %u\n", sv_double_who + 1, "DOUBLE", sv_double_extra);
        sv_double_until = 0; sv_double_extra = 0; }
}
static void sv_loot_clear(void)
{
    if (sv_old24()) return;
    sv_loot_end(1); sv_loot_end(0);
    if (sv9_ira_until && getenv("TT_VS_SVLOG")) tt_dbg("[F9A] WRATH ended early: %d kills\n", sv9_ira_kills);
    sv9_ira_until = 0;   /* (F9A) */
    sv9r_until = 0;   /* (F9R) */
    sv9t_until = 0; sv9t_left = 0;   /* (F9T) */
}
static int sv9r_shield(uint32_t self)   /* (F9R) 1: a blow on a hero under the cloak, to be 0 */
{
    if (!sv9r_until || getenv("TT_VS_OLDF9R") || !tt_vs_survival() || !sv_on() || sv_over || self < 0x10000u) return 0;
    if ((int32_t)(coop_now() - sv9r_until) >= 0) return 0;
    return self == coop_first_char || (coop_p2 >= 0x10000u && self == coop_p2);
}
static void sv_loot_frame(uint32_t now)
{
    int i;
    if (sv_old24()) return;
    if (sv_noloot()) { sv_loot_clear(); return; }
    if (sv_fury_until && (int32_t)(now - sv_fury_until) >= 0) sv_loot_end(1);
    if (sv_double_until && (int32_t)(now - sv_double_until) >= 0) sv_loot_end(0);
    if (sv9_ira_until && (int32_t)(now - sv9_ira_until) >= 0) {   /* (F9A) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] WRATH over: %d kills\n", sv9_ira_kills);
        sv9_ira_until = 0;
    }
    if (sv9r_until && (int32_t)(now - sv9r_until) >= 0) {   /* (F9R) */
        sv9r_until = 0;
        if (!sv_over && vs_state == 0) { vs_big_next = 0xFFE8E0A0u; vs_say_big(tt_mode_text("THE CLOAK FADES", "LA CAPA SE DESVANECE"), 1400u); sv_msg_until = now + 1400u; }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9R] cloak over\n");
    }
    if (sv9t_until && ((int32_t)(now - sv9t_until) >= 0 || sv9t_left <= 0)) {   /* (F9T) */
        sv9t_until = 0;
        if (!sv_over && vs_state == 0) { vs_big_next = 0xFF60FFFFu; vs_say_big(tt_mode_text("THE FAIR IS OVER", "SE ACABA LA FERIA"), 1400u); sv_msg_until = now + 1400u; }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9T] fair over, %d cheap rolls left\n", sv9t_left);
    }
    sv9_frame(now);
    sv9b_frame(now);   /* (F9B) */
    sv9d_frame(now);   /* (F9D) the loot carrier */
    sv9e_frame(now);   /* (F9E) the relics */
    sv9g_frame(now);   /* (F9G) the power point */
    sv9i_frame(now);   /* (F9I) the nemesis */
    sv9j_frame(now);   /* (F9J) the planted ones */
    sv9k_frame(now);   /* (F9K) the eagles */
    sv9l_frame(now);   /* (F9L) the oil */
    sv9m_frame(now);   /* (F9M) the banner */
    sv9u_frame(now);   /* (F9U) the phial */
    sv9v_frame(now);   /* (F9V) the shield's pieces */
    sv9w_frame(now);   /* (F9W) the sapper */
    sv9x_frame(now);   /* (F9X) the elixirs */
    sv9y_frame(now);   /* (F9Y) the last breath */
    sv10a_frame(now);   /* (F10A) the beacons */
    sv10b_frame(now);   /* (F10B) the archers */
    sv10j_frame(now);   /* (F10J) the ballista */
    sv10l_frame(now);   /* (F10L) the horn blower */
    sv10n_frame(now);   /* (F10N) the volleys */
    sv10o_frame(now);   /* (F10O) the shaman */
    sv10s_frame(now);   /* (F10S) on the edge */
    sv11o_frame(now);   /* (F11O) the breather */
    sv10d_frame(now);   /* (F10D) the nemesis */
    sv10e_frame(now);   /* (F10E) the challenge */
    sv9n_frame(now);   /* (F9N) the Palantir's pact */
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; int32_t h = (int32_t)MEM32(e + 0x2FC);
        if (!sv_standing(e)) { sv_f[i].last_hp = 0; continue; }
        if (sv_fury_until && sv_f[i].last_hp > h) {
            int32_t extra = sv_f[i].last_hp - h;
            if (!sv_fix25("TT_VS_SVNOFURYKILL")) {
                if (extra > h - 1) extra = h - 1;
                h -= extra; MEM32(e + 0x2FC) = (uint32_t)h; sv_fury_damage += (unsigned)extra;
            } else {
                uint32_t hero = sv_fury_who ? coop_p2 : coop_first_char;
                int who = coop_lastdmg_who(e);
                if (hero >= 0x10000u && MEM32(e + 0x4BC) == hero && who == sv_fury_who + 1) {
                    uint32_t args[2] = { (uint32_t)extra, 0 }; int32_t before = h;
                    MEM32(e + 0x4BC) = hero; MEM8(e + 0x526) = 1;
                    coop_lastdmg_note(e, sv_fury_who + 1);
                    tt_gcall(0x00084220u, e, 2, args);
                    h = (int32_t)MEM32(e + 0x2FC);
                    if (h < before) sv_fury_damage += (unsigned)(before - (h > 0 ? h : 0));
                    if (h <= 0) tt_dbg("[SURV] fury kill e %08X via sub_00084220\n", e);
                }
            }
        }
        if (sv9_ira_until && sv9_on() && sv_f[i].last_hp > h && h > 0 && e != sv_boss_e) {   /* (F9A) WRATH: a blow kills */
            int who9 = coop_lastdmg_who(e);
            uint32_t hero9 = who9 == 2 ? coop_p2 : who9 == 1 ? coop_first_char : 0;
            if (!sv_fix25("TT_VS_SVNOFURYKILL")) { MEM32(e + 0x2FC) = 1u; h = 1; }
            else if (hero9 >= 0x10000u && MEM32(e + 0x4BC) == hero9) {
                uint32_t args9[2] = { (uint32_t)(h + 10), 0 };
                MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who9);
                tt_gcall(0x00084220u, e, 2, args9);
                h = (int32_t)MEM32(e + 0x2FC);
                if (h <= 0) sv9_ira_kills++;
            }
        }
        if (sv9x_kind == 2 && sv_f[i].last_hp > h && h > 0) h = sv9x_hit(e, sv_f[i].last_hp - h, h);   /* (F9X) MIRUVOR */
        if (sv9d_sharp && sv_f[i].last_hp > h && h > 0) h = sv9d_hit(e, sv_f[i].last_hp - h, h);   /* (F9D) the sharpened blade */
        int32_t rv1_b0 = sv_f[i].last_hp - h, rv1_h0 = h;   /* (REV1) the blow as struck */
        sv_rev1_full = sv_f[i].last_hp;   /* (REV1B) */
        if (sv_f[i].last_hp > h && h > 0) sv11e_hit(e, now);   /* (F11E) the sweep */
        if (sv_f[i].last_hp > h && h > 0) h = sv11d_hit(i, e, h);   /* (F11D) the flank */
        if (sv_f[i].last_hp > h && h > 0) h = sv11f_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11F) adrenaline */
        if (sv_f[i].last_hp > h && h > 0) h = sv11g_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h, now);   /* (F11G) the counter */
        if (sv_f[i].last_hp > h && h > 0) h = sv11h_hit(e, sv_f[i].last_hp, h);   /* (F11H) the finishing blow */
        if (sv_f[i].last_hp > h && h > 0) h = sv11i_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11I) the clean rhythm */
        if (sv_f[i].last_hp > h && h > 0) h = sv11j_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11J) the last one standing */
        if (sv_f[i].last_hp > h && h > 0) h = sv11k_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11K) the opening blow */
        if (sv_f[i].last_hp > h && h > 0) h = sv11l_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11L) the pincer */
        if (sv_f[i].last_hp > h && h > 0) h = sv11n_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11N) no let up */
        if (sv_f[i].last_hp > h && h > 0) h = sv11p_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11P) the charge */
        if (sv_f[i].last_hp > h && h > 0) h = sv11r_hit(e, sv_rev1_last(sv_f[i].last_hp, rv1_h0, h, rv1_b0), h);   /* (F11R) covering fire */
        h = sv9f_hit(i, e, h, now);   /* (F9F) the elites' traits */
        sv_f[i].last_hp = h; }
}
static void sv_sfx25(int kind);   /* 0 wave/batch, 1 boss, 2 clear, 3 upgrade, 4 charge */
static const char *sv8i(const char *en, const char *es);   /* (F8I) */
static int sv_fin7_low;   /* (FIN7) the status panel's bottom when it takes two lines, else 0 */
/* (F8J) an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value */
#define F8J_COL(c) (getenv("TT_VS_OLDF8J") ? ((((uint32_t)(c)) & 0xFF00FF00u) | ((((uint32_t)(c)) >> 16) & 0xFFu) | ((((uint32_t)(c)) & 0xFFu) << 16)) : (uint32_t)(c))
static void sv_upgrade(void)
{
    static const char *const names[4] = { "TOUGHER", "LIFE LEECH", "ARCHER", "QUICK REVIVER" };
    static const char *const names_es[4] = { "RESISTENCIA", "ROBO DE VIDA", "ARQUERO", "REANIMACION RAPIDA" };
    char t[160]; int w, used = 0;
    if (sv_old24() || sv_noup()) return;
    t[0] = 0;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t a = w ? coop_p2 : coop_first_char; int pool[4], n = 0, k;
        if (a < 0x10000u || coop_down[w] || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        for (k = 0; k < 4; k++)
            if (sv_up[w][k] < 3 && (k != SVU_QUICK || !sv_solo())) pool[n++] = k;
        if (!n) continue;
        k = pool[sv_rand() % (uint32_t)n]; sv_up[w][k]++;
        if (!getenv("TT_VS_OLDSV12B")) { int32_t h0 = (int32_t)MEM32(a + 0x2FC); sv_heal(w, getenv("TT_VS_OLDSV13F") ? 30 : 60);   /* (SV13F) sv_heal halves: 60 = the 30 % the log and report promise */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV12B] wave %d cleared: P%d heal 30%% %d -> %d\n", sv_wave, w + 1, h0, (int32_t)MEM32(a + 0x2FC)); }
        if (sv_solo() && !getenv("TT_VS_SVOLDHUD"))
            used += snprintf(t + used, sizeof t - (size_t)used, getenv("TT_VS_OLDSV12B") ? "%s: %s" : "%s: %s  +VIDA",   /* (SV12B) */
                tt_mode_text("UPGRADE", "MEJORA"), tt_mode_text(names[k], names_es[k]));
        else used += snprintf(t + used, sizeof t - (size_t)used, tt_mode_text("%sP%d UPGRADE: %s (%d/3)", "%sP%d MEJORA: %s (%d/3)"), used ? "  /  " : "", w + 1, tt_mode_text(names[k], names_es[k]), sv_up[w][k]);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d upgrade %s now %d\n", w + 1, names[k], sv_up[w][k]); }
    if (used) { sv_sfx25(3); vs_big_next = 0xFF40FF80u; vs_say_big(t, 4000u); sv_msg_until = coop_now() + 4000u; }
}
static void sv_loot(int who, int elite)
{
    uint32_t now = coop_now(), a = who ? coop_p2 : coop_first_char;
    const char *t; int r = (int)(sv_rand() % 100u), i;
    if (sv_noloot()) return;
    if (!elite && r >= (getenv("TT_VS_SVDROP") ? atoi(getenv("TT_VS_SVDROP")) : 15)) return;
    if (sv9_on() && sv9_force < 0) { sv9_spawn(who, elite); return; }   /* (F9A) on the ground: stepped on, it comes back here */
    r = sv9_on() && sv9_force >= 0 ? sv9_force : (int)(sv_rand() % 4u);
    sv9_force = -1;
    if (r >= SV9_IRA) { sv9_apply_new(who, r); return; }
    if (r == 0) {
        sv_loot_end(1); sv_fury_who = who; sv_fury_damage = 0; sv_fury_until = now + 10000u;
        for (i = 0; i < sv_nf; i++) sv_f[i].last_hp = sv_standing(sv_f[i].e) ? (int32_t)MEM32(sv_f[i].e + 0x2FC) : 0;
        t = tt_mode_text("FURY! 10 S: DOUBLE DAMAGE", "FURIA! 10 S: DANO DOBLE");
    } else if (r == 1) { int hit = 0;
        for (i = 0; a >= 0x10000u && i < sv_nf; i++) { uint32_t e = sv_f[i].e; float dx, dy; int32_t h;
            if (!sv_standing(e)) continue;
            dx = MEMF(e + 0xF0) - MEMF(a + 0xF0); dy = MEMF(e + 0xF4) - MEMF(a + 0xF4);
            if (dx * dx + dy * dy > 225.0f) continue;
            h = (int32_t)MEM32(e + 0x2FC) / 2; if (h < 1) h = 1;
            MEM32(e + 0x2FC) = (uint32_t)h; sv_f[i].last_hp = h; hit++; }
        t = sv_evil() ? tt_mode_text("WAR HORN! NEARBY ORCS HALF HEALTH", "CUERNO! ENEMIGOS CERCANOS A MEDIA VIDA") : tt_mode_text("HORN OF GONDOR! NEARBY ORCS HALF HEALTH", "CUERNO DE GONDOR! ENEMIGOS A MEDIA VIDA");
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d loot: %s orcs hit %d\n", who + 1, sv_evil() ? "WAR HORN" : "HORN OF GONDOR", hit);
    } else if (r == 2) { int before = a >= 0x10000u ? (int)(MEM32(a + 0x304) & 0xFFFFu) : 0;
        if (sv9_on()) { int w9;   /* (F9A) BO's MAX AMMO: everyone to 40, or +10 past it */
            for (w9 = 0; w9 < (sv_solo() ? 1 : 2); w9++) { uint32_t a9 = w9 ? coop_p2 : coop_first_char;
                if (a9 >= 0x10000u && (int)(MEM32(a9 + 0x304) & 0xFFFFu) >= 40) sv_ammo_add(w9, 10); else sv_ammo(w9, 40); }
            t = tt_mode_text("MAX ARROWS!", "FLECHAS AL MAXIMO!");
        } else {
        sv_ammo_add(who, 10); t = tt_mode_text("QUIVER! +10 ARROWS", "CARCAJ! +10 FLECHAS"); }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d loot: %s arrows %d -> %d\n", who + 1, "QUIVER", before, a >= 0x10000u ? (int)(MEM32(a + 0x304) & 0xFFFFu) : 0);
    } else {
        sv_loot_end(0); sv_double_who = who; sv_double_extra = 0; sv_double_until = now + (sv9_on() ? 20000u : 15000u);
        t = sv9_on() && sv26_on() ? tt_mode_text("DOUBLE POINTS! 20 S", "PUNTOS X2! 20 S")   /* (F9A) sv26: the points doubled */
            : tt_mode_text("DOUBLE! 15 S: KILLS COUNT TWICE", "DOBLE! 15 S: CADA BAJA CUENTA DOS");
    }
    vs_big_next = vs10_col(who); vs_say_big(t, 2200u); sv_msg_until = now + 2200u;
}
static void sv_drop(int who, int elite)   /* a slain orc's reward, now and then (an elite: always) */
{
    char t[48]; int k, r = (int)(sv_rand() % 100u);
    if (!elite && r >= (getenv("TT_VS_SVDROP") ? atoi(getenv("TT_VS_SVDROP")) : 7)) return;
    r = (int)(sv_rand() % 4u);
    if (r == 2 && !sv_dn(0) && !sv_dn(1)) r = 1;   /* (no one down: health instead) */
    if (r == 0) { for (k = 0; k < 2; k++) sv_ammo(k, 20); snprintf(t, sizeof t, "%s", tt_mode_text("MAX ARROWS!", "FLECHAS AL MAXIMO!")); }
    else if (r == 1) { for (k = 0; k < 2; k++) sv_heal(k, 40); snprintf(t, sizeof t, "%s", tt_mode_text("HEALTH!", "CURACION!")); }
    else if (r == 2) { for (k = 0; k < 2; k++) if (sv_dn(k)) sv_revive(k, -1); snprintf(t, sizeof t, "%s", tt_mode_text("SECOND WIND!", "SEGUNDO ALIENTO!")); }
    else { sv_wrath_until = coop_now() + 10000u; snprintf(t, sizeof t, "%s", tt_mode_text("WRATH! 10 S: EVERY ORC FALLS AT A BLOW", "IRA! 10 S: CADA GOLPE DERRIBA A UN ORCO")); }
    vs_big_next = vs10_col(who & 1); vs_say_big(t, 2200u); sv_msg_until = coop_now() + 2200u;
    tt_dbg("[SURV] P%d's reward: %s\n", (who & 1) + 1, t);
}
static void sv_boss_slain(int who)
{
    int w;
    if (sv_old24() || !sv_boss_required || !sv_boss_e) return;
    sv11b_slain();   /* (F11B) the boss on the clock */
    if (!sv41_boss_bonus) sv41_award(500u, "boss");
    sv41_boss_bonus = 1;
    sv_boss_required = 0; sv_boss_e = 0; sv_boss_missing = 0; sv_boss_announce = 0;
    for (w = 0; w < 2; w++) {
        uint32_t hero = w ? coop_p2 : coop_first_char;
        if (sv42_boss_on() && ((w && sv_solo()) || !coop_va_ok(hero, 0x500u))) continue;
        sv_heal(w, getenv("TT_VS_OLDSV13F") ? 100 : 200); sv_ammo_add(w, 30);   /* (SV13F) full heal, as JEFE VENCIDO: CURACION says (100 gave 50 %) */
    }
    if (sv42_boss_on()) {
        char text[80];
        sv41_award(500u, "boss42_loot");
        snprintf(text, sizeof text, "%s", tt_mode_text("BOSS DEFEATED: HEALTH AND AMMO", "JEFE VENCIDO: CURACION Y MUNICION"));
        sv42_boss_say(text, 1); sv42_escorts = sv42_boss_notice = sv42_boss_rage = 0;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] boss loot t %u wave %d heal_pct_request 100 arrows_request 30 score %u\n", coop_now(), sv_wave, sv41_on("TT_VS_SVNOSCORE") ? 500u : 0u);
    } else sv_say_ev(tt_mode_text("BOSS SLAIN!", "JEFE VENCIDO!"), 1);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] boss slain by P%d after %u s\n", who + 1, (coop_now() - sv_boss_t0) / 1000u);
}
static void sv42_boss_tick(uint32_t now)
{
    uint32_t e = sv_boss_e, c, target = 0; int w, pct; float best = 1e30f;
    if (!sv42_boss_on() || !sv_boss_required || !coop_va_ok(e, 0x530u) || !sv_standing(e)) return;
    pct = sv42_boss_percent();
    if (sv42_boss_actor != e) {
        sv42_boss_actor = e; sv42_boss_rage = 0; sv42_boss_notice = 1; sv42_boss_order = now;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] boss start t %u wave %d e %08X name %s escorts %d\n", now, sv_wave, e, sv42_boss_name(), sv42_escort_goal);
    }
    if (!sv42_boss_rage && pct >= 0 && pct <= 50) {
        sv42_boss_rage = 1; sv42_boss_notice = 2;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] boss rage t %u wave %d e %08X hp_pct %d damage_pct 135 order_ms 3000\n", now, sv_wave, e, pct);
    }
    if (sv42_boss_notice && now - sv_boss_t0 >= 3000u && (int32_t)(now - sv_msg_until) >= 0) {
        char text[64];
        if (sv42_boss_notice == 2) snprintf(text, sizeof text, tt_mode_text("BOSS ENRAGED: %s", "EL JEFE SE ENFURECE: %s"), sv42_boss_name());
        else snprintf(text, sizeof text, tt_mode_text("BOSS: %s", "JEFE: %s"), sv42_boss_name());
        sv42_boss_say(text, 0); sv42_boss_notice = 0; sv_boss_announce = 0;
    }
    if (now - sv42_boss_order < (sv42_boss_rage ? 3000u : 6000u) || MEM8(e + 0x466u)) return;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d;
        if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); d = dx * dx + dy * dy;
        if (d < best) { best = d; target = h; }
    }
    c = MEM32(e + 0x494u);
    if (!target || !coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) return;
    {
        ia1_chase(c, e, target, 1, 1u); tt_gcall(0x00053F20u, c, 1, &target);   /* (IA1) alert + chase, kept when live */
    }
    sv42_boss_order = now;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] boss order t %u wave %d e %08X target %08X rage %d\n", now, sv_wave, e, target, sv42_boss_rage);
}
/* (SV13G) the boss parked/lost mid-fight: the next one keeps the health left, not a full new bar.
   TT_VS_OLDSV13G=1: the old full bar. */
static int32_t sv13g_left; static int sv13g_wave = -100;
static void sv13g_keep(uint32_t e)
{
    int32_t h;
    if (getenv("TT_VS_OLDSV13G") || !e || e != sv_boss_e || !sv_boss_required) return;
    h = (int32_t)MEM32(e + 0x2FC);
    if (h <= 0 || (MEM32(e + 0x49C) & 0x40u)) return;
    sv13g_left = h; sv13g_wave = sv_wave;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13G] boss %08X lost with %d of %d wave %d\n", e, h, sv_boss_hp, sv_wave);
}
static void sv_boss_frame(uint32_t now)
{
    int i;
    if (sv_old24() || !sv_boss_required) return;
    i = sv_boss_e ? sv_find(sv_boss_e) : -1;
    if (i >= 0 && (sv_f[i].dead_t || SV_GONE(sv_boss_e) || (int32_t)MEM32(sv_boss_e + 0x2FC) <= 0 || (MEM32(sv_boss_e + 0x49C) & 0x40u))) {   /* (B24) any sign of his death */
        int w, who = 0; float bd = 1e9f;
        /* A death without the kill callback: credit the nearest present hero. */
        for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy;
            if (h < 0x10000u || (w == 1 && sv_solo())) continue;
            dx = MEMF(h + 0xF0) - MEMF(sv_boss_e + 0xF0); dy = MEMF(h + 0xF4) - MEMF(sv_boss_e + 0xF4);
            if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; who = w; } }
        sv_boss_slain(who); return;
    }
    if (i >= 0 && sv_standing(sv_boss_e)) { sv42_boss_tick(now); return; }
    if (sv_boss_e && getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d boss %08X lost (tracked %d, health %d)\n", sv_wave, sv_boss_e, i >= 0, (int32_t)MEM32(sv_boss_e + 0x2FC));
    sv13g_keep(sv_boss_e);   /* (SV13G) */
    sv_boss_e = 0; sv_boss_announce = 0;
    if (!sv_boss_missing) { sv_boss_missing = 1; sv_boss_missing_t = now; }
    /* Every frame, hence within 2 s as soon as a standing candidate exists. */
    for (i = 0; i < sv_nf; i++) if (sv_standing(sv_f[i].e) && sv_variant_ok25(sv_f[i].e)) {
        if (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(sv_f[i].e) != 3) { int j;
            for (j = 0; j < sv_nf; j++) if (sv_standing(sv_f[j].e) && sv_variant_actor25(sv_f[j].e) == 3 && sv_variant_ok25(sv_f[j].e)) break;
            if (j < sv_nf) continue;
        }
        sv_boss_e = sv_f[i].e; sv_f[i].elite = 1;
        sv_boss_hp = sv_hp_for(i);
        MEM32(sv_boss_e + 0x300) = (uint32_t)sv_boss_hp;
        MEM32(sv_boss_e + 0x2FC) = (uint32_t)sv_boss_hp;
        sv_f[i].last_hp = sv_boss_hp; sv_boss_missing = 0; sv_boss_announce = 1;
        if (!getenv("TT_VS_OLDSV13G") && sv13g_wave == sv_wave && sv13g_left > 0 && sv13g_left < sv_boss_hp) {   /* (SV13G) */
            MEM32(sv_boss_e + 0x2FC) = (uint32_t)sv13g_left; sv_f[i].last_hp = sv13g_left;
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13G] boss %08X takes over with %d of %d\n", sv_boss_e, sv13g_left, sv_boss_hp);
        }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d boss %08X health %d\n", sv_wave, sv_boss_e, sv_boss_hp);
        return;
    }
    if (!sv26_on() && now - sv_boss_missing_t >= 10000u) {
        sv_boss_required = 0;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d boss unavailable for 10 s: clear condition dropped\n", sv_wave);
    }
}
static void sv_mech3_announcements(uint32_t now)
{
    if (sv_old24() || now - vs_round_t0 < 1500u || now < sv_msg_until) return;
    if (sv_boss_announce && sv_boss_e) {
        sv_boss_announce = 0; sv_sfx25(1);
        if (getenv("TT_VS_OLDSV13C") || !sv42_boss_on())   /* (SV13C) sv42 already says "JEFE: <name>": one notice, not two */
            sv_say_ev(sv_evil() ? tt_mode_text("BOSS: ELF LORD", "JEFE: SENOR ELFO") : tt_mode_text("BOSS: URUK CAPTAIN", "JEFE: CAPITAN URUK"), 0);
    } else if (sv_zones() && (sv_zone_pending & 1)) {
        sv_zone_pending &= ~1; sv_say_ev(sv10p("NEW GROUND: THE RIVER PATH", "NUEVO TERRENO: EL CAMINO DEL RIO"), 1);   /* (F10P) */
    } else if (sv_zones() && (sv_zone_pending & 2)) {
        sv_zone_pending &= ~2; sv_say_ev(sv10p("NEW GROUND: LURTZ'S RUINS - THE BRIDGE IS OPEN", "NUEVO TERRENO: RUINAS DE LURTZ - PUENTE ABIERTO"), 1);   /* (F10P) */
    }
}
static void sv_kill(uint32_t e, int who)   /* (the slain tracker) an orc slain: whose, the kill counted */
{
    int i = sv_find(e), el = i >= 0 && sv_f[i].elite, boss = !sv_old24() && sv_boss_required && sv_boss_e && e == sv_boss_e;   /* (B24) known before his state is cleared */
    if (!sv_on() || vs_state != 0 || sv_over) return;
    if (sv26_on() && !sv26_credit(e)) return;
    if (sv_event_enabled25(SVM_HUNT) && sv_event25 == SVM_HUNT) { int j; for (j = 0; j < 3; j++) if (sv_hunt_group25[j] == e) sv_hunt_dead25 |= 1u << j; }
    if (who < 0) { float bd = 1e9f; int j; for (j = 0; j < 2; j++) { uint32_t h = j ? coop_p2 : coop_first_char; float dx = MEMF(e + 0xF0) - MEMF(h + 0xF0), dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; who = j; } } }
    who &= 1;
    if (sv_solo() && !getenv("TT_VS_OLDF8A")) who = 0;   /* (F8A) alone: every kill is P1's */
    if (!sv_old24() && !sv_noloot()) {
        if (sv_double_until && (int32_t)(coop_now() - sv_double_until) >= 0) sv_loot_end(0);
        if (sv_kills < sv_need) sv_kills++;
        if (!sv26_on() && sv_double_until && sv_kills < sv_need) { sv_kills++; sv_double_extra++; }
    } else sv_kills++;
    sv_pk[who]++;
    sv9b_kill(who);   /* (F9B) */
    sv9d_kill(e, who);   /* (F9D) */
    sv9g_kill(who);   /* (F9G) */
    if (el && !boss && sv9f_trait(e) >= 0) ++sv9f_slain;   /* (F9H) */
    sv9i_kill(e, who);   /* (F9I) */
    sv9m_kill(e, who);   /* (F9M) */
    sv9u_kill(who, el, boss);   /* (F9U) */
    sv9v_kill(e, el, boss);   /* (F9V) */
    sv9w_kill(e, who);   /* (F9W) */
    sv10d_kill(e, who);   /* (F10D) */
    sv10e_kill(e, who);   /* (F10E; F10F: where it fell) */
    sv10l_kill(e, who);   /* (F10L) */
    sv10o_kill(e, who);   /* (F10O) */
    sv10v_kill(who);   /* (F10V) */
    sv11c_kill(e, who);   /* (F11C) the bow */
    sv11e_note(e, who, coop_now());   /* (F11E) the sweep */
    sv41_award((el ? 250u : 100u) + (boss ? 500u : 0u), boss ? "boss_kill" : el ? "elite" : "kill");
    if (boss) sv41_boss_bonus = 1;
    if (!sv_old24() && i >= 0) sv_f[i].last_hp = 0;
    if (i >= 0) { sv_f[i].dead_t = coop_now() | 1u; if (el) { sv_elk[who]++; sv_f[i].elite = 0; } }
    if (++sv_streak[who] > sv_bstreak[who]) sv_bstreak[who] = sv_streak[who];
    if (sv_streak[who] % 8 == 0) { char t[40]; sv_heal(who, 25); if (sv_solo() && !getenv("TT_VS_OLDF9Q")) snprintf(t, sizeof t, tt_mode_text("%d KILLS IN A ROW! HEALTH", "RACHA DE %d BAJAS! CURACION"), sv_streak[who]);   /* (F9Q) */
        else snprintf(t, sizeof t, tt_mode_text("P%d: %d KILLS IN A ROW! HEALTH", "P%d: RACHA DE %d BAJAS! CURACION"), who + 1, sv_streak[who]); sv_msg(t, 1800u); }
    if (sv_boon == SVB_LEECH) sv_heal(who, 6);
    if (!sv_old24() && !sv_noup() && sv_up[who][SVU_LEECH]) sv_heal(who, 3 * sv_up[who][SVU_LEECH]);   /* (B24) LIFE LEECH: 3 % of his health a kill per stack */
    if (el && !getenv("TT_VS_OLDSV12C")) { static uint32_t lt12c; char t[48]; uint32_t n12 = coop_now();   /* (SV12C) the reward said, once in 10 s */
        if (!lt12c || n12 - lt12c >= 10000u) { lt12c = n12 | 1u;
            if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("ELITE: +HEALTH +ARROWS", "ELITE: +VIDA +FLECHAS"));
            else snprintf(t, sizeof t, tt_mode_text("P%d ELITE: +HEALTH +ARROWS", "P%d ELITE: +VIDA +FLECHAS"), who + 1);
            sv_msg(t, 1500u); }
        sv_heal(who, 30); sv_ammo(who, 20); }
    else if (el) { char t[40]; if (sv_solo() && !getenv("TT_VS_OLDF9Q")) snprintf(t, sizeof t, "%s", tt_mode_text("ELITE SLAIN!", "ELITE ABATIDO!"));   /* (F9Q) */
        else snprintf(t, sizeof t, tt_mode_text("P%d SLEW THE ELITE!", "P%d HA VENCIDO AL ELITE!"), who + 1); sv_msg(t, 1500u); sv_heal(who, 30); sv_ammo(who, 20); }
    if (!sv_old24() && !sv_noloot()) { sv9_from = e; sv_loot(who, el); sv9_from = 0; }   /* (F9A) where it falls */
    else sv_drop(who, el && sv_mod == SVM_HUNT);
    if (getenv("TT_VS_SVLOG") || sv_kills <= 3 || sv_kills == sv_need) tt_dbg("[SURV] wave %d: kill %d of %d (P%d, %s)\n", sv_wave, sv_kills, sv_need, who + 1, el ? "an elite" : "an orc");
    if (sv_old24() && sv_ev == SVE_BANNER && e == sv_ev_e) { int k; char t[64];   /* (B21) the banner-bearer slain in time */
        sv_ev = SVE_NONE; for (k = 0; k < 2; k++) { sv_heal(k, 100); sv_ammo(k, 40); } sv_wrath_until = coop_now() + 6000u;
        if (!sv_old23()) snprintf(t, sizeof t, "P%d SLEW THE MARKED ORC!  FULL HEALTH", who + 1);   /* (B23: fits the big letters) */
        else snprintf(t, sizeof t, "P%d: %s FALLS! THEY BREAK", who + 1, sv_evil() ? "THE TRAITOR" : "THE BANNER");
        sv_say_ev(t, 1); }
    if (boss) sv_boss_slain(who);
}
static void sv_note_hit(int victim) {
    if (victim >= 0 && victim < 2 && !(victim == 1 && sv_solo())) sv9_hurt_wave = sv_wave;   /* (F9A) */
    if (victim >= 0 && victim < 2) {
        sv_streak[victim] = 0;
        if (sv41_on("TT_VS_SVNOSCORE") && !(victim == 1 && sv_solo())) sv41_hurt = 1;
    }
    sv26_hit26(victim);
    sv10e_hit(victim);   /* (F10E) */
}
static void sv_pick_wave(void)   /* the wave's kind and boon, drawn */
{
    int k, prev = sv_lastmod;
    if (sv_wave <= 1) sv_mod = SVM_PLAIN;
    else if (sv12b_boss_wave(sv_wave)) sv_mod = SVM_CAPTAINS;   /* (SV12B) */
    else for (k = 0; k < 3; k++) { static const int pool[10] = { SVM_PLAIN, SVM_PLAIN, SVM_HORDE, SVM_BRUTES, SVM_FURY, SVM_AMBUSH, SVM_HUNT, SVM_HUNT, SVM_HORDE, SVM_HOLD };
        sv_mod = pool[sv_rand() % (sv_old25() ? 9u : 10u)]; if (sv_mod != sv_lastmod || sv_mod == SVM_PLAIN) break; }
    if (getenv("TT_VS_SVMOD")) sv_mod = atoi(getenv("TT_VS_SVMOD")) % (sv_old25() ? 7 : 8);
    sv_lastmod = sv_mod;
    sv_boon = sv_wave >= 2 && sv_rand() % 100u < 60u ? 1 + (int)(sv_rand() % 5u) : SVB_NONE;
    if (!sv_old23()) {   /* (B23) one thing a wave at most, from the third: a twist (40 %) or a boon (25 %); every fifth wave captains */
        static const int tw[6] = { SVM_HORDE, SVM_BRUTES, SVM_FURY, SVM_AMBUSH, SVM_HUNT, SVM_HOLD }, bn[3] = { SVB_QUIVER, SVB_IRON, SVB_LEECH }; int r = (int)(sv_rand() % 100u);
        sv_boon = SVB_NONE;
        if (sv_wave < 3) sv_mod = SVM_PLAIN;
        else if (sv12b_boss_wave(sv_wave)) sv_mod = SVM_CAPTAINS;   /* (SV12B) */
        else if (r < 40) { for (k = 0; k < 3; k++) { sv_mod = tw[sv_rand() % (sv_old25() ? 3u : 6u)]; if (sv_mod != prev) break; } }
        else { sv_mod = SVM_PLAIN; if (r < 65) sv_boon = bn[sv_rand() % 3u]; }
        if (!getenv("TT_VS_OLDSV12B") && sv_wave - sv_base >= 2 && !sv_boon && (sv_mod == SVM_PLAIN || sv12b_boss_wave(sv_wave)))
            sv_boon = bn[sv_rand() % 3u];   /* (SV12B) a plain wave from the 2nd played, and a boss wave: a boon always */
        if (getenv("TT_VS_SVMOD")) sv_mod = atoi(getenv("TT_VS_SVMOD")) % (sv_old25() ? 7 : 8);
        sv_lastmod = sv_mod;
    }
    if (!sv_old25() && (sv_mod < 0 || (sv_mod == SVM_HOLD && !sv_event_enabled25(SVM_HOLD)))) sv_mod = SVM_PLAIN;
    if (sv26_on() && sv41_on("TT_VS_SVNOCURVE") && !getenv("TT_VS_SVMOD")
        && !sv12b_boss_wave(sv_wave) && sv_mod != SVM_PLAIN) {   /* (SV12B) */
        static const int types[5] = { SVM_HORDE, SVM_BRUTES, SVM_FURY, SVM_AMBUSH, SVM_HUNT };
        int available = sv_wave < 6 ? 2 : 5;
        sv_mod = types[sv_rand() % (unsigned)available];
        if (sv_mod == prev) sv_mod = types[(sv_mod == SVM_HORDE ? 1u : 0u)];
    }
    sv_lastmod = sv_mod;
    if (getenv("TT_VS_SVBOON")) sv_boon = atoi(getenv("TT_VS_SVBOON")) % 6;
    sv_need = sv_old21() || sv_wave <= 20 ? 4 + 3 * sv_wave : 64 + (sv_wave - 20);   /* (B21: slower past 20) */
    if (sv_mod == SVM_HORDE) sv_need = sv_need * 3 / 2; else if (sv_mod == SVM_BRUTES) sv_need = sv_need * 7 / 10; else if (sv_mod == SVM_CAPTAINS) sv_need = sv_need * 6 / 10;
    if (sv_solo()) sv_need = (sv_need * 2 + 2) / 3;   /* (B20) alone: two thirds */
    if (!sv26_on() && getenv("TT_VS_SVNEED")) sv_need = atoi(getenv("TT_VS_SVNEED"));
    if (sv26_on()) {
        int wave = sv_wave > 0 && sv_wave <= 20000 ? sv_wave : 20000;
        if (getenv("TT_VS_SVNEED"))
            sv_need = sv26_option26("TT_VS_SVNEED", 10, 1, 100000) * wave;
        else if (!getenv("TT_VS_SV26K") && !sv41_on("TT_VS_SVNOCURVE") && sv_f4d()) {   /* (F4D) short first rounds, then steeper */
            sv_need = wave <= 10 ? 6 + 4 * wave : 46 + 6 * (wave - 10);
            if (!getenv("TT_VS_OLDF4I") && !sv44_play()) sv_need += 2;   /* (F4I) 8 + 4R: rounds 1-4 a little longer */
            if (sv_mod == SVM_HORDE) sv_need = sv_need * 5 / 4; else if (sv_mod == SVM_BRUTES) sv_need = sv_need * 4 / 5; else if (sv_mod == SVM_CAPTAINS) sv_need = sv_need * 7 / 10;
            if (sv_solo()) sv_need = (sv_need * 3 + 3) / 4;
            if (sv_need < 6) sv_need = 6;
        }
        else if (getenv("TT_VS_SV26K") || !sv41_on("TT_VS_SVNOCURVE"))
            sv_need = sv26_option26("TT_VS_SV26K", 10, 1, 100000) * wave;
        else sv_need = wave <= 10 ? 6 + 4 * wave : 46 + 6 * (wave - 10);
    }
}
/* B25: a short brass-like horn, generated once, no external WAV dependency.
 * Host APU only; all guest game calls below go through tt_gcall. */
static void sv_tone25(void)
{
    static int16_t pcm[22050]; static int ready, slot = -1; int k; APUMixerVoice *v;
    if (!ready) {
        for (k = 0; k < 22050; k++) { float t = (float)k / 22050.0f, a = 6.2831853f * 145.0f * t;
            float env = t < 0.08f ? t / 0.08f : t > 0.65f ? (1.0f - t) / 0.35f : 1.0f;
            pcm[k] = (int16_t)(env * 14000.0f * (sinf(a) + 0.35f * sinf(2.0f * a) + 0.18f * sinf(3.0f * a))); }
        ready = 1;
    }
    if (slot < 0) slot = apu_mixer_alloc_voice();
    if (slot < 0 || !(v = apu_mixer_get_voice(slot))) return;
    apu_mixer_stop(slot); v->pcm_data = pcm; v->pcm_bytes = sizeof pcm;
    v->num_channels = 1; v->sample_rate = 22050u; v->volume = 0.85f;
    apu_mixer_set_position(slot, 0); apu_mixer_play(slot, 0);
}
/* B25 sound: current bank IDs first; PCM uses the TBL/WB path of
 * versus.c's vox_get. hero_sound remaps some IDs to hero voices: avoid it.
 * Current bank first, then the game's Amon Hen bank, then the old tone.
 * Buffers live for the process lifetime: the mixer retains their pointers. */
extern int tt_host_path(const char *xbox_path, char *out, size_t n);
extern uint32_t tt_vs_level_index(void);
typedef struct { const char *bank; uint32_t id, rate, samples; int16_t *pcm; } SvSound25;
static SvSound25 sv_sound25[24]; static int sv_sound_n25;
static uint32_t sv_snd_rd25(const unsigned char *p)
{ return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static unsigned char *sv_snd_file25(const char *bank, int tbl, uint32_t *size)
{
    TT_LIBC(void *fopen(const char *, const char *)) TT_LIBC(int fclose(void *)) TT_LIBC(int fseek(void *, long, int))
    TT_LIBC(long ftell(void *)) TT_LIBC(size_t fread(void *, size_t, size_t, void *))
    char xp[128], p[900]; void *f; long n; unsigned char *b;
    snprintf(xp, sizeof xp, "\\Device\\CdRom0\\sound\\%s%s.%s", tbl ? "" : "WB_", bank, tbl ? "tbl" : "xwb");
    if (!tt_host_path(xp, p, sizeof p) || !(f = fopen(p, "rb"))) return NULL;
    if (fseek(f, 0, 2) || (n = ftell(f)) < 8 || n > 16 * 1024 * 1024 || fseek(f, 0, 0)) { fclose(f); return NULL; }
    b = (unsigned char *)malloc((size_t)n);
    if (!b || fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); fclose(f); return NULL; }
    fclose(f); *size = (uint32_t)n; return b;
}
static SvSound25 *sv_snd_load25(const char *bank, uint32_t id)
{
    /* Xbox mono ADPCM, same 36-byte / 65-sample decoder as versus.c. */
    static const int ix[16] = { -1,-1,-1,-1,2,4,6,8,-1,-1,-1,-1,2,4,6,8 };
    static const int step[89] = { 7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767 };
    unsigned char *t = NULL, *b = NULL; uint32_t tn, bn, cnt, i, idx = ~0u, last = 0, base, fm, off, len, o, n = 0;
    SvSound25 *s; int j;
    for (j = 0; j < sv_sound_n25; j++) if (sv_sound25[j].id == id && !strcmp(sv_sound25[j].bank, bank)) return sv_sound25[j].pcm ? &sv_sound25[j] : NULL;
    if (sv_sound_n25 >= 24) return NULL;
    s = &sv_sound25[sv_sound_n25++]; memset(s, 0, sizeof *s); s->bank = bank; s->id = id;
    t = sv_snd_file25(bank, 1, &tn); if (!t || sv_snd_rd25(t) != 0xDEADBEEFu) goto fail;
    cnt = sv_snd_rd25(t + 4); if (cnt > 1024u || cnt > (tn - 8u) / 8u) goto fail;
    for (i = 0; i < cnt; i++) if (sv_snd_rd25(t + 8u + 8u * i) == id) { idx = i; break; }
    free(t); t = NULL; if (idx == ~0u) goto fail;
    b = sv_snd_file25(bank, 0, &bn); if (!b || bn < 0x50u || memcmp(b, "WBND", 4) || sv_snd_rd25(b + 4) != 1u) goto fail;
    cnt = sv_snd_rd25(b + 12); if (!cnt || cnt > 1024u || idx >= cnt || cnt > (bn - 0x50u) / 20u) goto fail;
    for (i = 0; i < cnt; i++) { uint32_t a = sv_snd_rd25(b + 0x54u + 20u * i), z = sv_snd_rd25(b + 0x58u + 20u * i);
        if (a > bn || z > bn - a) goto fail;
        if (a + z > last) last = a + z; }
    base = bn - last; if (base < 0x50u + 20u * cnt) goto fail;
    fm = sv_snd_rd25(b + 0x50u + 20u * idx); off = sv_snd_rd25(b + 0x54u + 20u * idx); len = sv_snd_rd25(b + 0x58u + 20u * idx);
    if ((fm & 3u) != 3u || ((fm >> 2) & 7u) != 0u || !len || len % 36u || len > 512u * 1024u || off > bn - base || len > bn - base - off) goto fail;
    s->rate = (fm >> 5) * (getenv("TT_VS_VOXRATE1") ? 1u : 2u);
    if (s->rate < 4000u || s->rate > 96000u) goto fail;
    s->pcm = (int16_t *)malloc((size_t)(len / 36u) * 65u * sizeof *s->pcm); if (!s->pcm) goto fail;
    for (o = 0; o < len; o += 36u) { const unsigned char *d = b + base + off + o; int pred = (int16_t)((unsigned)d[0] | (unsigned)d[1] << 8), pos = d[2] > 88 ? 88 : d[2], k;
        s->pcm[n++] = (int16_t)pred;
        for (k = 0; k < 64; k++) { int nib = (d[4 + k / 2] >> ((k & 1) * 4)) & 15, st = step[pos], df = st >> 3;
            if (nib & 1) df += st >> 2; if (nib & 2) df += st >> 1; if (nib & 4) df += st; if (nib & 8) df = -df;
            pred += df; if (pred > 32767) pred = 32767; if (pred < -32768) pred = -32768;
            pos += ix[nib]; if (pos < 0) pos = 0; if (pos > 88) pos = 88; s->pcm[n++] = (int16_t)pred; }
    }
    s->samples = n; free(b); return s;
fail:
    free(t); free(b); free(s->pcm); s->pcm = NULL; return NULL;
}
static int sv_snd_play25(const char *bank, uint32_t id, int kind)
{
    static int slots[4] = { -1,-1,-1,-1 }, next; int k; APUMixerVoice *v; SvSound25 *s = sv_snd_load25(bank, id);
    static const char *const names[5] = { "horn", "boss", "clear", "upgrade", "charge" };
    if (!s) return 0;
    k = next++ & 3; if (slots[k] < 0) slots[k] = apu_mixer_alloc_voice();
    if (slots[k] < 0 || !(v = apu_mixer_get_voice(slots[k]))) return 0;
    apu_mixer_stop(slots[k]); v->pcm_data = s->pcm; v->pcm_bytes = s->samples * 2u;
    v->num_channels = 1; v->sample_rate = kind == 1 ? s->rate * 3u / 4u : s->rate;
    v->volume = kind == 4 ? 0.70f : kind == 3 ? 0.65f : 0.85f;
    apu_mixer_set_position(slots[k], 0); apu_mixer_play(slots[k], 0);
    tt_dbg("[SURV] sfx %s id %u file sound/WB_%s.xwb pitch %.2f\n", names[kind], id, bank, kind == 1 ? 0.75 : 1.0);
    return 1;
}
static void sv_sfx25(int kind)
{
    static const struct { uint32_t li; const char *bank; uint32_t horn, boss, hit, charge; } table[] = {
        { 4, "13AMON1", 2950u, 2951u, 278u, 1619u },
        { 5, "14FANG2", 1755u, 1755u, 273u, 2502u },
        { 9, "17TOP1", 329u, 329u, 272u, 900u },
        { 10, "18HOLE1", 2735u, 2735u, 278u, 926u },
        { 11, "20YARD1", 1409u, 1409u, 278u, 930u }
    };
    static const uint32_t donor[5] = { 2950u, 2951u, 278u, 278u, 1619u };
    static const char *const names[5] = { "horn", "boss", "clear", "upgrade", "charge" };
    const char *e = getenv("TT_VS_SVNOSFX"); uint32_t li; int i;
    if (sv_on() && kind >= 0 && kind <= 2) c6v_event(kind == 0 ? C6V_WAVE : kind == 1 ? C6V_BOSS : C6V_CLEAR, sv_evil());   /* (C6V) a voice after the horn */
    if (!sv_on() || sv_old25() || (e && atoi(e) == 1) || kind < 0 || kind > 4) return;
    li = tt_vs_level_index();
    for (i = 0; i < (int)(sizeof table / sizeof table[0]); i++) if (table[i].li == li) {
        uint32_t id = kind == 0 ? table[i].horn : kind == 1 ? table[i].boss : kind == 4 ? table[i].charge : table[i].hit;
        /* Native bank sound, same six arguments as the existing pickup calls.
         * Boss uses local PCM to guarantee the documented 0.75 rate, without
         * guessing the native pitch parameter's units. */
        if (kind != 1 && li != 9u && !getenv("TT_VS_SWAPMUSIC") && !getenv("TT_VS_NOENEMIES")) { uint32_t a[6] = { 0, 0, 0, 0, 0x3F800000u, 0 }, got; float vol = kind == 4 ? 0.70f : kind == 3 ? 0.65f : 0.85f;
            a[0] = id; memcpy(&a[1], &vol, 4); got = tt_gcall(0x000C3640u, 0, 6, a);
            if (got && got != ~0u) { tt_dbg("[SURV] sfx %s id %u bank %s native\n", names[kind], id, table[i].bank); return; }
        }
        if (sv_snd_play25(table[i].bank, id, kind)) return;
        break;
    }
    if (sv_snd_play25("13AMON1", donor[kind], kind)) return;
    tt_dbg("[SURV] sfx %s file synthesized-fallback\n", names[kind]); sv_tone25();
}
static void sv_event_horn25(void)
{
    /* Keep precisely the former event path in OLD25, even if called directly. */
    if (sv_old25()) { sv_tone25(); return; }
    sv_sfx25(0);
}
static uint32_t sv_event_hero25(void)
{
    int w;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char;
        if (coop_va_ok(h, 0x500u) && !coop_down[w] && !vs_fell[w] && (int32_t)MEM32(h + 0x2FC) > 0) return h; }
    return 0;
}
static void sv_event_begin25(uint32_t now)
{
    uint32_t h = sv_event_hero25();
    sv_event25 = sv_event_enabled25(sv_mod) ? sv_mod : SVM_PLAIN;
    sv_batches25 = sv_event25 == SVM_HORDE ? 2 + (int)(sv_rand() % 2u) : sv_event25 && sv_event25 != SVM_HOLD ? 1 : 0;
    sv_event_t25 = now; sv_event_log25 = now - 5000u; sv_event_deadline25 = now + 15000u;
    memset(sv_event_used25, 0, sizeof sv_event_used25);
    sv_event_dir25[0] = sv_event_dir25[1] = 0.0f;
    sv_hold_ms25 = 0; sv_hold_t25 = 0; sv_hold_in25 = sv_hold_prev25 = 0; sv_hold_start25 = now;
    memset(sv_hunt_group25, 0, sizeof sv_hunt_group25); sv_hunt_dead25 = 0;
    if (sv_event25 == SVM_HOLD && h) {
        sv_hold_p25[0] = MEMF(h + 0xF0); sv_hold_p25[1] = MEMF(h + 0xF4); sv_hold_p25[2] = MEMF(h + 0xF8);
        tt_dbg("[SURV] event HOLD THE GROUND spawned 0 at d=0.0 center %.1f %.1f %.1f radius 6.0 duration 30s\n", sv_hold_p25[0], sv_hold_p25[1], sv_hold_p25[2]);
    } else if (sv_event25 == SVM_HOLD) { sv_event25 = SVM_PLAIN; tt_dbg("[SURV] event HOLD THE GROUND spawned 0 at d=0.0 unavailable hero\n"); }
}
/* Exact radius for AMBUSH; compact files for the others. A rear arc is the
 * camera-safe part of the ring: a full 360-degree circle would be visible.
 * HORDE saves a world direction, never picks another side for later batches. */
static int sv_event_spots25(uint32_t h, int n, float p[5][3])
{
    uint32_t cm = MEM32(0x43B164u); float vx, vy, vn; int turn, j;
    if (!coop_va_ok(cm, 0x60u)) return 0;
    if (sv_event_dir25[0] || sv_event_dir25[1]) { vx = sv_event_dir25[0]; vy = sv_event_dir25[1]; }
    else { vx = MEMF(cm + 0x50) - MEMF(h + 0xF0); vy = MEMF(cm + 0x54) - MEMF(h + 0xF4); }
    vn = sqrtf(vx * vx + vy * vy); if (!(vn > 0.01f)) return 0; vx /= vn; vy /= vn;
    for (turn = 0; turn < ((sv_event_dir25[0] || sv_event_dir25[1]) ? 1 : 13); turn++) {
        float a0 = turn ? (float)((turn + 1) / 2) * (turn & 1 ? 0.10f : -0.10f) : 0.0f;
        float ux = vx * cosf(a0) - vy * sinf(a0), uy = vx * sinf(a0) + vy * cosf(a0);
        for (j = 0; j < n; j++) { float a = ((float)j - (float)(n - 1) * 0.5f) * (sv_event25 == SVM_AMBUSH ? 0.34f : 0.23f);
            float r = sv_event25 == SVM_AMBUSH ? 25.0f : 28.0f, f, dot, top = MEMF(h + 0xF8) + 12.0f, bottom = MEMF(h + 0xF8) - 24.0f;
            p[j][0] = MEMF(h + 0xF0) + r * (ux * cosf(a) - uy * sinf(a));
            p[j][1] = MEMF(h + 0xF4) + r * (ux * sinf(a) + uy * cosf(a)); p[j][2] = MEMF(h + 0xF8);
            if (vs_union_walk(p[j][0], p[j][1]) != 1 || !sv_ruins_ok25(p[j])) break;
            f = vs_ray(p[j][0], p[j][1], top, p[j][0], p[j][1], bottom);
            if (!(f >= 0.0f && f < 1.0f)) break;
            p[j][2] = top + (bottom - top) * f + 0.05f;
            if (!sv_ground25(p[j]) || !sv_pm_ok25(p[j]) || sv_distance25(p[j]) < 20.0f || !sv_hidden25(p[j], &dot) || sv_onscreen25(p[j])) break;
        }
        if (j == n) { if (sv_event25 == SVM_HORDE) { sv_event_dir25[0] = ux; sv_event_dir25[1] = uy; } return 1; }
    }
    return 0;
}
static int sv_event_batch25(uint32_t now)
{
    float p[5][3], old[3], sum = 0.0f; int chosen[5], n = sv_event25 == SVM_AMBUSH ? 5 : 3, count = 0, i, j, spawned = 0;
    uint32_t h = sv_event_hero25();
    int want = n; uint32_t waited = now - (sv_event_deadline25 - 15000u);
    if (!h) { sv_event_why25 = 1; return 0; }
    /* Never remove a visible orc, a boss, Lurtz or a body still dying.
     * Standing hidden actors first, pooled actors second. No new fake actors. */
    for (j = 0; j < 3 && count < n; j++) for (i = 0; i < sv_nf && count < n; i++) { uint32_t e = sv_f[i].e;
        if (e == sv_boss_e || coop_is_lurtz(e)) continue;
        if (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(e)) continue;
        old[0] = MEMF(e + 0xF0); old[1] = MEMF(e + 0xF4); old[2] = MEMF(e + 0xF8);
        if (!j) {
            uint32_t st = MEM32(e + 0x408);
            if (!sv_standing(e) || sv_event_used25[i] == e || sv_onscreen25(old) || sv_distance25(old) < (getenv("TT_VS_SVEVFAR") ? 20.0f : 8.0f) || st == 47u || st == 48u || st == 49u || st == 52u) continue;
        } else if (j == 1) { if (!SV_GONE(e) || !sv_owner(e)) continue; }
        else {   /* (B25 fix) a body, not yet in a spawner's pool: 12 s after his death, as the ordinary riser */
            if (SV_GONE(e) || sv_standing(e)) continue;
            if (!sv_f[i].dead_t) sv_f[i].dead_t = now | 1u;
            if (now - sv_f[i].dead_t < 12000u) continue;
        }
        chosen[count++] = i;
    }
    if (count < n && !(count >= 2 && waited >= 4000u) && !(count >= 1 && waited >= 10000u)) { sv_event_why25 = 2;
        if (now - sv_event_log25 >= 5000u) { int a = 0, b = 0, c2 = 0, d = 0, g = 0, go = 0, x = 0;
            for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float q[3]; q[0] = MEMF(e + 0xF0); q[1] = MEMF(e + 0xF4); q[2] = MEMF(e + 0xF8);
                if (SV_GONE(e)) { if (sv_owner(e)) go++; else g++; } else if (!sv_standing(e)) x++;
                else if (sv_onscreen25(q)) a++; else if (sv_distance25(q) < 8.0f) b++; else if (sv_event_used25[i] == e) c2++; else d++; }
            tt_dbg("[SURV] event why: known %d seen %d near %d used %d other-standing %d gone+spawner %d gone-alone %d down %d\n", sv_nf, a, b, c2, d, go, g, x); }
        return 0; }   /* (B25 fix) a partial group after a while */
    n = count;
    if (!sv_event_spots25(h, n, p)) { sv_event_why25 = 3; return 0; }
    for (j = 0; j < n; j++) { uint32_t e, c; int32_t hp; i = chosen[j]; e = sv_f[i].e;
        if (SV_GONE(e)) {
            uint32_t sp = sv_owner(e), zero = 0, got = sp ? tt_gcall(MEM32(MEM32(sp) + 0xC4u), sp, 1, &zero) : 0; int other;
            if (!coop_va_ok(got, 0x500u) || MEM32(got) != 0x1741C0u || !sv_is_foe(got) || (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(got))) continue;
            if (got != e) { int32_t hp0 = sv_f[i].hp0; other = sv_find(got);
                if (other >= 0) { sv_f[other].e = e; sv_f[i].hp0 = sv_f[other].hp0; sv_f[other].hp0 = hp0; sv_f[other].dead_t = now | 1u; sv_f[other].far_t = 0; }
                sv_f[i].e = e = got;
            }
            /* A generator can return an actor selected for a later slot.
             * Its old identity was swapped above: that slot remains pooled. */
            sv_put(e, p[j]);
            hp = sv_hp_for(i); MEM32(e + 0x300) = (uint32_t)hp; tt_foe_revive(e, hp);
            if (!(MEM32(e + 0x110) & 0x1000u)) { uint32_t one = 1; tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one); }
            { uint32_t zero2 = 0; tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero2); }
            MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        } else if (!sv_standing(e)) {   /* (B25 fix) a body: risen where the batch stands */
            sv_put(e, p[j]);
            hp = sv_hp_for(i); MEM32(e + 0x300) = (uint32_t)hp; tt_foe_revive(e, hp);
            if (!(MEM32(e + 0x110) & 0x1000u)) { uint32_t one = 1; tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one); }
            { uint32_t zero2 = 0; tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero2); }
            MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        } else sv_put(e, p[j]);
        sv_f[i].elite = sv_event25 == SVM_HUNT || sv_event25 == SVM_CAPTAINS;
        hp = sv_hp_for(i); if (sv_event25 == SVM_HUNT && j == 0) hp += hp / 4;   /* squad leader */
        MEM32(e + 0x300) = (uint32_t)hp; MEM32(e + 0x2FC) = (uint32_t)hp; sv_f[i].last_hp = hp;
        sv_f[i].dead_t = sv_f[i].far_t = 0; sv_chase25[i].e = 0; sv_event_used25[i] = e;
        c = MEM32(e + 0x494);
        if (coop_va_ok(c, 0x240u) && !(MEM32(c) & 0x68000u)) {
            uint32_t alert[4] = { h, 0x42C80000u, 1u, 0x41200000u };
            MEM32(c + 0x9C) = 0; tt_gcall(0x00054410u, c, 4, alert);
            ia1_chase(c, e, h, 1, 1u); tt_gcall(0x00053F20u, c, 1, &h);
        }
        ia2_note(e, h);   /* (IA2) redo the target after the queued OnSpawn */
        if (sv_event25 == SVM_HUNT) sv_hunt_group25[j] = e;
        sum += sv_distance25(p[j]); spawned++;
    }
    if (spawned) { sv_event_horn25(); if (!sv26_on()) sv_sfx25(4); }
    tt_dbg("[SURV] event %s spawned %d at d=%.1f t=%u batch_left=%d requested=%d\n", sv_mod_name[sv_event25], spawned, spawned ? sum / (float)spawned : 0.0f, now, sv_batches25 - 1, want);
    return spawned;
}
static void sv_event_frame25(uint32_t now)
{
    int w, inside = 0, who = 0;
    if (!sv_event_enabled25(sv_event25)) return;
    if (sv_hold_active25()) {
        uint32_t dt = sv_hold_t25 ? now - sv_hold_t25 : 0; sv_hold_t25 = now;
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy;
            if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FC) <= 0) continue;
            dx = MEMF(h + 0xF0) - sv_hold_p25[0]; dy = MEMF(h + 0xF4) - sv_hold_p25[1];
            if (dx * dx + dy * dy <= 36.0f && fabsf(MEMF(h + 0xF8) - sv_hold_p25[2]) <= 4.0f) { inside = 1; who = w; break; }
        }
        if (inside && sv_hold_prev25) sv_hold_ms25 += dt > 250u ? 250u : dt;   /* no pause/cutscene jump */
        if (sv_hold_in25 != inside) tt_dbg("[SURV] event HOLD THE GROUND %s elapsed=%u radius=6.0\n", inside ? "inside" : "paused", sv_hold_ms25);
        sv_hold_in25 = sv_hold_prev25 = inside;
        if (sv_hold_ms25 >= 30000u) { sv_hold_ms25 = 30000u; sv_drop(who, 1); tt_dbg("[SURV] event HOLD THE GROUND complete elapsed=30000 reward=1\n"); }
        else { uint32_t mx = getenv("TT_VS_SVHOLDMAX") ? (uint32_t)atoi(getenv("TT_VS_SVHOLDMAX")) * 1000u : 120000u;   /* (B25 fix) never hang a wave */
            if (now - sv_hold_start25 >= mx) { tt_dbg("[SURV] event HOLD THE GROUND expired elapsed=%u reward=0\n", sv_hold_ms25); sv_hold_ms25 = 30000u; } }
    }
    if (sv_event25 == SVM_HUNT && sv_hunt_group25[0] && sv_hunt_group25[1] && sv_hunt_group25[2] && sv_hunt_dead25 == 7u) {
        sv_drop(0, 1); memset(sv_hunt_group25, 0, sizeof sv_hunt_group25);
        tt_dbg("[SURV] event THE HUNT squad slain reward=1\n");
    }
    if (sv_batches25 > 0 && (int32_t)(now - sv_event_t25) >= 0) {
        if ((int32_t)(now - sv_event_deadline25) >= 0) {
            tt_dbg("[SURV] event %s spawned 0 at d=0.0 cancelled: hidden ground/actors unavailable for 15s\n", sv_mod_name[sv_event25]);
            sv_batches25 = 0; return;
        }
        int n = sv_event_batch25(now);
        if (n) { sv_batches25--; sv_event_t25 = now + 4500u; sv_event_deadline25 = sv_event_t25 + 15000u; }
        else { sv_event_t25 = now + 500u;
            if (now - sv_event_log25 >= 5000u) { sv_event_log25 = now; tt_dbg("[SURV] event %s spawned 0 at d=0.0 waiting for %s t=%u\n", sv_mod_name[sv_event25], sv_event_why25 == 3 ? "hidden ground" : sv_event_why25 == 2 ? "hidden actors" : "a hero", now); }
        }
    }
}
static int sv_cap(void);   /* (B24) wave-start modifier log uses the actual cap */
static void sv8e_hint(void)   /* (F8E) after "WAVE N: KIND", what the kind does */
{
    static const char *const es[8] = { NULL, "HORDA: MAS ORCOS, MAS DEBILES", "BRUTOS: MENOS ORCOS, MAS DUROS",
        "FURIA: PEGAN MAS FUERTE", "EMBOSCADA: LLEGAN EN TROMBA", "CAZA: ELITES (MARCO DORADO) = 250 PTS", NULL, NULL };
    static const char *const en[8] = { NULL, "HORDE: MORE ORCS, WEAKER", "BRUTES: FEWER ORCS, TOUGHER",
        "FURY: THEY HIT HARDER", "AMBUSH: THEY POUR IN", "HUNT: ELITES (GOLD FRAME) = 250 PTS", NULL, NULL };
    if (!getenv("TT_VS_OLDSV13A") && sv_on() && sv_boon > SVB_NONE && sv_boon <= SVB_WEAK && (sv_mod <= SVM_PLAIN || sv_mod >= 8 || !es[sv_mod])) {
        /* (SV13A) the boon said once, plainly, after the wave's title; its short name stays on the wave's line */
        vs_notice_post(sv10p(sv_boon_says[sv_boon], sv_boon_says_es[sv_boon]), 2600u, 0, F8J_COL(0xFF40FF80u), 0);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13A] boon said wave %d: %s\n", sv_wave, sv_boon_name[sv_boon]);
        return;
    }
    if (getenv("TT_VS_OLDF8E") || !sv_on() || sv_mod <= SVM_PLAIN || sv_mod >= 8 || !es[sv_mod]) return;
    vs_notice_post(tt_mode_text(en[sv_mod], es[sv_mod]), 2600u, 0, F8J_COL(0xFF40D0FFu), 0);   /* (F8J) yellow, ABGR */
}
static void sv_wave_start(char *t, size_t n)   /* (vs_round_start) the next wave: its text in t */
{
    int i, w;
    int sv26_new26 = vs_round <= 1 || sv_over;
    if (vs_round <= 1 || sv_over) {   /* a new game (vs_round: 1 the first) */
        sv_base = getenv("TT_VS_SVWAVE") ? atoi(getenv("TT_VS_SVWAVE")) - 1 : tt_vs_sv_start() - 1; if (sv_base < 0) sv_base = 0;   /* (B20: the menu's first wave) */
        memset(sv_pk, 0, sizeof sv_pk); memset(sv_elk, 0, sizeof sv_elk); memset(sv_revs, 0, sizeof sv_revs); memset(sv_bstreak, 0, sizeof sv_bstreak); sv_over = 0; sv_lastmod = -1; sv_best = 0;
        memset(sv9c_bcombo, 0, sizeof sv9c_bcombo); sv9c_trials = 0; sv9c_boxes = 0;   /* (F9C) */
        sv9d_sharp = 0; sv9d_carriers = 0; sv9d_car = 0;   /* (F9D) */
        sv9e_n = 0; sv9e_last = -100; sv9e_done = 0; sv9e_gone = 0;   /* (F9E) */
        sv9f_told = 0; sv9f_slain = 0;   /* (F9F) */
        sv9g_told = 0; sv9g_up = 0; sv9g_sum = 0;   /* (F9G) */
        sv9i_rev = 0;   /* (F9I) */
        sv9k_done = 0; sv9k_offer = -100;   /* (F9K) */
        sv9l_until = 0; sv9l_n = 0;   /* (F9L) */
        sv9m_e = 0; sv9m_wave = -1; sv9m_n = 0;   /* (F9M) */
        sv9u_charge = 0; sv9u_used = 0;   /* (F9U) */
        sv9v_parts = 0; sv9v_owner = -1; sv9v_wave = -1; sv9v_dur = sv9v_dur0 = 0.0f; sv9v_until = 0;   /* (F9V) */
        sv9w_e = 0; sv9w_wave = -1; sv9w_n = 0; sv9w_pend = 0;   /* (F9W) */
        sv9x_have = -1; sv9x_kind = -1; sv9x_gwave = -1; sv9x_used = 0; sv9x_until = 0; sv9x_regen_t = 0;   /* (F9X) */
        sv9z_t[0] = sv9z_t[1] = 0; sv9z_e[0] = sv9z_e[1] = 0;   /* (F9Z) */
        sv10d_e = 0; sv10d_lvl = 0; sv10d_name = sv10d_epi = -1; sv10d_due = sv10d_seen = -100; sv10d_was[0] = sv10d_was[1] = 0; sv10d_born = sv10d_slain = sv10d_back = 0;   /* (F10D) */
        sv10e_kind = sv10e_last = -1; sv10e_wave = -100; sv10e_n = sv10e_goal = sv10e_won = sv10e_lost = 0; sv10e_t0 = sv10e_dur = 0;   /* (F10E) */
        sv10b_until = 0; sv10b_tick = 0; sv10b_wave = -100; sv10b_n = 0; sv10b_hits = 0; sv10b_slain = 0; sv10b_told = 0;   /* (F10B) */
        sv10a_lit = 0; sv10a_up = 0; sv10a_wave = -1; sv10a_gave = -1; sv10a_told = 0; sv10a_ch = 0; sv10a_off_t = 0;   /* (F10A) */
        sv10j_up = 0; sv10j_wave = sv10j_gave = -100; sv10j_told = sv10j_n = sv10j_tot = sv10j_ammo = 0; sv10j_on_t = sv10j_off_t = sv10j_flash_t = 0;   /* (F10J) */
        sv10k_wave = -1; sv10k_n = sv10k_slain = 0;   /* (F10K) */
        sv10l_e = 0; sv10l_t0 = sv10l_until = 0; sv10l_wave = -100; sv10l_n = sv10l_slain = sv10l_blown = 0;   /* (F10L) */
        sv10n_t = 0; sv10n_wave = -100; sv10n_live = sv10n_k = sv10n_who = sv10n_n = sv10n_hits = sv10n_orcs = 0;   /* (F10N) */
        sv10o_e = 0; sv10o_t0 = sv10o_tick = sv10o_glow = 0; sv10o_wave = -100; sv10o_n = sv10o_slain = sv10o_heals = sv10o_told = 0;   /* (F10O) */
        sv10s_reset(); sv10t_n = 0; sv10w_lead = 0;   /* (F10S, F10T, F10W) */
        sv10y_t0 = coop_now(); sv10y_end = 0;   /* (F10Y) */
        sv10z_said = -100;   /* (F10Z) */
        sv11a_run = sv11a_best = sv11a_falls = sv11a_fell = 0; sv11a_was[0] = sv11a_was[1] = 0;   /* (F11A) */
        sv11b_e = sv11b_t = sv11b_best = sv11b_due = 0; sv11b_n = 0;   /* (F11B) */
        sv11c_run[0] = sv11c_run[1] = sv11c_best = sv11c_n = sv11c_long = 0; sv11c_lw = -1; sv11c_am[0] = sv11c_am[1] = -1;   /* (F11C) */
        sv11d_n = 0;   /* (F11D) */
        sv11e_n = sv11e_best = sv11e_k[0] = sv11e_k[1] = 0; sv11e_t0[0] = sv11e_t0[1] = 0;   /* (F11E) */
        sv11f_n = 0; sv11f_wave[0] = sv11f_wave[1] = -100;   /* (F11F) */
        sv11g_n = 0; sv11g_used[0] = sv11g_used[1] = 0;   /* (F11G) */
        sv11h_n = 0;   /* (F11H) */
        sv11i_n = 0; sv11i_chain[0] = sv11i_chain[1] = 0; sv11i_hp[0] = sv11i_hp[1] = 0;   /* (F11I) */
        sv11j_n = 0; sv11j_said[0] = sv11j_said[1] = 0;   /* (F11J) */
        sv11k_n = 0;   /* (F11K) */
        sv11l_n = 0; sv11l_e[0] = sv11l_e[1] = 0;   /* (F11L) */
        sv11n_n = 0; sv11n_c[0] = sv11n_c[1] = 0; sv11n_e[0] = sv11n_e[1] = 0;   /* (F11N) */
        sv11o_told = 0; sv11o_hp[0] = sv11o_hp[1] = 0; sv11o_hit[0] = sv11o_hit[1] = 0;   /* (F11O) */
        sv11p_wave = -100; sv11p_until = 0;   /* (F11P) */
        sv11q_c[0] = sv11q_c[1] = 0; sv11q_t[0] = sv11q_t[1] = 0; sv11q_until[0] = sv11q_until[1] = 0; sv11q_said = 0; sv11q_n = 0;   /* (F11Q) */
        sv11r_n = sv11r_k = 0; sv11r_said = 0; memset(sv11r_be, 0, sizeof sv11r_be); memset(sv11r_t, 0, sizeof sv11r_t);   /* (F11R) */
        sv9y_wave[0] = sv9y_wave[1] = -100; sv9y_heal[0] = sv9y_heal[1] = 0; sv9y_until[0] = sv9y_until[1] = 0; sv9y_n = 0; sv9y_told = 0;   /* (F9Y) */
        sv9n_last = -100; sv9n_kept = 0; sv9n_broken = 0; sv9n_pact = -1;   /* (F9N) */
        if (!sv_old24()) { sv_zone_said = 0; sv_zone_pending = 0; }
        if (!sv_old24()) memset(sv_up, 0, sizeof sv_up);   /* brand-new run only, not the per-wave reset */
        sv_lives = sv_old22() ? 0 : getenv("TT_VS_SVLIVES") ? atoi(getenv("TT_VS_SVLIVES")) : 2; sv_rise_t = 0; sv_alt_unlocked = sv_alt_active = 0;   /* (B22) */
        sv_side = sv_old21() ? 0 : tt_vs_sv_side(); sv_ev_last = 0; tt_dbg("[SURV] a new game from wave %d: %s\n", sv_base + 1, sv_side == 1 ? "the Shadow's side, Isengard (Mordor's orcs turned on it)" : sv_side == 2 ? "the Shadow's side, Mordor (Isengard's orcs turned on it)" : "the Free Peoples"); }
    if (vs_round <= 1) sv_last_ok = 0;
    sv_wave = vs_round + sv_base; /* (a restarted wave: the same again) */ sv_kills = 0; sv_wrath_until = 0; memset(sv_streak, 0, sizeof sv_streak); memset(sv_rev_t, 0, sizeof sv_rev_t);
    if (!sv_old24()) sv_loot_clear();
    if (sv9_on()) {   /* (F9A) the last wave cleared without a hit: a bounty */
        if (sv26_new26) { sv9_nd = 0; sv9_hurt_wave = -1; sv9_wave_at = -1; }
        else if (sv9_prev > 0 && sv_wave == sv9_prev + 1 && sv9_hurt_wave != sv9_prev && sv26_on() && sv9_pts_ok()) {
            char t9[64]; int b9 = 100 + 25 * sv9_prev; if (b9 > 500) b9 = 500;
            sv9_bonus((double)b9);
            snprintf(t9, sizeof t9, tt_mode_text("PERFECT WAVE! +%d POINTS", "OLEADA PERFECTA! +%d PUNTOS"), b9);
            vs_notice_post(t9, 2400u, 0, 0xFF40FF80u, 1);
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] perfect wave %d: +%d\n", sv9_prev, b9);
        }
        sv9_prev = sv_wave;
    }
    sv9b_wave_start();   /* (F9B) */
    sv9k_wave_start();   /* (F9K) */
    sv9m_e = 0;   /* (F9M) a new wave, a new banner maybe */
    sv9n_wave_start();   /* (F9N) */
    sv26_round26(sv26_new26);
    sv_pick_wave();
    if (!sv_old24()) {
        const char *e = getenv("TT_VS_SVNOBOSS");
        sv_boss_e = 0; sv_boss_hp = 0; sv_boss_announce = 0; sv_boss_missing = 0; sv13g_left = 0;   /* (SV13G) */
        sv_boss_required = sv12b_boss_wave(sv_wave) && !(e && atoi(e) == 1);   /* (SV12B) */
        sv_boss_t0 = coop_now();
        sv42_boss_reset();
        if (!sv26_on() && sv_zones()) {
            int open = sv_wave >= 10 ? 3 : sv_wave >= 5 ? 1 : 0;
            sv_zone_pending |= open & ~sv_zone_said; sv_zone_said |= open;
        }
    }
    sv_ev = SVE_NONE; sv_ev_n = 0; sv_patrol_until = 0; sv_dread_until = 0;   /* (B21) the events: the first 18-35 s in */
    sv_ev_next = sv_old21() || sv_wave < 2 ? 0u : (coop_now() + (getenv("TT_VS_SVEVT") ? (uint32_t)atoi(getenv("TT_VS_SVEVT")) : 18000u + sv_rand() % 17000u)) | 1u;
    if (!sv_old23() && !getenv("TT_VS_SVEVT")) sv_ev_next = sv_wave < 3 || sv_rand() % 100u >= 50u ? 0u : (coop_now() + 30000u + sv_rand() % 20000u) | 1u;   /* (B23) */
    sv_note();
    if (sv_move25() && sv_wave > sv_base + 1 && !sv_old20() && !getenv("TT_VS_SVSTAY") && coop_first_char >= 0x10000u) {   /* (B20) the wave somewhere else: another of the level's points, 40-120 off */
        extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); float p[3], q[3]; int k;
        float x0 = MEMF(coop_first_char + 0xF0), y0 = MEMF(coop_first_char + 0xF4), want = 40.0f + (float)(sv_rand() % 81u);
        int ok = 0, tries, fallback = 0; float fp[3];
        if (!sv_old22()) for (tries = 0; tries < 10 && !ok; tries++) {   /* (B22) anywhere on the level, 50+ off, not the last place */
            ok = tt_vs_random_spot(p, sv_rand() ^ ((uint32_t)tries * 40503u)) && (p[0] - x0) * (p[0] - x0) + (p[1] - y0) * (p[1] - y0) >= 50.0f * 50.0f
                && !(sv_last_ok && (p[0] - sv_last[0]) * (p[0] - sv_last[0]) + (p[1] - sv_last[1]) * (p[1] - sv_last[1]) < 30.0f * 30.0f); 
            if (!sv_old24() && ok && !sv_zone_open(p)) { fp[0] = p[0]; fp[1] = p[1]; fp[2] = p[2]; fallback = 1; ok = 0; } }
        for (tries = 0; tries < 6 && !ok; tries++) { if (tries) want = 40.0f + (float)(sv_rand() % 81u);   /* (another distance: the nearest point to it differs) */
            ok = tt_vs_spot_from(x0, y0, 35.0f, want, 160.0f, p) && !(vs_arena.kill_ok && p[2] < vs_arena.kill_z + 2.0f)   /* (above the kill line) */
                && !(sv_last_ok && (p[0] - sv_last[0]) * (p[0] - sv_last[0]) + (p[1] - sv_last[1]) * (p[1] - sv_last[1]) < 30.0f * 30.0f); 
            if (!sv_old24() && ok && !sv_zone_open(p)) { fp[0] = p[0]; fp[1] = p[1]; fp[2] = p[2]; fallback = 1; ok = 0; } }   /* (not the last wave's place) */
        if (!sv_old24() && !ok && fallback && getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d zones: no open relocation spot, the heroes stay\n", sv_wave);   /* (B24 review: not into closed ground) */
        if (ok) { sv_last[0] = p[0]; sv_last[1] = p[1]; sv_last_ok = 1; }
        if (ok) {
            q[0] = p[0]; q[1] = p[1]; q[2] = p[2] + vs_lift() * 0.5f; vs_set_position(coop_first_char, q);
            if (!sv_old22()) for (k = 0; k < 2; k++) { vs_safe[k][0] = p[0]; vs_safe[k][1] = p[1]; vs_safe[k][2] = p[2]; vs_safe_ok[k] = 1; }   /* (B22: far lower ground is no fall) */
            if (!sv_solo() && coop_p2 >= 0x10000u) { float r[3]; if (!tt_vs_spot_from(p[0], p[1], 3.0f, 5.0f, 14.0f, r)) { r[0] = p[0] + 3.0f; r[1] = p[1]; r[2] = p[2]; }
                if (!sv_old24() && sv_zones() && !sv_zone_open(r) && sv_zone_open(p)) { r[0] = p[0]; r[1] = p[1]; r[2] = p[2]; }
                r[2] += vs_lift() * 0.5f; vs_set_position(coop_p2, r); }
            for (k = 0; k < 8; k++) { float d = 16.0f + 5.0f * (float)k; if (tt_vs_spot_from(p[0], p[1], d - 4.0f, d, d + 6.0f, q)) sv_spot_add_pt(q); }   /* (where they may get up about it) */
            for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float dx = MEMF(e + 0xF0) - p[0], dy = MEMF(e + 0xF4) - p[1];   /* the ones standing far from it: about it */
                if (!sv_old25()) continue;   /* SVMOVE moves heroes; B25 fetch handles the orcs later, hidden and at most three per tick */
                if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u) || SV_GONE(e) || dx * dx + dy * dy < 40.0f * 40.0f) continue;
                if (tt_vs_spot_from(p[0], p[1], 18.0f, 20.0f + (float)(sv_rand() % 20u), 45.0f, q)) {
                    if (!sv_old24() && !sv_zone_open(q)) { float r[3];
                        if (sv_spot(r, 18.0f, 45.0f)) { q[0] = r[0]; q[1] = r[1]; q[2] = r[2]; }
                        else if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d zones: no open orc relocation spot, original fallback\n", sv_wave);
                    }
                    sv_put(e, q);
                } }
            tt_dbg("[SURV] wave %d somewhere else: %.1f %.1f, %.0f units from the last\n", sv_wave, p[0], p[1], sqrtf((p[0] - x0) * (p[0] - x0) + (p[1] - y0) * (p[1] - y0)));
        } else tt_dbg("[SURV] wave %d: no other point of the level %.0f off, where they are\n", sv_wave, want);
    }
    if (!sv_old24() && getenv("TT_VS_SVLOG") && (sv_mod == SVM_HORDE || sv_mod == SVM_BRUTES || sv_mod == SVM_FURY))
        tt_dbg("[SURV] wave %d modifier %s: health x%.2f, damage x%.2f, need %d, cap %d\n",
            sv_wave, sv_mod_name[sv_mod], sv_mod == SVM_HORDE ? 0.6f : sv_mod == SVM_BRUTES ? 1.8f : 1.0f,
            sv_mod == SVM_FURY ? 1.5f : sv_mod == SVM_BRUTES ? 1.25f : 1.0f, sv_need, sv_cap());
    sv_bench_away();
    if (!sv_old25()) {
        memset(sv_chase25, 0, sizeof sv_chase25); sv_fetch_t25 = coop_now(); sv_fetch_cursor25 = 0;
    }
    if (!sv_old25() || getenv("TT_VS_SVLOG")) {
        tt_dbg("[SURV] B25 wave %d cap %d solo %d move %d oldhunt %d old25 %d old24 %d old23 %d P1 %.1f %.1f P2 %.1f %.1f\n", sv_wave, sv_cap(), sv_solo(), sv_move25() && !getenv("TT_VS_SVSTAY"), sv_oldhunt25(), sv_old25(), sv_old24(), sv_old23(),
            coop_first_char >= 0x10000u ? MEMF(coop_first_char + 0xF0) : 0.0f, coop_first_char >= 0x10000u ? MEMF(coop_first_char + 0xF4) : 0.0f,
            coop_p2 >= 0x10000u ? MEMF(coop_p2 + 0xF0) : 0.0f, coop_p2 >= 0x10000u ? MEMF(coop_p2 + 0xF4) : 0.0f);
    }
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e;   /* the ones standing: this wave's health (an elite of the last one: no more) */
        if (sv26_on() && !sv26_active(e)) continue;
        sv_f[i].elite = sv_mod == SVM_CAPTAINS; sv_f[i].far_t = 0;
        if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)) { int32_t h = sv_hp_for(i); MEM32(e + 0x300) = (uint32_t)h; MEM32(e + 0x2FC) = (uint32_t)h; } }
    for (w = 0; w < 2; w++) {
        sv_ammo(w, sv_boon == SVB_QUIVER ? 40 : 20);
        if (!sv_old24() && !sv_noup()) sv_ammo_add(w, 10 * sv_up[w][SVU_ARCHER]); }
    if (!sv_old24()) for (i = 0; i < sv_nf; i++) sv_f[i].last_hp = sv_standing(sv_f[i].e) ? (int32_t)MEM32(sv_f[i].e + 0x2FC) : 0;
    if (!sv_old24()) sv_boss_frame(coop_now());
    sv_event_begin25(coop_now());
    sv_sfx25(0);
    if (sv_mod) snprintf(t, n, "WAVE %d: %s", sv_wave, sv_mod_name[sv_mod]); else snprintf(t, n, "WAVE %d", sv_wave);
    sv41_begin(sv26_new26);
    if (sv41_on("TT_VS_SVNOWARN")) {
        static const char *const names[8] = { "ASALTO", "HORDA", "BRUTOS", "FURIA", "EMBOSCADA", "CAZA", "CAPITANES", "RESISTENCIA" };
        static const char *const names_en[8] = { "ASSAULT", "HORDE", "BRUTES", "FURY", "AMBUSH", "HUNT", "CAPTAINS", "ENDURANCE" };
        const char *boss_off = getenv("TT_VS_SVNOBOSS");
        int type = sv_mod >= 0 && sv_mod < 8 ? sv_mod : 0;
        snprintf(t, n, tt_mode_text("WAVE %d: %s", "OLEADA %d: %s"), sv_wave, tt_mode_text(names_en[type], names[type]));
        if (!sv_old24() && sv12b_boss_wave(sv_wave + 1) && !(boss_off && atoi(boss_off) == 1)) {   /* (SV12B) */
            snprintf(t, n, tt_mode_text("WAVE %d: %s | NEXT: BOSS", "OLEADA %d: %s | PROXIMA: JEFE"), sv_wave, tt_mode_text(names_en[type], names[type]));
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] warning boss_next wave %d next %d\n", sv_wave, sv_wave + 1);
        }
        if (!getenv("TT_VS_OLDSV13B") && !sv_old24() && sv_boss_required && sv42_boss_on()) {   /* (SV13B) a boss wave says so, not "CAPITANES" */
            snprintf(t, n, tt_mode_text("WAVE %d: BOSS %s", "OLEADA %d: JEFE %s"), sv_wave, sv42_boss_name());
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13B] boss wave %d title %s\n", sv_wave, sv42_boss_name());
        }
    }
    sv_msg_until = sv41_on("TT_VS_SVNOWARN") ? coop_now() + 3000u : 0u;
    sv_hud_t = coop_now() + (sv41_on("TT_VS_SVNOWARN") ? 3000u : 1500u);
    tt_dbg("[SURV] wave %d: %s, %d kills wanted, boon %s, %d enemies known (%d standing)\n", sv_wave, sv_mod ? sv_mod_name[sv_mod] : "plain", sv_need, sv_boon ? sv_boon_name[sv_boon] : "none", sv_nf, sv_alive());
}
static int sv_cap(void)   /* at most so many standing (the first waves lighter); (B20) alone: 2 + N */
{
    int cap = (sv_solo() ? 2 : 4) + sv_wave;
    if (sv26_on()) return sv26_cap();
    if (!sv_old25()) { cap = (sv_solo() ? 4 : 6) + sv_wave; if (cap > (sv_solo() ? 14 : 18)) cap = sv_solo() ? 14 : 18; }
    cap += (sv_mod == SVM_HORDE ? (sv_solo() ? 2 : 3) : 0) - (sv_mod == SVM_BRUTES ? 1 : 0) + (sv_patrol() ? (sv_solo() ? 2 : 3) : 0);   /* preserve the B21 adjustments */
    if (getenv("TT_VS_SVCAP")) cap = atoi(getenv("TT_VS_SVCAP"));
    return cap;
}
static uint32_t sv_hero(int w) { return w ? coop_p2 : coop_first_char; }
static float sv_near_d(const float *p, int *who)   /* (B21) the nearer hero standing to p: how far, which */
{
    float bd = 1e9f; int w; *who = 0;
    for (w = 0; w < 2; w++) { uint32_t h = sv_hero(w); float dx, dy; if (h < 0x10000u || coop_down[w]) continue;
        dx = p[0] - MEMF(h + 0xF0); dy = p[1] - MEMF(h + 0xF4); if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; *who = w; } }
    return sqrtf(bd);
}
static const char *sv_dir(const float *p, int w)   /* (B21) which way p is from hero w, as the camera looks (as vs_cpu_stick) */
{
    uint32_t cm = MEM32(0x43B164u), h = sv_hero(w); float vx, vy, fx, fy, fn, a, r;
    if (cm < 0x10000u || h < 0x10000u) return "";
    vx = p[0] - MEMF(h + 0xF0); vy = p[1] - MEMF(h + 0xF4);
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54); fn = sqrtf(fx * fx + fy * fy);
    if (fn < 1e-3f) return "";
    fx /= fn; fy /= fn; a = vx * fx + vy * fy; r = vx * fy - vy * fx;
    return fabsf(a) >= fabsf(r) ? (a >= 0.0f ? "AHEAD" : "BEHIND") : (r >= 0.0f ? "RIGHT" : "LEFT");
}
static const char *sv_cache_name(void) { return sv_evil() ? "ORC-DRAUGHT" : coop_level_n == 5 ? "ENT-DRAUGHT" : "ATHELAS"; }
static void sv_say_ev(const char *t, int good) { vs_big_next = good ? 0xFF40FF80u : 0xFF4040FFu; vs_say_big(t, 2600u); sv_msg_until = coop_now() + 2600u; tt_dbg("[SURV] wave %d, event: %s\n", sv_wave, t); }
static int sv_standing(uint32_t e) { if (sv26_on()) return sv26_active(e); return e >= 0x10000u && (int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u) && !SV_GONE(e) && sv_variant_ok25(e); }
static void sv_ev_start(uint32_t now, int k)
{
    char t[80]; int i, w;
    sv_ev = k; sv_ev_n++; sv_ev_last = k; sv_ev_hit = 0;
    switch (k) {
    case SVE_PATROL: sv_patrol_until = now + 25000u; sv_ev_until = sv_patrol_until;
        sv_say_ev(sv_evil() ? "A RIVAL WARBAND HEARD THE FIGHTING!" : "A PATROL HEARD THE FIGHTING!", 0); break;
    case SVE_DREAD: sv_dread_until = now + 12000u; sv_ev_until = sv_dread_until;
        sv_say_ev(sv_evil() ? "A NAZGUL CRIES OVERHEAD: THE TRAITORS QUAIL!" : "A NAZGUL CRIES OVERHEAD: DREAD!", sv_evil()); break;
    case SVE_VOLLEY: sv_ev_until = now + 3000u;
        for (w = 0; w < 2; w++) { uint32_t h = sv_hero(w); if (h >= 0x10000u) { sv_ev_at[w][0] = MEMF(h + 0xF0); sv_ev_at[w][1] = MEMF(h + 0xF4); } }
        sv_say_ev(sv_old23() ? (sv_evil() ? "ELVEN ARCHERS! A VOLLEY - KEEP MOVING!" : "URUK ARCHERS! A VOLLEY - KEEP MOVING!") : "ARCHERS!  KEEP MOVING OR LOSE HEALTH", 0); break;
    case SVE_BANNER: { float bd = 1e9f, p[3]; int bi = -1, who;   /* the nearest standing 8+ off (none: the nearest), not an elite */
        for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float d;
            if (!sv_standing(e) || sv_f[i].elite) continue;
            p[0] = MEMF(e + 0xF0); p[1] = MEMF(e + 0xF4); d = sv_near_d(p, &who); if (d < 8.0f) d += 1000.0f;
            if (d < bd) { bd = d; bi = i; } }
        if (bi < 0) { sv_ev = SVE_NONE; tt_dbg("[SURV] wave %d: the banner-bearer -- no orc standing, none\n", sv_wave); return; }
        sv_ev_e = sv_f[bi].e; sv_f[bi].elite = 1; { int32_t h = sv_hp_for(bi); MEM32(sv_ev_e + 0x300) = (uint32_t)h; MEM32(sv_ev_e + 0x2FC) = (uint32_t)h; }
        sv_ev_until = now + 25000u;
        sv_say_ev(!sv_old23() ? "MARKED ORC (!)  KILL HIM FOR FULL HEALTH" : sv_evil() ? "A TRAITOR CAPTAIN! SLAY HIM IN 25 S" : "THEIR BANNER-BEARER! SLAY HIM IN 25 S", 1);
        tt_dbg("[SURV] the banner-bearer: %08X, %.0f off, health %d\n", sv_ev_e, bd >= 1000.0f ? bd - 1000.0f : bd, (int32_t)MEM32(sv_ev_e + 0x2FC)); break; }
    case SVE_CACHE:
        if (getenv("TT_VS_SVCACHED") && coop_first_char >= 0x10000u) { sv_ev_p[0] = MEMF(coop_first_char + 0xF0) + (float)atof(getenv("TT_VS_SVCACHED")); sv_ev_p[1] = MEMF(coop_first_char + 0xF4); sv_ev_p[2] = MEMF(coop_first_char + 0xF8); }
        else if (!sv_spot(sv_ev_p, 14.0f, 32.0f)) { sv_ev = SVE_NONE; tt_dbg("[SURV] wave %d: a cache -- no ground for it, none\n", sv_wave); return; }
        sv_ev_until = now + 30000u;
        snprintf(t, sizeof t, sv_old23() ? "%s NEARBY - FIND THE MARK!" : "%s (V)  REACH IT FOR HEALTH", sv_cache_name()); sv_say_ev(t, 1);
        tt_dbg("[SURV] the cache at %.1f %.1f %.1f\n", sv_ev_p[0], sv_ev_p[1], sv_ev_p[2]); break;
    }
}
static void sv_ev_frame(uint32_t now)   /* (B21, sv_frame) the wave's events: one drawn when due, the one under way followed */
{
    int w, who; char t[64];
    if (sv_old21() || sv_wave < 2) return;
    if (sv_ev == SVE_NONE) {
        int k = SVE_NONE, r, tries;
        if (!sv_ev_next || (int32_t)(now - sv_ev_next) < 0 || sv_ev_n >= (sv_old23() ? 3 : 1) || sv_kills >= sv_need) return;
        if (getenv("TT_VS_SVEV")) k = atoi(getenv("TT_VS_SVEV")) % 6;
        else for (tries = 0; tries < 3; tries++) { r = (int)(sv_rand() % 100u);
            k = r < 16 ? SVE_NONE : r < 36 ? SVE_PATROL : r < 52 ? SVE_DREAD : r < 68 ? SVE_VOLLEY : r < 85 ? SVE_BANNER : SVE_CACHE;
            if (!sv_old23()) k = r < 34 ? SVE_VOLLEY : r < 67 ? SVE_BANNER : SVE_CACHE;   /* (B23) three, each saying what it costs or gives */
            if (k != sv_ev_last || k == SVE_NONE) break; }
        if (!sv_old24() && (k == SVE_VOLLEY || k == SVE_BANNER || k == SVE_CACHE)) k = SVE_NONE;   /* (B24) also reject forced removed events */
        sv_ev_next = now + 30000u + sv_rand() % 20000u;
        if (k) sv_ev_start(now, k); else { sv_ev_n++; tt_dbg("[SURV] wave %d: no event this time\n", sv_wave); }
        return;
    }
    switch (sv_ev) {
    case SVE_PATROL: case SVE_DREAD: if ((int32_t)(now - sv_ev_until) < 0) return;
        tt_dbg("[SURV] wave %d: the %s is over\n", sv_wave, sv_ev == SVE_PATROL ? "patrol" : "dread"); break;
    case SVE_VOLLEY: if ((int32_t)(now - sv_ev_until) < 0) return;
        for (w = 0; w < 2; w++) { uint32_t h = sv_hero(w); float dx, dy; int32_t mx, hp;
            if (h < 0x10000u || coop_down[w]) continue;
            dx = MEMF(h + 0xF0) - sv_ev_at[w][0]; dy = MEMF(h + 0xF4) - sv_ev_at[w][1];
            if (dx * dx + dy * dy >= 5.0f * 5.0f) { tt_dbg("[SURV] the volley: P%d moved %.1f, missed him\n", w + 1, sqrtf(dx * dx + dy * dy)); continue; }
            mx = (int32_t)MEM32(h + 0x300); hp = (int32_t)MEM32(h + 0x2FC) - mx / 5; if (hp < 1) hp = 1; MEM32(h + 0x2FC) = (uint32_t)hp;
            sv_ev_hit |= 1 << w; sv_note_hit(w); tt_dbg("[SURV] the volley: P%d stood (%.1f), hit: health %d\n", w + 1, sqrtf(dx * dx + dy * dy), hp); }
        if (!sv_ev_hit) snprintf(t, sizeof t, "THE VOLLEY MISSED!");
        else if (sv_solo()) snprintf(t, sizeof t, "THE VOLLEY STRUCK YOU!");
        else if (sv_ev_hit == 3) snprintf(t, sizeof t, "THE VOLLEY STRUCK YOU BOTH!");
        else snprintf(t, sizeof t, "THE VOLLEY STRUCK P%d!", sv_ev_hit == 2 ? 2 : 1);
        sv_say_ev(t, !sv_ev_hit); break;
    case SVE_BANNER:
        if (!sv_standing(sv_ev_e)) { tt_dbg("[SURV] the banner-bearer down, not by a hero's blow\n"); break; }   /* (slain by a hero: sv_kill) */
        if ((int32_t)(now - sv_ev_until) < 0) return;
        sv_say_ev(!sv_old23() ? (sv_evil() ? "HE GOT AWAY!  A WARBAND IS COMING" : "HE GOT AWAY!  A PATROL IS COMING") : sv_evil() ? "THE TRAITOR GOT AWAY - AND BROUGHT A WARBAND!" : "HE GOT AWAY - AND BROUGHT A PATROL!", 0);
        sv_ev = SVE_NONE; sv_ev_n--; sv_ev_start(now, SVE_PATROL); return;
    case SVE_CACHE: { float d = sv_near_d(sv_ev_p, &who);
        if (d < 3.0f) { for (w = 0; w < 2; w++) { if (sv_dn(w)) sv_revive(w, -1); sv_heal(w, 60); sv_ammo(w, 20); }
            snprintf(t, sizeof t, sv_old23() ? "P%d FOUND THE %s! HEALTH" : "P%d FOUND THE %s!  HEALTH", who + 1, sv_cache_name()); sv_say_ev(t, 1); break; }
        if ((int32_t)(now - sv_ev_until) < 0) return;
        snprintf(t, sizeof t, "THE %s IS LOST", sv_cache_name()); sv_say_ev(t, 0); break; }
    }
    sv_ev = SVE_NONE;
}
static int sv_ev_line(uint32_t now, char *t, size_t n)   /* (B21) the line on screen while an event is under way */
{
    int s = (int)((int32_t)(sv_ev_until - now) / 1000) + 1, who; float d, p[3];
    if (!sv_old24() && (sv_ev == SVE_VOLLEY || sv_ev == SVE_BANNER || sv_ev == SVE_CACHE)) return 0;   /* (B24) no removed-event HUD */
    if (s < 0) s = 0;
    switch (sv_ev) {
    case SVE_VOLLEY: snprintf(t, n, sv_old23() ? "VOLLEY IN %d - KEEP MOVING!" : "ARROWS IN %d S - KEEP MOVING!", s); return 1;
    case SVE_BANNER: p[0] = MEMF(sv_ev_e + 0xF0); p[1] = MEMF(sv_ev_e + 0xF4); d = sv_near_d(p, &who);
        snprintf(t, n, "%s  %d S   %d PACES %s", sv_old23() ? (sv_evil() ? "SLAY THE TRAITOR CAPTAIN" : "SLAY THE BANNER-BEARER") : "MARKED ORC", s, (int)d, sv_dir(p, who)); return 1;
    case SVE_CACHE: d = sv_near_d(sv_ev_p, &who); snprintf(t, n, "%s: %d PACES %s   %d S", sv_cache_name(), (int)d, sv_dir(sv_ev_p, who), s); return 1;
    case SVE_PATROL: snprintf(t, n, "KILLS %d/%d   %s %d S", sv_kills, sv_need, sv_evil() ? "THE WARBAND" : "THE PATROL", s); return 1;
    case SVE_DREAD: snprintf(t, n, "KILLS %d/%d   %s %d S", sv_kills, sv_need, sv_evil() ? "THE TRAITORS QUAIL" : "DREAD: THEY HIT HARDER", s); return 1;
    }
    return 0;
}
static int coop_project(float wx, float wy, float wz, float *fx, float *fy);
static void coop_el_copy(uint32_t dst, uint32_t src); static void coop_el_text(uint32_t el, const char *t); static void coop_el_draw(uint32_t el);
static void sv_hold_draw25(uint32_t tmpl)
{
    static uint32_t el; extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    float pm[5], kk; int j;
    if (!sv_on() || sv_over || vs_state != 0 || !sv_hold_active25() || tmpl < 0x10000u) return;
    if (!el && !(el = xbox_ContiguousAlloc(0xDCu, 16u))) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (j = 0; j < 40; j++) { float a = 6.2831853f * (float)j / 40.0f, fx, fy, hx, hy;
        if (!coop_project(sv_hold_p25[0] + 6.0f * cosf(a), sv_hold_p25[1] + 6.0f * sinf(a), sv_hold_p25[2] + 0.15f, &fx, &fy)) continue;
        if (fx < 8.0f || fx > 632.0f || fy < 8.0f || fy > 472.0f) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        coop_el_copy(el, tmpl); MEM32(el + 8) = (uint32_t)(int32_t)(hx - 4.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 8.0f);
        MEM32(el + 0x10) = 12; MEM32(el + 0x14) = 18; MEM32(el + 0x20) = sv_hold_in25 ? 0xFF40FF60u : 0xFF40C0FFu;
        coop_el_text(el, "."); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}
static void sv30_gate_draw(uint32_t tmpl);

/* (SV13A) the wave's line said only "QUEDAN N": the boss (name, health, rage) and this wave's boon now stay on it.
 * Playtest 11-28: "no hay bosses, no hay bonificacion por rondas" -- both existed, neither was on screen. TT_VS_OLDSV13A=1: off */
static void sv13_status(char *t, size_t n)
{
    int left = sv_need > sv_kills ? sv_need - sv_kills : 0, pct = sv42_boss_percent();
    if (!getenv("TT_VS_OLDSV13A") && pct >= 0 && sv_boss_e && sv_standing(sv_boss_e))
        snprintf(t, n, tt_mode_text("WAVE %d - BOSS %s %d%%%s", "OLEADA %d - JEFE %s %d%%%s"), sv_wave, sv42_boss_name(), pct,
            sv42_boss_rage ? tt_mode_text(" ENRAGED", " FURIOSO") : "");
    else if (!getenv("TT_VS_OLDSV13A") && sv_boon > SVB_NONE && sv_boon <= SVB_WEAK)
        snprintf(t, n, tt_mode_text("WAVE %d - %d LEFT - %s", "OLEADA %d - QUEDAN %d - %s"), sv_wave, left,
            sv10p(sv_boon_short[sv_boon], sv_boon_short_es[sv_boon]));
    else snprintf(t, n, tt_mode_text("WAVE %d - %d LEFT", "OLEADA %d - QUEDAN %d"), sv_wave, left);
}

static void sv41_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el, notice; char text[96];
    sv30_gate_draw(tmpl);
    if (!getenv("TT_VS_SVOLDHUD") && sv_on() && vs_state != 2 && !tt_vs_results_shown()
        && coop_va_ok(tmpl, 0xDCu)) {
        static uint32_t compact;
        char wave_status[80];
        const char *message = vs_notice_live && vs_text[0] && (int32_t)(coop_now() - vs_banner_until) < 0 ? vs_text : NULL;
        const char *status = message ? message : sv30_banner();
        if (status && status[0] >= '1' && status[0] <= '9' && !status[1]) status = NULL;
        if (!status && sv_wave > 0) {
            sv13_status(wave_status, sizeof wave_status);   /* (SV13A) boss and boon on the wave's line */
            status = wave_status;
        }
        if (status && status[0]) {
            uint32_t panel, label;
            if (!compact) compact = xbox_ContiguousAlloc(3u * 0xDCu, 16u);   /* (FIN1) a second line */
            panel = compact; label = compact + 0xDCu;
            if (compact) {
                int x = message ? 100 : 300, y = message ? 352 : 8, width = message ? 440 : 332;
                if (message && strlen(message) > 40 && !getenv("TT_VS_OLDREV4O")) { x = 60; width = 520; }   /* (REV4O) its last word did not fit */
                if (!message && !sv_solo() && !getenv("TT_VS_OLDU203H")) { x = 154; y = 84; }   /* (U203H) co-op: P2's name and bar are top right; under the bars, in the middle */
                char l1[96], l2[96]; int tall = 40; l1[0] = l2[0] = 0;
                if (!getenv("TT_VS_OLDFIN1") && !strpbrk(status, "#@")) {   /* (FIN1) the status line lost its tail (a word that does not fit is not drawn): wider, then two lines */
                    int n = (int)strlen(status), f7 = !getenv("TT_VS_OLDFIN7"), need = n * (f7 ? 11 : 10) + 22, lim = f7 ? 52 : 57;   /* (FIN7) 11 px a letter */
                    if (need > width) {
                        if (!message) { y = 84; }
                        width = need > 600 ? 600 : need; x = (640 - width) / 2;
                        if (n > lim) { int cut = -1, k;
                            for (k = 0; k + 3 <= n && k < lim; k++) if (status[k] == ' ' && (status[k + 1] == '-' || k > 30)) { if (status[k + 1] == '-' || cut < 0 || status[cut + 1] != '-') cut = k; }
                            if (cut > 0) { snprintf(l1, sizeof l1, "%.*s", cut, status);
                                k = cut; while (status[k] == ' ' || status[k] == '-') k++;
                                snprintf(l2, sizeof l2, "%s", status + k); tall = 72; } } } }
                sv_fin7_low = !message && tall > 40 ? y + tall : 0;   /* (FIN7) */
                coop_el_copy(panel, 0x4A0398u + 7u * 0xDCu);
                MEM32(panel + 8) = (uint32_t)x; MEM32(panel + 12) = (uint32_t)y;
                MEM32(panel + 16) = (uint32_t)width; MEM32(panel + 20) = (uint32_t)tall;
                MEM32(panel + 32) = 0xC0101010u; MEM8(panel + 36) = 1; coop_el_draw(panel);
                coop_el_copy(label, tmpl);
                MEM32(label + 8) = (uint32_t)(x + 8); MEM32(label + 12) = (uint32_t)(y + 4);
                MEM32(label + 16) = (uint32_t)(width - 16); MEM32(label + 20) = 32u;
                MEM32(label + 32) = message && vs_text_col ? vs_text_col : 0xFFFFFFFFu;
                coop_el_text(label, l1[0] ? l1 : status); MEM8(label + 36) = 1; coop_el_draw(label);
                if (l2[0]) { uint32_t lab2 = compact + 2u * 0xDCu;
                    coop_el_copy(lab2, label); MEM32(lab2 + 12) = (uint32_t)(y + 36);
                    coop_el_text(lab2, l2); MEM8(lab2 + 36) = 1; coop_el_draw(lab2); }
            }
        }
    }
    if (sv_on() && !tt_vs_results_shown() && coop_va_ok(tmpl, 0xDCu)
        && sv44_notice_text[0] && (int32_t)(coop_now() - sv44_notice_until) < 0) {
        if (!notice) notice = xbox_ContiguousAlloc(0xDCu, 16u);
        if (notice) {
            static uint32_t notice2; int n4 = (int)strlen(sv44_notice_text);
            coop_el_copy(notice, tmpl); MEM32(notice + 8) = 150u; MEM32(notice + 0xC) = 430u;
            MEM32(notice + 0x10) = 340u; MEM32(notice + 0x14) = 32u; MEM32(notice + 0x20) = 0xFF40E0FFu;
            if (!getenv("TT_VS_OLDFIN4") && n4 * 10 + 6 > 300 && (notice2 || (notice2 = xbox_ContiguousAlloc(0xDCu, 16u)))) {
                /* (FIN4) a long notice ran over the arrows: two lines between the corner gauges (x 170..470) */
                char a4[96], b4[96]; int k, cut = -1;
                for (k = 1; k < n4 - 1; k++) if (sv44_notice_text[k] == ' ' && (cut < 0 || abs(k - n4 / 2) < abs(cut - n4 / 2))) cut = k;
                if (cut > 0 && cut < 95 && n4 - cut < 95) {
                    snprintf(a4, sizeof a4, "%.*s", cut, sv44_notice_text); snprintf(b4, sizeof b4, "%s", sv44_notice_text + cut + 1);
                    MEM32(notice + 8) = 170u; MEM32(notice + 0xC) = 404u; MEM32(notice + 0x10) = 300u;
                    coop_el_copy(notice2, notice); MEM32(notice2 + 0xC) = 432u;
                    coop_el_text(notice, a4); MEM8(notice + 0x24) = 1; coop_el_draw(notice);
                    coop_el_text(notice2, b4); MEM8(notice2 + 0x24) = 1; coop_el_draw(notice2);
                    n4 = -1; } }
            if (n4 >= 0) { coop_el_text(notice, sv44_notice_text); MEM8(notice + 0x24) = 1; coop_el_draw(notice); }
        }
    }
    if (sv_on() && sv_rise_t && sv_rise_line[0] && vs_state == 0 && coop_va_ok(tmpl, 0xDCu)) {
        static uint32_t panel[2];
        int i;
        for (i = 0; i < 2; ++i) {
            uint32_t el;
            if (!panel[i]) panel[i] = xbox_ContiguousAlloc(0xDCu, 16u);
            el = panel[i];
            if (!el) continue;
            coop_el_copy(el, tmpl);
            MEM32(el + 8) = 90u;
            MEM32(el + 0xC) = 270u + 30u * (uint32_t)i;
            MEM32(el + 0x10) = 460u;
            MEM32(el + 0x14) = 32u;
            MEM32(el + 0x20) = i ? 0xFFFFFFFFu : 0xFF40C0FFu;
            coop_el_text(el, i ? tt_mode_text("D-PAD UP/DOWN   X TO CONFIRM", "CRUCETA ARRIBA/ABAJO   X PARA CONFIRMAR") : sv_rise_line);
            MEM8(el + 0x24) = 1;
            coop_el_draw(el);
        }
    }
    if (!getenv("TT_VS_OLDF8B") && sv_on() && !sv_over && vs_state == 0 && !tt_vs_results_shown()
        && coop_va_ok(tmpl, 0xDCu) && ((coop_now() / 300u) & 1u)) {   /* (F8B) low health, blinking */
        static uint32_t low; char lt[40]; int w, n = 0; lt[0] = 0;
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
            uint32_t h = w ? coop_p2 : coop_first_char; int32_t hp, mx;
            if (h < 0x10000u || coop_down[w] || vs_fell[w]) continue;
            hp = (int32_t)MEM32(h + 0x2FC); mx = (int32_t)MEM32(h + 0x300);
            if (hp <= 0 || mx <= 0 || hp * 4 > mx) continue;
            n |= 1 << w;
        }
        if (n) {
            if (sv_solo()) snprintf(lt, sizeof lt, "%s", tt_mode_text("LOW HEALTH", "VIDA BAJA"));
            else snprintf(lt, sizeof lt, tt_mode_text("%s LOW HEALTH", "%s VIDA BAJA"), n == 3 ? "P1 P2" : n == 1 ? "P1" : "P2");
            if (!low) low = xbox_ContiguousAlloc(0xDCu, 16u);
            if (low) {
                coop_el_copy(low, tmpl); MEM32(low + 8) = 300u; MEM32(low + 0xC) = 52u;
                MEM32(low + 0x10) = 332u; MEM32(low + 0x14) = 28u; MEM32(low + 0x20) = F8J_COL(0xFF3030FFu);   /* (F8J) red, ABGR */
                coop_el_text(low, lt); MEM8(low + 0x24) = 1; coop_el_draw(low);
            }
        }
    }
    if (!getenv("TT_VS_SVOLDHUD")) return;
    if (!sv41_on("TT_VS_SVNOSCORE") || !sv41_on("TT_VS_SVNOHUD41") || sv_over
        || vs_state != 0 || tmpl < 0x10000u) return;
    if (sv42_safe() && !coop_va_ok(tmpl, 0xDCu)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (sv41_on("TT_VS_SVNOREC")) snprintf(text, sizeof text, "MARCADOR %u  RECORD %u%s",
        sv41_score, sv41_record, sv41_newrecord ? " NUEVO RECORD" : "");
    else snprintf(text, sizeof text, "MARCADOR %u", sv41_score);
    if (sv42_boss_percent() >= 0) snprintf(text, sizeof text, "MARCADOR %u | %s %d%%%s",
        sv41_score, sv42_boss_name(), sv42_boss_percent(), sv42_boss_rage ? " FURIA" : "");
    coop_el_copy(el, tmpl); MEM32(el + 8) = 8u; MEM32(el + 0xC) = 140u;
    MEM32(el + 0x10) = 624u; MEM32(el + 0x14) = 20u; MEM32(el + 0x20) = 0xFF40E0FFu;
    coop_el_text(el, text); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
static void sv32_draw(uint32_t tmpl);   /* B32, defined after Survival */
static void sv9_draw(uint32_t tmpl);   /* (F9A) versus_sv_bloque3.inc */
static void sv9d_draw(uint32_t tmpl);   /* (F9D) */
static void sv9e_draw(uint32_t tmpl);   /* (F9E) */
static void sv9g_draw(uint32_t tmpl);   /* (F9G) */
static void sv9i_draw(uint32_t tmpl);   /* (F9I) */
static void sv9k_draw(uint32_t tmpl);   /* (F9K) */
static void sv9l_draw(uint32_t tmpl);   /* (F9L) */
static void sv9m_draw(uint32_t tmpl);   /* (F9M) */
static void sv9n_draw(uint32_t tmpl);   /* (F9N) */
static void sv9v_draw(uint32_t tmpl);   /* (F9V) */
static void sv9w_draw(uint32_t tmpl);   /* (F9W) */
static void sv9z_draw(uint32_t tmpl);   /* (F9Z) */
static void sv10a_draw(uint32_t tmpl);   /* (F10A) */
static void sv10j_draw(uint32_t tmpl);   /* (F10J) */
static void sv10l_draw(uint32_t tmpl);   /* (F10L) */
static void sv10n_draw(uint32_t tmpl);   /* (F10N) */
static void sv10o_draw(uint32_t tmpl);   /* (F10O) */
static float sv9o_x[8], sv9o_y[8]; static int sv9o_n;   /* (F9O) the edge marks drawn this frame */
static void sv9o_nudge(float *hx, float *hy)   /* (F9O) none on another */
{
    int k, moved = 1, guard = 0;
    if (getenv("TT_VS_OLDF9O")) return;
    while (moved && guard++ < 8) {
        moved = 0;
        for (k = 0; k < sv9o_n; k++)
            if (fabsf(*hx - sv9o_x[k]) < 140.0f && fabsf(*hy - sv9o_y[k]) < 24.0f) { *hy += *hy > 300.0f ? -26.0f : 26.0f; moved = 1; break; }
    }
    if (!getenv("TT_VS_OLDFIN7") && *hy > 370.0f) {   /* (FIN7) not over the gauges or the arrows */
        if (*hx - 80.0f < 170.0f) *hx = 250.0f;
        else if (*hx + 80.0f > 470.0f) *hx = 390.0f;
    }
    if (sv9o_n < 8) { sv9o_x[sv9o_n] = *hx; sv9o_y[sv9o_n] = *hy; ++sv9o_n; }
}
static void sv_draw(uint32_t tmpl)   /* (B21, the HUD as the damage numbers) the event's mark: "!" over the banner-bearer, "V" over the cache */
{
    static uint32_t el; extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    float pm[5], kk, x, y, z, fx, fy, hx, hy; uint32_t e, al; const char *t;
    sv9o_n = 0;   /* (F9O) a new frame's marks */
    sv32_draw(tmpl);   /* B32: bars and event observer */
    sv41_draw(tmpl);
    sv_hold_draw25(tmpl);
    sv9_draw(tmpl);   /* (F9A) the loot on the ground, the last orcs */
    sv9d_draw(tmpl);   /* (F9D) the loot carrier */
    sv9e_draw(tmpl);   /* (F9E) the relics */
    sv9g_draw(tmpl);   /* (F9G) the power point */
    sv9i_draw(tmpl);   /* (F9I) the nemesis */
    sv9k_draw(tmpl);   /* (F9K) the eagles */
    sv9l_draw(tmpl);   /* (F9L) the oil */
    sv9m_draw(tmpl);   /* (F9M) the banner */
    sv9n_draw(tmpl);   /* (F9N) the Palantir */
    sv9v_draw(tmpl);   /* (F9V) the shield's piece */
    sv9w_draw(tmpl);   /* (F9W) the sapper */
    sv10a_draw(tmpl);   /* (F10A) the beacon */
    sv10j_draw(tmpl);   /* (F10J) the ballista */
    sv10l_draw(tmpl);   /* (F10L) the horn blower */
    sv10n_draw(tmpl);   /* (F10N) the volleys */
    sv10o_draw(tmpl);   /* (F10O) the shaman */
    sv10d_draw(tmpl);   /* (F10D) the nemesis */
    sv10e_draw(tmpl);   /* (F10E) the challenge */
    sv9z_draw(tmpl);   /* (F9Z) where the blow came from */
    if (!sv_old24()) return;   /* (B24) no marked-orc or healing-cache sign */
    if (!sv_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || (sv_ev != SVE_BANNER && sv_ev != SVE_CACHE)) return;
    if (!el && !(el = xbox_ContiguousAlloc(0xDC, 16u))) return;
    if (sv_ev == SVE_BANNER) { e = sv_ev_e; if (!sv_standing(e)) return; x = MEMF(e + 0xF0); y = MEMF(e + 0xF4); z = MEMF(e + 0xF8) + 5.6f; t = "!"; }
    else { x = sv_ev_p[0]; y = sv_ev_p[1]; z = sv_ev_p[2] + 3.0f; t = "V"; }
    if (!coop_project(x, y, z, &fx, &fy)) return;
    if (sv_ev == SVE_BANNER) fy -= 24.0f;
    if (fy < 124.0f) fy = 124.0f;
    if (fx < 8.0f || fx > 632.0f || fy > 472.0f) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    al = (coop_now() / 250u) & 1u ? 0xFFu : 0x90u;   /* (blinking) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 20.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 15.0f); MEM32(el + 0x10) = 40; MEM32(el + 0x14) = 30;
    MEM32(el + 0x20) = (sv_ev == SVE_BANNER ? 0x0030C0FFu : 0x0040FF60u) | (al << 24);
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (B23) the hunt (a playtest: "the enemies should know where you are and come after you, as the zombies of Black Ops"):
 * every 0.5 s each orc standing is set on the nearer hero in the game (the game's target setter 0x53AE0, thiscall, as the
 * co-op's threat steering) and kept awake (+0x110 0x9000, as the risen ones); the far ones fetched sooner and nearer (32
 * units off for 3 s, one each 0.9 s), the slain up 14-34 off (was 18-55). Lurtz is left to his script. TT_VS_SVNOHUNT: off */
void sub_00053AE0(void);
static float sv_far_d(void) { return sv_old23() ? 45.0f : 32.0f; }
static void sv_pm_join25(uint32_t e, uint32_t h)   /* (B25) the orc onto its hero's pathmap, when that one has its spot */
{
    uint32_t pe = MEM32(e + 0x2ECu), ph = MEM32(h + 0x2ECu);
    if (sv_old25() || !getenv("TT_VS_SVPM") || pe == ph || ph >= 256u || pe >= 256u) return;
    if (!sv_pm_walk25(ph, MEMF(e + 0xF0), MEMF(e + 0xF4))) { if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] pathmap e %08X on %u, hero on %u: not on it\n", e, pe, ph); return; }
    MEM32(e + 0x2ECu) = ph; if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] pathmap e %08X %u -> %u (the hero's)\n", e, pe, ph);
}
/* (F4C) the attackers a hero has now: standing orcs within 14 u whose brain is in attack mode on him (c+0x108 set) */
static int sv_f4c_busy(uint32_t h)
{
    int i, n = 0;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c; float dx, dy;
        if (!sv_standing(e)) continue;
        c = MEM32(e + 0x494); if (!coop_va_ok(c, 0x240u) || MEM32(c + 0x98) != h) continue;
        if (MEM32(c + 0x108) == 0u && (getenv("TT_VS_OLDF4E") || MEM32(c + 0x58) != 4u)) continue;   /* (F4E) state 4: attacking */
        dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (dx * dx + dy * dy < 196.0f) n++; }
    return n;
}
static float sv_f4g_reach = 2.5f; static uint32_t sv_f4g_gap = 1500u; static int sv_f4g_far;   /* (F4G) */
static void sv_hunt(uint32_t now)
{
    static uint32_t t, lt; int i, w, n = 0, set = 0; float sum = 0.0f, best = 1e9f;
    if (sv_old23() || getenv("TT_VS_SVNOHUNT") || now - t < 500u) return;
    int choose = !sv_oldhunt25() && !getenv("TT_VS_OLDCQ14W");
    t = now;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c, want = 0; float bd = 1e9f;
        if (!sv_standing(e) || coop_is_lurtz(e) || (!sv_oldhunt25() && e == sv_boss_e)) { sv_f[i].stall_t = 0; sv_chase25[i].e = 0; continue; }
        if (!sv_old24() && !getenv("TT_VS_SVNOSTALL")) {   /* (B24) stuck after a blow: the same state (0xD-0x14), pose and spot for 5 s (b24_t24/t29/t30: frozen for good in 0xD/0x13, pose 3) */
            uint32_t s = MEM32(e + 0x408), ps = MEM32(e + 0x41C); float mx = MEMF(e + 0xF0) - sv_f[i].sx, my = MEMF(e + 0xF4) - sv_f[i].sy;
            if (s < 0xDu || s > 0x14u || s != sv_f[i].st || ps != sv_f[i].pose || mx * mx + my * my > 0.25f) {
                sv_f[i].st = s; sv_f[i].pose = ps; sv_f[i].sx = MEMF(e + 0xF0); sv_f[i].sy = MEMF(e + 0xF4); sv_f[i].stall_t = s < 0xDu || s > 0x14u ? 0 : now | 1u; }
            else if (sv_f[i].stall_t && now - sv_f[i].stall_t >= 5000u) { uint32_t a0 = 0, sm = e + 0x3D8;
                tt_gcall(0x00053000u, sm, 1, &a0); MEM32(sm + 0x50) = 0; MEM32(sm + 0x54) = 0; MEM32(sm + 0xC) = 0; MEM32(sm + 8) = 0; MEM32(e + 0x408) = 1u; MEMF(e + 0x420) = 0.0f;
                sv_f[i].stall_t = 0; sv_f[i].st = 1u;
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X stuck 5 s (state %X, pose %X, health %d): freed, pose now %X\n", e, s, ps, (int32_t)MEM32(e + 0x2FC), MEM32(e + 0x41C)); }
        }
        if (choose) {
            uint32_t nearest = 0;
            float nearest_d = 1e9f, score = 1e9f;
            uint32_t ctl = MEM32(e + 0x494u), current = 0;
            int striking = 0;
            if (coop_va_ok(ctl, 0x240u) && MEM32(ctl + 4u) == e) {
                current = MEM32(ctl + 0x98u);
                striking = MEM32(ctl + 0x108u) != 0;
            }
            for (w = 0; w < 2; ++w) {
                uint32_t h = sv_hero(w);
                float dx, dy, dz, d, candidate;
                if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
                dx = MEMF(e + 0xF0u) - MEMF(h + 0xF0u);
                dy = MEMF(e + 0xF4u) - MEMF(h + 0xF4u);
                dz = fabsf(MEMF(e + 0xF8u) - MEMF(h + 0xF8u));
                d = sqrtf(dx * dx + dy * dy);
                if (d < nearest_d) { nearest = h; nearest_d = d; }
                /* Restore pressure on the nearer hero when the other is
                 * separated; otherwise finish a swing already in range. */
                candidate = d + 2.0f * fmaxf(0.0f, dz - 2.0f);
                if (h == current && dz < 2.8f && d <= 8.0f) candidate -= striking && d <= 5.5f ? 3.0f : 1.5f;
                if (candidate < score) { score = candidate; bd = d * d; want = h; }
            }
            if (want && want != nearest && getenv("TT_VS_SVLOG"))
                tt_dbg("[CQ14W] t %u enemy %08X targets %08X at %.1f u over %08X at %.1f u\n",
                    now, e, want, sqrtf(bd), nearest, nearest_d);
        } else {
            for (w = 0; w < 2; w++) { uint32_t h = sv_hero(w); float dx, dy; if (h < 0x10000u || coop_down[w]) continue;
                dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; want = h; } }
        }
        if (!want) continue;
        n++; bd = sqrtf(bd); sum += bd; if (bd < best) best = bd;
        MEM32(e + 0x110) |= 0x9000u;
        c = MEM32(e + 0x494);
        if (sv_oldhunt25()) {   /* original B24 setter and cadence */
            if (c < 0x10000u || c >= 0x88000000u || MEM32(c + 0x98) == want) continue;
            { uint32_t sp = esp, r0 = eax, r1 = ecx, r2 = edx; PUSH32(esp, want); PUSH32(esp, 0x00053AE0u); ecx = c; sub_00053AE0(); esp = sp; eax = r0; ecx = r1; edx = r2; set++; }
        } else {
            int engage = 0;
            if (!coop_va_ok(c, 0x240u) || (MEM32(c) & (0x60000u | 0x8000u))) { sv_chase25[i].e = 0; continue; }
            if (getenv("TT_VS_SVGRAPH")) { static uint32_t bst[SV_MAXF], be[SV_MAXF];   /* (B25 research) */
                sv_gdump25(c);
                if (be[i] != e) { be[i] = e; bst[i] = ~0u; }
                if (bd < 25.0f && MEM32(c + 0x58) != bst[i]) {
                    tt_dbg("[BRAIN] %u e %08X G %08X state %d -> %u (%.1f s) d %.1f | in %08X:%08X hist %08X:%08X | 98 %08X 9C %08X A0 %08X 108 %X 23D %u 23E %u | anim %X %X\n", now, e, MEM32(c + 0x50), (int)bst[i], MEM32(c + 0x58), MEMF(c + 0x60), bd,
                        MEM32(c + 0x34), MEM32(c + 0x30), MEM32(c + 0x3C), MEM32(c + 0x38), MEM32(c + 0x98), MEM32(c + 0x9C), MEM32(c + 0xA0), MEM32(c + 0x108), MEM8(c + 0x23D), MEM8(c + 0x23E), MEM32(e + 0x408), MEM32(e + 0x41C));
                    bst[i] = MEM32(c + 0x58); } }
            if (!getenv("TT_VS_SVNOWAKE") && (bd < 25.0f || !getenv("TT_VS_OLDSVW")) && (MEM32(c + 0x58) == 1u || MEM32(c + 0x58) == 2u || (MEM32(c + 0x58) == 0u && !getenv("TT_VS_OLDSVW")))) { static uint32_t wk[SV_MAXF];   /* (B25) idle 1/2 -> combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first */
                if (now - wk[i] >= 400u) { uint32_t inw = getenv("TT_VS_SVWAKE9") ? 9u : MEM32(c + 0x58) == 0u ? 22u : 6u; wk[i] = now; sv_wakes25++;
                    if (!getenv("TT_VS_OLDSVW")) { MEM32(c + 0x30u) &= ~0x00200000u; MEM32(c + 0x38u) &= ~0x00200000u; }
                    tt_gcall(0x00055C70u, c + 0x20u, 1, &inw);
                    if (getenv("TT_VS_SVGRAPH")) tt_dbg("[BRAIN] %u wake e %08X state %u input %u -> in %08X:%08X block %08X:%08X\n", now, e, MEM32(c + 0x58), inw, MEM32(c + 0x34), MEM32(c + 0x30), MEM32(c + 0x4C), MEM32(c + 0x48)); } }
            if (!getenv("TT_VS_OLDF4C") && !getenv("TT_VS_SVNOWAKE")) {   /* (F4C) circling close (native turn-taking): into attack mode, a few at a time */
                static uint32_t near_t[SV_MAXF], near_e[SV_MAXF], push_t[2], after_e[SV_MAXF];
                int hw = want == sv_hero(1) ? 1 : 0, wv = sv_wave > 0 ? sv_wave : 1, f4e = !getenv("TT_VS_OLDF4E"), f4f = !getenv("TT_VS_OLDF4F");
                uint32_t bs = MEM32(c + 0x58);
                if (after_e[i] == e && getenv("TT_VS_SVLOG")) tt_dbg("[F4C] after e %08X d %.1f state %u 108 %X\n", e, bd, bs, MEM32(c + 0x108));
                after_e[i] = 0;
                if (near_e[i] != e) { near_e[i] = e; near_t[i] = 0; }
                if (bd >= 14.0f || MEM32(c + 0x108) != 0u || MEM32(c + 0x98) != want
                    || (f4e && bs != 8u && bs != 10u && bs != 12u && bs != 14u && bs != 16u)) near_t[i] = 0;
                else if (!near_t[i]) near_t[i] = now | 1u;
                else if (!getenv("TT_VS_OLDC34F") && bd > 5.0f && now - near_t[i] >= 700u) {   /* (C34F) too far to swing: walk in */
                    static uint32_t c34f_walk[SV_MAXF]; static unsigned c34f_n;
                    if (now - c34f_walk[i] >= 1000u) { c34f_walk[i] = now; ia1_chase(c, e, want, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++;
                        if (!(c34f_n++ & 31u)) tt_dbg("[C34F] t %u e %08X circling at %.1f u: walk in (n %u)\n", now, e, bd, c34f_n); }
                }
                else if (now - near_t[i] >= (f4f ? 700u : 1500u)) {
                    uint32_t gap = wv >= 12 ? 700u : 2500u - 150u * (uint32_t)(wv - 1);
                    int cap = 2 + (wv - 1) / 3, busy;
                    if (cap > 5) cap = 5;
                    if (f4f) {   /* (F4F) more often: 1.4 s - 90 ms a round, 0.5 s from round 10; 2 + (R-1)/2 attackers, 6 at most */
                        gap = wv >= 10 ? 500u : 1400u - 90u * (uint32_t)(wv - 1);
                        if (getenv("TT_VS_F4FGAP")) gap = (uint32_t)atoi(getenv("TT_VS_F4FGAP"));
                        cap = 2 + (wv - 1) / 2; if (cap > 6) cap = 6;
                    }
                    { extern int tt_sv_horde(void); if (!getenv("TT_VS_OLDC34F") && tt_sv_horde()) { cap = 10; gap = 250u; } }   /* (C34F) the horde: more at once */
                    if (now - push_t[hw] >= gap && (busy = sv_f4c_busy(want)) < cap) {
                        push_t[hw] = now; near_t[i] = 0;
                        if (!f4e || getenv("TT_VS_F4C53")) { tt_gcall(0x00053EE0u, c, 0, NULL); MEM32(c + 0xA0) = want; }
                        else { uint32_t in = getenv("TT_VS_F4CIN") ? (uint32_t)atoi(getenv("TT_VS_F4CIN")) : 0x14u;   /* (F4E) the graph's attack edge */
                            tt_gcall(0x00055C70u, c + 0x20u, 1, &in); after_e[i] = e;
                            if (f4f && !getenv("TT_VS_F4FNOA0")) MEM32(c + 0xA0) = want; }   /* (F4F) the attack target too */
                        if (getenv("TT_VS_SVLOG")) tt_dbg("[F4C] push e %08X d %.1f state %u busy %d cap %d wave %d\n", e, bd, MEM32(c + 0x58), busy, cap, wv);
                    }
                }
            }
            if (MEM32(c + 0x98) != want) engage = 1;   /* (0x53AE0 would hide the change from the brain) */
            if (sv_chase25[i].e != e || sv_chase25[i].c != c || sv_chase25[i].hero != want) engage = 1;
            else if (now - sv_chase25[i].t >= 4000u) {
                float advance = sv_chase25[i].distance - bd;
                /* A target already within swing range and actively fighting is
                   expected to stop advancing. Do not restart its engagement. */
                int fighting = !getenv("TT_VS_OLDCQ14Q") && bd <= 4.5f &&
                    fabsf(MEMF(e + 0xF8u) - MEMF(want + 0xF8u)) < 2.8f &&
                    (MEM32(c + 0x108u) || MEM32(c + 0x58u) == 4u);
                if (advance < 3.0f && fighting && getenv("TT_VS_SVLOG"))
                    tt_dbg("[CQ14Q] t %u enemy %08X keeps fighting hero %08X at %.1f u\n", now, e, want, bd);
                if (advance < 3.0f && !fighting) {
                    tt_dbg("[SURV] still passive e %08X hero %08X t %u elapsed %u distance %.1f->%.1f advance %.1f | st %X pose %X 110 %08X 49C %08X hp %d | c %08X 108 %X 50 %08X 98 %08X A0 %08X 23D %u\n", e, want, now, now - sv_chase25[i].t, sv_chase25[i].distance, bd, advance, MEM32(e + 0x408), MEM32(e + 0x41C), MEM32(e + 0x110), MEM32(e + 0x49C), (int32_t)MEM32(e + 0x2FC), MEM32(c), MEM32(c + 0x108), MEM32(c + 0x50), MEM32(c + 0x98), MEM32(c + 0xA0), MEM8(c + 0x23D));
                    { uint32_t sf = 0xFFu; if (MEM32(0x3C35C0u) >= 0x10000u) sf = MEM8(MEM32(0x3C35C0u) + (uint32_t)MEM8(e + 0x11A) * 8u + 4u);
                      tt_dbg("[SURV]   sector %u on %u 464 %u | brain state %u time %.1f B4 %08X 9C %08X\n", MEM8(e + 0x11A), sf, MEM8(e + 0x464), MEM32(c + 0x58), MEMF(c + 0x60), MEM32(c + 0xB4), MEM32(c + 0x9C)); }
                    tt_dbg("[SURV]   brain in %08X:%08X mask %08X:%08X state vt %08X +4 %08X +8 %08X 24 %08X 3C %08X 40 %08X\n", MEM32(c + 0x34), MEM32(c + 0x30), MEM32(c + 0x4C), MEM32(c + 0x48), coop_va_ok(MEM32(c + 0x50), 12u) ? MEM32(MEM32(c + 0x50)) : 0u, coop_va_ok(MEM32(c + 0x50), 12u) ? MEM32(MEM32(c + 0x50) + 4) : 0u, coop_va_ok(MEM32(c + 0x50), 12u) ? MEM32(MEM32(c + 0x50) + 8) : 0u, MEM32(c + 0x24), MEM32(c + 0x3C), MEM32(c + 0x40));
                    tt_dbg("[SURV]   orders c+8 %08X (%08X %08X %08X) c+C %08X (%08X %08X %08X) c+10 %.2f %.2f | pm %u hero pm %u | 140 %.2f %.2f\n", MEM32(c + 8), coop_va_ok(MEM32(c + 8), 12u) ? MEM32(MEM32(c + 8)) : 0u, coop_va_ok(MEM32(c + 8), 12u) ? MEM32(MEM32(c + 8) + 4) : 0u, coop_va_ok(MEM32(c + 8), 12u) ? MEM32(MEM32(c + 8) + 8) : 0u,
                        MEM32(c + 0xC), coop_va_ok(MEM32(c + 0xC), 12u) ? MEM32(MEM32(c + 0xC)) : 0u, coop_va_ok(MEM32(c + 0xC), 12u) ? MEM32(MEM32(c + 0xC) + 4) : 0u, coop_va_ok(MEM32(c + 0xC), 12u) ? MEM32(MEM32(c + 0xC) + 8) : 0u, MEMF(c + 0x10), MEMF(c + 0x14), MEM32(e + 0x2EC), MEM32(want + 0x2EC), MEMF(e + 0x140), MEMF(e + 0x144));
                    tt_dbg("[SURV]   spot %.2f %.2f %.2f | c+18 %.2f c+1C %.2f | hero %.2f %.2f\n", MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8), MEMF(c + 0x18), MEMF(c + 0x1C), MEMF(want + 0xF0), MEMF(want + 0xF4));
                    engage = 1;
                }
                sv_chase25[i].distance = bd; sv_chase25[i].t = now;
            }
            if (engage) {
                { uint32_t a[4]; a[0] = want; a[1] = 0x42C80000u; a[2] = 1u; a[3] = 0x41200000u;   /* hero, 100.0, 1, 10.0: message 0x1A */
                  if (getenv("TT_VS_SVREL") && MEM32(c + 0xB4) != want) tt_gcall(0x00054C00u, c, 1, &want);   /* relation (ret 4) */
                  sv_pm_join25(e, want); MEM32(c + 0x9C) = 0; tt_gcall(0x00054410u, c, 4, a); set++;
                  if (!getenv("TT_VS_SVNOALERT") && !getenv("TT_VS_SVNOIN8")) { uint32_t in8 = 8u, k;   /* the alert, as 0x54C50 loc_00054DDF */
                      tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
                      for (k = 0; k < 16u; k += 4u) MEM32(c + 0xB8u + k) = MEM32(want + 0xF0u + k);
                      MEM32(c + 0xA0) = want; } }
                if (bd < 8.0f) tt_gcall(0x00053F20u, c, 1, &want);   /* thiscall c, one hero argument, ret 4; tt_gcall preserves guest registers */
                sv_chase25[i].e = e; sv_chase25[i].c = c; sv_chase25[i].hero = want; sv_chase25[i].t = now; sv_chase25[i].distance = bd;
                tt_dbg("[SURV] engage e %08X c %08X hero %08X t %u distance %.1f flags %08X\n", e, c, want, now, bd, MEM32(c));
            }
            else if (!getenv("TT_VS_SVNOKEEP") && bd < (getenv("TT_VS_SVKEEPD") ? (float)atof(getenv("TT_VS_SVKEEPD")) : 30.0f) && MEM32(c + 0xA0) != want
                     && now - sv_chase25[i].keep >= (getenv("TT_VS_SVKEEPMS") ? (uint32_t)atoi(getenv("TT_VS_SVKEEPMS")) : 0u)) {
                sv_chase25[i].keep = now; tt_gcall(0x00053F20u, c, 1, &want); sv_keeps25++; }   /* (B25) 0x56E40 -> 0x539F0 clears A0 */
            {   /* (F4G) the blow's reach and cadence; circling far off: the walk order too */
                uint32_t gs = MEM32(c + 0x58);
                int g = !getenv("TT_VS_OLDF4G") && !sv44_play(), circ = gs == 8u || gs == 10u || gs == 12u || gs == 14u || gs == 16u;
                sv_f4g_reach = g ? (getenv("TT_VS_F4GBLOWD") ? (float)atof(getenv("TT_VS_F4GBLOWD")) : 3.6f) : 2.5f;
                sv_f4g_gap = 1500u;
                if (g) { int wv = sv_wave > 0 ? sv_wave : 1; sv_f4g_gap = wv >= 13 ? 900u : 1500u - 50u * (uint32_t)(wv - 1); }
                sv_f4g_far = g && (circ || !getenv("TT_VS_OLDF4L")) && bd < 90.0f;   /* (F4L) any state, not only circling */
            }
            if (!getenv("TT_VS_SVNOORDER") && (bd < 30.0f || sv_f4g_far)) {   /* (B25) the move order and the blow, as the script natives 0xC6060 / 0xC60D0 */
                if (sv_chase25[i].oe != e) { sv_chase25[i].oe = e; sv_chase25[i].ot = now; sv_chase25[i].od = bd; sv_chase25[i].bt = 0; sv_chase25[i].pend = 0; }
                if (sv_chase25[i].pend && now - sv_chase25[i].pend >= 400u) { sv_chase25[i].pend = 0;   /* (B25) the walk after input 5, once */
                    if (bd > 2.5f && MEM32(c + 4) == e) {
                        ia1_chase(c, e, want, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++;
                        if (getenv("TT_VS_SVGRAPH")) tt_dbg("[BRAIN] %u walk e %08X after exit, state %u d %.1f op %08X head %08X path %08X\n", now, e, MEM32(c + 0x58), bd, MEM32(c + 8), coop_va_ok(MEM32(c + 8), 4u) ? MEM32(MEM32(c + 8)) : 0u, MEM32(c + 0xC)); } }
                if (bd > sv_f4g_reach) {
                    if (now - sv_chase25[i].ot >= 1500u) {
                        if (sv_chase25[i].od - bd < 1.0f && !getenv("TT_VS_SVNOEXIT5") && MEM32(c + 0x58) < 32u && ((1u << MEM32(c + 0x58)) & 0x55600u)) { uint32_t in5 = 5u;
                            MEM32(c + 0x38) &= ~0x20u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in5); sv_exits25++; sv_chase25[i].pend = now | 1u;   /* (B25) graph t102: input 5 -> hub 8 */
                            if (getenv("TT_VS_SVGRAPH")) tt_dbg("[BRAIN] %u exit e %08X state %u d %.1f in %08X block %08X\n", now, e, MEM32(c + 0x58), bd, MEM32(c + 0x30), MEM32(c + 0x48)); }
                        else if (sv_chase25[i].od - bd < 1.0f) { uint32_t k, z = 0;
                            if (getenv("TT_VS_SVOLDORDER")) { for (k = 0; k < 16u; k += 4u) MEM32(c + 0xB8u + k) = MEM32(want + 0xF0u + k);
                                tt_gcall(0x00053E60u, c, 1, &z); }   /* 0xB6CF0: order 0x89, a turn, not a walk */
                            else if (MEM32(c + 4) == e) { (void)z;
                                ia1_chase(c, e, want, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); }   /* (B25) 0xB71B0: walk to the hero (type 8, path in c+C); (IA1) kept when live */
                            sv_moves25++;
                            if (getenv("TT_VS_SVGRAPH")) tt_dbg("[BRAIN] %u order e %08X go to hero %08X d %.1f (was %.1f) state %u op %08X head %08X path %08X\n", now, e, want, bd, sv_chase25[i].od, MEM32(c + 0x58), MEM32(c + 8), coop_va_ok(MEM32(c + 8), 4u) ? MEM32(MEM32(c + 8)) : 0u, MEM32(c + 0xC)); }
                        sv_chase25[i].ot = now; sv_chase25[i].od = bd; } }
                else if (MEM32(c + 0x98) == want && now - sv_chase25[i].bt >= sv_f4g_gap) { uint32_t ty = sv_blows25 & 1u;   /* (F4G) gap was 1500 */
                    sv_chase25[i].bt = now; tt_gcall(0x00080410u, e, 1, &ty); sv_blows25++;
                    if (getenv("TT_VS_SVGRAPH")) tt_dbg("[BRAIN] %u blow e %08X type %u d %.1f state %u anim %X %X\n", now, e, ty, bd, MEM32(c + 0x58), MEM32(e + 0x408), MEM32(e + 0x41C)); } }
        }
    }
    if (getenv("TT_VS_SVLOG") && now - lt >= 3000u) { lt = now; tt_dbg("[SURV] the hunt: %d orcs on the heroes' track, %d set on them now, %.1f off on average, the nearest %.1f, kept %u, woken %u, sent %u, blows %u, freed %u, pulled %u (on screen %u, no walk %u, no ray %u, z %u), fetch found no spot %u\n", n, set, n ? sum / (float)n : 0.0f, n ? best : 0.0f, sv_keeps25, sv_wakes25, sv_moves25, sv_blows25, sv_exits25, sv_pulls25, sv_pullseen25, sv_pullwalk25, sv_pullray25, sv_pullz25, sv_fetchnone25); }
}

/* B26 owns admissions and life identities; the old 48 slots are just a view
 * for B25 health, hunt, boss and loot. The ledger covers every loaded actor,
 * independent of coop_chars order and independent of that view's capacity. */
enum { SV26_RESERVE, SV26_PARKED, SV26_ACTIVE, SV26_CORPSE };
#define SV26_MASK (0x20u | 0x100u | 0x9000u | 0x20000u)
typedef struct sv26_weapon26 {
    uint32_t e, bits; struct sv26_weapon26 *next;
} sv26_weapon26;
typedef struct sv26_enemy26 {
    uint32_t e, name, bits, dead, far, order;
    uint32_t strand_t, ground_check, bad_ground_since;
    uint32_t b45_admit, b45_contact;
    uint32_t still_since;
    float still_at[3];
    uint32_t idle_since49;
    float idle_at49[3];
    uint32_t reach_plane,reach_progress; float reach_from; int unreachable;
    uint32_t stuck_t, idle_t; float stuck_from, stuck_best;
    float f4j_at[3]; int f4j_set;   /* (F4J) where it was admitted */
    uint32_t f4m_t, f4m_go; float f4m_at[3]; int32_t f4m_hp;   /* (F4M) standoff watch */
    uint32_t r3_retry, r3_t, r3_near; float r3_best; int32_t r3_hp; int r3_ranged;   /* (REV3S) wake-up and trapped watch */
    int pulling, long_ingress;
    int state, saved, counted, scaled; int32_t hp0, hp;
    sv26_weapon26 *weapons; struct sv26_enemy26 *next;
} sv26_enemy26;
typedef struct { unsigned level; int zone; float p[3]; } sv26_seed26;
/* First row of each label is its explicit start/checkpoint. Corridor rows
 * share labels: they never add an unlock. Z is an anchor, verified by ray. */
static const sv26_seed26 sv26_seeds26[] = {
    /* (B34) B31: 04balin1.bfa placements; first row per zone is checkpoint. */
    {3,1,{  8.390f,  -2.986f, 1.877f}},
    {3,1,{  0.622f,   5.878f, 1.877f}},
    {3,2,{ -8.987f,  13.404f, 1.877f}},
    {3,2,{ -8.863f,  21.587f, 1.877f}},
    {3,3,{ 12.610f,  31.614f, 1.877f}},
    {3,3,{ 18.740f,  20.862f, 1.877f}},
    {4,1,{-16.0f,25.5f,20.1f}}, {4,1,{97.0f,-67.0f,12.0f}},
    {4,1,{98.41f,-65.59f,0.76f}}, {4,1,{101.58f,-38.62f,0.63f}},
    /* B39: ring at 35 u around the hero start (98,-65) plus the native site
     * the B35 candidate log accepted; Z is a hint, the ground ray decides. */
    {4,1,{94.9f,-102.5f,11.3f}}, {4,1,{133.0f,-65.0f,2.0f}},
    {4,1,{122.7f,-40.3f,2.0f}}, {4,1,{98.0f,-30.0f,2.0f}},
    {4,1,{73.3f,-40.3f,2.0f}}, {4,1,{63.0f,-65.0f,2.0f}},
    {4,1,{73.3f,-89.7f,2.0f}}, {4,1,{122.7f,-89.7f,2.0f}},
    {4,2,{240.0f,-55.0f,-1.4f}}, {4,2,{409.0f,-71.0f,-9.7f}},
    {4,3,{470.0f,-205.0f,-37.0f}}, {4,3,{512.0f,-306.0f,-48.0f}},
    {4,4,{550.0f,-370.0f,-57.0f}}, {4,4,{543.0f,-440.0f,-57.0f}},
    {4,5,{246.0f,-406.0f,-5.0f}}, {4,5,{176.0f,-406.0f,7.6f}},
    {5,1,{-1.6f,-436.7f,22.9f}}, {5,1,{-5.0f,-365.0f,23.0f}},
    {5,2,{-35.0f,-270.0f,25.0f}}, {5,2,{20.0f,-190.0f,25.0f}},
    {5,3,{0.0f,10.0f,19.0f}}, {5,3,{56.0f,-97.0f,19.0f}},
    {5,3,{-49.0f,20.0f,19.0f}}, {5,3,{-96.0f,120.0f,25.0f}},
    {5,4,{-230.0f,175.0f,36.0f}}, {5,4,{-281.0f,230.0f,36.0f}},
    {5,5,{-335.0f,150.0f,48.0f}}, {5,5,{-312.0f,117.0f,48.0f}},
    {5,5,{-328.0f,107.0f,48.0f}}, {5,5,{-351.0f,156.0f,48.0f}},
    {9,1,{-10.0f,110.0f,23.5f}}, {9,1,{-10.0f,155.0f,23.5f}},
    {9,2,{65.0f,112.0f,23.5f}}, {9,2,{88.0f,85.0f,23.5f}},
    {9,3,{140.0f,110.0f,23.5f}}, {9,3,{170.0f,155.0f,23.5f}},
    {9,4,{88.0f,55.0f,23.5f}}, {9,4,{88.0f,20.0f,23.5f}},
    {10,1,{-1.0f,-113.0f,-4.4f}}, {10,1,{8.0f,-90.0f,-3.0f}},
    {10,2,{8.0f,-35.0f,0.0f}}, {10,2,{8.0f,-60.0f,0.0f}},
    {10,2,{8.0f,0.0f,0.0f}}, {10,3,{8.0f,55.0f,0.1f}},
    {10,3,{8.0f,30.0f,0.1f}},
    {11,1,{25.0f,-125.0f,12.2f}}, {11,1,{5.0f,-120.0f,12.2f}},
    {11,1,{45.0f,-120.0f,12.2f}},
    {11,2,{25.0f,-94.0f,12.2f}}, {11,2,{-10.0f,-94.0f,12.2f}},
    {11,2,{60.0f,-94.0f,12.2f}}, {11,2,{25.0f,-72.0f,16.0f}},
    {11,3,{25.0f,-53.0f,25.2f}}, {11,3,{-12.0f,-10.0f,30.3f}}
};
static sv26_enemy26 *sv26_enemies26;
static unsigned sv26_level26 = ~0u, sv26_policy_level26 = ~0u;
static int sv26_policy26, sv26_open26 = 1, sv26_visited26 = 1;
static int sv26_completed26, sv26_turn26, sv26_ready26;
static int sv26_lastwave26;
static int sv26_pending26, sv26_pendingheal26;
static float sv26_between26[2][3];
static uint32_t sv26_refill26, sv26_log26, sv26_empty26[2], sv26_block26;
static unsigned sv26_reject26[7];
enum { SV26_RECENT_N = 256 };
static struct { float p[3]; uint32_t t; } sv26_recent26[SV26_RECENT_N];
static unsigned sv26_recentnext26, sv26_recentcount26, sv26_stuck26;
static unsigned sv26_idle26, sv26_revivevisible26, sv26_spotpass26[6];
static uint32_t sv26_lastadmit26, sv26_pulltime26;
static uint32_t sv49_no_site_since;
static unsigned sv26_pull26;
static int sv45_sites(void)
{
    const char *s = getenv("TT_VS_SVNOSITES");
    return !(s && !strcmp(s, "1"));
}

enum { SV26_SKIP_CAP, SV26_SKIP_LEFT, SV26_SKIP_ACTIVE, SV26_SKIP_DEAD,
    SV26_SKIP_VARIANT, SV26_SKIP_LURTZ, SV26_SKIP_FOE, SV26_SKIP_OWNER,
    SV26_SKIP_SPAWNER, SV26_SKIP_CENSUS, SV26_SKIP_VISIBLE, SV26_SKIP_SPOT,
    SV26_SKIP_ALLOC, SV26_SKIP_IDENTITY, SV26_SKIP_WAIT, SV26_SKIP_EMPTY,
    SV26_SKIP_EXHAUSTED, SV26_SKIP_READY, SV26_SKIP_N };
static unsigned sv26_skips26[SV26_SKIP_N];
static uint32_t sv26_skiplog26, sv26_startlog26, sv26_soundlog26;
static unsigned sv26_startprinted26, sv26_soundprinted26, sv26_soundsupp26;
static unsigned sv41_sound_tick, sv41_sound_peak;
static const char *sv26_groundwhy26 = "union_walk";
static int sv26_skip26(int reason) { sv26_skips26[reason]++; return 0; }
static void sv26_skipdump26(uint32_t now)
{
    if (now - sv26_skiplog26 < 5000u) return;
    sv26_skiplog26 = now;
    if (getenv("TT_VS_SVLOG")) {
        tt_dbg("[SV26] stuck %u idle %u\n", sv26_stuck26, sv26_idle26);
        tt_dbg("[SV26] pull %u\n", sv26_pull26);
        tt_dbg("[SV26] spot pass a %u b %u c %u d %u e %u f %u\n",
            sv26_spotpass26[0], sv26_spotpass26[1], sv26_spotpass26[2],
            sv26_spotpass26[3], sv26_spotpass26[4], sv26_spotpass26[5]);
        tt_dbg("[SV26] revive_visible %u\n", sv26_revivevisible26);
    }
    sv26_stuck26 = sv26_idle26 = sv26_revivevisible26 = 0;
    sv26_pull26 = 0;
    memset(sv26_spotpass26, 0, sizeof sv26_spotpass26);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV26] admit_skip cap %u left %u already_active %u dead_lt12s %u variant %u lurtz %u foe26_false %u pool_pending_owner %u spawner_rejected %u census_full %u visible_source %u no_spot %u allocation %u identity %u refill_wait %u ledger_empty %u refill_exhausted %u not_ready %u\n",
        sv26_skips26[0], sv26_skips26[1], sv26_skips26[2], sv26_skips26[3],
        sv26_skips26[4], sv26_skips26[5], sv26_skips26[6], sv26_skips26[7],
        sv26_skips26[8], sv26_skips26[9], sv26_skips26[10], sv26_skips26[11],
        sv26_skips26[12], sv26_skips26[13], sv26_skips26[14], sv26_skips26[15],
        sv26_skips26[16], sv26_skips26[17]);
    memset(sv26_skips26, 0, sizeof sv26_skips26);
}
static struct { uint32_t e, down, hit; int valid; float p[3]; } sv26_safe26[2];
static int sv26_gate26(void) { return sv26_open26 >= 5; }
static int sv26_checkpoint26(void) { return sv26_visited26; }

static int sv26_option26(const char *key, int def, int lo, int hi)
{
    const char *s = getenv(key); int n = s ? atoi(s) : def;
    return n < lo ? lo : n > hi ? hi : n;
}
static int sv26_on(void)
{
    unsigned li;
    if (!sv_on()) return 0;
    if (sv26_policy_level26 != coop_level_n) {
        sv26_policy_level26 = coop_level_n;
        sv26_policy26 = sv26_option26("TT_VS_OLD26", 0, 0, 1) != 1;
        tt_dbg("[SV26] policy level %u B26 %d\n", coop_level_n, sv26_policy26);
    }
    li = MEM32(0x1BB2A4u);
    return sv26_policy26 && ((li == 3u && getenv("TT_VS_SVBALIN")) || li == 4u || li == 5u || li == 9u || li == 10u || li == 11u);
}
static int sv26_total26(void)
{ unsigned li = MEM32(0x1BB2A4u); return li == 3u ? 3 : li == 4u || li == 5u ? 5 : li == 9u ? 4 : 3; }
static int sv26_zone(const float *p)
{
    unsigned li = MEM32(0x1BB2A4u); int i, zone = 0; float best = 1e30f;
    if (!(p[0] == p[0] && p[1] == p[1] && p[2] == p[2])) return 0;
    if (li == 9u && p[2] < 15.0f) return 0;
    /* Patio: reject underfloor, separate upper terrace from lower courtyard;
     * Y=-80..-60 is the staircase transition. Thresholds are tuning seeds,
     * not a claim that the original placement data proves connectivity. */
    if (li == 11u && p[2] < 5.0f) return 0;
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) {
        const sv26_seed26 *s = &sv26_seeds26[i]; float dx, dy, dz, d;
        if (s->level != li) continue;
        if (li == 11u && p[1] < -80.0f && p[2] < 20.0f && s->zone == 3) continue;
        if (li == 11u && p[1] > -60.0f && p[2] >= 20.0f && s->zone != 3) continue;
        dx = p[0] - s->p[0]; dy = p[1] - s->p[1]; dz = p[2] - s->p[2];
        d = dx * dx + dy * dy + dz * dz;
        if (d < best) { best = d; zone = s->zone; }
    }
    return zone;
}
static int sv26_open_point(const float *p)
{ int z = sv26_zone(p); return z > 0 && z <= sv26_open26; }
/* Enemy ingress is separate from the heroes' unchanged wall predicate. */
/* Enemy eligibility only; the heroes still use sv26_open_point unchanged. */
static int sv26_reachable26(void)
{
    int w, z, open = sv26_open26; float p[3];
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t h = w ? coop_p2 : coop_first_char;
        if (!coop_va_ok(h, 0x500u) || coop_down[w]) continue;
        p[0] = MEMF(h + 0xF0); p[1] = MEMF(h + 0xF4); p[2] = MEMF(h + 0xF8);
        z = sv26_zone(p); if (z > open) open = z;
    }
    return open > sv26_total26() ? sv26_total26() : open;
}
static int sv26_enemy_point26(const float *p)
{ int z = sv26_zone(p); return z > 0 && z <= sv26_total26() && z <= sv26_reachable26() + 1; }
static void sv26_xyz26(uint32_t e, float *p)
{ p[0] = MEMF(e + 0xF0); p[1] = MEMF(e + 0xF4); p[2] = MEMF(e + 0xF8); }
static float sv26_distance(const float *p, int w)
{
    uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, dz;
    if ((w && sv_solo()) || !coop_va_ok(h, 0x500u)) return 1e9f;
    dx = p[0] - MEMF(h + 0xF0); dy = p[1] - MEMF(h + 0xF4); dz = p[2] - MEMF(h + 0xF8);
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
static float sv26_nearest26(const float *p)
{ float a = sv26_distance(p, 0), b = sv26_distance(p, 1); return a < b ? a : b; }
static int sv26_foe26(uint32_t e)
{ return coop_va_ok(e, 0x530u) && MEM32(e) == 0x1741C0u && MEM32(e + 0x114) == 3u
    && e != coop_first_char && e != coop_p2 && e != coop_twin; }
static sv26_enemy26 *sv26_find26(uint32_t e)
{ sv26_enemy26 *s; for (s = sv26_enemies26; s; s = s->next) if (s->e == e) return s; return NULL; }
static int sv26_active(uint32_t e)
{
    sv26_enemy26 *s = sv26_find26(e);
    return s && s->state == SV26_ACTIVE && sv26_foe26(e) && s->name == MEM32(e + 0x18)
        && (int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)
        && !(MEM32(e + 0x110) & 0x200000u);
}
static int sv26_count(void)
{ sv26_enemy26 *s; int n = 0; for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) n++; return n; }
static int sv26_cap(void) {
    { extern int tt_sv_horde(void); if (tt_sv_horde()) return sv26_option26("TT_VS_SV26CAP", tt_sv_horde(), 1, SV_MAXF); }   /* (C34H) the whole wave */
    int r3 = !getenv("TT_VS_OLDREV3S"), f4d = r3 ? 8 + 4 * sv_f4d_wave() : 6 + 3 * sv_f4d_wave(), top = r3 ? (sv_solo() ? 30 : 36) : sv_solo() ? 24 : 30;   /* (F4D) 6+3R, at most 24 (+6 with two heroes); (REV3S) 8+4R, 30/36 */
    if (f4d > top) f4d = top;
    if (!getenv("TT_VS_OLDF8E")) {   /* (F8E) the kind on screen: more weak ones, fewer hard ones */
        f4d += sv_mod == SVM_HORDE || sv_mod == SVM_AMBUSH ? 3 : sv_mod == SVM_BRUTES ? -3 : 0;
        if (f4d > top) f4d = top;
        if (f4d < 4) f4d = 4;
    }
    return sv26_option26("TT_VS_SV26CAP", sv41_on("TT_VS_SVNOCURVE") ? sv41_cap() : sv_f4d() ? f4d : 24, 1, SV_MAXF);
}
/* Require a persistent bad position before recovering an actor. */
static int vs_bad_npc_ground(const float *p, int check_cell)
{
    return (check_cell && vs_union_walk(p[0], p[1]) != 1)
        || vs_ray(p[0], p[1], p[2] + 1.0f, p[0], p[1], p[2] - 3.0f) >= 1.0f;
}
static int sv26_ground26(float *p, float above, float below)
{
    float top, bottom, f;
    sv26_groundwhy26 = "union_walk";
    if (!(p[0] == p[0] && p[1] == p[1] && p[2] == p[2]) || fabsf(p[0]) > 5000.0f
        || fabsf(p[1]) > 5000.0f || fabsf(p[2]) > 5000.0f || vs_union_walk(p[0], p[1]) != 1) return 0;
    sv26_groundwhy26 = "ray";
    top = p[2] + above; bottom = p[2] - below;
    f = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
    if (!(f >= 0.0f && f < 1.0f)) return 0;
    p[2] = top + (bottom - top) * f + 0.05f;
    sv26_groundwhy26 = "zone"; if (sv26_zone(p) <= 0) return 0;
    sv26_groundwhy26 = "spot_ok"; if (!vs_spot_ok(p[0], p[1], p[2])) return 0;
    sv26_groundwhy26 = "kill_z";
    if (vs_arena.kill_ok && !(p[2] > vs_arena.kill_z + 2.0f)) return 0;
    return 1;
}
static int sv_f4e_occl;   /* (F4E) set: a spot the frustum holds but a wall or the ground hides counts as unseen */
static int sv_f4e_hidden(const float *p)
{
    uint32_t cm = MEM32(0x43B164u); int k;
    if (!coop_va_ok(cm, 0x80u)) return 0;
    for (k = 0; k < 2; k++) { float ex = MEMF(cm + 0x50), ey = MEMF(cm + 0x54), ez = MEMF(cm + 0x58), z = p[2] + (k ? 5.5f : 1.5f), dx = p[0] - ex, dy = p[1] - ey, dz = z - ez,
        len = sqrtf(dx * dx + dy * dy + dz * dz), f = vs_ray(ex, ey, ez, p[0], p[1], z);
        if (!(f < 1.0f) || (1.0f - f) * len < 2.0f) return 0; }
    return 1;
}
static int sv26_seen(const float *p)
{
    extern int tt_split_on_now(void), tt_split_marks_views(void), tt_split_mark_v;
    extern void tt_split_mark_begin(int v), tt_split_mark_end(void);
    extern int tt_split_project(float x, float y, float z, float *fx, float *fy, float *d);
    int n, v, k, seen = 0, saved = tt_split_mark_v; float fx, fy, depth;
    n = tt_split_on_now() ? tt_split_marks_views() : 0;
    if (tt_split_on_now() && n <= 0) return 1; /* unknown views: wait */
    if (!n) {
        uint32_t cm = MEM32(0x43B164u);
        if (!coop_va_ok(cm, 0x80u)) return 1;
        if (sv_f4e_occl && sv_onscreen25(p)) return !sv_f4e_hidden(p);   /* (F4E) */
        return sv_onscreen25(p);
    }
    for (v = 0; v < n; v++) {
        tt_split_mark_begin(v);
        for (k = 0; k < 2; k++) if (tt_split_project(p[0], p[1], p[2] + (k ? 6.0f : 0.5f), &fx, &fy, &depth)
            && fx >= -32.0f && fx <= 672.0f && fy >= -32.0f && fy <= 512.0f) seen = 1;
    }
    if (saved >= 0) tt_split_mark_begin(saved); else tt_split_mark_end();
    return seen;
}
static void sv26_weapons26(sv26_enemy26 *s, int wake)
{
    extern uint32_t coop_wobjs[]; extern int coop_nwobjs;
    sv26_weapon26 *w; int i;
    if (!wake) for (i = 0; i < coop_nwobjs; i++) {
        uint32_t e = coop_wobjs[i];
        if (!coop_va_ok(e, 0x120u) || MEM32(e) != 0x174980u || MEM32(e + 0x11C) != s->e) continue;
        for (w = s->weapons; w && w->e != e; w = w->next) ;
        if (!w) { w = (sv26_weapon26 *)malloc(sizeof *w); if (!w) continue;
            w->e = e; w->bits = MEM32(e + 0x110) & SV26_MASK; w->next = s->weapons; s->weapons = w; }
        tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, &e);
        MEM32(e + 0x110) &= ~SV26_MASK;
    }
    if (wake) for (w = s->weapons; w; w = w->next)
        if (coop_va_ok(w->e, 0x120u) && MEM32(w->e) == 0x174980u && MEM32(w->e + 0x11C) == s->e)
            MEM32(w->e + 0x110) = (MEM32(w->e + 0x110) & ~SV26_MASK) | w->bits;
}
static int sv48_hide(sv26_enemy26 *s);
static int sv48_height(float *p,int who);
static uint32_t sv48_ghostlog,sv48_allbad,sv48_height_until;
/* (F4J) spawn spots whose orc got stuck, banned for 45 s */
static struct { float p[3]; uint32_t t; } sv_f4j_ban[16]; static unsigned sv_f4j_next, sv_f4j_bans, sv_f4j_rej;
static int sv_f4j_on(void) { return !getenv("TT_VS_OLDF4J") && !sv44_play(); }
static struct { float p[3]; unsigned lv; } sv_r3_ban[32]; static unsigned sv_r3_n;   /* (REV3S) spots where an orc was trapped: banned for the level */
static void sv_r3_trap(const float *q)
{ unsigned k = sv_r3_n++ % 32u; memcpy(sv_r3_ban[k].p, q, sizeof sv_r3_ban[k].p); sv_r3_ban[k].lv = coop_level_n; }
static int sv_r3_banned(const float *p)
{
    unsigned k, n = sv_r3_n < 32u ? sv_r3_n : 32u;
    if (getenv("TT_VS_OLDREV3S")) return 0;
    for (k = 0; k < n; k++) if (sv_r3_ban[k].lv == coop_level_n) {
        float dx = p[0] - sv_r3_ban[k].p[0], dy = p[1] - sv_r3_ban[k].p[1];
        if (dx * dx + dy * dy < 64.0f && fabsf(p[2] - sv_r3_ban[k].p[2]) < 5.0f) return 1; }
    return 0;
}
static void sv26_park26(sv26_enemy26 *s, const char *why)
{
    uint32_t e = s->e, c, zero = 0;
    if (sv_f4j_on() && s->f4j_set && s->state == SV26_ACTIVE && strcmp(why, "stuck") == 0) {   /* (F4J) */
        unsigned k = sv_f4j_next++ % 16u;
        memcpy(sv_f4j_ban[k].p, s->f4j_at, sizeof sv_f4j_ban[k].p); sv_f4j_ban[k].t = coop_now() | 1u; sv_f4j_bans++;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F4J] ban t %u e %08X site %.1f %.1f %.1f stuck at %.1f %.1f %.1f | bans %u rejected %u\n", coop_now(), e,
            s->f4j_at[0], s->f4j_at[1], s->f4j_at[2], MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8), sv_f4j_bans, sv_f4j_rej);
    }
    s->f4j_set = 0;
    if (!s->saved) { s->bits = MEM32(e + 0x110) & SV26_MASK; s->saved = 1; }
    if (MEM32(e + 0x110) & 0x1000u) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &zero);
    c = MEM32(e + 0x494);
    if (coop_va_ok(c, 0x240u)) { tt_gcall(0x00053B30u, c, 0, NULL); tt_gcall(0x00053C20u, c, 0, NULL); }
    tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, &e); /* clears only bit 0x20 */
    MEM32(e + 0x110) &= ~SV26_MASK; sv26_weapons26(s, 0);
    if (s->state != SV26_PARKED) tt_dbg("[SV26] park e %08X from %d cause %s bits %X at %.2f %.2f %.2f\n",
        e, s->state, why, s->bits, MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8));
    if (s->state != SV26_PARKED && getenv("TT_VS_SVLOG"))
        tt_dbg("[SV45] park t %u e %08X name %08X cause %s age_ms %u contact %d at %.2f %.2f %.2f\n",
            coop_now(), e, s->name, why, s->b45_admit ? coop_now() - s->b45_admit : 0u,
            s->b45_contact != 0, MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8));
    s->state = SV26_PARKED; s->far = 0;
    if ((sv44_play() || getenv("TT_VS_SVS2RECOVERY")) && strcmp(why, "maintain") != 0 &&
        sv26_nearest26((float[3]){MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u)}) <= 15.0f)
        sv48_hide(s);
    if (e == sv_boss_e) { sv13g_keep(e); sv_boss_e = 0; sv_boss_missing = 0; }
}
static sv26_enemy26 *sv26_register26(uint32_t e)
{
    sv26_enemy26 *s = sv26_find26(e);
    if (s && s->name == MEM32(e + 0x18)) return s;
    if (s) {
        sv26_enemy26 *next = s->next;
        while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); }
        memset(s, 0, sizeof *s); s->next = next;
        s->e = e; s->name = MEM32(e + 0x18); s->hp0 = (int32_t)MEM32(e + 0x300);
        if (s->hp0 < 1) s->hp0 = 100; s->hp = (int32_t)MEM32(e + 0x2FC);
        return s;
    }
    s = (sv26_enemy26 *)calloc(1, sizeof *s);
    if (!s) { tt_dbg("[SV26] ledger allocation failed e %08X\n", e); return NULL; }
    s->e = e; s->name = MEM32(e + 0x18); s->hp0 = (int32_t)MEM32(e + 0x300);
    if (s->hp0 < 1) s->hp0 = 100;
    s->hp = (int32_t)MEM32(e + 0x2FC); s->next = sv26_enemies26; sv26_enemies26 = s;
    return s;
}
static void sv26_scan26(void)
{
    extern uint32_t coop_wobjs[]; extern int coop_nwobjs;
    int i, pass, n; uint32_t e; sv26_enemy26 *s;
    /* Character roster AND loaded world objects: never stop at SV_MAXF. */
    for (pass = 0; pass < 2; pass++) {
        n = pass ? coop_nwobjs : coop_nchars;
        for (i = 0; i < n; i++) {
            e = pass ? coop_wobjs[i] : coop_chars[i]; if (!sv26_foe26(e)) continue;
            s = sv26_register26(e); if (!s) continue;
            if (s->state == SV26_ACTIVE) continue;
            if (s->state == SV26_CORPSE) {
                if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)
                    && !(MEM32(e + 0x110) & 0x200000u)) sv26_park26(s, "native_reentry");
                continue;
            }
            if (MEM32(e + 0x110) & 0x200000u) { s->state = SV26_RESERVE; continue; }
            if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u)) {
                s->state = SV26_CORPSE; if (!s->dead) s->dead = coop_now() | 1u; continue; }
            sv26_park26(s, s->state == SV26_PARKED ? "maintain" : "unadmitted");
        }
    }
}
static void sv26_view26(void)
{
    sv26_enemy26 *s; int i, j = 0;
    /* Preserve slots of still-active actors: their chase and elite state are
     * stable across coop_chars reordering. Reuse only inactive slots. */
    for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
        i = sv_find(s->e);
        if (i >= 0) continue;
        for (i = 0; i < sv_nf; i++) if (!sv26_active(sv_f[i].e)) break;
        if (i == sv_nf && sv_nf < SV_MAXF) sv_nf++;
        if (i >= SV_MAXF) { tt_dbg("[SV26] census full e %08X\n", s->e); continue; }
        memset(&sv_f[i], 0, sizeof sv_f[i]); memset(&sv_chase25[i], 0, sizeof sv_chase25[i]);
        sv_f[i].e = s->e; sv_f[i].hp0 = s->hp0; sv_f[i].last_hp = s->hp;
        j++;
    }
    (void)j;
}
static int sv26_credit(uint32_t e)
{
    sv26_enemy26 *s = sv26_find26(e);
    if (!s || s->state != SV26_ACTIVE || s->hp <= 0 || !sv26_foe26(e)) return 0;
    if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)) return 0;
    s->state = SV26_CORPSE; s->dead = coop_now() | 1u; s->hp = 0; s->counted = 1;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] death t %u e %08X name %08X age_ms %u contact %d\n",
        coop_now(), e, s->name, s->b45_admit ? coop_now() - s->b45_admit : 0u, s->b45_contact != 0);
    tt_dbg("[SV26] death admitted e %08X round %d\n", e, sv_wave); return 1;
}
static int sv26_assigned26(void)
{
    sv26_enemy26 *s; int w, n[2] = {0,0}; float p[3];
    if (sv_solo() || coop_down[1]) return 0;
    if (coop_down[0]) return 1;
    for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
        sv26_xyz26(s->e, p); for (w = 0; w < 2; w++) if (sv26_distance(p, w) < 30.0f) n[w]++;
    }
    return n[1] < n[0] ? 1 : n[0] < n[1] ? 0 : sv26_turn26 & 1;
}
static int sv26_candraw26(float *p, int zone, int who, float hi, float lo, int ingress);
/* (B35) TT_VS_SV26CANDLOG: each candidate site and why it failed (first 4000) */
static unsigned sv26_candlog26;
static int sv26_candidate26(float *p, int zone, int who, float hi, float lo, int ingress)
{
    unsigned before[7], j; int r; float in[3];
    if (!getenv("TT_VS_SV26CANDLOG") || sv26_candlog26 >= 4000u) return sv26_candraw26(p, zone, who, hi, lo, ingress);
    memcpy(before, sv26_reject26, sizeof before); memcpy(in, p, sizeof in);
    r = sv26_candraw26(p, zone, who, hi, lo, ingress);
    for (j = 0; j < 7 && sv26_reject26[j] == before[j]; j++) {}
    sv26_candlog26++;
    tt_dbg("[SV26C] at %.1f %.1f %.1f gz %.1f want %d got %d d %.1f lo %.0f hi %.0f -> %s\n", in[0], in[1], in[2], p[2], zone, sv26_zone(p),
        sv26_distance(p, who), lo, hi, r ? "ok" : j == 0 ? "ground" : j == 1 ? "zone" : j == 2 ? "near" : j == 3 ? "far" : j == 4 ? "screen" : j == 6 ? "spread" : "?");
    return r;
}
/* (F4H) what the hero can be reached from: a flood over the open cells of his pathmap */
static struct { uint32_t q, t; int c, r, ok, reached; unsigned char *m; int *queue; uint32_t cap; } sv_f4h[2];
static unsigned sv_f4h_rej, sv_f4h_pass, sv_f4h_floods;
static int sv_f4h_on(void) { return !getenv("TT_VS_OLDF4H") && !sv44_play(); }
static int sv_f4h_open(uint32_t q, int W, int c, int r) { unsigned v = (MEM8(MEM32(q + 0x6Cu) + (uint32_t)(W * r + c)) >> 2) & 3u; return v == 0u || v == 2u; }
static int sv_f4h_reach(const float *p, int who)   /* 1 reachable, 0 not, -1 unknown */
{
    uint32_t h = sv_hero(who), now = coop_now(), q, idx; float ox, oy, sz; int W, H, c, r, hc, hr, k;
    if (who < 0 || who > 1 || !coop_va_ok(h, 0x500u)) return -1;
    idx = MEM32(h + 0x2ECu); if (idx >= 256u) return -1;
    q = MEM32(0x41F428u + 0x1088u + 4u * idx); if (!vs_pm_ok(q)) return -1;
    ox = MEMF(q + 0x48); oy = MEMF(q + 0x4C); sz = (float)(int32_t)MEM32(q + 0x68); W = (int)MEM32(q + 0x70); H = (int)MEM32(q + 0x74);
    if ((uint32_t)W * (uint32_t)H > 4000000u) return -1;
    hc = (int)floorf((MEMF(h + 0xF0) - ox) / sz); hr = (int)floorf((MEMF(h + 0xF4) - oy) / sz);
    if (hc < 0 || hr < 0 || hc >= W || hr >= H) return -1;
    if (sv_f4h[who].q != q || now - sv_f4h[who].t >= 2000u || ((sv_f4h[who].c != hc || sv_f4h[who].r != hr) && now - sv_f4h[who].t >= 500u)) {
        uint32_t n = (uint32_t)W * (uint32_t)H; int sc = -1, sr = -1, head = 0, tail = 0, dc, dr;
        sv_f4h[who].q = q; sv_f4h[who].t = now; sv_f4h[who].c = hc; sv_f4h[who].r = hr; sv_f4h[who].ok = 0; sv_f4h[who].reached = 0;
        if (sv_f4h[who].cap < n) { free(sv_f4h[who].m); free(sv_f4h[who].queue);
            sv_f4h[who].m = (unsigned char *)malloc(n); sv_f4h[who].queue = (int *)malloc(n * sizeof(int));
            sv_f4h[who].cap = sv_f4h[who].m && sv_f4h[who].queue ? n : 0u; }
        if (!sv_f4h[who].cap) return -1;
        for (k = 0; k <= 2 && sc < 0; k++) for (dr = -k; dr <= k && sc < 0; dr++) for (dc = -k; dc <= k; dc++) {
            int cc = hc + dc, rr = hr + dr;
            if (cc >= 0 && rr >= 0 && cc < W && rr < H && sv_f4h_open(q, W, cc, rr)) { sc = cc; sr = rr; break; } }
        if (sc < 0) return -1;
        memset(sv_f4h[who].m, 0, n);
        sv_f4h[who].m[sr * W + sc] = 1; sv_f4h[who].queue[tail++] = sr * W + sc;
        while (head < tail) { int at = sv_f4h[who].queue[head++], ac = at % W, ar = at / W, j;
            static const int nc[4] = { 1, -1, 0, 0 }, nr[4] = { 0, 0, 1, -1 };
            for (j = 0; j < 4; j++) { int cc = ac + nc[j], rr = ar + nr[j], ix;
                if (cc < 0 || rr < 0 || cc >= W || rr >= H) continue;
                ix = rr * W + cc; if (sv_f4h[who].m[ix] || !sv_f4h_open(q, W, cc, rr)) continue;
                sv_f4h[who].m[ix] = 1; sv_f4h[who].queue[tail++] = ix; } }
        sv_f4h[who].ok = 1; sv_f4h[who].reached = tail; sv_f4h_floods++;
        if (getenv("TT_VS_SVLOG")) { static uint32_t lt; if (now - lt >= 5000u) { lt = now;
            tt_dbg("[F4H] flood t %u who %d pm %u grid %dx%d cell %.0f reached %d of %u from %d %d | rejected %u passed %u floods %u\n", now, who + 1, idx, W, H, sz, tail, n, sc, sr, sv_f4h_rej, sv_f4h_pass, sv_f4h_floods); } }
    }
    if (!sv_f4h[who].ok) return -1;
    if (p[2] < MEMF(q + 0x50) - 4.0f || p[2] > MEMF(q + 0x60) + 4.0f) return -1;
    c = (int)floorf((p[0] - ox) / sz); r = (int)floorf((p[1] - oy) / sz);
    if (c < 0 || r < 0 || c >= W || r >= H) return -1;
    return sv_f4h[who].m[r * W + c] ? 1 : 0;
}
static int sv26_candraw26(float *p, int zone, int who, float hi, float lo, int ingress)
{
    if (sv_f4h_on() && !(sv49_no_site_since && coop_now() - sv49_no_site_since >= 8000u)) {   /* (F4H) cut off from the hero */
        int rc = sv_f4h_reach(p, who);
        if (rc == 0) { ++sv_f4h_rej; return 0; }
        if (rc == 1) ++sv_f4h_pass;
    }
    if (sv_f4j_on() && sv_f4j_bans && !(sv49_no_site_since && coop_now() - sv49_no_site_since >= 8000u)) {   /* (F4J) a spot whose orc got stuck */
        uint32_t now = coop_now(); unsigned k;
        for (k = 0; k < 16u; k++) if (sv_f4j_ban[k].t && now - sv_f4j_ban[k].t < 45000u) {
            float dx = p[0] - sv_f4j_ban[k].p[0], dy = p[1] - sv_f4j_ban[k].p[1];
            if (dx * dx + dy * dy < 36.0f && fabsf(p[2] - sv_f4j_ban[k].p[2]) < 4.0f) { ++sv_f4j_rej; return 0; } }
    }
    if (sv_r3_n && !(sv49_no_site_since && coop_now() - sv49_no_site_since >= 8000u) && sv_r3_banned(p)) { ++sv_f4j_rej; return 0; }   /* (REV3S) */
    if (sv45_sites()) {
        float min_distance = !sv44_play() && !getenv("TT_VS_SVNOB49") ? lo : 30.0f;
        float final[3]; int w;
        memcpy(final, p, sizeof final);
        if (!sv26_ground26(final, 6.0f, 18.0f)) { ++sv26_reject26[0]; return 0; }
        memcpy(p, final, sizeof final); final[2] += 0.5f;
        for (w = 0; w < (sv_solo() ? 1 : 2); ++w)
            if (!(sv26_distance(final, w) >= min_distance)) { ++sv26_reject26[2]; return 0; }
        if (sv26_seen(final)) { ++sv26_reject26[4]; return 0; }
    }
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    int w, z; unsigned i; uint32_t now = coop_now(); sv26_enemy26 *s;
    float q[3], dx, dy, dz;
    if (!sv26_ground26(p, 6.0f, 18.0f)) { sv26_reject26[0]++; return 0; }
    z = sv26_zone(p);
    if (z != zone || (ingress ? !sv26_enemy_point26(p) : !(z > 0 && z <= sv26_reachable26()))) {
        sv26_reject26[1]++; return 0;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) if (sv26_distance(p, w) < lo) { sv26_reject26[2]++; return 0; }
    if (sv26_distance(p, who) > hi) { sv26_reject26[3]++; return 0; }
    if (sv26_seen(p)) { sv26_reject26[4]++; return 0; }
    for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
        sv26_xyz26(s->e, q); dx = p[0] - q[0]; dy = p[1] - q[1]; dz = p[2] - q[2];
        if (dx * dx + dy * dy + dz * dz < 16.0f) { sv26_reject26[6]++; return 0; }
    }
    for (i = 0; i < sv26_recentcount26; i++) {
        if (now - sv26_recent26[i].t >= (sv45_sites() ? 3000u : 10000u)) continue;
        dx = p[0] - sv26_recent26[i].p[0]; dy = p[1] - sv26_recent26[i].p[1]; dz = p[2] - sv26_recent26[i].p[2];
        if (dx * dx + dy * dy + dz * dz < 16.0f) { sv26_reject26[6]++; return 0; }
    }
    return 1;

    }
    int w, z; unsigned i; uint32_t now = coop_now(); sv26_enemy26 *s;
    float q[3], dx, dy, dz;
    int drought = ingress == 2;
    if (drought && !(sv26_distance(p, who) <= hi)) { sv26_reject26[3]++; return 0; }
    if (!sv26_ground26(p, drought ? 36.0f : 6.0f, drought ? 64.0f : 18.0f)) { sv26_reject26[0]++; return 0; }
    z = sv26_zone(p);
    /* The terraces in Helm's Deep overlap in XY. Nearby combat needs
     * the same elevation before taking a wider ingress around the map. */
    if (!drought && hi <= 70.0f && MEM32(0x1BB2A4u) >= 9u && MEM32(0x1BB2A4u) <= 11u) {
        uint32_t actor = who ? coop_p2 : coop_first_char;
        if (!coop_va_ok(actor, 0x500u) || fabsf(p[2] - MEMF(actor + 0xF8u)) > 5.0f) {
            sv26_reject26[1]++; return 0;
        }
    }
    if (drought ? !(z > 0 && z <= sv26_reachable26())
                : z != zone || (ingress ? !sv26_enemy_point26(p) : !(z > 0 && z <= sv26_reachable26()))) {
        sv26_reject26[1]++; return 0;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) if (!(sv26_distance(p, w) >= lo)) { sv26_reject26[2]++; return 0; }
    if (!(sv26_distance(p, who) <= hi)) { sv26_reject26[3]++; return 0; }
    if (sv26_seen(p)) { sv26_reject26[4]++; return 0; }
    if (drought || sv41_on("TT_VS_SVNOGAPS")) {
        memcpy(q, p, sizeof q); q[2] += 0.5f;
        for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
            uint32_t actor = w ? coop_p2 : coop_first_char;
            if ((drought && !coop_va_ok(actor, 0x500u)) || !(sv26_distance(q, w) >= 30.0f)) {
                sv26_reject26[2]++; return 0;
            }
        }
        if (drought && !sv26_enemy_point26(q)) { sv26_reject26[1]++; return 0; }
        if (sv26_seen(q)) { sv26_reject26[4]++; return 0; }
    }
    for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
        sv26_xyz26(s->e, q); dx = p[0] - q[0]; dy = p[1] - q[1]; dz = p[2] - q[2];
        if (dx * dx + dy * dy + dz * dz < 16.0f) { sv26_reject26[6]++; return 0; }
    }
    for (i = 0; i < sv26_recentcount26; i++) {
        if (now - sv26_recent26[i].t >= (sv45_sites() ? 3000u : 10000u)) continue;
        dx = p[0] - sv26_recent26[i].p[0]; dy = p[1] - sv26_recent26[i].p[1]; dz = p[2] - sv26_recent26[i].p[2];
        if (dx * dx + dy * dy + dz * dz < 16.0f) { sv26_reject26[6]++; return 0; }
    }
    return 1;
}
/* B41-F1: only no_spot can start this clock. Admission/reset clears it. */
static uint32_t sv41_drought_since, sv41_drought_scan, sv41_drought_last;
static int sv41_drought_stage;
static int sv41_drought_candidate(float *p, int who)
{
    return sv26_candidate26(p, 0, who, 120.0f, 30.0f, 2);
}
static int sv41_drought(float *p, int who, uint32_t now)
{
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int stage, ring, angle, i, count; uint32_t wait, h = who ? coop_p2 : coop_first_char;
    unsigned li = MEM32(0x1BB2A4u); float hp[3];
    if (!sv41_on("TT_VS_SVNODROUGHT") || sv26_count() >= 2) {
        sv41_drought_since = 0; sv41_drought_stage = 0; return 0;
    }
    if (!sv41_drought_since || now - sv41_drought_last >
        (uint32_t)sv26_option26("TT_VS_SV26REFILL", sv41_refill(), 50, 60000) + 2000u) {
        sv41_drought_since = now | 1u;
        sv41_drought_stage = 0;
    }
    sv41_drought_last = now;
    wait = now - sv41_drought_since;
    if (wait > 0x7FFFFFFFu || wait < 6000u || !coop_va_ok(h, 0x500u)) return 0;
    stage = wait < 12000u ? 1 : wait < 18000u ? 2 : 3;
    if (stage != sv41_drought_stage) {
        sv41_drought_stage = stage;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] drought arena %u wave %d wait_ms %u stage %d\n", li, sv_wave, wait, stage);
    }
    sv26_xyz26(h, hp);
    ++sv41_drought_scan;
    count = stage == 1 ? 48 : 72;
    for (ring = 0; ring < (stage == 1 ? 3 : 6); ++ring) for (angle = 0; angle < count; ++angle) {
        float radius = 40.0f + 10.0f * (float)ring;
        float a = ((float)angle + (float)(sv41_drought_scan % 8u) / 8.0f) * 6.283185307f / (float)count;
        p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
        if (sv41_drought_candidate(p, who)) return 1;
    }
    if (stage < 3) return 0;
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); ++i) {
        if (sv26_seeds26[i].level != li) continue;
        memcpy(p, sv26_seeds26[i].p, sizeof(float) * 3u);
        if (sv41_drought_candidate(p, who)) return 1;
    }
    /* Native placement table is private and declared later in manual.c.
     * Query its existing bridge from shifted origins, so different angular
     * sites win instead of the same thirteen radial nearest selections.
     * Eighteen queries/refill cover 144 origins over eight failed refills. */
    for (i = 0; i < 18; ++i) {
        unsigned phase = (sv41_drought_scan * 18u + (unsigned)i) % 144u;
        float a = (float)(phase % 48u) * 0.130899694f;
        float radius = 40.0f * (float)(1u + phase / 48u);
        float x = hp[0] + radius * cosf(a), y = hp[1] + radius * sinf(a);
        if (tt_vs_spot_from(x, y, 0.0f, 0.0f, 240.0f, p) && sv41_drought_candidate(p, who)) return 1;
    }
    return 0; /* fail closed; no location is safer than a visible admission */
}
/* B45: observed admissions with later relative contact <15; see evidence. */
static const struct { unsigned level; float p[3]; } sv45_table[] = {
    {3u, {-12.640f, -0.240f, 1.930f}}, /* successes 1; cell -3,-1,0 */
    {4u, {101.580f, -38.620f, 0.630f}}, /* successes 28; cell 16,-7,0 */
    {4u, {98.000f, -30.000f, 1.700f}}, /* successes 28; cell 16,-5,0 */
    {4u, {73.300f, -89.700f, 1.300f}}, /* successes 24; cell 12,-15,0 */
    {4u, {73.300f, -40.300f, 3.500f}}, /* successes 22; cell 12,-7,0 */
    {4u, {100.390f, -30.990f, 1.520f}}, /* successes 6; cell 16,-6,0 */
    {4u, {91.520f, -34.420f, 1.210f}}, /* successes 5; cell 15,-6,0 */
    {4u, {97.000f, -67.000f, 0.220f}}, /* successes 5; cell 16,-12,0 */
    {4u, {98.920f, -61.880f, 0.170f}}, /* successes 5; cell 16,-11,0 */
    {4u, {91.630f, -28.590f, 2.030f}}, /* successes 4; cell 15,-5,0 */
    {4u, {94.940f, -102.460f, 11.370f}}, /* successes 3; cell 15,-18,1 */
    {4u, {104.180f, -38.920f, 2.510f}}, /* successes 3; cell 17,-7,0 */
    {4u, {102.630f, -35.270f, 1.770f}}, /* successes 3; cell 17,-6,0 */
    {4u, {52.150f, -80.580f, 1.570f}}, /* successes 2; cell 8,-14,0 */
    {4u, {59.470f, -82.830f, 0.100f}}, /* successes 2; cell 9,-14,0 */
    {4u, {52.680f, -77.900f, 2.090f}}, /* successes 1; cell 8,-13,0 */
    {4u, {55.610f, -78.770f, -0.060f}}, /* successes 1; cell 9,-14,-1 */
    {4u, {65.820f, -82.920f, 1.840f}}, /* successes 1; cell 10,-14,0 */
    {4u, {71.700f, -88.400f, 1.300f}}, /* successes 1; cell 11,-15,0 */
    {4u, {68.440f, -80.570f, 2.620f}}, /* successes 1; cell 11,-14,0 */
    {4u, {76.160f, -50.730f, 3.010f}}, /* successes 1; cell 12,-9,0 */
    {4u, {82.080f, -38.290f, 0.780f}}, /* successes 1; cell 13,-7,0 */
    {4u, {83.320f, -31.640f, 1.850f}}, /* successes 1; cell 13,-6,0 */
    {4u, {82.620f, -27.740f, 2.500f}}, /* successes 1; cell 13,-5,0 */
    {4u, {85.370f, -44.900f, 0.050f}}, /* successes 1; cell 14,-8,0 */
    {5u, {-5.000f, -365.000f, 28.170f}}, /* successes 68; cell -1,-61,4 */
    {5u, {-1.600f, -436.700f, 22.940f}}, /* successes 60; cell -1,-73,3 */
    {5u, {-29.370f, -452.030f, 28.480f}}, /* successes 5; cell -5,-76,4 */
    {5u, {-26.600f, -465.030f, 23.020f}}, /* successes 4; cell -5,-78,3 */
    {5u, {-13.000f, -465.900f, 21.890f}}, /* successes 3; cell -3,-78,3 */
    {5u, {-32.150f, -467.570f, 26.470f}}, /* successes 2; cell -6,-78,4 */
    {5u, {-30.950f, -457.770f, 27.910f}}, /* successes 2; cell -6,-77,4 */
    {5u, {-26.560f, -470.060f, 22.980f}}, /* successes 2; cell -5,-79,3 */
    {5u, {-27.850f, -461.250f, 23.760f}}, /* successes 2; cell -5,-77,3 */
    {5u, {-26.030f, -455.200f, 23.450f}}, /* successes 2; cell -5,-76,3 */
    {5u, {-25.230f, -445.780f, 25.820f}}, /* successes 2; cell -5,-75,4 */
    {5u, {-23.610f, -473.280f, 22.820f}}, /* successes 2; cell -4,-79,3 */
    {5u, {-18.470f, -467.400f, 22.200f}}, /* successes 2; cell -4,-78,3 */
    {5u, {-23.200f, -445.060f, 23.560f}}, /* successes 2; cell -4,-75,3 */
    {5u, {-15.250f, -445.200f, 22.160f}}, /* successes 2; cell -3,-75,3 */
    {5u, {-0.740f, -392.170f, 28.980f}}, /* successes 2; cell -1,-66,4 */
    {5u, {11.820f, -419.700f, 26.640f}}, /* successes 2; cell 1,-70,4 */
    {5u, {12.380f, -421.980f, 26.400f}}, /* successes 2; cell 2,-71,4 */
    {5u, {15.160f, -416.310f, 28.060f}}, /* successes 2; cell 2,-70,4 */
    {5u, {19.200f, -390.600f, 31.250f}}, /* successes 2; cell 3,-66,5 */
    {5u, {-21.600f, -457.330f, 22.470f}}, /* successes 1; cell -4,-77,3 */
    {5u, {-19.500f, -451.390f, 22.380f}}, /* successes 1; cell -4,-76,3 */
    {5u, {-23.680f, -442.750f, 25.590f}}, /* successes 1; cell -4,-74,4 */
    {5u, {-13.010f, -460.140f, 21.830f}}, /* successes 1; cell -3,-77,3 */
};
static int sv45_pick(float *p, int who, float minimum)
{
    static unsigned diag48; int trace48=getenv("TT_VS_SV48DIAG") && diag48++<4u;
    unsigned i, li = MEM32(0x1BB2A4u); int best = -1, valid = 0, total = 0;
    float q[3], chosen[3], distance = 1e9f;
    for (i = 0; i < sizeof sv45_table / sizeof sv45_table[0]; ++i) {
        float d;
        if (sv45_table[i].level != li) continue;
        ++total; memcpy(q, sv45_table[i].p, sizeof q);
        if(trace48)tt_dbg("[SV48] candidate_before index %u at %.2f %.2f %.2f\n",i,q[0],q[1],q[2]);
        if (!sv26_candidate26(q, sv26_zone(q), who, 100000.0f, minimum, 0)) continue;
        ++valid; d = sv26_distance(q, who);
        if (d < distance) { distance = d; best = (int)i; memcpy(chosen, q, sizeof chosen); }
    }
    /* Native/checkpoint anchors already known to the level code, not claimed as successful contacts. */
    for (i = 0; i < sizeof sv26_seeds26 / sizeof sv26_seeds26[0]; ++i) {
        float d;
        if (sv26_seeds26[i].level != li) continue;
        ++total; memcpy(q, sv26_seeds26[i].p, sizeof q);
        if (!sv26_candidate26(q, sv26_zone(q), who, 100000.0f, minimum, 0)) continue;
        ++valid; d = sv26_distance(q, who);
        if (d < distance) { distance = d; best = 1000 + (int)i; memcpy(chosen, q, sizeof chosen); }
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] sites t %u arena %u valid %d selected %d discarded %d min %.0f\n",
        coop_now(), li, valid, best, total - valid, minimum);
    if (best < 0) return 0;
    memcpy(p, chosen, sizeof chosen); return 1;
}
static int sv26_spot26(float *p, int who)
{
    extern int tt_sv_horde(void);
    if (tt_sv_horde()) {   /* (C34H) the horde: anywhere about the map 40-130 u off, out of sight, a way to him */
        extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
        static unsigned c34h_turn; uint32_t hh = who ? coop_p2 : coop_first_char; float hq[3]; int k;
        if (coop_va_ok(hh, 0x500u) && !coop_down[who]) {
            sv26_xyz26(hh, hq);
            for (k = 0; k < 24; k++) {
                unsigned r = (++c34h_turn * 2654435761u) >> 7; float want = 45.0f + (float)(r % 80u);
                if (k & 1) { float a = (float)((r >> 8) % 628u) * 0.01f; p[0] = hq[0] + want * cosf(a); p[1] = hq[1] + want * sinf(a); p[2] = hq[2]; }
                else if (!tt_vs_spot_from(hq[0], hq[1], 40.0f, want, 130.0f, p)) continue;
                if (sv26_candidate26(p, sv26_zone(p), who, 130.0f, 40.0f, 0)) return 1;
            }
        }
    }
    extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
    int pass, turn, zone, i, k, turns, ingress, open, hero, cursor, near;
    float hi, lo, hp[3], q[3]; sv26_enemy26 *s;
    unsigned li = MEM32(0x1BB2A4u); uint32_t now = coop_now(), h = who ? coop_p2 : coop_first_char;
    if (!coop_va_ok(h, 0x500u) || coop_down[who]) return 0;
    sv26_xyz26(h, hp); hero = sv26_zone(hp); open = sv26_reachable26();
    if (open < 1) return 0;
    if (sv48_height_until && (int32_t)(sv48_height_until - now) > 0) {
        if (sv48_height(p, who)) return 1;
        if (sv44_play() || getenv("TT_VS_SVNOB49")) return 0;
    }
    if (li == 4u && !tt_sv_horde()) {   /* (C34H) not with the horde: this ring was 23 u, in his face */
        /* Prefer nearby hidden positions that can actually route to this hero. */
        int attempt;
        for (attempt = 0; attempt < 32; ++attempt) {
            float angle = (float)((attempt + sv26_turn26) % 16) * 0.392699082f;
            float radius = attempt < 16 ? 23.0f : 28.0f;
            p[0] = hp[0] + radius * cosf(angle);
            p[1] = hp[1] + radius * sinf(angle);
            p[2] = hp[2];
            if (sv26_candidate26(p, sv26_zone(p), who, 31.0f, 21.0f, 0)
                && fabsf(p[2] - hp[2]) <= 3.0f && sv_f4h_reach(p, who) == 1) {
                ++sv26_turn26;
                return 1;
            }
        }
    }
    if (sv45_sites() && sv45_pick(p, who, 30.0f)) return 1;
    if (sv41_on("TT_VS_SVNOGAPS") && li != 3u) {
        int ring, angle;
        for (ring = 0; ring < 3; ++ring) for (angle = 0; angle < 24; ++angle) {
            float a = (float)((angle + sv26_turn26) % 24) * 0.261799388f;
            float radius = 32.0f + 4.0f * (float)ring;
            p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
            zone = sv26_zone(p);
            if (sv26_candidate26(p, zone, who, 43.0f, 30.0f, 0)) {
                ++sv26_turn26; ++sv26_spotpass26[0]; return 1;
            }
        }
    }
    cursor = sv26_turn26 % open; sv26_turn26 = (cursor + 1) % open;
    /* a/b: 30-40 open; c: 40-70; d: 70-90; e: ingress 30-40, 40-70.
     * f: 20-30 open only after 8s without admission and no active within 15u. */
    for (pass = 0; pass < 7; pass++) {
        lo = (pass == 2 || pass == 5) ? 40.0f : pass == 3 ? 70.0f : pass == 6 ? (sv41_on("TT_VS_SVNOGAPS") ? 30.0f : 20.0f) : 30.0f;
        hi = (pass == 2 || pass == 5) ? 70.0f : pass == 3 ? 90.0f : pass == 6 ? (sv41_on("TT_VS_SVNOGAPS") ? 40.0f : 30.0f) : 40.0f;
        ingress = pass == 4 || pass == 5;
        if (ingress && open >= sv26_total26()) continue;
        if (pass == 6 && sv45_sites()) continue;
        if (pass == 6) {
            if (now - sv26_lastadmit26 < 8000u) continue;
            near = 0;
            for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
                sv26_xyz26(s->e, q);
                for (i = 0; i < (sv_solo() ? 1 : 2); i++)
                    if (sv26_distance(q, i) <= 15.0f) near = 1;
            }
            if (near) continue;
        }
        turns = (pass == 0 || ingress) ? 1 : open;
        for (turn = 0; turn < turns; turn++) {
            if (pass == 0) { zone = hero; if (zone < 1 || zone > open) continue; }
            else if (ingress) zone = open + 1;
            else {
                zone = 1 + (cursor + turn) % open;
                if (pass == 1 && zone == hero) continue;
            }
            for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) {
                if (sv26_seeds26[i].level != li || sv26_seeds26[i].zone != zone) continue;
                memcpy(p, sv26_seeds26[i].p, sizeof(float) * 3);
                if (sv26_candidate26(p, zone, who, hi, lo, ingress)) {
                    sv26_spotpass26[pass < 4 ? pass : pass < 6 ? 4 : 5]++; return 1;
                }
            }
            /* Original level placement sites; keep every candidate check. */
            for (k = 0; k < 13; k++) {
                if (!tt_vs_spot_from(MEMF(h + 0xF0), MEMF(h + 0xF4), lo,
                    lo + (hi - lo) * (float)k / 12.0f, hi, p)) { sv26_reject26[5]++; continue; }
                if (sv26_candidate26(p, zone, who, hi, lo, ingress)) {
                    sv26_spotpass26[pass < 4 ? pass : pass < 6 ? 4 : 5]++; return 1;
                }
            }
        }
    }
    if (!sv44_play() && !getenv("TT_VS_SVNOB49")) {
        static float minimums[] = { 20.0f, 15.0f };   /* (F4I) 15 u at least (was 12) */
        minimums[1] = getenv("TT_VS_OLDF4I") ? 12.0f : 15.0f;
        if (!getenv("TT_VS_OLDREV3S")) { minimums[0] = 28.0f; minimums[1] = 24.0f; }   /* (REV3S) not in his face */
        for (i = 0; i < 2; ++i) {
            int angle, ring;
            if (sv45_sites() && sv45_pick(p, who, minimums[i])) return 1;
            for (ring = 0; ring < 3; ++ring) for (angle = 0; angle < 24; ++angle) {
                float a = (float)((angle + sv26_turn26) % 24) * 0.261799388f;
                float radius = minimums[i] + 2.0f + (float)ring * 3.0f;
                p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
                if (sv26_candidate26(p, sv26_zone(p), who, 45.0f, minimums[i], 0)) return 1;
            }
        }
    }
    if (!sv45_sites() && sv41_drought(p, who, now)) { ++sv26_spotpass26[5]; return 1; }
    if (!sv44_play() && !getenv("TT_VS_OLDF4E") && sv49_no_site_since && now - sv49_no_site_since >= 3000u) {   /* (F4E) behind a wall */
        static unsigned f4e_turn; int ok = 0, ring, angle;
        sv_f4e_occl = 1;
        int r3 = !getenv("TT_VS_OLDREV3S");   /* (REV3S) from 28 u */
        if (sv45_sites() && sv45_pick(p, who, r3 ? 28.0f : 25.0f)) ok = 1;
        for (ring = 0; !ok && ring < 7; ++ring) for (angle = 0; angle < 24; ++angle) {
            float a = (float)((angle + (int)f4e_turn) % 24) * 0.261799388f, radius = (r3 ? 28.0f : 22.0f) + 6.0f * (float)ring;
            p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
            if (sv26_candidate26(p, sv26_zone(p), who, 70.0f, r3 ? 24.0f : 20.0f, 0)) { ok = 1; break; }
        }
        sv_f4e_occl = 0; f4e_turn += 5u;
        if (ok) { tt_dbg("[F4E] hidden site t %u who %d at %.1f %.1f %.1f d %.1f after %u ms\n", now, who + 1, p[0], p[1], p[2], sv26_distance(p, who), now - sv49_no_site_since); return 1; }
    }
    tt_dbg("[SV26] reject who %d ground %u zone %u near %u far %u screen %u no_site %u spread %u\n",
        who + 1, sv26_reject26[0], sv26_reject26[1], sv26_reject26[2], sv26_reject26[3], sv26_reject26[4], sv26_reject26[5], sv26_reject26[6]);
    return 0;
}
static int sv26_admit(sv26_enemy26 *s, uint32_t now)
{
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    float p[3]; uint32_t e, c, one = 1, zero = 0, h, sp, got;
    int who, i, was, revive, recover, visible_revival = 0, left = sv_need - sv_kills;
    int active = sv26_count(), counted = active;
    int b49 = !getenv("TT_VS_SVNOB49");
    static uint32_t site_time;
    static unsigned site_level;
    static int site_player = -1;
    static float site[3];
    int r3 = !getenv("TT_VS_OLDREV3S"), extra = r3 ? 4 : 2;   /* (REV3S) up to 4 more than the kills left */
    uint32_t cooldown = r3 ? (active < 10 ? 2500u : 8000u) : b49 && active < 6 ? 4000u : 12000u;
    if (sv_boss_required && !sv_boss_e && left < 1) left = 1;
    if (active >= sv26_cap()) return sv26_skip26(SV26_SKIP_CAP);
    if (b49 && active >= left + extra) {
        sv26_enemy26 *other;
        for (other = sv26_enemies26; other; other = other->next)
            if (other->unreachable && sv26_active(other->e)) --counted;
    }
    if (counted >= left + extra) return sv26_skip26(SV26_SKIP_LEFT);
    if (!sv26_foe26(s->e)) return sv26_skip26(SV26_SKIP_FOE);
    if (s->name != MEM32(s->e + 0x18)) return sv26_skip26(SV26_SKIP_IDENTITY);
    if (s->state == SV26_ACTIVE) return sv26_skip26(SV26_SKIP_ACTIVE);
    if (s->dead && (int32_t)(now - s->dead) < (int32_t)cooldown) return sv26_skip26(SV26_SKIP_DEAD);
    if (!sv_variant_ok25(s->e)) return sv26_skip26(SV26_SKIP_VARIANT);
    if (coop_is_lurtz(s->e)) return sv26_skip26(SV26_SKIP_LURTZ);
    who = sv26_assigned26();
    if (site_time == now && site_level == coop_level_n && site_player == who && b49)
        memcpy(p, site, sizeof p);
    else if (sv26_spot26(p, who)) {
        site_time = now;
        site_level = coop_level_n;
        site_player = who;
        memcpy(site, p, sizeof site);
    } else {
        if (!sv49_no_site_since) sv49_no_site_since = now;
        if (getenv("TT_VS_SVLOG"))
            tt_dbg("[SV49] no_site t %u duration_ms %u\n", now, now - sv49_no_site_since);
        sv26_skip26(SV26_SKIP_SPOT);
        return -1;
    }
    if (sv49_no_site_since && getenv("TT_VS_SVLOG"))
        tt_dbg("[SV49] site_recovered t %u duration_ms %u\n", now, now - sv49_no_site_since);
    sv49_no_site_since = 0;
    e = s->e;
    if(getenv("TT_VS_SVS2RECOVERY") && (MEM32(e+0x110u)&0x200000u) && s->dead && (int32_t)(now-s->dead)>=(int32_t)cooldown && (s->counted || s->scaled) && !sv_owner(e)) {
        MEM32(e+0x110u)&=~0x200000u;
        tt_dbg("[SV48] reserve_reconcile t %u e %08X owner 0 age %u\n",now,e,now-s->dead);
    }
    { extern int tt_sv_horde_clone(uint32_t e);   /* (C34H) a horde copy belongs to no spawner: ours to put out */
      if ((MEM32(e + 0x110) & 0x200000u) && !sv_owner(e) && tt_sv_horde_clone(e)) MEM32(e + 0x110) &= ~0x200000u; }
    if (MEM32(e + 0x110) & 0x200000u) {
        sp = sv_owner(e); if (!sp) { sv26_reject26[5]++; return sv26_skip26(SV26_SKIP_OWNER); }
        got = tt_gcall(MEM32(MEM32(sp) + 0xC4u), sp, 1, &zero);
        if (!sv26_foe26(got)) return sv26_skip26(SV26_SKIP_SPAWNER);
        s = sv26_register26(got); if (!s) return sv26_skip26(SV26_SKIP_ALLOC); e = got;
        /* A spawner may return another identity. Recheck its state/budget;
         * never transplant a corpse's identity into a census slot. */
        if (s->state == SV26_ACTIVE) return sv26_skip26(SV26_SKIP_ACTIVE);
        if (!sv_variant_ok25(e) || coop_is_lurtz(e) || (s->dead && (int32_t)(now - s->dead) < (int32_t)cooldown)) {
            sv26_park26(s, "spawner_rejected"); return sv26_skip26(SV26_SKIP_SPAWNER); }
    }
    /* Only a mature life owned by this ledger may clear corpse retirement.
     * Never revive an actor still present in a native spawner ready list. */
    if (!getenv("TT_VS_OLDF4B")) {
        int strand = s->state == SV26_PARKED && !s->dead && MEM8(e + 0x3B8)
            && !(MEM32(e + 0x110) & 0x200000u) && !sv_owner(e) && (int32_t)MEM32(e + 0x2FC) > 0;
        if (!strand) s->strand_t = 0;
        else if (!s->strand_t) s->strand_t = now ? now : 1;
        else if (now - s->strand_t >= 3000u) {
            static unsigned logged;
            MEM8(e + 0x3B8) = 0;
            s->strand_t = 0;
            if (logged < 60) {
                ++logged;
                tt_dbg("[F4B] strand_recover t %u e %08X flags %08X hp %d\n",
                       now, e, MEM32(e + 0x110), (int32_t)MEM32(e + 0x2FC));
            }
        }
    }
    recover = s->dead && (int32_t)(now - s->dead) >= (int32_t)cooldown
        && (s->counted || (s->state == SV26_CORPSE && s->scaled));
    if ((MEM32(e + 0x110) & 0x200000u) || sv_owner(e)
        || (MEM8(e + 0x3B8) && !recover)) {
        static uint32_t logged; if(now-logged>=5000u) {
            logged=now;tt_dbg("[SV48] pending t %u e %08X state %d flags %08X byte %u owner %08X dead_age %u counted %d scaled %d hp %d\n",now,e,s->state,MEM32(e+0x110u),MEM8(e+0x3B8u),sv_owner(e),s->dead?now-s->dead:0,s->counted,s->scaled,(int32_t)MEM32(e+0x2FCu));
        }
        return sv26_skip26(SV26_SKIP_OWNER);
    }
    was = s->state; revive = s->counted || was == SV26_CORPSE || (int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u);
    /* Only a ledger corpse aged 20s may leave a visible source for a hidden site. */
    { float source[3]; sv26_xyz26(e, source);
      if (was != SV26_PARKED && (MEM32(e + 0x110) & 0x20000u) && sv26_seen(source)) {
          if (recover && revive && now - s->dead >= 20000u) visible_revival = 1;
          else { sv26_reject26[4]++; return sv26_skip26(SV26_SKIP_VISIBLE); }
      } }
    site_player = -1;
    sv_put(e, p);
    MEMF(e + 0x90) = MEMF(e + 0xF0); MEMF(e + 0x94) = MEMF(e + 0xF4); MEMF(e + 0x98) = MEMF(e + 0xF8);
    if (!(MEM32(e + 0x110) & 0x1000u)) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one);
    if (s->saved) MEM32(e + 0x110) = (MEM32(e + 0x110) & ~SV26_MASK) | s->bits;
    else MEM32(e + 0x110) |= 0x29120u;
    c = MEM32(e + 0x494);
    if (coop_va_ok(c, 0x240u)) tt_gcall(0x00053C40u, c, 0, NULL);
    sv26_weapons26(s, 1);
    i = sv_find(e);
    if (i < 0) {
        for (i = 0; i < sv_nf; i++) if (!sv26_active(sv_f[i].e)) break;
        if (i >= SV_MAXF) { sv26_park26(s, "census_full"); return sv26_skip26(SV26_SKIP_CENSUS); }
        if (i == sv_nf) sv_nf++;
        memset(&sv_f[i], 0, sizeof sv_f[i]); memset(&sv_chase25[i], 0, sizeof sv_chase25[i]);
        sv_f[i].e = e; sv_f[i].hp0 = s->hp0;
    }
    s->state = SV26_ACTIVE; s->counted = 0; s->dead = s->far = 0; s->order = 0;
    s->stuck_t = s->idle_t = 0; s->stuck_from = s->stuck_best = 0.0f;
    s->pulling = 0;
    if (revive || !s->scaled) {
        sv_f[i].elite = sv_mod == SVM_CAPTAINS;
        if (sv_mod == SVM_HUNT && !sv41_on("TT_VS_SVNOCURVE") && !getenv("TT_VS_OLDF8E"))   /* (F8E) the hunt: 30 % elites */
            sv_f[i].elite = ((e >> 4) ^ ((unsigned)sv_wave * 2654435761u)) % 100u < 30u;
        MEM32(e + 0x300) = (uint32_t)sv_hp_for(i); tt_foe_revive(e, sv_hp_for(i));
        tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        /* Same retirement-byte cleanup as the pre-B26 revive path. */
        MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        s->scaled = 1;
    }
    s->hp = (int32_t)MEM32(e + 0x2FC); s->saved = 0;
    while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); }
    if (i >= 0) { sv_f[i].last_hp = s->hp; sv_f[i].dead_t = 0; }
    memcpy(sv26_recent26[sv26_recentnext26].p, p, sizeof p);
    sv26_recent26[sv26_recentnext26].t = now;
    sv26_recentnext26 = (sv26_recentnext26 + 1u) % SV26_RECENT_N;
    if (sv26_recentcount26 < SV26_RECENT_N) sv26_recentcount26++;
    sv26_lastadmit26 = now;
    s->f4j_at[0] = p[0]; s->f4j_at[1] = p[1]; s->f4j_at[2] = p[2]; s->f4j_set = 1;   /* (F4J) */
    s->b45_admit = now; s->b45_contact = 0; s->still_since = s->idle_since49 = 0;
    s->ground_check = now + 800u + ((e >> 4) & 511u);
    s->bad_ground_since = 0;
    MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
    s->reach_plane=s->reach_progress=s->unreachable=0;
    s->r3_retry = 0; s->r3_t = s->r3_near = now | 1u; s->r3_best = 1e9f; s->r3_hp = (int32_t)MEM32(e + 0x2FC); s->r3_ranged = 0;   /* (REV3S) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] admit t %u arena %u wave %d e %08X name %08X at %.2f %.2f %.2f d1 %.2f d2 %.2f screen %d\n",
        now, MEM32(0x1BB2A4u), sv_wave, e, s->name, p[0], p[1], p[2] + 0.5f,
        sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p));
    if (visible_revival) sv26_revivevisible26++;
    h = who ? coop_p2 : coop_first_char;
    if (coop_va_ok(c, 0x240u)) {
        tt_gcall(0x00053B30u, c, 0, NULL);
        tt_gcall(0x00053F20u, c, 1, &h);
        if (!getenv("TT_VS_SVNOCHASE") && !(MEM32(c) & 0x68000u)) {
            uint32_t alert[4] = { h, 0x42C80000u, 1u, 0x41200000u };
            tt_gcall(0x00054410u, c, 4, alert);
        }
        if (r3 && !getenv("TT_VS_SVNOCHASE") && MEM32(c + 4u) == e && !(MEM32(c) & 0x68000u) && coop_va_ok(h, 0x500u)
            && fabsf(MEMF(h + 0xF8u) - p[2]) < 4.0f) {   /* (REV3S) straight at him, as idle_retry */
            ia1_chase(c, e, h, 1, 1u);
        }
    }
    ia2_note(e, h);   /* (IA2) the spawner's OnSpawn runs later and clears this target */
    tt_dbg("[SV26] admit e %08X from %d wake %d zone %d who %d d1 %.2f d2 %.2f screen %d at %.2f %.2f %.2f cap %d/%d\n",
        e, was, was == SV26_PARKED, sv26_zone(p), who + 1, sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p),
        p[0], p[1], p[2], sv26_count(), sv26_cap());
    return 1;

    }
    float p[3]; uint32_t e, c, one = 1, zero = 0, h, sp, got;
    int who, i, was, revive, recover, visible_revival = 0, left = sv_need - sv_kills;
    if (sv_boss_required && !sv_boss_e && left < 1) left = 1;
    if (sv26_count() >= sv26_cap()) return sv26_skip26(SV26_SKIP_CAP);
    if (sv26_count() >= left + 2) return sv26_skip26(SV26_SKIP_LEFT);
    if (!sv26_foe26(s->e)) return sv26_skip26(SV26_SKIP_FOE);
    if (s->name != MEM32(s->e + 0x18)) return sv26_skip26(SV26_SKIP_IDENTITY);
    if (s->state == SV26_ACTIVE) return sv26_skip26(SV26_SKIP_ACTIVE);
    if (s->dead && (int32_t)(now - s->dead) < 12000) return sv26_skip26(SV26_SKIP_DEAD);
    if (!sv_variant_ok25(s->e)) return sv26_skip26(SV26_SKIP_VARIANT);
    if (coop_is_lurtz(s->e)) return sv26_skip26(SV26_SKIP_LURTZ);
    who = sv26_assigned26();
    if (!sv26_spot26(p, who)) { sv26_skip26(SV26_SKIP_SPOT); return -1; }
    e = s->e;
    if((MEM32(e+0x110u)&0x200000u) && s->dead && now-s->dead>=12000u && (s->counted || s->scaled) && !sv_owner(e)) {
        MEM32(e+0x110u)&=~0x200000u;
        tt_dbg("[SV48] reserve_reconcile t %u e %08X owner 0 age %u\n",now,e,now-s->dead);
    }
    if (MEM32(e + 0x110) & 0x200000u) {
        sp = sv_owner(e); if (!sp) { sv26_reject26[5]++; return sv26_skip26(SV26_SKIP_OWNER); }
        got = tt_gcall(MEM32(MEM32(sp) + 0xC4u), sp, 1, &zero);
        if (!sv26_foe26(got)) return sv26_skip26(SV26_SKIP_SPAWNER);
        s = sv26_register26(got); if (!s) return sv26_skip26(SV26_SKIP_ALLOC); e = got;
        /* A spawner may return another identity. Recheck its state/budget;
         * never transplant a corpse's identity into a census slot. */
        if (s->state == SV26_ACTIVE) return sv26_skip26(SV26_SKIP_ACTIVE);
        if (!sv_variant_ok25(e) || coop_is_lurtz(e) || (s->dead && now - s->dead < 12000u)) {
            sv26_park26(s, "spawner_rejected"); return sv26_skip26(SV26_SKIP_SPAWNER); }
    }
    /* Only a mature life owned by this ledger may clear corpse retirement.
     * Never revive an actor still present in a native spawner ready list. */
    recover = s->dead && now - s->dead >= 12000u
        && (s->counted || (s->state == SV26_CORPSE && s->scaled));
    if ((MEM32(e + 0x110) & 0x200000u) || sv_owner(e)
        || (MEM8(e + 0x3B8) && !recover)) {
        static uint32_t logged; if(now-logged>=5000u) {
            logged=now;tt_dbg("[SV48] pending t %u e %08X state %d flags %08X byte %u owner %08X dead_age %u counted %d scaled %d hp %d\n",now,e,s->state,MEM32(e+0x110u),MEM8(e+0x3B8u),sv_owner(e),s->dead?now-s->dead:0,s->counted,s->scaled,(int32_t)MEM32(e+0x2FCu));
        }
        return sv26_skip26(SV26_SKIP_OWNER);
    }
    was = s->state; revive = s->counted || was == SV26_CORPSE || (int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u);
    /* Only a ledger corpse aged 20s may leave a visible source for a hidden site. */
    { float source[3]; sv26_xyz26(e, source);
      if (was != SV26_PARKED && (MEM32(e + 0x110) & 0x20000u) && sv26_seen(source)) {
          if (recover && revive && now - s->dead >= 20000u) visible_revival = 1;
          else { sv26_reject26[4]++; return sv26_skip26(SV26_SKIP_VISIBLE); }
      } }
    sv_put(e, p);
    MEMF(e + 0x90) = MEMF(e + 0xF0); MEMF(e + 0x94) = MEMF(e + 0xF4); MEMF(e + 0x98) = MEMF(e + 0xF8);
    if (!(MEM32(e + 0x110) & 0x1000u)) tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &one);
    if (s->saved) MEM32(e + 0x110) = (MEM32(e + 0x110) & ~SV26_MASK) | s->bits;
    else MEM32(e + 0x110) |= 0x29120u;
    c = MEM32(e + 0x494);
    if (coop_va_ok(c, 0x240u)) tt_gcall(0x00053C40u, c, 0, NULL);
    sv26_weapons26(s, 1);
    i = sv_find(e);
    if (i < 0) {
        for (i = 0; i < sv_nf; i++) if (!sv26_active(sv_f[i].e)) break;
        if (i >= SV_MAXF) { sv26_park26(s, "census_full"); return sv26_skip26(SV26_SKIP_CENSUS); }
        if (i == sv_nf) sv_nf++;
        memset(&sv_f[i], 0, sizeof sv_f[i]); memset(&sv_chase25[i], 0, sizeof sv_chase25[i]);
        sv_f[i].e = e; sv_f[i].hp0 = s->hp0;
    }
    s->state = SV26_ACTIVE; s->counted = 0; s->dead = s->far = 0; s->order = 0;
    s->stuck_t = s->idle_t = 0; s->stuck_from = s->stuck_best = 0.0f;
    s->pulling = 0;
    if (revive || !s->scaled) {
        sv_f[i].elite = sv_mod == SVM_CAPTAINS;
        if (sv_mod == SVM_HUNT && !sv41_on("TT_VS_SVNOCURVE") && !getenv("TT_VS_OLDF8E"))   /* (F8E) the hunt: 30 % elites */
            sv_f[i].elite = ((e >> 4) ^ ((unsigned)sv_wave * 2654435761u)) % 100u < 30u;
        if (sv41_on("TT_VS_SVNOCURVE") && sv_wave >= 3 && sv_mod != SVM_CAPTAINS) {
            unsigned chance = sv_mod == SVM_HUNT ? 30u : (unsigned)(sv_wave < 10 ? 2 * sv_wave : 20);
            sv_f[i].elite = ((e >> 4) ^ ((unsigned)sv_wave * 2654435761u)) % 100u < chance;
        }
        sv42_escort(i, e); /* already passed ordinary B26 site/identity/cap checks */
        MEM32(e + 0x300) = (uint32_t)sv_hp_for(i); tt_foe_revive(e, sv_hp_for(i));
        tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        /* Same retirement-byte cleanup as the pre-B26 revive path. */
        MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        s->scaled = 1;
    }
    s->hp = (int32_t)MEM32(e + 0x2FC); s->saved = 0;
    while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); }
    if (i >= 0) { sv_f[i].last_hp = s->hp; sv_f[i].dead_t = 0; }
    memcpy(sv26_recent26[sv26_recentnext26].p, p, sizeof p);
    sv26_recent26[sv26_recentnext26].t = now;
    sv26_recentnext26 = (sv26_recentnext26 + 1u) % SV26_RECENT_N;
    if (sv26_recentcount26 < SV26_RECENT_N) sv26_recentcount26++;
    sv26_lastadmit26 = now;
    s->f4j_at[0] = p[0]; s->f4j_at[1] = p[1]; s->f4j_at[2] = p[2]; s->f4j_set = 1;   /* (F4J) */
    s->b45_admit = now; s->b45_contact = 0;
    s->reach_plane=s->reach_progress=s->unreachable=0;
    s->r3_retry = 0; s->r3_t = s->r3_near = now | 1u; s->r3_best = 1e9f; s->r3_hp = (int32_t)MEM32(e + 0x2FC); s->r3_ranged = 0;   /* (REV3S) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] admit t %u arena %u wave %d e %08X name %08X at %.2f %.2f %.2f d1 %.2f d2 %.2f screen %d\n",
        now, MEM32(0x1BB2A4u), sv_wave, e, s->name, p[0], p[1], p[2] + 0.5f,
        sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p));
    s->long_ingress = sv41_on("TT_VS_SVNODROUGHT") && sv26_nearest26(p) > 79.5f;
    sv41_drought_since = 0; sv41_drought_stage = 0;
    if (visible_revival) sv26_revivevisible26++;
    if (sv41_on(NULL) && getenv("TT_VS_SVLOG")) tt_dbg("[SV41] ingress arena %u wave %d e %08X d1 %.2f d2 %.2f screen %d kind %d elite %d name %.47s\n",
        MEM32(0x1BB2A4u), sv_wave, e, sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p),
        sv_variant_actor25(e), sv_f[i].elite, coop_va_ok(s->name, 48u) ? (const char *)XBOX_PTR(s->name) : "?");
    h = who ? coop_p2 : coop_first_char;
    if (coop_va_ok(c, 0x240u)) { tt_gcall(0x00053B30u, c, 0, NULL); tt_gcall(0x00053F20u, c, 1, &h); }
    tt_dbg("[SV26] admit e %08X from %d wake %d zone %d who %d d1 %.2f d2 %.2f screen %d at %.2f %.2f %.2f cap %d/%d\n",
        e, was, was == SV26_PARKED, sv26_zone(p), who + 1, sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p),
        p[0], p[1], p[2], sv26_count(), sv26_cap());
    return 1;
}
static void sv26_reset(void)
{
    sv49_no_site_since = 0;
    sv26_enemy26 *s;
    /* On same-level restart keep saved bits: parked actors still own them. */
    if (sv26_level26 != coop_level_n) {
        while (sv26_enemies26) { s = sv26_enemies26; sv26_enemies26 = s->next;
            while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); } free(s); }
        sv26_level26 = coop_level_n;
    }
    sv30_reset();
    sv26_completed26 = 0; sv26_open26 = sv26_visited26 = 1; sv26_turn26 = 0;
    sv26_ready26 = 0; sv26_refill26 = coop_now(); sv26_log26 = coop_now(); sv26_block26 = 0;
    sv48_ghostlog=sv48_allbad=sv48_height_until=0;
    sv26_pending26 = 1; sv26_pendingheal26 = 0;
    memset(sv26_safe26, 0, sizeof sv26_safe26); memset(sv26_empty26, 0, sizeof sv26_empty26);
    memset(sv26_reject26, 0, sizeof sv26_reject26); sv_nf = 0; sv_lv = coop_level_n;
    memset(sv26_skips26, 0, sizeof sv26_skips26); sv26_skiplog26 = coop_now();
    memset(sv26_recent26, 0, sizeof sv26_recent26);
    sv26_recentnext26 = sv26_recentcount26 = sv26_stuck26 = 0;
    sv26_idle26 = sv26_revivevisible26 = 0;
    memset(sv26_spotpass26, 0, sizeof sv26_spotpass26);
    sv26_lastadmit26 = coop_now();
    sv41_drought_since = sv41_drought_scan = sv41_drought_last = 0; sv41_drought_stage = 0;
    sv26_pulltime26 = sv26_lastadmit26; sv26_pull26 = 0;
    sv26_startlog26 = sv26_soundlog26 = 0;
    sv26_startprinted26 = sv26_soundprinted26 = sv26_soundsupp26 = 0;
    sv41_sound_tick = sv41_sound_peak = 0;
    for (s = sv26_enemies26; s; s = s->next) if (sv26_foe26(s->e)) {
        s->far = 0;
        if (s->state == SV26_ACTIVE) sv26_park26(s, "restart");
    }
    sv26_scan26(); sv26_place(1, 0);
}
static void sv26_place(int zone, int heal)
{
    int i, w, ring, angle, ground, found = 0, forced = 0; float p[3], q[3], a;
    unsigned li = MEM32(0x1BB2A4u); uint32_t now = coop_now();
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) {
        if (sv26_seeds26[i].level != li || sv26_seeds26[i].zone != zone) continue;
        memcpy(p, sv26_seeds26[i].p, sizeof p);
        ground = sv26_ground26(p, 6.0f, 18.0f);
        if (ground && sv26_zone(p) == zone) { found = 1; break; }
        if (ground) sv26_groundwhy26 = "zone";
        if (!sv26_startprinted26 || now - sv26_startlog26 >= 1000u) {
            sv26_startprinted26 = 1; sv26_startlog26 = now;
            tt_dbg("[SV26] start ground rejected zone %d check %s at %.2f %.2f %.2f\n",
                zone, sv26_groundwhy26, p[0], p[1], p[2]);
        }
        /* Rebuild every probe from its seed: failed rays may change Z. */
        for (ring = 1; ring <= 4 && !found; ring++) {
            for (angle = 0; angle < 8; angle++) {
                a = (float)angle * 0.785398163f;
                memcpy(p, sv26_seeds26[i].p, sizeof p);
                p[0] += 2.0f * (float)ring * cosf(a);
                p[1] += 2.0f * (float)ring * sinf(a);
                if (sv26_ground26(p, 6.0f, 18.0f) && sv26_zone(p) == zone) {
                    found = 1; break;
                }
            }
        }
        if (found) break;
    }
    if (!found) for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t e = w ? coop_p2 : coop_first_char;
        if (!coop_va_ok(e, 0x500u) || coop_down[w]) continue;
        sv26_xyz26(e, p); memcpy(q, p, sizeof q);
        if (sv26_zone(p) == zone && sv26_ground26(q, 0.5f, 2.5f)
            && fabsf(p[2] - q[2]) <= 1.5f && sv26_zone(q) == zone) {
            memcpy(p, q, sizeof p); found = 1; break;
        }
    }
    /* No verified anchor: keep each hero where the game placed them, do not
     * manufacture a safe-ground record, and let the director run anyway. */
    if (!found) forced = 1;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t e = w ? coop_p2 : coop_first_char;
        if (!coop_va_ok(e, 0x500u)) continue;
        if (forced) sv26_xyz26(e, q); else { memcpy(q, p, sizeof q); q[0] += w ? 2.0f : 0.0f; }
        if (!forced && (!sv26_ground26(q, 2.0f, 4.0f) || sv26_zone(q) != zone)) memcpy(q, p, sizeof q);
        sv26_safe26[w].valid = 0;
        if (heal) { if (coop_down[w]) coop_respawn(w); MEM32(e + 0x2FC) = MEM32(e + 0x300) / 2u; vs_fell[w] = 0; }
        if (!forced) { q[2] += 0.5f; } vs_set_position(e, q);
        MEMF(e + 0x90) = q[0]; MEMF(e + 0x94) = q[1]; MEMF(e + 0x98) = q[2];
        memcpy(vs_safe[w], q, sizeof q); vs_safe_ok[w] = !forced;
        memcpy(vs_spot[w], q, sizeof q);
        memcpy(vs_rs_pos[w], q, sizeof q); vs_rs_ok = !forced;
        sv26_safe26[w].e = e; sv26_safe26[w].down = coop_down_t[w];
        memcpy(sv26_safe26[w].p, q, sizeof q); sv26_safe26[w].valid = !forced;
        if (forced) tt_dbg("[SV26] placement forced P%d at %.2f %.2f %.2f hero zone %d checkpoint %d\n",
            w + 1, q[0], q[1], q[2], sv26_zone(q), zone);
        tt_dbg("[SV26] placement P%d checkpoint %d heal %d at %.2f %.2f %.2f\n", w + 1, zone, heal, q[0], q[1], q[2]);
    }
    sv26_ready26 = 1; sv26_pending26 = sv26_pendingheal26 = 0;
}
static void sv26_round26(int fresh)
{
    int w; sv26_enemy26 *s;
    if (fresh && sv26_lastwave26 && sv26_policy_level26 == coop_level_n) {
        int next = sv26_option26("TT_VS_OLD26", 0, 0, 1) != 1;
        if (!next && sv26_policy26 && sv26_level26 == coop_level_n) for (s = sv26_enemies26; s; s = s->next)
            if (sv26_foe26(s->e) && s->saved) {
                uint32_t one = 1, c = MEM32(s->e + 0x494);
                if (s->bits & 0x1000u) tt_gcall(MEM32(MEM32(s->e) + 0x30u), s->e, 1, &one);
                MEM32(s->e + 0x110) = (MEM32(s->e + 0x110) & ~SV26_MASK) | s->bits;
                if (coop_va_ok(c, 0x240u)) tt_gcall(0x00053C40u, c, 0, NULL);
                sv26_weapons26(s, 1); s->saved = 0;
            }
        sv26_policy26 = next;
        tt_dbg("[SV26] policy new game B26 %d\n", next);
    }
    if (!sv26_on()) { sv26_lastwave26 = sv_wave; return; }
    if (fresh || sv26_level26 != coop_level_n) sv26_reset();
    else if (sv_wave <= sv26_lastwave26) {
        /* Restart Round: fixed Z1 start, unlock progress remains monotonic. */
        memset(sv26_safe26, 0, sizeof sv26_safe26); sv26_place(1, 0);
    } else {
        /* Bypass RESETSPOTS/random-start options without changing manual.c.
         * Ordinary round transitions retain the final accepted positions. */
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
            uint32_t e = w ? coop_p2 : coop_first_char;
            if (coop_va_ok(e, 0x500u)) {
                vs_set_position(e, sv26_between26[w]);
                MEMF(e + 0x90) = sv26_between26[w][0]; MEMF(e + 0x94) = sv26_between26[w][1]; MEMF(e + 0x98) = sv26_between26[w][2];
            }
            sv26_safe26[w].valid = 0;
        }
    }
    sv26_lastwave26 = sv_wave;
}
static void sv26_hit26(int w)
{
    if (sv26_on() && w >= 0 && w < 2) sv26_safe26[w].hit = coop_now() | 1u;
}
static void sv26_invalidate26(int w)
{
    if (sv26_on() && w >= 0 && w < 2) sv26_safe26[w].valid = 0;
}
/* B30: economy lives outside the B26 admission/placement director. */
static double sv30_points;
static unsigned char sv30_moves[5][40], sv30_bought[5][40];
static int sv30_changed;
static uint32_t sv30_rng = 301u, sv30_buttons;
static float sv30_sites[3][3];
static int sv30_siteok[3];
static uint32_t sv30_sitetry;
static int sv30_menu, sv30_row, sv30_site = -1, sv30_neargate;
static int c6e_any;   /* (C6E) the shop opened with BACK, away from its spots */
static int c6e_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDC6E") == NULL; tt_dbg("[C6E] Survival economy: %s\n", v ? "start points, gates bought without waves, BACK shop" : "TT_VS_OLDC6E=1, as before"); } return v; }
static char sv30_text[128];
static const int sv30_prices[6] = { 400, 900, 350, 500, 250, 300 };
static const char *const sv30_names[6] = {
    "COMBO", "1 POCION", "ARMADURA", "ROBO VIDA", "FLECHAS", "REVIVIR"
};
static void sv30_restore(void)
{
    int h, i;
    if (!sv30_changed) return;
    for (h = 0; h < 5; h++) for (i = 0; i < 40; i++) if (sv30_bought[h][i]) {
        MEM8(0x4AC5B0u + (uint32_t)h * 0x50u + (uint32_t)i) = 0;
        sv30_bought[h][i] = 0;
    }
    sv30_changed = 0;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] temporary combos restored\n");
}
static int sv30_enabled(const char *off)
{
    const char *v;
    v = getenv("TT_VS_SVNO30");
    if (!sv26_on() || (v && atoi(v) == 1)) { sv30_restore(); return 0; }
    v = off ? getenv(off) : NULL;
    return !(v && atoi(v) == 1);
}
static void sv30_reset(void)
{
    sv30_restore();
    sv30_points = 0.0; sv30_menu = sv30_row = 0; sv30_site = -1; c6e_any = 0;
    if (c6e_on()) { const char *sp = getenv("TT_VS_SVSTARTPTS"); int v = sp ? atoi(sp) : 500; if (v < 0) v = 0; if (v > 100000) v = 100000; sv30_points = (double)v; }   /* (C6E) */
    sv30_buttons = 0xFFFFFFFFu; sv30_neargate = 0; sv30_text[0] = 0;
    memset(sv30_moves, 0, sizeof sv30_moves);
    memset(sv30_siteok, 0, sizeof sv30_siteok); sv30_sitetry = 0;
    if (sv30_enabled(NULL) && getenv("TT_VS_SVLOG"))
        tt_dbg("[SV30] reset points 0 shop 3 live_time 1\n");
}
static int sv30_drop(void)
{
    /* (B38) 8FB60 is asked every frame while a hero is hurt (b32_t01: ~700 a second), so a roll per call let
     * one through within a few frames: one roll per 15 s now, a won roll answering yes for 1.5 s */
    static uint32_t rolled, until; uint32_t now = coop_now(); int keep;
    if (!sv30_enabled("TT_VS_SVNORAREDROP")) return 1;
    if (!rolled || now - rolled >= 15000u) {
        rolled = now | 1u;
        /* Separate RNG: do not perturb the director's deterministic random stream. */
        sv30_rng = sv30_rng * 1664525u + 1013904223u;
        keep = (sv30_rng >> 8) % 10u == 0;
        until = keep ? now + 1500u : now;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] 8FB60 native_yes keep %d\n", keep);
    }
    return (int32_t)(until - now) > 0;
}
static double sv8h_gain; static uint32_t sv8h_t;   /* (F8H) the points just gained, and when */
static void sv30_xp(uint32_t e, uint32_t r, float before)
{
    double delta;
    if (!sv30_enabled("TT_VS_SVNOPOINTS") || !r || sv_over
        || !sv26_foe26(e)) return;
    delta = (double)MEMF(r + 0x90u) - (double)before;
    if (!(delta > 0.0 && delta < 2000000000.0)) return;
    if (!getenv("TT_VS_OLDF8G") && sv26_open26 >= 2 && coop_va_ok(e, 0x500u)) {   /* (F8G) the newest zone pays x1.5 */
        float q8[3]; q8[0] = MEMF(e + 0xF0); q8[1] = MEMF(e + 0xF4); q8[2] = MEMF(e + 0xF8);
        if (sv26_zone(q8) == sv26_open26) delta *= 1.5;
    }
    if (sv9_on() && sv_double_until && (int32_t)(coop_now() - sv_double_until) < 0) delta *= 2.0;   /* (F9A) DOUBLE POINTS */
    delta *= sv9n_pts_mult();   /* (F9N) the pact */
    sv30_points += delta;
    if (!getenv("TT_VS_OLDF8H")) {   /* (F8H) add up the gains that come close together */
        uint32_t now8 = coop_now();
        if (!sv8h_t || now8 - sv8h_t > 1500u) sv8h_gain = 0.0;
        sv8h_gain += delta; if (sv8h_gain > 1000000.0) sv8h_gain = 1000000.0;
        sv8h_t = now8 | 1u;
    }
    if (sv30_points > 2000000000.0) sv30_points = 2000000000.0;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] xp enemy %08X record %08X before %.3f after %.3f delta %.3f points %.3f\n",
        e, r, before, MEMF(r + 0x90u), delta, sv30_points);
}
static void sv9_bonus(double pts)   /* (F9A) points given outright, shown as "+N" (F8H) */
{
    if (!sv30_enabled("TT_VS_SVNOPOINTS") || !(pts > 0.0)) return;
    sv30_points += pts; if (sv30_points > 2000000000.0) sv30_points = 2000000000.0;
    if (!getenv("TT_VS_OLDF8H")) { uint32_t n9 = coop_now();
        if (!sv8h_t || n9 - sv8h_t > 1500u) sv8h_gain = 0.0;
        sv8h_gain += pts; sv8h_t = n9 | 1u; }
}
static int sv9_pts_ok(void) { return sv30_enabled("TT_VS_SVNOPOINTS"); }
/* (F9B) combos and the wave's trial */
enum { SV9B_NONE, SV9B_SPEED, SV9B_FRENZY, SV9B_CLEAN };
static uint32_t sv9b_last[2], sv9b_ring[8], sv9b_limit;
static int sv9b_chain[2], sv9b_kind, sv9b_ready, sv9b_state, sv9b_goal, sv9b_ri, sv9b_best;   /* state: 0 running, 1 done, 2 failed */
static int sv9b_on(void) { return sv9_on() && !getenv("TT_VS_OLDF9B"); }
/* (F10G) the event director: a few specials a wave, 8 s apart */
static int svdir_wave = -100, svdir_n; static uint32_t svdir_t;
static int svdir_on(void) { return sv9_on() && !getenv("TT_VS_OLDF10G"); }
static void svdir_sync(void) { if (svdir_wave != sv_wave) { svdir_wave = sv_wave; svdir_n = 0; svdir_t = 0; } }
static int svdir_hold(uint32_t now)   /* 1: another special began under 8 s ago */
{
    if (!svdir_on()) return 0;
    svdir_sync();
    return svdir_t && now - svdir_t < 8000u;
}
static int svdir_full(const char *who)   /* 1: the wave has its specials (F9B's trial counts) */
{
    int n;
    if (!svdir_on()) return 0;
    svdir_sync();
    n = svdir_n + (sv9b_on() && sv9b_kind ? 1 : 0);
    if (n < (sv_solo() ? 2 : 3)) return 0;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10G] wave %d full (%d): no %s\n", sv_wave, n, who);
    return 1;
}
static void svdir_mark(uint32_t now) { if (!svdir_on()) return; svdir_sync(); ++svdir_n; svdir_t = now | 1u; }
static void sv9b_reward(int who, uint32_t now, int in_wave)
{
    char t[64]; int b = 150 + 25 * sv_wave; if (b > 600) b = 600;
    sv9b_state = 1; sv9c_trials++;   /* (F9C) */
    if (sv26_on() && sv9_pts_ok()) {
        sv9_bonus((double)b);
        snprintf(t, sizeof t, tt_mode_text("TRIAL DONE! +%d POINTS", "PRUEBA SUPERADA! +%d PUNTOS"), b);
    } else {
        int w; for (w = 0; w < (sv_solo() ? 1 : 2); w++) sv_heal(w, 50);
        snprintf(t, sizeof t, "%s", tt_mode_text("TRIAL DONE! HEALTH", "PRUEBA SUPERADA! CURACION"));
    }
    vs_notice_post(t, 2400u, 0, 0xFF40FF80u, 1);   /* (green, ABGR) */
    if (in_wave) { sv9_force = sv9_roll(); sv_loot(who, 1); }   /* and a loot at once */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9B] trial %d done wave %d at %u ms bonus %d\n", sv9b_kind, sv_wave, now - vs_round_t0, b);
}
static void sv9b_fail(uint32_t now, const char *why)
{
    sv9b_state = 2;
    vs_notice_post(tt_mode_text("TRIAL FAILED", "PRUEBA FALLIDA"), 1600u, 0, 0xFF3030FFu, 1);   /* (red) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9B] trial %d failed wave %d at %u ms (%s)\n", sv9b_kind, sv_wave, now - vs_round_t0, why);
}
static void sv9b_wave_start(void)
{
    sv9b_kind = SV9B_NONE; sv9b_ready = 0; sv9b_state = 0; sv9b_best = 0;
    memset(sv9b_chain, 0, sizeof sv9b_chain); memset(sv9b_last, 0, sizeof sv9b_last); memset(sv9b_ring, 0, sizeof sv9b_ring);
    if (!sv9b_on() || sv_wave - sv_base < 3) return;
    if (sv_rand() % 100u < 60u) sv9b_kind = 1 + (int)(sv_rand() % 3u);
}
static void sv9b_frame(uint32_t now)
{
    char t[64];
    if (!sv9b_on() || !sv9b_kind || vs_state != 0 || sv_over) return;
    if (!sv9b_ready) {   /* told once the wave is on: its size known */
        if (sv_need <= 0) return;
        sv9b_ready = 1;
        if (!sv_old24() && sv_boss_required) { sv9b_kind = SV9B_NONE; return; }   /* (the boss's wave: enough as it is) */
        if (sv9b_kind == SV9B_SPEED) {
            sv9b_limit = 25000u + 3500u * (uint32_t)sv_need; if (sv9b_limit > 150000u) sv9b_limit = 150000u;
            snprintf(t, sizeof t, tt_mode_text("TRIAL: CLEAR THE WAVE IN %u S", "PRUEBA: LIMPIA LA OLEADA EN %u S"), sv9b_limit / 1000u);
        } else if (sv9b_kind == SV9B_FRENZY) {
            sv9b_goal = 6;
            snprintf(t, sizeof t, tt_mode_text("TRIAL: %d KILLS IN 10 S", "PRUEBA: %d BAJAS EN 10 S"), sv9b_goal);
        } else {
            sv9b_goal = sv_need * 2 / 3; if (sv9b_goal < 6) sv9b_goal = 6; if (sv9b_goal > 12) sv9b_goal = 12;
            snprintf(t, sizeof t, tt_mode_text("TRIAL: %d KILLS WITHOUT A SCRATCH", "PRUEBA: %d BAJAS SIN RASGUNOS"), sv9b_goal);
        }
        vs_notice_post(t, 3000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9B] trial %d wave %d need %d limit %u goal %d\n", sv9b_kind, sv_wave, sv_need, sv9b_limit, sv9b_goal);
        return;
    }
    if (sv9b_state == 0 && sv9b_kind == SV9B_SPEED && now - vs_round_t0 > sv9b_limit) sv9b_fail(now, "time");
}
static void sv9b_kill(int who)
{
    uint32_t now = coop_now(); int c, b;
    if (!sv9b_on() || who < 0 || who > 1) return;
    /* COMBO */
    c = sv9b_last[who] && now - sv9b_last[who] <= 2500u ? sv9b_chain[who] + 1 : 1;
    sv9b_chain[who] = c; sv9b_last[who] = now | 1u;
    if (c > sv9c_bcombo[who]) sv9c_bcombo[who] = c;   /* (F9C) */
    if (c >= 2 && sv26_on() && sv9_pts_ok()) { b = 20 * (c - 1); if (b > 120) b = 120; sv9_bonus((double)b); }
    if (c == 3 || c == 5 || c == 10 || (c > 10 && c % 5 == 0)) {
        char t[48];
        if (c == 3) snprintf(t, sizeof t, "%s", tt_mode_text("TRIPLE KILL!", "TRIPLE BAJA!"));
        else if (c == 5) snprintf(t, sizeof t, "%s", tt_mode_text("MASSACRE!", "MASACRE!"));
        else snprintf(t, sizeof t, tt_mode_text("CARNAGE! x%d", "CARNICERIA! x%d"), c);
        vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9B] P%d combo %d\n", who + 1, c);
    }
    /* the trial */
    if (!sv9b_kind || !sv9b_ready || sv9b_state != 0) return;
    if (sv9b_kind == SV9B_FRENZY) {
        int i, n = 0;
        sv9b_ring[sv9b_ri] = now | 1u; sv9b_ri = (sv9b_ri + 1) & 7;
        for (i = 0; i < 8; i++) if (sv9b_ring[i] && now - sv9b_ring[i] <= 10000u) n++;
        if (n > sv9b_best) sv9b_best = n;
        if (n >= sv9b_goal) sv9b_reward(who, now, 1);
    } else if (sv9b_kind == SV9B_CLEAN) {
        int st = sv_solo() ? sv_streak[0] : sv_streak[0] > sv_streak[1] ? sv_streak[0] : sv_streak[1];
        if (st >= sv9b_goal) sv9b_reward(who, now, 1);
    }
}
static void sv9b_wave_done(uint32_t now)
{
    if (!sv9b_on() || !sv9b_kind || !sv9b_ready || sv9b_state != 0) return;
    if (sv9b_kind == SV9B_SPEED && now - vs_round_t0 <= sv9b_limit) sv9b_reward(0, now, 0);
    else sv9b_fail(now, "wave over");
}
static int sv9b_hud1(char *t, int n, uint32_t now);
static int sv9b_hud(char *t, int n, uint32_t now)   /* never more than it wrote */
{
    int r;
    if (n < 16) return 0;
    r = sv9b_hud1(t, n, now);
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static int sv9b_hud1(char *t, int n, uint32_t now)
{
    int c = sv9b_chain[0] >= sv9b_chain[1] ? 0 : 1;
    if (!sv9b_on()) return 0;
    if (sv9b_kind && sv9b_ready && sv9b_state == 0) {
        if (sv9b_kind == SV9B_SPEED) { uint32_t el = now - vs_round_t0; return snprintf(t, (size_t)n, " - %s %u S", tt_mode_text("TRIAL", "PRUEBA"), el < sv9b_limit ? (sv9b_limit - el) / 1000u + 1u : 0u); }
        if (sv9b_kind == SV9B_FRENZY) {
            int i, k = 0; for (i = 0; i < 8; i++) if (sv9b_ring[i] && now - sv9b_ring[i] <= 10000u) k++;
            return snprintf(t, (size_t)n, " - %s %d/%d", tt_mode_text("FRENZY", "FRENESI"), k, sv9b_goal);
        }
        { int st = sv_solo() ? sv_streak[0] : sv_streak[0] > sv_streak[1] ? sv_streak[0] : sv_streak[1];
          return snprintf(t, (size_t)n, " - %s %d/%d", tt_mode_text("CLEAN", "SIN RASGUNOS"), st, sv9b_goal); }
    }
    if (sv9b_chain[c] >= 2 && sv9b_last[c] && now - sv9b_last[c] <= 2500u)
        return snprintf(t, (size_t)n, " - COMBO x%d", sv9b_chain[c]);
    return 0;
}
/* Learn only IDs actually queried by native combat branches, never arbitrary
 * shop IDs (life/arrow capacity are not established). The ranges are already
 * documented by coop_moves_hero_swap in manual.c. */
static void sv30_observe(uint32_t blk, uint32_t id, uint32_t ret)
{
    unsigned h;
    if (!sv30_enabled("TT_VS_SVNOSHOP") || id >= 40u || blk < 0x4AC5B0u
        || blk >= 0x4AC5B0u + 5u * 0x50u || (blk - 0x4AC5B0u) % 0x50u) return;
    if (!((ret >= 0x99A90u && ret < 0x99AABu) || (ret >= 0x9A1F0u && ret < 0x9A594u)
        || (ret >= 0x9AA90u && ret < 0x9B170u) || (ret >= 0x9B4D0u && ret < 0x9BE96u)
        || (ret >= 0x9BFD0u && ret < 0x9C37Eu))) return;
    h = (blk - 0x4AC5B0u) / 0x50u;
    if (!sv30_moves[h][id] && getenv("TT_VS_SVLOG"))
        tt_dbg("[SV30] combo observed hero %u id %u caller %06X\n", h, id, ret);
    sv30_moves[h][id] = 1;
}
static int sv30_combo(unsigned h)
{
    int i;
    if (h < 1u || h > 4u) return -1;
    for (i = 0; i < 40; i++) if (sv30_moves[h][i]
        && !MEM8(0x4AC5B0u + h * 0x50u + (uint32_t)i)) return i;
    return -1;
}
/* Reuse the same seed order, ray, rings and angles as placement, without
 * editing it. Exactly three sites: Z1, Z2 and last zone, for each B26 map. */
static int sv30_shop_point(int zone, float *out)
{
    int i, ring, angle; float p[3], a;
    unsigned li = MEM32(0x1BB2A4u);
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) {
        if (sv26_seeds26[i].level != li || sv26_seeds26[i].zone != zone) continue;
        memcpy(p, sv26_seeds26[i].p, sizeof p);
        if (sv26_ground26(p, 6.0f, 18.0f) && sv26_zone(p) == zone) {
            memcpy(out, p, sizeof p); return 1;
        }
        for (ring = 1; ring <= 4; ring++) for (angle = 0; angle < 8; angle++) {
            a = (float)angle * 0.785398163f;
            memcpy(p, sv26_seeds26[i].p, sizeof p);
            p[0] += 2.0f * (float)ring * cosf(a); p[1] += 2.0f * (float)ring * sinf(a);
            if (sv26_ground26(p, 6.0f, 18.0f) && sv26_zone(p) == zone) {
                memcpy(out, p, sizeof p); return 1;
            }
        }
    }
    return 0;
}
static int sv30_gatefree(void)
{
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    return !sv30_enabled("TT_VS_SVNOGATES")
        || sv26_option26("TT_VS_SVGATEFREE", 0, 0, 1);

    }
    return !sv30_enabled("TT_VS_SVNOGATES")
        || sv26_option26("TT_VS_SVGATEFREE", !getenv("TT_VS_SVPAIDGATES"), 0, 1);
}
static int sv30_gate_ready(void)
{
    int interval = sv26_option26("TT_VS_SV26OPEN", 3, 1, 100000);
    if (c6e_on()) return sv26_open26 < sv26_total26();   /* (C6E) points alone */
    return sv26_open26 < sv26_total26() && 1 + sv26_completed26 / interval > sv26_open26;
}
/* Detect the actual zone boundary from the unchanged zone classifier.
 * No hardcoded portal coordinates; probe 4 u around P1, at his own height.
 * Restrict to the current frontier: an old shared border cannot open remotely. */
static int sv30_atgate(const float *p)
{
    int i; float q[3], a;
    if (sv26_zone(p) != sv26_open26 || sv26_open26 >= sv26_total26()) return 0;
    for (i = 0; i < 32; i++) {
        a = (float)i * 0.196349541f;
        q[0] = p[0] + 4.0f * cosf(a); q[1] = p[1] + 4.0f * sinf(a); q[2] = p[2];
        if (sv26_zone(q) == sv26_open26 + 1) return 1;
    }
    return 0;
}
static void sv30_probe_gate(float *position)
{
    static unsigned tested_level = ~0u;
    unsigned level = MEM32(0x1BB2A4u), i, j;
    if (!getenv("TT_VS_SVGATEPILOT") || tested_level == coop_level_n ||
        coop_now() - vs_round_t0 < 15000u || sv30_gatefree()) return;
    tested_level = coop_level_n;
    for (i = 0; i < sizeof sv45_table / sizeof sv45_table[0]; ++i) {
        int x, y;
        if (sv45_table[i].level != level) continue;
        for (x = -6; x <= 6; x += 2) for (y = -6; y <= 6; y += 2) {
            float candidate[3];
            memcpy(candidate, sv45_table[i].p, sizeof candidate);
            candidate[0] += (float)x; candidate[1] += (float)y;
            if (!sv26_ground26(candidate, 2.0f, 4.0f) || !sv30_atgate(candidate)) continue;
            vs_set_position(coop_first_char, candidate);
            memcpy(position, candidate, sizeof candidate);
            tt_dbg("[SV49] gate_pilot at %.2f %.2f %.2f\n", candidate[0], candidate[1], candidate[2]);
            return;
        }
    }
    /* An admission site is usually far from the gate. Inspect the space
     * between the anchors on either side when the admission pass misses. */
    for (i = 0; i < sizeof sv26_seeds26 / sizeof sv26_seeds26[0]; ++i) {
        const sv26_seed26 *open = &sv26_seeds26[i];
        if (open->level != level || open->zone != sv26_open26) continue;
        for (j = 0; j < sizeof sv26_seeds26 / sizeof sv26_seeds26[0]; ++j) {
            const sv26_seed26 *closed = &sv26_seeds26[j];
            int x, y;
            if (closed->level != level || closed->zone != sv26_open26 + 1) continue;
            for (x = -20; x <= 20; x += 2) for (y = -20; y <= 20; y += 2) {
                float candidate[3] = {
                    (open->p[0] + closed->p[0]) * 0.5f + (float)x,
                    (open->p[1] + closed->p[1]) * 0.5f + (float)y,
                    (open->p[2] + closed->p[2]) * 0.5f,
                };
                if (!sv30_atgate(candidate) || !sv26_ground26(candidate, 6.0f, 18.0f) ||
                    !sv30_atgate(candidate)) continue;
                vs_set_position(coop_first_char, candidate);
                memcpy(position, candidate, sizeof candidate);
                tt_dbg("[SV49] gate_pilot at %.2f %.2f %.2f\n", candidate[0], candidate[1], candidate[2]);
                return;
            }
        }
    }
    tt_dbg("[SV49] gate_pilot no grounded site\n");
}
/* (F9C) the mystery box: the shop's last row */
#define SV9C_PRICE 600
static int sv9t_price(void)   /* (F9T) the box's price now: 100 at the fair */
{
    if (sv9t_until && sv9t_left > 0 && (int32_t)(coop_now() - sv9t_until) < 0 && !getenv("TT_VS_OLDF9T")) return 100;
    return SV9C_PRICE;
}
static int sv9c_isbox(void) { return sv9c_on() && sv30_row == (sv_solo() ? 5 : 6); }
static int sv9c_up(void)   /* one random upgrade for P1: its index, or -1 when none is left */
{
    int pool[4], n = 0, k;
    if (sv_noup()) return -1;
    for (k = 0; k < 4; k++) if (sv_up[0][k] < 3 && (k != SVU_QUICK || !sv_solo())) pool[n++] = k;
    if (!n) return -1;
    k = pool[sv_rand() % (uint32_t)n]; sv_up[0][k]++;
    if (k == SVU_ARCHER) sv_ammo_add(0, 10);
    return k;
}
static void sv9c_box(void)
{
    static const char *const un[4] = { "TOUGHER", "LIFE LEECH", "ARCHER", "QUICK REVIVER" };
    static const char *const ue[4] = { "RESISTENCIA", "ROBO DE VIDA", "ARQUERO", "REANIMACION RAPIDA" };
    char t[72]; int r = (int)(sv_rand() % 100u), k, k2, what, price = sv9t_price();   /* (F9T) */
    if (sv30_points < (double)price) {
        char f[40]; snprintf(f, sizeof f, tt_mode_text("%d MORE POINTS NEEDED", "FALTAN %d PUNTOS"), price - (int)sv30_points > 1 ? price - (int)sv30_points : 1);
        sv_msg(f, 1200u); return;
    }
    sv30_points -= (double)price; sv9c_boxes++;
    if (price < SV9C_PRICE) --sv9t_left;   /* (F9T) a cheap roll spent */
    what = r < 10 ? 0 : r < 45 ? 1 : r < 75 ? 2 : r < 95 ? 3 : 4;
    if (what == 2 && (k = sv9c_up()) >= 0) {
        snprintf(t, sizeof t, tt_mode_text("BOX: UPGRADE %s (%d/3)", "COFRE: MEJORA %s (%d/3)"), tt_mode_text(un[k], ue[k]), sv_up[0][k]);
        vs_notice_post(t, 2400u, 1, 0xFF40FF80u, 1); sv_sfx25(3);
    } else if (what == 4) {
        k = sv9c_up(); k2 = sv9c_up();
        sv_heal(0, 200); sv_ammo(0, 40);   /* (sv_heal halves with the shop on: 200 = full) */
        if (k >= 0 && k2 >= 0) snprintf(t, sizeof t, tt_mode_text("GOLDEN BOX! %s + %s", "COFRE DORADO! %s + %s"), tt_mode_text(un[k], ue[k]), tt_mode_text(un[k2], ue[k2]));
        else if (k >= 0) snprintf(t, sizeof t, tt_mode_text("GOLDEN BOX! %s + HEALTH", "COFRE DORADO! %s + CURACION"), tt_mode_text(un[k], ue[k]));
        else { sv30_points += 400.0; snprintf(t, sizeof t, "%s", tt_mode_text("GOLDEN BOX! HEALTH + 400 POINTS", "COFRE DORADO! CURACION + 400 PUNTOS")); }
        vs_notice_post(t, 2800u, 1, 0xFF40C0FFu, 1); sv_sfx25(3);
    } else if (what == 3) {
        sv_heal(0, 200); sv_ammo(0, 40);   /* (sv_heal halves with the shop on: 200 = full) */
        vs_notice_post(tt_mode_text("BOX: FULL HEALTH AND ARROWS", "COFRE: VIDA Y FLECHAS LLENAS"), 2200u, 0, 0xFF40FF80u, 1);
    } else if (what == 0) {
        sv30_points += (double)(price / 2);   /* (F9T) half of what was paid: 300 at 600 */
        snprintf(t, sizeof t, tt_mode_text("EMPTY BOX! %d BACK", "COFRE VACIO! TE DEVUELVE %d"), price / 2);
        vs_notice_post(t, 2000u, 0, 0xFF3030FFu, 1);
    } else if (!sv_noloot()) {   /* a loot, at once (and an upgrade with none left lands here) */
        sv9_force = sv9_roll(); sv_loot(0, 1);
    } else {
        sv_heal(0, 200); sv_ammo(0, 40);   /* (sv_heal halves with the shop on: 200 = full) */
        vs_notice_post(tt_mode_text("BOX: FULL HEALTH AND ARROWS", "COFRE: VIDA Y FLECHAS LLENAS"), 2200u, 0, 0xFF40FF80u, 1);
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9C] box %d roll %d what %d points %.0f\n", sv9c_boxes, r, what, sv30_points);
}
/* (F9D) the blade, the loot carrier */
static int sv9l_on(void);   /* (F9L) the oil trap's row */
static int sv9d_rows(void) { return (sv_solo() ? 5 : 6) + (sv9c_on() ? 1 : 0) + (sv9d_on() ? 1 : 0) + (sv9l_on() ? 1 : 0); }
static int sv9d_issharp(void) { return sv9d_on() && sv30_row == (sv_solo() ? 6 : 7); }
static int sv9d_price(void) { return 1500 + 1000 * sv9d_sharp; }
static void sv9d_buy(void)
{
    char t[56]; int cost = sv9d_price();
    if (sv9d_sharp >= 3) { sv_msg(tt_mode_text("BLADE AT ITS BEST", "ARMA AL MAXIMO"), 1000u); return; }
    if (sv30_points < (double)cost) {
        snprintf(t, sizeof t, tt_mode_text("%d MORE POINTS NEEDED", "FALTAN %d PUNTOS"), cost - (int)sv30_points > 1 ? cost - (int)sv30_points : 1);
        sv_msg(t, 1200u); return;
    }
    sv30_points -= (double)cost; sv9d_sharp++;
    snprintf(t, sizeof t, tt_mode_text("BLADE SHARPENED %d/3: DAMAGE +%d%%", "ARMA AFILADA %d/3: DANO +%d%%"), sv9d_sharp, 30 * sv9d_sharp);
    vs_notice_post(t, 2400u, 1, 0xFF40C0FFu, 1); sv_sfx25(3);   /* (gold, ABGR) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9D] sharpen %d price %d points %.0f\n", sv9d_sharp, cost, sv30_points);
}
static void sv9d_text(void)
{
    if (sv9d_sharp >= 3) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - SHARPEN 3/3 MAX - ^v B", "PUNTOS %d - AFILAR 3/3 MAX - ^v B"), (int)sv30_points);
    else snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - SHARPEN %d/3 %d - ^v X B", "PUNTOS %d - AFILAR %d/3 %d - ^v X B"),
        (int)sv30_points, sv9d_sharp + 1, sv9d_price());
}
static void sv9d_frame(uint32_t now)
{
    static int wave = -1, plan, warned; static uint32_t tried;
    float x0, y0; sv26_enemy26 *s; uint32_t pick = 0; int n = 0;
    if (!sv9d_on() || !sv26_on() || vs_state != 0 || sv_over || sv_noloot()) { sv9d_car = 0; return; }
    if (wave != sv_wave) {
        wave = sv_wave; sv9d_car = 0; warned = 0; tried = 0;
        plan = sv_wave - sv_base >= 2 && sv_rand() % 100u < 40u;
    }
    if (sv9d_car) {
        if (!coop_va_ok(sv9d_car, 0x500u)) { sv9d_car = 0; return; }
        if (!sv26_active(sv9d_car)) {   /* (slain: sv9d_kill; else gone) */
            if (!sv9e_on()) { sv9d_car = 0; return; }
            if (!sv9e_gone) sv9e_gone = now | 1u;   /* (F9E) the kill may be counted a moment later */
            else if (now - sv9e_gone >= 2000u) { sv9d_car = 0; sv9e_gone = 0; }
            return;
        }
        sv9e_gone = 0;
        if (!warned && now - sv9d_car_t >= 30000u) {
            warned = 1;
            vs_notice_post(tt_mode_text("THE CARRIER: 10 S LEFT", "PORTADOR: QUEDAN 10 S"), 1400u, 0, 0xFF40A0FFu, 1);   /* (orange) */
        }
        if (now - sv9d_car_t >= 40000u) {
            if (getenv("TT_VS_OLDSV13E")) vs_notice_post(tt_mode_text("THE LOOT IS LOST", "EL BOTIN SE HA PERDIDO"), 1600u, 0, 0xFF3030FFu, 1);   /* (red) (SV13E: off, it changes nothing) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9D] carrier %08X lost wave %d\n", sv9d_car, sv_wave);
            sv9d_car = 0;
        }
        return;
    }
    if (!plan || sv_need <= 0 || (!sv_old24() && sv_boss_required)) return;
    if (sv_kills * 4 < sv_need || sv_need - sv_kills < 4) return;
    if (tried && now - tried < 1000u) return;
    tried = now | 1u;
    if (coop_first_char < 0x10000u) return;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4);
    for (s = sv26_enemies26; s; s = s->next) {
        float dx, dy, d2;
        if (!coop_va_ok(s->e, 0x500u) || !sv26_active(s->e) || s->e == sv_boss_e || sv10q_taken(s->e)) continue;   /* (F10Q) */
        dx = MEMF(s->e + 0xF0) - x0; dy = MEMF(s->e + 0xF4) - y0; d2 = dx * dx + dy * dy;
        if (d2 < 12.0f * 12.0f || d2 > 45.0f * 45.0f) continue;
        if (sv_rand() % (uint32_t)(++n) == 0u) pick = s->e;   /* (one of them at random) */
    }
    if (!pick) return;
    plan = 0; sv9d_car = pick; sv9d_car_t = now | 1u; sv9e_gone = 0;
    vs_notice_post(tt_mode_text("LOOT CARRIER! SLAY HIM IN 40 S", "PORTADOR DE BOTIN! MATALO EN 40 S"), 2600u, 1, 0xFF40C0FFu, 1);   /* (gold) */
#define FIN2_TOP (getenv("TT_VS_OLDFIN2") ? 20.0f : 96.0f)   /* (FIN2) world labels hide under the health swords strip */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9D] carrier %08X wave %d kills %d/%d\n", pick, sv_wave, sv_kills, sv_need);
}
static void sv9d_kill(uint32_t e, int who)
{
    char t[56]; int b = 250 + 20 * sv_wave;
    if (!sv9d_on() || !sv9d_car || e != sv9d_car) return;
    sv9d_car = 0; sv9d_carriers++;
    if (b > 700) b = 700;
    if (sv26_on() && sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("CARRIER SLAIN! +%d POINTS", "PORTADOR ABATIDO! +%d PUNTOS"), b); }
    else snprintf(t, sizeof t, "%s", tt_mode_text("CARRIER SLAIN!", "PORTADOR ABATIDO!"));
    vs_notice_post(t, 2000u, 0, 0xFF40FF80u, 1);   /* (green) */
    if (!sv_noloot()) { sv9_force = sv9_roll(); sv_loot(who, 1); }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9D] carrier %08X slain by P%d wave %d bonus %d\n", e, who + 1, sv_wave, b);
}
static void sv9d_draw(uint32_t tmpl)   /* "BOTIN" over the carrier, gold */
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el; float pm[5], kk, fx, fy; uint32_t c = sv9d_car, now = coop_now();
    if (!sv9d_on() || !c || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(c, 0x500u) || !sv26_active(c)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 50.0f && fx <= 590.0f && fy >= 30.0f && fy <= 460.0f)) return;
    if (fy < 96.0f && !getenv("TT_VS_OLDFIN2")) fy = 96.0f;   /* (FIN2) never over the health swords at the top */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(fx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(fy - 14.0f);
    MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 28u; MEM32(el + 0x20) = (now / 300u) & 1u ? 0xFF40C0FFu : 0xA040C0FFu;
    coop_el_text(el, tt_mode_text("LOOT", "BOTIN")); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9E) the elven relics */
#define SV9E_N 3
#define SV9E_LIFE 75000u
static struct { float p[3]; int taken; } sv9e_r[SV9E_N];
static int sv9e_got, sv9e_tries, sv9e_try_wave = -1; static unsigned sv9e_lv = ~0u;
static uint32_t sv9e_t, sv9e_try_t;
static int sv9e_up(int w)   /* one random upgrade for w: its index, or -1 */
{
    int pool[4], n = 0, k;
    if (sv_noup() || w < 0 || w > 1) return -1;
    for (k = 0; k < 4; k++) if (sv_up[w][k] < 3 && (k != SVU_QUICK || !sv_solo())) pool[n++] = k;
    if (!n) return -1;
    k = pool[sv_rand() % (uint32_t)n]; sv_up[w][k]++;
    if (k == SVU_ARCHER) sv_ammo_add(w, 10);
    return k;
}
static int sv9e_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, k, tries; float x0, y0, z0;
    if (coop_first_char < 0x10000u) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0); sv9e_n = 0;
    for (tries = 0; tries < 400 && sv9e_n < SV9E_N && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy; int ok = 1;
        if (d2 < 20.0f * 20.0f || d2 > 60.0f * 60.0f || fabsf(p[2] - z0) > 15.0f || !sv26_open_point(p)) continue;
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        for (k = 0; k < sv9e_n && ok; k++) { float ex = p[0] - sv9e_r[k].p[0], ey = p[1] - sv9e_r[k].p[1]; if (ex * ex + ey * ey < 15.0f * 15.0f) ok = 0; }
        if (!ok) continue;
        sv9e_r[sv9e_n].p[0] = p[0]; sv9e_r[sv9e_n].p[1] = p[1]; sv9e_r[sv9e_n].p[2] = p[2]; sv9e_r[sv9e_n].taken = 0; sv9e_n++;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9E] place: %d points, %d relics wave %d\n", n, sv9e_n, sv_wave);
    if (sv9e_n < 2) { sv9e_n = 0; return 0; }
    if (getenv("TT_VS_SVLOG")) for (k = 0; k < sv9e_n; k++) tt_dbg("[F9E] relic %d at %.1f %.1f %.1f\n", k, sv9e_r[k].p[0], sv9e_r[k].p[1], sv9e_r[k].p[2]);
    return 1;
}
static void sv9e_frame(uint32_t now)
{
    static const char *const un[4] = { "TOUGHER", "LIFE LEECH", "ARCHER", "QUICK REVIVER" };
    static const char *const ue[4] = { "RESISTENCIA", "ROBO DE VIDA", "ARQUERO", "REANIMACION RAPIDA" };
    int played = sv_wave - sv_base, i, w; char t[72];
    if (!sv9e_on() || !sv26_on() || vs_state != 0 || sv_over) { sv9e_n = 0; return; }
    if (sv9e_lv != coop_level_n) { sv9e_lv = coop_level_n; sv9e_n = 0; }
    if (sv9e_n > 0) {
        for (i = 0; i < sv9e_n; i++) {
            if (sv9e_r[i].taken) continue;
            for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
                uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
                if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
                dx = MEMF(a + 0xF0) - sv9e_r[i].p[0]; dy = MEMF(a + 0xF4) - sv9e_r[i].p[1]; dz = MEMF(a + 0xF8) - sv9e_r[i].p[2];
                if (dx * dx + dy * dy > 9.0f || dz * dz >= 16.0f) continue;
                sv9e_r[i].taken = 1; ++sv9e_got;
                if (getenv("TT_VS_SVLOG")) tt_dbg("[F9E] P%d took relic %d (%d/%d) at %u ms\n", w + 1, i, sv9e_got, sv9e_n, now - sv9e_t);
                if (sv9e_got < sv9e_n) {
                    if (sv9_pts_ok()) { sv9_bonus(100.0); snprintf(t, sizeof t, tt_mode_text("RELIC %d/%d  +100", "RELIQUIA %d/%d  +100"), sv9e_got, sv9e_n); }
                    else snprintf(t, sizeof t, tt_mode_text("RELIC %d/%d", "RELIQUIA %d/%d"), sv9e_got, sv9e_n);
                    vs_notice_post(t, 1400u, 0, 0xFFFFD060u, 1);   /* (pale blue, ABGR) */
                } else {
                    int k = sv9e_up(w), v;
                    for (v = 0; v < (sv_solo() ? 1 : 2); v++) if (!sv_dn(v)) sv_heal(v, 200);   /* (sv_heal halves with the shop on: 200 = full) */
                    if (sv9_pts_ok()) sv9_bonus(300.0);
                    if (k >= 0) snprintf(t, sizeof t, tt_mode_text("GALADRIEL'S BLESSING! %s", "BENDICION DE GALADRIEL! %s"), tt_mode_text(un[k], ue[k]));
                    else if (getenv("TT_VS_OLDSV13I")) snprintf(t, sizeof t, "%s", tt_mode_text("GALADRIEL'S BLESSING! HEALTH +300", "BENDICION DE GALADRIEL! VIDA +300"));
                    else snprintf(t, sizeof t, "%s", sv9_pts_ok() ? tt_mode_text("GALADRIEL'S BLESSING! HEALED +300", "BENDICION DE GALADRIEL! CURADOS +300")
                        : tt_mode_text("GALADRIEL'S BLESSING! HEALED", "BENDICION DE GALADRIEL! CURADOS"));   /* (SV13I) a full heal and 300 points, not "health +300" */
                    vs_notice_post(t, 3000u, 1, 0xFF40C0FFu, 1); sv_sfx25(3);   /* (gold) */
                    ++sv9e_done; sv9e_n = 0;
                    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9E] all relics, P%d upgrade %d wave %d\n", w + 1, k, sv_wave);
                    return;
                }
                break;
            }
        }
        if (now - sv9e_t >= SV9E_LIFE) {
            vs_notice_post(tt_mode_text("THE RELICS FADE AWAY", "LAS RELIQUIAS SE DESVANECEN"), 1800u, 0, 0xFF3030FFu, 1);   /* (red) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9E] relics lost %d/%d wave %d\n", sv9e_got, sv9e_n, sv_wave);
            sv9e_n = 0;
        }
        return;
    }
    if (played < 3 || played - sv9e_last < 5 || sv_need <= 0 || sv_kills >= sv_need || (!sv_old24() && sv_boss_required)) return;
    if (now - vs_round_t0 < 10000u) return;
    if (sv9e_try_wave != sv_wave) { sv9e_try_wave = sv_wave; sv9e_tries = 0; }
    if (sv9e_tries >= 3 || (sv9e_try_t && now - sv9e_try_t < 5000u)) return;
    sv9e_try_t = now | 1u; ++sv9e_tries;
    if (!sv9e_place()) return;
    sv9e_last = played; sv9e_got = 0; sv9e_t = now | 1u;
    snprintf(t, sizeof t, tt_mode_text("ELVEN RELICS! TAKE THE %d IN 75 S", "RELIQUIAS ELFICAS! COGE LAS %d EN 75 S"), sv9e_n);
    vs_notice_post(t, 2800u, 1, 0xFFFFD060u, 1);
}
static int sv9e_hud(char *t, int n, uint32_t now)   /* " - RELIQUIAS 1/3 52 S", never more than it wrote */
{
    int r; uint32_t el;
    if (n < 16 || !sv9e_on() || sv9e_n <= 0) return 0;
    el = now - sv9e_t;
    r = snprintf(t, (size_t)n, " - %s %d/%d %u S", tt_mode_text("RELICS", "RELIQUIAS"), sv9e_got, sv9e_n, el < SV9E_LIFE ? (SV9E_LIFE - el) / 1000u + 1u : 0u);
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static void sv9e_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t els; static int tried;
    uint32_t now = coop_now(), p1 = coop_first_char; float pm[5], kk; int i, m = 0; char t[24];
    if (!sv9e_on() || sv9e_n <= 0 || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    if (!tried) { tried = 1; els = xbox_ContiguousAlloc(SV9E_N * 0xDCu, 16u); }
    if (!els) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (i = 0; i < sv9e_n; i++) {
        float fx, fy, hx, hy, dx = sv9e_r[i].p[0] - MEMF(p1 + 0xF0), dy = sv9e_r[i].p[1] - MEMF(p1 + 0xF4); uint32_t el;
        if (sv9e_r[i].taken || dx * dx + dy * dy > 150.0f * 150.0f) continue;
        if (now - sv9e_t >= SV9E_LIFE - 15000u && ((now / 250u) & 1u)) continue;   /* (time running out) */
        if (!coop_project(sv9e_r[i].p[0], sv9e_r[i].p[1], sv9e_r[i].p[2] + 2.0f, &fx, &fy)) continue;
        if (!(fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f)) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        el = els + (uint32_t)m++ * 0xDCu;
        snprintf(t, sizeof t, tt_mode_text("RELIC %d", "RELIQUIA %d"), (int)sqrtf(dx * dx + dy * dy));
        coop_el_copy(el, tmpl);
        MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
        MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = 0xFFFFD060u;
        coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}
/* (F9F) the elites' traits */
static uint32_t sv9f_e[SV_MAXF], sv9f_hit_t[SV_MAXF], sv9f_reg_t[SV_MAXF];
static int sv10r_blk[SV_MAXF], sv10r_broke;   /* (F10R) the shield: blows blocked; shields broken */
#define SV10R_BLOCKS 6
static int sv9f_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9F"); }
static int sv9f_trait(uint32_t e)   /* 0 BLINDADO, 1 REGENERA, 2 FURIOSO, 3 ESCUDO (F10R); -1 none */
{
    int i;
    if (!sv9f_on() || e < 0x10000u || e == sv_boss_e || sv_wave < 4) return -1;
    i = sv_find(e);
    if (i < 0 || !sv_f[i].elite) return -1;
    return (int)(((((e >> 4) * 2654435761u) ^ ((unsigned)sv_wave * 40503u)) >> 13) % (getenv("TT_VS_OLDF10R") ? 3u : 4u));
}
static int32_t sv9f_hit(int i, uint32_t e, int32_t h, uint32_t now)   /* the health after the trait */
{
    int tr; int32_t mx, last;
    if (i < 0 || i >= SV_MAXF || h <= 0) return h;
    tr = sv9f_trait(e);
    if (tr < 0 || tr == 2) return h;
    last = sv_f[i].last_hp;
    if (sv9f_e[i] != e) { sv9f_e[i] = e; sv9f_hit_t[i] = sv9f_reg_t[i] = now | 1u; sv10r_blk[i] = 0; }
    mx = (int32_t)MEM32(e + 0x300);
    if (mx <= 0 || mx > 2000000000) return h;
    if (last > h) {   /* hit */
        sv9f_hit_t[i] = now | 1u;
        if (tr == 0 && !sv9_ira_until) {
            int32_t back = (int32_t)(((int64_t)(last - h) * 35) / 100);
            if (back > 0) {
                h = h + back > mx ? mx : h + back; MEM32(e + 0x2FC) = (uint32_t)h;
            }
        }
        if (tr == 3 && !sv9_ira_until && sv10r_blk[i] < SV10R_BLOCKS) {   /* (F10R) the shield: in front it holds */
            int who = coop_lastdmg_who(e); uint32_t a = who == 2 ? coop_p2 : coop_first_char;
            float fx = MEMF(e + 0x70), fy = MEMF(e + 0x74), dx, dy, fn, dn;
            if (a >= 0x10000u && coop_va_ok(a, 0x500u)) {
                dx = MEMF(a + 0xF0) - MEMF(e + 0xF0); dy = MEMF(a + 0xF4) - MEMF(e + 0xF4);
                fn = sqrtf(fx * fx + fy * fy); dn = sqrtf(dx * dx + dy * dy);
                if (fn > 0.5f && fn < 2.0f && dn > 0.01f && (fx * dx + fy * dy) / (fn * dn) > 0.2f) {
                    int32_t back = (int32_t)(((int64_t)(last - h) * 70) / 100);
                    if (back > 0) { h = h + back > mx ? mx : h + back; MEM32(e + 0x2FC) = (uint32_t)h; }
                    if (++sv10r_blk[i] >= SV10R_BLOCKS) {
                        ++sv10r_broke;
                        vs_notice_post(tt_mode_text("SHIELD BROKEN! STRIKE HIM NOW", "ESCUDO ROTO! AHORA, A POR EL"), 1000u, 0, 0xFF40FF80u, 1);   /* (green) */
                        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10R] shield of %08X broken by P%d wave %d\n", e, who == 2 ? 2 : 1, sv_wave);
                    }
                }
            }
        }
    } else if (tr == 1 && h < mx && now - sv9f_hit_t[i] >= 3000u && now - sv9f_reg_t[i] >= 1000u) {
        int32_t add = mx / 50; if (add < 1) add = 1;
        sv9f_reg_t[i] = now | 1u;
        h = h + add > mx ? mx : h + add; MEM32(e + 0x2FC) = (uint32_t)h;
    }
    return h;
}
static void sv9f_label(uint32_t e, int x, int y, int slot, uint32_t tmpl)   /* the trait's name over the bar */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els; static int tried;
    static const uint32_t col[4] = { 0xFFE0C0A0u, 0xFF40FF80u, 0xFF3030FFu, 0xFFFFC060u };   /* steel, green, red, sky blue (ABGR) */
    int i10r;
    int tr = sv9f_trait(e); uint32_t el;
    if (tr < 0 || slot < 0 || slot >= 6 || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!tried) { tried = 1; els = xbox_ContiguousAlloc(6u * 0xDCu, 16u); }
    if (!els) return;
    if (!(sv9f_told & (1 << tr))) {
        static const char *const en[4] = { "ARMORED ELITE: SOAKS BLOWS", "REGENERATING ELITE: KEEP HITTING", "FURIOUS ELITE: HITS HARDER", "SHIELDED ELITE: BREAK IT OR HIT FROM BEHIND" };
        static const char *const es[4] = { "ELITE BLINDADO: AGUANTA GOLPES", "ELITE QUE REGENERA: NO PARES DE PEGAR", "ELITE FURIOSO: PEGA MAS FUERTE", "ELITE CON ESCUDO: ROMPELO O PEGA POR DETRAS" };
        sv9f_told |= 1 << tr;
        vs_notice_post(tt_mode_text(en[tr], es[tr]), 2000u, 0, col[tr], 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9F] trait %d seen on %08X wave %d\n", tr, e, sv_wave);
    }
    el = els + (uint32_t)slot * 0xDCu;
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(x - 28); MEM32(el + 0xC) = (uint32_t)(y - 19);
    MEM32(el + 0x10) = 100u; MEM32(el + 0x14) = 18u; MEM32(el + 0x20) = col[tr];
    i10r = tr == 3 ? sv_find(e) : -1;
    if (i10r >= 0 && i10r < SV_MAXF && sv9f_e[i10r] == e && sv10r_blk[i10r] >= SV10R_BLOCKS) {   /* (F10R) broken */
        MEM32(el + 0x20) = 0xFF909090u; coop_el_text(el, tt_mode_text("NO SHIELD", "SIN ESCUDO"));
    } else {
        static const char *const en[4] = { "ARMORED", "REGEN", "FURIOUS", "SHIELD" };
        static const char *const es[4] = { "BLINDADO", "REGENERA", "FURIOSO", "ESCUDO" };
        coop_el_text(el, tt_mode_text(en[tr], es[tr]));
    }
    MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9G) the power point */
#define SV9G_LIFE 40000u
#define SV9G_GAP 8000u
static float sv9g_p[3];
static int sv9g_in[2], sv9g_wave = -1; static unsigned sv9g_lv = ~0u;
static uint32_t sv9g_t, sv9g_off_t, sv9g_heal_t, sv9g_pts;
static int sv9g_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9G"); }
static int sv9g_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, tries; float x0, y0, z0, px = sv9g_p[0], py = sv9g_p[1]; int had = sv9g_t != 0;
    if (coop_first_char < 0x10000u) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0);
    for (tries = 0; tries < 300 && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy;
        if (d2 < 15.0f * 15.0f || d2 > 45.0f * 45.0f || fabsf(p[2] - z0) > 12.0f || !sv26_open_point(p)) continue;
        if (had) { float ex = p[0] - px, ey = p[1] - py; if (ex * ex + ey * ey < 12.0f * 12.0f) continue; }   /* (somewhere else) */
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        sv9g_p[0] = p[0]; sv9g_p[1] = p[1]; sv9g_p[2] = p[2];
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9G] power point at %.1f %.1f %.1f (%.1f u) wave %d of %d spots\n", p[0], p[1], p[2], sqrtf(d2), sv_wave, n);
        return 1;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9G] no place: %d spots wave %d\n", n, sv_wave);
    return 0;
}
static void sv9g_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, any = 0;
    if (!sv9g_on() || !sv26_on() || vs_state != 0 || sv_over || sv_need <= 0 || sv_kills >= sv_need || played < 2 || sv9e_n > 0) {
        sv9g_up = 0; sv9g_in[0] = sv9g_in[1] = 0; return;
    }
    if (sv9g_lv != coop_level_n || sv9g_wave != sv_wave) { sv9g_lv = coop_level_n; sv9g_wave = sv_wave; sv9g_up = 0; sv9g_t = 0; sv9g_off_t = 0; }
    if (!sv9g_up) {
        if (now - vs_round_t0 < 15000u || (sv9g_off_t && now - sv9g_off_t < SV9G_GAP)) return;
        if (!sv9g_place()) { sv9g_off_t = now | 1u; return; }   /* (again in a while) */
        sv9g_up = 1; sv9g_t = now | 1u; sv9g_heal_t = now | 1u;
        if (!sv9g_told) {
            sv9g_told = 1;
            vs_notice_post(tt_mode_text("POWER POINT: STAND IN IT - HEALTH AND POINTS", "PUNTO DE PODER: QUEDATE DENTRO - VIDA Y PUNTOS"), 2600u, 0, 0xFFFF60C0u, 1);   /* (purple, ABGR) */
        } else vs_notice_post(tt_mode_text("THE POWER POINT MOVES", "EL PUNTO DE PODER SE MUEVE"), 1400u, 0, 0xFFFF60C0u, 1);
        return;
    }
    if (now - sv9g_t >= SV9G_LIFE) { sv9g_up = 0; sv9g_off_t = now | 1u; sv9g_in[0] = sv9g_in[1] = 0; return; }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        sv9g_in[w] = 0;
        if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - sv9g_p[0]; dy = MEMF(a + 0xF4) - sv9g_p[1]; dz = MEMF(a + 0xF8) - sv9g_p[2];
        if (dx * dx + dy * dy > 36.0f || dz * dz > 25.0f) continue;
        sv9g_in[w] = 1; any = 1;
    }
    if (!any) { sv9g_heal_t = now | 1u; return; }
    if (now - sv9g_heal_t >= 1000u) {
        sv9g_heal_t = now | 1u;
        for (w = 0; w < 2; w++) if (sv9g_in[w]) sv_heal(w, 3);
    }
}
static void sv9g_kill(int who)
{
    if (!sv9g_on() || !sv9g_up || who < 0 || who > 1 || !sv9g_in[who] || !sv9_pts_ok()) return;
    sv9_bonus(40.0); sv9g_pts += 40u; sv9g_sum += 40;
    if (getenv("TT_VS_SVLOG") && sv9g_pts % 400u == 0) tt_dbg("[F9G] power kills: %u points so far\n", sv9g_pts);
}
static int sv9g_hud(char *t, int n)   /* " - EN PODER", never more than it wrote */
{
    int r;
    if (n < 14 || !sv9g_on() || !sv9g_up || !(sv9g_in[0] || sv9g_in[1])) return 0;
    r = snprintf(t, (size_t)n, " - %s", tt_mode_text("POWER", "EN PODER"));
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static void sv9g_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, col; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv9g_on() || !sv9g_up || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = sv9g_p[0] - MEMF(p1 + 0xF0); dy = sv9g_p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 150.0f * 150.0f) return;
    if (now - sv9g_t >= SV9G_LIFE - 8000u && ((now / 250u) & 1u)) return;   /* (about to move) */
    if (!coop_project(sv9g_p[0], sv9g_p[1], sv9g_p[2] + 1.5f, &fx, &fy)) return;
    if (!(fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    if (sv9g_in[0]) { snprintf(t, sizeof t, "%s", tt_mode_text("POWER: IN", "PODER: DENTRO")); col = 0xFFFF90E0u; }
    else { snprintf(t, sizeof t, tt_mode_text("POWER %d", "PODER %d"), (int)sqrtf(dx * dx + dy * dy)); col = 0xFFFF60C0u; }
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = col;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9I) the nemesis */
static uint32_t sv9i_nem[2], sv9i_t[2]; static int sv9i_was[2]; static unsigned sv9i_lv = ~0u;
static int sv9i_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9I"); }
static uint32_t sv9i_who(uint32_t src)   /* a blow's maker among the orcs: an arrow's, its owner */
{
    if (src < 0x10000u || !coop_va_ok(src, 0x500u)) return 0;
    if (sv_find(src) >= 0) return src;
    src = MEM32(src + 0x11Cu);
    return src >= 0x10000u && coop_va_ok(src, 0x500u) && sv_find(src) >= 0 ? src : 0;
}
static void sv9i_frame(uint32_t now)
{
    int w;
    if (!sv9i_on() || !sv26_on() || vs_state != 0 || sv_over) { sv9i_nem[0] = sv9i_nem[1] = 0; sv9i_was[0] = sv9i_was[1] = 0; return; }
    if (sv9i_lv != coop_level_n) { sv9i_lv = coop_level_n; sv9i_nem[0] = sv9i_nem[1] = 0; sv9i_was[0] = sv9i_was[1] = 0; }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; int dn;
        if (a < 0x10000u || !coop_va_ok(a, 0x500u)) continue;
        dn = sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0;
        if (dn && !sv9i_was[w]) {
            uint32_t k = sv9i_who(MEM32(a + 0x4BCu));
            sv9i_nem[w] = k && k != sv_boss_e && sv_standing(k) ? k : 0; sv9i_t[w] = 0;
            if (sv9i_nem[w] && getenv("TT_VS_SVLOG")) tt_dbg("[F9I] P%d downed by %08X wave %d\n", w + 1, k, sv_wave);
        }
        sv9i_was[w] = dn;
        if (!sv9i_nem[w]) continue;
        if (!sv_standing(sv9i_nem[w])) { sv9i_nem[w] = 0; continue; }
        if (!dn && !sv9i_t[w]) {
            char t[48];
            sv9i_t[w] = now | 1u;
            if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("YOUR SLAYER IS MARKED: REVENGE!", "TU VERDUGO ESTA MARCADO: VENGATE!"));
            else snprintf(t, sizeof t, tt_mode_text("P%d: YOUR SLAYER IS MARKED!", "P%d: TU VERDUGO ESTA MARCADO!"), w + 1);
            vs_notice_post(t, 1800u, 0, 0xFF40A0FFu, 1);   /* (orange, ABGR) */
        } else if (sv9i_t[w] && now - sv9i_t[w] >= 45000u) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9I] P%d nemesis %08X unavenged\n", w + 1, sv9i_nem[w]);
            sv9i_nem[w] = 0;
        }
    }
}
static void sv9i_kill(uint32_t e, int who)
{
    char t[48];
    if (!sv9i_on() || who < 0 || who > 1 || !e || e != sv9i_nem[who] || !sv9i_t[who]) return;
    sv9i_nem[who] = 0; ++sv9i_rev;
    sv_heal(who, 50);   /* (halved with the shop on) */
    if (sv9_pts_ok()) { sv9_bonus(150.0); snprintf(t, sizeof t, "%s", tt_mode_text("REVENGE! +150", "VENGANZA! +150")); }
    else snprintf(t, sizeof t, "%s", tt_mode_text("REVENGE!", "VENGANZA!"));
    vs_notice_post(t, 1800u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9I] P%d revenge on %08X wave %d\n", who + 1, e, sv_wave);
}
static void sv9i_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t els; static int tried;
    uint32_t now = coop_now(); float pm[5], kk; int w, m = 0;
    if (!sv9i_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    if (!sv9i_nem[0] && !sv9i_nem[1]) return;
    if (!tried) { tried = 1; els = xbox_ContiguousAlloc(2u * 0xDCu, 16u); }
    if (!els) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    for (w = 0; w < 2; w++) {
        uint32_t c = sv9i_nem[w], el; float fx, fy, hx, hy;
        if (!c || !sv9i_t[w] || !coop_va_ok(c, 0x500u) || !sv_standing(c)) continue;
        if (w == 1 && c == sv9i_nem[0]) continue;   /* (one mark for both) */
        if (!coop_project(MEMF(c + 0xF0), MEMF(c + 0xF4), MEMF(c + 0xF8) + 7.5f, &fx, &fy)) continue;
        if (!(fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f)) continue;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        el = els + (uint32_t)m++ * 0xDCu;
        coop_el_copy(el, tmpl);
        MEM32(el + 8) = (uint32_t)(int32_t)(hx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 14.0f);
        MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = (now / 300u) & 1u ? 0xFF3030FFu : 0xA03030FFu;
        coop_el_text(el, tt_mode_text("REVENGE", "VENGANZA")); MEM8(el + 0x24) = 1; coop_el_draw(el);
    }
}
/* (F9J) an orc planted near a hero */
static uint32_t sv9j_e[SV_MAXF], sv9j_t[SV_MAXF], sv9j_blow_t[SV_MAXF], sv9j_moved_t, sv9j_tick; static float sv9j_x[SV_MAXF], sv9j_y[SV_MAXF];
static unsigned sv9j_n;
static int sv9j_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9J"); }
static void sv9j_blow(uint32_t be)
{
    int i;
    if (!sv9j_on() || be < 0x10000u) return;
    i = sv_find(be);
    if (i >= 0 && i < SV_MAXF && sv9j_e[i] == be) sv9j_blow_t[i] = coop_now() | 1u;
}
static void sv9j_frame(uint32_t now)
{
    int i, w;
    if (!sv9j_on() || vs_state != 0 || sv_over || now - sv9j_tick < 500u) return;
    sv9j_tick = now;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e, st; float ex, ey, bd = 1e9f, mx, my;
        if (sv9j_e[i] != e) { sv9j_e[i] = e; sv9j_t[i] = 0; sv9j_blow_t[i] = 0; }
        if (!sv_standing(e) || !coop_va_ok(e, 0x500u) || e == sv_boss_e || coop_is_lurtz(e)) { sv9j_t[i] = 0; continue; }
        st = MEM32(e + 0x408);
        if (st == 47u || st == 48u || st == 49u || st == 52u || (st >= 0xDu && st <= 0x14u)) { sv9j_t[i] = 0; continue; }   /* (down, falling, stalled) */
        ex = MEMF(e + 0xF0); ey = MEMF(e + 0xF4);
        for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
            uint32_t h = sv_hero(w); float dx, dy;
            if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w]) continue;
            dx = ex - MEMF(h + 0xF0); dy = ey - MEMF(h + 0xF4);
            if (dx * dx + dy * dy < bd) bd = dx * dx + dy * dy;
        }
        mx = ex - sv9j_x[i]; my = ey - sv9j_y[i];
        if (bd > 12.0f * 12.0f || !sv9j_t[i] || mx * mx + my * my > 1.5f * 1.5f || (sv9j_blow_t[i] && now - sv9j_blow_t[i] < 15000u)) {
            sv9j_x[i] = ex; sv9j_y[i] = ey;
            sv9j_t[i] = bd > 12.0f * 12.0f ? 0 : now | 1u;
            continue;
        }
        if (now - sv9j_t[i] < 15000u || (sv9j_moved_t && now - sv9j_moved_t < 2000u)) continue;
        {
            float p[3], dot; int visible = 1;
            if (!sv_spot25(p, 26.0f, 34.0f, 1, &visible, &dot) || visible || (sv_f4h_on() && sv_f4h_reach(p, 0) == 0)) {
                if (getenv("TT_VS_SVLOG") && now - sv9j_t[i] < 15600u) tt_dbg("[F9J] planted e %08X at %.1f u: no hidden ground yet\n", e, sqrtf(bd));
                continue;
            }
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9J] planted e %08X %.1f u from a hero 15 s (st %X z %.1f): moved to %.1f %.1f %.1f wave %d\n",
                e, sqrtf(bd), st, MEMF(e + 0xF8), p[0], p[1], p[2], sv_wave);
            sv_put(e, p); sv_chase25[i].e = 0; sv_f[i].far_t = 0;
            sv9j_t[i] = 0; sv9j_x[i] = p[0]; sv9j_y[i] = p[1]; sv9j_moved_t = now | 1u; ++sv9j_n;
        }
    }
}
/* (F9K) the eagles: an optional way out */
#define SV9K_LIFE 90000u
#define SV9K_HOLD 15000u
static float sv9k_p[3];
static int sv9k_up, sv9k_wave = -1, sv9k_in; static uint32_t sv9k_t, sv9k_held, sv9k_tick; static unsigned sv9k_lv = ~0u;
static int sv9k_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9K"); }
static void sv9k_wave_start(void) { if (getenv("TT_VS_OLDF9K2")) { sv9k_up = 0; sv9k_in = 0; sv9k_held = 0; sv9k_t = 0; } sv9k_wave = -1; }   /* (F9K2) up, they stay */
static int sv9k_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, tries; float x0, y0, z0;
    if (coop_first_char < 0x10000u) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0);
    for (tries = 0; tries < 400 && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy;
        if (d2 < 25.0f * 25.0f || d2 > 70.0f * 70.0f || fabsf(p[2] - z0) > 15.0f || !sv26_open_point(p)) continue;
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        sv9k_p[0] = p[0]; sv9k_p[1] = p[1]; sv9k_p[2] = p[2];
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9K] eagles at %.1f %.1f %.1f (%.1f u) wave %d\n", p[0], p[1], p[2], sqrtf(d2), sv_wave);
        return 1;
    }
    return 0;
}
static void sv9k_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, in = 0;
    if (!sv9k_on() || !sv26_on() || vs_state != 0 || sv_over || sv9k_done) { sv9k_in = 0; return; }
    if (sv9k_lv != coop_level_n) { sv9k_lv = coop_level_n; sv9k_up = 0; sv9k_wave = -1; }
    if (!sv9k_up) {
        if (sv9k_wave == sv_wave || played < 11 || sv_wave < sv9k_offer + 5 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need) return;
        if (now - vs_round_t0 < 15000u) return;
        sv9k_wave = sv_wave;   /* (one try a wave) */
        if (!sv9k_place()) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F9K] no place wave %d\n", sv_wave); return; }
        sv9k_up = 1; sv9k_t = now | 1u; sv9k_held = 0; sv9k_tick = now | 1u; sv9k_offer = sv_wave;
        vs_notice_post(tt_mode_text("THE EAGLES COME: EXFIL IF YOU WANT (15 S IN IT)", "LLEGAN LAS AGUILAS: EXTRACCION SI QUIERES"), 2800u, 1, 0xFF40C0FFu, 1);   /* (gold, ABGR) */
        return;
    }
    if (now - sv9k_t >= SV9K_LIFE) {
        sv9k_up = 0; sv9k_in = 0;
        vs_notice_post(tt_mode_text("THE EAGLES ARE GONE", "LAS AGUILAS SE VAN"), 1600u, 0, 0xFF40A0FFu, 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9K] eagles gone wave %d held %u ms\n", sv_wave, sv9k_held);
        return;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - sv9k_p[0]; dy = MEMF(a + 0xF4) - sv9k_p[1]; dz = MEMF(a + 0xF8) - sv9k_p[2];
        if (dx * dx + dy * dy <= 49.0f && dz * dz <= 36.0f) in = 1;
    }
    if (in && !sv9k_in) vs_notice_post(tt_mode_text("HOLD ON: THE EAGLES ARE LANDING", "AGUANTA: LAS AGUILAS BAJAN"), 1600u, 0, 0xFF40C0FFu, 1);
    if (in) { uint32_t dt = now - sv9k_tick; if (dt > 100u && !getenv("TT_VS_OLDF9K2")) dt = 100u; sv9k_held += dt; if (sv9k_held > SV9K_HOLD) sv9k_held = SV9K_HOLD; }   /* (F9K2) no jump */
    sv9k_tick = now | 1u; sv9k_in = in;
    if (sv9k_held >= SV9K_HOLD) {
        sv9k_done = 1; sv9k_up = 0;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9K] exfil done wave %d (%d cleared)\n", sv_wave, sv_cleared());
    }
}
static int sv9k_hud(char *t, int n, uint32_t now)   /* " - AGUILAS 62 S" / " - EXTRACCION 8 S" */
{
    int r; uint32_t left;
    if (n < 20 || !sv9k_on() || !sv9k_up) return 0;
    if (sv9k_in) r = snprintf(t, (size_t)n, tt_mode_text(" - EXFIL %u S", " - EXTRACCION %u S"), (SV9K_HOLD - sv9k_held) / 1000u + 1u);
    else { left = now - sv9k_t < SV9K_LIFE ? (SV9K_LIFE - (now - sv9k_t)) / 1000u + 1u : 0u; r = snprintf(t, (size_t)n, tt_mode_text(" - EAGLES %u S", " - AGUILAS %u S"), left); }
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static void sv9k_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv9k_on() || !sv9k_up || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    dx = sv9k_p[0] - MEMF(p1 + 0xF0); dy = sv9k_p[1] - MEMF(p1 + 0xF4);
    if (now - sv9k_t >= SV9K_LIFE - 15000u && !sv9k_in && ((now / 250u) & 1u)) return;   /* (about to go) */
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    if (!coop_project(sv9k_p[0], sv9k_p[1], sv9k_p[2] + 2.0f, &fx, &fy)) { hx = 320.0f; hy = 420.0f; }   /* (behind: at the bottom) */
    else {
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        hx = hx < 90.0f ? 90.0f : hx > 550.0f ? 550.0f : hx;   /* (off screen: at its edge) */
        hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    }
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    if (sv9k_in) snprintf(t, sizeof t, tt_mode_text("EXFIL %u", "EXTRACCION %u"), (SV9K_HOLD - sv9k_held) / 1000u + 1u);
    else snprintf(t, sizeof t, tt_mode_text("EAGLES %d", "AGUILAS %d"), (int)sqrtf(dx * dx + dy * dy));
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 75.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 150u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = sv9k_in ? 0xFF40FF80u : 0xFF40C0FFu;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9N) the Palantir's pact: more danger for more points, to the wave's end */
#define SV9N_LIFE 25000u
static float sv9n_p[3]; static int sv9n_up, sv9n_wave = -1; static uint32_t sv9n_t; static unsigned sv9n_lv = ~0u;
static int sv9n_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9N"); }
static int sv9n_live(void) { return sv9n_on() && sv9n_pact >= 0 && sv9n_pact == sv_wave && !sv_over && vs_state == 0; }
static float sv9n_foe_mult(void) { return sv9n_live() ? 1.35f : 1.0f; }
static double sv9n_pts_mult(void) { return sv9n_live() ? 2.0 : 1.0; }
static void sv9n_wave_start(void) { sv9n_up = 0; sv9n_wave = -1; sv9n_pact = -1; }
static int sv9n_heroes(void) { return sv_solo() ? 1 : 2; }
static int sv9n_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, tries; float x0, y0, z0;
    if (coop_first_char < 0x10000u || !coop_va_ok(coop_first_char, 0x500u)) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0);
    for (tries = 0; tries < 400 && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy;
        if (d2 < 12.0f * 12.0f || d2 > 35.0f * 35.0f || fabsf(p[2] - z0) > 10.0f || !sv26_open_point(p)) continue;
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        sv9n_p[0] = p[0]; sv9n_p[1] = p[1]; sv9n_p[2] = p[2];
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] palantir at %.1f %.1f %.1f (%.1f u) wave %d\n", p[0], p[1], p[2], sqrtf(d2), sv_wave);
        return 1;
    }
    return 0;
}
static void sv9n_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, nw = sv9n_heroes();
    if (!sv9n_on() || !sv26_on() || !sv9_pts_ok() || vs_state != 0 || sv_over) { sv9n_up = 0; return; }
    if (sv9n_lv != coop_level_n) { sv9n_lv = coop_level_n; sv9n_up = 0; sv9n_wave = -1; sv9n_pact = -1; }
    if (sv9n_pact == sv_wave) {   /* (the pact holds: a hero down breaks it) */
        for (w = 0; w < nw; w++) if (sv_dn(w) || vs_fell[w]) break;
        if (w < nw) {
            sv9n_pact = -1; ++sv9n_broken;
            vs_notice_post(tt_mode_text("THE PACT IS BROKEN", "EL PACTO SE ROMPE"), 2000u, 1, 0xFF3030FFu, 1);   /* (red, ABGR) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] pact broken wave %d (hero %d down)\n", sv_wave, w + 1);
        }
        return;
    }
    if (!sv9n_up) {
        if (sv9n_wave == sv_wave || played < 4 || sv_wave < sv9n_last + 3 || sv_boss_required || sv_need <= 0 || sv_kills * 2 >= sv_need) return;
        if (now - vs_round_t0 < 8000u || sv9k_up) return;   /* (not with the eagles) */
        if (svdir_hold(now)) return;   /* (F10G) */
        sv9n_wave = sv_wave;   /* (one try a wave) */
        if (svdir_full("palantir")) return;
        if (sv_rand() % 100u >= 40u) return;
        if (!sv9n_place()) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] no place wave %d\n", sv_wave); return; }
        sv9n_up = 1; sv9n_t = now | 1u; sv9n_last = sv_wave; svdir_mark(now);
        vs_notice_post(tt_mode_text("PALANTIR: TOUCH IT - X2 POINTS, TOUGHER ORCS", "PALANTIR: TOCALO - PUNTOS X2, ORCOS MAS DUROS"), 3000u, 1, 0xFFFF60C0u, 1);   /* (purple, ABGR) */
        return;
    }
    if (now - sv9n_t >= SV9N_LIFE) {
        sv9n_up = 0;
        vs_notice_post(tt_mode_text("THE PALANTIR GOES DARK", "EL PALANTIR SE APAGA"), 1400u, 0, 0xFFFF60C0u, 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] palantir gone wave %d\n", sv_wave);
        return;
    }
    for (w = 0; w < nw; w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - sv9n_p[0]; dy = MEMF(a + 0xF4) - sv9n_p[1]; dz = MEMF(a + 0xF8) - sv9n_p[2];
        if (dx * dx + dy * dy <= 3.5f * 3.5f && dz * dz <= 16.0f) break;
    }
    if (w < nw) {
        sv9n_up = 0; sv9n_pact = sv_wave;
        vs_notice_post(tt_mode_text("PACT SEALED: X2 POINTS, DON'T FALL", "PACTO SELLADO: PUNTOS X2, NO CAIGAS"), 2400u, 1, 0xFFFF60C0u, 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] pact sealed wave %d by hero %d after %u ms (%d/%d kills)\n", sv_wave, w + 1, now - sv9n_t, sv_kills, sv_need);
    }
}
static void sv9n_wave_done(void)
{
    char t[64]; int b, w, nw = sv9n_heroes();
    if (!sv9n_on() || sv9n_pact < 0 || sv9n_pact != sv_wave) { sv9n_pact = -1; return; }
    sv9n_pact = -1;
    for (w = 0; w < nw; w++) if (sv_dn(w) || vs_fell[w]) { ++sv9n_broken; return; }   /* (down on the very last blow) */
    b = 150 + 25 * (sv_wave - sv_base); if (b > 600) b = 600;
    sv9_bonus((double)b); ++sv9n_kept;
    snprintf(t, sizeof t, tt_mode_text("PACT KEPT! +%d POINTS", "PACTO CUMPLIDO! +%d PUNTOS"), b);
    vs_notice_post(t, 2400u, 1, 0xFFFF60C0u, 1);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9N] pact kept wave %d: +%d (kept %d broken %d)\n", sv_wave, b, sv9n_kept, sv9n_broken);
}
static int sv9n_hud(char *t, int n, uint32_t now)   /* " - PALANTIR 25" / " - PACTO" */
{
    int r;
    if (n < 16 || !sv9n_on()) return 0;
    if (sv9n_live()) r = snprintf(t, (size_t)n, "%s", tt_mode_text(" - PACT", " - PACTO"));
    else if (sv9n_up && now - sv9n_t < SV9N_LIFE) r = snprintf(t, (size_t)n, " - PALANTIR %u", (SV9N_LIFE - (now - sv9n_t)) / 1000u + 1u);
    else return 0;
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static void sv9n_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv9n_on() || !sv9n_up || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (now - sv9n_t >= SV9N_LIFE - 8000u && ((now / 250u) & 1u)) return;   /* (about to go) */
    dx = sv9n_p[0] - MEMF(p1 + 0xF0); dy = sv9n_p[1] - MEMF(p1 + 0xF4);
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    if (!coop_project(sv9n_p[0], sv9n_p[1], sv9n_p[2] + 1.5f, &fx, &fy)) { hx = 320.0f; hy = 420.0f; }   /* (behind: at the bottom) */
    else {
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        hx = hx < 90.0f ? 90.0f : hx > 550.0f ? 550.0f : hx;   /* (off screen: at its edge) */
        hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    }
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    snprintf(t, sizeof t, "PALANTIR %d", (int)sqrtf(dx * dx + dy * dy));
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 75.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 150u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = 0xFFFF60C0u;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9L) the oil trap */
#define SV9L_PRICE 700
#define SV9L_LIFE 30000u
static float sv9l_p[3]; static uint32_t sv9l_tick; static unsigned sv9l_lv = ~0u; static int sv9l_hits;
static int sv9l_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9L"); }
static int sv9l_istrap(void) { return sv9l_on() && sv30_row == sv9d_rows() - 1; }
static void sv9l_text(void)
{
    if (sv9l_until) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - OIL: ONE IS BURNING - ^v B", "PUNTOS %d - ACEITE: YA HAY UNO - ^v B"), (int)sv30_points);
    else snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - BOILING OIL %d - ^v X B", "PUNTOS %d - ACEITE HIRVIENDO %d - ^v X B"), (int)sv30_points, SV9L_PRICE);
}
static void sv9l_buy(void)
{
    if (sv9l_until) { sv_msg(tt_mode_text("THE OIL IS STILL BURNING", "EL ACEITE AUN ARDE"), 1000u); return; }
    if (sv30_points < (double)SV9L_PRICE) {
        char f[40]; snprintf(f, sizeof f, tt_mode_text("%d MORE POINTS NEEDED", "FALTAN %d PUNTOS"), SV9L_PRICE - (int)sv30_points > 1 ? SV9L_PRICE - (int)sv30_points : 1);
        sv_msg(f, 1200u); return;
    }
    if (!coop_va_ok(coop_first_char, 0x500u)) return;
    sv30_points -= (double)SV9L_PRICE; ++sv9l_n; sv9l_hits = 0;
    sv9l_p[0] = MEMF(coop_first_char + 0xF0); sv9l_p[1] = MEMF(coop_first_char + 0xF4); sv9l_p[2] = MEMF(coop_first_char + 0xF8);
    sv9l_until = (coop_now() + SV9L_LIFE) | 1u; sv9l_tick = coop_now(); sv9l_lv = coop_level_n;
    sv30_menu = 0;   /* (out of the shop: lure them in) */
    vs_notice_post(tt_mode_text("BOILING OIL: LURE THEM IN (30 S)", "ACEITE HIRVIENDO: ATRAELOS (30 S)"), 2200u, 1, 0xFF40A0FFu, 1);   /* (orange, ABGR) */
    sv_sfx25(3);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9L] oil at %.1f %.1f %.1f wave %d points left %.0f\n", sv9l_p[0], sv9l_p[1], sv9l_p[2], sv_wave, sv30_points);
}
static void sv9l_frame(uint32_t now)
{
    int i;
    if (!sv9l_until) return;
    if (!sv9l_on() || sv_over || sv9l_lv != coop_level_n || (int32_t)(now - sv9l_until) >= 0) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9L] oil over: %d burns\n", sv9l_hits);
        sv9l_until = 0; return;
    }
    if (vs_state != 0 || now - sv9l_tick < 250u) return;
    sv9l_tick = now;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e; float dx, dy, dz; int32_t h, mx, d;
        if (!sv_standing(e) || !coop_va_ok(e, 0x500u) || e == sv_boss_e) continue;
        dx = MEMF(e + 0xF0) - sv9l_p[0]; dy = MEMF(e + 0xF4) - sv9l_p[1]; dz = MEMF(e + 0xF8) - sv9l_p[2];
        if (dx * dx + dy * dy > 25.0f || dz * dz > 9.0f) continue;
        h = (int32_t)MEM32(e + 0x2FC); mx = (int32_t)MEM32(e + 0x300);
        if (h <= 1) continue;
        if (mx < h) mx = h;
        d = mx / 25; if (d < 1) d = 1;
        h = h - d < 1 ? 1 : h - d;
        MEM32(e + 0x2FC) = (uint32_t)h; sv_f[i].last_hp = h; ++sv9l_hits;
    }
}
/* (F9U) the Phial of Galadriel (Cold War's field upgrade): player 1's kills fill it, D-pad down spends it */
#define SV9U_FULL 100
static int sv9u_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9U"); }
static void sv9u_kill(int who, int el, int boss)
{
    int was = sv9u_charge, add;
    if (!sv9u_on() || who != 0 || sv9u_charge >= SV9U_FULL) return;
    add = boss ? 30 : el ? 10 : 4;
    sv9u_charge = sv9u_charge + add > SV9U_FULL ? SV9U_FULL : sv9u_charge + add;
    if (was < SV9U_FULL && sv9u_charge >= SV9U_FULL) {
        vs_notice_post(tt_mode_text("PHIAL READY: D-PAD DOWN", "FRASCO LISTO: CRUCETA ABAJO"), 2600u, 0, 0xFFFFF0C0u, 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9U] phial ready wave %d\n", sv_wave);
    }
}
static void sv9u_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; float px, py, pz; int i, hit = 0, slain = 0; char t[64];
    if (!sv9u_on() || !sv_on() || sv_over || vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0] || (int32_t)MEM32(p1 + 0x2FCu) <= 0) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 2u;   /* (D-pad down) */
    press = held & ~prev; prev = held;
    if (!press || sv30_menu) return;   /* (the shop's own down) */
    if (sv9u_charge < SV9U_FULL) {
        snprintf(t, sizeof t, tt_mode_text("PHIAL AT %d%%: KILL TO FILL IT", "FRASCO AL %d%%: MATA PARA LLENARLO"), sv9u_charge);
        vs_notice_post(t, 1100u, 0, 0xFF909090u, 1);
        return;
    }
    sv9u_charge = 0; ++sv9u_used;
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8);
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e, args[2]; float dx, dy, dz; int32_t mx, h, d;
        if (!sv_standing(e) || !coop_va_ok(e, 0x530u)) continue;
        dx = MEMF(e + 0xF0) - px; dy = MEMF(e + 0xF4) - py; dz = MEMF(e + 0xF8) - pz;
        if (dx * dx + dy * dy > 100.0f || dz * dz > 16.0f) continue;
        h = (int32_t)MEM32(e + 0x2FC); mx = (int32_t)MEM32(e + 0x300);
        if (h <= 0) continue;
        if (mx < h) mx = h;
        d = mx * (e == sv_boss_e ? 15 : 45) / 100; if (d < 1) d = 1;
        args[0] = (uint32_t)d; args[1] = 0;
        MEM32(e + 0x4BC) = p1; MEM8(e + 0x526) = 1; coop_lastdmg_note(e, 1);
        tt_gcall(0x00084220u, e, 2, args);
        ++hit; if ((int32_t)MEM32(e + 0x2FC) <= 0) ++slain;
    }
    sv_heal(0, 100);
    if (hit) snprintf(t, sizeof t, tt_mode_text("LIGHT OF EARENDIL! %d STRUCK", "LUZ DE EARENDIL! %d ALCANZADOS"), hit);
    else snprintf(t, sizeof t, "%s", tt_mode_text("LIGHT OF EARENDIL!", "LUZ DE EARENDIL!"));
    vs_big_next = 0xFFFFF0C0u; vs_say_big(t, 1800u); sv_msg_until = now + 1800u;
    sv_sfx25(3);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9U] phial spent wave %d hit %d slain_now %d used %d\n", sv_wave, hit, slain, sv9u_used);
}
/* (F9X) the Ents' elixirs (Black Ops' GobbleGum): one every 3 waves from the 4th, D-pad left drinks it */
static int sv9x_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9X"); }
static const char *sv9x_short(int k)
{
    return k == 0 ? tt_mode_text("ENT", "ENT") : k == 1 ? "LEMBAS" : k == 2 ? "MIRUVOR" : "";
}
static const char *sv9x_long(int k)
{
    return k == 0 ? tt_mode_text("ENT-DRAUGHT", "BEBIDA DE ENT") : k == 1 ? "LEMBAS" : k == 2 ? "MIRUVOR" : "";
}
static float sv9x_guard(int victim, float d)
{
    if (victim != 0 || !sv9x_on() || sv9x_kind != 0 || (int32_t)(sv9x_until - coop_now()) <= 0) return d;
    return d * 0.5f;
}
static void sv9x_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; int played = sv_wave - sv_base; char t[64];
    if (!sv9x_on() || !sv_on() || sv_over || vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    if (sv9x_kind >= 0 && (int32_t)(sv9x_until - now) <= 0) {   /* (worn off) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9X] %s over wave %d\n", sv9x_short(sv9x_kind), sv_wave);
        sv9x_kind = -1;
    }
    if (sv9x_kind == 1 && !coop_down[0] && !vs_fell[0] && now - sv9x_regen_t >= 1000u) { sv9x_regen_t = now; sv_heal(0, 3); }   /* (LEMBAS) */
    if (sv9x_gwave != sv_wave && played >= 4 && (played - 1) % 3 == 0 && now - vs_round_t0 >= 4000u) {
        sv9x_gwave = sv_wave;
        if (sv9x_have < 0) {
            sv9x_have = (int)(sv_rand() % 3u);
            snprintf(t, sizeof t, tt_mode_text("ELIXIR: %s - D-PAD LEFT", "ELIXIR: %s - CRUCETA IZQUIERDA"), sv9x_long(sv9x_have));
            vs_notice_post(t, 2800u, 0, 0xFF40FF80u, 1);   /* (green) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9X] elixir %s given wave %d\n", sv9x_short(sv9x_have), sv_wave);
        } else if (getenv("TT_VS_SVLOG")) tt_dbg("[F9X] elixir kept (one held) wave %d\n", sv_wave);
    }
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0] || (int32_t)MEM32(p1 + 0x2FCu) <= 0) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 4u;   /* (D-pad left) */
    press = held & ~prev; prev = held;
    if (!press || sv30_menu) return;
    if (sv9x_have < 0) {
        vs_notice_post(tt_mode_text("NO ELIXIR: ONE EVERY 3 WAVES", "SIN ELIXIR: UNO CADA 3 OLEADAS"), 1100u, 0, 0xFF909090u, 1);
        return;
    }
    sv9x_kind = sv9x_have; sv9x_have = -1; ++sv9x_used;
    sv9x_until = now + (sv9x_kind == 2 ? 20000u : 25000u); sv9x_regen_t = now;
    if (sv9x_kind == 1) sv_heal(0, getenv("TT_VS_OLDSV13F") ? 100 : 200);   /* (SV13F) CURADO = full, not 50 % */
    snprintf(t, sizeof t, sv9x_kind == 0 ? tt_mode_text("%s: HALF THE DAMAGE", "%s: MITAD DE DANO") : sv9x_kind == 1 ? tt_mode_text("%s: HEALED AND MENDING", "%s: CURADO Y SANANDO")
        : tt_mode_text("%s: BLOWS +50%%", "%s: GOLPES +50%%"), sv9x_long(sv9x_kind));
    vs_big_next = 0xFF40FF80u; vs_say_big(t, 1800u); sv_msg_until = now + 1800u;
    sv_sfx25(3);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9X] drank %s wave %d used %d\n", sv9x_short(sv9x_kind), sv_wave, sv9x_used);
}
/* (F9Y) the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd */
static int sv9y_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9Y"); }
static float sv9y_last(int victim, float d)
{
    uint32_t hh, now = coop_now(); int32_t hp;
    if (!sv9y_on() || victim < 0 || victim > 1 || !(d > 0.0f) || !sv_on() || sv_over || vs_state != 0) return d;
    if (sv9y_until[victim] && (int32_t)(sv9y_until[victim] - now) > 0) return 0.0f;   /* (its 3 s) */
    hh = victim ? coop_p2 : coop_first_char;
    if (hh < 0x10000u || !coop_va_ok(hh, 0x500u) || coop_down[victim] || vs_fell[victim]) return d;
    hp = (int32_t)MEM32(hh + 0x2FC);
    if (hp <= 1 || (int32_t)(d + 0.5f) < hp) return d;
    if (sv_wave - sv_base < 3 || sv_wave - sv9y_wave[victim] < 2) return d;
    sv9y_wave[victim] = sv_wave; sv9y_until[victim] = now + 3000u; sv9y_heal[victim] = 1; ++sv9y_n;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9Y] last breath P%d wave %d hp %d blow %.0f n %d\n", victim + 1, sv_wave, hp, d, sv9y_n);
    return (float)(hp - 1);
}
static void sv9y_frame(uint32_t now)
{
    int w; char t[64];
    if (!sv9y_on() || !sv_on() || sv_over || vs_state != 0) { sv9y_heal[0] = sv9y_heal[1] = 0; return; }
    if (!sv9y_told && sv_wave - sv_base >= 3 && now - vs_round_t0 >= 6000u) {
        sv9y_told = 1;
        vs_notice_post(tt_mode_text("LAST BREATH: SAVED FROM DEATH EVERY 2 WAVES", "ULTIMO ALIENTO: NO MUERES 1 VEZ CADA 2 OLEADAS"), 3000u, 0, 0xFFFFF0C0u, 1);
    }
    for (w = 0; w < 2; w++) {
        if (!sv9y_heal[w]) continue;
        sv9y_heal[w] = 0;
        sv_heal(w, 30);
        if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("LAST BREATH!", "ULTIMO ALIENTO!"));
        else snprintf(t, sizeof t, tt_mode_text("P%d: LAST BREATH!", "J%d: ULTIMO ALIENTO!"), w + 1);
        vs_big_next = 0xFFFFF0C0u; vs_say_big(t, 1600u); sv_msg_until = now + 1600u;
        sv_sfx25(3);
    }
}
/* (F9Z) where a blow came from: a red mark at the side of the screen, the orc out of sight */
static int sv9z_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9Z"); }
static int sv9z_edge(float ox, float oy, float px, float py, float rx, float ry, float *hx, float *hy, float *ahead)
{   /* the bearing of (px, py) from (ox, oy) as the camera faces, on an ellipse rx by ry round the screen's middle */
    uint32_t cm = MEM32(0x43B164u); float fx, fy, n, dx, dy, x, z;
    if (cm < 0x10000u || cm >= 0x88000000u) return 0;
    fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54);
    n = sqrtf(fx * fx + fy * fy); if (!(n > 1e-4f)) return 0;
    fx /= n; fy /= n;
    dx = px - ox; dy = py - oy;
    x = dx * fy - dy * fx; z = dx * fx + dy * fy;   /* (right as coop_project has it: forward x up) */
    if (getenv("TT_COOP_TAGFLIP")) x = -x;
    n = sqrtf(x * x + z * z); if (!(n > 1e-3f)) return 0;
    *hx = 320.0f + rx * x / n; *hy = 250.0f - ry * z / n;
    if (ahead) *ahead = z / n;
    return 1;
}
static void sv9z_note(uint32_t be, int victim, float d)
{
    uint32_t a;
    if (!sv9z_on() || victim < 0 || victim > 1 || !(d >= 0.5f) || !sv_on() || sv_over || vs_state != 0) return;
    a = sv9i_who(be);
    if (!a && be >= 0x10000u && coop_va_ok(be, 0x500u)) a = be;
    if (!a) return;
    sv9z_e[victim] = a; sv9z_p[victim][0] = MEMF(a + 0xF0); sv9z_p[victim][1] = MEMF(a + 0xF4); sv9z_p[victim][2] = MEMF(a + 0xF8);
    sv9z_t[victim] = coop_now() | 1u;
}
static void sv9z_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern int tt_split_marks_views(void);
    static uint32_t el[2];
    uint32_t now = coop_now(); int w;
    if (!sv9z_on() || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t h = w ? coop_p2 : coop_first_char, a = sv9z_e[w], age; float px, py, pz, fx, fy, hx, hy, fw = 0.0f; const char *t; char b[32];
        if (!sv9z_t[w]) continue;
        age = now - sv9z_t[w];
        if (age >= 1300u) { sv9z_t[w] = 0; continue; }
        if (age >= 900u && ((now / 100u) & 1u)) continue;   /* (going) */
        if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w]) continue;
        px = sv9z_p[w][0]; py = sv9z_p[w][1]; pz = sv9z_p[w][2];
        if (a && coop_va_ok(a, 0x500u) && sv_standing(a)) { px = MEMF(a + 0xF0); py = MEMF(a + 0xF4); pz = MEMF(a + 0xF8); }
        if (coop_project(px, py, pz + 1.5f, &fx, &fy) && fx >= 40.0f && fx <= 600.0f && fy >= 30.0f && fy <= 450.0f) continue;   /* (in sight) */
        if (!sv9z_edge(MEMF(h + 0xF0), MEMF(h + 0xF4), px, py, 190.0f, 140.0f, &hx, &hy, &fw)) continue;
        t = fw < -0.6f ? tt_mode_text("! BEHIND !", "! DETRAS !") : hx > 330.0f ? "! >>" : hx < 310.0f ? "<< !" : "!";
        if (!sv_solo()) { snprintf(b, sizeof b, tt_mode_text("P%d %s", "J%d %s"), w + 1, t); t = b; }
        if (!el[w]) el[w] = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el[w]) continue;
        coop_el_copy(el[w], tmpl);
        MEM32(el[w] + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el[w] + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
        MEM32(el[w] + 0x10) = 140u; MEM32(el[w] + 0x14) = 24u; MEM32(el[w] + 0x20) = 0xFF3030FFu;   /* (red) */
        coop_el_text(el[w], t); MEM8(el[w] + 0x24) = 1; coop_el_draw(el[w]);
    }
}
/* (F10A) Gondor's beacons: one a wave to light by standing at it; the seven lit, Gondor answers */
#define SV10A_ALL 7
#define SV10A_HOLD 4000u
static int sv10a_on(void) { return sv9g_on() && !getenv("TT_VS_OLDF10A"); }
static const char *sv10a_name(int k)
{
    static const char *const nm[SV10A_ALL] = { "AMON DIN", "EILENACH", "NARDOL", "ERELAS", "MIN-RIMMON", "CALENHAD", "HALIFIRIEN" };
    static char b[24];
    if (sv_evil()) { snprintf(b, sizeof b, tt_mode_text("WAR FIRE %d", "HOGUERA %d"), k + 1); return b; }
    return k >= 0 && k < SV10A_ALL ? nm[k] : "";
}
static int sv10a_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, tries; float x0, y0, z0;
    if (coop_first_char < 0x10000u) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0);
    for (tries = 0; tries < 300 && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy;
        if (d2 < 20.0f * 20.0f || d2 > 50.0f * 50.0f || fabsf(p[2] - z0) > 12.0f || !sv26_open_point(p)) continue;
        if (sv9g_up) { float ex = p[0] - sv9g_p[0], ey = p[1] - sv9g_p[1]; if (ex * ex + ey * ey < 12.0f * 12.0f) continue; }   /* (not on the power point) */
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        sv10a_p[0] = p[0]; sv10a_p[1] = p[1]; sv10a_p[2] = p[2];
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10A] beacon %d at %.1f %.1f %.1f (%.1f u) wave %d of %d spots\n", sv10a_lit + 1, p[0], p[1], p[2], sqrtf(d2), sv_wave, n);
        return 1;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10A] no place: %d spots wave %d\n", n, sv_wave);
    return 0;
}
static void sv10a_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, in = 0, i, hit = 0; char t[64];
    if (!sv10a_on() || !sv26_on() || vs_state != 0 || sv_over) { sv10a_up = 0; sv10a_ch = 0; return; }
    if (sv10a_wave != sv_wave) {
        if (sv10a_up && getenv("TT_VS_SVLOG")) tt_dbg("[F10A] beacon %d not lit, gone wave %d\n", sv10a_lit + 1, sv10a_wave);
        sv10a_wave = sv_wave; sv10a_up = 0; sv10a_ch = 0; sv10a_off_t = 0;
    }
    if (sv10a_lit >= SV10A_ALL || played < 2 || sv_need <= 0 || sv_kills >= sv_need) { sv10a_up = 0; sv10a_ch = 0; return; }
    if (!sv10a_up) {
        if (sv10a_gave == sv_wave || now - vs_round_t0 < 8000u || (sv10a_off_t && now - sv10a_off_t < 5000u)) return;
        if (!sv10a_place()) { sv10a_off_t = now | 1u; return; }
        sv10a_up = 1; sv10a_gave = sv_wave; sv10a_ch = 0;
        if (!sv10a_told) {
            sv10a_told = 1;
            vs_notice_post(sv_evil() ? tt_mode_text("WAR FIRES: STAND 4 S - 7 BRING MORDOR'S HELP", "HOGUERAS: QUEDATE 4 S - LAS 7 TRAEN A MORDOR")
                : tt_mode_text("BEACONS: STAND 4 S - 7 BRING GONDOR'S HELP", "ALMENARAS: QUEDATE 4 S - LAS 7 TRAEN A GONDOR"), 3200u, 0, 0xFF40A0FFu, 1);   /* (orange) */
        } else {
            snprintf(t, sizeof t, sv_evil() ? "%s (%d/7)" : tt_mode_text("A BEACON: %s (%d/7)", "UNA ALMENARA: %s (%d/7)"), sv10a_name(sv10a_lit), sv10a_lit);   /* (F10I) the name says HOGUERA */
            vs_notice_post(t, 1800u, 0, 0xFF40A0FFu, 1);
        }
        return;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        if (!coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - sv10a_p[0]; dy = MEMF(a + 0xF4) - sv10a_p[1]; dz = MEMF(a + 0xF8) - sv10a_p[2];
        if (dx * dx + dy * dy <= 12.25f && dz * dz <= 25.0f) in = 1;
    }
    if (!in) { sv10a_ch = 0; return; }
    if (!sv10a_ch) { sv10a_ch = now | 1u; return; }
    if (now - sv10a_ch < SV10A_HOLD) return;
    sv10a_up = 0; sv10a_ch = 0; ++sv10a_lit;
    if (sv9_pts_ok()) sv9_bonus(100.0 * (double)sv10a_lit);
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) if (!sv_dn(w) && !vs_fell[w]) sv_heal(w, sv10a_lit >= SV10A_ALL ? (getenv("TT_VS_OLDSV13F") ? 100 : 200) : 20);   /* (SV13F) all seven: CURADOS = full */
    if (sv10a_lit < SV10A_ALL) {
        snprintf(t, sizeof t, tt_mode_text("%s LIT! %d/7", "%s ENCENDIDA! %d/7"), sv10a_name(sv10a_lit - 1), sv10a_lit);
        vs_big_next = 0xFF40A0FFu; vs_say_big(t, 1800u); sv_msg_until = now + 1800u;
        sv_sfx25(3);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10A] beacon %d lit wave %d\n", sv10a_lit, sv_wave);
        return;
    }
    {   uint32_t h = coop_first_char;   /* (all seven: the foes near at half health, a life, 2000 points) */
        for (i = 0; h >= 0x10000u && i < sv_nf && i < SV_MAXF; i++) { uint32_t e = sv_f[i].e; float dx, dy; int32_t hp;
            if (!sv_standing(e) || e == sv_boss_e || !coop_va_ok(e, 0x500u)) continue;
            dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4);
            if (dx * dx + dy * dy > 1600.0f) continue;
            hp = (int32_t)MEM32(e + 0x2FC) / 2; if (hp < 1) hp = 1;
            MEM32(e + 0x2FC) = (uint32_t)hp; sv_f[i].last_hp = hp; hit++; }
    }
    if (!sv_old22() && sv_lives < 9) sv_lives++;
    if (sv9_pts_ok()) sv9_bonus(2000.0);
    vs_big_next = 0xFF40C0FFu; vs_say_big(sv_evil() ? tt_mode_text("MORDOR ANSWERS!", "MORDOR RESPONDE!") : tt_mode_text("GONDOR ANSWERS!", "GONDOR RESPONDE!"), 2400u); sv_msg_until = now + 2400u;
    vs_notice_post(tt_mode_text("HEALED, +1 LIFE, FOES NEAR AT HALF HEALTH", "CURADOS, +1 VIDA, ENEMIGOS CERCA A MEDIA VIDA"), 3000u, 0, 0xFF40FF80u, 1);   /* (green) */
    sv_sfx25(0);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10A] all seven lit wave %d foes halved %d lives %d\n", sv_wave, hit, sv_lives);
}
static void sv10a_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, col; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv10a_on() || !sv10a_up || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    dx = sv10a_p[0] - MEMF(p1 + 0xF0); dy = sv10a_p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 150.0f * 150.0f) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (sv10a_ch) { snprintf(t, sizeof t, tt_mode_text("LIGHTING %u%%", "ENCENDIENDO %u%%"), (now - sv10a_ch) * 100u / SV10A_HOLD); col = 0xFF40C0FFu; }   /* (gold) */
    else { snprintf(t, sizeof t, sv_evil() ? tt_mode_text("WAR FIRE %d", "HOGUERA %d") : tt_mode_text("BEACON %d", "ALMENARA %d"), (int)sqrtf(dx * dx + dy * dy)); col = 0xFF40A0FFu; }   /* (orange) */
    if (coop_project(sv10a_p[0], sv10a_p[1], sv10a_p[2] + 2.0f, &fx, &fy) && fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    } else if (!sv9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), sv10a_p[0], sv10a_p[1], 245.0f, 180.0f, &hx, &hy, NULL)) return;   /* (out of sight: at the edge, its way) */
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 80.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 160u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = col;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10J) the ballista of the Hornburg (Black Ops' turret): a war engine set near now and then; stand at it and it shoots
   where the camera looks (alone; two heroes: at the nearest orc), a bolt through up to three. The Shadow's side: a catapult */
#define SV10J_AMMO 12
#define SV10J_RATE 1300u
static int sv10j_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF10J"); }
static const char *sv10j_name(void)
{
    return sv_evil() ? tt_mode_text("CATAPULT", "CATAPULTA") : tt_mode_text("BALLISTA", "BALISTA");
}
static int sv10j_place(void)
{
    extern int tt_vs_spot_cands(float (*c)[3], int max, int good);
    static float c[768][3]; int n, tries; float x0, y0, z0;
    if (coop_first_char < 0x10000u) return 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4); z0 = MEMF(coop_first_char + 0xF8);
    n = tt_vs_spot_cands(c, 768, 0);
    for (tries = 0; tries < 300 && n > 0; tries++) {
        float *p = c[sv_rand() % (uint32_t)n]; float dx = p[0] - x0, dy = p[1] - y0, d2 = dx * dx + dy * dy;
        if (d2 < 10.0f * 10.0f || d2 > 28.0f * 28.0f || fabsf(p[2] - z0) > 8.0f || !sv26_open_point(p)) continue;
        if (sv9g_up) { float ex = p[0] - sv9g_p[0], ey = p[1] - sv9g_p[1]; if (ex * ex + ey * ey < 12.0f * 12.0f) continue; }   /* (not on the power point) */
        if (sv10a_up) { float ex = p[0] - sv10a_p[0], ey = p[1] - sv10a_p[1]; if (ex * ex + ey * ey < 12.0f * 12.0f) continue; }   /* (nor the beacon) */
        if (sv_f4h_on() && sv_f4h_reach(p, 0) == 0) continue;
        sv10j_p[0] = p[0]; sv10j_p[1] = p[1]; sv10j_p[2] = p[2];
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10J] engine at %.1f %.1f %.1f (%.1f u) wave %d of %d spots\n", p[0], p[1], p[2], sqrtf(d2), sv_wave, n);
        return 1;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10J] no place: %d spots wave %d\n", n, sv_wave);
    return 0;
}
static int sv10j_shoot(int w, uint32_t now)   /* one bolt from the engine: the orcs struck (0: none in its line, no bolt) */
{
    uint32_t hero = w ? coop_p2 : coop_first_char, cm; int i, k, nb = 0, hit = 0, slain = 0, best[3]; float bd[3], fx = 0.0f, fy = 0.0f, n;
    if (hero < 0x10000u) return 0;
    if (sv_solo() && w == 0 && (cm = MEM32(0x43B164u)) >= 0x10000u && cm < 0x88000000u) {   /* (where the camera looks) */
        fx = MEMF(cm + 0x40) - MEMF(cm + 0x50); fy = MEMF(cm + 0x44) - MEMF(cm + 0x54);
    } else {   /* (two heroes, two views: at the nearest orc in reach) */
        float b2 = 45.0f * 45.0f;
        for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
            uint32_t e = sv_f[i].e; float dx, dy, dz, d2;
            if (!sv_standing(e) || !coop_va_ok(e, 0x530u) || (int32_t)MEM32(e + 0x2FC) <= 0) continue;
            dx = MEMF(e + 0xF0) - sv10j_p[0]; dy = MEMF(e + 0xF4) - sv10j_p[1]; dz = MEMF(e + 0xF8) - sv10j_p[2];
            d2 = dx * dx + dy * dy;
            if (d2 < 4.0f || d2 > b2 || dz * dz > 64.0f) continue;
            b2 = d2; fx = dx; fy = dy;
        }
    }
    n = sqrtf(fx * fx + fy * fy); if (!(n > 1e-3f)) return 0;
    fx /= n; fy /= n;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e; float dx, dy, dz, al, pp;
        if (!sv_standing(e) || !coop_va_ok(e, 0x530u) || (int32_t)MEM32(e + 0x2FC) <= 0) continue;
        dx = MEMF(e + 0xF0) - sv10j_p[0]; dy = MEMF(e + 0xF4) - sv10j_p[1]; dz = MEMF(e + 0xF8) - sv10j_p[2];
        al = dx * fx + dy * fy;
        if (al < 1.5f || al > 45.0f || dz * dz > 64.0f) continue;
        pp = fabsf(dx * fy - dy * fx);
        if (pp > 2.0f + al * 0.03f) continue;   /* (a little wider far off) */
        if (nb < 3) { best[nb] = i; bd[nb] = al; ++nb; }
        else { int m = 0; for (k = 1; k < 3; k++) if (bd[k] > bd[m]) m = k; if (al < bd[m]) { best[m] = i; bd[m] = al; } }
    }
    for (k = 0; k < nb; k++) {
        int j = best[k]; uint32_t e = sv_f[j].e, args[2]; int32_t h = (int32_t)MEM32(e + 0x2FC), mx = (int32_t)MEM32(e + 0x300), d;
        if (h <= 0) continue;
        if (mx < h) mx = h;
        d = mx * (e == sv_boss_e ? 6 : sv_f[j].elite ? 25 : 40) / 100; if (d < 1) d = 1;
        args[0] = (uint32_t)d; args[1] = 0;
        MEM32(e + 0x4BC) = hero; MEM8(e + 0x526) = 1; coop_lastdmg_note(e, w + 1);
        tt_gcall(0x00084220u, e, 2, args);
        h = (int32_t)MEM32(e + 0x2FC);
        if (h > 0) sv_f[j].last_hp = h;   /* (no blade's extras on a bolt) */
        else ++slain;
        ++hit;
    }
    if (hit) {
        sv10j_hits += hit; sv10j_slain += slain; sv10j_tot += slain; sv10j_flash_t = now | 1u; sv10j_flash_n = hit;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10J] P%d bolt hit %d slain %d ammo %d wave %d\n", w + 1, hit, slain, sv10j_ammo - 1, sv_wave);
    }
    return hit;
}
static void sv10j_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, man = -1; char t[64];
    if (!sv10j_on() || !sv26_on() || vs_state != 0 || sv_over) { sv10j_up = 0; sv10j_on_t = 0; return; }
    if (sv10j_up && (sv10j_wave != sv_wave || sv_need <= 0 || sv_kills >= sv_need)) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10J] engine gone wave %d ammo %d slain %d\n", sv10j_wave, sv10j_ammo, sv10j_slain);
        sv10j_up = 0; sv10j_on_t = 0;
    }
    if (!sv10j_up) {
        if (played < 3 || sv_wave - sv10j_gave < 2 || sv_need <= 0 || sv_kills >= sv_need - 3 || now - vs_round_t0 < 10000u) return;
        if (sv10j_off_t && now - sv10j_off_t < 5000u) return;
        if (!sv10j_place()) { sv10j_off_t = now | 1u; return; }
        sv10j_up = 1; sv10j_gave = sv10j_wave = sv_wave; sv10j_ammo = SV10J_AMMO; sv10j_on_t = 0; sv10j_off_t = 0;
        sv10j_hits = 0; sv10j_slain = 0; sv10j_flash_t = 0; ++sv10j_n;
        if (!sv10j_told) {
            sv10j_told = 1;
            snprintf(t, sizeof t, sv_solo() ? tt_mode_text("%s: STAND AT IT, AIM WITH THE CAMERA", "%s: SUBETE Y APUNTA CON LA CAMARA")
                : tt_mode_text("%s: STAND AT IT, IT SHOOTS", "%s: SUBETE Y DISPARA SOLA"), sv10j_name());
            vs_notice_post(t, 3000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
        } else {
            snprintf(t, sizeof t, tt_mode_text("A %s NEAR: %d SHOTS", "UNA %s CERCA: %d DISPAROS"), sv10j_name(), SV10J_AMMO);
            vs_notice_post(t, 1800u, 0, 0xFF40E0FFu, 1);
        }
        return;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2) && man < 0; w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        if (a < 0x10000u || !coop_va_ok(a, 0x500u) || sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - sv10j_p[0]; dy = MEMF(a + 0xF4) - sv10j_p[1]; dz = MEMF(a + 0xF8) - sv10j_p[2];
        if (dx * dx + dy * dy <= 12.25f && dz * dz <= 25.0f) man = w;
    }
    if (man < 0) { sv10j_on_t = 0; return; }
    if (!sv10j_on_t) { sv10j_on_t = now | 1u; sv10j_shot_t = now - SV10J_RATE + 500u; return; }   /* (the first bolt in 0.5 s) */
    if (now - sv10j_shot_t < SV10J_RATE) return;
    if (!sv10j_shoot(man, now)) return;   /* (nothing in its line: no bolt spent) */
    sv10j_shot_t = now; --sv10j_ammo;
    if (sv10j_ammo <= 0) {
        sv10j_up = 0; sv10j_on_t = 0;
        snprintf(t, sizeof t, tt_mode_text("%s SPENT: %d SLAIN", "%s SIN DISPAROS: %d ABATIDOS"), sv10j_name(), sv10j_slain);
        vs_notice_post(t, 1800u, 0, 0xFF40FF80u, 1);   /* (green) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10J] engine spent wave %d hits %d slain %d run %d\n", sv_wave, sv10j_hits, sv10j_slain, sv10j_tot);
    }
}
static void sv10j_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, col; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv10j_on() || !sv10j_up || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u)) return;
    dx = sv10j_p[0] - MEMF(p1 + 0xF0); dy = sv10j_p[1] - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 80.0f * 80.0f) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (sv10j_flash_t && now - sv10j_flash_t < 700u) { snprintf(t, sizeof t, tt_mode_text("HIT x%d!", "ZAS x%d!"), sv10j_flash_n); col = 0xFF40FF80u; }   /* (green) */
    else if (sv10j_on_t) { snprintf(t, sizeof t, sv_solo() ? tt_mode_text("AIM - %d LEFT", "APUNTA - QUEDAN %d") : tt_mode_text("FIRING - %d LEFT", "DISPARA - QUEDAN %d"), sv10j_ammo); col = 0xFF40C0FFu; }   /* (gold) */
    else { snprintf(t, sizeof t, "%s %d", sv10j_name(), sv10j_ammo); col = 0xFF40E0FFu; }   /* (yellow) */
    if (coop_project(sv10j_p[0], sv10j_p[1], sv10j_p[2] + 2.5f, &fx, &fy) && fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    } else if (!sv9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), sv10j_p[0], sv10j_p[1], 245.0f, 180.0f, &hx, &hy, NULL)) return;   /* (out of sight: at the edge, its way) */
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 80.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 160u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = col;
    if (!getenv("TT_VS_OLDREV4O")) { MEM32(el + 8) = (uint32_t)(int32_t)(hx - 110.0f); MEM32(el + 0x10) = 220u; }   /* (REV4O) its number did not fit 160 */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10L) the horn blower (Battlefront's officer, Black Ops' warned threat): an orc with a war horn and his seconds over him;
   alive 20 s, he sounds it and the orcs hit 30 % harder for 15 s. Kill him first */
#define SV10L_FUSE 20000u
#define SV10L_RAGE 15000u
static int sv10l_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF10L"); }
static float sv10l_foe_mult(void)
{
    if (!sv10l_until || !sv10l_on() || (int32_t)(coop_now() - sv10l_until) >= 0) return 1.0f;
    return 1.3f;
}
static void sv10l_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    int played = sv_wave - sv_base, k, start; float x0, y0;
    if (!sv10l_on() || vs_state != 0 || sv_over) { sv10l_e = 0; sv10l_until = 0; return; }
    if (sv10l_until && (int32_t)(now - sv10l_until) >= 0) {
        sv10l_until = 0;
        vs_notice_post(tt_mode_text("THE HORN FADES", "EL CUERNO CALLA"), 1000u, 0, 0xFF909090u, 1);   /* (grey) */
    }
    if (sv10l_e) {
        if (sv10l_wave != sv_wave || sv_find(sv10l_e) < 0 || !sv_standing(sv10l_e) || !coop_va_ok(sv10l_e, 0x500u)) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] blower %08X gone (not slain by a hero) wave %d\n", sv10l_e, sv_wave);
            sv10l_e = 0; return;
        }
        if (now - sv10l_t0 < SV10L_FUSE) return;
        sv10l_e = 0; ++sv10l_blown; sv10l_until = (now + SV10L_RAGE) | 1u;
        vs_big_next = 0xFF3030FFu;   /* (red) */
        vs_say_big(tt_mode_text("THE HORN SOUNDS! 15 S: THEY HIT HARDER", "SUENA EL CUERNO! 15 S: PEGAN MAS FUERTE"), 2200u); sv_msg_until = now + 2200u;
        sv_sfx25(1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] horn sounded wave %d blown %d\n", sv_wave, sv10l_blown);
        return;
    }
    if (sv10l_wave == sv_wave || sv10l_until || played < 4 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need - 5) return;
    if (now - vs_round_t0 < 15000u || coop_first_char < 0x10000u || !coop_va_ok(coop_first_char, 0x500u)) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    sv10l_wave = sv_wave;   /* (one try a wave) */
    if (svdir_full("horn")) return;
    if (sv_rand() % 100u >= 45u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] no horn wave %d\n", sv_wave); return; }
    start = sv_nf > 0 ? (int)(sv_rand() % (uint32_t)sv_nf) : 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4);
    for (k = 0; k < sv_nf && k < SV_MAXF; k++) {
        int i2 = (start + k) % sv_nf; uint32_t e = sv_f[i2].e; float dx, dy, d2;
        if (i2 >= SV_MAXF || e == sv_boss_e || e == sv9m_e || e == sv9w_e || e == sv10d_e || sv10q_taken(e) || sv_f[i2].elite) continue;   /* (F10Q) */
        if (!sv_standing(e) || !coop_va_ok(e, 0x500u) || coop_is_lurtz(e)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; d2 = dx * dx + dy * dy;
        if (d2 < 18.0f * 18.0f || d2 > 40.0f * 40.0f) continue;
        sv10l_e = e; sv10l_t0 = now; ++sv10l_n; svdir_mark(now);
        vs_notice_post(tt_mode_text("HORN BLOWER: KILL HIM BEFORE HE SOUNDS IT!", "CORNETA: MATALO ANTES DE QUE TOQUE!"), 2400u, 1, 0xFF40A0FFu, 1);   /* (orange) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] blower %08X at %.1f u wave %d n %d\n", e, sqrtf(d2), sv_wave, sv10l_n);
        return;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] no orc for the horn wave %d\n", sv_wave);
}
static void sv10l_kill(uint32_t e, int who)
{
    char t[48]; int b = 150 + 15 * (sv_wave - sv_base);
    if (!sv10l_on() || !e || e != sv10l_e) return;
    sv10l_e = 0; ++sv10l_slain;
    if (b > 500) b = 500;
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("HORN SILENCED! +%d", "CORNETA ACALLADO! +%d"), b); }
    else snprintf(t, sizeof t, "%s", tt_mode_text("HORN SILENCED!", "CORNETA ACALLADO!"));
    vs_notice_post(t, 1600u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10L] P%d slew the blower %08X wave %d after %u ms\n", who + 1, e, sv_wave, coop_now() - sv10l_t0);
}
static void sv10l_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t e = sv10l_e, now = coop_now(), left; float pm[5], kk, fx, fy, hx, hy; char t[32];
    if (!sv10l_on() || !e || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(e, 0x500u) || !sv_standing(e)) return;
    left = now - sv10l_t0 < SV10L_FUSE ? (SV10L_FUSE - (now - sv10l_t0) + 999u) / 1000u : 0u;
    if (left <= 5u && ((now / 200u) & 1u)) return;   /* (about to sound) */
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 4.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx;   /* (off screen: at its edge) */
    hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    snprintf(t, sizeof t, tt_mode_text("HORN %u", "CORNETA %u"), left);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 30.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = 0xFF40A0FFu;   /* (orange) */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10N) the enemy volleys (CQ10F's catapults here): three, each told 3 s ahead on a hero's ground; keep moving, or lure
   the orcs in -- it hurts them too, but never slays them */
#define SV10N_R 7.0f
#define SV10N_WARN 3000u
static int sv10n_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF10N"); }
static uint32_t sv10n_hero(int w) { return w ? coop_p2 : coop_first_char; }
static int sv10n_aim(uint32_t now)   /* the next volley at its hero, give or take 2.5 u; 0: he is gone */
{
    uint32_t h = sv10n_hero(sv10n_who), r = sv_rand();
    if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[sv10n_who] || vs_fell[sv10n_who] || (int32_t)MEM32(h + 0x2FC) <= 0) return 0;
    sv10n_p[0] = MEMF(h + 0xF0) + ((float)(r % 1000u) / 500.0f - 1.0f) * 2.5f;
    sv10n_p[1] = MEMF(h + 0xF4) + ((float)((r >> 10) % 1000u) / 500.0f - 1.0f) * 2.5f;
    sv10n_p[2] = MEMF(h + 0xF8);
    sv10n_t = (now + SV10N_WARN) | 1u;
    return 1;
}
static void sv10n_land(void)
{
    int i, w, me = 0, orcs = 0; char t[48];
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t h = sv10n_hero(w); float dx, dy, dz; int32_t mx, hp, d;
        if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w]) continue;
        dx = MEMF(h + 0xF0) - sv10n_p[0]; dy = MEMF(h + 0xF4) - sv10n_p[1]; dz = MEMF(h + 0xF8) - sv10n_p[2];
        if (dx * dx + dy * dy > SV10N_R * SV10N_R || dz * dz > 36.0f) continue;
        mx = (int32_t)MEM32(h + 0x300); hp = (int32_t)MEM32(h + 0x2FC);
        if (mx <= 0 || mx > 100000 || hp <= 1) continue;
        d = mx / 5; if (d < 1) d = 1; if (hp - d < 1) d = hp - 1;
        MEM32(h + 0x2FC) = (uint32_t)(hp - d); me |= 1 << w; ++sv10n_hits;
    }
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e; float dx, dy, dz; int32_t mx, hp, d;
        if (e == sv_boss_e || !sv_standing(e) || !coop_va_ok(e, 0x530u)) continue;
        dx = MEMF(e + 0xF0) - sv10n_p[0]; dy = MEMF(e + 0xF4) - sv10n_p[1]; dz = MEMF(e + 0xF8) - sv10n_p[2];
        if (dx * dx + dy * dy > SV10N_R * SV10N_R || dz * dz > 36.0f) continue;
        mx = (int32_t)MEM32(e + 0x300); hp = (int32_t)MEM32(e + 0x2FC);
        if (mx <= 0 || mx > 100000 || hp <= 1) continue;
        d = mx * 2 / 5; if (d < 1) d = 1; if (hp - d < 1) d = hp - 1;
        MEM32(e + 0x2FC) = (uint32_t)(hp - d); sv_f[i].last_hp = hp - d; ++orcs;
    }
    sv10n_orcs += orcs;
    if (me) vs_notice_post(tt_mode_text("A VOLLEY HIT YOU!", "TE HA DADO UNA ANDANADA!"), 1100u, 0, 0xFF3030FFu, 1);   /* (red) */
    else if (orcs) {
        snprintf(t, sizeof t, tt_mode_text("THE VOLLEY: %d ORCS HURT", "LA ANDANADA: %d ORCOS HERIDOS"), orcs);
        vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10N] volley %d at P%d wave %d heroes %d orcs %d\n", sv10n_k + 1, sv10n_who + 1, sv_wave, me, orcs);
}
static void sv10n_frame(uint32_t now)
{
    int played = sv_wave - sv_base;
    if (!sv10n_on() || vs_state != 0 || sv_over) { sv10n_live = 0; return; }
    if (sv10n_live) {
        if (sv10n_wave != sv_wave) { sv10n_live = 0; return; }
        if ((int32_t)(now - sv10n_t) < 0) return;   /* (in the air) */
        sv10n_land();
        if (++sv10n_k >= 3 || !sv10n_aim(now)) sv10n_live = 0;
        return;
    }
    if (sv10n_wave == sv_wave || played < 3 || sv_need <= 0 || sv_kills >= sv_need - 3 || now - vs_round_t0 < 20000u) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    sv10n_wave = sv_wave;   /* (one try a wave) */
    if (svdir_full("volleys")) return;
    if (sv_rand() % 100u >= 40u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F10N] no volleys wave %d\n", sv_wave); return; }
    sv10n_who = !sv_solo() && coop_p2 >= 0x10000u && (sv_rand() & 1u) ? 1 : 0;
    sv10n_k = 0;
    if (!sv10n_aim(now)) { sv10n_who = !sv10n_who; if (sv_solo() || !sv10n_aim(now)) return; }
    sv10n_live = 1; ++sv10n_n; svdir_mark(now);
    vs_notice_post(sv_evil() ? tt_mode_text("ROHAN ARCHERS! KEEP MOVING!", "ARQUEROS DE ROHAN! NO TE QUEDES QUIETO!")
        : tt_mode_text("URUK CROSSBOWS! KEEP MOVING!", "BALLESTAS URUK! NO TE QUEDES QUIETO!"), 2400u, 1, 0xFF3030FFu, 1);   /* (red) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10N] volleys %d at P%d wave %d\n", sv10n_n, sv10n_who + 1, sv_wave);
}
static void sv10n_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), left, p1 = coop_first_char; float pm[5], kk, fx, fy, dx, dy; char t[32];
    if (!sv10n_on() || !sv10n_live || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || (int32_t)(now - sv10n_t) >= 0) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(sv10n_p[0], sv10n_p[1], sv10n_p[2] + 0.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    fx = 320.0f + (fx - 320.0f) * kk; fy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(fx >= 40.0f && fx <= 600.0f && fy >= FIN2_TOP && fy <= 450.0f)) return;
    left = (sv10n_t - now) / 1000u + 1u;
    dx = p1 >= 0x10000u ? MEMF(p1 + 0xF0) - sv10n_p[0] : 99.0f; dy = p1 >= 0x10000u ? MEMF(p1 + 0xF4) - sv10n_p[1] : 99.0f;
    if (dx * dx + dy * dy <= SV10N_R * SV10N_R) snprintf(t, sizeof t, tt_mode_text("GET CLEAR! %u", "APARTATE! %u"), left);
    else snprintf(t, sizeof t, tt_mode_text("VOLLEY %u", "ANDANADA %u"), left);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(fx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(fy - 12.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = (now / 150u) & 1u ? 0xFF3030FFu : 0xFF40A0FFu;   /* (red and orange, quick) */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10S) on the edge (Black Ops' clutch): a hero at 20 % or less who climbs back over half or slays 3 orcs within
   20 s, without falling, earns points; and a warning when 4 orcs close round him */
#define SV10S_WIN 20000u
static int sv10s_st[2], sv10s_k0[2], sv10s_paid[2] = { -1, -1 }, sv10s_rw = -1, sv10s_rn;
static uint32_t sv10s_t[2], sv10s_rt[2], sv10s_scan;
static int sv10s_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF10S"); }
static void sv10s_pay(int w, uint32_t now, int why)
{
    char t[48]; int played = sv_wave - sv_base, b = 150 + 15 * (played > 0 ? played : 0);
    if (b > 450) b = 450;
    sv10s_st[w] = 2; sv10s_paid[w] = sv_wave; ++sv10s_n;
    if (sv9_pts_ok()) {
        sv9_bonus((double)b);
        if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("CLOSE CALL! +%d", "POR LOS PELOS! +%d"), b);
        else snprintf(t, sizeof t, tt_mode_text("P%d CLOSE CALL! +%d", "P%d POR LOS PELOS! +%d"), w + 1, b);
    } else if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("CLOSE CALL!", "POR LOS PELOS!"));
    else snprintf(t, sizeof t, tt_mode_text("P%d CLOSE CALL!", "P%d POR LOS PELOS!"), w + 1);
    vs_notice_post(t, 1500u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10S] P%d close call (%s) after %u ms wave %d n %d\n", w + 1, why ? "kills" : "health", now - sv10s_t[w], sv_wave, sv10s_n);
}
static void sv10s_frame(uint32_t now)
{
    int w;
    if (!sv10s_on() || vs_state != 0 || sv_over) { sv10s_st[0] = sv10s_st[1] = 0; return; }
    if (sv10s_rw != sv_wave) { sv10s_rw = sv_wave; sv10s_rn = 0; }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t h = w ? coop_p2 : coop_first_char; int32_t hp, mx;
        if (h < 0x10000u || !coop_va_ok(h, 0x500u)) { sv10s_st[w] = 0; continue; }
        if (coop_down[w] || vs_fell[w]) { if (sv10s_st[w] == 1 && getenv("TT_VS_SVLOG")) tt_dbg("[F10S] P%d fell on the edge wave %d\n", w + 1, sv_wave); sv10s_st[w] = 2; continue; }
        hp = (int32_t)MEM32(h + 0x2FC); mx = (int32_t)MEM32(h + 0x300);
        if (hp <= 0 || mx <= 0 || mx > 100000) continue;
        if (sv10s_st[w] == 2) { if (hp * 5 > mx * 2) sv10s_st[w] = 0; continue; }   /* (spent: ready again over 40 %) */
        if (sv10s_st[w] == 0) {
            if (hp * 5 <= mx && sv10s_paid[w] != sv_wave && now - vs_round_t0 > 3000u) { sv10s_st[w] = 1; sv10s_t[w] = now; sv10s_k0[w] = sv_pk[w]; }
            continue;
        }
        if (now - sv10s_t[w] > SV10S_WIN) { sv10s_st[w] = 2; continue; }
        if (hp * 2 >= mx) sv10s_pay(w, now, 0);
        else if (sv_pk[w] - sv10s_k0[w] >= 3) sv10s_pay(w, now, 1);
    }
    if ((int32_t)(now - sv10s_scan) < 0 || sv10s_rn >= 2 || now - vs_round_t0 < 5000u) return;
    sv10s_scan = now + 400u;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t h = w ? coop_p2 : coop_first_char; int i, n = 0; float x0, y0, z0; char t[48];
        if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w]) continue;
        if (sv10s_rt[w] && now - sv10s_rt[w] < 25000u) continue;
        x0 = MEMF(h + 0xF0); y0 = MEMF(h + 0xF4); z0 = MEMF(h + 0xF8);
        for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
            uint32_t e = sv_f[i].e; float dx, dy, dz;
            if (!e || !sv_standing(e) || !coop_va_ok(e, 0x500u)) continue;
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
            if (dx * dx + dy * dy <= 36.0f && dz * dz <= 16.0f) ++n;
        }
        if (n < 4) continue;
        sv10s_rt[w] = now; ++sv10s_rn;
        if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("SURROUNDED! BREAK OUT!", "TE RODEAN! ABRETE PASO!"));
        else snprintf(t, sizeof t, tt_mode_text("P%d SURROUNDED! BREAK OUT!", "P%d: TE RODEAN! ABRETE PASO!"), w + 1);
        vs_notice_post(t, 1300u, 0, 0xFF4060FFu, 0);   /* (red-orange) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10S] P%d surrounded by %d wave %d\n", w + 1, n, sv_wave);
        return;
    }
}
static void sv10s_reset(void)   /* (F10S) a new game */
{
    sv10s_n = 0; sv10s_st[0] = sv10s_st[1] = 0; sv10s_paid[0] = sv10s_paid[1] = -1;
    sv10s_rw = -1; sv10s_rn = 0; sv10s_rt[0] = sv10s_rt[1] = 0; sv10s_scan = 0;
}
/* (F10T) the swift wave: cleared under par (2.5 s an orc needed + 15 s), points */
static void sv10t_wave_done(uint32_t now)
{
    char t[48]; int played = sv_wave - sv_base, b; uint32_t dur = now - vs_round_t0, par;
    if (!sv9d_on() || getenv("TT_VS_OLDF10T") || played < 1 || sv_need <= 0) return;
    par = (uint32_t)sv_need * 2500u + 15000u;
    if (dur >= par || dur < 5000u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F10T] wave %d in %u ms, par %u: not swift\n", sv_wave, dur, par); return; }
    b = 75 + 15 * played; if (b > 350) b = 350;
    ++sv10t_n;
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("SWIFT WAVE! %u S: +%d", "OLEADA RELAMPAGO! %u S: +%d"), dur / 1000u, b); }
    else snprintf(t, sizeof t, tt_mode_text("SWIFT WAVE! %u S", "OLEADA RELAMPAGO! %u S"), dur / 1000u);
    vs_notice_post(t, 2000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10T] swift wave %d in %u ms, par %u, +%d, n %d\n", sv_wave, dur, par, b, sv10t_n);
}
/* (F10V) the run's kill milestones: 50, then each 100 -- a notice and points */
static void sv10v_kill(int who)
{
    int tot = sv_pk[0] + (sv_solo() ? 0 : sv_pk[1]), b; char t[48];
    if (getenv("TT_VS_OLDF10V") || sv_over || vs_state != 0) return;
    if (!(tot == 50 || (tot >= 100 && tot % 100 == 0))) return;
    b = 100 + tot; if (b > 1000) b = 1000;
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("%d FOES SLAIN! +%d", "%d ENEMIGOS ABATIDOS! +%d"), tot, b); }
    else snprintf(t, sizeof t, tt_mode_text("%d FOES SLAIN!", "%d ENEMIGOS ABATIDOS!"), tot);
    vs_notice_post(t, 1800u, 0, 0xFF40C0FFu, 0);   /* (gold) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10V] %d kills (P%d's) wave %d +%d\n", tot, who + 1, sv_wave, b);
}
/* (F10W) the co-op rivalry: at a wave cleared, a change of kill leader (a lead of 3+) is told */
static void sv10w_wave_done(void)
{
    char t[48]; int d = sv_pk[0] - sv_pk[1], who = sv10w_lead, played = sv_wave - sv_base;
    if (getenv("TT_VS_OLDF10W") || sv_solo() || sv_over) return;
    if (d >= 3) who = 1; else if (d <= -3) who = 2;
    if (who == sv10w_lead) return;
    if (sv10w_lead == 0 && played < 2) { sv10w_lead = who; return; }   /* (the first wave: quiet) */
    sv10w_lead = who;
    snprintf(t, sizeof t, tt_mode_text("P%d TAKES THE LEAD! %d-%d", "P%d SE PONE EN CABEZA! %d-%d"),
        who, who == 1 ? sv_pk[0] : sv_pk[1], who == 1 ? sv_pk[1] : sv_pk[0]);
    vs_notice_post(t, 1800u, 0, who == 1 ? 0xFFFFC060u : 0xFF60C0FFu, 1);   /* (the leader's colour, as on the results) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10W] wave %d: P%d leads, kills P1 %d P2 %d\n", sv_wave, who, sv_pk[0], sv_pk[1]);
}
/* (F10O) the shaman of Isengard (Black Ops' special enemy): an orc that heals the orcs round him every 2 s -- a target
   to reach first. Rohan's healer on the Shadow's side */
#define SV10O_R 10.0f
#define SV10O_TICK 2000u
static int sv10o_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF10O"); }
static void sv10o_heal(uint32_t now)
{
    int i, n = 0; float x0, y0, z0;
    uint32_t c = sv10o_e;
    x0 = MEMF(c + 0xF0); y0 = MEMF(c + 0xF4); z0 = MEMF(c + 0xF8);
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e; float dx, dy, dz; int32_t mx, hp, add;
        if (e == c || e == sv_boss_e || !sv_standing(e) || !coop_va_ok(e, 0x530u)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
        if (dx * dx + dy * dy > SV10O_R * SV10O_R || dz * dz > 36.0f) continue;
        mx = (int32_t)MEM32(e + 0x300); hp = (int32_t)MEM32(e + 0x2FC);
        if (mx <= 0 || mx > 100000 || hp <= 0 || hp >= mx) continue;
        add = mx / 10; if (add < 1) add = 1;
        hp = hp + add > mx ? mx : hp + add;
        MEM32(e + 0x2FC) = (uint32_t)hp; sv_f[i].last_hp = hp; ++n;
    }
    if (!n) return;
    sv10o_heals += n; sv10o_glow = (now + 600u) | 1u;
    if (!sv10o_told) {
        sv10o_told = 1;
        vs_notice_post(sv_evil() ? tt_mode_text("THE HEALER MENDS THE MEN NEAR HIM", "EL CURANDERO SANA A LOS SUYOS")
            : tt_mode_text("THE SHAMAN HEALS THE ORCS NEAR HIM", "EL CHAMAN CURA A LOS ORCOS CERCANOS"), 1600u, 0, 0xFFFF60C0u, 1);   /* (purple) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] shaman %08X healed %d wave %d\n", c, n, sv_wave);
}
static void sv10o_frame(uint32_t now)
{
    extern int coop_is_lurtz(uint32_t e);
    int played = sv_wave - sv_base, k, start; float x0, y0;
    if (!sv10o_on() || vs_state != 0 || sv_over) { sv10o_e = 0; return; }
    if (sv10o_e) {
        if (sv10o_wave != sv_wave || sv_find(sv10o_e) < 0 || !sv_standing(sv10o_e) || !coop_va_ok(sv10o_e, 0x500u)) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] shaman %08X gone (not slain by a hero) wave %d\n", sv10o_e, sv_wave);
            sv10o_e = 0; return;
        }
        if ((int32_t)(now - sv10o_tick) >= 0) { sv10o_tick = now + SV10O_TICK; sv10o_heal(now); }
        return;
    }
    if (sv10o_wave == sv_wave || played < 5 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need - 6) return;
    if (now - vs_round_t0 < 12000u || coop_first_char < 0x10000u || !coop_va_ok(coop_first_char, 0x500u)) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    sv10o_wave = sv_wave;   /* (one try a wave) */
    if (svdir_full("shaman")) return;
    if (sv_rand() % 100u >= 40u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] no shaman wave %d\n", sv_wave); return; }
    start = sv_nf > 0 ? (int)(sv_rand() % (uint32_t)sv_nf) : 0;
    x0 = MEMF(coop_first_char + 0xF0); y0 = MEMF(coop_first_char + 0xF4);
    for (k = 0; k < sv_nf && k < SV_MAXF; k++) {
        int i2 = (start + k) % sv_nf; uint32_t e = sv_f[i2].e; float dx, dy, d2;
        if (i2 >= SV_MAXF || e == sv_boss_e || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || sv10q_taken(e) || sv_f[i2].elite) continue;   /* (F10Q) */
        if (!sv_standing(e) || !coop_va_ok(e, 0x500u) || coop_is_lurtz(e)) continue;
        dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; d2 = dx * dx + dy * dy;
        if (d2 < 15.0f * 15.0f || d2 > 35.0f * 35.0f) continue;
        sv10o_e = e; sv10o_t0 = now; sv10o_tick = now + SV10O_TICK; ++sv10o_n; svdir_mark(now);
        vs_notice_post(sv_evil() ? tt_mode_text("ROHAN HEALER: KILL HIM FIRST!", "CURANDERO DE ROHAN: MATALO PRIMERO!")
            : tt_mode_text("ISENGARD SHAMAN: KILL HIM FIRST!", "CHAMAN DE ISENGARD: MATALO PRIMERO!"), 2400u, 1, 0xFFFF60C0u, 1);   /* (purple) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] shaman %08X at %.1f u wave %d n %d\n", e, sqrtf(d2), sv_wave, sv10o_n);
        return;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] no orc for the shaman wave %d\n", sv_wave);
}
static void sv10o_kill(uint32_t e, int who)
{
    char t[48]; int b = 200 + 20 * (sv_wave - sv_base);
    if (!sv10o_on() || !e || e != sv10o_e) return;
    sv10o_e = 0; ++sv10o_slain;
    if (b > 600) b = 600;
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, sv_evil() ? tt_mode_text("HEALER SLAIN! +%d", "CURANDERO ABATIDO! +%d") : tt_mode_text("SHAMAN SLAIN! +%d", "CHAMAN ABATIDO! +%d"), b); }
    else snprintf(t, sizeof t, "%s", sv_evil() ? tt_mode_text("HEALER SLAIN!", "CURANDERO ABATIDO!") : tt_mode_text("SHAMAN SLAIN!", "CHAMAN ABATIDO!"));
    vs_notice_post(t, 1600u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10O] P%d slew the shaman %08X wave %d after %u ms, %d heals\n", who + 1, e, sv_wave, coop_now() - sv10o_t0, sv10o_heals);
}
static void sv10o_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t e = sv10o_e, now = coop_now(); float pm[5], kk, fx, fy, hx, hy;
    if (!sv10o_on() || !e || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(e, 0x500u) || !sv_standing(e)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 4.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx;   /* (off screen: at its edge) */
    hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 30.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u;
    MEM32(el + 0x20) = sv10o_glow && (int32_t)(sv10o_glow - now) > 0 ? 0xFFFFC0FFu : 0xFFFF60C0u;   /* (purple; pale while he heals) */
    coop_el_text(el, sv_evil() ? tt_mode_text("HEALER", "CURANDERO") : tt_mode_text("SHAMAN", "CHAMAN"));
    MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10B) the Lorien archers: D-pad right calls a rain of arrows round player 1 for 8 s, once a wave, for points */
#define SV10B_PRICE 1200
#define SV10B_LIFE 8000u
static int sv10b_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF10B"); }
static const char *sv10b_name(void)
{
    return sv_evil() ? tt_mode_text("EASTERLING ARCHERS", "ARQUEROS DEL ESTE") : tt_mode_text("LORIEN ARCHERS", "ARQUEROS DE LORIEN");
}
static void sv10b_volley(uint32_t now)
{
    uint32_t p1 = coop_first_char, best[6]; float bd[6], px, py, pz; int i, k, nb = 0, hit = 0, slain = 0;
    (void)now;
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0]) return;
    px = MEMF(p1 + 0xF0); py = MEMF(p1 + 0xF4); pz = MEMF(p1 + 0xF8);
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e; float dx, dy, dz, d2;
        if (!sv_standing(e) || !coop_va_ok(e, 0x530u) || (int32_t)MEM32(e + 0x2FC) <= 0) continue;
        dx = MEMF(e + 0xF0) - px; dy = MEMF(e + 0xF4) - py; dz = MEMF(e + 0xF8) - pz;
        d2 = dx * dx + dy * dy;
        if (d2 > 25.0f * 25.0f || dz * dz > 36.0f) continue;
        if (nb < 6) { best[nb] = (uint32_t)i; bd[nb] = d2; ++nb; }
        else { int w = 0; for (k = 1; k < 6; k++) if (bd[k] > bd[w]) w = k; if (d2 < bd[w]) { best[w] = (uint32_t)i; bd[w] = d2; } }
    }
    for (k = 0; k < nb; k++) {
        int j = (int)best[k]; uint32_t e = sv_f[j].e, args[2]; int32_t h = (int32_t)MEM32(e + 0x2FC), mx = (int32_t)MEM32(e + 0x300), d;
        if (h <= 0) continue;
        if (mx < h) mx = h;
        d = mx * (e == sv_boss_e ? 3 : 12) / 100; if (d < 1) d = 1;
        args[0] = (uint32_t)d; args[1] = 0;
        MEM32(e + 0x4BC) = p1; MEM8(e + 0x526) = 1; coop_lastdmg_note(e, 1);
        tt_gcall(0x00084220u, e, 2, args);
        h = (int32_t)MEM32(e + 0x2FC);
        if (h > 0) sv_f[j].last_hp = h;   /* (no blade's extras on an arrow) */
        else ++slain;
        ++hit;
    }
    sv10b_hits += hit; sv10b_slain += slain;
}
static void sv10b_frame(uint32_t now)
{
    static uint32_t prev = 0xFFFFFFFFu;
    uint32_t port, held, press, p1 = coop_first_char; XBOX_INPUT_STATE st; int played = sv_wave - sv_base, nopts = !sv9_pts_ok(); char t[64];
    if (!sv10b_on() || !sv_on() || sv_over) { sv10b_until = 0; prev = 0xFFFFFFFFu; return; }
    if (sv10b_until) {
        if (vs_state != 0 || (int32_t)(now - sv10b_until) >= 0) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10B] archers over wave %d hits %d slain %d\n", sv_wave, sv10b_hits, sv10b_slain);
            if (sv10b_slain > 0) {
                snprintf(t, sizeof t, tt_mode_text("THE ARCHERS SLEW %d", "LOS ARQUEROS ABATIERON %d"), sv10b_slain);
                vs_notice_post(t, 1400u, 0, 0xFF40FF80u, 1);   /* (green) */
            }
            sv10b_until = 0;
        }
        else if (now - sv10b_tick >= 1000u) { sv10b_tick = now; sv10b_volley(now); }
    }
    if (vs_state != 0) { prev = 0xFFFFFFFFu; return; }
    if (!sv10b_told && played >= 2 && (int32_t)(now - sv_msg_until) >= 0) {
        sv10b_told = 1;
        snprintf(t, sizeof t, nopts ?tt_mode_text("D-PAD RIGHT: ARCHERS", "CRUCETA DERECHA: ARQUEROS")
            : tt_mode_text("D-PAD RIGHT: ARCHERS (%d POINTS)", "CRUCETA DERECHA: ARQUEROS (%d PUNTOS)"), SV10B_PRICE);
        vs_notice_post(t, 2600u, 0, 0xFF40FF80u, 1);
    }
    if (p1 < 0x10000u || !coop_va_ok(p1, 0x500u) || coop_down[0] || vs_fell[0] || (int32_t)MEM32(p1 + 0x2FCu) <= 0) { prev = 0xFFFFFFFFu; return; }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) != 0) { prev = 0xFFFFFFFFu; return; }
    held = st.Gamepad.wButtons & 8u;   /* (D-pad right) */
    press = held & ~prev; prev = held;
    if (!press || sv30_menu) return;
    if (sv10b_until) { vs_notice_post(tt_mode_text("THE ARCHERS ARE SHOOTING", "LOS ARQUEROS YA DISPARAN"), 900u, 0, 0xFF909090u, 1); return; }
    if (sv10b_wave == sv_wave || (nopts && sv_wave - sv10b_wave < 2)) {
        vs_notice_post(nopts ?tt_mode_text("ARCHERS: ONE EACH 2 WAVES", "ARQUEROS: UNA CADA 2 OLEADAS")
            : tt_mode_text("ARCHERS: ONCE A WAVE", "ARQUEROS: UNA VEZ POR OLEADA"), 1100u, 0, 0xFF909090u, 1);
        return;
    }
    if (!nopts && sv30_points < (double)SV10B_PRICE) {
        int need = SV10B_PRICE - (int)sv30_points;
        snprintf(t, sizeof t, tt_mode_text("ARCHERS: %d MORE POINTS", "ARQUEROS: FALTAN %d PUNTOS"), need > 1 ? need : 1);
        vs_notice_post(t, 1100u, 0, 0xFF909090u, 1);
        return;
    }
    if (!nopts) sv30_points -= (double)SV10B_PRICE;
    sv10b_wave = sv_wave; ++sv10b_n; sv10b_hits = 0; sv10b_slain = 0;
    sv10b_until = (now + SV10B_LIFE) | 1u; sv10b_tick = now - 1000u;   /* (the first volley now) */
    snprintf(t, sizeof t, "%s!", sv10b_name());
    vs_big_next = 0xFF40FF80u; vs_say_big(t, 1800u); sv_msg_until = now + 1800u;
    sv_sfx25(4);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10B] archers called wave %d n %d free %d points left %.0f\n", sv_wave, sv10b_n, nopts, sv30_points);
}
/* (F10D) the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins */
static int sv10d_on(void) { return sv9i_on() && !getenv("TT_VS_OLDF10D"); }
static const char *sv10d_nm(void)
{
    static const char *orc[8] = { "GORBAG", "SHAGRAT", "UGLUK", "MAUHUR", "LAGDUF", "RADBUG", "MUZGASH", "UFTHAK" };
    static const char *man[8] = { "GRIMBOLD", "ELFHELM", "HAMA", "GAMLING", "DEORWINE", "HALBARAD", "ERKENBRAND", "HIRGON" };
    int k = sv10d_name & 7;
    return sv_evil() ? man[k] : orc[k];
}
static const char *sv10d_ep(void)
{
    switch (sv10d_epi & 7) {
    case 0: return tt_mode_text("THE FLAYER", "EL DESOLLADOR");
    case 1: return tt_mode_text("THROAT-CUTTER", "CORTACUELLOS");
    case 2: return tt_mode_text("BONE-BREAKER", "QUEBRANTAHUESOS");
    case 3: return tt_mode_text("ONE-EYE", "EL TUERTO");
    case 4: return sv_evil() ? tt_mode_text("ORC-BANE", "MATAORCOS") : tt_mode_text("ELF-SLAYER", "MATAELFOS");
    case 5: return sv_evil() ? tt_mode_text("THE HUNTER", "EL CAZADOR") : tt_mode_text("MAN-EATER", "COMEHOMBRES");
    case 6: return tt_mode_text("THE RELENTLESS", "EL IMPLACABLE");
    default: return tt_mode_text("BLACK-TONGUE", "LENGUA NEGRA");
    }
}
static float sv10d_foe_mult(uint32_t be)
{
    float m;
    if (!sv10d_on() || !sv10d_e || be != sv10d_e || sv10d_lvl <= 0) return 1.0f;
    m = 1.1f + 0.1f * (float)sv10d_lvl;
    return m > 1.5f ? 1.5f : m;
}
static void sv10d_drop(const float *p, float ox, float oy)
{
    uint32_t now = coop_now(); int i, k;
    if (sv9_lv != coop_level_n) { sv9_lv = coop_level_n; sv9_nd = 0; }
    k = sv9_roll();
    if (sv9_nd < SV9_MAXD) i = sv9_nd++;
    else { int j; for (i = 0, j = 1; j < sv9_nd; j++) if (now - sv9_drop[j].t > now - sv9_drop[i].t) i = j; }   /* (the oldest gives way) */
    sv9_drop[i].p[0] = p[0] + ox; sv9_drop[i].p[1] = p[1] + oy; sv9_drop[i].p[2] = p[2];
    sv9_drop[i].kind = k; sv9_drop[i].t = now | 1u;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10D] drop %s at %.1f %.1f %.1f\n", sv9_name(k), sv9_drop[i].p[0], sv9_drop[i].p[1], sv9_drop[i].p[2]);
}
static void sv10d_up(uint32_t e, const char *why)   /* a level more (and his life up by 30 % if he stands) */
{
    char t[72];
    if (sv10d_lvl < 5) ++sv10d_lvl;
    if (e && coop_va_ok(e, 0x500u) && sv_standing(e)) {
        int32_t mx = (int32_t)MEM32(e + 0x300), h = (int32_t)MEM32(e + 0x2FC); int i = sv_find(e);
        if (mx > 0 && h > 0) { h += mx * 3 / 10; if (h > mx) h = mx; MEM32(e + 0x2FC) = (uint32_t)h; if (i >= 0) sv_f[i].last_hp = h; }
    }
    snprintf(t, sizeof t, tt_mode_text("%s GROWS STRONGER (LV %d)", "%s SE HACE MAS FUERTE (NV %d)"), sv10d_nm(), sv10d_lvl);
    vs_notice_post(t, 2000u, 1, 0xFF3030FFu, 1);   /* (red) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10D] %s up to %d (%s) wave %d\n", sv10d_nm(), sv10d_lvl, why, sv_wave);
}
static void sv10d_kill(uint32_t e, int who)
{
    int b; char t[72]; float p[3];
    if (!sv10d_on() || !e || e != sv10d_e) return;
    sv10d_e = 0; ++sv10d_slain;
    b = 300 + 100 * sv10d_lvl; if (b > 1000) b = 1000;
    if (coop_va_ok(e, 0x500u)) {
        p[0] = MEMF(e + 0xF0); p[1] = MEMF(e + 0xF4); p[2] = MEMF(e + 0xF8);
        if (sv9_on()) { sv10d_drop(p, 0.0f, 0.0f); if (sv10d_lvl >= 3) sv10d_drop(p, 1.2f, 0.0f); }
    }
    if (who >= 0 && who <= 1) sv_heal(who, 50);
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("NEMESIS SLAIN: %s! +%d", "NEMESIS ABATIDO: %s! +%d"), sv10d_nm(), b); }
    else snprintf(t, sizeof t, tt_mode_text("NEMESIS SLAIN: %s!", "NEMESIS ABATIDO: %s!"), sv10d_nm());
    vs_big_next = 0xFF40C0FFu; vs_say_big(t, 2200u); sv_msg_until = coop_now() + 2200u;   /* (gold) */
    sv_sfx25(2);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10D] %s (lv %d) slain by P%d wave %d +%d slain %d\n", sv10d_nm(), sv10d_lvl, who + 1, sv_wave, b, sv10d_slain);
    sv10d_lvl = 0; sv10d_name = sv10d_epi = -1; sv10d_due = -100;
}
static void sv10d_frame(uint32_t now)
{
    int w, played = sv_wave - sv_base; char t[80];
    if (!sv10d_on() || !sv26_on() || vs_state != 0 || sv_over) { sv10d_e = 0; sv10d_was[0] = sv10d_was[1] = 0; return; }
    if (sv10d_seen != sv_wave) {   /* (a new wave: he got away if he still stood) */
        if (sv10d_e && sv10d_seen >= 0) {
            sv10d_e = 0; sv10d_due = sv_wave + 2;
            sv10d_up(0, "fled");
            snprintf(t, sizeof t, tt_mode_text("%s FLED: HE WILL BE BACK", "%s HUYO: VOLVERA"), sv10d_nm());
            vs_notice_post(t, 2000u, 0, 0xFF3030FFu, 1);
        }
        sv10d_seen = sv_wave; sv10d_e = 0;
    }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; int dn;
        if (a < 0x10000u || !coop_va_ok(a, 0x500u)) { sv10d_was[w] = 0; continue; }
        dn = sv_dn(w) || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0;
        if (dn && !sv10d_was[w] && sv10d_e && sv9i_who(MEM32(a + 0x4BCu)) == sv10d_e) sv10d_up(sv10d_e, "downed a hero");   /* (he won again) */
        sv10d_was[w] = dn;
        /* (born: F9I's revenge mark about to run out, the orc still up) */
        if (!sv10d_lvl && sv9i_nem[w] && sv9i_t[w] && now - sv9i_t[w] >= 44000u && now - sv9i_t[w] < 45000u && sv_standing(sv9i_nem[w])) {
            sv10d_lvl = 1; sv10d_name = (int)(sv_rand() % 8u); sv10d_epi = (int)(sv_rand() % 8u); sv10d_due = sv_wave + 2; ++sv10d_born;
            snprintf(t, sizeof t, tt_mode_text("YOUR SLAYER ESCAPED: %s %s", "TU VERDUGO ESCAPO: %s %s"), sv10d_nm(), sv10d_ep());
            vs_big_next = 0xFF3030FFu; vs_say_big(t, 2400u); sv_msg_until = now + 2400u;   /* (red) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10D] born %s %s from %08X wave %d due %d\n", sv10d_nm(), sv10d_ep(), sv9i_nem[w], sv_wave, sv10d_due);
        }
    }
    if (sv10d_e) {
        if (sv_find(sv10d_e) < 0 || !coop_va_ok(sv10d_e, 0x500u)) { sv10d_e = 0; sv10d_due = sv_wave + 1; }   /* (lost to the pool: back next wave) */
        return;
    }
    if (!sv10d_lvl || sv_wave < sv10d_due || played < 2 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need - 3) return;
    if (now - vs_round_t0 < 10000u || coop_first_char < 0x10000u || !coop_va_ok(coop_first_char, 0x500u)) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    {
        int k, start = sv_nf > 0 ? (int)(sv_rand() % (uint32_t)sv_nf) : 0; float x0 = MEMF(coop_first_char + 0xF0), y0 = MEMF(coop_first_char + 0xF4);
        for (k = 0; k < sv_nf && k < SV_MAXF; k++) {
            int i2 = (start + k) % sv_nf; uint32_t e = sv_f[i2].e; float dx, dy, d2; int32_t mx;
            if (i2 >= SV_MAXF || e == sv_boss_e || e == sv9m_e || e == sv9d_car || e == sv9w_e || sv10q_taken(e) || sv_f[i2].elite || !sv_standing(e) || !coop_va_ok(e, 0x530u) || coop_is_lurtz(e)) continue;   /* (F10Q) */
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; d2 = dx * dx + dy * dy;
            if (d2 < 15.0f * 15.0f || d2 > 45.0f * 45.0f) continue;
            mx = (int32_t)MEM32(e + 0x300); if (mx <= 0) continue;
            mx = (int32_t)((int64_t)mx * (2 + sv10d_lvl) / 2);
            MEM32(e + 0x300) = (uint32_t)mx; MEM32(e + 0x2FC) = (uint32_t)mx; sv_f[i2].last_hp = mx;
            sv10d_e = e; ++sv10d_back; svdir_mark(now);
            snprintf(t, sizeof t, tt_mode_text("%s %s IS BACK (LV %d)", "%s %s HA VUELTO (NV %d)"), sv10d_nm(), sv10d_ep(), sv10d_lvl);
            vs_big_next = 0xFF3030FFu; vs_say_big(t, 2400u); sv_msg_until = now + 2400u;   /* (red) */
            sv_sfx25(4);
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F10D] %s back as %08X lv %d hp %d wave %d at %.1f u\n", sv10d_nm(), e, sv10d_lvl, mx, sv_wave, sqrtf(d2));
            return;
        }
    }
}
static void sv10d_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), p1 = coop_first_char, e = sv10d_e; float pm[5], kk, fx, fy, hx, hy, dx, dy; char t[32];
    if (!sv10d_on() || !e || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(p1, 0x500u) || !coop_va_ok(e, 0x500u) || !sv_standing(e)) return;
    dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0); dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4);
    if (dx * dx + dy * dy > 150.0f * 150.0f) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    snprintf(t, sizeof t, tt_mode_text("%s LV %d", "%s NV %d"), sv10d_nm(), sv10d_lvl);
    if (coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 4.5f, &fx, &fy) && fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f) {
        xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
        hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    } else if (!sv9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), MEMF(e + 0xF0), MEMF(e + 0xF4), 245.0f, 180.0f, &hx, &hy, NULL)) return;   /* (out of sight: at the edge, its way) */
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 80.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 160u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = (now / 400u) & 1u ? 0xFF3030FFu : 0xFF2020C0u;   /* (red, a slow pulse) */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F10E) the wave's challenge (Black Ops' trials, Gears' bonus objectives): one task, done it pays */
enum { SV10E_QUICK, SV10E_CLEAN, SV10E_STREAK, SV10E_FAST, SV10E_KINDS, SV10E_HOLD = SV10E_KINDS, SV10E_SHOT };
#define SV10F_RING 12.0f   /* (F10F) the ground to hold */
#define SV10F_FAR 9.0f   /* (F10F) a kill from afar */
static const int sv10f_pool[3] = { SV10E_HOLD, SV10E_SHOT, SV10E_CLEAN };
static float sv10e_p[3]; static uint32_t sv10e_out;   /* (F10F) where to hold, since when out of it */
static int sv10e_on(void) { return sv9_on() && !getenv("TT_VS_OLDF10E"); }
static int sv10f_on(void) { return sv10e_on() && !getenv("TT_VS_OLDF10F"); }
static const char *sv10e_short(int k)
{
    switch (k) {
    case SV10E_QUICK: return tt_mode_text("QUICK", "RAPIDO");
    case SV10E_CLEAN: return tt_mode_text("UNTOUCHED", "INTOCABLE");
    case SV10E_STREAK: return tt_mode_text("STREAK", "RACHA");
    case SV10E_HOLD: return tt_mode_text("HOLD", "FIRMES");
    case SV10E_SHOT: return tt_mode_text("MARKSMAN", "TIRADOR");
    default: return tt_mode_text("SWIFT", "VELOZ");
    }
}
static void sv10e_close(int won, const char *why)
{
    char t[72]; int played = sv_wave - sv_base, b = 150 + 30 * (played > 0 ? played : 0);
    if (b > 600) b = 600;
    if (won) {
        uint32_t p1 = coop_first_char; float p[3];
        ++sv10e_won;
        sv_heal(0, 25); if (!sv_solo()) sv_heal(1, 25);
        if (p1 >= 0x10000u && coop_va_ok(p1, 0x500u)) { p[0] = MEMF(p1 + 0xF0); p[1] = MEMF(p1 + 0xF4); p[2] = MEMF(p1 + 0xF8); sv10d_drop(p, 0.0f, 0.0f); }
        if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("CHALLENGE DONE! +%d", "RETO CUMPLIDO! +%d"), b); }
        else snprintf(t, sizeof t, "%s", tt_mode_text("CHALLENGE DONE!", "RETO CUMPLIDO!"));
        vs_notice_post(t, 2200u, 1, 0xFF40C0FFu, 1);   /* (gold) */
        sv_sfx25(2);
    } else {
        ++sv10e_lost;
        vs_notice_post(tt_mode_text("CHALLENGE FAILED", "RETO FALLIDO"), 1400u, 0, 0xFF909090u, 1);   /* (grey) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10E] %s %s (%s) wave %d n %d/%d won %d lost %d\n", sv10e_short(sv10e_kind), won ? "done" : "failed", why, sv_wave, sv10e_n, sv10e_goal, sv10e_won, sv10e_lost);
    sv10e_kind = -1; sv10e_out = 0;
}
static void sv10e_kill(uint32_t e, int who)
{
    if (!sv10e_on() || sv10e_kind < 0 || sv10e_wave != sv_wave) return;
    if (sv10e_kind == SV10E_SHOT) {   /* (F10F) only a kill from afar */
        uint32_t h = who == 1 ? coop_p2 : coop_first_char; float dx, dy;
        if (who < 0 || who > 1 || h < 0x10000u || !coop_va_ok(h, 0x500u) || e < 0x10000u || !coop_va_ok(e, 0x500u)) return;
        dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4);
        if (dx * dx + dy * dy < SV10F_FAR * SV10F_FAR) return;
        if (++sv10e_n >= sv10e_goal) sv10e_close(1, "far kills");
        return;
    }
    if (sv10e_kind != SV10E_QUICK && sv10e_kind != SV10E_STREAK) return;
    if (++sv10e_n >= sv10e_goal) sv10e_close(1, "kills");
}
static void sv10e_hit(int victim)
{
    if (!sv10e_on() || sv10e_kind < 0 || victim < 0 || victim > 1 || (victim == 1 && sv_solo())) return;
    if (sv10e_kind == SV10E_CLEAN) sv10e_close(0, "hit");
    else if (sv10e_kind == SV10E_STREAK && sv10e_n > 0) {
        sv10e_n = 0;
        vs_notice_post(tt_mode_text("STREAK BROKEN: 0", "RACHA ROTA: 0"), 900u, 0, 0xFF909090u, 1);
    }
}
static void sv10e_frame(uint32_t now)
{
    int played = sv_wave - sv_base, k, left; char t[72];
    if (!sv10e_on() || !sv26_on() || vs_state != 0 || sv_over) { sv10e_kind = -1; return; }
    if (sv10e_kind >= 0) {
        if (sv10e_wave != sv_wave) { sv10e_close(sv10e_kind == SV10E_FAST || sv10e_kind == SV10E_CLEAN || sv10e_kind == SV10E_HOLD, "wave over"); return; }
        if (sv10e_kind == SV10E_FAST && sv_need > 0 && sv_kills >= sv_need) { sv10e_close(1, "wave cleared"); return; }
        if (sv10e_kind == SV10E_HOLD) {   /* (F10F) a hero on the ground; 3 s off it fails */
            int w, in = 0;
            for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
                uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy;
                if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w]) continue;
                dx = MEMF(h + 0xF0) - sv10e_p[0]; dy = MEMF(h + 0xF4) - sv10e_p[1];
                if (dx * dx + dy * dy <= SV10F_RING * SV10F_RING) in = 1;
            }
            if (in) sv10e_out = 0;
            else if (!sv10e_out) {
                sv10e_out = now | 1u;
                vs_notice_post(tt_mode_text("BACK TO THE GROUND: 3 S", "VUELVE A TU SITIO: 3 S"), 1000u, 0, 0xFF40A0FFu, 1);   /* (orange) */
            } else if (now - sv10e_out >= 3000u) { sv10e_close(0, "left"); return; }
        }
        if (now - sv10e_t0 >= sv10e_dur) sv10e_close(sv10e_kind == SV10E_CLEAN || sv10e_kind == SV10E_HOLD, "time");
        return;
    }
    if (sv10e_wave == sv_wave || played < 1 || sv_boss_required || sv_need <= 0 || now - vs_round_t0 < 8000u) return;
    left = sv_need - sv_kills;
    if (left < 6) return;
    if (sv10f_on() && sv9b_on() && sv9b_kind && sv9b_state == 0) return;   /* (F10F) F9B's trial on: one at a time */
    if (svdir_hold(now)) return;   /* (F10G) */
    sv10e_wave = sv_wave;
    if (svdir_full("challenge")) return;
    if (sv_rand() % 100u >= 70u) return;   /* (not every wave) */
    k = (int)(sv_rand() % (uint32_t)SV10E_KINDS); if (k == sv10e_last) k = (k + 1) % SV10E_KINDS;
    if (k == SV10E_QUICK && left < (sv_solo() ? 8 : 10)) k = SV10E_CLEAN;
    if (sv10f_on()) {   /* (F10F) its own: hold, marksman, untouched */
        int i = (int)(sv_rand() % 3u);
        k = sv10f_pool[i]; if (k == sv10e_last) k = sv10f_pool[(i + 1) % 3];
        if (k == SV10E_HOLD && (coop_first_char < 0x10000u || !coop_va_ok(coop_first_char, 0x500u) || coop_down[0])) k = SV10E_CLEAN;
    }
    sv10e_kind = sv10e_last = k; sv10e_n = 0; sv10e_t0 = now; svdir_mark(now);
    switch (k) {
    case SV10E_QUICK:
        sv10e_goal = sv_solo() ? 6 : 8; sv10e_dur = 20000u;
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: SLAY %d IN %u S", "RETO: MATA %d EN %u S"), sv10e_goal, sv10e_dur / 1000u);
        break;
    case SV10E_CLEAN:
        sv10e_goal = 0; sv10e_dur = 25000u;
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: UNTOUCHED FOR %u S", "RETO: QUE NO TE TOQUEN EN %u S"), sv10e_dur / 1000u);
        break;
    case SV10E_STREAK:
        sv10e_goal = 5; sv10e_dur = 60000u;
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: %d KILLS UNHIT", "RETO: %d BAJAS SIN QUE TE TOQUEN"), sv10e_goal);
        break;
    case SV10E_HOLD:
        sv10e_goal = 0; sv10e_dur = 30000u; sv10e_out = 0;
        sv10e_p[0] = MEMF(coop_first_char + 0xF0); sv10e_p[1] = MEMF(coop_first_char + 0xF4); sv10e_p[2] = MEMF(coop_first_char + 0xF8);
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: HOLD THIS GROUND FOR %u S", "RETO: AGUANTA EN ESTA ZONA %u S"), sv10e_dur / 1000u);
        break;
    case SV10E_SHOT:
        sv10e_goal = sv_solo() ? 4 : 6; sv10e_dur = 45000u;
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: %d KILLS FROM AFAR IN %u S", "RETO: %d BAJAS A DISTANCIA EN %u S"), sv10e_goal, sv10e_dur / 1000u);
        break;
    default:
        sv10e_goal = left; sv10e_dur = (uint32_t)(25 + 3 * left) * 1000u; if (sv10e_dur > 150000u) sv10e_dur = 150000u;
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE: END THE WAVE IN %u S", "RETO: ACABA LA RONDA EN %u S"), sv10e_dur / 1000u);
        break;
    }
    vs_notice_post(t, 2400u, 1, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10E] %s wave %d goal %d dur %u left %d\n", sv10e_short(k), sv_wave, sv10e_goal, sv10e_dur, left);
}
static void sv10e_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(), left; char t[48];
    if (!sv10e_on() || sv10e_kind < 0 || sv10e_wave != sv_wave || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    if (now - sv10e_t0 >= sv10e_dur) return;
    left = (sv10e_dur - (now - sv10e_t0)) / 1000u + 1u;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    switch (sv10e_kind) {
    case SV10E_QUICK: case SV10E_STREAK: case SV10E_SHOT:
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE %s %d/%d - %u", "RETO %s %d/%d - %u"), sv10e_short(sv10e_kind), sv10e_n, sv10e_goal, left); break;
    case SV10E_HOLD:
        if (sv10e_out) snprintf(t, sizeof t, tt_mode_text("CHALLENGE %s: GET BACK! - %u", "RETO %s: VUELVE! - %u"), sv10e_short(sv10e_kind), left);
        else snprintf(t, sizeof t, tt_mode_text("CHALLENGE %s - %u", "RETO %s - %u"), sv10e_short(sv10e_kind), left);
        break;
    case SV10E_CLEAN:
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE %s - %u", "RETO %s - %u"), sv10e_short(sv10e_kind), left); break;
    default:
        snprintf(t, sizeof t, tt_mode_text("CHALLENGE %s %d LEFT - %u", "RETO %s FALTAN %d - %u"), sv10e_short(sv10e_kind), sv_need - sv_kills, left); break;
    }
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = 170u; MEM32(el + 0xC) = 82u; MEM32(el + 0x10) = 300u; MEM32(el + 0x14) = 22u;
    if (!getenv("TT_VS_OLDREV4M")) { MEM32(el + 8) = 120u; MEM32(el + 0x10) = 400u; }   /* (REV4M) its seconds did not fit 300 */
    if (!getenv("TT_VS_OLDFIN7")) MEM32(el + 0xC) = sv_fin7_low ? (uint32_t)sv_fin7_low + 4u : 128u;   /* (FIN7) under the status line, one or two lines */
    MEM32(el + 0x20) = (left <= 5u || sv10e_out) && ((now / 200u) & 1u) ? 0xFF40A0FFu : 0xFF40C0FFu;   /* (gold; orange blink at the end, or off the ground) */
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
    if (sv10e_kind == SV10E_HOLD && coop_first_char >= 0x10000u && coop_va_ok(coop_first_char, 0x500u)) {   /* (F10F) the ground's mark, 5 u off it */
        extern void xbox_PresentMap(float m[5]);
        static uint32_t el2;
        uint32_t p1 = coop_first_char; float pm[5], kk, fx, fy, hx = 0.0f, hy = 0.0f, dx, dy; int ok = 1;
        dx = sv10e_p[0] - MEMF(p1 + 0xF0); dy = sv10e_p[1] - MEMF(p1 + 0xF4);
        if (dx * dx + dy * dy < 5.0f * 5.0f) return;
        if (!el2) el2 = xbox_ContiguousAlloc(0xDCu, 16u);
        if (!el2) return;
        if (coop_project(sv10e_p[0], sv10e_p[1], sv10e_p[2] + 1.0f, &fx, &fy) && fx >= 30.0f && fx <= 610.0f && fy >= FIN2_TOP && fy <= 460.0f) {
            xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
            hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
        } else ok = sv9z_edge(MEMF(p1 + 0xF0), MEMF(p1 + 0xF4), sv10e_p[0], sv10e_p[1], 245.0f, 180.0f, &hx, &hy, NULL);   /* (out of sight: at the edge, its way) */
        if (!ok) return;
        sv9o_nudge(&hx, &hy);   /* (F9O) */
        snprintf(t, sizeof t, tt_mode_text("HOLD HERE %d", "AGUANTA AQUI %d"), (int)sqrtf(dx * dx + dy * dy));
        coop_el_copy(el2, tmpl);
        MEM32(el2 + 8) = (uint32_t)(int32_t)(hx - 80.0f); MEM32(el2 + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
        MEM32(el2 + 0x10) = 160u; MEM32(el2 + 0x14) = 24u; MEM32(el2 + 0x20) = sv10e_out && ((now / 200u) & 1u) ? 0xFF40A0FFu : 0xFF40FF80u;   /* (green; orange blink when off) */
        coop_el_text(el2, t); MEM8(el2 + 0x24) = 1; coop_el_draw(el2);
    }
}
static int sv9l_hud(char *t, int n, uint32_t now)
{
    int r;
    if (n < 16 || !sv9l_on() || !sv9l_until || (int32_t)(sv9l_until - now) <= 0) return 0;
    r = snprintf(t, (size_t)n, tt_mode_text(" - OIL %u", " - ACEITE %u"), (sv9l_until - now) / 1000u + 1u);
    if (r < 0) { t[0] = 0; return 0; }
    return r < n ? r : n - 1;
}
static void sv9l_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(); float pm[5], kk, fx, fy, hx, hy; char t[24];
    if (!sv9l_on() || !sv9l_until || (int32_t)(sv9l_until - now) <= 0 || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(sv9l_p[0], sv9l_p[1], sv9l_p[2] + 0.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(hx >= 40.0f && hx <= 600.0f && hy >= 30.0f && hy <= 450.0f)) return;
    snprintf(t, sizeof t, tt_mode_text("OIL %u", "ACEITE %u"), (sv9l_until - now) / 1000u + 1u);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = (now / 200u) & 1u ? 0xFF40A0FFu : 0xFF3060FFu;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9V) the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows */
static int sv9v_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9V"); }
static void sv9v_kill(uint32_t e, int el, int boss)
{
    float x, y, z;
    if (!sv9v_on() || !(el || boss) || sv_wave - sv_base < 2 || sv9v_wave == sv_wave || sv9v_until || sv9v_dur > 0.0f || sv9v_parts >= 3) return;
    if (e < 0x10000u || !coop_va_ok(e, 0x100u)) return;
    x = MEMF(e + 0xF0); y = MEMF(e + 0xF4); z = MEMF(e + 0xF8);
    if (!(x == x) || !(y == y) || !(z == z) || fabsf(x) > 5000.0f || fabsf(y) > 5000.0f || fabsf(z) > 5000.0f) return;
    sv9v_p[0] = x; sv9v_p[1] = y; sv9v_p[2] = z;
    sv9v_wave = sv_wave; sv9v_until = (coop_now() + 40000u) | 1u;
    vs_notice_post(tt_mode_text("A SHIELD PIECE HAS FALLEN", "HA CAIDO UNA PIEZA DEL ESCUDO"), 2000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9V] piece dropped wave %d at %.0f %.0f %.0f boss %d parts %d\n", sv_wave, x, y, z, boss, sv9v_parts);
}
static void sv9v_frame(uint32_t now)
{
    int w; char t[48];
    if (!sv9v_on() || !sv9v_until || sv_over) return;
    if ((int32_t)(now - sv9v_until) >= 0) {
        sv9v_until = 0;
        vs_notice_post(tt_mode_text("THE SHIELD PIECE IS LOST", "LA PIEZA DEL ESCUDO SE PIERDE"), 1400u, 0, 0xFF909090u, 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9V] piece lost wave %d parts %d\n", sv_wave, sv9v_parts);
        return;
    }
    if (vs_state != 0) return;
    for (w = 0; w < 2; w++) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, dz;
        if (h < 0x10000u || !coop_va_ok(h, 0x500u) || coop_down[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        dx = MEMF(h + 0xF0) - sv9v_p[0]; dy = MEMF(h + 0xF4) - sv9v_p[1]; dz = MEMF(h + 0xF8) - sv9v_p[2];
        if (dx * dx + dy * dy > 6.25f || dz * dz > 9.0f) continue;
        sv9v_until = 0;
        if (++sv9v_parts >= 3) {
            sv9v_parts = 0; sv9v_owner = w;
            sv9v_dur0 = sv9v_dur = 8.0f * (50.0f + 10.0f * (float)sv_wave);
            if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("SHIELD OF ROHAN FORGED!", "ESCUDO DE ROHAN FORJADO!"));
            else snprintf(t, sizeof t, tt_mode_text("P%d: SHIELD OF ROHAN FORGED!", "P%d: ESCUDO DE ROHAN FORJADO!"), w + 1);
            vs_big_next = 0xFF40C0FFu; vs_say_big(t, 1800u); sv_msg_until = now + 1800u;
            sv_sfx25(3);
        } else {
            snprintf(t, sizeof t, tt_mode_text("SHIELD PIECE %d/3", "PIEZA DEL ESCUDO %d/3"), sv9v_parts);
            vs_notice_post(t, 1800u, 0, 0xFF40FF80u, 1);   /* (green) */
        }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9V] piece taken by P%d wave %d parts %d shield %.0f\n", w + 1, sv_wave, sv9v_parts, sv9v_dur);
        return;
    }
}
static float sv9v_absorb(int victim, float d)
{
    float a;
    if (!sv9v_on() || !(sv9v_dur > 0.0f) || victim != sv9v_owner || !(d > 0.0f)) return d;
    a = d * 0.4f; if (a > sv9v_dur) a = sv9v_dur;
    sv9v_dur -= a;
    if (sv9v_dur < 1.0f) {
        sv9v_dur = 0.0f; sv9v_owner = -1;
        vs_notice_post(tt_mode_text("THE SHIELD BREAKS", "EL ESCUDO SE ROMPE"), 1800u, 0, 0xFF3030FFu, 1);   /* (red) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9V] shield broken wave %d\n", sv_wave);
    }
    return d - a;
}
static void sv9v_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t now = coop_now(); float pm[5], kk, fx, fy, hx, hy; char t[24];
    if (!sv9v_on() || !sv9v_until || (int32_t)(sv9v_until - now) <= 0 || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views()) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(sv9v_p[0], sv9v_p[1], sv9v_p[2] + 1.0f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    if (!(hx >= 40.0f && hx <= 600.0f && hy >= 30.0f && hy <= 450.0f)) return;
    snprintf(t, sizeof t, tt_mode_text("PIECE %u", "PIEZA %u"), (sv9v_until - now) / 1000u + 1u);
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 60.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 12.0f);
    MEM32(el + 0x10) = 120u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = (now / 250u) & 1u ? 0xFF40C0FFu : 0xFFFFF0C0u;
    coop_el_text(el, t); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9M) the banner bearer */
static uint32_t sv9m_tick; static int sv9m_heals;
static int sv9m_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF9M"); }
static void sv9m_frame(uint32_t now)
{
    int i, played = sv_wave - sv_base;
    if (!sv9m_on() || vs_state != 0 || sv_over) return;
    if (sv9m_e) {
        float bx, by; int j = sv_find(sv9m_e);
        if (j < 0 || !sv_standing(sv9m_e) || !coop_va_ok(sv9m_e, 0x500u)) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9M] bearer %08X gone (not slain by a hero) heals %d\n", sv9m_e, sv9m_heals);
            sv9m_e = 0; return;
        }
        if (now - sv9m_tick < 500u) return;
        sv9m_tick = now;
        bx = MEMF(sv9m_e + 0xF0); by = MEMF(sv9m_e + 0xF4);
        for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
            uint32_t e = sv_f[i].e; float dx, dy; int32_t h, mx, d;
            if (e == sv9m_e || e == sv_boss_e || !sv_standing(e) || !coop_va_ok(e, 0x500u)) continue;
            dx = MEMF(e + 0xF0) - bx; dy = MEMF(e + 0xF4) - by;
            if (dx * dx + dy * dy > 144.0f) continue;
            h = (int32_t)MEM32(e + 0x2FC); mx = sv_f[i].hp0 > 0 ? sv_f[i].hp0 : (int32_t)MEM32(e + 0x300);
            if (h <= 0 || h >= mx) continue;
            d = mx / 50; if (d < 1) d = 1;
            h = h + d > mx ? mx : h + d;
            MEM32(e + 0x2FC) = (uint32_t)h; sv_f[i].last_hp = h; ++sv9m_heals;
        }
        return;
    }
    if (sv9m_wave == sv_wave || played < 5 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need - 4) return;
    if (now - vs_round_t0 < 20000u || coop_first_char < 0x10000u) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    sv9m_wave = sv_wave;   /* (one try a wave) */
    if (svdir_full("banner")) return;
    if (sv_rand() & 1u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F9M] no banner wave %d\n", sv_wave); return; }
    {
        int k, start = sv_nf > 0 ? (int)(sv_rand() % (uint32_t)sv_nf) : 0; float x0 = MEMF(coop_first_char + 0xF0), y0 = MEMF(coop_first_char + 0xF4);
        for (k = 0; k < sv_nf && k < SV_MAXF; k++) {
            int i2 = (start + k) % sv_nf; uint32_t e = sv_f[i2].e; float dx, dy, d2;
            if (i2 >= SV_MAXF || e == sv_boss_e || sv10q_taken(e) || sv_f[i2].elite || !sv_standing(e) || !coop_va_ok(e, 0x500u) || coop_is_lurtz(e)) continue;   /* (F10Q) */
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; d2 = dx * dx + dy * dy;
            if (d2 < 15.0f * 15.0f || d2 > 45.0f * 45.0f) continue;
            sv9m_e = e; sv9m_tick = now; sv9m_heals = 0; svdir_mark(now);
            vs_notice_post(tt_mode_text("BANNER BEARER: HE HEALS THEM - KILL HIM!", "PORTAESTANDARTE: CURA A LOS SUYOS - MATALO!"), 2400u, 1, 0xFFFF60C0u, 1);   /* (purple, ABGR) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9M] bearer %08X at %.1f u wave %d\n", e, sqrtf(d2), sv_wave);
            return;
        }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9M] no orc for the banner wave %d\n", sv_wave);
    }
}
static void sv9m_kill(uint32_t e, int who)
{
    char t[48]; int i, b = 200 + 20 * (sv_wave - sv_base), hit = 0; float bx, by;
    if (!sv9m_on() || !e || e != sv9m_e) return;
    sv9m_e = 0; ++sv9m_n;
    if (b > 600) b = 600;
    bx = MEMF(e + 0xF0); by = MEMF(e + 0xF4);
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {   /* (the banner falls: they falter) */
        uint32_t o = sv_f[i].e; float dx, dy; int32_t h;
        if (o == e || o == sv_boss_e || !sv_standing(o) || !coop_va_ok(o, 0x500u)) continue;
        dx = MEMF(o + 0xF0) - bx; dy = MEMF(o + 0xF4) - by;
        if (dx * dx + dy * dy > 144.0f) continue;
        h = (int32_t)MEM32(o + 0x2FC); if (h <= 1) continue;
        h -= h / 4; if (h < 1) h = 1;
        MEM32(o + 0x2FC) = (uint32_t)h; sv_f[i].last_hp = h; ++hit;
    }
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("BANNER DOWN! +%d", "ESTANDARTE CAIDO! +%d"), b); }
    else snprintf(t, sizeof t, "%s", tt_mode_text("BANNER DOWN!", "ESTANDARTE CAIDO!"));
    vs_notice_post(t, 1800u, 1, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9M] P%d slew the bearer %08X wave %d heals %d faltered %d\n", who + 1, e, sv_wave, sv9m_heals, hit);
}
static void sv9m_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t e = sv9m_e; float pm[5], kk, fx, fy, hx, hy;
    if (!sv9m_on() || !e || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(e, 0x500u) || !sv_standing(e)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx;   /* (off screen: at its edge) */
    hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 34.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u; MEM32(el + 0x20) = 0xFFFF60C0u;
    coop_el_text(el, tt_mode_text("BANNER", "ESTANDARTE")); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
/* (F9W) the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you */
static int sv9w_on(void) { return sv9c_on() && !getenv("TT_VS_OLDF9W"); }
static void sv9w_kill(uint32_t e, int who)   /* (in sv_kill: the blast waits for the next frame) */
{
    if (!sv9w_on() || !e || e != sv9w_e) return;
    sv9w_e = 0; sv9w_pend = 1; sv9w_self = 0;
    sv9w_p[0] = MEMF(e + 0xF0); sv9w_p[1] = MEMF(e + 0xF4); sv9w_p[2] = MEMF(e + 0xF8);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] P%d slew the sapper %08X wave %d\n", who + 1, e, sv_wave);
}
static void sv9w_blast(uint32_t now)
{
    uint32_t p1 = coop_first_char; int i, w, hit = 0, heroes = 0, b; char t[64];
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t o = sv_f[i].e, args[2]; float dx, dy, dz; int32_t h, mx, d;
        if (!sv_standing(o) || !coop_va_ok(o, 0x530u)) continue;
        dx = MEMF(o + 0xF0) - sv9w_p[0]; dy = MEMF(o + 0xF4) - sv9w_p[1]; dz = MEMF(o + 0xF8) - sv9w_p[2];
        if (dx * dx + dy * dy > 49.0f || dz * dz > 16.0f) continue;
        h = (int32_t)MEM32(o + 0x2FC); mx = (int32_t)MEM32(o + 0x300);
        if (h <= 0) continue;
        if (mx < h) mx = h;
        d = mx * (o == sv_boss_e ? 20 : 60) / 100; if (d < 1) d = 1;
        if (p1 < 0x10000u) { if (h - d < 1) d = h - 1; if (d <= 0) continue; MEM32(o + 0x2FC) = (uint32_t)(h - d); sv_f[i].last_hp = h - d; ++hit; continue; }
        args[0] = (uint32_t)d; args[1] = 0;
        MEM32(o + 0x4BC) = p1; MEM8(o + 0x526) = 1; coop_lastdmg_note(o, 1);
        tt_gcall(0x00084220u, o, 2, args);
        ++hit;
    }
    if (sv9w_self) for (w = 0; w < 2; w++) {
        uint32_t hh = w ? coop_p2 : coop_first_char; float dx, dy, dz; int32_t h, mx, d;
        if (hh < 0x10000u || !coop_va_ok(hh, 0x500u) || coop_down[w] || vs_fell[w]) continue;
        dx = MEMF(hh + 0xF0) - sv9w_p[0]; dy = MEMF(hh + 0xF4) - sv9w_p[1]; dz = MEMF(hh + 0xF8) - sv9w_p[2];
        if (dx * dx + dy * dy > 25.0f || dz * dz > 16.0f) continue;
        h = (int32_t)MEM32(hh + 0x2FC); mx = (int32_t)MEM32(hh + 0x300);
        if (h <= 1) continue;
        if (mx < h) mx = h;
        d = mx * 35 / 100; if (h - d < 1) d = h - 1;
        MEM32(hh + 0x2FC) = (uint32_t)(h - d); ++heroes;
    }
    sv_sfx25(4);
    if (sv9w_self) {
        snprintf(t, sizeof t, tt_mode_text("THE SAPPER GOES OFF! %d ORCS CAUGHT", "EL ZAPADOR ESTALLA A TU LADO! %d ORCOS"), hit);
        vs_notice_post(t, 2000u, 1, 0xFF3030FFu, 1);   /* (red) */
    } else {
        b = 150 + 20 * (sv_wave - sv_base); if (b > 600) b = 600;
        if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("SAPPER DOWN! %d CAUGHT +%d", "ZAPADOR ABATIDO! %d ALCANZADOS +%d"), hit, b); }
        else snprintf(t, sizeof t, tt_mode_text("SAPPER DOWN! %d CAUGHT", "ZAPADOR ABATIDO! %d ALCANZADOS"), hit);
        vs_notice_post(t, 2000u, 1, 0xFF40FF80u, 1);   /* (green) */
        ++sv9w_n;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] blast wave %d self %d orcs %d heroes %d at %.0f %.0f %.0f t %u\n", sv_wave, sv9w_self, hit, heroes, sv9w_p[0], sv9w_p[1], sv9w_p[2], now - vs_round_t0);
}
static void sv9w_frame(uint32_t now)
{
    int played = sv_wave - sv_base, w, near_ = 0;
    if (!sv9w_on() || vs_state != 0 || sv_over) { sv9w_e = 0; sv9w_pend = 0; return; }
    if (sv9w_pend) { sv9w_pend = 0; sv9w_blast(now); return; }
    if (sv9w_e) {
        uint32_t e = sv9w_e;
        if (sv_find(e) < 0 || !sv_standing(e) || !coop_va_ok(e, 0x530u)) {
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] sapper %08X gone (not slain by a hero)\n", e);
            sv9w_e = 0; return;
        }
        for (w = 0; w < 2; w++) {
            uint32_t hh = w ? coop_p2 : coop_first_char; float dx, dy, dz;
            if (hh < 0x10000u || !coop_va_ok(hh, 0x500u) || coop_down[w] || vs_fell[w]) continue;
            dx = MEMF(hh + 0xF0) - MEMF(e + 0xF0); dy = MEMF(hh + 0xF4) - MEMF(e + 0xF4); dz = MEMF(hh + 0xF8) - MEMF(e + 0xF8);
            if (dx * dx + dy * dy <= 9.0f && dz * dz <= 9.0f) near_ = 1;
        }
        if (!near_) { sv9w_fuse_t = 0; return; }
        if (!sv9w_fuse_t) {
            sv9w_fuse_t = now | 1u;
            vs_notice_post(tt_mode_text("THE SAPPER LIGHTS THE FUSE! GET AWAY!", "EL ZAPADOR ENCIENDE LA MECHA! APARTATE!"), 1200u, 1, 0xFF3030FFu, 1);
            return;
        }
        if (now - sv9w_fuse_t < 1200u) return;
        {   uint32_t args[2]; int32_t h = (int32_t)MEM32(e + 0x2FC);
            sv9w_e = 0; sv9w_fuse_t = 0; sv9w_self = 1;
            sv9w_p[0] = MEMF(e + 0xF0); sv9w_p[1] = MEMF(e + 0xF4); sv9w_p[2] = MEMF(e + 0xF8);
            sv9w_blast(now);
            if (h > 0 && sv_standing(e) && coop_va_ok(e, 0x530u)) {   /* (he goes with it) */
                args[0] = (uint32_t)((int32_t)MEM32(e + 0x2FC) > 0 ? MEM32(e + 0x2FC) : 1u); args[1] = 0;
                if (coop_first_char >= 0x10000u) { MEM32(e + 0x4BC) = coop_first_char; MEM8(e + 0x526) = 1; coop_lastdmg_note(e, 1); }
                tt_gcall(0x00084220u, e, 2, args);
            }
        }
        return;
    }
    if (sv9w_wave == sv_wave || played < 4 || sv_boss_required || sv_need <= 0 || sv_kills >= sv_need - 4) return;
    if (now - vs_round_t0 < 12000u || coop_first_char < 0x10000u) return;
    if (svdir_hold(now)) return;   /* (F10G) */
    sv9w_wave = sv_wave;   /* (one try a wave) */
    if (svdir_full("sapper")) return;
    if (sv_rand() & 1u) { if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] no sapper wave %d\n", sv_wave); return; }
    {
        int k, start = sv_nf > 0 ? (int)(sv_rand() % (uint32_t)sv_nf) : 0; float x0 = MEMF(coop_first_char + 0xF0), y0 = MEMF(coop_first_char + 0xF4);
        for (k = 0; k < sv_nf && k < SV_MAXF; k++) {
            int i2 = (start + k) % sv_nf; uint32_t e = sv_f[i2].e; float dx, dy, d2;
            if (i2 >= SV_MAXF || e == sv_boss_e || e == sv9m_e || e == sv9d_car || sv10q_taken(e) || sv_f[i2].elite || !sv_standing(e) || !coop_va_ok(e, 0x530u) || coop_is_lurtz(e)) continue;   /* (F10Q) */
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; d2 = dx * dx + dy * dy;
            if (d2 < 18.0f * 18.0f || d2 > 45.0f * 45.0f) continue;
            sv9w_e = e; sv9w_fuse_t = 0; svdir_mark(now);
            vs_notice_post(tt_mode_text("A SAPPER WITH ORTHANC'S FIRE: KILL HIM FROM AFAR!", "ZAPADOR CON FUEGO DE ORTHANC: MATALO DE LEJOS!"), 2600u, 1, 0xFF3030FFu, 1);
            if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] sapper %08X at %.1f u wave %d\n", e, sqrtf(d2), sv_wave);
            return;
        }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F9W] no orc for the sapper wave %d\n", sv_wave);
    }
}
static void sv9w_draw(uint32_t tmpl)
{
    extern void xbox_PresentMap(float m[5]); extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    uint32_t e = sv9w_e, now = coop_now(); float pm[5], kk, fx, fy, hx, hy;
    if (!sv9w_on() || !e || sv_over || vs_state != 0 || tmpl < 0x10000u || tt_split_marks_views() || !coop_va_ok(e, 0x500u) || !sv_standing(e)) return;
    if (!el) el = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!el) return;
    if (!coop_project(MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8) + 7.5f, &fx, &fy)) return;
    xbox_PresentMap(pm); kk = pm[4] > 1.0f ? pm[4] : 1.0f;
    hx = 320.0f + (fx - 320.0f) * kk; hy = 240.0f + (fy - 240.0f) / 0.93f;
    hx = hx < 80.0f ? 80.0f : hx > 560.0f ? 560.0f : hx;   /* (off screen: at its edge) */
    hy = hy < 120.0f ? 120.0f : hy > 420.0f ? 420.0f : hy;
    sv9o_nudge(&hx, &hy);   /* (F9O) */
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(int32_t)(hx - 70.0f); MEM32(el + 0xC) = (uint32_t)(int32_t)(hy - 34.0f);
    MEM32(el + 0x10) = 140u; MEM32(el + 0x14) = 24u;
    MEM32(el + 0x20) = (now / (sv9w_fuse_t ? 100u : 300u)) & 1u ? 0xFF3030FFu : 0xFF40A0FFu;   /* (red / orange; fast with the fuse lit) */
    coop_el_text(el, tt_mode_text("SAPPER", "ZAPADOR")); MEM8(el + 0x24) = 1; coop_el_draw(el);
}
static void sv30_buy(void)
{
    uint32_t h, args[3], o; int id, cost, k;
    if (sv9l_istrap()) { sv9l_buy(); return; }   /* (F9L) */
    if (sv9d_issharp()) { sv9d_buy(); return; }   /* (F9D) */
    if (sv9c_isbox()) { sv9c_box(); return; }   /* (F9C) */
    cost = sv30_prices[sv30_row];
    h = (coop_hero_rec() - 0x4AB598u) / 0x348u;
    if (sv30_points < (double)cost) { sv_msg(tt_mode_text("NOT ENOUGH POINTS", "FALTAN PUNTOS"), 900u); return; }
    if (sv30_row == 0) {
        id = sv30_combo(h);
        if (id < 0) { sv_msg(tt_mode_text("COMBO: TRY OTHER ATTACKS", "COMBO: PRUEBA OTROS ATAQUES"), 1200u); return; }
        args[0] = (uint32_t)id; args[1] = 1; args[2] = h;
        tt_gcall(0x000D2570u, 0, 3, args);
        if (!MEM8(0x4AC5B0u + h * 0x50u + (uint32_t)id)) return;
        sv30_bought[h][id] = 1;
        sv30_changed = 1;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] combo unlocked hero %u id %d D2570 verified 1\n", h, id);
    } else if (sv30_row == 1) {
        if (vs_npk_out >= 24) { sv_msg(tt_mode_text("NO POTIONS AVAILABLE", "NO HAY POCIONES DISPONIBLES"), 900u); return; }
        o = vs_pk_spawn(MEMF(coop_first_char + 0xF0), MEMF(coop_first_char + 0xF4),
            MEMF(coop_first_char + 0xF8) + 0.5f, 0);
        if (!o) { sv_msg(tt_mode_text("NO POTIONS AVAILABLE", "NO HAY POCIONES DISPONIBLES"), 900u); return; }
        /* One bottle, native health kind 0; no immortal shop stock. */
        MEMF(o + 0x430) = 4.0f; MEMF(o + 0x434) = 6.0f;
    } else {
        k = sv30_row - 2;
        if (sv_noup() || sv_up[0][k] >= 3) { sv_msg(tt_mode_text("UPGRADE UNAVAILABLE", "MEJORA NO DISPONIBLE"), 900u); return; }
        sv_up[0][k]++;
        if (k == SVU_ARCHER) sv_ammo_add(0, 10);
    }
    sv30_points -= (double)cost;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] buy site %d row %d price %d points %.3f\n",
        sv30_site, sv30_row, cost, sv30_points);
}
static void sv30_frame(void)
{
    uint32_t port, held, press; XBOX_INPUT_STATE st;
    int i, zone, oldsite, price; float p[3], dx, dy, dz;
    if (!sv30_enabled(NULL)) { sv30_text[0] = 0; return; }
    if (!sv26_ready26 || !coop_va_ok(coop_first_char, 0x500u) ||
        (int32_t)MEM32(coop_first_char + 0x2FCu) <= 0 || coop_down[0] || vs_fell[0]) {
        sv30_menu = 0; c6e_any = 0; sv30_text[0] = 0; sv30_buttons = 0xFFFFFFFFu; return;
    }
    port = MEM32(0x1CB8B4u); if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) == 0) {
        held = (st.Gamepad.bAnalogButtons[2] > 64 ? 4u : 0u)
            | (st.Gamepad.bAnalogButtons[1] > 64 ? 8u : 0u)
            | (st.Gamepad.wButtons & 3u)
            | (c6e_on() && (st.Gamepad.wButtons & 0x20u) ? 16u : 0u);   /* (C6E) BACK */
        press = held & ~sv30_buttons;
        sv30_buttons = held;
    } else {
        press = 0;
        sv30_buttons = 0xFFFFFFFFu;
    }
    sv26_xyz26(coop_first_char, p); oldsite = sv30_site; sv30_site = -1;
    sv30_probe_gate(p);
    if (sv30_enabled("TT_VS_SVNOSHOP") && (!sv30_sitetry || coop_now() - sv30_sitetry >= 1000u)) {
        sv30_sitetry = coop_now() | 1u;
        for (i = 0; i < 3; i++) if (!sv30_siteok[i]) {
            zone = i == 0 ? 1 : i == 1 ? 2 : sv26_total26();
            sv30_siteok[i] = sv30_shop_point(zone, sv30_sites[i]);
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] shop site %d zone %d ground %d at %.2f %.2f %.2f\n",
                i, zone, sv30_siteok[i], sv30_sites[i][0], sv30_sites[i][1], sv30_sites[i][2]);
        }
    }
    if (sv30_enabled("TT_VS_SVNOSHOP")) for (i = 0; i < 3; i++) {
        zone = i == 0 ? 1 : i == 1 ? 2 : sv26_total26();
        if (zone > sv26_open26 || !sv30_siteok[i]) continue;
        dx = p[0] - sv30_sites[i][0]; dy = p[1] - sv30_sites[i][1];
        dz = p[2] - sv30_sites[i][2];
        if (dx * dx + dy * dy + dz * dz <= 16.0f) { sv30_site = i; break; }
    }
    if (!(c6e_any && sv30_menu) && (oldsite != sv30_site || sv30_site < 0)) sv30_menu = 0;
    if (!sv30_menu) c6e_any = 0;
    sv30_neargate = (!sv30_gatefree() || c6e_on()) && sv30_atgate(p);   /* (C6E: the gate for sale even while waves open it free) */
    /* Gate priority over opening a shop; an already-open menu owns its presses. */
    if (!sv30_menu && sv30_neargate && (press & 4u)) {
        price = 300 * sv26_open26;
        if (sv30_gate_ready() && sv30_points >= (double)price) {
            sv30_points -= (double)price; sv26_open26++;
            if (!getenv("TT_VS_OLDF8G")) {   /* (F8G) say it */
                char z8[48];
                snprintf(z8, sizeof z8, tt_mode_text("ZONE %d OPEN: POINTS X1.5 THERE", "ZONA %d ABIERTA: PUNTOS X1,5 ALLI"), sv26_open26);
                vs_big_next = 0xFF40FF80u; vs_say_big(z8, 2200u); sv_sfx25(3);
            }
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] gate paid zone %d price %d points %.3f at %.2f %.2f %.2f\n",
                sv26_open26, price, sv30_points, p[0], p[1], p[2]);
        } else {
            char f8d[48];   /* (F8D) how many points are missing */
            if (sv30_gate_ready() && !getenv("TT_VS_OLDF8D"))
                snprintf(f8d, sizeof f8d, tt_mode_text("%d MORE POINTS NEEDED", "FALTAN %d PUNTOS"),
                    price - (int)sv30_points > 1 ? price - (int)sv30_points : 1);
            else snprintf(f8d, sizeof f8d, "%s", sv30_gate_ready() ? tt_mode_text("NOT ENOUGH POINTS", "FALTAN PUNTOS")
                : tt_mode_text("CLEAR MORE WAVES", "COMPLETA MAS OLEADAS"));
            sv_msg(f8d, 1400u);
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] gate denied ready %d price %d points %.3f\n",
                sv30_gate_ready(), price, sv30_points);
        }
    } else if (sv30_menu) {
        int rows = sv9d_rows();   /* (F9C) the box, (F9D) the blade */
        if ((press & 8u) || (c6e_any && (press & 16u))) { sv30_menu = 0; c6e_any = 0; }
        else {
            if (press & 1u) sv30_row = (sv30_row + rows - 1) % rows;
            if (press & 2u) sv30_row = (sv30_row + 1) % rows;
            if (press & 4u) sv30_buy();
        }
    } else if (c6e_on() && (press & 16u) && sv30_enabled("TT_VS_SVNOSHOP")) {   /* (C6E) BACK: the shop here */
        sv30_menu = 1; c6e_any = 1;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[C6E] shop open anywhere points %.0f\n", sv30_points);
    } else if (sv30_site >= 0 && (press & 4u)) {
        sv30_menu = 1;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] shop open site %d zone %d live_time 1\n",
            sv30_site, sv30_site == 0 ? 1 : sv30_site == 1 ? 2 : sv26_total26());
    }
    if (sv30_menu) {
        static const char *const names_en[6] = {
            "COMBO", "1 POTION", "ARMOUR", "LIFE LEECH", "ARROWS", "REVIVE"
        };
        if (sv30_row < 0 || sv30_row >= sv9d_rows()) sv30_row = 0;
        if (sv9l_istrap()) sv9l_text(); else   /* (F9L) */
        if (sv9d_issharp()) sv9d_text(); else   /* (F9D) */
        if (sv9c_isbox()) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - %s %d - ^v X B", "PUNTOS %d - %s %d - ^v X B"),
            (int)sv30_points, sv9t_price() < SV9C_PRICE ? tt_mode_text("BOX AT THE FAIR", "COFRE DE FERIA") : tt_mode_text("MYSTERY BOX", "COFRE MISTERIOSO"), sv9t_price());   /* (F9C) (F9T) */
        else
        snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d - %s %d - ^v X B", "PUNTOS %d - %s %d - ^v X B"),
            (int)sv30_points, tt_mode_text(names_en[sv30_row], sv30_names[sv30_row]), sv30_prices[sv30_row]);
    }
    else if (sv30_neargate && !getenv("TT_VS_SVNOGATEHINT"))
        snprintf(sv30_text, sizeof sv30_text, tt_mode_text("ZONE LOCKED | %d POINTS | %s", "ZONA CERRADA | %d PUNTOS | %s"),
            300 * sv26_open26, sv30_gate_ready() ? tt_mode_text("# OPEN", "# ABRIR") : tt_mode_text("# OPEN AFTER WAVES", "# ABRIR TRAS OLEADAS"));
    else if (sv30_neargate) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d | # OPEN (%d)%s", "PUNTOS %d | # ABRIR (%d)%s"),
        (int)sv30_points, 300 * sv26_open26, sv30_gate_ready() ? "" : tt_mode_text(" MORE WAVES NEEDED", " FALTAN RONDAS"));
    else if (sv30_site >= 0) snprintf(sv30_text, sizeof sv30_text,
        tt_mode_text("X SHOP - %d POINTS", "X COMPRAR - %d PUNTOS"), (int)sv30_points);
    else if (sv26_open26 < sv26_total26()) {
        int interval = sv26_option26("TT_VS_SV26OPEN", 3, 1, 100000);
        if (sv30_gate_ready()) snprintf(sv30_text, sizeof sv30_text, "ZONA %d: BUSCA EL LIMITE | %d PUNTOS",
            sv26_open26 + 1, 300 * sv26_open26);
        else snprintf(sv30_text, sizeof sv30_text, "OLEADA %d | QUEDAN %d | ZONA %d EN %d OLEADAS",
            sv_wave, sv_need > sv_kills ? sv_need - sv_kills : 0,
            sv26_open26 + 1, interval - sv26_completed26 % interval);
    } else snprintf(sv30_text, sizeof sv30_text, "OLEADA %d | QUEDAN %d | ZONAS ABIERTAS",
        sv_wave, sv_need > sv_kills ? sv_need - sv_kills : 0);
    /* The shop owns this banner too; keep its idle form as short as the HUD. */
    if (!getenv("TT_VS_SVOLDHUD") && !sv30_menu && !sv30_neargate && sv30_site < 0)
        snprintf(sv30_text, sizeof sv30_text, c6e_on() ? tt_mode_text("WAVE %d - %d LEFT - %d PTS (BACK SHOP)", "OLEADA %d - QUEDAN %d - %d PTS (BACK TIENDA)")
            : tt_mode_text("WAVE %d - %d LEFT", "OLEADA %d - QUEDAN %d"),
            sv_wave, sv_need > sv_kills ? sv_need - sv_kills : 0, (int)sv30_points);   /* (C6E: the points shown; an extra argument unused before) */
    if (!getenv("TT_VS_OLDF8F") && !getenv("TT_VS_SVOLDHUD") && !sv30_menu && !sv30_neargate && sv30_site < 0
        && sv26_on() && vs_state == 0 && !sv_over) {   /* (F8F) no orc near for 4 s: which way they are */
        static uint32_t far8f;
        sv26_enemy26 *s8; float bd = 1e9f, bp[3] = { 0.0f, 0.0f, 0.0f }; int bw = 0, w8;
        for (s8 = sv26_enemies26; s8; s8 = s8->next) {
            float q[3], d;
            if (!sv26_active(s8->e)) continue;
            q[0] = MEMF(s8->e + 0xF0); q[1] = MEMF(s8->e + 0xF4); q[2] = MEMF(s8->e + 0xF8);
            d = sv_near_d(q, &w8);
            if (d < bd) { bd = d; bw = w8; bp[0] = q[0]; bp[1] = q[1]; bp[2] = q[2]; }
        }
        if (bd > 25.0f && bd < 1e8f) { if (!far8f) far8f = coop_now() | 1u; }
        else far8f = 0;
        if (far8f && coop_now() - far8f >= 4000u) {
            const char *d8 = sv_dir(bp, bw), *t8 = NULL;
            if (!strcmp(d8, "AHEAD")) t8 = tt_mode_text("AHEAD", "DELANTE");
            else if (!strcmp(d8, "BEHIND")) t8 = tt_mode_text("BEHIND", "DETRAS");
            else if (!strcmp(d8, "LEFT")) t8 = tt_mode_text("TO THE LEFT", "A LA IZQUIERDA");
            else if (!strcmp(d8, "RIGHT")) t8 = tt_mode_text("TO THE RIGHT", "A LA DERECHA");
            if (t8) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("WAVE %d - %d LEFT - ORCS %s", "OLEADA %d - QUEDAN %d - ORCOS %s"),
                sv_wave, sv_need > sv_kills ? sv_need - sv_kills : 0, t8);
        }
    }
    if (sv9_on() && !getenv("TT_VS_SVOLDHUD") && !sv30_menu && !sv30_neargate && sv30_site < 0
        && sv30_text[0] && vs_state == 0 && !sv_over) {   /* (F9A) "- IRA 7 - X2 15" */
        uint32_t n9 = coop_now(); char add9[64]; int u9 = 0;
        add9[0] = 0;
        if (sv9_ira_until && (int32_t)(sv9_ira_until - n9) > 0)
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %u", tt_mode_text("WRATH", "IRA"), (sv9_ira_until - n9) / 1000u + 1u);
        if (sv9t_until && sv9t_left > 0 && (int32_t)(sv9t_until - n9) > 0 && u9 < 40)   /* (F9T) */
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %dx %u", tt_mode_text("FAIR", "FERIA"), sv9t_left, (sv9t_until - n9) / 1000u + 1u);
        if (sv9x_on() && u9 < 40) {   /* (F9X) */
            if (sv9x_kind >= 0 && (int32_t)(sv9x_until - n9) > 0) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %u", sv9x_short(sv9x_kind), (sv9x_until - n9) / 1000u + 1u);
            else if (sv9x_have >= 0) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - ELIXIR %s", sv9x_short(sv9x_have));
        }
        if (sv9v_on() && u9 < 40) {   /* (F9V) */
            if (sv9v_dur > 0.0f && sv9v_dur0 > 0.0f) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %d%%", tt_mode_text("SHIELD", "ESCUDO"), (int)(100.0f * sv9v_dur / sv9v_dur0 + 0.5f));
            else if (sv9v_parts > 0) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %d/3", tt_mode_text("PIECES", "PIEZAS"), sv9v_parts);
        }
        if (sv10b_on() && sv10b_until && (int32_t)(sv10b_until - n9) > 0 && u9 < 40)   /* (F10B) */
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %u", tt_mode_text("ARCHERS", "ARQUEROS"), (sv10b_until - n9) / 1000u + 1u);
        if (sv9u_on() && u9 < 40) {   /* (F9U) */
            if (sv9u_charge >= SV9U_FULL) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s", tt_mode_text("PHIAL READY", "FRASCO LISTO"));
            else if (sv9u_charge > 0) u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %d%%", tt_mode_text("PHIAL", "FRASCO"), sv9u_charge);
        }
        if (sv9r_until && (int32_t)(sv9r_until - n9) > 0 && u9 < 40)   /* (F9R) */
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %u", tt_mode_text("CLOAK", "CAPA"), (sv9r_until - n9) / 1000u + 1u);
        if (sv_fury_until && (int32_t)(sv_fury_until - n9) > 0 && u9 < 40)
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - %s %u", tt_mode_text("FURY", "FURIA"), (sv_fury_until - n9) / 1000u + 1u);
        if (sv_double_until && (int32_t)(sv_double_until - n9) > 0 && u9 < 40)
            u9 += snprintf(add9 + u9, sizeof add9 - (size_t)u9, " - X2 %u", (sv_double_until - n9) / 1000u + 1u);
        if (u9 < 44) u9 += sv9b_hud(add9 + u9, (int)(sizeof add9) - u9, n9);   /* (F9B) */
        if (u9 < 40) u9 += sv9e_hud(add9 + u9, (int)(sizeof add9) - u9, n9);   /* (F9E) */
        if (u9 < 48) u9 += sv9g_hud(add9 + u9, (int)(sizeof add9) - u9);   /* (F9G) */
        if (u9 < 44) u9 += sv9k_hud(add9 + u9, (int)(sizeof add9) - u9, n9);   /* (F9K) */
        if (u9 < 46) u9 += sv9l_hud(add9 + u9, (int)(sizeof add9) - u9, n9);   /* (F9L) */
        if (u9 < 48) u9 += sv9n_hud(add9 + u9, (int)(sizeof add9) - u9, n9);   /* (F9N) */
        if (u9 > 0) {
            char *b9 = strstr(sv30_text, " (BACK");   /* (room for it: the shop's hint off meanwhile) */
            size_t l9;
            if (b9) *b9 = 0;
            l9 = strlen(sv30_text);
            if (l9 < sizeof sv30_text - 1) snprintf(sv30_text + l9, sizeof sv30_text - l9, "%s", add9);
        }
    }
    if (!getenv("TT_VS_OLDF8H") && !getenv("TT_VS_SVOLDHUD") && !sv30_menu && !sv30_neargate && sv30_site < 0
        && sv8h_t && coop_now() - sv8h_t < 1500u && sv8h_gain >= 1.0 && sv30_text[0]) {   /* (F8H) "+N" beside the points */
        char tmp8[128]; const char *p8 = strstr(sv30_text, " PTS");
        int g8 = (int)(sv8h_gain + 0.5);
        if (p8) snprintf(tmp8, sizeof tmp8, "%.*s +%d%s", (int)(p8 + 4 - sv30_text), sv30_text, g8, p8 + 4);
        else snprintf(tmp8, sizeof tmp8, "%s  +%d", sv30_text, g8);
        memcpy(sv30_text, tmp8, sizeof sv30_text); sv30_text[sizeof sv30_text - 1] = 0;
    }
    if (!sv30_enabled("TT_VS_SVNOPOINTS")) sv30_text[0] = 0;
}
static const char *sv30_banner(void)
{
    static uint32_t last;
    if (sv_on() && (getenv("TT_VS_SVOLDHUD") || vs_notice_live || getenv("TT_VS_NOMSGQUEUE"))
        && vs_text[0] && (int32_t)(coop_now() - vs_banner_until) < 0) {
        uint32_t remaining = vs_banner_until - coop_now();
        if (getenv("TT_VS_NOMSGQUEUE") && sv44_notice(vs_text, remaining)) { vs_text[0] = 0; vs_banner_until = 0; }
        else if (!getenv("TT_VS_NOMSGQUEUE")) return NULL;
    }
    if (!sv30_enabled(NULL) || vs_state != 0 || sv_over || !sv26_ready26
        || tt_vs_results_shown() || coop_now() - vs_round_t0 < 1200u) return NULL;
    if (sv30_neargate && !sv30_menu && !getenv("TT_VS_SVNOGATEHINT")) return NULL;
    /* Brief native notices (including denial) remain readable. */
    if ((getenv("TT_VS_NOMSGQUEUE") && coop_now() < sv_msg_until) || !sv30_text[0]) return NULL;
    if (getenv("TT_VS_SVLOG") && coop_now() - last >= 5000u) {
        last = coop_now(); tt_dbg("[SV30] hud menu %d row %d site %d gate %d: %s\n",
            sv30_menu, sv30_row, sv30_site, sv30_neargate, sv30_text);
    }
    return sv30_text;
}
static int sv30_text16(const char *t, uint16_t *u, int max)
{
    int i;
    if (t != sv30_text) return 0;
    for (i = 0; t[i] && i < max - 1; i++)
        u[i] = t[i] == '#' ? 0x25A1u : t[i] == '@' ? 0x25CBu : (uint8_t)t[i];
    u[i] = 0; return i;
}

static void sv30_gate_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t element, logged;
    uint32_t now = coop_now();
    char text[96];
    if (!sv30_enabled(NULL) || getenv("TT_VS_SVNOGATEHINT") || !sv30_neargate
        || sv30_menu || vs_state != 0 || sv_over || !sv26_ready26
        || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!element) element = xbox_ContiguousAlloc(0xDCu, 16u);
    if (!element) return;
    snprintf(text, sizeof text, tt_mode_text("X OPEN - %d POINTS%s",
        "X ABRIR - %d PUNTOS%s"),
        300 * sv26_open26, sv30_gate_ready() ? "" : tt_mode_text(" AFTER WAVES", " TRAS OLEADAS"));
    {   /* (F8D) the points you have, when short */
        int short8d = !getenv("TT_VS_OLDF8D") && sv30_gate_ready() && sv30_points < (double)(300 * sv26_open26);
        if (short8d) snprintf(text + strlen(text), sizeof text - strlen(text),
            tt_mode_text(" (YOU HAVE %d)", " (TIENES %d)"), (int)sv30_points);
    coop_el_copy(element, tmpl);
    MEM32(element + 8) = 90u; MEM32(element + 0xC) = getenv("TT_VS_SVOLDHUD") ? 400u : 313u;
    MEM32(element + 0x10) = 460u; MEM32(element + 0x14) = 32u;
    MEM32(element + 0x20) = short8d ? F8J_COL(0xFF40B0FFu) : 0xFF80D080u;   /* (F8D) orange when short (F8J: ABGR) */
    coop_el_text(element, text); MEM8(element + 0x24) = 1; coop_el_draw(element);
    }
    if (getenv("TT_VS_SVLOG") && (!logged || now - logged >= 1000u)) {
        logged = now;
        tt_dbg("[SV49] gate_hint t %u atgate 1 active 1 price %d ready %d\n",
            now, 300 * sv26_open26, sv30_gate_ready());
    }
}

static void sv26_complete(void)
{
    int interval = sv26_option26("TT_VS_SV26OPEN", 3, 1, 100000), z, w;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t e = w ? coop_p2 : coop_first_char;
        if (coop_va_ok(e, 0x500u)) sv26_xyz26(e, sv26_between26[w]);
    }
    sv26_completed26++; z = 1 + sv26_completed26 / interval;
    if (z > sv26_total26()) z = sv26_total26();
    if (z > sv26_open26 && sv30_gatefree()) {
        sv26_open26 = z;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV26] open zone %d/%d completed %d visited %d\n", z, sv26_total26(), sv26_completed26, sv26_visited26);
    }
}
static void sv26_hud(char *t, size_t n)
{
    if (!getenv("TT_VS_SVOLDHUD")) {
        sv13_status(t, n);   /* (SV13A) */
        return;
    }
    if (!sv44_play()) {
    int left = sv_need - sv_kills, interval = sv26_option26("TT_VS_SV26OPEN", 3, 1, 100000);
    if (left < 0) left = 0;
    if (sv26_open26 < sv26_total26()) snprintf(t, n, "RONDA %d QUEDAN %d | ZONA %d/%d SIGUIENTE EN %d RONDAS%s",
        sv_wave, left, sv26_open26, sv26_total26(), interval - sv26_completed26 % interval,
        coop_now() - sv26_block26 < 700u && sv26_block26 ? " | ZONA CERRADA" : "");
    else snprintf(t, n, "RONDA %d QUEDAN %d | ZONA %d/%d", sv_wave, left, sv26_open26, sv26_total26());

        return;
    }
    int left = sv_need - sv_kills, interval = sv26_option26("TT_VS_SV26OPEN", 3, 1, 100000);
    if (left < 0) left = 0;
    if (sv26_open26 >= sv26_total26()) snprintf(t, n, "OLEADA %d | QUEDAN %d | TODAS LAS ZONAS ABIERTAS", sv_wave, left);
    else if (sv30_gate_ready()) snprintf(t, n, "OLEADA %d | QUEDAN %d | ABRE ZONA %d: %d PUNTOS",
        sv_wave, left, sv26_open26 + 1, 300 * sv26_open26);
    else snprintf(t, n, "OLEADA %d | QUEDAN %d | ZONA %d SE ABRE EN %d OLEADAS",
        sv_wave, left, sv26_open26 + 1, interval - sv26_completed26 % interval);
}
/* B26 reuses B25's normalized XY step, bounded dt, ground ray and set_pm.
 * Eligibility stays in the ledger loop; every step needs B26 ground/views. */
/* (F4M) standoff rescue: see tools/b53/fix_F4M.py. TT_VS_OLDF4M=1 turns it off. */
static void sv28_flame(const float *p, float life);
static uint32_t sv_f4m_parks, sv_f4m_slides, sv_f4m_starts;
static int sv_f4m_on(void) { return !getenv("TT_VS_OLDF4M") && !sv44_play(); }
static int sv_f4m_step(sv26_enemy26 *s, float *p, uint32_t dt)
{
    static const float turns[7] = { 0.0f, 0.35f, -0.35f, 0.7f, -0.7f, 1.2f, -1.2f };
    float d0 = sv26_distance(p, 0), d1 = sv26_distance(p, 1), d = d1 < d0 ? d1 : d0, dx, dy, bd, step, q[3];
    uint32_t e = s->e, h = d1 < d0 ? coop_p2 : coop_first_char; int k;
    if (!dt || d >= 1e9f || d <= 2.8f) return 0;
    dx = MEMF(h + 0xF0) - p[0]; dy = MEMF(h + 0xF4) - p[1];
    bd = sqrtf(dx * dx + dy * dy);
    if (!(bd > 0.01f)) return 0;
    step = 3.5f * (float)dt / 1000.0f;
    if (step > bd - 2.5f) step = bd - 2.5f;
    if (!(step > 0.0f)) return 0;
    for (k = 0; k < 7; ++k) {
        float ca = cosf(turns[k]), sa = sinf(turns[k]), after;
        q[0] = p[0] + (dx * ca - dy * sa) / bd * step;
        q[1] = p[1] + (dx * sa + dy * ca) / bd * step; q[2] = p[2];
        if (!sv26_ground26(q, 1.5f, 3.0f) || fabsf(q[2] - p[2]) > 2.0f || !sv26_enemy_point26(q)) continue;
        after = sv26_distance(q, d1 < d0 ? 1 : 0);
        if (!(after < d)) continue;
        MEMF(e + 0xF0) = q[0]; MEMF(e + 0xF4) = q[1]; MEMF(e + 0xF8) = q[2];
        { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, q[0], q[1]); }
        memcpy(p, q, sizeof q);
        sv_f4m_slides++;
        return 1;
    }
    return 0;
}
static int sv26_pullstep26(sv26_enemy26 *s, float *p, uint32_t dt, float d0, float d1)
{
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    uint32_t e = s->e, h = d1 < d0 ? coop_p2 : coop_first_char;
    float d = d1 < d0 ? d1 : d0, dx, dy, bd, step, q[3], after;
    if (d <= 25.0f || d >= 1e9f) { s->pulling = 0; return 0; }
    if (d > 30.0f) s->pulling = 1;
    if (!s->pulling || !dt || sv26_seen(p) || !sv26_enemy_point26(p)) return 0;
    dx = MEMF(h + 0xF0) - p[0]; dy = MEMF(h + 0xF4) - p[1];
    bd = sqrtf(dx * dx + dy * dy);
    if (!(bd > 0.01f)) return 0;
    step = 3.5f * (float)dt / 1000.0f;
    if (step > d - 25.0f) step = d - 25.0f;
    if (step > bd) step = bd;
    q[0] = p[0] + dx / bd * step; q[1] = p[1] + dy / bd * step; q[2] = p[2];
    if (!sv26_ground26(q, 1.5f, 3.0f) || fabsf(q[2] - p[2]) > 2.0f
        || !sv26_enemy_point26(q) || sv26_seen(q)) return 0;
    after = sv26_distance(q, d1 < d0 ? 1 : 0);
    if (!(after >= 25.0f && after < d)) return 0;
    MEMF(e + 0xF0) = q[0]; MEMF(e + 0xF4) = q[1]; MEMF(e + 0xF8) = q[2];
    { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, q[0], q[1]); }
    memcpy(p, q, sizeof q);
    s->stuck_t = 0; s->stuck_from = s->stuck_best = after; s->far = 0;
    sv26_pull26++;
    return 1;

    }
    uint32_t e = s->e, h = d1 < d0 ? coop_p2 : coop_first_char;
    float d = d1 < d0 ? d1 : d0, dx, dy, bd, step, q[3], after;
    int assist = sv41_on("TT_VS_SVNOGAPS") && MEM32(0x1BB2A4u) != 3u;
    float stop = assist ? 8.0f : 25.0f;
    if (d <= stop || d >= 1e9f) { s->pulling = 0; return 0; }
    if (d > (assist ? 12.0f : 30.0f)) {
        if (assist && !s->pulling && getenv("TT_VS_SVLOG")) tt_dbg("[SV41] approach arena %u wave %d e %08X from %.2f stop 8.0\n", MEM32(0x1BB2A4u), sv_wave, e, d);
        s->pulling = 1;
    }
    if (!s->pulling || !dt || sv26_seen(p) || !sv26_enemy_point26(p)) return 0;
    dx = MEMF(h + 0xF0) - p[0]; dy = MEMF(h + 0xF4) - p[1];
    bd = sqrtf(dx * dx + dy * dy);
    if (!(bd > 0.01f)) return 0;
    step = (assist ? 4.5f : 3.5f) * (float)dt / 1000.0f;
    if (step > d - stop) step = d - stop;
    if (step > bd) step = bd;
    if (assist || s->long_ingress) {
        static const float turns[7] = { 0.0f, 0.35f, -0.35f, 0.7f, -0.7f, 1.2f, -1.2f };
        int k, found = 0;
        for (k = 0; k < 7; ++k) {
            float ca = cosf(turns[k]), sa = sinf(turns[k]);
            q[0] = p[0] + (dx * ca - dy * sa) / bd * step;
            q[1] = p[1] + (dx * sa + dy * ca) / bd * step; q[2] = p[2];
            if (!sv26_ground26(q, 1.5f, 3.0f) || fabsf(q[2] - p[2]) > 2.0f
                || !sv26_enemy_point26(q) || sv26_seen(q)) continue;
            after = sv26_distance(q, d1 < d0 ? 1 : 0);
            if (after >= stop && after < d) { found = 1; break; }
        }
        if (!found) return 0;
    } else { q[0] = p[0] + dx / bd * step; q[1] = p[1] + dy / bd * step; q[2] = p[2]; }
    if (!sv26_ground26(q, 1.5f, 3.0f) || fabsf(q[2] - p[2]) > 2.0f
        || !sv26_enemy_point26(q) || sv26_seen(q)) return 0;
    after = sv26_distance(q, d1 < d0 ? 1 : 0);
    if (!(after >= stop && after < d)) return 0;
    MEMF(e + 0xF0) = q[0]; MEMF(e + 0xF4) = q[1]; MEMF(e + 0xF8) = q[2];
    { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, q[0], q[1]); }
    memcpy(p, q, sizeof q);
    s->stuck_t = 0; s->stuck_from = s->stuck_best = after; s->far = 0;
    sv26_pull26++;
    return 1;
}
/* O3 S1/S2: gameplay is independent of SV48DIAG. */
static int sv48_hide(sv26_enemy26 *s)
{
    unsigned i,li=MEM32(0x1BB2A4u);float q[3],best[3],score=1e30f;int found=0;
    for(i=0;i<sizeof sv45_table/sizeof sv45_table[0];++i) {
        float d;if(sv45_table[i].level!=li)continue;
        memcpy(q,sv45_table[i].p,sizeof q);
        if(!sv26_ground26(q,6,18) || sv26_nearest26(q)<30 || sv26_seen(q))continue;
        d=sv26_nearest26(q);if(d<score){score=d;memcpy(best,q,sizeof best);found=1;}
    }
    if(found)sv_put(s->e,best);
    return found;
}
static int sv48_height(float *p,int who)
{
    unsigned i,li=MEM32(0x1BB2A4u);float q[3],best[3],score=1e30f;int found=0,pass;
    uint32_t h=who?coop_p2:coop_first_char;
    /* sv45_pick already includes both observed sites and checkpoint anchors. */
    for(pass=0;pass<2 && !found;++pass)for(i=0;i<sizeof sv45_table/sizeof sv45_table[0]+sizeof sv26_seeds26/sizeof sv26_seeds26[0];++i) {
        unsigned nt=sizeof sv45_table/sizeof sv45_table[0];float d;
        if(i<nt){if(sv45_table[i].level!=li)continue;memcpy(q,sv45_table[i].p,sizeof q);}
        else {unsigned j=i-nt;if(sv26_seeds26[j].level!=li)continue;memcpy(q,sv26_seeds26[j].p,sizeof q);}
        if(!sv26_ground26(q,6,18) || fabsf(q[2]+.5f-MEMF(h+0xF8u))>3 || sv26_seen(q))continue;
        d=sv26_nearest26(q);if(d<(pass?20:30))continue;
        if(d<score){score=d;memcpy(best,q,sizeof best);found=1;}
    }
    if(found)memcpy(p,best,sizeof best);
    return found;
}
static void sv48_reconcile(uint32_t now)
{
    extern uint32_t coop_wobjs[];extern int coop_nwobjs;
    int pass,i,n,ghost=0,sample=now-sv48_ghostlog>=5000u;
    for(pass=0;pass<2;++pass) {
        n=pass?coop_nwobjs:coop_nchars;
        for(i=0;i<n;++i) {
            uint32_t e=pass?coop_wobjs[i]:coop_chars[i],owner;sv26_enemy26 *s;float p[3];
            if(!sv26_foe26(e) || (int32_t)MEM32(e+0x2FCu)<=0 || (MEM32(e+0x49Cu)&0x40u) || sv26_active(e))continue;
            if(pass){int j;for(j=0;j<coop_nchars && coop_chars[j]!=e;++j){}if(j<coop_nchars)continue;}
            sv26_xyz26(e,p);if(sv26_nearest26(p)>15)continue;
            s=sv26_find26(e);owner=sv_owner(e);++ghost;
            if(sample)tt_dbg("[SV48] ghost_actor t %u e %08X state %d pending_owner %d owner %08X flags %08X at %.2f %.2f %.2f\n",now,e,s?s->state:-1,(MEM32(e+0x110u)&0x200000u)!=0,owner,MEM32(e+0x110u),p[0],p[1],p[2]);
            s=sv26_register26(e);if(!s)continue;
            if(!owner) {
                uint32_t one=1,c=MEM32(e+0x494u),h=coop_first_char;
                /* No native ready list owns this live identity: reconcile it,
                 * retaining its actual health and position; no spawn or kill. */
                MEM32(e+0x110u)&=~0x200000u;
                if(!(MEM32(e+0x110u)&0x1000u))tt_gcall(MEM32(MEM32(e)+0x30u),e,1,&one);
                MEM32(e+0x110u)|=0x29120u;MEM8(e+0x3B8u)=0;
                sv26_weapons26(s,1);s->saved=0;s->state=SV26_ACTIVE;s->counted=0;s->dead=0;s->hp=(int32_t)MEM32(e+0x2FCu);
                s->b45_admit=now;s->b45_contact=now;s->reach_plane=s->reach_progress=s->unreachable=0;
                if(coop_va_ok(c,0x240u)){tt_gcall(0x00053C40u,c,0,NULL);tt_gcall(0x00053F20u,c,1,&h);}
                tt_dbg("[SV48] ghost_active t %u e %08X owner 0 health %d\n",now,e,s->hp);
            } else {sv26_park26(s,"ghost_owned");sv48_hide(s);}
        }
    }
    if(sample){sv48_ghostlog=now;tt_dbg("[SV48] ghost t %u count %d\n",now,ghost);}
}
static void sv48_reach(uint32_t now)
{
    sv26_enemy26 *s;int near=0,bad=0;float h[3];
    if(getenv("TT_VS_SVNOREACH")){sv48_allbad=0;sv48_height_until=0;return;}
    sv26_xyz26(coop_first_char,h);
    for(s=sv26_enemies26;s;s=s->next)if(sv26_active(s->e)) {
        float p[3],dx,dy,d,dz;sv26_xyz26(s->e,p);dx=p[0]-h[0];dy=p[1]-h[1];dz=fabsf(p[2]-h[2]);d=sv26_nearest26(p);
        if(dx*dx+dy*dy<=64 && dz>5){if(!s->reach_plane)s->reach_plane=now;}
        else s->reach_plane=0;
        if(d>8) {
            if(!s->reach_progress || s->reach_from-d>=3){s->reach_progress=now;s->reach_from=d;}
        } else {s->reach_progress=0;s->unreachable=0;}
        s->unreachable=(s->reach_plane && now-s->reach_plane>=6000u) || (s->reach_progress && now-s->reach_progress>=15000u);
        if(d<=35){++near;if(s->unreachable)++bad;}
    }
    if(!near || near!=bad){sv48_allbad=0;return;}
    if(!sv48_allbad)sv48_allbad=now;
    if(now-sv48_allbad<8000u)return;
    {float site[3];if(!sv48_height(site,0))return;sv48_height_until=now+30000u;}
    for(s=sv26_enemies26;s;s=s->next)if(sv26_active(s->e) && s->unreachable) {
        float p[3];sv26_xyz26(s->e,p);
        tt_dbg("[SV48] unreach t %u e %08X at %.2f %.2f %.2f hero %.2f %.2f %.2f\n",now,s->e,p[0],p[1],p[2],h[0],h[1],h[2]);
        sv26_park26(s,"unreach");sv48_hide(s);s->reach_plane=s->reach_progress=s->unreachable=0;
    }
    sv48_allbad=0;
}

static void sv26_tick(uint32_t now)
{
    static unsigned diag48; if(getenv("TT_VS_SV48DIAG") && diag48++<100u) tt_dbg("[SV48] tick_enter t %u ready %d wave %d\n",now,sv26_ready26,sv_wave);
    ia2_tick(now); ia8_sv_tick(now);   /* (IA2) (IA6) (IA8) */
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    sv26_enemy26 *s; int w; float p[3]; uint32_t pull_dt;
    if (sv26_level26 != coop_level_n) sv26_reset();
    pull_dt = now >= sv26_pulltime26 ? now - sv26_pulltime26 : 0;
    sv26_pulltime26 = now;
    if (pull_dt > 1000u) pull_dt = 0;
    if (pull_dt > 100u) pull_dt = 100u;
    sv26_skipdump26(now);
    if (sv41_sound_tick > sv41_sound_peak) sv41_sound_peak = sv41_sound_tick;
    sv41_sound_tick = 0;
    if (!sv26_ready26) { sv26_skip26(SV26_SKIP_READY); sv26_place(sv26_pending26 ? sv26_pending26 : 1, sv26_pendingheal26); return; }
    sv26_scan26();
    if (getenv("TT_VS_SVS2RECOVERY")) {
        sv48_reconcile(now);
        sv48_reach(now);
    }
    for (s = sv26_enemies26; s; s = s->next) {
        uint32_t e = s->e;
        if (!sv26_foe26(e) || s->name != MEM32(e + 0x18)) continue;
        if (s->state != SV26_ACTIVE) continue;
        if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u)) {
            int who = coop_lastdmg_who(e); sv_kill(e, who >= 1 && who <= 2 ? who - 1 : -1); continue;
        }
        if (MEM32(e + 0x110) & 0x200000u) {
            s->state = SV26_RESERVE; s->dead = now | 1u;
            if (e == sv_boss_e) { sv13g_keep(e); sv_boss_e = 0; sv_boss_missing = 0; }
            continue;
        }
        sv26_xyz26(e, p);
        if ((int32_t)(now - s->ground_check) >= 0) {
            s->ground_check = now + 750u;
            if (!vs_bad_npc_ground(p, now - s->r3_near >= 3500u)) s->bad_ground_since = 0;
            else if (!s->bad_ground_since) s->bad_ground_since = now | 1u;
            else if ((int32_t)(now - s->bad_ground_since) >= 2200 && e != sv_boss_e
                     && !coop_is_lurtz(e) && !coop_boss_kind(e)) {
                sv_r3_trap(p);
                s->bad_ground_since = 0;
                sv26_park26(s, "invalid_ground");
                continue;
            }
        }
        if (!s->b45_contact && s->b45_admit && sv26_nearest26(p) < 15.0f) {
            s->b45_contact = now;
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] contact t %u wave %d e %08X name %08X age_ms %u d %.2f\n",
                now, sv_wave, e, s->name, now - s->b45_admit, sv26_nearest26(p));
        }
        if (!getenv("TT_VS_SVNOCHASE") && sv26_nearest26(p) < (getenv("TT_VS_OLDREV3S") ? 30.0f : 70.0f)) {
            uint32_t brain = MEM32(e + 0x494u);
            if (coop_va_ok(brain, 0x240u) && MEM32(brain + 0x58u) == 0u) {
                float dx = p[0] - s->idle_at49[0], dy = p[1] - s->idle_at49[1], dz = p[2] - s->idle_at49[2];
                if (!s->idle_since49 || dx * dx + dy * dy + dz * dz >= 1.0f) {
                    memcpy(s->idle_at49, p, sizeof p);
                    s->idle_since49 = now;
                } else if (!getenv("TT_VS_OLDREV3S") && now - s->idle_since49 >= 1500u && now - s->r3_retry >= 1500u
                           && (now - s->idle_since49 < 5000u || sv26_nearest26(p) >= 30.0f)) {   /* (REV3S) woken after 1.5 s */
                    uint32_t hero = sv26_distance(p, 1) < sv26_distance(p, 0) ? coop_p2 : coop_first_char;
                    s->r3_retry = now | 1u;
                    if (MEM32(brain + 4u) == e && !(MEM32(brain) & 0x68000u) && coop_va_ok(hero, 0x500u) && fabsf(MEMF(hero + 0xF8u) - p[2]) < 4.0f) {
                        ia1_chase(brain, e, hero, 1, 1u);
                        if (getenv("TT_VS_SVLOG")) tt_dbg("[REV3S] wake t %u e %08X idle %u ms d %.1f\n", now, e, now - s->idle_since49, sv26_nearest26(p));
                    }
                } else if (now - s->idle_since49 >= 5000u && sv26_nearest26(p) < 30.0f) {
                    if (!sv26_seen(p) && (getenv("TT_VS_OLDSV13G") || e != sv_boss_e)) {   /* (SV13G) the boss is woken, not hidden */
                        sv26_park26(s, "idle_hidden");
                        continue;
                    }
                    if (!getenv("TT_VS_SVOLDIDLE") && MEM32(brain + 4u) == e && !(MEM32(brain) & 0x68000u)) {
                        uint32_t hero = sv26_distance(p, 1) < sv26_distance(p, 0) ? coop_p2 : coop_first_char;
                        if (coop_va_ok(hero, 0x500u) && fabsf(MEMF(hero + 0xF8u) - p[2]) < 4.0f) {
                            ia1_chase(brain, e, hero, 1, 1u);
                            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV49] idle_retry t %u e %08X\n", now, e);
                        }
                        s->idle_since49 = now;
                    }
                }
            } else s->idle_since49 = 0;
        } else s->idle_since49 = 0;
        /* Only ordinary active orcs, with all present players standing.
         * +466 is @FlagAttacking. Boss/elite markers are conservative. */
        {
            float d0 = sv26_distance(p, 0), d1 = sv26_distance(p, 1), d;
            uint32_t stuck_limit = 12000u;
            int fi = sv_find(e), boss;
            boss = e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e)
                || sv_variant_actor25(e) == 3
                || (sv_boss_required && fi >= 0 && sv_f[fi].elite);
            d = d1 < d0 ? d1 : d0;
            if (boss || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || getenv("TT_VS_SVNOPULL")) {
                s->pulling = 0;
            } else if (sv26_pullstep26(s, p, pull_dt, d0, d1)) {
                d0 = sv26_distance(p, 0); d1 = sv26_distance(p, 1);
                d = d1 < d0 ? d1 : d0;
            }
            if (boss || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || d > 15.0f || d >= 1e9f || s->reach_plane || s->reach_progress) {
                s->idle_t = 0;
            } else if (!s->idle_t) {
                s->idle_t = now | 1u;
            } else if (now - s->idle_t >= 20000u) {
                sv26_idle26++; sv26_park26(s, "idle"); continue;
            }
            if (!getenv("TT_VS_SVNOB49") &&
                fabsf(p[2] - MEMF((d1 < d0 ? coop_p2 : coop_first_char) + 0xF8u)) > 4.0f)
                stuck_limit = 6000u;
            if (boss || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || d >= 1e9f
                || (stuck_limit == 12000u && (d <= 15.0f || s->reach_plane || s->reach_progress))) {
                s->stuck_t = 0;
            } else if (!s->stuck_t) {
                s->stuck_t = now | 1u;
                s->stuck_from = s->stuck_best = d;
            } else {
                if (d < s->stuck_best) s->stuck_best = d;
                if (s->stuck_from - s->stuck_best >= 3.0f) {
                    s->stuck_t = now | 1u; s->stuck_from = s->stuck_best = d;
                } else if (now - s->stuck_t >= stuck_limit) {
                    sv26_stuck26++; sv26_park26(s, "stuck"); continue;
                }
            }
        }
        if (!getenv("TT_VS_OLDREV3S") && s->r3_t) {   /* (REV3S) trapped: no blow either way, never at arm's length, no nearer */
            float dn = sv26_nearest26(p); int32_t hpn = (int32_t)MEM32(e + 0x2FC);
            int big = e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e) || sv_variant_actor25(e) == 3;
            if (MEM8(e + 0x466) && dn > 8.0f && dn < 1e9f) s->r3_ranged = 1;
            if (big || s->r3_ranged || coop_down[0] || vs_fell[0] || (!sv_solo() && (coop_down[1] || vs_fell[1]))
                || hpn != s->r3_hp || dn <= 3.5f || dn >= 1e9f) {
                s->r3_t = s->r3_near = now | 1u; s->r3_hp = hpn; s->r3_best = dn;
            } else {
                if (dn < s->r3_best - 3.0f || s->r3_best >= 1e9f) { s->r3_best = dn; s->r3_near = now | 1u; }
                if (now - s->r3_t >= 20000u && now - s->r3_near >= 10000u) {
                    tt_dbg("[REV3S] trapped t %u wave %d e %08X d %.1f at %.1f %.1f %.1f site %.1f %.1f %.1f seen %d\n", now, sv_wave, e, dn,
                        p[0], p[1], p[2], s->f4j_at[0], s->f4j_at[1], s->f4j_at[2], sv26_seen(p));
                    sv_r3_trap(p); if (s->f4j_set) sv_r3_trap(s->f4j_at);
                    s->r3_t = 0; sv26_park26(s, "trapped"); continue;
                }
            }
        }
        if (sv_f4m_on()) {   /* (F4M) standoff: 3-15 u off, no move, no hurt, no swing for 8 s */
            float dm = sv26_nearest26(p), mx = p[0] - s->f4m_at[0], my = p[1] - s->f4m_at[1];
            int32_t hpn = (int32_t)MEM32(e + 0x2FC);
            int off = e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e) || sv_variant_actor25(e) == 3
                || coop_down[0] || vs_fell[0] || (!sv_solo() && (coop_down[1] || vs_fell[1])) || dm > 15.0f || dm >= 1e9f;
            if (off || hpn != s->f4m_hp || MEM8(e + 0x466) || dm <= 2.8f
                || (!s->f4m_go && (!s->f4m_t || mx * mx + my * my >= 1.0f || dm < 3.0f))) {
                if (s->f4m_go && getenv("TT_VS_SVLOG")) tt_dbg("[F4M] end t %u e %08X after %u ms d %.1f hp %d swing %u\n",
                    now, e, now - s->f4m_go, dm, hpn, MEM8(e + 0x466));
                s->f4m_t = off ? 0u : now | 1u; s->f4m_go = 0; memcpy(s->f4m_at, p, sizeof p); s->f4m_hp = hpn;
            } else if (!s->f4m_go && now - s->f4m_t >= 8000u) {
                uint32_t c4 = MEM32(e + 0x494u);
                if (getenv("TT_VS_SVLOG")) tt_dbg("[F4M] planted t %u wave %d e %08X d %.1f at %.1f %.1f %.1f brain %u seen %d\n", now, sv_wave, e, dm,
                    p[0], p[1], p[2], coop_va_ok(c4, 0x240u) ? MEM32(c4 + 0x58u) : 99u, sv26_seen(p));
                if (!sv26_seen(p)) { sv_f4m_parks++; sv26_park26(s, "standoff"); continue; }
                s->f4m_go = now | 1u; sv_f4m_starts++;
            } else if (s->f4m_go) {
                if (!sv26_seen(p)) { sv_f4m_parks++; sv26_park26(s, "standoff"); continue; }
                if (!sv_f4m_step(s, p, pull_dt) && now - s->f4m_go >= 8000u) {
                    float fl[3]; memcpy(fl, p, sizeof fl);
                    if (sv26_ground26(fl, 1.5f, 3.0f)) sv28_flame(fl, 1.5f);
                    if (getenv("TT_VS_SVLOG")) tt_dbg("[F4M] give up t %u e %08X d %.1f slides %u\n", now, e, sv26_nearest26(p), sv_f4m_slides);
                    sv_f4m_parks++; sv26_park26(s, "standoff"); continue;
                }
                s->stuck_t = 0; s->idle_t = 0;
            }
        }
        if (!sv26_enemy_point26(p)) { sv26_park26(s, "closed"); continue; }
        if (sv26_nearest26(p) > (tt_sv_horde() ? 160.0f : 80.0f) && sv26_zone(p) <= sv26_open26) {   /* (C34H) the horde comes from far */
            if (!s->far) s->far = now | 1u;
            else if (now - s->far > 3000u) { sv26_park26(s, "far_3s"); continue; }
        } else s->far = 0;
        s->hp = (int32_t)MEM32(e + 0x2FC);
    }
    sv26_view26();
    if (now - sv26_refill26 >= (uint32_t)sv26_option26("TT_VS_SV26REFILL", tt_sv_horde() ? 250 : sv41_refill(), 50, 60000)) {   /* (F4D) was 400; (C34H) the horde pours in */
        int c34h_n = 0;
        sv26_refill26 = now;
        if (!sv26_enemies26) sv26_skip26(SV26_SKIP_EMPTY);
        for (s = sv26_enemies26; s; s = s->next) {
            if (!sv26_foe26(s->e)) { sv26_skip26(SV26_SKIP_FOE); continue; }
            /* 1 admitted, -1 no destination for anyone this refill. */
            { int admitted = sv26_admit(s, now);
              if (admitted < 0 || (admitted > 0 && (tt_sv_horde() ? ++c34h_n >= 6 : (!sv45_sites() || sv26_count() >= 8)))) break; }   /* (C34H) up to 6 a refill */
        }
        if (!s && sv26_enemies26) sv26_skip26(SV26_SKIP_EXHAUSTED);
    } else sv26_skip26(SV26_SKIP_WAIT);
    sv_boss_frame(now);
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        float best = 1e9f;
        for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
            float d; sv26_xyz26(s->e, p); d = sv26_distance(p, w); if (d < best) best = d; }
        if (coop_down[w] || best < 15.0f) sv26_empty26[w] = 0;
        else if (!sv26_empty26[w]) sv26_empty26[w] = now | 1u;
        if (now - sv26_log26 >= 5000u) tt_dbg("[SV26] player %d nearest %.2f empty15 %.2f active %d open %d visited %d\n",
            w + 1, best < 1e9f ? best : -1.0f, sv26_empty26[w] && now >= sv26_empty26[w] ? (float)(now - sv26_empty26[w]) / 1000.0f : 0.0f,
            sv26_count(), sv26_open26, sv26_visited26);
    }
    if (now - sv26_log26 >= 5000u) {
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] sound peak_per_tick %u\n", sv41_sound_peak);
        sv41_sound_peak = 0; sv26_log26 = now;
    }

        return;

    }
    sv26_enemy26 *s; int w; float p[3]; uint32_t pull_dt;
    if (sv26_level26 != coop_level_n) sv26_reset();
    pull_dt = now >= sv26_pulltime26 ? now - sv26_pulltime26 : 0;
    sv26_pulltime26 = now;
    if (pull_dt > 1000u) pull_dt = 0;
    if (pull_dt > 100u) pull_dt = 100u;
    sv26_skipdump26(now);
    if (sv41_sound_tick > sv41_sound_peak) sv41_sound_peak = sv41_sound_tick;
    sv41_sound_tick = 0;
    if (!sv26_ready26) { sv26_skip26(SV26_SKIP_READY); sv26_place(sv26_pending26 ? sv26_pending26 : 1, sv26_pendingheal26); return; }
    if(getenv("TT_VS_SV48DIAG") && diag48<100u) tt_dbg("[SV48] scan_before t %u\n",now);
    sv48_reconcile(now);
    sv26_scan26();
    sv48_reach(now);
    if(getenv("TT_VS_SV48DIAG") && diag48<100u) tt_dbg("[SV48] scan_after t %u\n",now);
    if (sv41_drought_since && sv26_count() >= 2) { sv41_drought_since = 0; sv41_drought_stage = 0; }
    for (s = sv26_enemies26; s; s = s->next) {
        uint32_t e = s->e;
        if (!sv26_foe26(e) || s->name != MEM32(e + 0x18)) continue;
        if (s->state != SV26_ACTIVE) continue;
        if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u)) {
            int who = coop_lastdmg_who(e); sv_kill(e, who >= 1 && who <= 2 ? who - 1 : -1); continue;
        }
        if (MEM32(e + 0x110) & 0x200000u) {
            s->state = SV26_RESERVE; s->dead = now | 1u;
            if (e == sv_boss_e) { sv13g_keep(e); sv_boss_e = 0; sv_boss_missing = 0; }
            continue;
        }
        sv26_xyz26(e, p);
        if (!s->b45_contact && s->b45_admit && sv26_nearest26(p) < 15.0f) {
            s->b45_contact = now;
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] contact t %u wave %d e %08X name %08X age_ms %u d %.2f\n",
                now, sv_wave, e, s->name, now - s->b45_admit, sv26_nearest26(p));
        }
        /* Only ordinary active orcs, with all present players standing.
         * +466 is @FlagAttacking. Boss/elite markers are conservative. */
        {
            float d0 = sv26_distance(p, 0), d1 = sv26_distance(p, 1), d;
            int fi = sv_find(e), boss;
            boss = e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e)
                || sv_variant_actor25(e) == 3
                || (sv_boss_required && fi >= 0 && sv_f[fi].elite && !s->long_ingress);
            /* A long ingress may become the boss before it reaches the fight.
             * Keep its combat/retirement exemptions, but let a regular orc
             * approach while off camera and still far from the players. */
            int boss_approach = e == sv_boss_e && s->long_ingress
                && !coop_is_lurtz(e) && !coop_boss_kind(e) && sv_variant_actor25(e) != 3;
            d = d1 < d0 ? d1 : d0;
            if ((boss && !boss_approach) || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || getenv("TT_VS_SVNOPULL")) {
                s->pulling = 0;
            } else if (sv26_pullstep26(s, p, pull_dt, d0, d1)) {
                d0 = sv26_distance(p, 0); d1 = sv26_distance(p, 1);
                d = d1 < d0 ? d1 : d0;
            }
            if (boss || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || d > 15.0f || d >= 1e9f || s->reach_plane || s->reach_progress) {
                s->idle_t = 0;
            } else if (!s->idle_t) {
                s->idle_t = now ? now : 1u;
            } else if ((int32_t)(now - s->idle_t) >= 20000) {
                sv26_idle26++; sv26_park26(s, "idle"); continue;
            }
            if (boss || MEM8(e + 0x466) || coop_down[0] || vs_fell[0]
                || (!sv_solo() && (coop_down[1] || vs_fell[1])) || d <= 15.0f || d >= 1e9f || s->reach_plane || s->reach_progress) {
                s->stuck_t = 0;
            } else if (!s->stuck_t) {
                s->stuck_t = now ? now : 1u;
                s->stuck_from = s->stuck_best = d;
            } else {
                if (d < s->stuck_best) s->stuck_best = d;
                if (s->stuck_from - s->stuck_best >= 3.0f) {
                    s->stuck_t = now ? now : 1u; s->stuck_from = s->stuck_best = d;
                } else if ((int32_t)(now - s->stuck_t) >= 12000) {
                    sv26_stuck26++; sv26_park26(s, "stuck"); continue;
                }
            }
        }
        if (!sv26_enemy_point26(p)) { sv26_park26(s, "closed"); continue; }
        float nearest = sv26_nearest26(p);
        if (s->long_ingress && nearest <= 75.0f) s->long_ingress = 0;
        if (nearest > (tt_sv_horde() ? 160.0f : s->long_ingress ? 125.0f : 80.0f) && sv26_zone(p) <= sv26_open26) {   /* (C34H) */
            if (!s->far) s->far = now | 1u;
            else if ((int32_t)(now - s->far) > 3000) { sv26_park26(s, "far_3s"); continue; }
        } else s->far = 0;
        s->hp = (int32_t)MEM32(e + 0x2FC);
    }
    sv26_view26();
    if (now - sv26_refill26 >= (uint32_t)sv26_option26("TT_VS_SV26REFILL", sv41_refill(), 50, 60000)) {
        sv26_refill26 = now;
        if (!sv26_enemies26) sv26_skip26(SV26_SKIP_EMPTY);
        for (s = sv26_enemies26; s; s = s->next) {
            if (!sv26_foe26(s->e)) { sv26_skip26(SV26_SKIP_FOE); continue; }
            /* 1 admitted, -1 no destination for anyone this refill. */
            { int admitted = sv26_admit(s, now);
              if (admitted < 0 || (admitted > 0 && (!sv45_sites() || sv26_count() >= 8))) break; }
        }
        if (!s && sv26_enemies26) sv26_skip26(SV26_SKIP_EXHAUSTED);
    } else sv26_skip26(SV26_SKIP_WAIT);
    sv_boss_frame(now);
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        float best = 1e9f;
        for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) {
            float d; sv26_xyz26(s->e, p); d = sv26_distance(p, w); if (d < best) best = d; }
        if (coop_down[w] || best < 15.0f) sv26_empty26[w] = 0;
        else if (!sv26_empty26[w]) sv26_empty26[w] = now | 1u;
        if (now - sv26_log26 >= 5000u) tt_dbg("[SV26] player %d nearest %.2f empty15 %.2f active %d open %d visited %d\n",
            w + 1, best < 1e9f ? best : -1.0f, sv26_empty26[w] && now >= sv26_empty26[w] ? (float)(now - sv26_empty26[w]) / 1000.0f : 0.0f,
            sv26_count(), sv26_open26, sv26_visited26);
    }
    if (now - sv26_log26 >= 5000u) {
        if (sv41_on("TT_VS_SVNOSOUNDSTAT") && getenv("TT_VS_SVLOG"))
            tt_dbg("[SV41] sound peak_per_tick %u\n", sv41_sound_peak);
        sv41_sound_peak = 0;
        sv26_log26 = now;
    }
}
static int sv26_sound(uint32_t e, const float *p)
{
    if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. */

    sv26_enemy26 *s = sv26_find26(e); const char *why = NULL;
    int legacy = getenv("TT_VS_SVNOSNDFIX") != NULL;
    if (sv26_foe26(e) && (!s || !sv26_active(e))) {
        /* Native death sounds can arrive after the body has started fading.
         * Keep the admitted life audible until the ledger parks or reuses it. */
        int corpse = s && s->state == SV26_CORPSE && s->counted;
        int waking = s && s->state == SV26_ACTIVE && s->b45_admit && coop_now() - s->b45_admit < 1000u;
        int finishing = s && s->state == SV26_ACTIVE && ((int32_t)MEM32(e + 0x2FCu) <= 0 || (MEM32(e + 0x49Cu) & 0x40u))
            && !(MEM32(e + 0x110u) & 0x200000u);
        if (legacy || (!corpse && !waking && !finishing)) why = "inactive";
    }
    if (!why && sv26_nearest26(p) > (legacy ? 45.0f : 60.0f)) why = legacy ? "far45" : "far60";
    if (!why) return 0;
    if (getenv("TT_VS_SVLOG")) ++sv41_sound_tick;
    { uint32_t now = coop_now();
      if (!sv26_soundprinted26 || now - sv26_soundlog26 >= 1000u) {
          sv26_soundprinted26 = 1; sv26_soundlog26 = now;
          tt_dbg("[SV26] sound rejected %s e %08X state %d id %u d1 %.2f d2 %.2f suppressed %u\n",
              why, e, s ? s->state : -1, MEM32(esp + 4), sv26_distance(p, 0), sv26_distance(p, 1), sv26_soundsupp26);
          sv26_soundsupp26 = 0;
      } else sv26_soundsupp26++;
    }
    return 1;

    }
    sv26_enemy26 *s = sv26_find26(e); const char *why = NULL;
    if (!sv26_foe26(e)) return 0; /* preserve positional effects with no proven enemy owner */
    if (!s || !sv26_active(e)) why = "inactive";
    else if (getenv("TT_VS_SVOLD43SOUND") && sv26_nearest26(p) > 45.0f) why = "far45";
    if (!why) return 0;
    if (sv41_on("TT_VS_SVNOSOUNDSTAT") && getenv("TT_VS_SVLOG")) ++sv41_sound_tick;
    { uint32_t now = coop_now();
      if (!sv26_soundprinted26 || now - sv26_soundlog26 >= 1000u) {
          sv26_soundprinted26 = 1; sv26_soundlog26 = now;
          if (getenv("TT_VS_SVLOG")) tt_dbg("[SV26] sound rejected %s e %08X state %d id %u d1 %.2f d2 %.2f suppressed %u\n",
              why, e, s ? s->state : -1, MEM32(esp + 4), sv26_distance(p, 0), sv26_distance(p, 1), sv26_soundsupp26);
          sv26_soundsupp26 = 0;
      } else sv26_soundsupp26++;
    }
    return 1;
}
/* (B28) the closed zones' edge, seen and soft: the wall slides the hero along it (the step kept along the edge, only the
 * part into the closed zone taken off; INVESTIGACION_BARRERAS_B28.md D) instead of putting him back where he last stood,
 * and the game's own flame (the burning rocks', id 4; TT_VS_SV28FX another, -1 none) burns on the edge as he nears it.
 * TT_VS_OLD28WALL=1: B26's put-back, no flames */
static int sv28_old(void) { const char *e = getenv("TT_VS_OLD28WALL"); return e && atoi(e) == 1; }
static void sv28_flame(const float *p, float life)
{
    extern int tt_fx_total; extern uint32_t tt_guest_esp(void); extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args);
    /* the ids tried in turn on each level until the game makes one: the burning rocks' flame (4), then the level's own
     * emitters seen on the Courtyard's walls (5B, 5F) and 48 -- not every level has 4 loaded */
    static const int ids[] = { 4, 0x5B, 0x5F, 0x48 }; static int pick, fails; static unsigned lv = ~0u;
    int id, n = (int)MEM32(0x43AD1Cu), t = tt_fx_total > 64 ? tt_fx_total : 64, q; uint32_t s, args[4]; float lf = life;
    if (lv != coop_level_n) { lv = coop_level_n; pick = 0; fails = 0; }
    id = getenv("TT_VS_SV28FX") ? (int)strtol(getenv("TT_VS_SV28FX"), NULL, 0) : pick < 4 ? ids[pick] : -1;
    if (id < 0 || n < 0 || n > t || t - 24 - n < 1) { static int nl; if (getenv("TT_VS_SVLOG") && nl++ < 5) tt_dbg("[SV28] no flame: id %d, %d of %d in use\n", id, n, t); return; }   /* (the room above the game's own: as heroes.c's fx_free, 4 more kept) */
    s = (tt_guest_esp() - 0x3000u) & ~0xFu;
    for (q = 0; q < 16; q++) MEMF(s + 0x40 + 4 * q) = (q % 5) ? 0.0f : 1.0f;
    MEMF(s) = p[0]; MEMF(s + 4) = p[1]; MEMF(s + 8) = p[2]; MEMF(s + 12) = 1.0f;
    args[0] = (uint32_t)id; args[1] = s; args[2] = s + 0x40; memcpy(&args[3], &lf, 4);
    if (!tt_gcall(0x0008E470u, 0, 4, args)) {
        if (++fails >= 3 && !getenv("TT_VS_SV28FX")) { fails = 0; pick++; }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV28] the game made no flame (id %X) at %.2f %.2f %.2f%s\n", id, p[0], p[1], p[2], fails ? "" : ": the next id"); }
    else { static int nf; fails = 0; if (getenv("TT_VS_SVLOG") && (nf++ % 40) == 0) tt_dbg("[SV28] flame %d (id %d) at %.2f %.2f %.2f, %d of %d in use\n", nf, id, p[0], p[1], p[2], n, t); }
}
/* the edge between open p and closed a (XY; p's height): 6 halvings */
static void sv28_edge_pt(const float *p, const float *a, float *b)
{
    float lo[3], hi[3], m[3]; int i, c;
    memcpy(lo, p, sizeof lo); memcpy(hi, a, sizeof hi);
    for (i = 0; i < 6; i++) { for (c = 0; c < 3; c++) m[c] = (lo[c] + hi[c]) * 0.5f; if (sv26_open_point(m)) memcpy(lo, m, sizeof m); else memcpy(hi, m, sizeof m); }
    memcpy(b, lo, sizeof lo);
}
/* every 250 ms: of 12 ways around the hero, those whose ground 4.5 units off is a closed zone get a flame on the edge (3 at most) */
static void sv28_marks(int w, const float *p, uint32_t now)
{
    static uint32_t last[2]; static int turn; int k, made = 0;
    int legacy = getenv("TT_VS_SVNOGATEHINT") != NULL;
    if (sv28_old() || now - last[w] < (legacy ? 250u : 750u)) return;
    last[w] = now; turn = (turn + 5) % 12;
    for (k = 0; k < 12 && made < (legacy ? 3 : 1); k++) {
        float an = (float)((k + turn) % 12) * 0.5235988f, a[3], b[3];
        a[0] = p[0] + 4.5f * cosf(an); a[1] = p[1] + 4.5f * sinf(an); a[2] = p[2];
        if (sv26_zone(a) <= 0 || sv26_open_point(a)) continue;
        sv28_edge_pt(p, a, b);
        if (!sv26_ground26(b, 1.5f, 3.0f) || fabsf(b[2] - p[2]) > 3.0f) continue;
        sv28_flame(b, 1.0f); made++;
    }
}
/* an XY point open and standing (ground within 1.5 of z) */
static int sv28_ok(float *c, float z)
{ float g[3]; g[0] = c[0]; g[1] = c[1]; g[2] = z; if (!sv26_open_point(g) || !sv26_ground26(g, 0.5f, 2.5f) || fabsf(g[2] - z) > 1.5f) return 0; return sv26_open_point(g); }
static void sv26_wall(void)
{
    uint32_t now = coop_now(); int w;
    /* New native load/spawner actors are parked during countdown/between
     * rounds too, even before the old placed_lv gate calls sv_frame. */
    if (sv26_on() && sv26_level26 == coop_level_n) sv26_scan26();
    if (!sv26_on() || sv26_level26 != coop_level_n || !vs_have || sv_over || vs_state != 0) {
        memset(sv26_safe26, 0, sizeof sv26_safe26); return; }
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) {
        uint32_t e = w ? coop_p2 : coop_first_char, state; float p[3], g[3], q[3]; int z;
        if (!coop_va_ok(e, 0x500u)) { sv26_safe26[w].valid = 0; continue; }
        if (sv26_safe26[w].e != e || sv26_safe26[w].down != coop_down_t[w]) {
            sv26_safe26[w].valid = 0; sv26_safe26[w].e = e; sv26_safe26[w].down = coop_down_t[w]; }
        state = MEM32(e + 0x408); sv26_xyz26(e, p); memcpy(g, p, sizeof g);
        if (coop_down[w] || sv_rev_t[w] || sv_rev_t[w ^ 1]) { sv26_safe26[w].valid = 0; continue; }
        /* Damage notification and native falling/hit states cover enemy kicks
         * as well as vs_kicked_t (which excludes enemy-origin knockbacks). */
        if ((state >= 13u && state <= 20u) || state == 47u || state == 48u || state == 49u)
            sv26_safe26[w].hit = now | 1u;
        if (sv28_old() && ((sv26_safe26[w].hit && now - sv26_safe26[w].hit < 2000u)
            || (vs_kicked_t[w] && now - vs_kicked_t[w] < 2000u))) continue;   /* (B28: the edge holds through blows too -- a knock deep into a closed zone was a long throw back after) */
        if (!sv26_ground26(g, 0.5f, 2.5f) || fabsf(p[2] - g[2]) > 1.5f) continue;
        z = sv26_zone(p);
        if (z > 0 && z <= sv26_open26) {
            memcpy(sv26_safe26[w].p, p, sizeof p); sv26_safe26[w].valid = 1;
            if (z > sv26_visited26) { sv26_visited26 = z; tt_dbg("[SV26] visited P%d zone %d at %.2f %.2f %.2f\n", w + 1, z, p[0], p[1], p[2]); }
            if (!sv26_option26("TT_VS_SV26NOWALL", 0, 0, 1)) sv28_marks(w, p, now);   /* (B28) */
            continue;
        }
        if (sv26_option26("TT_VS_SV26NOWALL", 0, 0, 1) || !sv26_safe26[w].valid) continue;
        memcpy(q, sv26_safe26[w].p, sizeof q); q[2] = p[2];
        if (!sv26_ground26(q, 0.5f, 2.5f) || fabsf(p[2] - q[2]) > 1.5f || !sv26_open_point(q)) continue;
        if (!sv28_old()) {   /* (B28) the slide: the step's part along the edge kept -- X alone or Y alone, the longer that stays open; else the edge itself */
            const float *s = sv26_safe26[w].p; float c1[3] = { p[0], s[1], p[2] }, c2[3] = { s[0], p[1], p[2] }, b[3]; int o1 = sv28_ok(c1, p[2]), o2 = sv28_ok(c2, p[2]);
            float d1 = (c1[0] - s[0]) * (c1[0] - s[0]), d2 = (c2[1] - s[1]) * (c2[1] - s[1]);
            static uint32_t fl[2];
            if (o1 && (!o2 || d1 >= d2)) { q[0] = c1[0]; q[1] = c1[1]; }
            else if (o2) { q[0] = c2[0]; q[1] = c2[1]; }
            else { sv28_edge_pt(s, p, b); b[2] = p[2]; if (sv28_ok(b, p[2])) { q[0] = b[0]; q[1] = b[1]; } else { q[0] = s[0]; q[1] = s[1]; } }
            sv28_edge_pt(q, p, b); b[2] = p[2]; if (sv28_ok(b, p[2])) { q[0] = b[0]; q[1] = b[1]; }   /* (up to the edge, toward where he went: no step lost to an old safe point) */
            {   /* the nearest open ground around him, if nearer than that: out the shortest way */
                float bd = (q[0] - p[0]) * (q[0] - p[0]) + (q[1] - p[1]) * (q[1] - p[1]), r; int k, got = 0;
                for (r = 0.5f; r <= 8.0f && !got && r * r < bd; r += 0.5f) for (k = 0; k < 16; k++) { float c[3], an = (float)k * 0.3926991f, d;
                    c[0] = p[0] + r * cosf(an); c[1] = p[1] + r * sinf(an); c[2] = p[2];
                    d = r * r; if (d < bd && sv28_ok(c, p[2])) { bd = d; q[0] = c[0]; q[1] = c[1]; got = 1; } }
                if (got) { sv28_edge_pt(q, p, b); b[2] = p[2]; if (sv28_ok(b, p[2])) { q[0] = b[0]; q[1] = b[1]; } }
            }
            sv26_safe26[w].p[0] = q[0]; sv26_safe26[w].p[1] = q[1];
            if (now - fl[w] > 300u) { fl[w] = now; sv28_edge_pt(q, p, b); b[2] = p[2]; if (sv26_ground26(b, 1.5f, 3.0f)) sv28_flame(b, 1.5f); }   /* (where he pressed: it flares) */
            {   /* the game's own SetPosition (its mover's copy too: else he walks on from where he was), his height kept */
                float np[3]; np[0] = q[0]; np[1] = q[1]; np[2] = p[2]; vs_set_position(e, np);
                MEMF(e + 0x90) = np[0]; MEMF(e + 0x94) = np[1];
                sv26_block26 = now | 1u;
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SV26] wall P%d zone %d open %d from %.2f %.2f %.2f to %.2f %.2f %.2f (B28 slide, %.2f)\n",
                    w + 1, z, sv26_open26, p[0], p[1], p[2], MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8), sqrtf((q[0] - p[0]) * (q[0] - p[0]) + (q[1] - p[1]) * (q[1] - p[1])));
                continue;
            }
        }
        /* XY only: keep both Z representations and the animation untouched. */
        MEMF(e + 0xF0) = sv26_safe26[w].p[0]; MEMF(e + 0xF4) = sv26_safe26[w].p[1];
        MEMF(e + 0x90) = MEMF(e + 0xF0); MEMF(e + 0x94) = MEMF(e + 0xF4);
        { extern void tt_vs_set_pm(uint32_t a, float x, float y); tt_vs_set_pm(e, MEMF(e + 0xF0), MEMF(e + 0xF4)); }
        sv26_block26 = now | 1u;
        tt_dbg("[SV26] wall P%d zone %d open %d from %.2f %.2f %.2f to %.2f %.2f %.2f\n",
            w + 1, z, sv26_open26, p[0], p[1], p[2], MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8));
    }
}

/* (F11A) waves without falling: who went down this wave, the run paid at 3, 5, 10, 15... */
static void sv11a_watch(void)
{
    int w;
    if (getenv("TT_VS_OLDF11A") || vs_state != 0 || sv_over) return;
    for (w = 0; w < 2; w++) {
        int d = sv_dn(w) || (vs_fell[w] && !(w == 1 && sv_solo()));
        if (d && !sv11a_was[w]) { sv11a_fell = 1; ++sv11a_falls; if (getenv("TT_VS_SVLOG")) tt_dbg("[F11A] P%d down wave %d, run %d lost\n", w + 1, sv_wave, sv11a_run); }
        sv11a_was[w] = d;
    }
}
static void sv11a_wave_done(void)
{
    char t[48]; int b;
    if (getenv("TT_VS_OLDF11A") || sv_over) return;
    if (sv11a_fell) { sv11a_run = 0; sv11a_fell = 0; return; }
    ++sv11a_run; if (sv11a_run > sv11a_best) sv11a_best = sv11a_run;
    if (!(sv11a_run == 3 || (sv11a_run >= 5 && sv11a_run % 5 == 0))) return;
    b = 50 * sv11a_run; if (b > 750) b = 750;
    if (sv9_pts_ok()) { sv9_bonus((double)b); snprintf(t, sizeof t, tt_mode_text("%d WAVES WITHOUT FALLING! +%d", "%d OLEADAS SIN CAER! +%d"), sv11a_run, b); }
    else snprintf(t, sizeof t, tt_mode_text("%d WAVES WITHOUT FALLING!", "%d OLEADAS SIN CAER!"), sv11a_run);
    vs_notice_post(t, 2000u, 0, 0xFF40FF80u, 1);   /* (green) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11A] run %d at wave %d +%d\n", sv11a_run, sv_wave, b);
}
/* (F11B) the boss on the clock: his coming seen here, his fall timed in sv11b_slain, the notice 2.5 s late */
static void sv11b_watch(uint32_t now)
{
    if (getenv("TT_VS_OLDF11B")) return;
    if (!sv_boss_e) { sv11b_e = 0; sv11b_t = 0; }   /* (no boss: a failed wave forgets its clock) */
    if (sv_boss_required && sv_boss_e && sv_boss_e != sv11b_e && vs_state == 0) { sv11b_e = sv_boss_e; sv11b_t = now | 1u; }
    if (sv11b_due && (int32_t)(now - sv11b_due) >= 0) {
        sv11b_due = 0;
        if (!sv_over) vs_notice_post(sv11b_text, 2000u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    }
}
static void sv11b_slain(void)
{
    uint32_t now = coop_now(), dur, sec; int b, rec;
    if (getenv("TT_VS_OLDF11B") || !sv11b_t || sv11b_e != sv_boss_e) return;
    dur = now - sv11b_t; sv11b_t = 0; sv11b_e = 0;   /* (the next boss may wear the same actor) */
    if (dur < 1000u || dur > 900000u) return;
    sec = dur / 1000u; ++sv11b_n;
    rec = sv11b_n > 1 && dur < sv11b_best;
    if (!sv11b_best || dur < sv11b_best) sv11b_best = dur;
    b = sec < 30u ? 300 : sec < 60u ? 150 : 0;
    if (b && sv9_pts_ok()) {
        sv9_bonus((double)b);
        snprintf(sv11b_text, sizeof sv11b_text, rec ? tt_mode_text("BOSS DOWN IN %u S: RECORD! +%d", "JEFE ABATIDO EN %u S: RECORD! +%d")
            : tt_mode_text("BOSS DOWN IN %u S! +%d", "JEFE ABATIDO EN %u S! +%d"), sec, b);
    } else snprintf(sv11b_text, sizeof sv11b_text, rec ? tt_mode_text("BOSS DOWN IN %u S: RECORD!", "JEFE ABATIDO EN %u S: RECORD!")
            : tt_mode_text("BOSS DOWN IN %u S", "JEFE ABATIDO EN %u S"), sec);
    sv11b_due = (now + 2500u) | 1u;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11B] boss %d down in %u ms wave %d +%d record %d\n", sv11b_n, dur, sv_wave, b, rec);
}
/* (F11C) the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill
   between) pay points and 2 arrows back; one bow kill 20 u off a wave is a long shot */
static int sv11c_on(void) { extern int tt_vs_no_ranged(void); return sv9d_on() && !getenv("TT_VS_OLDF11C") && !tt_vs_no_ranged(); }
static void sv11c_watch(uint32_t now)
{
    int w;
    if (!sv11c_on()) return;
    for (w = 0; w < 2; w++) {
        uint32_t a = w ? coop_p2 : coop_first_char; int am;
        if ((w == 1 && sv_solo()) || a < 0x10000u || !coop_va_ok(a, 0x500u)) { sv11c_am[w] = -1; continue; }
        am = (int)(MEM32(a + 0x304) & 0xFFFFu);
        if (vs_state == 0 && sv11c_am[w] > am && sv11c_am[w] - am <= 3) sv11c_shot[w] = now | 1u;   /* (an arrow loosed) */
        sv11c_am[w] = am;
    }
}
static void sv11c_kill(uint32_t e, int who)
{
    uint32_t a, now = coop_now(); float dx, dy, d2; char t[48]; int b, k;
    if (!sv11c_on() || who < 0 || who > 1) return;
    a = who ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || e < 0x10000u || !coop_va_ok(e, 0x500u)) return;
    dx = MEMF(e + 0xF0) - MEMF(a + 0xF0); dy = MEMF(e + 0xF4) - MEMF(a + 0xF4); d2 = dx * dx + dy * dy;
    if (!sv11c_shot[who] || now - sv11c_shot[who] > 3000u || d2 < 49.0f) {   /* (the blade's: the run ends) */
        if (sv11c_run[who] >= 3 && getenv("TT_VS_SVLOG")) tt_dbg("[F11C] P%d bow run %d ended wave %d\n", who + 1, sv11c_run[who], sv_wave);
        sv11c_run[who] = 0;
        return;
    }
    ++sv11c_n; k = ++sv11c_run[who]; if (k > sv11c_best) sv11c_best = k;
    if (k % 3 == 0) {
        b = 40 * k; if (b > 400) b = 400;
        sv_ammo_add(who, 2);
        if (sv9_pts_ok()) {
            sv9_bonus((double)b);
            if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("HAWKEYE x%d! +%d, +2 ARROWS", "OJO DE HALCON x%d! +%d, +2 FLECHAS"), k, b);
            else snprintf(t, sizeof t, tt_mode_text("P%d HAWKEYE x%d! +%d, +2 ARROWS", "P%d OJO DE HALCON x%d! +%d, +2 FLECHAS"), who + 1, k, b);
        } else if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("HAWKEYE x%d! +2 ARROWS", "OJO DE HALCON x%d! +2 FLECHAS"), k);
        else snprintf(t, sizeof t, tt_mode_text("P%d HAWKEYE x%d! +2 ARROWS", "P%d OJO DE HALCON x%d! +2 FLECHAS"), who + 1, k);
        vs_notice_post(t, 1800u, 0, 0xFF40C0FFu, 1);   /* (gold) */
    } else if (d2 >= 400.0f && sv11c_lw != sv_wave) {
        sv11c_lw = sv_wave; ++sv11c_long; b = 100;
        if (sv9_pts_ok()) {
            sv9_bonus((double)b);
            if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("LONG SHOT! +%d", "TIRO LARGO! +%d"), b);
            else snprintf(t, sizeof t, tt_mode_text("P%d LONG SHOT! +%d", "P%d TIRO LARGO! +%d"), who + 1, b);
        } else if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("LONG SHOT!", "TIRO LARGO!"));
        else snprintf(t, sizeof t, tt_mode_text("P%d LONG SHOT!", "P%d TIRO LARGO!"), who + 1);
        vs_notice_post(t, 1500u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11C] P%d bow kill at %.1f u, %u ms after the arrow, run %d (best %d) total %d long %d wave %d\n",
        who + 1, sqrtf(d2), now - sv11c_shot[who], k, sv11c_best, sv11c_n, sv11c_long, sv_wave);
}
/* (F11D) the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer),
   lands twice and pays 40 */
static int sv11d_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF11D"); }
static int32_t sv11d_hit(int i, uint32_t e, int32_t h)
{
    int who, w; uint32_t a, args[2]; int32_t last, mx, extra; float fx, fy, dx, dy, fn, dn; char t[48];
    if (!sv11d_on() || i < 0 || i >= SV_MAXF || h <= 0 || e == sv_boss_e || sv9_ira_until || vs_state != 0) return h;
    last = sv_f[i].last_hp; mx = (int32_t)MEM32(e + 0x300);
    if (last <= h || mx <= 0 || mx > 2000000000 || last < mx) return h;   /* (not the first blow) */
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    fx = MEMF(e + 0x70); fy = MEMF(e + 0x74);
    dx = MEMF(a + 0xF0) - MEMF(e + 0xF0); dy = MEMF(a + 0xF4) - MEMF(e + 0xF4);
    fn = sqrtf(fx * fx + fy * fy); dn = sqrtf(dx * dx + dy * dy);
    if (fn < 0.5f || fn > 2.0f || dn < 0.01f || dn > 6.0f || (fx * dx + fy * dy) / (fn * dn) > -0.4f) return h;   /* (its back to him) */
    extra = last - h;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11d_n;
    if (sv9_pts_ok()) sv9_bonus(40.0);
    if (sv11d_n <= 3 || sv11d_n % 10 == 0) {
        if (sv11d_n <= 3) {
            if (sv_solo()) snprintf(t, sizeof t, "%s", sv9_pts_ok() ? tt_mode_text("FROM BEHIND! DOUBLE DAMAGE +40", "POR LA ESPALDA! DANO DOBLE +40")
                : tt_mode_text("FROM BEHIND! DOUBLE DAMAGE", "POR LA ESPALDA! DANO DOBLE"));
            else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("P%d FROM BEHIND! DOUBLE DAMAGE +40", "P%d POR LA ESPALDA! DANO DOBLE +40")
                : tt_mode_text("P%d FROM BEHIND! DOUBLE DAMAGE", "P%d POR LA ESPALDA! DANO DOBLE"), who);
        } else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("FROM BEHIND x%d! +40", "POR LA ESPALDA x%d! +40")
            : tt_mode_text("FROM BEHIND x%d!", "POR LA ESPALDA x%d!"), sv11d_n);
        vs_notice_post(t, 1400u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11D] P%d blow from behind on %08X at %.1f u: %d twice, hp %d->%d, n %d wave %d\n",
        who, e, dn, extra, last, h, sv11d_n, sv_wave);
    return h;
}
/* (F11E) the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first */
static int sv11e_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF11E"); }
static void sv11e_note(uint32_t e, int w, uint32_t now)
{
    uint32_t a; float dx, dy; int j;
    if (!sv11e_on() || w < 0 || w > 1 || (w == 1 && sv_solo()) || vs_state != 0 || e == sv_boss_e) return;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || e < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x500u)) return;
    dx = MEMF(e + 0xF0) - MEMF(a + 0xF0); dy = MEMF(e + 0xF4) - MEMF(a + 0xF4);
    if (dx * dx + dy * dy > 36.0f) return;
    if (!sv11e_t0[w]) { sv11e_t0[w] = now | 1u; sv11e_k[w] = 0; }
    for (j = 0; j < sv11e_k[w]; j++) if (sv11e_e[w][j] == e) return;
    if (sv11e_k[w] < 8) sv11e_e[w][sv11e_k[w]++] = e;
}
static void sv11e_hit(uint32_t e, uint32_t now)   /* (in the health loop: struck, still standing) */
{
    int who = coop_lastdmg_who(e); uint32_t a;
    if (who != 1 && who != 2) return;
    a = who == 2 ? coop_p2 : coop_first_char;
    if (a < 0x10000u || MEM32(e + 0x4BC) != a) return;
    sv11e_note(e, who - 1, now);
}
static void sv11e_frame(uint32_t now)
{
    int w, k, b; char t[48];
    if (!sv11e_on()) return;
    for (w = 0; w < 2; w++) {
        if (!sv11e_t0[w] || now - sv11e_t0[w] < 400u) continue;
        k = sv11e_k[w]; sv11e_t0[w] = 0; sv11e_k[w] = 0;
        if (k < 3 || vs_state != 0) continue;
        ++sv11e_n; if (k > sv11e_best) sv11e_best = k;
        b = 50 * (k - 1); if (b > 400) b = 400;
        if (sv9_pts_ok()) {
            sv9_bonus((double)b);
            if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("SWEEP x%d! +%d", "BARRIDO x%d! +%d"), k, b);
            else snprintf(t, sizeof t, tt_mode_text("P%d SWEEP x%d! +%d", "P%d BARRIDO x%d! +%d"), w + 1, k, b);
        } else if (sv_solo()) snprintf(t, sizeof t, tt_mode_text("SWEEP x%d!", "BARRIDO x%d!"), k);
        else snprintf(t, sizeof t, tt_mode_text("P%d SWEEP x%d!", "P%d BARRIDO x%d!"), w + 1, k);
        vs_notice_post(t, 1500u, 0, 0xFF40FF80u, 1);   /* (green) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F11E] P%d sweep x%d +%d (n %d best %d) wave %d\n", w + 1, k, b, sv11e_n, sv11e_best, sv_wave);
    }
}
/* (F11F) adrenaline: a hero at a quarter of his health or less strikes half again as hard */
static int sv11f_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF11F"); }
static int32_t sv11f_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w; uint32_t a, args[2]; int32_t hp, mx, extra; char t[48];
    if (!sv11f_on() || h <= 0 || last <= h || e == sv_boss_e || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a || coop_down[w] || vs_fell[w]) return h;
    hp = (int32_t)MEM32(a + 0x2FC); mx = (int32_t)MEM32(a + 0x300);
    if (hp <= 0 || mx <= 0 || mx > 2000000000 || hp > mx / 4) return h;   /* (a quarter or less) */
    extra = (last - h) / 2; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (half the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11f_n;
    if (sv11f_wave[w] != sv_wave) {
        sv11f_wave[w] = sv_wave;
        if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("ADRENALINE! DAMAGE +50%", "ADRENALINA! DANO +50%"));
        else snprintf(t, sizeof t, tt_mode_text("P%d ADRENALINE! DAMAGE +50%%", "P%d ADRENALINA! DANO +50%%"), who);
        vs_notice_post(t, 1600u, 0, 0xFF4040FFu, 1);   /* (red) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11F] P%d adrenaline (hp %d of %d) on %08X: +%d, hp %d->%d, n %d wave %d\n",
        who, hp, mx, e, extra, last, h, sv11f_n, sv_wave);
    return h;
}
/* (F11G) the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice */
static int sv11g_on(void) { return sv9d_on() && sv9z_on() && !getenv("TT_VS_OLDF11G"); }
static int32_t sv11g_hit(uint32_t e, int32_t last, int32_t h, uint32_t now)
{
    int who, w; uint32_t a, args[2]; int32_t extra; char t[48];
    if (!sv11g_on() || h <= 0 || last <= h || e == sv_boss_e || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    if (sv9z_e[w] != e || !sv9z_t[w] || now - sv9z_t[w] > 1500u || sv11g_used[w] == sv9z_t[w]) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a || coop_down[w] || vs_fell[w]) return h;
    sv11g_used[w] = sv9z_t[w];   /* (one counter a blow taken) */
    extra = last - h;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11g_n;
    if (sv9_pts_ok()) sv9_bonus(30.0);
    if (sv11g_n <= 3 || sv11g_n % 10 == 0) {
        if (sv11g_n <= 3) {
            if (sv_solo()) snprintf(t, sizeof t, "%s", sv9_pts_ok() ? tt_mode_text("COUNTER! DOUBLE DAMAGE +30", "CONTRAATAQUE! DANO DOBLE +30")
                : tt_mode_text("COUNTER! DOUBLE DAMAGE", "CONTRAATAQUE! DANO DOBLE"));
            else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("P%d COUNTER! DOUBLE DAMAGE +30", "P%d CONTRAATAQUE! DANO DOBLE +30")
                : tt_mode_text("P%d COUNTER! DOUBLE DAMAGE", "P%d CONTRAATAQUE! DANO DOBLE"), who);
        } else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("COUNTER x%d! +30", "CONTRAATAQUE x%d! +30")
            : tt_mode_text("COUNTER x%d!", "CONTRAATAQUE x%d!"), sv11g_n);
        vs_notice_post(t, 1400u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11G] P%d counter on %08X %u ms after its blow: %d twice, hp %d->%d, n %d wave %d\n",
        who, e, now - sv9z_t[w], extra, last, h, sv11g_n, sv_wave);
    return h;
}
/* (F11H) the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it */
static int sv11h_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF11H"); }
static int32_t sv11h_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w; uint32_t a, args[2]; int32_t mx; char t[48];
    if (!sv11h_on() || h <= 0 || last <= h || e == sv_boss_e || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    mx = (int32_t)MEM32(e + 0x300);
    if (mx <= 0 || mx > 2000000000 || (int64_t)h * 100 > (int64_t)mx * 15) return h;   /* (15 % or less left) */
    args[0] = (uint32_t)(h + 10); args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (the rest, as WRATH) */
    h = (int32_t)MEM32(e + 0x2FC);
    if (h > 0) return h;
    ++sv11h_n;
    if (sv9_pts_ok()) sv9_bonus(20.0);
    if (sv11h_n <= 3 || sv11h_n % 25 == 0) {
        if (sv11h_n > 3) snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("FINISHED x%d! +20", "REMATES x%d! +20")
            : tt_mode_text("FINISHED x%d!", "REMATES x%d!"), sv11h_n);
        else if (sv_solo()) snprintf(t, sizeof t, "%s", sv9_pts_ok() ? tt_mode_text("FINISHED! +20", "REMATE! +20") : tt_mode_text("FINISHED!", "REMATE!"));
        else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("P%d FINISHED! +20", "P%d REMATE! +20") : tt_mode_text("P%d FINISHED!", "P%d REMATE!"), who);
        vs_notice_post(t, 1200u, 0, 0xFFFFFFFFu, 1);   /* (white) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11H] P%d finished %08X (hp %d of %d after the blow, was %d), n %d wave %d\n",
        who, e, (int)args[0] - 10, mx, last, sv11h_n, sv_wave);
    return h;
}
/* (F11I) the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice */
static int sv11i_on(void) { return sv9d_on() && !getenv("TT_VS_OLDF11I"); }
static int32_t sv11i_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w; uint32_t a, args[2]; int32_t extra, hh; char t[48];
    if (!sv11i_on() || h <= 0 || last <= h || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    hh = (int32_t)MEM32(a + 0x2FC);
    if (hh < sv11i_hp[w] || coop_down[w] || vs_fell[w]) sv11i_chain[w] = 0;   /* (hurt since his last blow: the chain breaks) */
    sv11i_hp[w] = hh;
    if (coop_down[w] || vs_fell[w] || hh <= 0) return h;
    if (++sv11i_chain[w] % 8) return h;
    extra = last - h;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11i_n;
    if (sv9_pts_ok()) sv9_bonus(15.0);
    if (sv11i_n <= 3 || sv11i_n % 10 == 0) {
        if (sv11i_n > 3) snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("CRITICALS x%d! +15", "CRITICOS x%d! +15")
            : tt_mode_text("CRITICALS x%d!", "CRITICOS x%d!"), sv11i_n);
        else if (sv_solo()) snprintf(t, sizeof t, "%s", sv9_pts_ok() ? tt_mode_text("CRITICAL! 8 CLEAN HITS +15", "GOLPE CRITICO! 8 SIN DANO +15")
            : tt_mode_text("CRITICAL! 8 CLEAN HITS", "GOLPE CRITICO! 8 SIN DANO"));
        else snprintf(t, sizeof t, sv9_pts_ok() ? tt_mode_text("P%d CRITICAL! 8 CLEAN HITS +15", "P%d GOLPE CRITICO! 8 SIN DANO +15")
            : tt_mode_text("P%d CRITICAL! 8 CLEAN HITS", "P%d GOLPE CRITICO! 8 SIN DANO"), who);
        vs_notice_post(t, 1300u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11I] P%d critical on %08X (chain %d, hero hp %d): %d twice, hp %d->%d, n %d wave %d\n",
        who, e, sv11i_chain[w], hh, extra, last, h, sv11i_n, sv_wave);
    return h;
}
/* (F11J) the last one standing (coop): while his partner is down, a hero strikes half again as hard */
static int sv11j_on(void) { return sv9d_on() && !sv_solo() && !getenv("TT_VS_OLDF11J"); }
static int32_t sv11j_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w, o; uint32_t a, args[2]; int32_t extra; char t[48];
    if (!sv11j_on() || h <= 0 || last <= h || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1; o = 1 - w;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a || coop_down[w] || vs_fell[w]) return h;
    if (!coop_down[o] && !vs_fell[o]) { sv11j_said[w] = 0; return h; }   /* (the partner is up: re-armed) */
    extra = (last - h) / 2; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (half the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11j_n;
    if (!sv11j_said[w]) {
        sv11j_said[w] = 1;
        snprintf(t, sizeof t, tt_mode_text("P%d LAST ONE STANDING! DAMAGE +50%%", "P%d SOLO ANTE ELLOS! DANO +50%%"), who);
        vs_notice_post(t, 1600u, 0, 0xFF40A0FFu, 1);   /* (orange) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11J] P%d alone (P%d down) on %08X: +%d, hp %d->%d, n %d wave %d\n",
        who, o + 1, e, extra, last, h, sv11j_n, sv_wave);
    return h;
}
/* (F11K) the opening blow: a hero's first blow on an untouched orc lands half again as hard */
static int32_t sv11k_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w; uint32_t a, args[2]; int32_t mx, extra; char t[48];
    if (!sv9d_on() || getenv("TT_VS_OLDF11K") || h <= 0 || last <= h || e == sv_boss_e || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    if (w == 1 && sv_solo()) return h;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    mx = (int32_t)MEM32(e + 0x300);
    if (mx <= 0 || mx > 2000000000 || (int64_t)(sv_rev1_full > last ? sv_rev1_full : last) * 100 < (int64_t)mx * 98) return h;   /* (he had been touched already; REV1B: the health before the blow) */
    extra = (last - h) / 2; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (half the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11k_n;
    if (sv9_pts_ok()) sv9_bonus(5.0);
    if (sv11k_n <= 3 || sv11k_n % 20 == 0) {
        if (sv11k_n > 3) snprintf(t, sizeof t, tt_mode_text("OPENINGS x%d!", "APERTURAS x%d!"), sv11k_n);
        else if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("OPENING BLOW! +50%", "GOLPE DE APERTURA! +50%"));
        else snprintf(t, sizeof t, tt_mode_text("P%d OPENING BLOW! +50%%", "P%d GOLPE DE APERTURA! +50%%"), who);
        vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11K] P%d opened on %08X: +%d, hp %d->%d of %d, n %d wave %d\n",
        who, e, extra, last, h, mx, sv11k_n, sv_wave);
    return h;
}
/* (F11L) the pincer (coop): a blow on the orc the partner struck less than 1.5 s ago lands a third harder */
static int32_t sv11l_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w, o, pin; uint32_t a, now, args[2]; int32_t extra; char t[48];
    if (!sv9d_on() || sv_solo() || getenv("TT_VS_OLDF11L") || h <= 0 || last <= h || sv9_ira_until || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1; o = 1 - w;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    now = coop_now();
    pin = sv11l_e[o] == e && now - sv11l_t[o] < 1500u && !coop_down[o] && !vs_fell[o];
    sv11l_e[w] = e; sv11l_t[w] = now;
    if (!pin) return h;
    sv11l_e[o] = 0;   /* (one pincer per pair of blows) */
    extra = (last - h) / 3; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (a third of the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11l_n;
    if (sv9_pts_ok()) sv9_bonus(5.0);
    if (sv11l_n <= 3 || sv11l_n % 20 == 0) {
        if (sv11l_n > 3) snprintf(t, sizeof t, tt_mode_text("PINCERS x%d!", "PINZAS x%d!"), sv11l_n);
        else snprintf(t, sizeof t, "%s", tt_mode_text("PINCER ATTACK! +30%", "ATAQUE EN PINZA! +30%"));
        vs_notice_post(t, 1100u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11L] P%d pincer with P%d on %08X: +%d, hp %d->%d, n %d wave %d\n",
        who, o + 1, e, extra, last, h, sv11l_n, sv_wave);
    return h;
}
/* (F11M) back to back (coop): both heroes up and within 6 units of each other: an orc's blow lands 20 % softer */
static int sv11m_said; static uint32_t sv11m_t;
static float sv11m_close(int victim, float d)
{
    uint32_t a = coop_first_char, b = coop_p2; float dx, dy, dz, r;
    if (!sv9d_on() || sv_solo() || getenv("TT_VS_OLDF11M") || victim < 0 || victim > 1 || !(d > 0.0f) || vs_state != 0) return d;
    if (a < 0x10000u || b < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(b, 0x500u)) return d;
    if (coop_down[0] || coop_down[1] || vs_fell[0] || vs_fell[1]) return d;
    dx = MEMF(a + 0xF0) - MEMF(b + 0xF0); dy = MEMF(a + 0xF4) - MEMF(b + 0xF4); dz = MEMF(a + 0xF8) - MEMF(b + 0xF8);
    r = sqrtf(dx * dx + dy * dy + dz * dz);
    if (!(r == r)) return d;
    if (r > 10.0f) sv11m_said = 0;   /* (apart: re-armed) */
    if (r > 6.0f) return d;
    if (!sv11m_said && coop_now() - sv11m_t > 20000u) {
        sv11m_said = 1; sv11m_t = coop_now();
        vs_notice_post(tt_mode_text("BACK TO BACK! DAMAGE TAKEN -20%", "ESPALDA CON ESPALDA! DANO -20%"), 1500u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11M] back to back (%.1f u): P%d takes %.0f -> %.0f wave %d\n", r, victim + 1, d, d * 0.8f, sv_wave);
    return d * 0.8f;
}
/* (F11N) no let up: a hero's third and later blow in a row on the same orc (less than 2 s apart) lands 20 % harder */
static int32_t sv11n_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, w; uint32_t a, now, args[2]; int32_t extra; char t[48];
    if (!sv9d_on() || getenv("TT_VS_OLDF11N") || h <= 0 || last <= h || vs_state != 0) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    w = who - 1;
    a = w ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    now = coop_now();
    if (sv11n_e[w] == e && now - sv11n_t[w] < 2000u) ++sv11n_c[w]; else sv11n_c[w] = 1;
    sv11n_e[w] = e; sv11n_t[w] = now;
    if (sv11n_c[w] < 3 || sv9_ira_until) return h;
    extra = (last - h) / 5; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (a fifth of the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11n_n;
    if (sv9_pts_ok()) sv9_bonus(2.0);
    if (sv11n_n <= 3 || sv11n_n % 25 == 0) {
        if (sv11n_n > 3) snprintf(t, sizeof t, tt_mode_text("NO LET UP x%d!", "SIN SOLTARLO x%d!"), sv11n_n);
        else snprintf(t, sizeof t, "%s", tt_mode_text("NO LET UP! +20%", "SIN SOLTARLO! +20%"));
        vs_notice_post(t, 1000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11N] P%d blow %d in a row on %08X: +%d, hp %d->%d, n %d wave %d\n",
        who, sv11n_c[w], e, extra, last, h, sv11n_n, sv_wave);
    return h;
}
/* (F11O) the breather: below half health, no blow for 8 s and no orc within 10 units: 1 % of his health back a second,
   up to half */
static void sv11o_frame(uint32_t now)
{
    int w, i, near; uint32_t a; int32_t h, mx, add; float x0, y0, z0;
    if (!sv9d_on() || getenv("TT_VS_OLDF11O") || vs_state != 0 || sv_over) return;
    for (w = 0; w < 2; ++w) {
        if (w == 1 && sv_solo()) break;
        a = w ? coop_p2 : coop_first_char;
        if (a < 0x10000u || !coop_va_ok(a, 0x500u)) continue;
        h = (int32_t)MEM32(a + 0x2FC); mx = (int32_t)MEM32(a + 0x300);
        if (h <= 0 || mx <= 0 || mx > 100000 || coop_down[w] || vs_fell[w]) { sv11o_hp[w] = h; sv11o_hit[w] = now; continue; }
        if (h < sv11o_hp[w] || !sv11o_hit[w]) sv11o_hit[w] = now;   /* (a blow: the 8 s start again) */
        sv11o_hp[w] = h;
        if (h * 2 >= mx || now - sv11o_hit[w] < 8000u || (int32_t)(now - sv11o_tick[w]) < 0) continue;
        sv11o_tick[w] = now + 1000u;
        x0 = MEMF(a + 0xF0); y0 = MEMF(a + 0xF4); z0 = MEMF(a + 0xF8); near = 0;
        for (i = 0; i < sv_nf && i < SV_MAXF && !near; i++) {
            uint32_t e = sv_f[i].e; float dx, dy, dz;
            if (!sv_standing(e) || !coop_va_ok(e, 0x500u)) continue;
            dx = MEMF(e + 0xF0) - x0; dy = MEMF(e + 0xF4) - y0; dz = MEMF(e + 0xF8) - z0;
            if (dx * dx + dy * dy <= 100.0f && dz * dz <= 36.0f) near = 1;
        }
        if (near) continue;
        add = mx / 100; if (add < 1) add = 1;
        h = h + add > mx / 2 ? mx / 2 : h + add;
        MEM32(a + 0x2FC) = (uint32_t)h; sv11o_hp[w] = h;
        if (!sv11o_told) {
            sv11o_told = 1;
            vs_notice_post(tt_mode_text("BREATHER: HEALTH BACK UP TO 50%", "RESPIRO: RECUPERAS VIDA HASTA 50%"), 1800u, 0, 0xFF40FF80u, 1);   /* (green) */
        }
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F11O] P%d breather: hp %d/%d wave %d\n", w + 1, h, mx, sv_wave);
    }
}
/* (F11P) the charge: the heroes' first blow of each wave opens 10 s in which their blows land 25 % harder */
static int32_t sv11p_hit(uint32_t e, int32_t last, int32_t h)
{
    int who; uint32_t a, now, args[2]; int32_t extra;
    if (!sv9d_on() || getenv("TT_VS_OLDF11P") || h <= 0 || last <= h || vs_state != 0 || sv_over) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    a = who == 2 ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    now = coop_now();
    if (sv11p_wave != sv_wave) {   /* (the wave's first blow: the charge) */
        sv11p_wave = sv_wave; sv11p_until = (now + 10000u) | 1u;
        vs_notice_post(tt_mode_text("CHARGE! +25% FOR 10 S", "A LA CARGA! +25% DURANTE 10 S"), 1300u, 0, 0xFF40A0FFu, 1);   /* (orange) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F11P] wave %d: P%d's first blow, the charge\n", sv_wave, who);
    }
    if (!sv11p_until || (int32_t)(now - sv11p_until) >= 0 || sv9_ira_until) return h;
    extra = (last - h) / 4; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (a quarter of the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11P] P%d charge blow on %08X: +%d, hp %d->%d wave %d\n", who, e, extra, last, h, sv_wave);
    return h;
}
/* (F11Q) grit: a hero struck 3 times with less than 1.5 s between blows takes half damage for 3 s (then 10 s before
   it can come again) */
static float sv11q_grit(int victim, float d)
{
    uint32_t now;
    if (!sv9d_on() || getenv("TT_VS_OLDF11Q") || victim < 0 || victim > 1 || !(d > 0.0f) || vs_state != 0 || sv_over) return d;
    if (coop_down[victim] || vs_fell[victim]) return d;
    now = coop_now();
    if (sv11q_until[victim] && (int32_t)(now - sv11q_until[victim]) < 0) {   /* (its 3 s) */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[F11Q] grit: P%d takes %.0f -> %.0f wave %d\n", victim + 1, d, d * 0.5f, sv_wave);
        return d * 0.5f;
    }
    if (sv11q_until[victim] && now - sv11q_until[victim] < 10000u) return d;   /* (the 10 s after) */
    if (sv11q_t[victim] && now - sv11q_t[victim] < 1500u) ++sv11q_c[victim]; else sv11q_c[victim] = 1;
    sv11q_t[victim] = now;
    if (sv11q_c[victim] < 3) return d;
    sv11q_c[victim] = 0; sv11q_until[victim] = (now + 3000u) | 1u; ++sv11q_n;
    if (!sv11q_said || now - sv11q_said >= 15000u) {
        sv11q_said = now | 1u;
        vs_notice_post(tt_mode_text("GRIT! DAMAGE -50% FOR 3 S", "AGUANTE! DANO -50% DURANTE 3 S"), 1300u, 0, 0xFF40FF80u, 1);   /* (green) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11Q] P%d struck 3 times fast: grit for 3 s, n %d wave %d\n", victim + 1, sv11q_n, sv_wave);
    return d * 0.5f;
}
/* (F11R) covering fire (coop): a hero's blow on an orc that struck his partner in the last 3 s lands 30 % harder */
static void sv11r_note(uint32_t be, int victim)
{
    int k;
    if (sv_solo() || victim < 0 || victim > 1 || be < 0x10000u) return;
    for (k = 0; k < 8; ++k) if (sv11r_be[k] == be) break;
    if (k == 8) { k = sv11r_k; sv11r_k = (sv11r_k + 1) & 7; }
    sv11r_be[k] = be; sv11r_vic[k] = victim; sv11r_t[k] = coop_now() | 1u;
}
static int32_t sv11r_hit(uint32_t e, int32_t last, int32_t h)
{
    int who, k; uint32_t a, now, args[2]; int32_t extra;
    if (!sv9d_on() || sv_solo() || getenv("TT_VS_OLDF11R") || h <= 0 || last <= h || vs_state != 0 || sv_over || sv9_ira_until) return h;
    who = coop_lastdmg_who(e);
    if (who != 1 && who != 2) return h;
    a = who == 2 ? coop_p2 : coop_first_char;
    if (a < 0x10000u || !coop_va_ok(a, 0x500u) || !coop_va_ok(e, 0x530u) || MEM32(e + 0x4BC) != a) return h;
    now = coop_now();
    for (k = 0; k < 8; ++k)
        if (sv11r_be[k] == e && sv11r_vic[k] == 2 - who && sv11r_t[k] && now - sv11r_t[k] < 3000u) break;   /* (it struck the partner) */
    if (k == 8) return h;
    extra = (last - h) * 3 / 10; if (extra < 1) extra = 1;
    args[0] = (uint32_t)extra; args[1] = 0;
    MEM8(e + 0x526) = 1; coop_lastdmg_note(e, who);
    tt_gcall(0x00084220u, e, 2, args);   /* (3/10 of the blow again, as FURY) */
    h = (int32_t)MEM32(e + 0x2FC);
    ++sv11r_n;
    if (sv9_pts_ok()) sv9_bonus(3.0);
    if (!sv11r_said || now - sv11r_said >= 12000u) {
        sv11r_said = now | 1u;
        vs_notice_post(tt_mode_text("COVERING YOU! +30%", "TE CUBRO! +30%"), 1000u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F11R] P%d covers P%d on %08X: +%d, hp %d->%d, n %d wave %d\n", who, 3 - who, e, extra, last, h, sv11r_n, sv_wave);
    return h;
}
/* (F10Z) the next wave's warning: 3 s before the pause ends */
static uint32_t sv_f4i_gap(void);
static void sv10z_gap(uint32_t now)
{
    uint32_t gap, el; char t[48];
    if (getenv("TT_VS_OLDF10Z") || vs_state != 1 || sv_over || sv10z_said == sv_wave) return;
    gap = sv_f4i_gap();
    if (gap < 6000u) return;
    el = now - vs_t;
    if (el + 3000u < gap || el >= gap) return;
    sv10z_said = sv_wave;
    snprintf(t, sizeof t, tt_mode_text("WAVE %d IN 3 S: GET READY", "OLEADA %d EN 3 S: PREPARATE"), sv_wave + 1);
    vs_notice_post(t, 2200u, 0, 0xFF40E0FFu, 1);   /* (yellow) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F10Z] wave %d warned, pause %u el %u\n", sv_wave + 1, gap, el);
}
/* These menus read the real pad, which stays available while a hero is down. */
static uint32_t vs_respawn_buttons(uint32_t *previous)
{
    XBOX_INPUT_STATE state = { 0 };
    uint32_t port = MEM32(0x1CB8B4u), held, pressed;
    const char *test = getenv("TT_VS_TESTRESPAWN_BUTTONS");
    if (test && coop_down[0]) {   /* (C33B) real deaths too; "DDX": one press every 0.5 s from 0.9 s; no X in it: X at 2.4 s */
        uint32_t t0 = sv_rise_t && (int32_t)(sv_rise_t - coop_down_t[0]) > 0 ? sv_rise_t : coop_down_t[0];   /* (co-op SV: the menu opens when the last one falls) */
        uint32_t age = coop_now() - t0, slot; size_t n = strlen(test);
        held = 0;
        if (age >= 900u) { slot = (age - 900u) / 500u; if (slot < n && (age - 900u) % 500u < 200u) {
            char c = test[slot]; held = c == 'U' ? 1u : c == 'D' ? 2u : c == 'L' ? 4u : c == 'R' ? 8u : c == 'X' ? 16u : 0u; } }
        if (!strchr(test, 'X') && age >= 2400u && age < 2700u) held = 16u;
        pressed = held & ~*previous;
        *previous = held;
        return pressed;
    }
    if (xbox_InputGetState(port < 4u ? port : 0, &state) != 0) {
        *previous = ~0u;
        return 0;
    }
    held = (state.Gamepad.wButtons & 15u) | (state.Gamepad.bAnalogButtons[2] > 64 ? 16u : 0u);
    pressed = held & ~*previous;
    *previous = held;
    return pressed;
}

enum { SV_RISE_CONTINUE, SV_RISE_ARMOUR, SV_RISE_ARCHER, SV_RISE_HERO };
#define SV_RISE_HERO_PRICE 600
static int sv_rise_rows(void)
{
    if (!sv30_enabled("TT_VS_SVNOSHOP")) return 1;
    return sv_solo() && coop_va_ok(coop_twin, 0x500u) && strcmp(vs_skin_name(0), vs_skin_name(1)) ? 4 : 3;
}

static void sv_rise_menu(uint32_t now)
{
    char choice[48];
    uint32_t press, age = now - sv_rise_t;
    int rows, cost = 0, upgrade = -1;
    if ((int32_t)age < 0) return;
    if (tt_vs_cpu(0) > 0) {
        if (age < 2500u) return;
    } else {
        extern int tt_vs_no_ranged(void);
        rows = sv_rise_rows();
        if (sv_rise_row >= rows) sv_rise_row = 0;
        press = vs_respawn_buttons(&sv_rise_buttons);
        if (press & 1u) sv_rise_row = (sv_rise_row + rows - 1) % rows;
        if (press & 2u) sv_rise_row = (sv_rise_row + 1) % rows;
        if (sv_rise_row == SV_RISE_ARMOUR || sv_rise_row == SV_RISE_ARCHER) {
            upgrade = sv_rise_row == SV_RISE_ARMOUR ? SVU_TOUGH : SVU_ARCHER;
            cost = sv30_prices[upgrade + 2];
            snprintf(choice, sizeof choice, "%s %d", sv_rise_row == SV_RISE_ARMOUR
                ? tt_mode_text("ARMOUR", "ARMADURA") : tt_mode_text("ARROWS", "FLECHAS"), cost);
        } else if (sv_rise_row == SV_RISE_HERO) {
            cost = sv_alt_unlocked ? 0 : SV_RISE_HERO_PRICE;
            snprintf(choice, sizeof choice, "%s %d", vs_skin_name(1), cost);
        } else snprintf(choice, sizeof choice, "%s", tt_mode_text("CONTINUE", "CONTINUAR"));

        if (age < 15000u && !(press & 16u)) {
            snprintf(sv_rise_line, sizeof sv_rise_line, tt_mode_text("LIVES %d | %d PTS | %s (%us)",
                "VIDAS %d | %d PTS | %s (%us)"), sv_lives, (int)sv30_points, choice,
                (unsigned)((15000u - age + 999u) / 1000u));
            return;
        }
        if (age < 15000u && (press & 16u)) {
            if (sv30_points < cost) {
                sv_msg(tt_mode_text("NOT ENOUGH POINTS", "FALTAN PUNTOS"), 850u);
                sv_rise_row = SV_RISE_CONTINUE;
                return;
            }
            if (upgrade >= 0) {
                if (sv_noup() || sv_up[0][upgrade] >= 3 || (upgrade == SVU_ARCHER && tt_vs_no_ranged())) {
                    sv_msg(tt_mode_text("UPGRADE UNAVAILABLE", "MEJORA NO DISPONIBLE"), 850u);
                    sv_rise_row = SV_RISE_CONTINUE;
                    return;
                }
                ++sv_up[0][upgrade];
                if (upgrade == SVU_ARCHER) sv_ammo_add(0, 10);
            } else if (sv_rise_row == SV_RISE_HERO) {
                if (!sv_rise_swap(now)) {
                    sv_msg(tt_mode_text("HERO UNAVAILABLE", "HEROE NO DISPONIBLE"), 850u);
                    sv_rise_row = SV_RISE_CONTINUE;
                    return;
                }
                sv_alt_unlocked = 1;
            }
            sv30_points -= cost;
            tt_dbg("[SVRESPAWN] choice %d cost %d points %.0f\n", sv_rise_row, cost, sv30_points);
        }
    }
    if (age >= 15000u || tt_vs_cpu(0) > 0) tt_dbg("[SVRESPAWN] default continue\n");
    sv_rise_t = 0;
    sv_rise_line[0] = 0;
    sv_rise(now);
}

static void sv_frame(uint32_t now)   /* (vs_frame, the enemies placed) the wave: the slain back, revives, rewards, the line on screen */
{
    sv12_lean_init();   /* (SV12A) */
    int i, w; static unsigned diag48; int trace48=getenv("TT_VS_SV48DIAG") && diag48++<100u;
    if (sv_on()) c6v_tick(now);   /* (C6V) */
    if(trace48)tt_dbg("[SV48] frame_enter t %u state %d over %d\n",now,vs_state,sv_over);
    if (sv_on() && !sv_over) sv_bench(now);   /* (B20) alone: P2 kept out, the countdown and the wave's end too */
    if (sv_on() && !sv_over) sv11b_watch(now);   /* (F11B) the boss on the clock */
    if (sv_on() && !sv_over) sv10z_gap(now);   /* (F10Z) the next wave's warning */
    if (sv_on() && !sv_over) sv11a_watch();   /* (F11A) who went down */
    if (sv_on() && !sv_over) sv11c_watch(now);   /* (F11C) the arrows loosed */
    if (sv_on() && !sv_over) sv11e_frame(now);   /* (F11E) the sweep */
    if (!sv_on() || vs_state != 0 || sv_over) return;
    sv41_health();
    if (sv_rise_t) {
        sv_rise_menu(now);
        if (sv_rise_t) return;
    }
    sv_note();
    if (sv26_on()) {
        if(trace48)tt_dbg("[SV48] tick_before t %u\n",now);
        sv26_tick(now);
        if(trace48)tt_dbg("[SV48] tick_after t %u\n",now);
        sv_loot_frame(now); sv_hunt(now);
        sv30_frame();
        if (!getenv("TT_VS_SVNOPULL") && (!sv41_on("TT_VS_SVNOGAPS")
            || MEM32(0x1BB2A4u) == 3u)) sv_pull25(now);
        goto sv26_heroes26;
    }
    if (!sv_old24()) { sv_boss_frame(now); sv_loot_frame(now); }
    sv_event_frame25(now);
    sv_spot_sample(now); sv_ev_frame(now); sv_hunt(now);
    if (getenv("TT_VS_TRIGDUMP")) { static unsigned lv = ~0u; static uint32_t prof; uint32_t cm = MEM32(0x43B164u), a = coop_first_char;   /* (B24, research) the level's triggers and cameras */
        if (lv != coop_level_n) { uint32_t nd, tr, d = MEM32(0x8D2480u); int n = 0; lv = coop_level_n;
            tt_dbg("[TRIG] default camera %08X vt %08X name '%.32s' +E38 %08X, cm %08X profile %08X\n", d, d >= 0x10000u ? MEM32(d) : 0, d >= 0x10000u && MEM32(d + 0x18) >= 0x10000u && MEM32(d + 0x18) < 0x88000000u ? (const char *)XBOX_PTR(MEM32(d + 0x18)) : "?", d >= 0x10000u ? MEM32(d + 0xE38) : 0, cm, cm >= 0x10000u ? MEM32(cm + 0x18) : 0);
            for (nd = MEM32(0x43B068u); nd >= 0x10000u && nd < 0x88000000u && n < 400; nd = MEM32(nd + 4), n++) { uint32_t h; tr = MEM32(nd + 0x380); if (tr < 0x10000u || tr >= 0x88000000u) continue; h = MEM32(tr + 0x18);
                tt_dbg("[TRIG] %3d node %08X trigger %08X vt %08X kind %u +324 %08X +110 %08X name '%.40s' at %.1f %.1f %.1f | 2C0 %.1f %.1f %.1f %.1f %.1f %.1f %.1f\n",n, nd, tr, MEM32(tr), MEM32(tr + 0x320), MEM32(tr + 0x324), MEM32(tr + 0x110),
                    h >= 0x10000u && h < 0x88000000u ? (const char *)XBOX_PTR(h) : "?", MEMF(tr + 0xF0), MEMF(tr + 0xF4), MEMF(tr + 0xF8), MEMF(tr + 0x2C0), MEMF(tr + 0x2C4), MEMF(tr + 0x2C8), MEMF(tr + 0x2CC), MEMF(tr + 0x2D0), MEMF(tr + 0x2D4), MEMF(tr + 0x2D8)); } }
        if (cm >= 0x10000u && a >= 0x10000u && MEM32(cm + 0x18) != prof) { prof = MEM32(cm + 0x18);
            tt_dbg("[TRIG] camera profile now %08X (+150 %08X) at P1 %.1f %.1f %.1f, eye %.1f %.1f %.1f\n",prof, MEM32(cm + 0x150), MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8), MEMF(cm + 0x50), MEMF(cm + 0x54), MEMF(cm + 0x58)); } }
    if (getenv("TT_VS_SVDIAG")) { static uint32_t dt; if (now - dt > 3000u) { dt = now;   /* (research) each orc's record, words 0..0x5FC */
        for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; char b[3200]; int o, k = 0;
            for (o = 0; o < 0x600 && k < (int)sizeof b - 12; o += 4) k += snprintf(b + k, sizeof b - k, " %08X", MEM32(e + (uint32_t)o));
            tt_dbg("[SVDIAG] %u %08X%s\n", now, e, b); } } }
    {   /* the slain back, far from the heroes, while kills are wanted: one each 400 ms at most */
        int left = sv_need - sv_kills, up = sv_alive();
        if (sv_hold_active25() && left < sv_cap()) left = sv_cap();
        if (!sv_old24() && sv_boss_required && !sv_boss_e && left < 1) left = 1;
        uint32_t dl = (uint32_t)(8000 - 600 * sv_wave); if ((int)dl < 1500) dl = 1500u;
        if (sv_mod == SVM_HORDE) dl /= 2u; else if (sv_mod == SVM_FURY) dl = dl * 7u / 10u;
        if (sv_patrol()) dl = 300u;   /* (B21: the patrol at once) */
        int cap = sv_cap();
        if (!(sv_batches25 > 0 && sv_event_enabled25(sv_event25)) && up < left && up < cap && now - sv_up_t >= 400u) for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float p[3];
            if (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(e)) continue;
            if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u) && !SV_GONE(e)) continue;
            if (!sv_f[i].dead_t) sv_f[i].dead_t = now | 1u;
            if (now - sv_f[i].dead_t < dl) continue;
            if (!sv_old24() && !SV_GONE(e) && now - sv_f[i].dead_t < 12000u) continue;   /* (B24) his body not yet gone: risen before, the body's end still came and his spawner took him (a ghost); no spawner, risen at 12 s */
            if (sv_old25()) {
                if (!sv_spot(p, sv_mod == SVM_AMBUSH ? 8.0f : sv_patrol() ? 10.0f : sv_old23() ? 18.0f : 14.0f, sv_mod == SVM_AMBUSH ? 15.0f : sv_patrol() ? 22.0f : sv_old23() ? 55.0f : 34.0f)) break;
            } else { int visible; float dot;
                if (coop_is_lurtz(e) || e == sv_boss_e) continue;
                if (!sv_spot25(p, sv_mod == SVM_AMBUSH ? 18.0f : 22.0f, 34.0f, 0, &visible, &dot)) continue;
            }
            if (!sv_old24() && (MEM32(e + 0x110) & 0x200000u)) {   /* (B24) back in his spawner's ready list: a revive there left a ghost; the spawner sends one out */
                uint32_t sp = sv_owner(e), v = 0, got = sp ? tt_gcall(MEM32(MEM32(sp) + 0xC4u), sp, 1, &v) : 0; int j;
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X in a spawner's pool: spawner %08X sends out %08X\n", e, sp, got);
                if (got < 0x10000u || MEM32(got) != 0x1741C0u || !sv_is_foe(got) || (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(got))) { sv_f[i].dead_t = now | 1u; continue; }
                if (got != e) { int32_t h0 = sv_f[i].hp0; j = sv_find(got);
                    if (j >= 0) { sv_f[j].e = e; sv_f[i].hp0 = sv_f[j].hp0; sv_f[j].hp0 = h0; sv_f[j].dead_t = now | 1u; sv_f[j].far_t = 0; }
                    sv_f[i].e = e = got; }
            }
            sv_f[i].elite = sv_mod == SVM_CAPTAINS || (sv_wave >= 3 && (int)(sv_rand() % 100u) < (sv_mod == SVM_HUNT ? 30 : (2 * sv_wave < 20 ? 2 * sv_wave : 20)));
            sv_put(e, p);
            { int32_t h = sv_hp_for(i); MEM32(e + 0x300) = (uint32_t)h; tt_foe_revive(e, h); }
            if (!sv_old24() && !(MEM32(e + 0x110) & 0x1000u)) { uint32_t a1 = 1; extern int tt_nspawners;   /* (B24) the body's end deactivated him (+0x110 0x9000 off): @Activate (vtable +0x30, 1), as a spawner's send-out does */
                tt_gcall(MEM32(MEM32(e) + 0x30u), e, 1, &a1);
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X activated: +110 %08X +49C %08X (spawners %d)\n", e, MEM32(e + 0x110), MEM32(e + 0x49C), tt_nspawners); }
            if (!sv_old24() && !getenv("TT_VS_SVNORESET")) { uint32_t a0 = 0, s0 = MEM32(e + 0x408), n0 = MEM32(e + 0x41C);   /* (B24) out of his death's pose: risen, he stood frozen in it (+0x41C 0x16/0x18, b24_t23/t26); 0x53000 on +0x3D8 with 0, as the game readies a character (0x81427) */
                tt_gcall(0x00053000u, e + 0x3D8u, 1, &a0);
                if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X reset: state %X->%X, pose %X->%X, health %d, +110 %08X\n", e, s0, MEM32(e + 0x408), n0, MEM32(e + 0x41C), (int32_t)MEM32(e + 0x2FC), MEM32(e + 0x110)); }
            if (!sv_old20()) { MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= getenv("TT_VS_SVWAKE") ? (uint32_t)strtoul(getenv("TT_VS_SVWAKE"), NULL, 16) : 0x9000u; }   /* (B20) not back to the spawner's pool, awake */
            if (!sv_old24()) sv_f[i].last_hp = (int32_t)MEM32(e + 0x2FC);
            sv_f[i].dead_t = 0; sv_f[i].far_t = 0; sv_up_t = now;
            if (!sv_old25()) { float dot; int hidden = sv_hidden25(p, &dot); sv_chase25[i].e = 0;
                tt_dbg("[SURV] riser behind e %08X t %u distance %.1f minimum %.1f dot %.3f hidden %d\n", e, now, sv_distance25(p), sv_mod == SVM_AMBUSH ? 18.0f : 22.0f, dot, hidden);
            }
            if (sv_f[i].elite && sv_mod != SVM_CAPTAINS && now - sv_elite_said > 6000u) { sv_elite_said = now; sv_msg(tt_mode_text("AN ELITE ORC!", "UN ORCO DE ELITE!"), 1500u); }
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X up again at %.1f %.1f %.1f, health %d%s\n", e, p[0], p[1], p[2], (int32_t)MEM32(e + 0x2FC), sv_f[i].elite ? " (elite)" : "");
            break; }
    }
    if (!sv_old25() && !getenv("TT_VS_SVNOFETCH")) sv_fetch25(now);
    if (!sv_old25() && !getenv("TT_VS_SVNOPULL")) sv_pull25(now);
    sv_u203w(now);
    if (!sv_old25()) sv_walktrace25(now);
    if (sv_old25()) {   /* (B20) how many stand near the heroes: a far-off one fetched only below the cap, one each 1.5 s (alone, all eight fetched at once threw him down over and over) */
        int nn = 0; for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float d = 1e9f;
            if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u) || SV_GONE(e)) continue;
            for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx = MEMF(e + 0xF0) - MEMF(h + 0xF0), dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (!coop_down[w] && dx * dx + dy * dy < d) d = dx * dx + dy * dy; }
            if (d < sv_far_d() * sv_far_d()) nn++; }
        sv_far_ok = sv_old20() || (nn < sv_cap() && now - sv_far_t >= (sv_old23() ? 1500u : 900u)); }
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; float d = 1e9f, p[3];   /* one standing far off (45+) for 12 s: nearer */
        if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u) || SV_GONE(e)) { sv_f[i].far_t = 0; continue; }
        if (now < sv_wrath_until && (int32_t)MEM32(e + 0x2FC) > 1) MEM32(e + 0x2FC) = 1u;   /* (WRATH) */
        if (!sv_old25()) { sv_f[i].far_t = 0; continue; }   /* B25 fetched above; keep WRATH in this shared loop */
        for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx = MEMF(e + 0xF0) - MEMF(h + 0xF0), dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (!coop_down[w] && dx * dx + dy * dy < d) d = dx * dx + dy * dy; }
        if (d < sv_far_d() * sv_far_d()) { sv_f[i].far_t = 0; continue; }
        if (!sv_f[i].far_t) sv_f[i].far_t = now | 1u;
        else if (now - sv_f[i].far_t > (sv_patrol() ? 1500u : sv_old23() ? 8000u : 3000u) && sv_far_ok && sv_spot(p, 16.0f, 28.0f)) { sv_put(e, p); sv_f[i].far_t = 0; if (!sv_old20()) { sv_far_ok = 0; sv_far_t = now; } if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] enemy %08X far off: brought to %.1f %.1f\n", e, p[0], p[1]); }
    }
    if (!sv_old24()) { sv_boss_frame(now); sv_mech3_announcements(now); }
    if (sv_wrath_until && now >= sv_wrath_until) { sv_wrath_until = 0; for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e; if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)) MEM32(e + 0x2FC) = (uint32_t)sv_hp_for(i); } }
sv26_heroes26:
    for (w = 0; w < 2; w++) {   /* the other one standing by a fallen hero: 3 s (QUICK HANDS: 1 s), he is up */
        uint32_t a = w ? coop_p2 : coop_first_char, o = w ? coop_first_char : coop_p2; float dx, dy; uint32_t need = sv_boon == SVB_SWIFT ? 1000u : 3000u;
        if (!sv_old24() && !sv_noup()) { uint32_t cut = 500u * (uint32_t)sv_up[w ^ 1][SVU_QUICK]; need = need > cut + 500u ? need - cut : 500u; }
        if (!sv_dn(w) || coop_down[w ^ 1] || a < 0x10000u || o < 0x10000u) { sv_rev_t[w] = 0; continue; }
        dx = MEMF(a + 0xF0) - MEMF(o + 0xF0); dy = MEMF(a + 0xF4) - MEMF(o + 0xF4);
        if (dx * dx + dy * dy > 3.0f * 3.0f) { sv_rev_t[w] = 0; continue; }
        if (!sv_rev_t[w]) { sv_rev_t[w] = now | 1u; tt_dbg("[SURV] P%d by the fallen P%d: reviving\n", (w ^ 1) + 1, w + 1); }
        if (now - sv_rev_t[w] >= need) { sv_rev_t[w] = 0; sv_revive(w, w ^ 1); }
        else if (now >= sv_msg_until) { char t[40]; snprintf(t, sizeof t, sv10p("REVIVING P%d  %d%%", "REANIMANDO A P%d  %d%%"), w + 1, (int)((now - sv_rev_t[w]) * 100u / need)); vs_say(t, 400u); sv_hud_t = now + 300u; }
    }
    if (!vs_notice_live && now >= sv_msg_until && now >= sv_hud_t && now - vs_round_t0 >= 1200u) {
        char t[96]; uint32_t in = now - vs_round_t0; sv_hud_t = now + 250u;
        if (sv26_on()) sv26_hud(t, sizeof t);
        else if (sv_hold_active25()) snprintf(t, sizeof t, sv10p("HOLD THE GROUND %us  %s  KILLS %d/%d", "RESISTE %us  %s  BAJAS %d/%d"), (30000u - sv_hold_ms25 + 999u) / 1000u, sv_hold_in25 ? sv10p("INSIDE", "DENTRO") : sv10p("RETURN TO CIRCLE", "VUELVE AL CIRCULO"), sv_kills, sv_need);   /* (F10P) */
        else if (!sv_old24() && sv_boss_required && sv_boss_e && sv_find(sv_boss_e) >= 0 && sv_standing(sv_boss_e)) {
            int pct = sv_boss_hp > 0 ? (int)(100.0 * (double)(int32_t)MEM32(sv_boss_e + 0x2FC) / (double)sv_boss_hp) : 0;
            if (pct > 100) pct = 100; if (pct < 0) pct = 0;
            snprintf(t, sizeof t, sv10p("WAVE %d  BOSS %d%%  KILLS %d/%d", "OLEADA %d  JEFE %d%%  BAJAS %d/%d"), sv_wave, pct, sv_kills, sv_need);
        }
        else if (sv_wrath_until) snprintf(t, sizeof t, sv10p("WAVE %d  KILLS %d/%d  WRATH %u", "OLEADA %d  BAJAS %d/%d  IRA %u"), sv_wave, sv_kills, sv_need, (sv_wrath_until - now) / 1000u + 1u);
        else if (!sv_old24() && !sv_noloot() && sv_fury_until) snprintf(t, sizeof t, sv10p("WAVE %d  KILLS %d/%d  FURY %u", "OLEADA %d  BAJAS %d/%d  FURIA %u"), sv_wave, sv_kills, sv_need, (sv_fury_until - now) / 1000u + 1u);
        else if (!sv_old24() && !sv_noloot() && sv_double_until) snprintf(t, sizeof t, sv10p("WAVE %d  KILLS %d/%d  DOUBLE %u", "OLEADA %d  BAJAS %d/%d  DOBLE %u"), sv_wave, sv_kills, sv_need, (sv_double_until - now) / 1000u + 1u);
        else if (sv_evil() && sv_wave == sv_base + 1 && in < 4600u) snprintf(t, sizeof t, "%s", sv_side == 1 ? sv10p("MORDOR'S ORCS HAVE TURNED ON THE WHITE HAND", "LOS ORCOS DE MORDOR SE ALZAN CONTRA SARUMAN")
            : sv10p("ISENGARD'S ORCS HAVE TURNED ON THE EYE", "LOS ORCOS DE ISENGARD SE ALZAN CONTRA EL OJO"));   /* (F10P) */   /* (B21) */
        else if (sv_ev_line(now, t, sizeof t)) { }   /* (B21: an event under way) */
        else if (!sv_old23() && sv_mod && in < 7000u) snprintf(t, sizeof t, "%s", sv10p(sv_mod_says[sv_mod], sv_mod_says_es[sv_mod]));   /* (B23: one thing, plainly, 7 s) */
        else if (!sv_old23() && sv_boon && in < 7000u) snprintf(t, sizeof t, "%s", sv10p(sv_boon_says[sv_boon], sv_boon_says_es[sv_boon]));
        else if (sv_old23() && sv_mod && in < 3400u) snprintf(t, sizeof t, "%s: %s", sv_mod_name[sv_mod], sv_mod_desc[sv_mod]);
        else if (sv_old23() && sv_boon && in < (sv_mod ? 5600u : 3400u)) snprintf(t, sizeof t, "BOON: %s", sv_boon_name[sv_boon]);
        else if (sv_dn(0) || sv_dn(1)) snprintf(t, sizeof t, sv10p("KILLS %d/%d  P%d DOWN: STAND BY HIM", "BAJAS %d/%d  P%d CAIDO: VE A SU LADO"), sv_kills, sv_need, sv_dn(0) ? 1 : 2);
        else if (sv_rise_t) snprintf(t, sizeof t, "%s", sv10p("FALLEN... BACK ELSEWHERE IN A MOMENT", "CAISTE... VUELVES EN OTRO SITIO ENSEGUIDA"));   /* (B22) */
        else if (!sv_old23() && (sv_mod || sv_boon)) snprintf(t, sizeof t, sv10p("WAVE %d  KILLS %d/%d  LIVES %d  %s", "OLEADA %d  BAJAS %d/%d  VIDAS %d  %s"), sv_wave, sv_kills, sv_need, sv_lives,
            sv_mod ? sv10p(sv_mod_short[sv_mod], sv_mod_short_es[sv_mod]) : sv10p(sv_boon_short[sv_boon], sv_boon_short_es[sv_boon]));   /* (B23) */
        else if (!sv_old22()) snprintf(t, sizeof t, sv10p("WAVE %d   KILLS %d / %d   LIVES %d", "OLEADA %d   BAJAS %d / %d   VIDAS %d"), sv_wave, sv_kills, sv_need, sv_lives);
        else snprintf(t, sizeof t, "WAVE %d   KILLS %d / %d", sv_wave, sv_kills, sv_need);
        snprintf(vs_text, sizeof vs_text, "%s", t); vs_banner_until = now + 600u; vs_text_big = 0;
    }
}
static int sv9k_end(uint32_t now, char *t, size_t n)   /* (F9K) the eagles took them: the end, won */
{
    int win = sv_pk[1] > sv_pk[0] ? 1 : 0, k;
    if (!sv9k_done || sv_over || getenv("TT_VS_OLDF9K")) return 0;
    sv_loot_clear();
    sv41_award(1000u + 100u * (unsigned)(sv_wave > 0 ? sv_wave : 0), "exfil");
    sv_over = 1; sv_best = sv_cleared();
    if (!sv10y_end) sv10y_end = coop_now();   /* (F10Y) the clock stops */
    sv41_health(); sv41_records(1);
    for (k = 0; k < 2; k++) vs_score[k] = sv_pk[k];
    vs_last_win = win; vs_state = 2; vs_t = now;
    snprintf(t, n, sv8i("EXFIL! SURVIVED %d WAVES", "EXTRACCION! AGUANTASTE %d OLEADAS"), sv_wave - 1 - sv_base);
    vs_say_big(t, getenv("TT_VS_NORESULTS") ? 6000u : 1u); vs_pick_awards(win);
    { extern void tt_vs_play_mode_wav(const char *name, float vol); tt_vs_play_mode_wav("match_win.wav", 1.0f); }
    tt_dbg("[SURV] the end (exfil): wave %d, %d kills of %d; kills P1 %d P2 %d\n", sv_wave, sv_kills, sv_need, sv_pk[0], sv_pk[1]);
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV46] wave %d need %d duration_ms %u kills %d kpm %.2f complete 2\n",
        sv_wave, sv_need, now - vs_round_t0, sv_kills, now != vs_round_t0 ? (float)sv_kills * 60000.0f / (float)(now - vs_round_t0) : 0.0f);
    return 1;
}
static void sv_round_end(uint32_t now, char *t, size_t n)   /* (vs_frame, state 0) both down: the end; the kills made: the wave cleared */
{
    int d0 = coop_down[0] || vs_fell[0], d1 = sv_solo() || coop_down[1] || vs_fell[1];
    if (!(d0 && d1) && sv26_on() && sv26_pending26) return;
    if (sv9k_end(now, t, n)) return;   /* (F9K) */
    if (d0 && d1 && (sv_rise_t || sv_lives > 0)) {   /* (B22) a life: up again elsewhere in 2.5 s */
        if (!sv_rise_t) { char fb[48]; sv_lives--; sv_rise_t = now | 1u; sv_rise_buttons = ~0u; sv_rise_row = 0; sv_rise_line[0] = 0; vs_big_next = 0xFF4040FFu;
            snprintf(fb, sizeof fb, "%s", sv_solo() ? tt_mode_text("YOU HAVE FALLEN", "HAS CAIDO") : tt_mode_text("BOTH HAVE FALLEN", "HABEIS CAIDO"));
            if (!getenv("TT_VS_OLDF8B")) {   /* (F8B) the lives left, said */
                if (sv_lives == 0) snprintf(fb + strlen(fb), sizeof fb - strlen(fb), "%s", tt_mode_text(" - LAST LIFE", " - ULTIMA VIDA"));
                else if (sv_lives == 1) snprintf(fb + strlen(fb), sizeof fb - strlen(fb), "%s", tt_mode_text(" - 1 LIFE LEFT", " - QUEDA 1 VIDA"));
                else snprintf(fb + strlen(fb), sizeof fb - strlen(fb), tt_mode_text(" - %d LIVES LEFT", " - QUEDAN %d VIDAS"), sv_lives);
            }
            vs_say_big(fb, 2400u); sv_msg_until = now + 2400u;
            tt_dbg("[SURV] wave %d: all down, a life spent (%d left)\n", sv_wave, sv_lives); }
        return; }
    if (d0 && d1) {
        int win = sv_pk[1] > sv_pk[0] ? 1 : 0, k;
        if (!sv_old24()) sv_loot_clear();
        sv_over = 1; sv_best = sv_cleared(); /* B41: no legacy INI record write. */
        if (!sv10y_end) sv10y_end = coop_now();   /* (F10Y) the clock stops */
        sv41_health(); sv41_records(1);
        if (sv41_on(NULL) && getenv("TT_VS_SVLOG")) tt_dbg("[SV41] end arena %u wave %d score %u best %u new_record %d\n",
            MEM32(0x1BB2A4u), sv_wave, sv41_score, sv41_record, sv41_newrecord);
        for (k = 0; k < 2; k++) { vs_score[k] = sv_pk[k]; tt_vs_st[k].downs++; }
        vs_last_win = win; vs_state = 2; vs_t = now;
        if (sv_cleared() > sv_best) snprintf(t, n, sv8i("SURVIVED %d WAVES - NEW RECORD!", "AGUANTASTE %d OLEADAS - NUEVO RECORD!"), sv_wave - 1 - sv_base); else snprintf(t, n, sv8i("SURVIVED %d WAVES", "AGUANTASTE %d OLEADAS"), sv_wave - 1 - sv_base);   /* (B20: from the first played; the record: the last wave cleared) */
        if (sv41_on("TT_VS_SVNOSCORE")) snprintf(t, n, tt_mode_text("SCORE %u%s", "PUNTUACION %u%s"), sv41_score, sv41_newrecord ? tt_mode_text(" NEW RECORD", " NUEVO RECORD") : "");   /* (F10P) */
        vs_say_big(t, getenv("TT_VS_NORESULTS") ? 6000u : 1u); vs_pick_awards(win);
        { extern void tt_vs_play_mode_wav(const char *name, float vol); tt_vs_play_mode_wav("match_win.wav", 1.0f); }
        tt_dbg("[SURV] the end: wave %d, %d kills of %d; kills P1 %d P2 %d, elites %d %d, revives %d %d (best before: %d)\n", sv_wave, sv_kills, sv_need, sv_pk[0], sv_pk[1], sv_elk[0], sv_elk[1], sv_revs[0], sv_revs[1], sv_best);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV46] wave %d need %d duration_ms %u kills %d kpm %.2f complete 0\n",
            sv_wave, sv_need, now - vs_round_t0, sv_kills,
            now != vs_round_t0 ? (float)sv_kills * 60000.0f / (float)(now - vs_round_t0) : 0.0f);
        return;
    }
    if (!getenv("TT_VS_OLDF4K") && !sv44_play() && !sv_boss_required && sv_kills < sv_need - 3) {   /* (F4K) the round's slow tail */
        uint32_t cap = getenv("TT_VS_F4KCAP") ? (uint32_t)atoi(getenv("TT_VS_F4KCAP")) * 1000u : 80000u;
        if (sv_wave > 5) cap *= 2u;
        if (now - vs_round_t0 >= cap) {
            tt_dbg("[F4K] wave %d at %u s: need %d -> %d (kills %d)\n", sv_wave, (now - vs_round_t0) / 1000u, sv_need, sv_kills + 3, sv_kills);
            sv_need = sv_kills + 3;
        }
    }
    if (sv_kills >= sv_need && (sv_old24() || !sv_boss_required) && !sv_hold_active25()
        && !(sv_batches25 > 0 && sv_event_enabled25(sv_event25))) {
        if (!sv_old24()) sv_loot_clear();
        int previous_zone = sv26_open26;
        if (sv26_on()) sv26_complete();
        vs_state = 1; vs_t = now; tt_vs_st[0].rounds++; tt_vs_st[1].rounds++;
        sv_sfx25(2);
        snprintf(t, n, "WAVE %d CLEARED", sv_wave);
        if (!sv41_on("TT_VS_SVNOWARN")) { vs_say_big(t, 4000u); sv_msg_until = now + 4000u; }
        if (!sv_old24()) sv_upgrade();
        sv41_clear(t, n);
        if (sv26_on() && sv26_open26 > previous_zone)
            snprintf(t, n, tt_mode_text("WAVE CLEARED | ZONE %d OPEN", "OLEADA SUPERADA | ZONA %d ABIERTA"), sv26_open26);   /* (F10P) */
        if (sv41_on("TT_VS_SVNOWARN")) { vs_say_big(t, 4000u); sv_msg_until = now + 4000u; }
        { extern void tt_vs_play_mode_wav(const char *name, float vol); tt_vs_play_mode_wav("round_win.wav", 1.0f); }
        tt_dbg("[SURV] wave %d cleared in %u s (kills P1 %d P2 %d)\n", sv_wave, (now - vs_round_t0) / 1000u, sv_pk[0], sv_pk[1]);
        sv9b_wave_done(now);   /* (F9B) */
        sv9n_wave_done();   /* (F9N) the pact kept */
        sv10t_wave_done(now);   /* (F10T) the swift wave */
        sv10w_wave_done();   /* (F10W) the co-op rivalry */
        sv11a_wave_done();   /* (F11A) waves without falling */
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV46] wave %d need %d duration_ms %u kills %d kpm %.2f complete 1\n",
            sv_wave, sv_need, now - vs_round_t0, sv_kills,
            now != vs_round_t0 ? (float)sv_kills * 60000.0f / (float)(now - vs_round_t0) : 0.0f);
    }
}
static uint32_t sv_f4i_gap(void)   /* (F4I) the pause between rounds; 0: the old one */
{
    if (!sv_on() || getenv("TT_VS_OLDF4I") || sv44_play()) return 0u;
    return getenv("TT_VS_F4IGAP") ? (uint32_t)atoi(getenv("TT_VS_F4IGAP")) : 8000u;
}
static const char *sv8i(const char *en, const char *es)   /* (F8I) the panel in the game's language */
{
    return getenv("TT_VS_OLDF8I") ? en : tt_mode_text(en, es);
}
static int sv9p_medals(char *t, size_t sz)   /* (F9P) the medals; how many */
{
    const char *m[3]; int k = 0, i, el = 0, st = 0, rv = 0, sh = 0, hit = 0;
    if (getenv("TT_VS_OLDF9P")) return 0;
    for (i = 0; i < (sv_solo() ? 1 : 2); i++) {
        el += sv_elk[i]; rv += sv_revs[i]; sh += tt_vs_st[i].shots; hit += tt_vs_st[i].shots_hit;
        if (sv_bstreak[i] > st) st = sv_bstreak[i];
    }
    if (el >= 5) m[k++] = sv8i("ELITE HUNTER", "CAZAELITES");
    if (sh >= 20 && hit * 10 >= sh * 6) m[k++] = sv8i("ELF EYE", "OJO DE ELFO");
    if (st >= 25 && k < 3) m[k++] = sv8i("UNSTOPPABLE", "IMPARABLE");
    if (!sv_solo() && rv >= 3 && k < 3) m[k++] = sv8i("FELLOWSHIP", "COMUNIDAD");
    if (sv9n_kept >= 3 && !sv9n_broken && k < 3) m[k++] = sv8i("OATHKEEPER", "JURAMENTO");
    if (!getenv("TT_VS_OLDF10H")) {   /* (F10H) the F10 feats */
        if (sv10d_slain >= 1 && k < 3) m[k++] = sv8i("NEMESIS SLAYER", "MATANEMESIS");
        if (sv10e_won >= 3 && k < 3) m[k++] = sv8i("CHALLENGER", "RETADOR");
        if (sv10a_lit >= 4 && k < 3) m[k++] = sv_evil() ? sv8i("WARMONGER", "INCENDIARIO") : sv8i("FLAME OF GONDOR", "LLAMA DE GONDOR");
        if (!getenv("TT_VS_OLDF10J") && sv10j_tot >= 10 && k < 3) m[k++] = sv8i("GUNNER", "ARTILLERO");   /* (F10J) */
        if (!getenv("TT_VS_OLDF10M") && sv10l_slain >= 3 && k < 3) m[k++] = sv8i("HORN SILENCER", "ACALLACUERNOS");   /* (F10M) F10L */
        if (!getenv("TT_VS_OLDF10M") && sv10k_slain >= 15 && k < 3) m[k++] = sv_evil() ? sv8i("NAZGUL'S VOICE", "VOZ DEL NAZGUL") : sv8i("SHEPHERD OF TREES", "PASTOR DE ARBOLES");   /* (F10M) F10K */
        if (!getenv("TT_VS_OLDF10O") && sv10o_slain >= 2 && k < 3) m[k++] = sv8i("SHAMAN HUNTER", "CAZACHAMANES");   /* (F10O) */
        if (!getenv("TT_VS_OLDF10S") && sv10s_n >= 2 && k < 3) m[k++] = sv8i("ON THE EDGE", "AL FILO");   /* (F10S) */
        if (!getenv("TT_VS_OLDF10T") && sv10t_n >= 3 && k < 3) m[k++] = sv8i("LIGHTNING", "RELAMPAGO");   /* (F10T) */
        if (!getenv("TT_VS_OLDF10V") && sv_pk[0] + (sv_solo() ? 0 : sv_pk[1]) >= 500 && k < 3) m[k++] = sv8i("LEGION SLAYER", "MATALEGIONES");   /* (F10V) */
    }
    if (!k) return 0;
    snprintf(t, sz, "%s  %s%s%s%s%s", sv8i("MEDALS", "MEDALLAS"), m[0], k > 1 ? "  " : "", k > 1 ? m[1] : "", k > 2 ? "  " : "", k > 2 ? m[2] : "");
    return k;
}
/* (F10X) the run's rating: a grade from the waves and the feats */
static char sv10x_grade(void)
{
    int w = sv_wave - 1 - sv_base, el = sv_elk[0] + (sv_solo() ? 0 : sv_elk[1]), v;
    if (w < 0) w = 0;
    v = 5 * w + 2 * el + 3 * sv10e_won + 5 * sv10d_slain + 2 * sv10a_lit + (sv9k_done ? 15 : 0);
    return v >= 100 ? 'S' : v >= 60 ? 'A' : v >= 35 ? 'B' : v >= 15 ? 'C' : 'D';
}
/* (F10Y) the run's clock: seconds from the new game to the end (0 if unknown) */
static unsigned sv10y_secs(void)
{
    uint32_t e;
    if (getenv("TT_VS_OLDF10Y") || !sv10y_t0) return 0u;
    e = sv10y_end ? sv10y_end : coop_now();
    return e > sv10y_t0 ? (unsigned)((e - sv10y_t0) / 1000u) : 0u;
}
static int sv_results(int *n, uint32_t tmpl)   /* (vs_results_hud) Survival's own panel */
{
    char t[64]; int i, k;
    static const char *lab[6] = { "KILLS", "ELITES SLAIN", "PARTNER REVIVES", "BEST KILL STREAK", "DAMAGE TAKEN", "ARROWS ON TARGET" };
    static const char *lab_es[6] = { "BAJAS", "ELITES ABATIDOS", "REANIMACIONES", "MEJOR RACHA", "DANO RECIBIDO", "TIROS ACERTADOS" };
    if (!sv_on()) return 0;
    if (sv9k_done && !getenv("TT_VS_OLDF9K")) vs_res_line(n, tmpl, 120, 104, 400, sv8i("EXFIL COMPLETE - SURVIVAL", "EXTRACCION LOGRADA - SUPERVIVENCIA"), 0xFF40FF80u);   /* (F9K) */
    else vs_res_line(n, tmpl, 120, 104, 400, sv8i("SURVIVAL RESULTS", "RESULTADOS SUPERVIVENCIA"), 0xFF60D8FFu);
    { int s = sv_wave - 1 - sv_base; const char *nr8 = sv_cleared() > sv_best ? sv8i("NEW RECORD!", "NUEVO RECORD!") : ""; if (s < 0) s = 0;
        if (sv_base > 0) snprintf(t, sizeof t, sv8i("SURVIVED %d WAVES FROM WAVE %d   %s", "AGUANTASTE %d OLEADAS DESDE LA %d   %s"), s, sv_base + 1, nr8);
        else if (sv10y_secs() >= 10u) snprintf(t, sizeof t, sv8i("SURVIVED %d WAVES IN %u:%02u   %s", "AGUANTASTE %d OLEADAS EN %u:%02u   %s"), s, sv10y_secs() / 60u, sv10y_secs() % 60u, nr8);   /* (F10Y) */
        else snprintf(t, sizeof t, sv8i("SURVIVED %d WAVES   %s", "AGUANTASTE %d OLEADAS   %s"), s, nr8); }
    vs_res_line(n, tmpl, 120, 128, 400, t, sv_cleared() > sv_best ? 0xFF40FF80u : 0xFFFFFFFFu);
    vs_res_line(n, tmpl, 360, 160, 80, "P1", 0xFFFFC060u); if (!sv_solo()) vs_res_line(n, tmpl, 450, 160, 80, "P2", 0xFF60C0FFu);
    for (i = 0; i < 6; i++) { int y = 186 + i * 22; vs_res_line(n, tmpl, 110, y, 240, sv8i(lab[i], lab_es[i]), 0xFFC8E0E8u);
        for (k = 0; k < (sv_solo() ? 1 : 2); k++) { const VsStats *q = &tt_vs_st[k];
            switch (i) { case 0: snprintf(t, sizeof t, "%d", sv_pk[k]); break; case 1: snprintf(t, sizeof t, "%d", sv_elk[k]); break;
            case 2: snprintf(t, sizeof t, "%d", sv_revs[k]); break; case 3: snprintf(t, sizeof t, "%d", sv_bstreak[k]); break;
            case 4: snprintf(t, sizeof t, "%d", q->taken); break; default: snprintf(t, sizeof t, "%d/%d", q->shots_hit, q->shots); break; }
            vs_res_line(n, tmpl, k ? 450 : 360, y, 80, t, 0xFFFFFFFFu); } }
    snprintf(t, sizeof t, sv8i("BEST ON RECORD: WAVE %d CLEARED", "MEJOR MARCA: OLEADA %d SUPERADA"), sv_cleared() > sv_best ? sv_wave - 1 : sv_best);
    if (sv41_on("TT_VS_SVNOSCORE")) {
        if (sv41_on("TT_VS_SVNOREC")) snprintf(t, sizeof t, tt_mode_text("SCORE %u  RECORD %u%s", "PUNTUACION %u  RECORD %u%s"),
            sv41_score, sv41_record, sv41_newrecord ? tt_mode_text(" NEW RECORD", " NUEVO RECORD") : "");   /* (F10P) */
        else snprintf(t, sizeof t, tt_mode_text("SCORE %u", "PUNTUACION %u"), sv41_score);
    }
    vs_res_line(n, tmpl, 110, 330, 420, t, 0xFF40E0FFu);
    if (!getenv("TT_VS_OLDF10X")) {   /* (F10X) the grade */
        char g = sv10x_grade();
        snprintf(t, sizeof t, sv8i("REACHED WAVE %d (%d/%d)   RATING %c", "OLEADA %d ALCANZADA (%d/%d)  VALORACION %c"), sv_wave, sv_kills, sv_need, g);
        vs_res_line(n, tmpl, 110, 352, 420, t, g == 'S' ? 0xFF40C0FFu : g == 'A' ? 0xFF40FF80u : g == 'B' ? 0xFFFFFFFFu : g == 'C' ? 0xFFC8E0E8u : 0xFF909090u);
    } else {
    snprintf(t, sizeof t, sv8i("REACHED WAVE %d (%d OF %d KILLS)", "OLEADA %d ALCANZADA (%d DE %d BAJAS)"), sv_wave, sv_kills, sv_need);
    vs_res_line(n, tmpl, 110, 352, 420, t, 0xFFC8E0E8u);
    }
    if (sv9c_on()) {   /* (F9C) */
        int bc = sv9c_bcombo[0] > sv9c_bcombo[1] || sv_solo() ? sv9c_bcombo[0] : sv9c_bcombo[1];
        snprintf(t, sizeof t, sv8i("COMBO x%d  TRIALS %d  BOXES %d  CARRIERS %d", getenv("TT_VS_OLDFIN6") ? "COMBO x%d  PRUEBAS %d  COFRES %d  PORTADORES %d" : "COMBO x%d PRUEBAS %d COFRES %d PORTADORES %d"), bc, sv9c_trials, sv9c_boxes, sv9d_carriers);
        vs_res_line(n, tmpl, 110, 380, 420, t, 0xFF40C0FFu);
        int h9 = !getenv("TT_VS_OLDF9H") && (sv9e_done || sv9g_sum || sv9f_slain || sv9i_rev);
        int n9 = !getenv("TT_VS_OLDF9N") && (sv9n_kept || sv9n_broken || sv9m_n);   /* (F9N2) the pacts, the banners */
        char m9t[64]; int m9 = sv9p_medals(m9t, sizeof m9t) > 0;   /* (F9P) the medals */
        int x9 = !getenv("TT_VS_OLDF10H") && (sv10e_won || sv10e_lost || sv10d_born || sv10a_lit);   /* (F10H) the F10 feats */
        int y9 = sv10y_secs() >= 10u;   /* (F10Y) the clock */
        int z9 = !getenv("TT_VS_OLDF11A") && sv11a_best >= 2;   /* (F11A) */
        int q9 = !getenv("TT_VS_OLDF11B") && sv11b_n > 0;   /* (F11B) */
        int a9 = !getenv("TT_VS_OLDF11C") && sv11c_n >= 3;   /* (F11C) */
        int b9 = !getenv("TT_VS_OLDF11D") && sv11d_n >= 3;   /* (F11D) */
        int e9 = !getenv("TT_VS_OLDF11E") && sv11e_n > 0;   /* (F11E) */
        int f9 = !getenv("TT_VS_OLDF11F") && sv11f_n >= 3;   /* (F11F) */
        int g9 = !getenv("TT_VS_OLDF11G") && sv11g_n >= 3;   /* (F11G) */
        int i9 = !getenv("TT_VS_OLDF11H") && sv11h_n >= 5;   /* (F11H) */
        int j9 = !getenv("TT_VS_OLDF11I") && sv11i_n >= 3;   /* (F11I) */
        int k9 = !getenv("TT_VS_OLDF11J") && sv11j_n >= 10;   /* (F11J) */
        int l9 = !getenv("TT_VS_OLDF11K") && sv11k_n >= 10;   /* (F11K) */
        int m10 = !getenv("TT_VS_OLDF11L") && sv11l_n >= 10;   /* (F11L) */
        int o10 = !getenv("TT_VS_OLDF11N") && sv11n_n >= 10;   /* (F11N) */
        int p10 = !getenv("TT_VS_OLDF11S") && !getenv("TT_VS_OLDF11Q") && sv11q_n >= 3;   /* (F11S) grit */
        int q10 = !getenv("TT_VS_OLDF11S") && !getenv("TT_VS_OLDF11R") && sv11r_n >= 10;   /* (F11S) covering fire */
        int c9 = n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9 + l9 + m10 + o10 + p10 + q10, w9 = c9 ? (int)((coop_now() / 3000u) % (uint32_t)c9) : 0;
        if (n9 && w9 == 0) {
            snprintf(t, sizeof t, sv8i("PACTS KEPT %d OF %d  BANNERS %d", "PACTOS CUMPLIDOS %d DE %d  ESTANDARTES %d"), sv9n_kept, sv9n_kept + sv9n_broken, sv9m_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFFFF60C0u);
        } else if (m9 && w9 == n9 + h9) {
            vs_res_line(n, tmpl, 110, 404, 420, m9t, 0xFF40FF80u);
        } else if (x9 && w9 == n9 + h9 + m9) {   /* (F10H) */
            snprintf(t, sizeof t, sv_evil() ? sv8i("CHALLENGES %d/%d  NEMESES SLAIN %d/%d  FIRES %d/7", getenv("TT_VS_OLDFIN6") ? "RETOS %d/%d  NEMESIS ABATIDOS %d/%d  HOGUERAS %d/7" : "RETOS %d/%d  NEMESIS %d/%d  HOGUERAS %d/7")
                : sv8i("CHALLENGES %d/%d  NEMESES SLAIN %d/%d  BEACONS %d/7", getenv("TT_VS_OLDFIN6") ? "RETOS %d/%d  NEMESIS ABATIDOS %d/%d  ALMENARAS %d/7" : "RETOS %d/%d  NEMESIS %d/%d  ALMENARAS %d/7"),
                sv10e_won, sv10e_won + sv10e_lost, sv10d_slain, sv10d_born, sv10a_lit);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40A0FFu);
        } else if (y9 && w9 == n9 + h9 + m9 + x9) {   /* (F10Y) */
            unsigned sec = sv10y_secs(), wv = (unsigned)(sv_wave - 1 - sv_base > 0 ? sv_wave - 1 - sv_base : 1), pw = sec / wv;
            int kills = sv_pk[0] + (sv_solo() ? 0 : sv_pk[1]);
            snprintf(t, sizeof t, sv8i("TIME %u:%02u  PER WAVE %u:%02u  KILLS/MIN %d", "TIEMPO %u:%02u  POR OLEADA %u:%02u  BAJAS/MIN %d"),
                sec / 60u, sec % 60u, pw / 60u, pw % 60u, sec >= 60u ? (int)((unsigned)kills * 60u / sec) : kills);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFFFFFFFFu);
        } else if (z9 && w9 == n9 + h9 + m9 + x9 + y9) {   /* (F11A) */
            snprintf(t, sizeof t, sv8i("NO FALLS: BEST RUN %d WAVES  FALLS %d", "SIN CAER: MEJOR SERIE %d OLEADAS  CAIDAS %d"), sv11a_best, sv11a_falls);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40FF80u);
        } else if (q9 && w9 == n9 + h9 + m9 + x9 + y9 + z9) {   /* (F11B) */
            snprintf(t, sizeof t, sv8i("BOSSES %d  FASTEST %u S", "JEFES %d  EL MAS RAPIDO %u S"), sv11b_n, sv11b_best / 1000u);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40C0FFu);
        } else if (a9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9) {   /* (F11C) */
            snprintf(t, sizeof t, sv8i("BOW KILLS %d  BEST RUN %d  LONG SHOTS %d", "CON ARCO %d  MEJOR SERIE %d  TIROS LARGOS %d"), sv11c_n, sv11c_best, sv11c_long);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (b9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9) {   /* (F11D) */
            snprintf(t, sizeof t, sv8i("BLOWS FROM BEHIND %d", "GOLPES POR LA ESPALDA %d"), sv11d_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40A0FFu);
        } else if (e9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9) {   /* (F11E) */
            snprintf(t, sizeof t, sv8i("SWEEPS %d  BEST x%d", "BARRIDOS %d  MEJOR x%d"), sv11e_n, sv11e_best);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40FF80u);
        } else if (f9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9) {   /* (F11F) */
            snprintf(t, sizeof t, sv8i("ADRENALINE BLOWS %d", "GOLPES CON ADRENALINA %d"), sv11f_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF4040FFu);
        } else if (g9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9) {   /* (F11G) */
            snprintf(t, sizeof t, sv8i("COUNTERS %d", "CONTRAATAQUES %d"), sv11g_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (i9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9) {   /* (F11H) */
            snprintf(t, sizeof t, sv8i("FINISHING BLOWS %d", "REMATES %d"), sv11h_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFFFFFFFFu);
        } else if (j9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9) {   /* (F11I) */
            snprintf(t, sizeof t, sv8i("CRITICALS %d", "CRITICOS %d"), sv11i_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40A0FFu);
        } else if (k9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9) {   /* (F11J) */
            snprintf(t, sizeof t, sv8i("LAST-STAND BLOWS %d", "GOLPES EN SOLITARIO %d"), sv11j_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40A0FFu);
        } else if (l9 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9) {   /* (F11K) */
            snprintf(t, sizeof t, sv8i("OPENING BLOWS %d", "GOLPES DE APERTURA %d"), sv11k_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (m10 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9 + l9) {   /* (F11L) */
            snprintf(t, sizeof t, sv8i("PINCER ATTACKS %d", "ATAQUES EN PINZA %d"), sv11l_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (o10 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9 + l9 + m10) {   /* (F11N) */
            snprintf(t, sizeof t, sv8i("FOLLOW-UP BLOWS %d", "GOLPES SEGUIDOS %d"), sv11n_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (p10 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9 + l9 + m10 + o10) {   /* (F11S) grit */
            snprintf(t, sizeof t, sv8i("GRIT %d", "AGUANTES %d"), sv11q_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40FF80u);
        } else if (q10 && w9 == n9 + h9 + m9 + x9 + y9 + z9 + q9 + a9 + b9 + e9 + f9 + g9 + i9 + j9 + k9 + l9 + m10 + o10 + p10) {   /* (F11S) covering fire */
            snprintf(t, sizeof t, sv8i("COVERING BLOWS %d", "GOLPES DE CUBRIR %d"), sv11r_n);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFF40E0FFu);
        } else if (h9) {   /* (F9H) */
            snprintf(t, sizeof t, sv8i("RELICS %d POWER +%d TRAITS %d REVENGES %d", "RELIQUIAS %d PODER +%d RASGOS %d VENGANZAS %d"), sv9e_done, sv9g_sum, sv9f_slain, sv9i_rev);
            vs_res_line(n, tmpl, 110, 404, 420, t, 0xFFFFD060u);
        }
    }
    return 1;
}
int tt_vs_surv_kills(int w) { return sv_pk[w & 1]; }

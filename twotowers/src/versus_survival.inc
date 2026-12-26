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
static void svss_death(uint32_t e);
static int svpmx_hold(uint32_t e);   /* (SVPMX) walking to a pathmap seam: chases leave him be */
static int svrk_spot(float *p, int w), svrk_spot_any(float *p), svrk_active(void), svrk_hold(uint32_t e);   /* (SVROCK) the ground field from the hero */
static int sv26_ground26(float *p, float above, float below);   /* (SVBOPM) */
static int sv_settle_on(void); static void sv_settle_at(uint32_t e, float x, float y, float z);   /* (SVSETTLE) */
static uint32_t vs_put_watch; static int vs_put_hit;   /* (SVBOSSWARP; tentative, twotowers_manual.c) */
#include "versus_zona.inc"   /* (ZONA, 2026-12-21) where a hero can be, from the Blender collision export */
#include "versus_respawn.inc"   /* (RESPAWNOK, 2026-12-22) the last question to every site */
#include "versus_aim.inc"   /* (AIM, 2026-12-21) fighters face their foe */
static int sv26_sound(uint32_t e, const float *p);
static float sv26_distance(const float *p, int w);
/* (SVVAR) independent opt-in module (defined at the end of this include). */
static int svvar_on(void), svvar_native_approved(uint32_t e), svvar_class(uint32_t e);
static void svvar_wave_start(void), svvar_frame(uint32_t now), svvar_life(uint32_t e, int new_life);
static void svvar_admitted(uint32_t e);
static int svvar_refill(uint32_t now);

enum { SVM_PLAIN, SVM_HORDE, SVM_BRUTES, SVM_FURY, SVM_AMBUSH, SVM_HUNT, SVM_CAPTAINS, SVM_HOLD };
enum { SVB_NONE, SVB_QUIVER, SVB_IRON, SVB_LEECH, SVB_SWIFT, SVB_WEAK };
static const char *const sv_mod_name[8] = { "", "THE HORDE", "BRUTES", "BERSERKERS", "AMBUSH", "THE HUNT", "CAPTAINS", "HOLD THE GROUND" };
static const char *const sv_mod_desc[8] = { "", "more of them, weaker", "fewer, much tougher", "they hit harder", "they get up close by", "elite orcs among them", "every orc a captain", "stay within 6 units for 30 seconds" };
/* (B23) each said plainly (a playtest: "I don't know what the boons and the drawbacks do"); the short names stay on the wave's line */
static const char *const sv_mod_says[8] = { "", "THE HORDE: MORE ORCS, BUT WEAKER", "BRUTES: FEWER ORCS, BUT TOUGHER", "BERSERKERS: ORCS HIT 1.5X HARDER",
    "AMBUSH: ORCS RISE CLOSE BY", "THE HUNT: MORE ELITE ORCS", "CAPTAINS: EVERY ORC IS AN ELITE", "HOLD THE GROUND: 30 S INSIDE THE CIRCLE" };
static const char *const sv_boon_says[6] = { "", "BOON - FULL QUIVER: 40 ARROWS", "BOON - IRON SKIN: 30% LESS DAMAGE", "BOON - BLOODLUST: KILLS HEAL YOU",
    "BOON - QUICK HANDS: REVIVE IN 1 S", "BOON - BROKEN SPEARS: WEAKER ORCS" };
static const char *const sv_boon_short[6] = { "", "FULL QUIVER", "IRON SKIN", "BLOODLUST", "QUICK HANDS", "BROKEN SPEARS" };
static const char *const sv_mod_short[8] = { "", "HORDE", "BRUTES", "BERSERK", "AMBUSH", "HUNT", "CAPTAINS", "HOLD" };   /* (B23) the HUD line's end */
static const char *const sv_boon_name[6] = { "", "FULL QUIVER: 40 ARROWS", "IRON SKIN: 30% LESS DAMAGE", "BLOODLUST: KILLS HEAL", "QUICK HANDS: FAST REVIVE", "BROKEN SPEARS: WEAKER ORCS" };
/* (F10P) the same in Spanish, and the pick between the two */
static const char *const sv_mod_says_es[8] = { "", "LA HORDA: MAS ORCOS, PERO MAS DEBILES", "BRUTOS: MENOS ORCOS, PERO MAS DUROS", "BERSERKERS: LOS ORCOS PEGAN 1,5X MAS",
    "EMBOSCADA: LOS ORCOS SURGEN CERCA", "LA CACERIA: MAS ORCOS DE ELITE", "CAPITANES: TODOS LOS ORCOS SON ELITE", "RESISTE: 30 S DENTRO DEL CIRCULO" };
static const char *const sv_boon_says_es[6] = { "", "DON - CARCAJ LLENO: 40 FLECHAS", "DON - PIEL DE HIERRO: 30% MENOS DANO", "DON - SED DE SANGRE: MATAR TE CURA",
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
static int sv50r_boss(int w), sv50r_lurtz(void), sv50r_own_boss(uint32_t e), sv50r_allow(uint32_t e), sv50r_boss_ok(uint32_t e, uint32_t now), sv50r_on(void);   /* (SV50R) versus_sv50r.inc */
static const char *sv50r_boss_name(void), *sv50r_title(void); static int32_t sv50r_boss_hp(uint32_t e); static float sv50r_late(int blows);
static void sv50r_pick_wave(void), sv50r_killed(uint32_t e), sv50r_admitted(uint32_t e), sv50r_begin(void); static int sv50r_zone(int w), sv50r_past(void);
static int32_t sv50r_eye(uint32_t e, int32_t last, int32_t h); static uint32_t sv50r_gap(void); static float sv50r_shield(void);
static int sv50b_hold(uint32_t e, uint32_t now), sv50b_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now); static float sv50b_cap(uint32_t be, int victim, float d), sv50b_mult(uint32_t be);   /* (SV50BOSS) versus_sv50b.inc */
static int svrole_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now), svrole_low(uint32_t h); static void svrole_frame(uint32_t now);   /* (SVROLE) */
static uint32_t sv50b_gap(uint32_t gap); static void sv50b_blow(uint32_t e, uint32_t now), sv50b_frame(uint32_t now);
static int svh5_on(void), svh5_use(void), svh5_bar_on(void), svh5_fallen(int w), svh5_panel(uint32_t tmpl), svh5_tw(const char *t), svh5_shop_open(void), svh5_behind(int x, int y, int w);   /* (SVHUD5) the new Survival screen */
static void svh5_notice(int x, int y, int w, int h), svh5_shop(uint32_t tmpl), svh5_block(void), svh5_boss(uint32_t tmpl, uint32_t e, const char *name, int32_t hp, int32_t mx);
static char svh5_add[64]; static const char *svh5_dir; static int svh5_low;   /* the live effects, where the orcs are, the y under the panel */
static int sv_zone_open(const float *p)
{
    float dx, dy; int zone;
    if (sv26_on()) return sv26_open_point(p);
    if (!sv_zones()) return 1;
    dx = p[0] - 246.1f; dy = p[1] + 404.3f;
    zone = dx * dx + dy * dy <= 60.0f * 60.0f ? 3 : p[0] < 150.0f ? 1 : 2;
    if (sv50r_on()) return zone <= sv50r_zone(sv_wave);   /* (SV50R) */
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
static uint32_t sv_rand(void) { if (!sv_seed) sv_seed = (tt_net_lockstep() ? tt_rand_time() : (uint32_t)GetTickCount()) * 2654435761u | 1u; sv_seed = sv_seed * 1103515245u + 12345u; return sv_seed >> 8; }
static int sv_on(void) { return tt_vs_on() && tt_vs_survival() && vs_nslots() <= 2; }
/* (SVHARD, 2026-12-22) "que sea dificil lo mas posible, es la gracia de un modo survival". The climb stood still from waves
 * 8-11 on: SVPRESS halved the blows of a hero under attack, 10 orcs at most took turns, SVTHREAT's blows
 * stopped at x1.5, the base blow grew by 4 a wave past 20. Waves 1-3 stay near what they were; from there on nothing levels off:
 *   - SVPRESS's cut fades: half in wave 1, 0.1 less a wave, none from wave 6;
 *   - the base blow keeps +10 a wave past 20, SVTHREAT's blows climb to x2.5; IRON takes 30 % off a blow, not half;
 *   - 14 at once take turns (was 10), their patience goes down to 1.2 s (was 2), lunges to 0.4 s apart (was 0.6);
 *   - +6 orcs a wave past wave 10 again (SVLEN's +2 only with this off), and alone the quarter off fades: none from wave 6;
 *   - no prophecy makes a game easier. TT_VS_OLDSVHARD=1: as before. Log [SVHARD] once a wave */
static int svhd_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVHARD"); return v; }
/* (SVPROF, 2026-12-22) the prophecy: one theme for the whole game, drawn when it begins and drawn again after each boss,
 * never the same twice running. Every game was the same climb with one-wave twists; a theme lasts, and each has a price
 * and a prize (Halo's Firefight skulls, Deep Rock Galactic's warnings); none makes a wave easier (SVHARD). The boss is left
 * alone. Said once under the wave's title and kept on the wave's line. TT_VS_OLDSVPROF=1: off; TT_VS_SVPROF=1..6 forces
 * one. Log [SVPROF] */
enum { SVPR_NONE, SVPR_MOON, SVPR_TIDE, SVPR_STEEL, SVPR_HEADS, SVPR_GLASS, SVPR_GREED, SVPR_N };
static const struct { float dmg, hp, need, refill; double pay; unsigned elite; int heal; } svpr_tab[SVPR_N] = {
    { 1.00f, 1.00f, 1.00f, 1.00f, 1.00, 0u, 0 },
    { 1.35f, 1.00f, 1.00f, 1.00f, 1.00, 0u, 5 },   /* the red moon: harder blows, each kill heals */
    { 1.00f, 1.00f, 1.30f, 0.50f, 1.00, 0u, 0 },   /* the black tide: more of them, faster */
    { 1.00f, 1.35f, 1.00f, 1.00f, 1.40, 0u, 0 },   /* Isengard's steel: tougher, better paid */
    { 1.00f, 1.00f, 1.00f, 1.00f, 1.00, 25u, 0 },  /* a price on their heads: elites every wave */
    { 1.60f, 0.80f, 1.00f, 0.80f, 1.00, 0u, 0 },   /* the edge of glass: they fall a little sooner, he much sooner */
    { 1.25f, 1.00f, 1.00f, 0.60f, 1.50, 0u, 0 }    /* the dragon's gold: no rest, points x1.5 */
};
static const char *const svpr_en[SVPR_N] = { "", "RED MOON", "BLACK TIDE", "STEEL", "BOUNTY", "GLASS", "DRAGON GOLD" };
static const char *const svpr_es[SVPR_N] = { "", "LUNA ROJA", "MAREA NEGRA", "ACERO", "RECOMPENSA", "CRISTAL", "ORO DE DRAGON" };
static const char *const svpr_say_en[SVPR_N] = { "", "RED MOON: THEY HIT HARDER, KILLS HEAL YOU", "BLACK TIDE: MORE ORCS AND NO REST",
    "STEEL: TOUGHER ORCS, BETTER PAID", "BOUNTY: ELITES IN EVERY WAVE", "GLASS: YOU AND THEY FALL SOONER", "DRAGON GOLD: NO REST, 50% MORE POINTS" };
static const char *const svpr_say_es[SVPR_N] = { "", "LUNA ROJA: PEGAN MAS, CADA BAJA TE CURA", "MAREA NEGRA: MAS ORCOS Y SIN DESCANSO",
    "ACERO: ORCOS MAS DUROS, PAGAN MAS", "RECOMPENSA: ELITES EN CADA OLEADA", "CRISTAL: CAEIS ANTES TU Y ELLOS", "ORO DE DRAGON: SIN DESCANSO, +50% PUNTOS" };
static int svpr_now, svpr_at = -1, svpr_told = 1;
static int sv12b_boss_wave(int w);
static int svpr_k(void) { return sv_on() && svpr_now > SVPR_NONE && svpr_now < SVPR_N ? svpr_now : SVPR_NONE; }
static void svpr_wave(int fresh)   /* sv_wave is set, its size not yet: a restarted wave keeps its theme */
{
    const char *f = getenv("TT_VS_SVPROF"); int prev = svpr_now, k = SVPR_NONE;
    if (getenv("TT_VS_OLDSVPROF") || !sv_on()) { svpr_now = SVPR_NONE; svpr_told = 1; return; }
    if (!fresh && svpr_now && (svpr_at == sv_wave || !sv12b_boss_wave(sv_wave - 1))) return;
    if (f) { k = atoi(f); if (k < 1 || k >= SVPR_N) k = SVPR_NONE; }
    if (!k) { k = 1 + (int)(sv_rand() % (unsigned)(SVPR_N - 1)); if (k == prev) k = 1 + k % (SVPR_N - 1); }
    svpr_now = k; svpr_at = sv_wave; svpr_told = 0;
    tt_dbg("[SVPROF] wave %d%s: %s (was %s): blows x%.2f health x%.2f orcs x%.2f arrivals x%.2f points x%.2f elites +%u%% heal %d\n",
        sv_wave, fresh ? " new game" : " after the boss", svpr_en[k], prev ? svpr_en[prev] : "none", svpr_tab[k].dmg, svpr_tab[k].hp,
        svpr_tab[k].need, svpr_tab[k].refill, svpr_tab[k].pay, svpr_tab[k].elite, svpr_tab[k].heal);
}
static int svpr_elite(uint32_t e)   /* beside the wave's own elites, never the boss (he is chosen later, from any of them) */
{
    unsigned pc = svpr_tab[svpr_k()].elite;
    return pc && ((e >> 4) * 2246822519u ^ (unsigned)sv_wave * 2654435761u) % 100u < pc;
}
static void g8_frame(uint32_t now); static void g8c_newgame(void); static int g8c_shop(void); static int g8c_buy(int p);   /* (G8) versus_g8.inc */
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
    if (e && e == sv_boss_e && !getenv("TT_VS_OLDSVBOSSDRAW")) {   /* (jefes22 SVBOSSDRAW) the wave's boss is no stray variant: "lurtz/ugluk/sharku"
         * names are refused below (kind -1), so the boss let in by SVLURTZ/JF was fought but never drawn (skinned draw skipped, sv_variants25 hid him) */
        static uint32_t said; if (said != e) { said = e; tt_dbg("[SVBOSSDRAW] boss %08X '%.31s' drawn (the variant filter let him by)\n", e, coop_va_ok(MEM32(e + 0x18u), 32u) ? (const char *)XBOX_PTR(MEM32(e + 0x18u)) : "?"); }
        return 1;
    }
    if (svvar_native_approved(e)) return 1;   /* (SVVAR) admitted local type, including archers and berserkers */
    kind = sv_variant_actor25(e); if (!kind) return 1; if (kind < 0) return 0;
    if (kind == 3 && sv_lv == coop_level_n && sv_wave > 0 && (!sv_boss_required || (sv_boss_e && sv_boss_e != e))) return 0;
    if (lv != coop_level_n || wave != sv_wave) { lv = coop_level_n; wave = sv_wave; used = 0; }
    for (k = 0; k < used; k++) if (admitted[k] == e) {
        if ((int32_t)MEM32(e + 0x2FC) <= 0 || (MEM32(e + 0x49C) & 0x40u)) spent[k] = 1;
        return !spent[k] || (int32_t)MEM32(e + 0x2FC) <= 0;
    }
    max = getenv("TT_VS_SVVARMAX") ? atoi(getenv("TT_VS_SVVARMAX")) : 2;
    if (!getenv("TT_VS_SVVARMAX") && !getenv("TT_VS_OLDSVVARIETY")) {   /* (jefes22 SVVARIETY) "always the same enemies": 2 distinct variants (uruk archers...)
         * a wave, the rest plain uruks, the level's other kinds turned away (admit_skip variant 2-5 a wave); now 2 + the wave, at most 8 */
        static int said = -1; max = 2 + (sv_wave > 0 ? sv_wave : 0); if (max > 8) max = 8;
        if (said != sv_wave) { said = sv_wave; tt_dbg("[SVVARIETY] wave %d: up to %d model variants\n", sv_wave, max); } }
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
static int sv_wave_now(void) { return sv_wave; }   /* (SVWAKEUP) */
static int sv_f4d_wave(void) { return sv_wave < 1 ? 1 : sv_wave > 200 ? 200 : sv_wave; }
static int sv41_refill(void)
{
    int ms, d = sv41_diff();
    if (!sv41_on("TT_VS_SVNOCURVE") && sv_f4d()) {   /* (F4D) 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up */
        int f8e = !getenv("TT_VS_OLDF8E") && sv_mod == SVM_AMBUSH;   /* (F8E) the ambush: they pour in */
        if (sv26_count() < (f8e ? 10 : getenv("TT_VS_OLDF4F") ? 3 : 6)) return f8e ? 250 : 400;   /* (F4F) quick until 6 are up (was 3) */
        ms = (int)(2000.0f * powf(0.95f, (float)(sv_f4d_wave() - 1)));
        if (f8e) ms = ms * 3 / 5;
        ms = (int)((float)ms * svpr_tab[svpr_k()].refill);   /* (SVPROF) */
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
/* (SVPAY, jefes28) the shop was useless (jefes23 log: wave 2, 21 kills and points for 1; wave 3, 32 kills and points
 * for 1): the shop's points came only from the native experience, which most kills never give, and the wave bonus went
 * to the score alone. Now every real kill pays 50 + 5 a wave played (at most 120), an elite 150, the boss 500, and a
 * cleared wave half its bonus, on top of the native experience. TT_VS_OLDSVPAY=1: as before. Log [SVPAY] */
static void sv9_bonus(double pts);
static int svpay_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDSVPAY") == NULL; tt_dbg("[SVPAY] shop points: %s\n", v ? "every kill pays, a cleared wave pays half its bonus" : "TT_VS_OLDSVPAY=1, native experience only"); } return v; }
static void svpay_give(double pts, const char *why)
{
    static unsigned n; extern double svpay_points_now(void);
    if (!svpay_on() || !(pts > 0.0)) return;
    pts *= svpr_tab[svpr_k()].pay;   /* (SVPROF) */
    sv9_bonus(pts);
    if (getenv("TT_VS_SVLOG") && (++n <= 40u || n % 25u == 0)) tt_dbg("[SVPAY] wave %d %s +%.0f points %.0f (n %u)\n", sv_wave, why, pts, svpay_points_now(), n);
}
static void sv41_clear(char *t, size_t n)
{
    unsigned bonus;
    if (!sv41_on(NULL)) return;
    sv41_health();
    bonus = 250u + 50u * (unsigned)(sv42_safe() && sv_wave < 0 ? 0 : sv_wave < 20000 ? sv_wave : 20000);
    if (!sv41_hurt) bonus += 250u;
    sv41_award(bonus, sv41_hurt ? "clear" : "clear_flawless"); sv41_records(1);
    svpay_give((double)(bonus / 2u), "wave cleared");   /* (SVPAY) */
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
static int svcl_kind(uint32_t e); static float svcl_hp_mult(uint32_t e); static float svcl_dmg_mult(uint32_t e);   /* (SVCLASS) versus_sv_class.inc */
static uint32_t svcl_gap(uint32_t e, uint32_t gap); static void svcl_label(uint32_t e, int x, int y, int slot, uint32_t tmpl); static void svcl_wave_log(void); static int svcl_told;
/* (jefes23 SVBOSSHP) the boss's health: was his wave's health x4 (Lurtz 7936 at wave 3 = some 200 blows of a hero's ~40,
 * "infinite health", a playtest). Now x1.25, kept between 18 and 36 blows (+8 a boss after the first, at most 80; x1.6 with
 * two heroes) of 40. SVBO2's 7 %-a-blow cap and SV13G's carried health still apply. TT_VS_OLDSVBOSSHP=1: x4. Log [SVBOSSHP] */
static int32_t svbhp_boss(int32_t h)
{
    static int said = -1; int32_t was = h * 4, lo, hi; int bn, hits;
    if (getenv("TT_VS_OLDSVBOSSHP")) return was;
    bn = (sv_wave - sv_base) / 3; if (bn < 1) bn = 1;
    if (!getenv("TT_VS_OLDSVBOSSHP2")) {   /* (SVBOSSHP2, jefes24) shorter: 22 blows +5 a boss, at most 50, at least 14 (jefes23: Lurtz
        * at 1440, 31 capped blows and many more that did nothing, "demasiado larga"). TT_VS_OLDSVBOSSHP2=1: jefes23's 36/+8/80/18 */
        hits = 22 + 5 * (bn - 1); if (hits > 50) hits = 50;
        hi = (int32_t)hits * 40; lo = 14 * 40;
    } else {
    hits = 36 + 8 * (bn - 1); if (hits > 80) hits = 80;
    hi = (int32_t)hits * 40; lo = 18 * 40;
    }
    if (!sv_solo()) { hi = hi * 8 / 5; lo = lo * 8 / 5; }
    h = h + h / 4;
    if (h > hi) h = hi;
    if (h < lo) h = lo;
    if (said != sv_wave) { said = sv_wave; tt_dbg("[SVBOSSHP] wave %d boss %d: health %d (was %d), %d-%d\n", sv_wave, bn, h, was, lo, hi); }
    return h;
}
/* (jefes23 SVTHREAT) every wave played makes the orcs harder on top of the old curves (the climb was hard to feel, a
 * playtest: "more health, more strength every round"): health x(1 + 0.07 a wave after the first, at most x1.8), blows
 * x(1 + 0.05 a wave, at most x1.5). Not the boss (SVBOSSHP). TT_VS_OLDSVTHREAT=1: off. Log [SVTHREAT] once a wave */
static float svth_mult(int dmg)
{
    static int said = -1; int p = sv_wave - sv_base; float mh, md;
    if (getenv("TT_VS_OLDSVTHREAT") || sv_old24()) return 1.0f;
    if (p < 1) p = 1;
    mh = 1.0f + 0.07f * (float)(p - 1); if (mh > 1.8f) mh = 1.8f;
    md = 1.0f + 0.05f * (float)(p - 1); if (md > (svhd_on() ? 2.5f : 1.5f)) md = svhd_on() ? 2.5f : 1.5f;   /* (SVHARD) */
    if (said != sv_wave) { said = sv_wave; tt_dbg("[SVTHREAT] wave %d (played %d): health x%.2f blows x%.2f\n", sv_wave, p, mh, md); }
    return dmg ? md : mh;
}
static int32_t sv_hp_for(int i)   /* an orc's health this wave */
{
    float m = sv_old21() || sv_wave <= 20 ? 1.0f + 0.2f * (float)(sv_wave - 1) : 4.8f + 0.08f * (float)(sv_wave - 20);   /* (B21: slower past 20) */
    svvar_life(sv_f[i].e, 0);   /* (SVVAR) late legacy actor, if not yet assigned */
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
    if (!(sv_boss_required && sv_f[i].e == sv_boss_e)) m *= svpr_tab[svpr_k()].hp;   /* (SVPROF) */
    if (sv_f[i].elite) m *= sv_mod == SVM_CAPTAINS ? 1.0f : 2.2f;   /* (the captains: their own health already) */
    m *= svcl_hp_mult(sv_f[i].e);   /* (SVCLASS) brute / swift / veteran */
    if (!(sv_boss_required && sv_f[i].e == sv_boss_e)) m *= svth_mult(0);   /* (SVTHREAT) */
    if (sv42_safe() && sv44_play()) {
        double health = (double)sv_f[i].hp0 * (double)m;
        int32_t h;
        if (!(health >= 1.0)) health = 1.0;
        if (health > 500000000.0) health = 500000000.0;
        h = (int32_t)(health + 0.5);
        { int32_t th = sv50r_boss_hp(sv_f[i].e); if (th) return th; }   /* (SV50R) here too */
        return !sv_old24() && sv_boss_required && sv_f[i].e == sv_boss_e ? svbhp_boss(h) : h;   /* (SVBOSSHP) */
    }
    { int32_t h = (int32_t)((float)sv_f[i].hp0 * m + 0.5f) > 1 ? (int32_t)((float)sv_f[i].hp0 * m + 0.5f) : 1;
      { int32_t th = sv50r_boss_hp(sv_f[i].e); if (th) return th; } if (sv50r_on()) h = (int32_t)((float)h * sv50r_late(0));   /* (SV50R) */
      return !sv_old24() && sv_boss_required && sv_f[i].e == sv_boss_e ? svbhp_boss(h) : h; }   /* (SVBOSSHP) */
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
    int played = w - sv_base, tb = sv50r_boss(w);
    if (tb >= 0) return tb;   /* (SV50R) the table says */
    if (getenv("TT_VS_OLDSV12B")) return w > 0 && w % 5 == 0;
    return played > 0 && played % 3 == 0;
}
static int sv12b_boss_n(void) { return getenv("TT_VS_OLDSV12B") ? sv_wave / 5 : (sv_wave - sv_base) / 3; }   /* (SV12B) which boss of the run: 1, 2... */
/* (SVPACE) the run's pace: few gifts and few words in the first waves, more as they climb (Black Ops: a few drops a round,
   the strong ones later; Gears' Horde: the bonus waves later; Halo's Firefight: one thing at a time). TT_VS_OLDSVPACE=1: as before */
static int svpace_on(void) { return !getenv("TT_VS_OLDSVPACE"); }
static int svpace_p(void) { int p = sv_wave - sv_base; return p < 1 ? 1 : p; }   /* the waves played, this one counted */
static int svpace_drop_pct(void) { int p = svpace_p(); return p <= 1 ? 0 : p == 2 ? 4 : p <= 4 ? 6 : p <= 7 ? 8 : 10; }   /* was 15 % a kill */
static int svpace_drop_cap(int elite)   /* the loot a wave (was 4, elites 8) */
{
    int p = svpace_p(), c = p <= 1 ? 0 : p == 2 ? 1 : p <= 4 ? 2 : p <= 7 ? 3 : 4;
    return !elite ? c : p <= 1 ? 0 : p == 2 ? 1 : c + (p <= 4 ? 1 : 2);
}
static int svpace_specials(void) { int p = svpace_p(); return p <= 2 ? 0 : p <= 4 ? 1 : sv_solo() ? 2 : 3; }   /* the director's specials a wave */
static int svpace_said_w = -100; static unsigned svpace_said;
static int svpace_once(int bit)   /* 1 the first time this wave (the rest: done, unsaid) */
{
    if (!svpace_on()) return 1;
    if (svpace_said_w != sv_wave) { svpace_said_w = sv_wave; svpace_said = 0; }
    if (svpace_said & (1u << bit)) return 0;
    svpace_said |= 1u << bit;
    return 1;
}
static const char *sv42_boss_name(void)
{
    static const char *const names[4] = { "GARRA NEGRA", "DIENTE DE HIERRO", "SOMBRA ROJA", "ROMPEESCUDOS" };
    unsigned n = sv_wave > 0 ? (unsigned)sv12b_boss_n() : 1u;   /* (SV12B) */
    if (sv50r_boss_name()) return sv50r_boss_name();   /* (SV50R) */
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
static int jf2_foe_blow(uint32_t be, int d);                   /* (JF2) versus_jefes.inc */
static float jf2_boss_hit(uint32_t v, int32_t d, int count);   /* (JF2) */
static void svrg_hit(uint32_t e);
static int sv_foe_dmg(uint32_t be, int victim)   /* (tt_vs_hit_by_foe) an orc's blow on a hero this wave */
{
    float d = sv_old21() || sv_wave <= 20 || svhd_on() ? 50.0f + 10.0f * (float)sv_wave : 250.0f + 4.0f * (float)(sv_wave - 20); int i = sv_find(be);   /* (B21: slower past 20) */
    if (getenv("TT_VS_FOEDMG")) d = (float)atoi(getenv("TT_VS_FOEDMG"));
    if (sv_mod == SVM_FURY) d *= 1.5f; else if (sv_mod == SVM_BRUTES) d *= 1.25f;
    if (i >= 0 && sv_f[i].elite) d *= 1.5f;
    if (i >= 0 && sv_f[i].elite && sv9f_trait(be) == 2) d *= 1.4f;   /* (F9F) FURIOSO */
    if (i >= 0) d *= svcl_dmg_mult(be);   /* (SVCLASS) */
    if (!(sv_boss_required && be == sv_boss_e)) d *= svth_mult(1);   /* (SVTHREAT) */
    svrg_hit(be); sv9j_blow(be);   /* (F9J) he does fight */
    if (!sv_old24() && sv_boss_required && be == sv_boss_e) d *= 1.5f;
    if (sv42_boss_on() && sv42_boss_rage && be == sv42_boss_actor && be == sv_boss_e) d *= 1.35f;
    d *= sv9n_foe_mult();   /* (F9N) the pact */
    d *= sv50r_late(1);   /* (SV50R) past round 50 */
    d *= sv50b_mult(be);   /* (SV50BOSS) a captain near, a pair's survivor */
    if (!(sv_boss_required && be == sv_boss_e)) d *= svpr_tab[svpr_k()].dmg;   /* (SVPROF) */
    d *= sv10d_foe_mult(be);   /* (F10D) the nemesis */
    d *= sv10l_foe_mult();   /* (F10L) the horn sounded */
    if (sv_boon == SVB_IRON) d *= svhd_on() ? 0.7f : 0.5f;
    if (!getenv("TT_VS_OLDSVPRESS") && victim >= 0 && victim < 2 && !(sv_boss_required && be == sv_boss_e)) {
        /* (SVPRESS, 2026-12-21) the J35 bot runs: in Westfold the level's own orcs swing by themselves (23 turns handed out
         * by F4C against 142 in Amon Hen) and land 0.4-0.55 blows a second on the hero from wave 1 (Amon Hen 0.05-0.15):
         * 20-55 damage a second, every Westfold run a game over by waves 3-5, none in Amon Hen in 25 min. The orcs keep
         * swinging (the pressure the playtest asked for); the damage is cut when the blows of the last 8 s pass the wave's
         * budget: 0.25 a second in wave 1, +0.03 a wave, 0.55 at most (menu hard x1.4, easy x0.75); never under half.
         * The boss's blows are left alone. TT_VS_OLDSVPRESS=1: off */
        static uint32_t pr_t[2][24]; static int pr_k[2]; static unsigned pr_n;
        uint32_t nw = coop_now(); int j, n = 0, wv = sv_wave > 0 ? sv_wave : 1, df = sv41_diff();
        float bud = 0.25f + 0.03f * (float)(wv - 1), sc;
        if (bud > 0.55f) bud = 0.55f;
        if (df == 2) bud *= 1.4f; else if (df == 0) bud *= 0.75f;
        pr_t[victim][pr_k[victim]] = nw | 1u; pr_k[victim] = (pr_k[victim] + 1) % 24;
        for (j = 0; j < 24; j++) if (pr_t[victim][j] && nw - pr_t[victim][j] < 8000u) n++;
        if ((float)n > bud * 8.0f) {
            float fl = svhd_on() ? 0.5f + 0.1f * (float)(wv - 1) : 0.5f;   /* (SVHARD) no cut from wave 6 */
            if (fl > 1.0f) fl = 1.0f;
            sc = bud * 8.0f / (float)n; if (sc < fl) sc = fl;
            if (!(pr_n++ % 20u)) tt_dbg("[SVPRESS] wave %d hero %d: %d blows in 8 s (budget %.1f): damage %.0f x%.2f (n %u)\n", sv_wave, victim + 1, n, bud * 8.0f, d, sc, pr_n);
            d *= sc;
        }
    }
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
    d = sv50b_cap(be, victim, d);   /* (SV50BOSS) */
    d = sv9y_last(victim, d);   /* (F9Y) last of all */
    sv9z_note(be, victim, d);   /* (F9Z) where it came from */
    return jf2_foe_blow(be, (int)(d + 0.5f));   /* (JF2) no phantom blows of the boss */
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
    if (e && e == vs_put_watch) vs_put_hit = 1;   /* (SVBOSSWARP) */
    MEMF(e + 0xF0) = p[0]; MEMF(e + 0xF4) = p[1]; MEMF(e + 0xF8) = p[2] + 0.5f;
    if (!getenv("TT_VS_OLDCQXPUT")) {   /* (CQXPUT) and the other copies of his place, as vs_set_position writes them: a Rohan soldier
        * by B put 60 u on was back where he stood the next second, twice running (his move starts from +0x90/+0x130/+0x140) */
        uint32_t b = MEM32(e + 0x494u), k;
        for (k = 0; k < 3u; k++) {
            MEM32(e + 0x90u + 4u * k) = MEM32(e + 0x130u + 4u * k) = MEM32(e + 0x140u + 4u * k) = MEM32(e + 0xF0u + 4u * k); vs_put628(e, k, MEM32(e + 0xF0u + 4u * k));
            if (b >= 0x80000000u && b < 0x88000000u) MEM32(b + 0xE8u + 4u * k) = MEM32(e + 0xF0u + 4u * k);
        }
    }
    if (sv_on() && e >= 0x10000u && e != coop_first_char && e != coop_p2 && !getenv("TT_VS_OLDSVPUTNAT") && !getenv("TT_VS_SVPUT865")) {
        /* (SVPUTNAT, jefes24) an orc put by Survival is set by the game's own SetPosition (0x865D0) and every copy of his place,
         * on the floor under the spot + 0.1 (the ray from 0.8 over it down to 5.2 under; none: 0.5 over it, as before). sv_put
         * wrote the place fields only: jefes23 (a playtest, Amon Hen) orcs brought to the heroes at x 260-330 were back at their
         * spawn (x 85-100) 3-5 s later ([SVBADPUT], [SURV] passive 36 -> 210 u in 5 s), no floor under the logical place ([SVGR]):
         * the body stayed behind -- orcs that "do not chase you" and the invisible ones. Conquest's CQSP2S/CQGND, the same fix.
         * Players never. TT_VS_OLDSVPUTNAT=1: as before. Log [SVPUTNAT] */
        static unsigned n, nf; float f = vs_ray(p[0], p[1], p[2] + 0.8f, p[0], p[1], p[2] - 5.2f), gz;
        if (f >= 0.0f && f < 1.0f) gz = (p[2] + 0.8f) - 6.0f * f + 0.1f; else { gz = p[2] + 0.5f; ++nf; }
        sv_settle_at(e, p[0], p[1], gz);
        MEMF(e + 0xF0) = p[0]; MEMF(e + 0xF4) = p[1]; MEMF(e + 0xF8) = gz;
        if (++n <= 40u || n % 200u == 0) tt_dbg("[SVPUTNAT] %08X '%s' set by the game at %.1f %.1f %.2f (asked z %.2f; %u so far, %u no floor)\n", e, coop_nm(e), p[0], p[1], gz, p[2], n, nf);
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
    if (svrk_spot_any(p)) return 1;   /* (SVROCK) the hero where the maps give no way: on the ground that leads to him */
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
static struct { uint32_t e, t, on; float d; int seen; } sv_pull_st25[SV_MAXF];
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
        if (sv_pull_st25[i].e != e) { sv_pull_st25[i].e = e; sv_pull_st25[i].t = now; sv_pull_st25[i].d = bd; sv_pull_st25[i].on = 0; sv_pull_st25[i].seen = 0; continue; }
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
        if (zona_reject(q[0], q[1], p[2])) { sv_pullwalk25++; continue; }   /* (ZONA) not off the heroes' floor (the pull writes his place itself) */
        top = p[2] + 1.5f; bottom = p[2] - 3.0f; f = vs_ray(q[0], q[1], top, q[0], q[1], bottom);
        if (!(f >= 0.0f && f < 1.0f)) {   /* (B25) walkable already: keep Z */
            /* (SVPULLHOLE) ...unless the floor is seen where he stands and not where he would go: an edge, a hole (Westfold: 36
             * of 53 orcs that fell through the world had just been pulled there). Where the ray sees no floor at either spot the
             * ray is blind there (Amon Hen) and the old way stays. TT_VS_OLDSVPULLHOLE=1: off */
            if (!getenv("TT_VS_OLDSVPULLHOLE")) { float fp = vs_ray(p[0], p[1], top, p[0], p[1], bottom);
                if (fp >= 0.0f && fp < 1.0f) { static unsigned hl;
                    if (getenv("TT_VS_SVLOG") && (hl++ < 40u || hl % 200u == 0))
                        tt_dbg("[SVPULLHOLE] e %08X at %.1f %.1f %.1f: no floor at %.1f %.1f, not pulled (n %u)\n", e, p[0], p[1], p[2], q[0], q[1], hl);
                    continue; }
                /* (SVPULLEDGE, jf3u) no floor at either spot, but the ray saw floor under him earlier in this pull: he is over the
                 * void already (Westfold, jf3t: about half of 32 falls came right after a pull). Let go. TT_VS_OLDSVPULLEDGE=1: off */
                if (sv_pull_st25[i].seen && !getenv("TT_VS_OLDSVPULLEDGE")) { static unsigned el;   /* (seen kept: no pull till floor again) */
                    if (getenv("TT_VS_SVLOG") && (el++ < 40u || el % 200u == 0))
                        tt_dbg("[SVPULLEDGE] e %08X at %.1f %.1f %.1f: floor lost under him, let go (n %u)\n", e, p[0], p[1], p[2], el);
                    continue; } }
            sv_pullray25++; q[2] = p[2]; }
        else { q[2] = top + (bottom - top) * f + 0.05f; sv_pull_st25[i].seen = 1; }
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
static void svbm_kill(uint32_t e); static void svbm_frame(uint32_t now); static void svbm_draw(uint32_t tmpl); static float svbm_hp(uint32_t e);   /* (SVBOMB) */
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
    return e == sv9d_car || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || e == sv10o_e || svcl_kind(e) != 0;   /* (SVCLASS) a classed orc: no role */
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
    if (svpace_on()) { int p = svpace_p();   /* (SVPACE) WRATH from the 5th wave; FURY and the cloak from the 3rd; the fair from the 4th */
        if ((k == SV9_IRA && p < 5) || ((k == SV9_FURY || k == SV9_CAPA) && p < 3) || (k == SV9_FAIR && p < 4)) return 0; }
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
    if (sv9_wave_n >= (svpace_on() ? svpace_drop_cap(elite) : elite ? 8 : 4)) return;   /* (BO: a few a round; elites up to 8) (SVPACE: by the wave) */
    k = sv9_roll();
    if (!coop_va_ok(e, 0x500u) || tt_split_marks_views()) { if (svpace_on()) sv9_wave_n++; sv9_force = k; sv_loot(who, 1); return; }   /* nowhere to show it: at once */
    if (sv9_nd < SV9_MAXD) i = sv9_nd++;
    else { int j; for (i = 0, j = 1; j < sv9_nd; j++) if ((int32_t)(sv9_drop[j].t - sv9_drop[i].t) < 0) i = j; }   /* the oldest gives way */
    sv9_drop[i].p[0] = MEMF(e + 0xF0); sv9_drop[i].p[1] = MEMF(e + 0xF4); sv9_drop[i].p[2] = MEMF(e + 0xF8);
    sv9_drop[i].kind = k; sv9_drop[i].t = now | 1u;
    sv9_wave_n++;
    if (getenv("TT_VS_SVLOG")) tt_dbg("[F9A] drop %s at %.1f %.1f %.1f wave %d (%d this wave)\n", sv9_name(k), sv9_drop[i].p[0], sv9_drop[i].p[1], sv9_drop[i].p[2], sv_wave, sv9_wave_n);
}
/* (DROPLIFE, jefes42) the frame's `now` is taken at its start and an orc slain later in the same frame stamped its loot some ms ahead: the unsigned age was
 * huge and the loot was gone two lines later, untaken (20 and more in the bots' matches, 2 in a played one). Ages with their sign. TT_VS_OLDDROPLIFE: as before */
static int droplife_over(uint32_t now, uint32_t t, uint32_t life)
{
    static int old = -1; uint32_t age = now - t;
    if (old < 0) { old = getenv("TT_VS_OLDDROPLIFE") != NULL; tt_dbg("[DROPLIFE] loot stamped ahead of the frame stays: %s\n", old ? "off" : "on"); }
    if (age >= life && !old && (int32_t)age < 0) { static int lg; if (lg++ < 40) tt_dbg("[DROPLIFE] stamp %u ms ahead of the frame: kept\n", t - now); return 0; }
    return age >= life;
}
static void sv9_frame(uint32_t now)   /* taken by stepping on it; gone after 25 s */
{
    int i, w;
    if (!sv9_on()) { sv9_nd = 0; return; }
    if (sv9_lv != coop_level_n) { sv9_lv = coop_level_n; sv9_nd = 0; }
    for (i = 0; i < sv9_nd; ) {
        int took = -1;
        if (droplife_over(now, sv9_drop[i].t, SV9_LIFE)) {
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
    svbm_frame(now);   /* (SVBOMB) */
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
        if (sv_f[i].last_hp > h && h > 0 && sv50r_past()) h = sv50r_eye(e, sv_f[i].last_hp, h);   /* (SV50EYE) past round 50 */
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
    char t[160]; int w, used = 0, give = !svpace_on() || svpace_p() % 2 == 0;   /* (SVPACE) an upgrade every second wave; the heal every wave */
    if (sv_old24() || sv_noup()) return;
    t[0] = 0;
    for (w = 0; w < (sv_solo() ? 1 : 2); w++) { uint32_t a = w ? coop_p2 : coop_first_char; int pool[4], n = 0, k;
        if (a < 0x10000u || coop_down[w] || vs_fell[w] || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        for (k = 0; k < 4; k++)
            if (sv_up[w][k] < 3 && (k != SVU_QUICK || !sv_solo())) pool[n++] = k;
        if (!n) continue;
        k = pool[sv_rand() % (uint32_t)n]; if (give) sv_up[w][k]++;
        if (!getenv("TT_VS_OLDSV12B")) { int32_t h0 = (int32_t)MEM32(a + 0x2FC); sv_heal(w, getenv("TT_VS_OLDSV13F") ? 30 : 60);   /* (SV13F) sv_heal halves: 60 = the 30 % the log and report promise */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV12B] wave %d cleared: P%d heal 30%% %d -> %d\n", sv_wave, w + 1, h0, (int32_t)MEM32(a + 0x2FC)); }
        if (!give) continue;
        if (sv_solo() && !getenv("TT_VS_SVOLDHUD"))
            used += snprintf(t + used, sizeof t - (size_t)used, getenv("TT_VS_OLDSV12B") ? "%s: %s" : "%s: %s  +VIDA",   /* (SV12B) */
                tt_mode_text("UPGRADE", "MEJORA"), tt_mode_text(names[k], names_es[k]));
        else if (!getenv("TT_VS_OLDSVUPT")) {   /* (SVUPT) both players' on one line ran off the screen's right ("P1 MEJORA: ROBO DE VIDA
            * (1/3)  /  P2 MEJORA: RO" in the long bot runs): short names, 41 letters at most */
            static const char *const sn[4] = { "TOUGH", "LEECH", "ARCHER", "REVIVER" }, *const sn_es[4] = { "RESISTENCIA", "ROBO VIDA", "ARQUERO", "REANIMAR" };
            used += snprintf(t + used, sizeof t - (size_t)used, "%sP%d +%s %d/3", used ? "  /  " : "", w + 1, tt_mode_text(sn[k], sn_es[k]), sv_up[w][k]);
        }
        else used += snprintf(t + used, sizeof t - (size_t)used, tt_mode_text("%sP%d UPGRADE: %s (%d/3)", "%sP%d MEJORA: %s (%d/3)"), used ? "  /  " : "", w + 1, tt_mode_text(names[k], names_es[k]), sv_up[w][k]);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SURV] P%d upgrade %s now %d\n", w + 1, names[k], sv_up[w][k]); }
    if (used) { sv_sfx25(3); vs_big_next = 0xFF40FF80u; vs_say_big(t, 4000u); sv_msg_until = coop_now() + 4000u; }
}
static void sv_loot(int who, int elite)
{
    uint32_t now = coop_now(), a = who ? coop_p2 : coop_first_char;
    const char *t; int r = (int)(sv_rand() % 100u), i;
    if (sv_noloot()) return;
    if (!elite && r >= (getenv("TT_VS_SVDROP") ? atoi(getenv("TT_VS_SVDROP")) : svpace_on() ? svpace_drop_pct() : 15)) return;   /* (SVPACE) */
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
int jf_boss_can_swing(uint32_t e); static void ia1_forget(uint32_t c);   /* (SVBOSSATK) versus_jefes.inc, versus_ia_nativa.inc */
/* (SVBOSSREACH, jefes25) the log of jefes23, Lurtz at wave 3: he hovered 4.6-6 u off the hero (within 4 u for 0.4 s of two
 * minutes), outside both reaches -- SVBOSSATK swings at 3.4 u, the hero's sword reaches about 3 -- so his blows fell short and
 * the hero hit him 9 times in 80 s ("muchos golpes tuyos no le encajan", "la pelea es demasiado larga"). Two closings, on the
 * boss only (the hero is never moved), each on walkable ground with no step over 0.6 u and no wall between:
 *   his turn to swing and 3.4-7 u off: he closes at 4 u/s to 3 u (then SVBOSSATK's blow);
 *   a hero's swing (@FlagAttacking, +0x466) with the boss 3-6 u in front of him (cos >= 0.55): pulled in at 6 u/s to 2.6 u,
 *   at most 1.6 u a swing.
 * TT_VS_OLDSVBOSSREACH=1: as before */
static unsigned svbr_lunge, svbr_pull, svbr_blk;
static int svbr_step(uint32_t e, float tx, float ty, float d, float st, float stop)
{
    float h[3], n[3], f0, f1, g0, g1;
    if (st > d - stop) st = d - stop;
    if (st <= 0.0f || d < 0.01f) return 0;
    h[0] = MEMF(e + 0xF0u); h[1] = MEMF(e + 0xF4u); h[2] = MEMF(e + 0xF8u);
    n[0] = h[0] + (tx - h[0]) / d * st; n[1] = h[1] + (ty - h[1]) / d * st;
    if (vs_union_walk(n[0], n[1]) != 1 || zona_reject(n[0], n[1], h[2])) { ++svbr_blk; return 0; }   /* (ZONA) */
    f0 = vs_ray(h[0], h[1], h[2] + 1.5f, h[0], h[1], h[2] - 2.5f);
    f1 = vs_ray(n[0], n[1], h[2] + 1.5f, n[0], n[1], h[2] - 2.5f);
    if (!(f0 >= 0.0f && f0 < 1.0f && f1 >= 0.0f && f1 < 1.0f)) { ++svbr_blk; return 0; }
    g0 = h[2] + 1.5f - 4.0f * f0; g1 = h[2] + 1.5f - 4.0f * f1;
    if (fabsf(g1 - g0) > 0.6f || vs_ray(h[0], h[1], h[2] + 1.0f, n[0], n[1], h[2] + 1.0f) < 0.97f) { ++svbr_blk; return 0; }
    n[2] = h[2] + (g1 - g0);
    MEMF(e + 0xF0u) = n[0]; MEMF(e + 0xF4u) = n[1]; MEMF(e + 0xF8u) = n[2];
    MEMF(e + 0x90u) = n[0]; MEMF(e + 0x94u) = n[1];
    {   float dx = tx - n[0], dy = ty - n[1], dd = sqrtf(dx * dx + dy * dy);   /* face him (AIMYAW) */
        if (dd > 0.05f) aim_face(e, dx / dd, dy / dd); }
    return 1;
}
#include "versus_svring.inc"   /* (SVRING) the fight about a hero, measured */
#include "versus_contact.inc"   /* (SVCONTACT, CQCONTACT) blows that reach */
static void svbr_pull_frame(uint32_t e, uint32_t now, uint32_t dt)
{
    static float moved[2]; static int was[2]; int w;
    if (getenv("TT_VS_OLDSVBOSSREACH")) return;
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d, fx, fy, fl;
        int sw = coop_va_ok(h, 0x500u) && MEM8(h + 0x466u) != 0;
        if (sw && !was[w]) moved[w] = 0.0f;
        was[w] = sw;
        if (!sw || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0 || moved[w] >= 1.6f) continue;
        if (fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) > 2.5f) continue;
        dx = MEMF(e + 0xF0u) - MEMF(h + 0xF0u); dy = MEMF(e + 0xF4u) - MEMF(h + 0xF4u); d = sqrtf(dx * dx + dy * dy);
        if (d < 3.0f || d > 6.0f) continue;
        fx = MEMF(h + 0x70u); fy = MEMF(h + 0x74u); fl = sqrtf(fx * fx + fy * fy);
        if (fl < 0.1f || (fx * dx + fy * dy) / (fl * d) < 0.55f) continue;
        {   float st = 6.0f * (float)dt / 1000.0f;
            if (st > 1.6f - moved[w]) st = 1.6f - moved[w];
            if (svbr_step(e, MEMF(h + 0xF0u), MEMF(h + 0xF4u), d, st, 2.6f)) {
                if (moved[w] == 0.0f) { ++svbr_pull;
                    if (getenv("TT_VS_SVLOG") && (svbr_pull <= 30u || svbr_pull % 25u == 0))
                        tt_dbg("[SVBOSSREACH] t %u pull %u: P%d swings, boss %08X at %.1f u in front (lunges %u, blocked %u)\n", now, svbr_pull, w + 1, e, d, svbr_lunge, svbr_blk); }
                moved[w] += st; }
        }
        break;
    }
}
/* (SVBOSSLIVE, 2026-12-21) J38 bots, Lurtz in wave 6: 486 s of fight, within 4 u for 6.5 s of it, 2 blows landed; a 45 s look at
 * the running games had every swing of his begin at 9 u or more. SVBOSSATK and SVBOSSREACH, written for just this, sit in
 * sv42_boss_tick, and sv42 is off unless TT_VS_SV41PLAY=1 (an experiment no launcher sets): neither ever ran. Now the fight
 * is a tick of its own, whatever sv42 says (its names, escorts and x1.35 stay off):
 *   his turn every 2.6 s, 1.8 s under half his health (hard x3/4, easy x5/4);
 *   within 3.2 u: the blow; 3.2-9 u: he comes in at 5 u/s, charging (attack edge 0x14), and strikes at 3.2 u;
 *   a swing of his own begun 3.2-9 u off on his turn carries him in too, instead of cutting the air;
 *   only a swing within 4.5 u spends the turn; a way in that is blocked, too long or too late waits 1.5 s;
 *   not coming closer 3.4-28 u off: a fresh chase after 1.2 s (2 s past 14 u); a hero's swing draws him in (SVBOSSREACH).
 * Never in his roar or stun. TT_VS_OLDSVBOSSLIVE=1: as before. Log [SVBOSSLIVE] */
static int jf2_hold;   /* (tentative, versus_jefes.inc) his roar / stun */
static int svbl_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVBOSSLIVE"); tt_dbg("[SVBOSSLIVE] %s\n", v ? "on" : "off (TT_VS_OLDSVBOSSLIVE)"); } return v; }
/* (SVBOSSWARP, jefes39) J39 bots, Lurtz in wave 6: 4 blows in 10 min, 149 swings at the air; sampled live he went 12 u in one
 * single frame, away from the hero, no blow and no health lost, and 10-18 u in half a second several times. None of our movers
 * logged it. Now a move of over 3 u between two of his frames (and over 25 u/s) that none of our movers made (sv_put, sv_settle_at,
 * vs_set_position mark theirs) is undone: back where he was, by the game's own SetPosition. Three in 3 s: the place is left to the
 * game for 5 s. The log gives his animation slot before and after. TT_VS_OLDSVBOSSWARP=1: as before. Log [SVBOSSWARP]
 * (SVBWREPEAT) jefes40 at 30 fps: a true leap (8-17 u) came once and stayed undone; a 3-4.6 u move in the middle of his own blow
 * came again to the same spot in the next frame, two and three times: the clip's own place, and undoing it only made him shake.
 * Those false alarms also used up the three, and a leap of 16.8 u was let through. Now the same spot again (within 1 u, within
 * 250 ms) is the game's: left, and out of the count. TT_VS_OLDSVBWREPEAT=1: as before */
static uint32_t jf1_inst;   /* (tentative, versus_jefes.inc) */
static void svbw_tick(uint32_t e, uint32_t now)
{
    static int on = -1; static uint32_t be, lt, t0, off, ls, lst; static float p[3], want[2]; static uint32_t want_t; static unsigned n, back, burst;
    static int rep = -1; uint32_t dt, sl = 0, st = 0; float dx, dy, d; int ours;
    if (rep < 0) { rep = !getenv("TT_VS_OLDSVBWREPEAT"); tt_dbg("[SVBWREPEAT] %s\n", rep ? "on" : "off (TT_VS_OLDSVBWREPEAT)"); }
    if (on < 0) { on = !getenv("TT_VS_OLDSVBOSSWARP"); tt_dbg("[SVBOSSWARP] %s\n", on ? "on" : "off (TT_VS_OLDSVBOSSWARP)"); }
    if (!on) return;
    if (coop_va_ok(jf1_inst, 0x300u)) { sl = MEM32(jf1_inst + 0x248u); st = MEM32(jf1_inst + 0x24Cu); }
    ours = vs_put_hit; vs_put_hit = 0;
    if (be == e && vs_put_watch == e && now != lt && now - lt < 200u && !ours) {
        dt = now - lt; dx = MEMF(e + 0xF0u) - p[0]; dy = MEMF(e + 0xF4u) - p[1]; d = sqrtf(dx * dx + dy * dy);
        if (d > 3.0f && d > 0.025f * (float)dt) {
            uint32_t c = MEM32(e + 0x494u); int undo, again;
            float wx = MEMF(e + 0xF0u) - want[0], wy = MEMF(e + 0xF4u) - want[1];
            again = rep && want_t && now - want_t < 250u && wx * wx + wy * wy < 1.0f;   /* (SVBWREPEAT) */
            ++n; if (now - t0 > 3000u) { t0 = now; burst = 0; }
            if (again) { if (burst) --burst; }
            else if (++burst >= 3u) off = (now + 5000u) | 1u;
            if (off && (int32_t)(now - off) >= 0) off = 0;
            undo = !off && !again;
            want_t = undo ? now : 0; want[0] = MEMF(e + 0xF0u); want[1] = MEMF(e + 0xF4u);
            if (n <= 40u || n % 25u == 0) tt_dbg("[SVBOSSWARP] t %u boss %08X went %.1f u in %u ms: %.1f %.1f -> %.1f %.1f; slot %u at %u -> %u at %u, state %u, flags %08X: %s (n %u, undone %u)\n",
                now, e, d, dt, p[0], p[1], MEMF(e + 0xF0u), MEMF(e + 0xF4u), ls, lst, sl, st, coop_va_ok(c, 0x240u) ? MEM32(c + 0x58u) : 99u, MEM32(e + 0x49Cu), undo ? "undone" : again ? "the same spot again, left" : "left", n, back + (undo != 0));
            if (undo) { float q[3]; q[0] = p[0]; q[1] = p[1]; q[2] = p[2]; sv_put(e, q); ++back; vs_put_hit = 0; }
        }
    }
    be = vs_put_watch = e; lt = now; ls = sl; lst = st;
    p[0] = MEMF(e + 0xF0u); p[1] = MEMF(e + 0xF4u); p[2] = MEMF(e + 0xF8u);
}
/* (SVBOSSFACE, 2026-12-22) jefes40 bots, Lurtz in wave 9 at 24 fps: 126 s of fight, 22 ways in, 1 reached the hero, no blow landed
 * (the common orcs, at the same 5 u/s, reach him 47 % of the time). Sampled, each swing of his began facing 88-177 degrees off the
 * hero: svaim_frame leaves the boss out and nothing else turned him, and the clip's own step then carried him away. Now, within 9 u
 * with nothing between, he turns to his hero at 7 rad/s while not swinging, and faces him as a swing begins. Not in his roar or
 * stun, not knocked about, not on a way in (svbr_step faces him). Also: a boss put in the same memory as the last one kept the
 * last one's fight (timers, counts); 3 s without a tick is a new fight. TT_VS_OLDSVBOSSFACE=1: as before. Log [SVBOSSFACE] */
static int svbf_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVBOSSFACE") && aim_on(); tt_dbg("[SVBOSSFACE] %s\n", v ? "on: the boss faces his hero" : "off (TT_VS_OLDSVBOSSFACE)"); } return v; }
static void svbf_face(uint32_t e, uint32_t tg, float d, uint32_t dt, uint32_t now, int sw, int edge)
{
    static unsigned n_turn, n_snap; static uint32_t lg; uint32_t st = MEM32(e + 0x408u); float left;
    if (!svbf_on() || d > 9.0f || (st >= 0xDu && st <= 0x14u) || (sw && !edge)) return;
    if (vs_ray(MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u) + 1.5f, MEMF(tg + 0xF0u), MEMF(tg + 0xF4u), MEMF(tg + 0xF8u) + 1.5f) < 0.95f) return;
    if (edge) { aim_turn(e, tg, 1000u, 1000.0f); ++n_snap; }
    else { left = aim_turn(e, tg, dt, 7.0f); if (left > 0.0f) ++n_turn; }
    if (now - lg >= 10000u) { lg = now; tt_dbg("[SVBOSSFACE] t %u boss %08X frames turning %u, faced at the swing %u\n", now, e, n_turn, n_snap); }
}
/* (ORDSTALE, 2026-12-22) c+0x108 is not "swinging": it is the brain's order in waiting (0x53EE0 writes 0x14, 0x53F20 0xA,
 * 0x540B0 9). 0x54450 counts his reaction time (+0x100, from the actor's +0x368) down, gives the order to his graph, and
 * clears it only on a tick that did not renew it (+0x23D); the brain, and our own engage order, renew it all the time. Every
 * reader here took it for a blow and began the man's patience again: in cq_i11 a third of all the duel's frames, two men
 * 1 u apart for 150 s without a blow. Now the order (and in Conquista's duel state 4) counts as a blow for 1.5 s at most from
 * when it came, or while the weapon is live (+0x466) and 1.5 s after. TT_VS_OLDORDSTALE=1: as before. Log [ORDSTALE] every 10 s */
static struct { uint32_t e, seen, t0[2]; } ords_tab[512];
static unsigned ords_stale, ords_true;
static int ords_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDORDSTALE"); tt_dbg("[ORDSTALE] %s\n", v ? "on: an order in waiting is a blow for 1.5 s at most" : "off (TT_VS_OLDORDSTALE)"); } return v; }
#include "versus_svstates.inc"
static int ords_blow(uint32_t e, uint32_t c, int st4, uint32_t now)
{
    uint32_t k = ((e >> 4) * 2654435761u) >> 23, n; static uint32_t lg;
    int raw = MEM32(c + 0x108u) || (st4 && svst_charge(e, MEM32(c + 0x58u))), live = MEM8(e + 0x466u) != 0;
    if (!ords_on()) return raw || live;
    if (now - lg >= 10000u) { lg = now; if (ords_stale) tt_dbg("[ORDSTALE] t %u blows %u, orders in waiting past 1.5 s %u\n", now, ords_true, ords_stale); ords_stale = ords_true = 0; }
    for (n = 0; n < 8u && ords_tab[(k + n) & 511u].e && ords_tab[(k + n) & 511u].e != e; ++n) ;
    k = (k + (n < 8u ? n : 0u)) & 511u;
    if (ords_tab[k].e != e) { memset(&ords_tab[k], 0, sizeof ords_tab[k]); ords_tab[k].e = e; }
    st4 = st4 != 0;
    if (now - ords_tab[k].seen > 1200u) ords_tab[k].t0[0] = ords_tab[k].t0[1] = 0;   /* not asked for a while: it begins now */
    ords_tab[k].seen = now;
    if (live) { ords_tab[k].t0[0] = ords_tab[k].t0[1] = now | 1u; ++ords_true; return 1; }
    if (!raw) { ords_tab[k].t0[st4] = 0; return 0; }
    if (!ords_tab[k].t0[st4]) ords_tab[k].t0[st4] = now | 1u;
    if ((int32_t)(now - ords_tab[k].t0[st4]) < 1500) { ++ords_true; return 1; }
    ++ords_stale; return 0;
}
static void svbl_tick(uint32_t now)
{
    static uint32_t be, la, lt, until, pause, lw, lg; static float ld, pd; static int was;
    static unsigned n_blow, n_lunge, n_in, n_late, n_far, n_blk, n_walk, n_air;
    uint32_t e = sv_boss_e, c, tg = 0, gap, dt; float bd = 1e30f, d; int w, sw, edge, real;
    if (!svbl_on() || !sv_boss_required || !coop_va_ok(e, 0x530u) || !sv_standing(e)) return;
    if (be != e || (now - lt > 3000u && svbf_on())) { be = e; la = now; until = pause = 0; lw = lt = lg = now;   /* (SVBOSSFACE) */
        ld = pd = 1e9f; was = 0;
        n_blow = n_lunge = n_in = n_late = n_far = n_blk = n_walk = n_air = 0;
        tt_dbg("[SVBOSSLIVE] t %u wave %d boss %08X: his fight begins\n", now, sv_wave, e); }
    if (now == lt) return;
    dt = now - lt; if (dt > 100u) dt = 33u; lt = now;
    svbr_pull_frame(e, now, dt);
    sw = MEM8(e + 0x466u) != 0; edge = sw && !was; was = sw;
    if (now - lg >= 10000u) { lg = now;
        tt_dbg("[SVBOSSLIVE] t %u boss %08X blows %u, came in %u: reached him %u, late %u, got away %u, blocked %u; swings at the air %u, chases %u, pulls %u\n",
            now, e, n_blow, n_lunge, n_in, n_late, n_far, n_blk, n_air, n_walk, svbr_pull); }
    for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
        uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, q;
        if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
        if (fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); q = dx * dx + dy * dy;
        if (q < bd) { bd = q; tg = h; } }
    c = MEM32(e + 0x494u);
    if (!tg || jf2_hold || sv50b_hold(e, now) || (MEM32(e + 0x49Cu) & 0x40u) || !coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) { until = 0; return; }
    d = sqrtf(bd); if (!(d == d)) { until = 0; return; }
    real = ords_blow(e, c, 0, now);   /* (ORDSTALE) */
    gap = (int64_t)(int32_t)MEM32(e + 0x2FCu) * 2 <= (int64_t)sv_boss_hp ? 1800u : 2600u;
    if (sv41_diff() == 2) gap = gap * 3u / 4u; else if (sv41_diff() == 0) gap = gap * 5u / 4u;
    gap = sv50b_gap(gap);   /* (SV50BOSS) */
    if (edge && d > 4.5f) ++n_air;
    if (!until) svbf_face(e, tg, d, dt, now, sw, edge);
    if (until) {   /* on his way in */
        if (d <= 3.2f) { until = 0; ++n_in;
            if (!real && jf_boss_can_swing(e)) goto blow;
            la = now; return; }   /* the swing he began on the way */
        {   float st = 5.0f * (float)dt / 1000.0f, own = pd - d; int late = (int32_t)(now - until) >= 0, far = d > 10.0f, ok = 1;
            if (own > 0.0f) st -= own;
            if (!late && !far && st > 0.001f) ok = svbr_step(e, MEMF(tg + 0xF0u), MEMF(tg + 0xF4u), d, st, 2.6f);
            if (late || far || !ok) { if (late) ++n_late; else if (far) ++n_far; else ++n_blk;
                until = 0; pause = (now + 1500u) | 1u; lw = now; ld = d;
                if (!sw) { ia1_forget(c); ia1_chase(c, e, tg, 1, 1u); }
                return; }
            pd = st > 0.001f ? d - st : d; }
        return;
    }
    if (real && d <= 4.5f) { la = now; return; }   /* a swing that can reach: his turn spent */
    if (pause && (int32_t)(now - pause) >= 0) pause = 0;
    if (now - la >= gap && !pause) {
        if (d <= 3.2f && !real && jf_boss_can_swing(e)) goto blow;
        if (d > 3.2f && d <= 9.0f && (edge || (!real && jf_boss_can_swing(e)))) {
            uint32_t in = 0x14u, h = tg;
            until = (now + 400u + (uint32_t)((d - 3.2f) * 200.0f)) | 1u; pd = d; ++n_lunge;
            if (MEM32(c + 0x98u) != tg) tt_gcall(0x00053F20u, c, 1, &h);
            MEM32(c + 0xA0u) = tg;
            if (!edge) { MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
            if (n_lunge <= 20u || n_lunge % 25u == 0)
                tt_dbg("[SVBOSSLIVE] t %u boss %08X comes in from %.1f u%s (n %u)\n", now, e, d, edge ? ", his own swing" : "", n_lunge);
            return;
        }
    }
    if (d > 3.4f && d < 28.0f && !sw) {
        if (ld - d >= 0.8f || d - ld >= 3.0f) { ld = d; lw = now; }
        else if (now - lw >= (d < 14.0f ? 1200u : 2000u)) { ia1_forget(c); ia1_chase(c, e, tg, 1, 1u); lw = now; ld = d; ++n_walk; }
    } else { ld = d; lw = now; }
    return;
blow:
    {   uint32_t in = 0x14u, ty = n_blow & 1u, h = tg;
        if (MEM32(c + 0x98u) != tg) tt_gcall(0x00053F20u, c, 1, &h);
        MEM32(c + 0xA0u) = tg; MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in);
        tt_gcall(0x00080410u, e, 1, &ty); la = now; ++n_blow; sv50b_blow(e, now);
        if (n_blow <= 30u || n_blow % 25u == 0) tt_dbg("[SVBOSSLIVE] t %u boss %08X blow %u at %.1f u on %08X (wave %d)\n", now, e, n_blow, d, tg, sv_wave); }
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
    {   /* (SVBOSSATK, jf4l) the boss fights: the log of jefes7 had "his blows on heroes 0" on all three bosses -- an order to
         * chase every 6 s and the brain's own whim, he walked up and stood. Now, close to his hero (3.4 u) and free (not in his
         * roar, stun or own clip, not swinging), a blow every 1.8 s (1.1 s enraged; 25 % sooner on the hard menu): the graph's
         * attack edge and the forced blow, as the director's orcs -- his native attack slots play his boss clips (JF1), and
         * the brain's attack state gives them their damage. 3.4-14 u, not closer for 1.2 s: a fresh chase. TT_VS_OLDSVBOSSATK=1: as before */
        static uint32_t la, lw, ln; static float ld = 1e9f; static unsigned na, nw; static uint32_t lae;
        uint32_t tg = 0, c0 = MEM32(e + 0x494u); float bd = 1e30f;
        if (lae != e) { lae = e; la = lw = 0; ld = 1e9f; }
        for (w = 0; w < (sv_solo() ? 1 : 2); ++w) {
            uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy, d;
            if (!coop_va_ok(h, 0x500u) || coop_down[w] || vs_fell[w] || (int32_t)MEM32(h + 0x2FCu) <= 0) continue;
            dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); d = dx * dx + dy * dy;
            if (fabsf(MEMF(h + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
            if (d < bd) { bd = d; tg = h; } }
        if (!svbl_on() && !getenv("TT_VS_OLDSVBOSSATK") && tg && coop_va_ok(c0, 0x240u) && MEM32(c0 + 4u) == e && !(MEM32(c0) & 0x68000u)) {
            float d1 = sqrtf(bd); uint32_t gap = sv42_boss_rage ? 1100u : 1800u;
            if (sv41_diff() == 2) gap = gap * 3u / 4u;
            if (MEM32(c0 + 0x108u) || MEM32(c0 + 0x58u) == 4u) la = now;   /* swinging: the gap from its start */
            else if (d1 <= 3.4f && now - la >= gap && jf_boss_can_swing(e)) {
                uint32_t in = 0x14u, ty = na & 1u, h = tg;
                if (MEM32(c0 + 0x98) != tg) tt_gcall(0x00053F20u, c0, 1, &h);
                MEM32(c0 + 0xA0) = tg; tt_gcall(0x00055C70u, c0 + 0x20u, 1, &in);
                tt_gcall(0x00080410u, e, 1, &ty); la = now; na++;
                if (getenv("TT_VS_SVLOG") && (na <= 30u || na % 25u == 0)) tt_dbg("[SVBOSSATK] t %u boss %08X blow %u at %.1f u on %08X (wave %d)\n", now, e, na, d1, tg, sv_wave);
            } else if (!getenv("TT_VS_OLDSVBOSSREACH") && d1 > 3.4f && d1 <= 7.0f && now - la >= gap && !MEM8(e + 0x466u) && jf_boss_can_swing(e)) {
                static uint32_t lt; uint32_t dt = now - lt > 100u ? 16u : now - lt;   /* (SVBOSSREACH) his turn: he closes in */
                static uint32_t lastl;
                if (svbr_step(e, MEMF(tg + 0xF0u), MEMF(tg + 0xF4u), d1, 4.0f * (float)dt / 1000.0f, 3.0f) && now - lastl > 1000u) {
                    ++svbr_lunge; lastl = now;
                    if (getenv("TT_VS_SVLOG") && (svbr_lunge <= 30u || svbr_lunge % 25u == 0))
                        tt_dbg("[SVBOSSREACH] t %u lunge %u: boss %08X closes from %.1f u (pulls %u, blocked %u)\n", now, svbr_lunge, e, d1, svbr_pull, svbr_blk); }
                lt = now; ld = d1; lw = now;
            } else if (d1 > 3.4f && d1 < 14.0f && !MEM8(e + 0x466u)) {
                if (ld - d1 >= 0.8f) { ld = d1; lw = now; }
                else if (now - lw >= 1200u) { ia1_forget(c0); ia1_chase(c0, e, tg, 1, 1u); lw = now; ld = d1; nw++;
                    if (getenv("TT_VS_SVLOG") && (nw <= 20u || nw % 25u == 0)) tt_dbg("[SVBOSSATK] t %u boss %08X walks in from %.1f u (n %u)\n", now, e, d1, nw); }
            }
        }
        (void)ln;
        {   static uint32_t lp; uint32_t dt = now - lp > 100u ? 16u : now - lp; lp = now;   /* (SVBOSSREACH) the hero's swing */
            if (!svbl_on()) svbr_pull_frame(e, now, dt); }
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
/* (SVLURTZ, 2026-12-20) the boss of Amon Hen is Lurtz, not a promoted orc ("los jefes no valen para nada es la misma skin de
 * orco normal... estaria bien que fueran pues villanos", a playtest of jefes7). His placement record (lurtzObj1) is kept at the
 * load (vs_keep_enemy), the ledger parks him hidden like any orc, and only a boss wave without its boss lets him in, off
 * screen, at the far sites; the boss pick waits up to 8 s for him and falls back to the old promotion.
 * TT_VS_OLDSVLURTZ=1: the old promoted orc. */
static int svlz_on(void) { return !getenv("TT_VS_OLDSVLURTZ") && tt_vs_survival() && MEM32(0x1BB2A4u) == 4u && sv26_on(); }
static int svlz_is(uint32_t e) { return e >= 0x10000u && svlz_on() && coop_is_lurtz(e); }
static int svlz_pass(uint32_t e) { return svlz_is(e) && sv50r_lurtz() && sv_boss_required && !sv_boss_e && !sv_over; }
static int svlz_wait(uint32_t now)
{
    int i;
    if (!svlz_on() || !sv50r_lurtz() || !sv_boss_missing || now - sv_boss_missing_t >= 8000u) return 0;
    for (i = 0; i < coop_nchars; i++) if (coop_is_lurtz(coop_chars[i])) return 1;
    return 0;
}
/* (SVW10, 2026-12-21) jefes23's log: of 59 "still passive" orcs within 12 u that went AWAY from the hero,
 * 20 sat in brain state 10. Conquest's CQXW10 found the Uruk graph (28 states) drops its hub 8 to 10 whenever input 6
 * is not held, and 10 has no way back on a walk order; Survival's B25 exit sent input 5 only (10 -> hub 8) and the
 * hub fell straight back to 10 before the 400 ms walk, so the walk was lost. Now input 6 too, as CQXW10's "5,6".
 * TT_VS_OLDSVW10=1: input 5 alone, as before */
static unsigned svw10_n;
static void svw10_hold(uint32_t e, uint32_t c, uint32_t now, float bd, uint32_t hero)
{
    static int on = -1, lg;
    uint32_t g, in6 = 6u, s0;
    if (on < 0) { on = !getenv("TT_VS_OLDSVW10"); if (on) tt_dbg("[SVW10] on: the exit sends input 6 after 5 (Uruk graph)\n"); }
    if (!on || !coop_va_ok(c, 0x100u)) return;
    g = MEM32(c + 0x50u);
    if (!coop_va_ok(g, 0x180u) || MEM32(g + 0x170u) != 28u) return;   /* the Uruk graph only, as CQXW10 */
    s0 = MEM32(c + 0x58u);
    tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); ++svw10_n;
    w10h_note(e, c, NULL, hero, now);   /* (W10HUB) held on the hub and the chase given from it, versus_aim.inc */
    if (lg++ < 40 || (svw10_n % 50u) == 0u) tt_dbg("[SVW10] t %u e %08X state %u -> %u d %.1f (n %u)\n", now, e, s0, MEM32(c + 0x58u), bd, svw10_n);
}
static void svarm_frame(uint32_t e, uint32_t now);   /* (SVBOSSARM) versus_sv_bo2.inc */
static int sv_tail_on(void); static const char *sv_tail_boss_name(void); static void sv_tail_boss(uint32_t now); static void sv_tail_frame(uint32_t now);   /* (SVTAIL1) versus_svtail.inc */
static void jf_boss_frame(uint32_t e, uint32_t now);   /* (JF0) versus_jefes.inc */
static void jf1_tick(uint32_t now);                    /* (JF1) versus_jefes.inc */
static int sv19_promote(uint32_t e);
static int sv19_enter2(uint32_t e, int who, float *p, uint32_t now);   /* (SVBOSSIN2) versus_sv_bo2.inc */
static int sv19_r;
static int svbup_try(uint32_t e);   /* (SVBOSSUP) below, before sv_kill */
static void sv_boss_frame(uint32_t now)
{
    int i;
    jf1_tick(now);   /* (JF1) old bosses: their native set back */
    if (sv_old24() || !sv_boss_required) return;
    i = sv_boss_e ? sv_find(sv_boss_e) : -1;
    if (i >= 0 && !sv_f[i].dead_t && !SV_GONE(sv_boss_e) && (int32_t)MEM32(sv_boss_e + 0x2FC) > 0 && svbup_try(sv_boss_e)) i = sv_find(sv_boss_e);   /* (SVBOSSUP) up again first */
    if (i >= 0 && (sv_f[i].dead_t || SV_GONE(sv_boss_e) || (int32_t)MEM32(sv_boss_e + 0x2FC) <= 0 || (MEM32(sv_boss_e + 0x49C) & 0x40u))) {   /* (B24) any sign of his death */
        int w, who = 0; float bd = 1e9f;
        /* A death without the kill callback: credit the nearest present hero. */
        for (w = 0; w < 2; w++) { uint32_t h = w ? coop_p2 : coop_first_char; float dx, dy;
            if (h < 0x10000u || (w == 1 && sv_solo())) continue;
            dx = MEMF(h + 0xF0) - MEMF(sv_boss_e + 0xF0); dy = MEMF(h + 0xF4) - MEMF(sv_boss_e + 0xF4);
            if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; who = w; } }
        sv_boss_slain(who); return;
    }
    if (i >= 0 && sv_standing(sv_boss_e)) { svbw_tick(sv_boss_e, now); if (!sv50r_own_boss(sv_boss_e)) jf_boss_frame(sv_boss_e, now); svarm_frame(sv_boss_e, now); sv42_boss_tick(now); svbl_tick(now); sv_tail_boss(now); return; }   /* (SVTAIL1) he comes for you; (JF0) probe */
    if (sv_boss_e && getenv("TT_VS_SVLOG")) tt_dbg("[SURV] wave %d boss %08X lost (tracked %d, health %d)\n", sv_wave, sv_boss_e, i >= 0, (int32_t)MEM32(sv_boss_e + 0x2FC));
    sv13g_keep(sv_boss_e);   /* (SV13G) */
    sv_boss_e = 0; sv_boss_announce = 0;
    if (!sv_boss_missing) { sv_boss_missing = 1; sv_boss_missing_t = now; }
    /* Every frame, hence within 2 s as soon as a standing candidate exists. */
    for (i = 0; i < sv_nf; i++) if (sv_standing(sv_f[i].e) && (svlz_is(sv_f[i].e) || (!svlz_wait(now) && sv_variant_ok25(sv_f[i].e)))) {   /* (SVLURTZ) */
        if (!sv50r_boss_ok(sv_f[i].e, now)) continue;   /* (SV50R) */
        if (!sv50r_on() && sv_fix25("TT_VS_SVNOVAR") && !svlz_is(sv_f[i].e) && sv_variant_actor25(sv_f[i].e) != 3) { int j;
            for (j = 0; j < sv_nf; j++) if (sv_standing(sv_f[j].e) && sv_variant_actor25(sv_f[j].e) == 3 && sv_variant_ok25(sv_f[j].e)) break;
            if (j < sv_nf) continue;
        }
        if (sv26_on() && !getenv("TT_VS_OLDSVBOSSIN") && !svlz_is(sv_f[i].e) && !sv50r_on()) {   /* (SV50R) the table's boss was let in off sight already */
            int r19 = sv19_promote(sv_f[i].e);   /* 1 set down hidden, 0 no site yet, -1 (SVBOSSIN2) in sight or fighting */
            if (r19 <= 0) {   /* (SVBOSSIN2, Claude 19) no endless wait and no orc in sight carried off: see versus_sv_bo2.inc */
                if (getenv("TT_VS_OLDSVBOSSIN2") || now - sv_boss_missing_t < (svlz_on() ? 12000u : 4000u)) {
                    if (r19 < 0) continue;
                    return;
                }
                tt_dbg("[SVBOSSIN2] in place %08X after %u ms (%s)\n", sv_f[i].e, now - sv_boss_missing_t,
                    r19 < 0 ? "in sight or in combat" : "no hidden site");
            }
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
        if (svlz_is(sv_boss_e) && getenv("TT_VS_SVLOG")) tt_dbg("[SVLURTZ] wave %d: Lurtz %08X is the boss, health %d\n", sv_wave, sv_boss_e, sv_boss_hp);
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
        { if (sv_tail_on()) { char t9[64]; snprintf(t9, sizeof t9, tt_mode_text("BOSS: %s", "JEFE: %s"), sv_tail_boss_name()); sv_say_ev(t9, 0); }   /* (SVTAIL1) one name per boss */
          else sv_say_ev(sv_evil() ? tt_mode_text("BOSS: ELF LORD", "JEFE: SENOR ELFO") : tt_mode_text("BOSS: URUK CAPTAIN", "JEFE: CAPITAN URUK"), 0); }
    } else if (sv_zones() && (sv_zone_pending & 1)) {
        sv_zone_pending &= ~1; sv_say_ev(sv10p("NEW GROUND: THE RIVER PATH", "NUEVO TERRENO: EL CAMINO DEL RIO"), 1);   /* (F10P) */
    } else if (sv_zones() && (sv_zone_pending & 2)) {
        sv_zone_pending &= ~2; sv_say_ev(sv10p("NEW GROUND: LURTZ'S RUINS - THE BRIDGE IS OPEN", "NUEVO TERRENO: RUINAS DE LURTZ - PUENTE ABIERTO"), 1);   /* (F10P) */
    }
}
static uint32_t sv_wave_t0,sv19_pause_start,sv19_pause_ms;
static int32_t sv19_hp[2];
static int sv19_ghost(uint32_t e);
static void sv19_react(uint32_t e,uint32_t c,uint32_t want,uint32_t now);
static int32_t svbo2_cap(uint32_t v);   /* (SVBOSSUP) versus_sv_bo2.inc */
static int svbup_try(uint32_t e)
{
    if ((MEM32(e + 0x49Cu) & 0x40u) && !getenv("TT_VS_OLDSVBOSSUP")) {   /* (SVBOSSUP, J35 2026-12-21) the game's own finisher
        * kills him outright, his health untouched (the flag +0x49C 0x40 with health left): J35 bots, Westfold, the Uruk
        * captain "slain" in 14 s at 445 of 620, in 17 s at 290, in 3 s at 527 (Legolas), each a few hundred ms after a combo
        * blow (kind 8/9) capped to 62; the cap and SVBOSSARM only hold the blow's damage. He gets up where he lies with a
        * cap off, three times a boss at most (then the finisher stands). TT_VS_OLDSVBOSSUP=1: as before. Log [SVBOSSUP] */
        static uint32_t up_e; static int up_n;
        int32_t h = (int32_t)MEM32(e + 0x2FCu), cap = svbo2_cap(e);
        if (up_e != e) { up_e = e; up_n = 0; }
        if (h - cap > 0 && up_n < 3) {
            uint32_t zero = 0; int k;
            ++up_n;
            tt_foe_revive(e, h - cap); tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
            MEM8(e + 0x3B8u) = 0; MEM32(e + 0x110u) |= 0x9000u;
            k = sv_find(e); if (k >= 0) { sv_f[k].last_hp = h - cap; sv_f[k].dead_t = 0; }
            tt_dbg("[SVBOSSUP] wave %d: boss %08X felled by a finisher at %d of %d: up again at %d (%d of 3)\n",
                sv_wave, e, h, sv_boss_hp, h - cap, up_n);
            return 1;
        }
    }
    return 0;
}
static void sv_kill(uint32_t e, int who)   /* (the slain tracker) an orc slain: whose, the kill counted */
{
    int i = sv_find(e), el = i >= 0 && sv_f[i].elite, boss = !sv_old24() && sv_boss_required && sv_boss_e && e == sv_boss_e;   /* (B24) known before his state is cleared */
    if (!sv_on() || vs_state != 0 || sv_over) return;
    if (boss && svbup_try(e)) return;   /* (SVBOSSUP) */
    int ghost=sv26_on() && !getenv("TT_VS_OLDSVGHOSTKILL") && sv19_ghost(e);
    if (sv26_on() && !sv26_credit(e)) return;
    svss_death(e); sv50r_killed(e);   /* (SPAWNSCORE) (SV50R) */
    if (sv_event_enabled25(SVM_HUNT) && sv_event25 == SVM_HUNT) { int j; for (j = 0; j < 3; j++) if (sv_hunt_group25[j] == e) sv_hunt_dead25 |= 1u << j; }
    if (who < 0) { float bd = 1e9f; int j; for (j = 0; j < 2; j++) { uint32_t h = j ? coop_p2 : coop_first_char; float dx = MEMF(e + 0xF0) - MEMF(h + 0xF0), dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (dx * dx + dy * dy < bd) { bd = dx * dx + dy * dy; who = j; } } }
    who &= 1;
    if (sv_solo() && !getenv("TT_VS_OLDF8A")) who = 0;   /* (F8A) alone: every kill is P1's */
    if (!sv_old24() && !sv_noloot()) {
        if (sv_double_until && (int32_t)(coop_now() - sv_double_until) >= 0) sv_loot_end(0);
        if (!ghost && sv_kills < sv_need) sv_kills++;
        if (!sv26_on() && sv_double_until && sv_kills < sv_need) { sv_kills++; sv_double_extra++; }
    } else if (!ghost) sv_kills++;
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
    svbm_kill(e);   /* (SVBOMB) */
    sv10d_kill(e, who);   /* (F10D) */
    sv10e_kill(e, who);   /* (F10E; F10F: where it fell) */
    sv10l_kill(e, who);   /* (F10L) */
    sv10o_kill(e, who);   /* (F10O) */
    sv10v_kill(who);   /* (F10V) */
    sv11c_kill(e, who);   /* (F11C) the bow */
    sv11e_note(e, who, coop_now());   /* (F11E) the sweep */
    sv41_award((el ? 250u : 100u) + (boss ? 500u : 0u), boss ? "boss_kill" : el ? "elite" : "kill");
    if (!ghost) { int pp = sv_wave - sv_base; double pay; if (pp < 1) pp = 1;   /* (SVPAY) */
        pay = boss ? 500.0 : el ? 150.0 : 50.0 + 5.0 * (double)(pp - 1); if (!boss && !el && pay > 120.0) pay = 120.0;
        svpay_give(pay, boss ? "boss" : el ? "elite" : "kill"); }
    if (boss) sv41_boss_bonus = 1;
    if (!sv_old24() && i >= 0) sv_f[i].last_hp = 0;
    if (i >= 0) { sv_f[i].dead_t = coop_now() | 1u; if (el) { sv_elk[who]++; sv_f[i].elite = 0; } }
    if (++sv_streak[who] > sv_bstreak[who]) sv_bstreak[who] = sv_streak[who];
    if (svpace_on() ? svpace_p() >= 3 && sv_streak[who] % 10 == 0 : sv_streak[who] % 8 == 0) { char t[40]; sv_heal(who, 25);   /* (SVPACE) from the 3rd wave, each 10; said once a wave */ if (sv_solo() && !getenv("TT_VS_OLDF9Q")) snprintf(t, sizeof t, tt_mode_text("%d KILLS IN A ROW! HEALTH", "RACHA DE %d BAJAS! CURACION"), sv_streak[who]);   /* (F9Q) */
        else snprintf(t, sizeof t, tt_mode_text("P%d: %d KILLS IN A ROW! HEALTH", "P%d: RACHA DE %d BAJAS! CURACION"), who + 1, sv_streak[who]); if (svpace_once(0)) sv_msg(t, 1800u); }
    if (sv_boon == SVB_LEECH) sv_heal(who, 6);
    if (svpr_tab[svpr_k()].heal) sv_heal(who, svpr_tab[svpr_k()].heal);   /* (SVPROF) */
    if (!sv_old24() && !sv_noup() && sv_up[who][SVU_LEECH]) sv_heal(who, 3 * sv_up[who][SVU_LEECH]);   /* (B24) LIFE LEECH: 3 % of his health a kill per stack */
    if (el && !getenv("TT_VS_OLDSV12C")) { static uint32_t lt12c; char t[48]; uint32_t n12 = coop_now();   /* (SV12C) the reward said, once in 10 s */
        if ((!lt12c || n12 - lt12c >= 10000u) && svpace_once(1)) { lt12c = n12 | 1u;   /* (SVPACE) once a wave */
            if (sv_solo()) snprintf(t, sizeof t, "%s", tt_mode_text("ELITE: +HEALTH +ARROWS", "ELITE: +VIDA +FLECHAS"));
            else snprintf(t, sizeof t, tt_mode_text("P%d ELITE: +HEALTH +ARROWS", "P%d ELITE: +VIDA +FLECHAS"), who + 1);
            sv_msg(t, 1500u); }
        sv_heal(who, 30); sv_ammo(who, 20); }
    else if (el) { char t[40]; if (sv_solo() && !getenv("TT_VS_OLDF9Q")) snprintf(t, sizeof t, "%s", tt_mode_text("ELITE SLAIN!", "ELITE ABATIDO!"));   /* (F9Q) */
        else snprintf(t, sizeof t, tt_mode_text("P%d SLEW THE ELITE!", "P%d HA VENCIDO AL ELITE!"), who + 1); sv_msg(t, 1500u); sv_heal(who, 30); sv_ammo(who, 20); }
    if (!sv_old24() && !sv_noloot()) { sv9_from = e; sv_loot(who, el); sv9_from = 0; }   /* (F9A) where it falls */
    else sv_drop(who, el && sv_mod == SVM_HUNT);
    if (!ghost) if (getenv("TT_VS_SVLOG") || sv_kills <= 3 || sv_kills == sv_need) tt_dbg("[SURV] wave %d: kill %d of %d (P%d, %s)\n", sv_wave, sv_kills, sv_need, who + 1, el ? "an elite" : "an orc");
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
        if (!getenv("TT_VS_OLDSV12B") && sv_wave - sv_base >= (svpace_on() ? 3 : 2) && !sv_boon   /* (SVPACE) from the 3rd wave; a plain wave: one in two */
            && (sv12b_boss_wave(sv_wave) || (sv_mod == SVM_PLAIN && (!svpace_on() || sv_rand() % 100u < 50u))))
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
            /* (SVLEN, 2026-12-22) past wave 10 +2 orcs a wave (was +6): wave 30 had 126 alone, 30 waves over 3 h; health and
             * blows keep climbing. TT_VS_OLDSVLEN=1: as before. Log [SVLEN] */
            sv_need = wave <= 10 ? 6 + 4 * wave : 46 + (svhd_on() || getenv("TT_VS_OLDSVLEN") ? 6 : 2) * (wave - 10);
            if (wave > 10 && !svhd_on()) tt_dbg("[SVLEN] wave %d: base %d orcs (was %d)\n", wave, sv_need, 46 + 6 * (wave - 10));
            if (!getenv("TT_VS_OLDF4I") && !sv44_play()) sv_need += 2;   /* (F4I) 8 + 4R: rounds 1-4 a little longer */
            if (sv_mod == SVM_HORDE) sv_need = sv_need * 5 / 4; else if (sv_mod == SVM_BRUTES) sv_need = sv_need * 4 / 5; else if (sv_mod == SVM_CAPTAINS) sv_need = sv_need * 7 / 10;
            if (sv_solo() && !(svhd_on() && wave >= 6)) sv_need = (sv_need * (svhd_on() ? 14 + wave : 15) + 19) / 20;   /* (SVHARD) 3/4 in wave 1, 19/20 in wave 5 */
            sv_need = (int)((float)sv_need * svpr_tab[svpr_k()].need + 0.5f);   /* (SVPROF) */
            if (sv_need < 6) sv_need = 6;
            if (svhd_on()) tt_dbg("[SVHARD] wave %d: %d orcs, turns %d at once, blow budget cut x%.1f at most\n", wave, sv_need, wave > 11 ? 14 : 2 + wave > 3 ? 2 + wave : 3, wave > 5 ? 1.0f : 0.5f + 0.1f * (float)(wave - 1));
        }
        else if (getenv("TT_VS_SV26K") || !sv41_on("TT_VS_SVNOCURVE"))
            sv_need = sv26_option26("TT_VS_SV26K", 10, 1, 100000) * wave;
        else sv_need = wave <= 10 ? 6 + 4 * wave : 46 + 6 * (wave - 10);
    }
    sv50r_pick_wave();   /* (SV50R) */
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
    if (!vs_strip_on() && sv_on() && kind >= 0 && kind <= 2) c6v_event(kind == 0 ? C6V_WAVE : kind == 1 ? C6V_BOSS : C6V_CLEAR, sv_evil());   /* (C6V) a voice after the horn */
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
            uint32_t alert[4] = { h, 0x42C80000u, getenv("TT_VS_OLDSVAM3") ? 1u : 3u, 0x41200000u };   /* (SVAM3) mode 3 = attack, as the campaign's 0xC6010 */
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
static int sv19_hud(void)
{
    static int enabled=-1;
    if (enabled<0) enabled=!getenv("TT_VS_OLDSVHUD2") && !getenv("TT_VS_SVOLDHUD");
    return enabled;
}
static int sv19_intro, sv19_phase;
static char sv19_title[96];
static int sv_tail_bar_on(void);
static int sv19_bar(void)
{
    return sv19_hud() && sv_tail_bar_on() && vs_state==0 && !sv_over && sv_boss_required
        && sv_boss_e && coop_va_ok(sv_boss_e,0x530u) && sv_standing(sv_boss_e);
}
static void sv19_shop(uint32_t tmpl);
static int sv19_shop_panel(void)
{
    extern int tt_split_marks_views(void);
    return sv19_hud() && !tt_split_marks_views();
}
static void sv19_phase_log(int phase)
{
    if (phase==sv19_phase) return;
    sv19_phase=phase;
    tt_dbg("[SVHUD2] bar 18 shop 420 390 phase %d wave %d state %d\n",phase,sv_wave,vs_state);
}
static void sv8e_hint(void)   /* (F8E) after "WAVE N: KIND", what the kind does */
{
    static const char *const es[8] = { NULL, "HORDA: MAS ORCOS, MAS DEBILES", "BRUTOS: MENOS ORCOS, MAS DUROS",
        "FURIA: PEGAN MAS FUERTE", "EMBOSCADA: LLEGAN EN TROMBA", "CAZA: ELITES (MARCO DORADO) = 250 PTS", NULL, NULL };
    static const char *const en[8] = { NULL, "HORDE: MORE ORCS, WEAKER", "BRUTES: FEWER ORCS, TOUGHER",
        "FURY: THEY HIT HARDER", "AMBUSH: THEY POUR IN", "HUNT: ELITES (GOLD FRAME) = 250 PTS", NULL, NULL };
    if (sv19_intro) return; /* defer the hint until the first title is posted */
    if (!svpr_told && svpr_k()) {   /* (SVPROF) said once, before what the wave itself brings */
        svpr_told = 1;
        vs_notice_post(sv10p(svpr_say_en[svpr_k()], svpr_say_es[svpr_k()]), 3200u, 0, F8J_COL(0xFFFFB0E0u), 0);
    }
    if (!getenv("TT_VS_OLDSV13A") && sv_on() && sv_boon > SVB_NONE && sv_boon <= SVB_WEAK && (sv_mod <= SVM_PLAIN || sv_mod >= 8 || !es[sv_mod])) {
        /* (SV13A) the boon said once, plainly, after the wave's title; its short name stays on the wave's line */
        vs_notice_post(sv10p(sv_boon_says[sv_boon], sv_boon_says_es[sv_boon]), 2600u, 0, F8J_COL(0xFF40FF80u), 0);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13A] boon said wave %d: %s\n", sv_wave, sv_boon_name[sv_boon]);
        return;
    }
    if (getenv("TT_VS_OLDF8E") || !sv_on() || sv_mod <= SVM_PLAIN || sv_mod >= 8 || !es[sv_mod]) return;
    vs_notice_post(tt_mode_text(en[sv_mod], es[sv_mod]), 2600u, 0, F8J_COL(0xFF40D0FFu), 0);   /* (F8J) yellow, ABGR */
}
/* sv_draw runs during the countdown, before sv_frame is available. The host
 * posts its long introduction after sv8e_hint. Never queue it ahead of 3-2-1. */
static void sv19_intro_draw(void)
{
    uint32_t now=coop_now();
    if (!sv19_intro || vs_round!=1 || !sv19_hud() || getenv("TT_VS_NOINTRO")) return;
    if (vs_state==3) {
        uint32_t elapsed=now-vs_t, k=elapsed/1000u;
        char digit[2]={0,0};
        const char *want=tt_mode_text("SURVIVAL","SUPERVIVENCIA");
        unsigned i,j=0;
        for (i=0;i<vs_notice_count;i++) {
            const char *t=vs_notices[i].text;
            if (strstr(t,"SURVIVAL |") || strstr(t,"SUPERVIVENCIA |") ||
                (t[0]>='1' && t[0]<='3' && !t[1])) continue;
            vs_notices[j++]=vs_notices[i];
        }
        vs_notice_count=j;
        if (k>3) return;
        if (k) { digit[0]=(char)('4'-k); want=digit; }
        if (strcmp(vs_text,want) || !vs_notice_live) {
            struct vs_notice item={0};
            snprintf(item.text,sizeof item.text,"%s",want);
            item.duration=1000u-elapsed%1000u; item.posted=now; item.color=0xFF80D080u;
            vs_notice_live=1; vs_notice_start(&item,now);
        }
        vs_banner_until=vs_t+(k+1u)*1000u;
        sv19_phase_log((int)k);
    } else if (vs_state==0) {
        struct vs_notice item={0};
        unsigned i,j=0;
        sv19_intro=0;
        /* If loading skipped every countdown draw, discard only stale intro items. */
        for (i=0;i<vs_notice_count;i++) {
            const char *t=vs_notices[i].text;
            if ((t[0]>='1' && t[0]<='3' && !t[1]) || strstr(t,"SUPERVIVENCIA |") ||
                strstr(t,"SURVIVAL |") || !strcmp(t,"A LUCHAR!") || !strcmp(t,"FIGHT!")) continue;
            vs_notices[j++]=vs_notices[i];
        }
        vs_notice_count=j;
        snprintf(item.text,sizeof item.text,"%.*s",(int)sizeof(item.text)-1,sv19_title);
        item.duration=1600u; item.posted=now; item.color=0xFF80D080u;
        vs_notice_end(now,"wave"); vs_notice_live=1; vs_notice_start(&item,now);
        sv19_phase_log(4); sv8e_hint();
    }
}
static void sv_wave_start(char *t, size_t n)   /* (vs_round_start) the next wave: its text in t */
{
    int i, w;
    int sv26_new26 = vs_round <= 1 || sv_over;
    if (sv26_new26) vs_strip_level(coop_now(),1);
    if (vs_round <= 1 || sv_over) {   /* a new game (vs_round: 1 the first) */
        sv_base = getenv("TT_VS_SVWAVE") ? atoi(getenv("TT_VS_SVWAVE")) - 1 : tt_vs_sv_start() - 1; if (sv_base < 0) sv_base = 0;   /* (B20: the menu's first wave) */
        memset(sv_pk, 0, sizeof sv_pk); memset(sv_elk, 0, sizeof sv_elk); memset(sv_revs, 0, sizeof sv_revs); memset(sv_bstreak, 0, sizeof sv_bstreak); sv_over = 0; sv_lastmod = -1; sv_best = 0;
        memset(sv9c_bcombo, 0, sizeof sv9c_bcombo); sv9c_trials = 0; sv9c_boxes = 0;   /* (F9C) */
        sv9d_sharp = 0; sv9d_carriers = 0; sv9d_car = 0;   /* (F9D) */
        sv9e_n = 0; sv9e_last = -100; sv9e_done = 0; sv9e_gone = 0;   /* (F9E) */
        sv9f_told = 0; sv9f_slain = 0;   /* (F9F) */
        svcl_told = 0;   /* (SVCLASS) */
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
    if (!getenv("TT_VS_OLDSVGHOSTKILL")) {
        sv_wave_t0=coop_now();
        sv19_pause_ms=!sv26_new26 && sv19_pause_start ? sv_wave_t0-sv19_pause_start : 0;
        sv19_pause_start=0;
        tt_dbg("[SVGHOSTKILL] wave %d start %u pause_ms %u\n",vs_round+sv_base,sv_wave_t0,sv19_pause_ms);
    }
    sv_wave = vs_round + sv_base; /* (a restarted wave: the same again) */ sv_kills = 0; sv_wrath_until = 0; memset(sv_streak, 0, sizeof sv_streak); memset(sv_rev_t, 0, sizeof sv_rev_t);
    svvar_wave_start();   /* (SVVAR) reset the role schedule before setting wave health */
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
    svpr_wave(sv26_new26);   /* (SVPROF) before the wave is sized */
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
    if (!sv_old23() && !getenv("TT_VS_SVEVT")) sv_ev_next = sv_wave < 3 || (sv50r_on() && sv_boss_required) || sv_rand() % 100u >= 50u ? 0u : (coop_now() + 30000u + sv_rand() % 20000u) | 1u;   /* (B23) */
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
        if ((int32_t)MEM32(e + 0x2FC) > 0 && !(MEM32(e + 0x49C) & 0x40u)) { int32_t h; svvar_life(e, 0); h = sv_hp_for(i); MEM32(e + 0x300) = (uint32_t)h; MEM32(e + 0x2FC) = (uint32_t)h; svvar_admitted(e); } }
    for (w = 0; w < 2; w++) {
        sv_ammo(w, sv_boon == SVB_QUIVER ? 40 : 20);
        if (!sv_old24() && !sv_noup()) sv_ammo_add(w, 10 * sv_up[w][SVU_ARCHER]); }
    if (!sv_old24()) for (i = 0; i < sv_nf; i++) sv_f[i].last_hp = sv_standing(sv_f[i].e) ? (int32_t)MEM32(sv_f[i].e + 0x2FC) : 0;
    if (!sv_old24()) sv_boss_frame(coop_now());
    sv_event_begin25(coop_now());
    sv_sfx25(0);
    if (sv_mod) snprintf(t, n, "WAVE %d: %s", sv_wave, sv_mod_name[sv_mod]); else snprintf(t, n, "WAVE %d", sv_wave);
    if (!sv26_new26 && !getenv("TT_VS_OLDSVNOFULLHP") && getenv("TT_VS_SVNOFULLHP") && atoi(getenv("TT_VS_SVNOFULLHP"))==1) {
        for (w=0;w<(sv_solo()?1:2);++w) {
            uint32_t h=w?coop_p2:coop_first_char;
            if (sv19_hp[w]>0 && coop_va_ok(h,0x500u) && (int32_t)MEM32(h+0x300u)>0) {
                if (sv19_hp[w]<(int32_t)MEM32(h+0x300u)) MEM32(h+0x2FCu)=(uint32_t)sv19_hp[w];
                tt_dbg("[SVNOFULLHP] wave %d P%d hp %d\n",sv_wave,w+1,(int)MEM32(h+0x2FCu));
            }
        }
    }
    memset(sv19_hp,0,sizeof sv19_hp);
    sv41_begin(sv26_new26);
    sv50r_begin();   /* (SV50EYE) */
    if (sv41_on("TT_VS_SVNOWARN")) {
        static const char *const names[8] = { "ASALTO", "HORDA", "BRUTOS", "FURIA", "EMBOSCADA", "CAZA", "CAPITANES", "RESISTENCIA" };
        static const char *const names_en[8] = { "ASSAULT", "HORDE", "BRUTES", "FURY", "AMBUSH", "HUNT", "CAPTAINS", "ENDURANCE" };
        const char *boss_off = getenv("TT_VS_SVNOBOSS");
        int type = sv_mod >= 0 && sv_mod < 8 ? sv_mod : 0;
        snprintf(t, n, tt_mode_text("WAVE %d: %s", "OLEADA %d: %s"), sv_wave, tt_mode_text(names_en[type], names[type]));
        if (sv50r_title()) snprintf(t, n, tt_mode_text("WAVE %d: %s", "OLEADA %d: %s"), sv_wave, sv50r_title());   /* (SV50R) who comes */
        if (!sv_old24() && sv12b_boss_wave(sv_wave + 1) && !(boss_off && atoi(boss_off) == 1)) {   /* (SV12B) */
            snprintf(t, n, tt_mode_text("WAVE %d: %s | NEXT: BOSS", "OLEADA %d: %s | PROXIMA: JEFE"), sv_wave, tt_mode_text(names_en[type], names[type]));
            if (sv50r_title()) snprintf(t, n, tt_mode_text("WAVE %d: %s | NEXT: BOSS", "OLEADA %d: %s | PROXIMA: JEFE"), sv_wave, sv50r_title());   /* (SV50R) */
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV41] warning boss_next wave %d next %d\n", sv_wave, sv_wave + 1);
        }
        if (!getenv("TT_VS_OLDSV13B") && !sv_old24() && sv_boss_required && sv42_boss_on()) {   /* (SV13B) a boss wave says so, not "CAPITANES" */
            snprintf(t, n, tt_mode_text("WAVE %d: BOSS %s", "OLEADA %d: JEFE %s"), sv_wave, sv42_boss_name());
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SV13B] boss wave %d title %s\n", sv_wave, sv42_boss_name());
        }
    }
    sv19_intro=sv19_hud() && vs_round==1 && !getenv("TT_VS_NOINTRO");
    if (sv19_hud()) { sv19_phase=-1; sv19_phase_log(sv19_intro?0:4); }
    if (sv19_intro) {
        snprintf(sv19_title,sizeof sv19_title,"%s",t);
        snprintf(t,n,"%s",tt_mode_text("SURVIVAL","SUPERVIVENCIA"));
        vs_notice_reset();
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
    if (!sv19_bar() && !getenv("TT_VS_OLDSV13A") && pct >= 0 && sv_boss_e && sv_standing(sv_boss_e))
        snprintf(t, n, tt_mode_text("WAVE %d - BOSS %s %d%%%s", "OLEADA %d - JEFE %s %d%%%s"), sv_wave, sv42_boss_name(), pct,
            sv42_boss_rage ? tt_mode_text(" ENRAGED", " FURIOSO") : "");
    else if (!getenv("TT_VS_OLDSV13A") && sv_boon > SVB_NONE && sv_boon <= SVB_WEAK)
        snprintf(t, n, tt_mode_text("WAVE %d - %d LEFT - %s", "OLEADA %d - QUEDAN %d - %s"), sv_wave, left,
            sv10p(sv_boon_short[sv_boon], sv_boon_short_es[sv_boon]));
    else if (svpr_k())   /* (SVPROF) */
        snprintf(t, n, tt_mode_text("WAVE %d - %d LEFT - %s", "OLEADA %d - QUEDAN %d - %s"), sv_wave, left, sv10p(svpr_en[svpr_k()], svpr_es[svpr_k()]));
    else snprintf(t, n, tt_mode_text("WAVE %d - %d LEFT", "OLEADA %d - QUEDAN %d"), sv_wave, left);
}

static int svshop2_on(void); static int sv30_menu; static uint32_t svshop2_buy_t;   /* (SVSHOP2) defined with the shop, below */
static int svshop3_panel(void); static void svshop3_draw(uint32_t tmpl);   /* (SVSHOP3, jefes25) the shop's panel, below */
static void sv41_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el, notice; char text[96];
    if (sv_on() && sv19_hud()) {
        sv19_intro_draw();
        sv_fin7_low=sv19_bar()?58:0;
        if (sv19_intro && vs_state==3 && coop_now()-vs_t>=1000u) return;
    }
    sv30_gate_draw(tmpl);
    svh5_low = 0;
    if (svh5_use() && vs_state != 2 && !tt_vs_results_shown() && coop_va_ok(tmpl, 0xDCu)) {   /* (SVHUD5) */
        svh5_block();
        if (!sv30_menu) svh5_low = svh5_panel(tmpl);
    }
    if (!getenv("TT_VS_SVOLDHUD") && sv_on() && vs_state != 2 && !tt_vs_results_shown()
        && coop_va_ok(tmpl, 0xDCu)) {
        static uint32_t compact;
        char wave_status[80];
        const char *message = vs_notice_live && vs_text[0] && (int32_t)(coop_now() - vs_banner_until) < 0 ? vs_text : NULL;
        if (sv19_hud() && !getenv("TT_VS_NOINTRO") && message && message[0]>='1' && message[0]<='9' && !message[1]) message=NULL;
        if (message && svshop2_on() && sv30_menu && !(svshop2_buy_t && coop_now() - svshop2_buy_t < 1500u)) message = NULL;   /* (SVSHOP2) a notice hid the open shop */
        if (message && svshop3_panel()) message = NULL;   /* (SVSHOP3) the buy's answer is in the panel's foot */
        const char *status = message ? message : svh5_use() && (!sv30_menu || svshop3_panel()) ? NULL : sv30_banner();   /* (SVHUD5) the panel has the wave's line */
        if (status && status[0] >= '1' && status[0] <= '9' && !status[1]) status = NULL;
        if (!status && sv_wave > 0 && !svh5_use()) {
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
                if (sv19_hud() && !message) {
                    if (sv19_bar() && y<62) y=sv_solo()?62:84;
                    if (!sv_solo() && y<84) y=84;
                    sv_fin7_low=y+tall;
                }
                if (message && svh5_use()) {   /* (SVHUD5) framed, as wide as its words */
                    int nw = svh5_tw(status) + 40;   /* to the right of the quiver (x 178): what does not fit there goes in two lines */
                    if (tall == 40 && nw > 446) { int n5 = (int)strlen(status), k5, cut5 = -1;
                        for (k5 = 1; k5 < n5 - 1; k5++) if (status[k5] == ' ' && (cut5 < 0 || abs(2 * k5 - n5) < abs(2 * cut5 - n5))) cut5 = k5;
                        if (cut5 > 0) { snprintf(l1, sizeof l1, "%.*s", cut5, status); snprintf(l2, sizeof l2, "%s", status + cut5 + 1); tall = 72; } }
                    if (tall == 72) { int w1 = svh5_tw(l1), w2 = svh5_tw(l2); nw = (w1 > w2 ? w1 : w2) + 40; y = 320; }
                    if (nw > 620) nw = 620;
                    x = 320 - nw / 2; if (x < 184) x = nw > 446 ? 630 - nw : 184; width = nw;
                    svh5_notice(x, y, width, tall);
                }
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
    if (svh5_low) sv_fin7_low = svh5_low;   /* (SVHUD5) low health and the challenge go under the panel */
    if (sv_on() && !tt_vs_results_shown() && coop_va_ok(tmpl, 0xDCu)
        && sv44_notice_text[0] && (int32_t)(coop_now() - sv44_notice_until) < 0) {
        if (!notice) notice = xbox_ContiguousAlloc(0xDCu, 16u);
        if (notice) {
            static uint32_t notice2; int n4 = (int)strlen(sv44_notice_text);
            coop_el_copy(notice, tmpl); MEM32(notice + 8) = 150u; MEM32(notice + 0xC) = svh5_bar_on() ? 388u : 430u;   /* (SVHUD5) over the boss's bar */
            MEM32(notice + 0x10) = 340u; MEM32(notice + 0x14) = 32u; MEM32(notice + 0x20) = 0xFF40E0FFu;
            if (!getenv("TT_VS_OLDSVNOTEW") && n4 * 10 + 20 <= 300) {   /* (SVNOTEW) bots L8: the 340-wide box ran over P1's arrows
                * with a short line ("P1 REANIMADO POR P2"): as wide as its text, centred */
                MEM32(notice + 0x10) = (uint32_t)(n4 * 10 + 20); MEM32(notice + 8) = (uint32_t)(320 - (n4 * 10 + 20) / 2); }
            if (!getenv("TT_VS_OLDFIN4") && n4 * 10 + 6 > 300 && (notice2 || (notice2 = xbox_ContiguousAlloc(0xDCu, 16u)))) {
                /* (FIN4) a long notice ran over the arrows: two lines between the corner gauges (x 170..470) */
                char a4[96], b4[96]; int k, cut = -1;
                for (k = 1; k < n4 - 1; k++) if (sv44_notice_text[k] == ' ' && (cut < 0 || abs(k - n4 / 2) < abs(cut - n4 / 2))) cut = k;
                if (cut > 0 && cut < 95 && n4 - cut < 95) {
                    snprintf(a4, sizeof a4, "%.*s", cut, sv44_notice_text); snprintf(b4, sizeof b4, "%s", sv44_notice_text + cut + 1);
                    MEM32(notice + 8) = 170u; MEM32(notice + 0xC) = svh5_bar_on() ? 360u : 404u; MEM32(notice + 0x10) = 300u;
                    coop_el_copy(notice2, notice); MEM32(notice2 + 0xC) = svh5_bar_on() ? 388u : 432u;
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
                if (sv19_hud()) {
                    int ly=sv_fin7_low+4;
                    if (ly<84) ly=84;
                    MEM32(low+8)=(ly+28>170 && (getenv("TT_VS_SVDEBUG") || getenv("TT_VS_CQDEBUG")))?144u:154u; MEM32(low+0xC)=(uint32_t)ly;
                }
                MEM32(low + 0x10) = 332u; MEM32(low + 0x14) = 28u; MEM32(low + 0x20) = F8J_COL(0xFF3030FFu);   /* (F8J) red, ABGR */
                coop_el_text(low, lt); MEM8(low + 0x24) = 1; coop_el_draw(low);
            }
        }
    }
    if (sv_on()) svshop3_draw(tmpl);   /* (SVSHOP3) */
    if (sv_on() && sv19_shop_panel()) sv19_shop(tmpl);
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
static void sv_tail_draw(uint32_t tmpl);   /* (SVTAIL1/BOSSBAR) */
static void svdbg_draw(uint32_t tmpl); static void svdbg_hit(uint32_t victim, int32_t hb);   /* (SVDBG) versus_svtail.inc */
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
    svbm_draw(tmpl);   /* (SVBOMB) */
    sv10a_draw(tmpl);   /* (F10A) the beacon */
    sv10j_draw(tmpl);   /* (F10J) the ballista */
    sv10l_draw(tmpl);   /* (F10L) the horn blower */
    sv10n_draw(tmpl);   /* (F10N) the volleys */
    sv10o_draw(tmpl);   /* (F10O) the shaman */
    sv10d_draw(tmpl);   /* (F10D) the nemesis */
    sv10e_draw(tmpl);   /* (F10E) the challenge */
    sv9z_draw(tmpl);   /* (F9Z) where the blow came from */
    sv_tail_draw(tmpl);   /* (BOSSBAR) the boss's name and health at the top */
    svdbg_draw(tmpl);   /* (SVDBG) TT_VS_SVDEBUG=1: the test lines, bottom right */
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
#include "versus_svtail.inc"   /* (SVTAIL1, BOSSBAR) */
#include "versus_sv_bo2.inc"   /* (SVBO2) far sites, the boss hunted and capped */
#include "versus_sv_class.inc"   /* (SVCLASS) enemy classes */
#include "versus_jefes.inc"   /* (JF0) anim_jefes: the boss's animation set */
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
/* (SVAIRSWING, 2026-12-21) the J35 bot runs, Amon Hen wave 4 (le_ah): the last two orcs circled the hero 25 s at 5-9 u in the
 * brain's state 4 (attacking) and no blow landed either way; SVDIR's turns stood at 70 for 30 s, its longest wait 3.7 s against
 * a patience of 4.1 s. A swing (c+0x108 / @FlagAttacking) from 5-9 u reset the orc's patience and counted him as one of the
 * hero's attackers (14 u), so nobody got a turn: "ataca al aire". The orc's blow reaches ~3.6 u: an attacker is one within
 * 4.5 u (F4C and SVDIR), and a swing from farther lets his patience run on, so a turn lunges him in (SVDIRREACH).
 * State 4 beyond 4.5 u: 72-202 "still passive" checks a run in J35. TT_VS_OLDSVAIRSWING=1: as before */
static int svair_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVAIRSWING"); return v; }
/* (F4C) the attackers a hero has now: standing orcs within 14 u whose brain is in attack mode on him (c+0x108 set) */
static int sv_f4c_busy(uint32_t h)
{
    int i, n = 0;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c; float dx, dy;
        if (!sv_standing(e)) continue;
        c = MEM32(e + 0x494); if (!coop_va_ok(c, 0x240u) || MEM32(c + 0x98) != h) continue;
        if (MEM32(c + 0x108) == 0u && (getenv("TT_VS_OLDF4E") || !svst_charge(e, MEM32(c + 0x58)))) continue;   /* (F4E) state 4: attacking */
        dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4);
        if (dx * dx + dy * dy < (svair_on() ? 20.25f : 196.0f)) n++; }   /* (SVAIRSWING) only within 4.5 u: farther it swings at the air */
    return n;
}
static float sv_f4g_reach = 2.5f; static uint32_t sv_f4g_gap = 1500u; static int sv_f4g_far;   /* (F4G) */
/* (SVDIR) the Survival director. A playtest of jf4j: "half of them do nothing and are no danger". The logs: the idle
 * ones stood 9 u off for 34 s on average, 23-53 % of a wave. Three holes in the turn-taking above:
 *  - F4C hands out a turn only to an orc in a circling state (8-16) within 14 u: the rest (states 3, 5, 6...) waited;
 *  - one turn per hero every 0.9 s, given in the census' order: with 12 about him the last ones never had one;
 *  - a walk order is "kept" while the orc has moved 1 u (IA1), circling counts as moving: 6 s of no orders.
 * Now every standing orc keeps a clock of his last act (a swing seen, a turn, a walk in). Within 9 u: past the wave's
 * patience (5 s, 0.3 s less a wave, 2 s at least) and under the swingers' cap (as LG1: 2 + wave, 3-10; the menu
 * difficulty as G8D), the longest-waiting one gets the turn (one per hero each 600 ms, 300 ms from wave 8): within
 * 3.6 u a swing (the graph's attack edge and the forced blow), else a walk in. 9-28 u: not closer for 2.5 s -> a fresh
 * walk order (the IA1 dedupe skipped for him). 28-160 u: not closer for 3 s -> the same. IA1's dedupe in Survival
 * counts only coming closer, not moving. [SVDIR] in the log every 10 s. TT_VS_OLDSVDIR=1: as before */
static int svai_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVDIR") && !getenv("TT_VS_SVNOWAKE"); return v; }
static uint32_t svai_act[SV_MAXF], svai_e[SV_MAXF], svai_swing[SV_MAXF], svai_dt[SV_MAXF]; static float svai_dd[SV_MAXF];
static uint32_t svai_turn_t[2], svai_log_t; static unsigned svai_turns, svai_swings, svai_walks, svai_far, svai_idle_max;
static void ia1_forget(uint32_t c);
static int svdr_real(uint32_t e, uint32_t c)   /* (SVDIRREACH) swinging for real: the brain's swing or @FlagAttacking, not state 4 alone */
{
    if (getenv("TT_VS_OLDSVDIRREACH")) return MEM32(c + 0x108u) || svst_charge(e, MEM32(c + 0x58u)) || MEM8(e + 0x466u);
    return ords_blow(e, c, 0, coop_now());   /* (ORDSTALE) */
}
static int svai_busy(uint32_t h, uint32_t now)
{
    int i, n = 0;
    if (getenv("TT_VS_OLDSVDIRREACH")) n = sv_f4c_busy(h);
    else for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c; float dx, dy;   /* (SVDIRREACH) the brain's state 4 circles at 4.5 u: not busy */
        if (!sv_standing(e)) continue;
        c = MEM32(e + 0x494); if (!coop_va_ok(c, 0x240u) || MEM32(c + 0x98) != h || !svdr_real(e, c)) continue;
        dx = MEMF(e + 0xF0) - MEMF(h + 0xF0); dy = MEMF(e + 0xF4) - MEMF(h + 0xF4); if (dx * dx + dy * dy < (svair_on() ? 20.25f : 196.0f)) n++; }   /* (SVAIRSWING) */
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) { uint32_t e = sv_f[i].e, c;
        if (svai_e[i] != e || !svai_swing[i] || now - svai_swing[i] >= 1200u || !sv_standing(e)) continue;
        c = MEM32(e + 0x494); if (!coop_va_ok(c, 0x240u) || MEM32(c + 0x98) != h || (ords_on() ? svdr_real(e, c) : MEM32(c + 0x108) || svst_charge(e, MEM32(c + 0x58)))) continue;
        n++; }
    return n;
}
static void svai_walk(uint32_t c, uint32_t e, uint32_t h) { ia1_forget(c); ia1_chase(c, e, h, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++; svai_walks++; }
/* (SVDIRREACH, jefes25) the log of jefes23: SVDIR gave 11 turns in three waves and "swings 0"; the hero took 1 blow in waves 1-2
 * (two minutes) and 4 in waves 4-5 ("los enemigos no valen para nada"). The native brain circles its hero at 4.5 u (the M49
 * nearest: 4.50-4.71 again and again) and a turn swung only within 3.6 u: a turn at 4.5 u was a walk order, which that brain
 * ends where it already stands. Now a turn at 3.6-7 u is a lunge: the orc closes at 5 u/s (on walkable ground, no step over
 * 0.6 u, no wall: svbr_step) and at 3.2 u swings (the attack edge and the forced blow, as SVBOSSATK's 27 blows on Lurtz's
 * wave); 0.9 s to get there, else a walk order as before. TT_VS_OLDSVDIRREACH=1: as before. Log [SVDIRREACH] */
static uint32_t svdr_until[SV_MAXF], svdr_e[SV_MAXF], svdr_lt[SV_MAXF], svdr_h[SV_MAXF]; static unsigned svdr_n, svdr_hit, svdr_miss;
/* (SVLUNGE, 2026-12-21) the J38 bot runs, Aragorn and Legolas: some 650 lunges handed out, not one landed. svdr_tick runs in
 * the same frame as the hunt that starts the lunge, so its first step had dt 0: svbr_step's step was 0, it answered 0
 * ("blocked") and the lunge was given up on the spot, for a walk order. The turns ended in 13 blows of 1,681, and the orcs hovered
 * at 6-14 u. Now:
 *   - a frame with no time passed is no failure;
 *   - from up to 9 u (it was 7: 7-9 u was one more walk order), with the time that way takes at 5 u/s plus 0.4 s;
 *   - the brain is told too (the attack edge 0x14: its charge, state 4), so he runs instead of sliding, and the step only
 *     adds what his own run lacks of the 5 u/s;
 *   - a swing of his own begun on the way does not stop him short, and is not started over at 3.2 u;
 *   - lunges at one hero 1.5 s apart in wave 1, 0.1 s less a wave, 0.6 s at least (SVPRESS holds the damage as before).
 * TT_VS_OLDSVLUNGE=1: as before. Log [SVLUNGE] */
static int svlg_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVLUNGE") && !getenv("TT_VS_OLDSVDIRREACH"); return v; }
static float svlg_ld[SV_MAXF]; static uint32_t svlg_t[2]; static unsigned svlg_time, svlg_far, svlg_blk, svlg_own;
/* (SVTURN, jefes43) the wait beside a hero, measured by [SVRING]: 13-51 s for the unlucky one. A turn that failed (out of time,
 * way blocked) cost the orc his whole patience again and kept the swinger's place for 1.2 s; a lunge was begun with a rock or a
 * comrade's ledge between; and the next one waited for the lunge clock whatever his own wait. Now:
 *   - a failed turn gives the place back and he may try again 0.7 s later;
 *   - no lunge without a clear way: he walks round to the hero's emptiest side instead, and the turn stays free for another;
 *   - who has waited 6 s near a hero goes past the clocks between turns and one over the cap of swingers;
 *   - who stands still (0.5 u in 1.5 s) at 4-9 u in his wait walks to that emptiest side, so the ring closes round the hero.
 * TT_VS_OLDSVTURN=1: as before. Log [SVTURN] every 10 s */
static int svtn_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVTURN"); tt_dbg("[SVTURN] %s\n", v ? "on: failed turns come back, nobody waits past 6 s, the ring moves" : "off (TT_VS_OLDSVTURN)"); } return v; }
static uint32_t svtn_e[SV_MAXF], svtn_t[SV_MAXF], svtn_hold[SV_MAXF]; static float svtn_x[SV_MAXF], svtn_y[SV_MAXF];
static unsigned svtn_back, svtn_shut, svtn_due, svtn_moves, svtn_nowhere; static uint32_t svtn_lt;
static int svpmx_move(uint32_t e, uint32_t c, const float *p);
static uint32_t svai_pat(int wv)   /* how long an orc beside a hero waits for his turn */
{
    uint32_t pat = 5000u - 300u * (uint32_t)(wv - 1); int g8d;
    if (wv > 11 || pat < 2000u) pat = 2000u;
    if (svhd_on()) pat = wv >= 11 ? 1200u : 5000u - 380u * (uint32_t)(wv - 1);   /* (SVHARD) */
    g8d = getenv("TT_VS_OLDG8D") ? 1 : sv41_diff();
    if (g8d == 2) pat = pat * 7u / 10u; else if (g8d == 0) pat = pat * 13u / 10u;
    return pat;
}
static void svtn_fail(int i, uint32_t now)
{
    if (!svtn_on()) return;
    ++svtn_back; svai_swing[i] = 0; svai_act[i] = now - svai_pat(sv_wave > 0 ? sv_wave : 1) + 700u;
}
static int svtn_clear(uint32_t e, uint32_t h, float bd)   /* 1: floor and air all the way to the hero */
{
    float ex = MEMF(e + 0xF0u), ey = MEMF(e + 0xF4u), ez = MEMF(e + 0xF8u), hx = MEMF(h + 0xF0u), hy = MEMF(h + 0xF4u), hz = MEMF(h + 0xF8u), d;
    if (vs_ray(ex, ey, ez + 1.2f, hx, hy, hz + 1.2f) < 0.9f) return 0;
    for (d = 1.5f; d < bd - 2.6f; d += 1.5f) if (vs_union_walk(ex + (hx - ex) * d / bd, ey + (hy - ey) * d / bd) == 0) return 0;
    return 1;
}
static int svtn_round(int i, uint32_t e, uint32_t c, uint32_t h, uint32_t now)   /* to the emptiest side of his hero */
{
    float hx = MEMF(h + 0xF0u), hy = MEMF(h + 0xF4u), hz = MEMF(h + 0xF8u), a0, best = -1e9f, p[3], q[3]; int k, j;
    a0 = atan2f(MEMF(e + 0xF4u) - hy, MEMF(e + 0xF0u) - hx);
    for (k = -3; k <= 4; ++k) {
        float a = a0 + 0.785398f * (float)k, s = -0.6f * fabsf((float)k), z;
        q[0] = hx + 3.4f * cosf(a); q[1] = hy + 3.4f * sinf(a); q[2] = hz;
        if (vs_union_walk(q[0], q[1]) != 1 || vs_ray(q[0], q[1], hz + 1.2f, hx, hy, hz + 1.2f) < 0.97f) continue;
        z = tt_vs_ground_below(q[0], q[1], hz + 1.5f, 4.0f); if (fabsf(z - hz) > 1.5f) continue;
        q[2] = z;
        for (j = 0; j < sv_nf && j < SV_MAXF; ++j) { uint32_t o = sv_f[j].e; float dx, dy, dd;
            if (o == e || !sv_standing(o)) continue;
            dx = MEMF(o + 0xF0u) - q[0]; dy = MEMF(o + 0xF4u) - q[1]; dd = dx * dx + dy * dy;
            if (dd < 6.25f) s -= 2.0f; else if (dd < 16.0f) s -= 0.5f; }
        if (s > best) { best = s; memcpy(p, q, sizeof p); }
    }
    if (best < -1e8f) { ++svtn_nowhere; return 0; }
    svtn_hold[i] = 0; if (!svpmx_move(e, c, p)) { ++svtn_nowhere; return 0; }
    svtn_e[i] = e; svtn_hold[i] = (now + 1300u) | 1u; ++svtn_moves; return 1;
}
static void svdr_swing(int i, uint32_t e, uint32_t c, uint32_t want, uint32_t now)
{
    uint32_t in = 0x14u, ty = (uint32_t)(svai_swings & 1u);
    if (MEM32(c + 0x98) != want) { uint32_t h = want; tt_gcall(0x00053F20u, c, 1, &h); }
    MEM32(c + 0xA0) = want; ct_blow(e, want, now, 0); tt_gcall(0x00055C70u, c + 0x20u, 1, &in);   /* (SVCONTACT) */
    tt_gcall(0x00080410u, e, 1, &ty); svai_swing[i] = now | 1u; svai_swings++; sv_blows25++;
}
static int svdr_frame(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)   /* 1: the lunge has this frame */
{
    uint32_t dt;
    if (getenv("TT_VS_OLDSVDIRREACH") || i < 0 || i >= SV_MAXF || svdr_e[i] != e || !svdr_until[i]) return 0;
    if (svlg_on() && now == svdr_lt[i]) return 1;   /* (SVLUNGE) the frame it began in */
    dt = now - svdr_lt[i]; if (dt > 100u) dt = 33u; svdr_lt[i] = now;
    if (bd <= 3.2f) { svdr_until[i] = 0;
        if (svlg_on() && MEM8(e + 0x466u)) { ++svlg_own; svai_swing[i] = now | 1u; }   /* (SVLUNGE) already swinging */
        else svdr_swing(i, e, c, want, now);
        ++svdr_hit;
        if (getenv("TT_VS_SVLOG") && (svdr_hit <= 30u || svdr_hit % 50u == 0))
            tt_dbg("[SVDIRREACH] t %u e %08X lunged in: swings at %.1f u (lunges %u, landed %u, gave up %u)\n", now, e, bd, svdr_n, svdr_hit, svdr_miss);
        return 1; }
    if (svlg_on()) {
        float st = 5.0f * (float)dt / 1000.0f, own = svlg_ld[i] - bd;   /* what his own run gave since the last frame */
        int late = (int32_t)(now - svdr_until[i]) >= 0, far = bd > 10.0f, ok = 1;
        if (own > 0.0f) st -= own;
        if (!late && !far && st > 0.001f) ok = svbr_step(e, MEMF(want + 0xF0u), MEMF(want + 0xF4u), bd, st, 2.6f);
        if (late && !far && bd <= CT_REACH && ct_on(0)) {   /* (SVCONTACT) out of time but near: he strikes, closing in */
            svdr_until[i] = 0; ++svdr_hit; ++ct_far[0];
            if (MEM8(e + 0x466u)) { ++svlg_own; svai_swing[i] = now | 1u; } else svdr_swing(i, e, c, want, now);
            return 1; }
        if (late || far || !ok) { if (late) ++svlg_time; else if (far) ++svlg_far; else ++svlg_blk;
            svdr_until[i] = 0; ++svdr_miss; svtn_fail(i, now); if (!(svtn_on() && !late && !far && svtn_round(i, e, c, want, now))) svai_walk(c, e, want); return 1; }
        svlg_ld[i] = st > 0.001f ? bd - st : bd;
        return 1; }
    if ((int32_t)(now - svdr_until[i]) >= 0 || bd > 8.0f
        || !svbr_step(e, MEMF(want + 0xF0u), MEMF(want + 0xF4u), bd, 5.0f * (float)dt / 1000.0f, 2.6f)) {
        svdr_until[i] = 0; ++svdr_miss; svai_walk(c, e, want); return 1; }
    return 1;
}
/* (SVHOG, 2026-12-22) the turn goes to the longest-waiting orc within 9 u, but only svai_step hands turns out, and the hunt skips it
 * for an archer who shoots from where he stands (SVBOW) and for an orc on his way to a seam (SVPMX). Such a one never took his
 * turn, his wait only grew, and every orc beside the hero gave way to him: nobody of SVDIR's struck while he was near. Now only
 * those svai_step has seen in the last 1.5 s are in the queue. Log [SVHOG] every 10 s; TT_VS_OLDSVHOG=1: as before */
static uint32_t svai_seen[SV_MAXF]; static unsigned svhog_n;
static int svhog_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVHOG"); tt_dbg("[SVHOG] %s\n", v ? "on: only orcs who can take a turn are waited for" : "off (TT_VS_OLDSVHOG)"); } return v; }
static void svai_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    int wv = sv_wave > 0 ? sv_wave : 1, hw = want == sv_hero(1) ? 1 : 0, k, cap, best = -1, g8d;
    uint32_t pat, gap, waited, bw = 0;
    if (i < 0 || i >= SV_MAXF || e == sv_boss_e || MEM32(c + 4u) != e) return;
    if (svai_e[i] != e) { svai_e[i] = e; svai_act[i] = now; svai_swing[i] = 0; svai_dt[i] = now; svai_dd[i] = bd; }
    svai_seen[i] = now;   /* (SVHOG) */
    svrg_near(i, e, bd, now);   /* (SVRING) */
    if (svdr_real(e, c) && svair_on() && bd > 4.5f) {   /* (SVAIRSWING) swinging at the air: his patience runs on */
        static unsigned air_n; static uint32_t air_t;
        if (air_n++ < 30u || now - air_t >= 10000u) { air_t = now; tt_dbg("[SVAIRSWING] t %u wave %d e %08X swings at the air %.1f u off: not busy, patience runs on (n %u)\n", now, sv_wave, e, bd, air_n); }
    }
    else if (svdr_real(e, c)) { svai_act[i] = now; if (i < SV_MAXF && !(svlg_on() && svdr_e[i] == e && bd > 3.2f)) svdr_until[i] = 0; return; }   /* swinging now ((SVDIRREACH) for real) */
    if ((MEM32(c) & 0x68000u) || fabsf(MEMF(e + 0xF8u) - MEMF(want + 0xF8u)) > 3.0f) { if (i < SV_MAXF) svdr_until[i] = 0; return; }
    if (!getenv("TT_VS_OLDSVDIRREACH") && i < SV_MAXF && svdr_until[i] && svdr_e[i] == e) {   /* (SVDIRREACH) mid-lunge: svdr_tick has him */
        if ((int32_t)(now - svdr_until[i]) < 1000) { svai_act[i] = now; return; }
        svdr_until[i] = 0; }
    waited = now - svai_act[i]; if (waited > svai_idle_max && waited < 600000u) svai_idle_max = waited;
    if (bd < 9.0f) {
        pat = 5000u - 300u * (uint32_t)(wv - 1); if (wv > 11 || pat < 2000u) pat = 2000u;
        if (svhd_on()) pat = wv >= 11 ? 1200u : 5000u - 380u * (uint32_t)(wv - 1);   /* (SVHARD) */
        gap = wv >= 8 ? (svhd_on() && wv >= 12 ? 200u : 300u) : 600u - 40u * (uint32_t)(wv - 1);
        cap = 2 + wv; if (cap > (svhd_on() ? 14 : 10)) cap = svhd_on() ? 14 : 10; if (cap < 3) cap = 3;
        g8d = getenv("TT_VS_OLDG8D") ? 1 : sv41_diff();
        if (g8d == 2) { cap += 2; pat = pat * 7u / 10u; } else if (g8d == 0) { cap = cap > 2 ? cap - 1 : 2; pat = pat * 13u / 10u; }
        if (svrole_low(want)) gap = gap * 7u / 10u;   /* (SVROLE) nearly down: no letting up */
        if (svtn_on()) {   /* (SVTURN) */
            float mx = MEMF(e + 0xF0u) - svtn_x[i], my = MEMF(e + 0xF4u) - svtn_y[i];
            if (svtn_e[i] != e) { svtn_e[i] = e; svtn_hold[i] = 0; svtn_t[i] = now; mx = 9.0f; }
            if (mx * mx + my * my >= 0.25f) { svtn_x[i] = MEMF(e + 0xF0u); svtn_y[i] = MEMF(e + 0xF4u); svtn_t[i] = now; }
            else if (bd > 4.0f && now - svtn_t[i] >= 1500u && svst_kind_walks(e)) { svtn_t[i] = now; svtn_round(i, e, c, want, now); }
            if (waited >= 6000u) { gap = 0u; ++cap; ++svtn_due; }
            if (now - svtn_lt >= 10000u) { svtn_lt = now; tt_dbg("[SVTURN] t %u wave %d failed turns given back %u, no clear way %u, past 6 s %u, walked round %u (no side %u)\n", now, sv_wave, svtn_back, svtn_shut, svtn_due, svtn_moves, svtn_nowhere); } }
        if (waited < pat || now - svai_turn_t[hw] < gap) return;
        for (k = 0; k < sv_nf && k < SV_MAXF; k++) { uint32_t e2 = sv_f[k].e, c2; float dx, dy;   /* the longest-waiting one first */
            if (svai_e[k] != e2 || !sv_standing(e2) || e2 == sv_boss_e) continue;
            c2 = MEM32(e2 + 0x494); if (!coop_va_ok(c2, 0x240u) || MEM32(c2 + 4u) != e2 || (MEM32(c2) & 0x68000u) || MEM32(c2 + 0x98) != want || svdr_real(e2, c2)
                || (k < SV_MAXF && svdr_until[k] && svdr_e[k] == e2) || fabsf(MEMF(e2 + 0xF8u) - MEMF(want + 0xF8u)) > 3.0f) continue;   /* (only one who could take it) */
            dx = MEMF(e2 + 0xF0) - MEMF(want + 0xF0); dy = MEMF(e2 + 0xF4) - MEMF(want + 0xF4); if (dx * dx + dy * dy >= 81.0f) continue;
            if (now - svai_seen[k] >= 1500u && svhog_on()) {   /* (SVHOG) not in the queue */
                static uint32_t hog_t; if (now - svai_act[k] > waited + 250u) ++svhog_n;
                if (now - hog_t >= 10000u) { hog_t = now; tt_dbg("[SVHOG] t %u wave %d e %08X %.1f u off takes no turns, waited %u ms: passed over (n %u)\n", now, sv_wave, e2, sqrtf(dx * dx + dy * dy), now - svai_act[k], svhog_n); }
                continue; }
            if (best < 0 || now - svai_act[k] > bw) { best = k; bw = now - svai_act[k]; } }
        if (best >= 0 && best != i && bw > waited + 250u) return;
        if (svai_busy(want, now) >= cap) return;
        if (svlg_on() && bd > 3.6f) { uint32_t lg = svhd_on() ? (wv >= 12 ? 400u : 1600u - 100u * (uint32_t)wv) : wv >= 10 ? 600u : 1600u - 100u * (uint32_t)wv;   /* (SVLUNGE) */
            if (svtn_on() && waited >= 6000u) lg = 250u;
            if (svlg_t[hw] && now - svlg_t[hw] < lg) return;
            if (svtn_on() && bd <= 9.0f && !svtn_clear(e, want, bd)) { ++svtn_shut; svai_act[i] = now - pat + 700u; if (!svtn_round(i, e, c, want, now)) svai_walk(c, e, want); return; }
            svlg_t[hw] = now | 1u; }
        svai_turn_t[hw] = now; svai_act[i] = now; svai_turns++;
        if (bd <= 3.6f) { uint32_t in = 0x14u, ty = (uint32_t)(svai_swings & 1u);
            if (MEM32(c + 0x98) != want) { uint32_t h = want; tt_gcall(0x00053F20u, c, 1, &h); }
            MEM32(c + 0xA0) = want; ct_blow(e, want, now, 0); tt_gcall(0x00055C70u, c + 0x20u, 1, &in);   /* (SVCONTACT) */
            tt_gcall(0x00080410u, e, 1, &ty); svai_swing[i] = now | 1u; svai_swings++; sv_blows25++; }
        else if (!getenv("TT_VS_OLDSVDIRREACH") && bd <= (svlg_on() ? 9.0f : 7.0f)) {   /* (SVDIRREACH) the lunge */
            svdr_e[i] = e; svdr_h[i] = want; svdr_until[i] = (now + 900u) | 1u; svdr_lt[i] = now; svai_swing[i] = now | 1u; ++svdr_n;
            if (svlg_on()) { uint32_t in = 0x14u, h = want;   /* (SVLUNGE) the time the way takes, and the brain charges */
                svdr_until[i] = (now + 400u + (uint32_t)((bd - 3.2f) * 200.0f)) | 1u; svlg_ld[i] = bd;
                if (MEM32(c + 0x98) != want) tt_gcall(0x00053F20u, c, 1, &h);
                MEM32(c + 0xA0) = want; MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
            if (getenv("TT_VS_SVLOG") && (svdr_n <= 20u || svdr_n % 50u == 0))
                tt_dbg("[SVDIRREACH] t %u e %08X turn at %.1f u: lunge (n %u)\n", now, e, bd, svdr_n); }
        else svai_walk(c, e, want);
        svai_dt[i] = now; svai_dd[i] = bd;
    } else if (bd < 160.0f) {
        uint32_t lim = bd < 28.0f ? 2500u : 3000u;
        if (svai_dd[i] - bd >= 1.0f) { svai_dt[i] = now; svai_dd[i] = bd; }
        else if (now - svai_dt[i] >= lim) { svai_dt[i] = now; svai_dd[i] = bd; svai_walk(c, e, want); if (bd >= 28.0f) svai_far++; }
    }
    if (now - svai_log_t >= 10000u && getenv("TT_VS_SVLOG")) { svai_log_t = now;
        tt_dbg("[SVDIR] t %u wave %d turns %u (swings %u) walks %u (far %u) longest wait %u ms\n", now, sv_wave, svai_turns, svai_swings, svai_walks, svai_far, svai_idle_max);
        if (svlg_on()) tt_dbg("[SVLUNGE] t %u wave %d lunges %u: reached him %u (already swinging %u), out of time %u, he got away %u, way blocked %u\n",
            now, sv_wave, svdr_n, svdr_hit, svlg_own, svlg_time, svlg_far, svlg_blk);
        svai_idle_max = 0; }
}
/* (SVPMX, jf4n) the orc on another pathmap than his hero's. The engine paths an orc only inside his own pathmap (+0x2EC), and
 * that index is set when he is put down, never while he walks; the original brain even weighs a target on another map lower
 * (sub_00056260: 0.9 against 1.0, 0.0 when he has none). jefes10's log: of 137 "still passive" checks, 104 had the orc on
 * another map than the hero (37.5 u off on average, 79 walking away), 33 on the same (12.7 u). Amon Hen's survival ground is
 * four maps (1, 2, 9, 12). So, each hunt tick (0.5 s), an orc whose map is not the hero's:
 *   (a) his spot lies on the hero's map too -> he takes it and chases at once;
 *   (b) else he walks (0x53CC0, as Conquest's cq33_move) to the nearest cell on both maps on the way to the hero, and there (a);
 *   (c) no such cell, or no headway in 5 s, out of sight -> brought to a hidden reachable site by the hero (sv_tail_bring).
 * While he walks to the seam the chases elsewhere (ia1_chase, sv_tail_chase) leave him be (svpmx_hold). TT_VS_OLDSVPMX=1: off */
static int svpmx_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVPMX") && !getenv("TT_VS_SVNOWAKE"); return v; }
static uint32_t svpmx_e[SV_MAXF], svpmx_t0[SV_MAXF], svpmx_mt[SV_MAXF], svpmx_dt[SV_MAXF], svpmx_ph[SV_MAXF]; static float svpmx_p[SV_MAXF][3], svpmx_dd[SV_MAXF];
static int svpmx_tries[SV_MAXF];
static unsigned svpmx_joins, svpmx_walks, svpmx_arrived, svpmx_brings, svpmx_noseam, svpmx_stuck, svpmx_plans; static uint32_t svpmx_log_t, svpmx_plan_t; static int svpmx_plan_n;
static int svpmx_hold(uint32_t e)   /* 1: walking to a seam just now, leave his order alone */
{
    int i; uint32_t now;
    if (!svpmx_on() || e < 0x10000u) return 0;
    if (svrk_hold(e)) return 1;   /* (SVROCK) */
    now = coop_now();
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) if (svtn_e[i] == e && svtn_hold[i] && (int32_t)(svtn_hold[i] - now) > 0) return 1;   /* (SVTURN) */
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) if (svpmx_e[i] == e && svpmx_mt[i] && now - svpmx_mt[i] < 6000u) return 1;
    return 0;
}
static int svpmx_zok(uint32_t pm, float z)   /* his height inside the pathmap's (4 u slack): not a map of another floor */
{
    uint32_t q = pm < 256u ? MEM32(0x41F428u + 0x1088u + 4u * pm) : 0u;
    if (!vs_pm_ok(q) || !(z == z)) return 0;
    return z >= MEMF(q + 0x50) - 4.0f && z <= MEMF(q + 0x60) + 4.0f;
}
static int svpmx_move(uint32_t e, uint32_t c, const float *p)   /* cq33_move: walk to a spot, his own pathmap */
{
    uint32_t in8 = 8u, mv[9] = { 0, 0, 0, 0, 0, 0x40000000u, 0, 1u, 0 };
    if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || MEM8(e + 0x466u)) return 0;
    memcpy(mv, p, 3u * sizeof(float));
    tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
    tt_gcall(0x00053CC0u, c, 9, mv);
    return 1;
}
/* the cell on both maps (walkable on pe and ph) within 48 u of the orc that makes the shortest way orc -> cell -> hero */
static int svpmx_seam(uint32_t e, uint32_t pe, uint32_t ph, uint32_t h, float *out, float rad)
{
    uint32_t q; float sz, ox, oy, ex, ey, hx, hy, best = 1e30f; int c0, r0, R, st, r, c, W, H, got = 0;
    if (pe >= 256u || ph >= 256u || !svpmx_zok(ph, MEMF(e + 0xF8u))) return 0;   /* (the hero's map on another floor: no seam here) */
    q = MEM32(0x41F428u + 0x1088u + 4u * pe); if (!vs_pm_ok(q)) return 0;
    sz = (float)(int32_t)MEM32(q + 0x68); if (!(sz > 0.0f)) return 0;
    W = (int)MEM32(q + 0x70); H = (int)MEM32(q + 0x74); ox = MEMF(q + 0x48); oy = MEMF(q + 0x4C);
    ex = MEMF(e + 0xF0u); ey = MEMF(e + 0xF4u); hx = MEMF(h + 0xF0u); hy = MEMF(h + 0xF4u);
    if (!(ex == ex && ey == ey && hx == hx && hy == hy)) return 0;
    c0 = (int)floorf((ex - ox) / sz); r0 = (int)floorf((ey - oy) / sz);
    R = (int)(rad / sz); if (R < 2) R = 2; st = R > 40 ? R / 40 : 1;
    for (r = r0 - R; r <= r0 + R; r += st) {
        if (r < 0 || r >= H) continue;
        for (c = c0 - R; c <= c0 + R; c += st) {
            float x, y, d1, d2, cost;
            if (c < 0 || c >= W) continue;
            x = ox + ((float)c + 0.5f) * sz; y = oy + ((float)r + 0.5f) * sz;
            if (!sv_pm_walk25(pe, x, y) || !sv_pm_walk25(ph, x, y)) continue;
            /* a cell a step inside the hero's map, not on its rim */
            if (!sv_pm_walk25(ph, x + sz, y) || !sv_pm_walk25(ph, x - sz, y) || !sv_pm_walk25(ph, x, y + sz) || !sv_pm_walk25(ph, x, y - sz)) continue;
            d1 = sqrtf((x - ex) * (x - ex) + (y - ey) * (y - ey)); d2 = sqrtf((x - hx) * (x - hx) + (y - hy) * (y - hy));
            cost = d1 + d2;
            if (cost < best && svpmf_on() && MEMF(h + 0xF8u) > MEMF(e + 0xF8u) + 3.0f && svpmf_roof(x, y, MEMF(e + 0xF8u))) { ++svpmf_seam; continue; }   /* (SVPMFLOOR) under the hero's floor */
            if (cost < best) { best = cost; out[0] = x; out[1] = y; got = 1; }
        }
    }
    if (got) out[2] = MEMF(e + 0xF8u);
    return got;
}
/* (SVROCK, 2026-12-22) a ground field from the hero, as the horde modes do it. J41I (Gimli, Amon Hen, 18 waves): the hero up on the
 * rock at 101 -105 (z 11.3, pathmap 11) from wave 10 on; the ramp is there (54 -82 -> 66 -96 -> 74 -101, pathmap 12) but SVPMX's
 * seam asks the orc's own height to fit the hero's map, so from the ground there is none, no hidden spot by him either, and A10WD
 * set its orcs at the foot (it takes a floor 6 u lower): waves 11, 13 and 14 were closed with 0 kills. "llega un momento que no
 * aparecen", "no te persiguen".
 * Only while some orc has no seam: cells of 2 u, 56 u about the hero, each reached from its neighbour by a real floor (a ray,
 * 1.8 u of step at most) with no stone between; each keeps the way back to him. An orc on it walks 12 u at a time along it, with
 * the pathmap both ends share; one off it walks to the nearest cell his own map holds; one that cannot, or makes no headway for
 * 6 s, unseen, is set down on it 16-60 u of way off. 96 rays a frame at most while it is made. A10WD (FIN3) and SVTAIL1 take their
 * spots from it too. TT_VS_OLDSVROCK=1: off. Log [SVROCK] */
#define SVRK_N 56
#define SVRK_NN (SVRK_N * SVRK_N)
typedef struct { int ready; float x, y, z, ox, oy; float fz[SVRK_NN]; short par[SVRK_NN]; unsigned short st[SVRK_NN]; } SVRKField;
static SVRKField svrk_f[2][2];
static short svrk_qu[2][SVRK_NN]; static int svrk_front[2], svrk_bld[2], svrk_hd[2], svrk_tl[2];
static uint32_t svrk_ask_t[2], svrk_lvl, svrk_bt[2];
static uint32_t svrk_e[SV_MAXF], svrk_mt[SV_MAXF], svrk_ht[SV_MAXF], svrk_t0[SV_MAXF]; static float svrk_w[SV_MAXF][3], svrk_best[SV_MAXF];
static unsigned svrk_builds, svrk_walks, svrk_gates, svrk_puts, svrk_nospot;
static int svrk_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVROCK"); tt_dbg("[SVROCK] %s\n", v ? "on: orcs with no way by the maps follow the ground to the hero" : "off (TT_VS_OLDSVROCK)"); } return v; }
static float svrk_cx(const SVRKField *f, int k) { return f->ox + ((float)(k % SVRK_N) + 0.5f) * 2.0f; }
static float svrk_cy(const SVRKField *f, int k) { return f->oy + ((float)(k / SVRK_N) + 0.5f) * 2.0f; }
static const SVRKField *svrk_get(int w)   /* the field to use, NULL none */
{
    const SVRKField *f; uint32_t h;
    if (!svrk_on() || w < 0 || w > 1 || !svrk_ask_t[w] || coop_now() - svrk_ask_t[w] > 15000u || svrk_lvl != MEM32(0x3C35A0u)) return NULL;
    f = &svrk_f[w][svrk_front[w]]; h = sv_hero(w);
    if (!f->ready || !coop_va_ok(h, 0x500u)) return NULL;
    { float dx = MEMF(h + 0xF0u) - f->x, dy = MEMF(h + 0xF4u) - f->y, dz = MEMF(h + 0xF8u) - f->z;
      if (!(dx * dx + dy * dy <= 196.0f) || !(fabsf(dz) <= 5.0f)) return NULL; }
    return f;
}
static int svrk_active(void) { return svrk_get(0) != NULL || svrk_get(1) != NULL; }
static void svrk_tick(uint32_t now)   /* each frame: the field made or kept up */
{
    int w, rays = 96;
    if (!svrk_on()) return;
    if (svrk_lvl != MEM32(0x3C35A0u)) { svrk_lvl = MEM32(0x3C35A0u); for (w = 0; w < 2; w++) { svrk_f[w][0].ready = svrk_f[w][1].ready = 0; svrk_bld[w] = 0; svrk_ask_t[w] = 0; } }
    for (w = 0; w < 2 && rays > 0; w++) {
        uint32_t h = sv_hero(w); SVRKField *b; float hx, hy, hz;
        if (!svrk_ask_t[w] || now - svrk_ask_t[w] > 15000u || !coop_va_ok(h, 0x500u) || coop_down[w]) { svrk_bld[w] = 0; continue; }
        hx = MEMF(h + 0xF0u); hy = MEMF(h + 0xF4u); hz = MEMF(h + 0xF8u);
        if (!(hx == hx && hy == hy && hz == hz)) continue;
        b = &svrk_f[w][!svrk_front[w]];
        if (!svrk_bld[w]) {
            const SVRKField *f = &svrk_f[w][svrk_front[w]]; float g; int k;
            if (f->ready && (hx - f->x) * (hx - f->x) + (hy - f->y) * (hy - f->y) <= 36.0f && fabsf(hz - f->z) <= 2.5f) continue;
            if (svrk_bt[w] && now - svrk_bt[w] < 1000u) continue;
            g = vs_ray(hx, hy, hz + 1.0f, hx, hy, hz - 4.0f); rays--;
            if (!(g >= 0.0f && g < 1.0f)) continue;   /* in the air */
            svrk_bt[w] = now | 1u;
            memset(b->st, 0, sizeof b->st); b->ready = 0; b->x = hx; b->y = hy; b->z = hz;
            b->ox = (floorf(hx / 2.0f) - (float)(SVRK_N / 2)) * 2.0f; b->oy = (floorf(hy / 2.0f) - (float)(SVRK_N / 2)) * 2.0f;
            k = (SVRK_N / 2) * SVRK_N + SVRK_N / 2;
            b->st[k] = 1; b->par[k] = (short)k; b->fz[k] = hz + 1.0f - 5.0f * g; svrk_qu[w][0] = (short)k; svrk_hd[w] = 0; svrk_tl[w] = 1; svrk_bld[w] = 1;
        }
        while (rays > 0 && svrk_hd[w] < svrk_tl[w]) {
            static const int nc[4] = { 1, -1, 0, 0 }, nr[4] = { 0, 0, 1, -1 };
            int k = svrk_qu[w][svrk_hd[w]++], c = k % SVRK_N, r = k / SVRK_N, j; float x = svrk_cx(b, k), y = svrk_cy(b, k), z = b->fz[k];
            for (j = 0; j < 4; j++) { int cc = c + nc[j], rr = r + nr[j], kk; float nx, ny, nz, g;
                if (cc < 0 || rr < 0 || cc >= SVRK_N || rr >= SVRK_N) continue;
                kk = rr * SVRK_N + cc; if (b->st[kk]) continue;
                nx = svrk_cx(b, kk); ny = svrk_cy(b, kk);
                if (vs_union_walk(nx, ny) != 1) continue;
                g = vs_ray(nx, ny, z + 2.0f, nx, ny, z - 2.0f); rays--;
                if (!(g >= 0.0f && g < 1.0f)) continue;
                nz = z + 2.0f - 4.0f * g; if (fabsf(nz - z) > 1.8f) continue;
                g = vs_ray(x, y, z + 1.4f, nx, ny, nz + 1.4f); rays--;
                if (g >= 0.0f && g < 1.0f) continue;   /* stone between */
                b->st[kk] = (unsigned short)(b->st[k] + 1); b->par[kk] = (short)k; b->fz[kk] = nz; svrk_qu[w][svrk_tl[w]++] = (short)kk;
            }
        }
        if (svrk_hd[w] >= svrk_tl[w]) {
            b->ready = 1; svrk_front[w] = !svrk_front[w]; svrk_bld[w] = 0;
            if (++svrk_builds <= 40u || svrk_builds % 50u == 0) tt_dbg("[SVROCK] t %u wave %d hero %d at %.1f %.1f %.1f (pathmap %u): field of %d cells in %u ms (n %u; walks %u gates %u puts %u no spot %u)\n",
                now, sv_wave, w + 1, b->x, b->y, b->z, MEM32(h + 0x2ECu), svrk_tl[w], now - svrk_bt[w], svrk_builds, svrk_walks, svrk_gates, svrk_puts, svrk_nospot);
        }
    }
}
static int svrk_cell(const SVRKField *f, float x, float y, float z)   /* his cell on the field, or one beside it, at his height; -1 */
{
    int c = (int)floorf((x - f->ox) / 2.0f), r = (int)floorf((y - f->oy) / 2.0f), dc, dr, best = -1; float bd = 1e9f;
    for (dr = -1; dr <= 1; dr++) for (dc = -1; dc <= 1; dc++) { int cc = c + dc, rr = r + dr, k; float d;
        if (cc < 0 || rr < 0 || cc >= SVRK_N || rr >= SVRK_N) continue;
        k = rr * SVRK_N + cc; if (!f->st[k] || !(fabsf(f->fz[k] - z) <= 2.5f)) continue;
        d = (float)(dc * dc + dr * dr); if (d < bd) { bd = d; best = k; } }
    return best;
}
static uint32_t svrk_pm(uint32_t pe, uint32_t ph, const float *a, const float *b)   /* a pathmap that holds both spots: the hero's, his own, any; ~0 */
{
    uint32_t i;
    if (ph < 256u && svpmx_zok(ph, a[2]) && svpmx_zok(ph, b[2]) && sv_pm_walk25(ph, a[0], a[1]) && sv_pm_walk25(ph, b[0], b[1])) return ph;
    if (pe < 256u && svpmx_zok(pe, a[2]) && svpmx_zok(pe, b[2]) && sv_pm_walk25(pe, a[0], a[1]) && sv_pm_walk25(pe, b[0], b[1])) return pe;
    for (i = 0; i < 256u; i++) if (svpmx_zok(i, a[2]) && svpmx_zok(i, b[2]) && sv_pm_walk25(i, a[0], a[1]) && sv_pm_walk25(i, b[0], b[1])) return i;
    return ~0u;
}
static int svrk_spot(float *p, int w)   /* a spot on the field out of sight, 16-60 u of way from the hero, the shortest of a few */
{
    const SVRKField *f = svrk_get(w); int j, k, tests = 0, got = 0, best = 1 << 20;
    if (!f) return 0;
    k = (int)(sv_rand() % (unsigned)SVRK_NN);
    for (j = 0; j < SVRK_NN && tests < 48 && got < 6; j++) { float q[3], dx, dy;
        k += 1237; if (k >= SVRK_NN) k -= SVRK_NN;   /* 1237: prime to 56 x 56, every cell once */
        if (f->st[k] < 9 || f->st[k] > 31 || f->st[k] >= best) continue;
        if (k % SVRK_N == 0 || k % SVRK_N == SVRK_N - 1 || k < SVRK_N || k >= SVRK_NN - SVRK_N || !f->st[k + 1] || !f->st[k - 1] || !f->st[k + SVRK_N] || !f->st[k - SVRK_N]) continue;   /* not on a rim */
        q[0] = svrk_cx(f, k); q[1] = svrk_cy(f, k); q[2] = f->fz[k] + 0.05f;
        dx = q[0] - f->x; dy = q[1] - f->y; if (dx * dx + dy * dy < 144.0f || svsp_taken(q)) continue;
        ++tests; if (sv26_seen(q) || sv_onscreen25(q)) continue;
        memcpy(p, q, sizeof q); best = f->st[k]; ++got; }
    if (!got) { ++svrk_nospot; return 0; }
    svsp_note(p); return 1;
}
static int svrk_spot_any(float *p) { if (svrk_spot(p, 0)) return 1; return !sv_solo() && sv_hero(1) != sv_hero(0) && svrk_spot(p, 1); }
static int svrk_hold(uint32_t e)
{
    int i; uint32_t now = coop_now();
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) if (svrk_e[i] == e) return svrk_mt[i] && now - svrk_mt[i] < 4000u;
    return 0;
}
static void svrk_drop(int i) { svrk_mt[i] = svrk_t0[i] = 0; svrk_best[i] = 1e9f; }
/* 1: this tick is his (on the way by the ground, or set down on it) */
static int svrk_step(int i, uint32_t e, uint32_t c, uint32_t want, uint32_t now)
{
    int w = want == sv_hero(1) && want != sv_hero(0), k, s, gate = 0; const SVRKField *f; float a[3], q[3], left; uint32_t pe, ph, pm = ~0u;
    if (!svrk_on()) return 0;
    svrk_ask_t[w] = now | 1u;
    if (svrk_e[i] != e) { svrk_e[i] = e; svrk_drop(i); }
    if (!svrk_t0[i]) { svrk_t0[i] = svrk_ht[i] = now | 1u; svrk_best[i] = 1e9f; }
    f = svrk_get(w); if (!f) return 0;
    a[0] = MEMF(e + 0xF0u); a[1] = MEMF(e + 0xF4u); a[2] = MEMF(e + 0xF8u); pe = MEM32(e + 0x2ECu); ph = MEM32(want + 0x2ECu);
    k = svrk_cell(f, a[0], a[1], a[2]);
    if (k >= 0) {
        int way[6], n = 0, at = k; left = 2.0f * (float)f->st[k];
        while (n < 6 && f->par[at] != at) { at = f->par[at]; way[n++] = at; }
        for (s = n - 1; s >= 0 && pm == ~0u; s--) { q[0] = svrk_cx(f, way[s]); q[1] = svrk_cy(f, way[s]); q[2] = f->fz[way[s]]; pm = svrk_pm(pe, ph, a, q); }
    } else {   /* off the field: the nearest of its cells his own map holds */
        float bc = 1e9f; left = 1e9f;
        if (svrk_mt[i] && now - svrk_mt[i] < 3000u) { float dx = svrk_w[i][0] - a[0], dy = svrk_w[i][1] - a[1]; memcpy(q, svrk_w[i], sizeof q); left = 200.0f + sqrtf(dx * dx + dy * dy); pm = pe; }
        else if (pe < 256u) { static uint32_t gt; static int gn; if (now - gt >= 250u) { gt = now; gn = 0; }
            if (gn++ < 4) for (k = 0; k < SVRK_NN; k++) if (f->st[k]) { float x = svrk_cx(f, k), y = svrk_cy(f, k), d = sqrtf((x - a[0]) * (x - a[0]) + (y - a[1]) * (y - a[1])), cost = d + 2.0f * (float)f->st[k];
                if (cost >= bc || fabsf(f->fz[k] - a[2]) > 2.0f + 0.8f * d || !sv_pm_walk25(pe, x, y) || !svpmx_zok(pe, f->fz[k])) continue;
                bc = cost; q[0] = x; q[1] = y; q[2] = f->fz[k]; left = 200.0f + d; pm = pe; gate = 1; } }
    }
    if (left < svrk_best[i] - 1.0f) { svrk_best[i] = left; svrk_ht[i] = now | 1u; }
    if (now - svrk_ht[i] >= (pm == ~0u ? 3000u : 6000u)) {   /* no way, or no headway */
        float p[3];
        if (!sv26_seen(a) && svrk_spot(p, w)) {
            sv_put(e, p); ++svrk_puts; svrk_drop(i); sv_chase25[i].e = 0;
            if (svrk_puts <= 40u || svrk_puts % 50u == 0) tt_dbg("[SVROCK] t %u wave %d e %08X off the way at %.1f %.1f %.1f (pathmap %u): set down on it at %.1f %.1f %.1f, %.1f u from the hero (n %u)\n",
                now, sv_wave, e, a[0], a[1], a[2], pe, p[0], p[1], p[2], sqrtf((p[0] - f->x) * (p[0] - f->x) + (p[1] - f->y) * (p[1] - f->y)), svrk_puts);
            return 1; }
        svrk_ht[i] = now | 1u; svrk_mt[i] = 0;
    }
    if (pm == ~0u) return 0;
    if (svrk_mt[i] && now - svrk_mt[i] < 1500u) { float dx = svrk_w[i][0] - a[0], dy = svrk_w[i][1] - a[1]; if (dx * dx + dy * dy > 9.0f) return 1; }   /* on his way */
    MEM32(e + 0x2ECu) = pm;
    if (!svpmx_move(e, c, q)) return 0;
    memcpy(svrk_w[i], q, sizeof q); svrk_mt[i] = now | 1u; sv_chase25[i].e = 0; if (gate) ++svrk_gates; else ++svrk_walks;
    if (getenv("TT_VS_SVLOG") && (svrk_walks + svrk_gates <= 60u || (svrk_walks + svrk_gates) % 200u == 0)) tt_dbg("[SVROCK] t %u e %08X at %.1f %.1f %.1f pathmap %u -> %u: walks to %.1f %.1f %.1f, %.0f u of way left%s\n",
        now, e, a[0], a[1], a[2], pe, pm, q[0], q[1], q[2], left >= 200.0f ? left - 200.0f : left, gate ? " to the field" : "");
    return 1;
}
/* 1: this tick is his (walking to a seam, or just brought), the rest of the hunt leaves him */
static int svpmx_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    uint32_t pe, ph; float ex, ey, q[3];
    if (!svpmx_on() || i < 0 || i >= SV_MAXF || !want || MEM32(c + 4u) != e) return 0;
    if (svpmx_e[i] != e) { svpmx_e[i] = e; svpmx_t0[i] = 0; svpmx_mt[i] = 0; svpmx_tries[i] = 0; svpmx_ph[i] = ~0u; }
    pe = MEM32(e + 0x2ECu); ph = MEM32(want + 0x2ECu);
    if (ph >= 256u || pe == ph || bd <= 3.6f || ords_blow(e, c, 1, now) || ia4_in_range(e, want)) {   /* same map, swinging, or an archer who can shoot from here */
        if (svpmx_mt[i] || (svrk_e[i] == e && svrk_mt[i])) { svpmx_mt[i] = 0; ia1_forget(c); }
        if (svrk_e[i] == e) svrk_drop(i);   /* (SVROCK) */
        svpmx_t0[i] = 0; svpmx_tries[i] = 0; return 0;
    }
    ex = MEMF(e + 0xF0u); ey = MEMF(e + 0xF4u);
    if (!(ex == ex && ey == ey)) return 0;
    if (pe == 0xFFFFFFFFu || (sv_pm_walk25(ph, ex, ey) && svpmx_zok(ph, MEMF(e + 0xF8u)) && !svpmf_other_floor(e, want))) {   /* (a) (SVPMFLOOR: and his floor) */
        if (!sv_pm_walk25(ph, ex, ey) || !svpmx_zok(ph, MEMF(e + 0xF8u)) || svpmf_other_floor(e, want)) goto bring;
        MEM32(e + 0x2ECu) = ph;
        if (svpmx_mt[i]) ++svpmx_arrived;
        ++svpmx_joins; svpmx_mt[i] = 0; svpmx_t0[i] = 0; svpmx_tries[i] = 0;
        sv_chase25[i].e = 0;   /* a fresh engage with the next tick */
        ia1_forget(c); ia1_chase(c, e, want, 1, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++;
        if (getenv("TT_VS_SVLOG") && (svpmx_joins <= 40u || svpmx_joins % 50u == 0)) tt_dbg("[SVPMX] t %u e %08X pathmap %u -> %u (the hero's) at %.1f %.1f, %.1f u off: chase (n %u)\n", now, e, pe, ph, ex, ey, bd, svpmx_joins);
        return 0;
    }
    if (svpmx_t0[i] && svpmx_mt[i] && svpmx_ph[i] != ph && sv_pm_walk25(ph, svpmx_p[i][0], svpmx_p[i][1])) svpmx_ph[i] = ph;   /* the hero on the seam's other map: the same walk */
    if (!svpmx_t0[i] || svpmx_ph[i] != ph) {   /* (b) a seam to walk to */
        if (now - svpmx_plan_t >= 500u) { svpmx_plan_t = now; svpmx_plan_n = 0; }
        if (svpmx_plan_n >= 4) return 0;   /* at most four plans a tick */
        ++svpmx_plan_n; ++svpmx_plans;
        svpmx_t0[i] = now | 1u; svpmx_ph[i] = ph;
        /* (SVPMXFAR, jefes27) none within 48 u: within 128 u (coarser). jefes23's log (SV Amon Hen, 5 waves): no seam 276
         * against 53 brings -- an orc in sight of the hero (no bring) with no seam near him stood on his own map: "los enemigos
         * no te persiguen si estas en una zona alejada". TT_VS_OLDSVPMXFAR=1: 48 u only. Log [SVPMXFAR] */
        int seam = svpmx_seam(e, pe, ph, want, svpmx_p[i], 48.0f);
        if (!seam && !getenv("TT_VS_OLDSVPMXFAR") && svpmx_seam(e, pe, ph, want, svpmx_p[i], 128.0f)) {
            static unsigned nfar; seam = 1;
            if (getenv("TT_VS_SVLOG") && (++nfar <= 30u || nfar % 50u == 0)) tt_dbg("[SVPMXFAR] t %u e %08X pathmap %u, hero's %u: seam past 48 u at %.1f %.1f (n %u)\n", now, e, pe, ph, svpmx_p[i][0], svpmx_p[i][1], nfar);
        }
        if (!seam) {
            ++svpmx_noseam;
            if (getenv("TT_VS_SVLOG") && (svpmx_noseam <= 30u || svpmx_noseam % 50u == 0)) tt_dbg("[SVPMX] t %u e %08X pathmap %u, hero's %u: no cell on both within 48 u (n %u)\n", now, e, pe, ph, svpmx_noseam);
            svpmx_mt[i] = 0; goto bring;
        }
        if (!svpmx_move(e, c, svpmx_p[i])) { svpmx_t0[i] = 0; return 0; }
        svpmx_mt[i] = now | 1u; svpmx_dt[i] = now; svpmx_dd[i] = sqrtf((svpmx_p[i][0] - ex) * (svpmx_p[i][0] - ex) + (svpmx_p[i][1] - ey) * (svpmx_p[i][1] - ey));
        ++svpmx_walks; sv_chase25[i].e = 0;
        if (getenv("TT_VS_SVLOG") && (svpmx_walks <= 40u || svpmx_walks % 50u == 0)) tt_dbg("[SVPMX] t %u e %08X pathmap %u, hero's %u (%.1f u off): walks %.1f u to the seam at %.1f %.1f (n %u)\n", now, e, pe, ph, bd, svpmx_dd[i], svpmx_p[i][0], svpmx_p[i][1], svpmx_walks);
        return 1;
    }
    if (!svpmx_mt[i]) goto bring;   /* no seam last time: keep trying the bring */
    {   float dx = svpmx_p[i][0] - ex, dy = svpmx_p[i][1] - ey, d = sqrtf(dx * dx + dy * dy);
        if (d > svpmx_dd[i] + 20.0f) { svpmx_t0[i] = 0; svpmx_mt[i] = 0; return 0; }   /* put elsewhere meanwhile: a new plan */
        if (d <= 1.5f) {   /* there, but his cell is not on the hero's map: a new plan next tick */
            svpmx_t0[i] = 0; svpmx_mt[i] = 0; return 1; }
        if (svpmx_dd[i] - d >= 1.5f) { svpmx_dt[i] = now; svpmx_dd[i] = d; }
        else if (now - svpmx_dt[i] >= 5000u) {   /* no headway */
            ++svpmx_stuck; svpmx_dt[i] = now; svpmx_dd[i] = d;
            if (++svpmx_tries[i] <= 1 && svpmx_move(e, c, svpmx_p[i])) { svpmx_mt[i] = now | 1u; return 1; }
            svpmx_mt[i] = 0; goto bring;
        }
        if (now - svpmx_mt[i] >= 4000u && svpmx_move(e, c, svpmx_p[i])) svpmx_mt[i] = now | 1u;   /* the order again, kept alive */
        return 1;
    }
bring:
    if (svrk_step(i, e, c, want, now)) return 1;   /* (SVROCK) by the ground, no map joins them */
    q[0] = ex; q[1] = ey; q[2] = MEMF(e + 0xF8u);
    if (bd > 12.0f && !sv26_seen(q)) {
        int ok; svbo2_near_set(1); ok = sv_tail_bring(e, want == sv_hero(1) ? 1 : 0, "orc off the hero's map"); svbo2_near_set(0);
        if (ok) { ++svpmx_brings; svpmx_t0[i] = 0; svpmx_mt[i] = 0; svpmx_tries[i] = 0; sv_chase25[i].e = 0; return 1; }
    }
    if (now - svpmx_t0[i] >= 8000u) { svpmx_t0[i] = 0; svpmx_tries[i] = 0; }   /* a new plan in a while */
    return 0;
}
/* (SVCHARGE, jefes39, J38 2026-12-21) Gimli's wave 12, 15 s sampled: an Uruk ran at him in state 4 (the charge) for seconds,
 * 5.5 u off, and never struck. The game's own squad code (0x57350) shares out the attack: mode 3 to a few, 2 (wait) to the rest, and
 * writes the 2 back 1-2 frames after SVAM3's 3. The charge turns into a blow (states 5, 6, 27) only with input 6, which only mode 3
 * holds. Now an Uruk (28-state graph) charging a hero from under 9 u, on his level, keeps mode 3 and input 6 every frame until the
 * blow, while fewer than the director's cap are at that hero (2 + wave, 3 to 10; hard +2, easy -1). TT_VS_OLDSVCHARGE=1: as before.
 * Log [SVCHARGE] every 10 s
 * (SVCHARGE2) J39: 404 charges, 17 struck: input 6 alone matches no way out of state 4. The graph wants 6 with 0x11-0x13 (state 5,
 * the blow) and, with 0xA as well, takes the feint first (state 27, seldom a swing); no native code sends 0x11-0x13 in these modes.
 * Tried on the running game: 6 + 0x13 without 0xA within 3.3 u, 4 of 4 swung. So within 3.3 u, facing him, he gets just that.
 * TT_VS_OLDSVCHARGE2=1: input 6 only */
static int svch_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVCHARGE"); tt_dbg("[SVCHARGE] %s\n", v ? "on: a charging Uruk is let strike" : "off (TT_VS_OLDSVCHARGE)"); } return v; }
static void svch_frame(uint32_t now)
{
    static uint32_t ce[SV_MAXF], log_t; static unsigned n, struck, full, back, close; static int v2 = -1; int i, w, cap, df, left[2];
    if (!svch_on()) return;
    if (v2 < 0) { v2 = !getenv("TT_VS_OLDSVCHARGE2"); tt_dbg("[SVCHARGE2] %s\n", v2 ? "on" : "off (TT_VS_OLDSVCHARGE2)"); }
    df = getenv("TT_VS_OLDG8D") ? 1 : sv41_diff();
    cap = 2 + (sv_wave > 0 ? sv_wave : 1); if (cap > 10) cap = 10;
    if (df == 2) cap += 2; else if (df == 0) --cap;
    for (w = 0; w < 2; w++) { uint32_t h = sv_hero(w); left[w] = coop_va_ok(h, 0x500u) && (int32_t)MEM32(h + 0x2FCu) > 0 ? cap - svai_busy(h, now) : 0; }
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e, c, t, st, in6 = 6u; float dx, dy;
        if (!sv_standing(e) || e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e)) { ce[i] = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || !w10h_uruk(c)) { ce[i] = 0; continue; }
        st = MEM32(c + 0x58u);
        if (st != 4u) { if (ce[i] == e && (st == 5u || st == 6u || st == 27u)) ++struck; ce[i] = 0; continue; }
        t = MEM32(c + 0x98u);
        if (t && t == sv_hero(0)) w = 0; else if (t && t == sv_hero(1)) w = 1; else continue;
        if (!coop_va_ok(t, 0x500u) || (int32_t)MEM32(t + 0x2FCu) <= 0 || fabsf(MEMF(t + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
        dx = MEMF(t + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(t + 0xF4u) - MEMF(e + 0xF4u);
        if (!(dx * dx + dy * dy < 81.0f)) continue;
        if (left[w] <= 0) { ++full; continue; }
        --left[w];
        if (ce[i] != e) { ce[i] = e; ++n; }
        if (MEM32(c + 0xACu) != 3u) { MEM32(c + 0xACu) = 3u; ++back; }
        MEM32(c + 0xA0u) = t; tt_gcall(0x00055C70u, c + 0x20u, 1, &in6);
        if (v2 && dx * dx + dy * dy <= 10.89f) {   /* (SVCHARGE2) */
            float d = sqrtf(dx * dx + dy * dy), fx, fy, fl; uint32_t in13 = 0x13u;
            fx = MEMF(e + 0x70u); fy = MEMF(e + 0x74u); fl = sqrtf(fx * fx + fy * fy);
            if (d < 0.2f || fl < 0.1f || (fx * dx + fy * dy) / (fl * d) > 0.5f) { tt_gcall(0x00055C70u, c + 0x20u, 1, &in13); MEM32(c + 0x30u) &= ~(1u << 0xA); ++close; }
        }
    }
    if (now - log_t >= 10000u && getenv("TT_VS_SVLOG")) { log_t = now;
        tt_dbg("[SVCHARGE] t %u wave %d charges %u, struck %u, mode put back to 3 %u, frames over the cap %u, told to strike %u\n", now, sv_wave, n, struck, back, full, close); }
}
static void svdr_tick(uint32_t now)   /* (SVDIRREACH) each frame: the lunges under way (the hunt itself is a 0.5 s tick) */
{
    int i;
    svrg_frame(now); svch_frame(now); svrk_tick(now);   /* (SVCHARGE) */
    ct_frame(now, 0);   /* (SVCONTACT) the blows under way */
    if (getenv("TT_VS_OLDSVDIRREACH")) return;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = svdr_e[i], c, h = svdr_h[i]; float dx, dy, bd;
        if (!svdr_until[i]) continue;
        if (sv_f[i].e != e || !sv_standing(e) || !coop_va_ok(h, 0x500u) || (int32_t)MEM32(h + 0x2FCu) <= 0) { svdr_until[i] = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u) || (svdr_real(e, c) && !svair_on())
            || fabsf(MEMF(e + 0xF8u) - MEMF(h + 0xF8u)) > 3.0f) { svdr_until[i] = 0; continue; }
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); bd = sqrtf(dx * dx + dy * dy);
        if (!(bd == bd)) { svdr_until[i] = 0; continue; }
        if (svair_on() && !svlg_on() && bd <= 4.5f && svdr_real(e, c)) { svdr_until[i] = 0; continue; }   /* (SVAIRSWING) a swing at the air does not end the lunge */
        svdr_frame(i, e, c, h, bd, now);
    }
}
static void svpmx_log(uint32_t now)
{
    if (!svpmx_on() || !getenv("TT_VS_SVLOG") || now - svpmx_log_t < 15000u) return;
    svpmx_log_t = now;
    tt_dbg("[SVPMX] t %u wave %d joins %u walks %u (arrived %u, stuck %u) brings %u no seam %u plans %u\n", now, sv_wave, svpmx_joins, svpmx_walks, svpmx_arrived, svpmx_stuck, svpmx_brings, svpmx_noseam, svpmx_plans);
}
/* (SVAIM, 2026-12-21) every frame, an orc after a hero within 5.5 u (archers 25 u) turns to him at about 400 deg/s, and in the
 * first quarter second of his swing at 520 deg/s (later in the swing he keeps his line: the hero can still step out of it).
 * Not the boss or Lurtz (their own code), not one knocked about (states 0xD-0x14). TT_VS_OLDAIM=1: off */
static void svaim_frame(uint32_t now)
{
    static uint32_t prev, sw_e[SV_MAXF], sw_t[SV_MAXF]; uint32_t dt; int i;
    w10h_frame(now);   /* (W10HUB) the woken Uruk held on the hub, versus_aim.inc */
    if (!aim_on()) return;
    dt = now - prev; prev = now; if (dt > 100u) dt = 100u;
    if (!dt) return;
    aim_log(now);
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c, t, st; float dx, dy, d2, lim;
        if (!sv_standing(e) || e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e)) { sw_e[i] = 0; continue; }
        c = MEM32(e + 0x494u);
        if (!coop_va_ok(c, 0x240u) || MEM32(c + 4u) != e || (MEM32(c) & 0x68000u)) continue;
        t = MEM32(c + 0x98u);
        if ((t != sv_hero(0) && t != sv_hero(1)) || !coop_va_ok(t, 0x500u) || (int32_t)MEM32(t + 0x2FCu) <= 0) continue;
        st = MEM32(e + 0x408u); if (st >= 0xDu && st <= 0x14u) continue;
        dx = MEMF(t + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(t + 0xF4u) - MEMF(e + 0xF4u); d2 = dx * dx + dy * dy;
        lim = ia4_archer(e) ? 625.0f : 30.25f;
        if (d2 > lim || fabsf(MEMF(t + 0xF8u) - MEMF(e + 0xF8u)) > 2.5f) { sw_e[i] = 0; continue; }
        if (MEM8(e + 0x466u)) { if (sw_e[i] != e) { sw_e[i] = e; sw_t[i] = now; } if (now - sw_t[i] > 250u) continue; aim_turn(e, t, dt, 9.0f); }
        else { sw_e[i] = 0; aim_turn(e, t, dt, 7.0f); }
        ++aim_turns;
    }
}
static int svaim_reach(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVSWING"); tt_dbg("[SVSWING] %s\n", v ? "on" : "off (TT_VS_OLDSVSWING)"); } return v; }
/* (SVBOW, 2026-12-21) the crossbow uruks did not shoot in Survival (0 to 1 bolts a wave each). Their graph (38 states)
 * leaves state 2, "walk to my post", only with input 0x24, ARRIVED, which the campaign's own walk order gives and nobody gives here:
 * the wake sent 6 for ever and the hunt a new walk every 1.5 s (J38AR: one of them stood in state 2 the whole game). An archer already
 * set on his hero, 3-25 u off with a clear ray, is now told he has arrived (6 and 0x24) and then let alone: 4/5/6/7 aim and shoot by
 * themselves. No bolt for 7 s: the blow his own shoot state asks for (0x80410 type 0), every 3.5 s. Out of range or no ray: the hunt
 * as before. TT_VS_OLDSVBOW=1: off. Log [SVBOW] */
static struct { uint32_t e, since, ray_t, nudge, shot, force; int clear; unsigned shots; } svbow[SV_MAXF];
static unsigned svbow_n[4];   /* arrived, bolts, forced, bolts within 1.5 s of a forced one */
static int svbow_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVBOW"); tt_dbg("[SVBOW] %s\n", v ? "on: an archer with a clear shot has arrived, and shoots" : "off (TT_VS_OLDSVBOW)"); } return v; }
static int svbow_recent(uint32_t e, uint32_t now)   /* shot in the last 8 s: SVFROZEN leaves him */
{
    int i;
    for (i = 0; i < SV_MAXF; ++i) if (svbow[i].e == e) return svbow[i].shot && now - svbow[i].shot < 8000u;
    return 0;
}
static void svbow_note(uint32_t e)   /* from svvar_note_shot: a real bolt */
{
    int i; uint32_t now = coop_now();
    for (i = 0; i < SV_MAXF; ++i) if (svbow[i].e == e) {
        svbow[i].shot = now | 1u; ++svbow[i].shots; ++svbow_n[1];
        if (svbow[i].force && now - svbow[i].force < 1500u) ++svbow_n[3];
        return; }
}
static int svbow_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)   /* 1: he shoots from here, the hunt lets him be */
{
    uint32_t st, in, quiet; static uint32_t lt;
    if (!svbow_on() || i < 0 || i >= SV_MAXF || !ia4_archer(e)) return 0;
    if (now - lt >= 20000u) { lt = now; tt_dbg("[SVBOW] t %u wave %d arrived %u bolts %u forced %u (gave a bolt %u)\n", now, sv_wave, svbow_n[0], svbow_n[1], svbow_n[2], svbow_n[3]); }
    if (svbow[i].e != e) { memset(&svbow[i], 0, sizeof svbow[i]); svbow[i].e = e; }
    if (MEM32(c + 4u) != e || MEM32(c + 0x98u) != want || sv_chase25[i].e != e || sv_chase25[i].c != c || sv_chase25[i].hero != want) { svbow[i].since = 0; return 0; }   /* the hunt sets him on his hero first */
    if (now - svbow[i].ray_t >= 250u) { svbow[i].ray_t = now; svbow[i].clear = ia4_in_range(e, want); }
    if (!svbow[i].clear) { svbow[i].since = 0; return 0; }
    if (!svbow[i].since) { svbow[i].since = now | 1u; svbow[i].force = 0; }
    st = MEM32(c + 0x58u);
    MEM32(c + 0xA0u) = want;
    sv_chase25[i].t = now; sv_chase25[i].distance = bd; sv_chase25[i].ot = now; sv_chase25[i].od = bd; sv_chase25[i].pend = 0;   /* no stale "passive" when he leaves */
    if (st <= 3u || st == 8u) {
        if (now - svbow[i].nudge >= 500u) {
            svbow[i].nudge = now;
            ia1_chase(c, e, want, 0, 0u);   /* in range it only stops our own walk (IA4) */
            MEM32(c + 0x30u) &= ~0x00200000u; MEM32(c + 0x38u) &= ~0x00200000u;   /* input 21, back to idle (SVW) */
            if (st == 2u || st == 3u) {
                MEM32(c + 0x38u) &= ~0x40u; MEM32(c + 0x3Cu) &= ~0x10u;   /* new edges */
                in = 6u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in);
                in = 0x24u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in);
                if (svbow_n[0]++ < 40u || getenv("TT_VS_SVLOG")) tt_dbg("[SVBOW] t %u e %08X %.1f u off with a clear shot: arrived (state %u)\n", now, e, bd, st);
            } else { in = 22u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in); }
        }
    }
    quiet = now - svbow[i].since; if (svbow[i].shot && now - svbow[i].shot < quiet) quiet = now - svbow[i].shot;
    if (quiet >= 7000u && (!svbow[i].force || now - svbow[i].force >= 3500u) && !ords_blow(e, c, 0, now)) {
        uint32_t ty = 0u;
        svbow[i].force = now | 1u; aim_turn(e, want, 1000u, 1000.0f);
        tt_gcall(0x00080410u, e, 1, &ty);
        if (svbow_n[2]++ < 40u || getenv("TT_VS_SVLOG")) tt_dbg("[SVBOW] t %u e %08X %.1f u off, no bolt for %u ms (state %u pose %X): told to shoot\n", now, e, bd, quiet, st, MEM32(e + 0x41Cu));
    }
    return 1;
}

static int sv50_live(void);
#include "versus_svwarg.inc"   /* (SVWARG) the wargs of the 50 rounds */
#include "versus_svbomb.inc"   /* (SVBOMB) their bombers */
static void sv_hunt(uint32_t now)
{
    static uint32_t t, lt; int i, w, n = 0, set = 0; float sum = 0.0f, best = 1e9f;
    if (sv_old23() || getenv("TT_VS_SVNOHUNT") || now - t < (getenv("TT_VS_OLDSVFAST") ? 500u : 250u)) return;   /* (SVFAST) 4 Hz, was 2 */
    int choose = !sv_oldhunt25() && !getenv("TT_VS_OLDCQ14W");
    /* (SVSPLIT, 2026-12-21) "que te persigan en este modo todos los enemigos o a x jugador si hay 2 jugadores": two heroes, and
     * all the orcs went at the nearer -- the other hero stood alone. The orcs a hero has now (the chase table) weigh on him: past
     * an even share by more than one, 6 u more on his score for each (40 at most), so the horde splits about evenly and each
     * hero has his own; the one he swings at keeps his bonus. Log [SVSPLIT] every 10 s; TT_VS_OLDSVSPLIT=1: off */
    int spl_on = choose && !getenv("TT_VS_OLDSVSPLIT") && sv_hero(1) >= 0x10000u && sv_hero(1) != sv_hero(0), spl_n[2] = { 0, 0 }; static uint32_t spl_lt; static unsigned spl_moved;
    if (spl_on) for (i = 0; i < sv_nf; i++) if (sv_chase25[i].e && sv_chase25[i].e == sv_f[i].e) {
        if (sv_chase25[i].hero == sv_hero(0)) spl_n[0]++; else if (sv_chase25[i].hero == sv_hero(1)) spl_n[1]++; }
    if (spl_on && now - spl_lt >= 10000u) { spl_lt = now; tt_dbg("[SVSPLIT] t %u hero 1 has %d, hero 2 has %d (moved %u)\n", now, spl_n[0], spl_n[1], spl_moved); }
    svcl_wave_log();   /* (SVCLASS) */
    svpmx_log(now);   /* (SVPMX) */
    t = now;
    for (i = 0; i < sv_nf; i++) { uint32_t e = sv_f[i].e, c, want = 0; float bd = 1e9f;
        if (!sv_standing(e) || (coop_is_lurtz(e) && !(svlz_is(e) && e == sv_boss_e)) || (!sv_oldhunt25() && e == sv_boss_e && (!svbo2_on() || sv42_boss_on()))) { sv_f[i].stall_t = 0; sv_chase25[i].e = 0; svpmx_mt[i] = 0; svpmx_t0[i] = 0; continue; }   /* (SVPMX) a parked one forgets his seam; (SVBO2) the boss hunted too */
        if (!getenv("TT_VS_OLDSVHOVER") && !MEM8(e + 0x466u)) {
            /* (SVHOVER, jf4s) an orc held in the air (the user's video: orcs standing on nothing): the same height for 1.5 s
             * (not falling, not knocked) with the ground more than 1.5 u under his feet is set down on it */
            static float hz[SV_MAXF]; static uint32_t ht[SV_MAXF], hn; float z = MEMF(e + 0xF8), g;
            g = vs_ray(MEMF(e + 0xF0), MEMF(e + 0xF4), z + 0.3f, MEMF(e + 0xF0), MEMF(e + 0xF4), z - 30.0f);
            if (g >= 0.0f && g < 1.0f && (z + 0.3f) - (30.3f * g) < z - (sv_settle_on() ? 0.9f : 1.5f) && fabsf(z - hz[i]) < 0.05f) {   /* (SVSETTLE) 0.9: vs_set_position's 1.2 too */
                if (!ht[i]) ht[i] = now | 1u;
                else if (now - ht[i] >= 1500u) {
                    float gz = (z + 0.3f) - 30.3f * g;
                    if (getenv("TT_VS_SVLOG") && (hn++ % 20u) == 0u) tt_dbg("[SVHOVER] t %u orc %08X held at z %.2f, ground %.2f under him: set down (%u)\n", now, e, z, gz, hn);
                    if (sv_settle_on()) sv_settle_at(e, MEMF(e + 0xF0), MEMF(e + 0xF4), gz + 0.05f); else { float q[3]; q[0] = MEMF(e + 0xF0); q[1] = MEMF(e + 0xF4); q[2] = gz - 0.45f; sv_put(e, q); } ht[i] = 0;
                }
            } else ht[i] = 0;
            hz[i] = MEMF(e + 0xF8);
        }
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
                if (spl_on) {   /* (SVSPLIT) */
                    int mine = sv_chase25[i].e == e && sv_chase25[i].hero == h, his = sv_chase25[i].e == e && sv_chase25[i].hero == sv_hero(!w);
                    int load = spl_n[w] - mine, other = spl_n[!w] - his;
                    if (load > other + 1 && (getenv("TT_VS_OLDSVNEAR") || d > 4.0f || dz >= 2.5f)) candidate += fminf(40.0f, 6.0f * (float)(load - other - 1));
                    else if (load > other + 1) { static unsigned svnear_n; if (svnear_n++ < 30u || getenv("TT_VS_SVLOG")) tt_dbg("[SVNEAR] t %u enemy %08X hero %d at %.1f u: no share penalty (load %d other %d)\n", now, e, w + 1, d, load, other); }
                    /* (SVNEAR) the share penalty (up to 40 u) sent an orc after the far hero while the other stood
                     * at his back, within reach: "esta el enemigo detras tuyo y no se entera". A hero within 4 u is his, share or
                     * not. TT_VS_OLDSVNEAR=1: as jefes33 */
                }
                if (candidate < score) { score = candidate; bd = d * d; want = h; }
            }
            if (want && want != nearest && getenv("TT_VS_SVLOG"))
                tt_dbg("[CQ14W] t %u enemy %08X targets %08X at %.1f u over %08X at %.1f u\n",
                    now, e, want, sqrtf(bd), nearest, nearest_d);
            if (spl_on && want) {   /* (SVSPLIT) the counts follow the change */
                uint32_t was = sv_chase25[i].e == e ? sv_chase25[i].hero : 0;
                if (was != want) {
                    if (was == sv_hero(0)) spl_n[0]--; else if (was == sv_hero(1)) spl_n[1]--;
                    if (want == sv_hero(0)) spl_n[0]++; else spl_n[1]++;
                    if (was && want != nearest) ++spl_moved;
                }
            }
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
            if (!getenv("TT_VS_OLDSVREACT")) sv19_react(e,c,want,now);
            if (svwarg_step(i, e, c, want, bd, now)) continue;   /* (SVWARG) his own charge, bite and run */
            if (sv50b_step(i, e, c, want, bd, now)) continue;   /* (SV50BOSS) his own move, or not his turn */
            if (svpmx_step(i, e, c, want, bd, now)) continue;   /* (SVPMX) off the hero's pathmap: to the seam, or brought */
            if (svrole_step(i, e, c, want, bd, now)) continue;   /* (SVROLE) his kind's part, or an answer to the hero */
            if (svbomb_step(i, e, c, want, bd, now)) continue;   /* (SVBOMB) runs up, lights the fuse, goes off */
            if (getenv("TT_VS_SVGRAPH")) { static uint32_t bst[SV_MAXF], be[SV_MAXF];   /* (B25 research) */
                sv_gdump25(c);
                if (be[i] != e) { be[i] = e; bst[i] = ~0u; }
                if (bd < 25.0f && MEM32(c + 0x58) != bst[i]) {
                    tt_dbg("[BRAIN] %u e %08X G %08X state %d -> %u (%.1f s) d %.1f | in %08X:%08X hist %08X:%08X | 98 %08X 9C %08X A0 %08X 108 %X 23D %u 23E %u | anim %X %X\n", now, e, MEM32(c + 0x50), (int)bst[i], MEM32(c + 0x58), MEMF(c + 0x60), bd,
                        MEM32(c + 0x34), MEM32(c + 0x30), MEM32(c + 0x3C), MEM32(c + 0x38), MEM32(c + 0x98), MEM32(c + 0x9C), MEM32(c + 0xA0), MEM32(c + 0x108), MEM8(c + 0x23D), MEM8(c + 0x23E), MEM32(e + 0x408), MEM32(e + 0x41C));
                    bst[i] = MEM32(c + 0x58); } }
            if (svbow_step(i, e, c, want, bd, now)) continue;   /* (SVBOW) an archer with a clear shot: his own graph shoots */
            if (!getenv("TT_VS_SVNOWAKE") && (bd < 25.0f || !getenv("TT_VS_OLDSVW")) && svst_wake(e, MEM32(c + 0x58))) { static uint32_t wk[SV_MAXF];   /* (B25) idle 1/2 -> combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first */
                if (now - wk[i] >= 400u) { uint32_t inw = getenv("TT_VS_SVWAKE9") ? 9u : svst_wake(e, MEM32(c + 0x58)); wk[i] = now; sv_wakes25++;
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
                if (bd >= 14.0f || ords_blow(e, c, 0, now) || MEM32(c + 0x98) != want
                    || (f4e && !svst_circ(e, bs))) near_t[i] = 0;
                else if (!near_t[i]) near_t[i] = now | 1u;
                else if (!getenv("TT_VS_OLDC34F") && bd > (svaim_reach() ? 3.4f : 5.0f) && now - near_t[i] >= 700u) {   /* (C34F) too far to swing: walk in. (SVSWING) past 3.4 u, was 5: the blow reaches ~3.6 */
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
                    { extern int tt_sv_horde(void); if (!getenv("TT_VS_OLDC34F") && tt_sv_horde()) {   /* (C34F) the horde: more at once */
                        if (getenv("TT_VS_OLDLG1")) { cap = 10; gap = 250u; }
                        else {   /* (LG1) ... but by the wave, as the rest: the long bot runs had four heroes with 1500 down twice in
                                  * wave 1 (10 swinging at once every 0.25 s from the first wave, 34 blows on P1 in 55 s). Wave 1: 3
                                  * at once, 1 s apart; one more each wave, 10 from wave 8; the gap 2/3 of F4F's, 250 ms at least */
                            cap = 2 + wv; if (cap > (svhd_on() ? 14 : 10)) cap = svhd_on() ? 14 : 10; if (cap < 3) cap = 3;   /* (SVHARD) */
                            gap = (wv >= 10 ? 500u : 1400u - 90u * (uint32_t)(wv - 1)) * 2u / 3u; if (gap < 250u) gap = 250u;
                        } } }
                    if (!getenv("TT_VS_OLDG8D")) { int g8d = sv41_diff(); if (g8d == 2) { cap += 2; gap = gap * 7u / 10u; } else if (g8d == 0) { cap = cap > 1 ? cap - 1 : 1; gap = gap * 13u / 10u; } }   /* (G8D) the menu difficulty: how many swing together */
                    busy = sv_f4c_busy(want);
                    {   /* (SVBACK, 2026-12-21) one standing in the hero's back arc within 3.4 u swings past the turn-taking (one every 2 s a
                         * hero, cap + 1 at most): "esta el enemigo detras tuyo y no se entera". TT_VS_OLDSVBACK=1: off */
                        static uint32_t back_t[2]; static unsigned back_n;
                        if (!getenv("TT_VS_OLDSVBACK") && aim_on() && bd <= 3.4f && busy <= cap && now - back_t[hw] >= 2000u && aim_behind(want, e)) {
                            back_t[hw] = now; push_t[hw] = now - gap; ++aim_backs;
                            if (back_n++ < 40u || getenv("TT_VS_SVLOG")) tt_dbg("[SVBACK] t %u wave %d e %08X behind hero %d at %.1f u: swings (busy %d cap %d)\n", now, sv_wave, e, hw + 1, bd, busy, cap);
                            busy = -1000; } }
                    if (now - push_t[hw] >= gap && busy < cap) {
                        push_t[hw] = now; near_t[i] = 0;
                        if (svaim_reach()) { aim_turn(e, want, 1000u, 1000.0f); ++aim_snaps; }   /* (SVSWING) faces him as the blow starts */
                        if (!f4e || getenv("TT_VS_F4C53")) { tt_gcall(0x00053EE0u, c, 0, NULL); MEM32(c + 0xA0) = want; }
                        else { uint32_t in = getenv("TT_VS_F4CIN") ? (uint32_t)atoi(getenv("TT_VS_F4CIN")) : 0x14u;   /* (F4E) the graph's attack edge */
                            ct_blow(e, want, now, 0); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); after_e[i] = e;   /* (SVCONTACT) */
                            if (f4f && !getenv("TT_VS_F4FNOA0")) MEM32(c + 0xA0) = want; }   /* (F4F) the attack target too */
                        if (getenv("TT_VS_SVLOG")) tt_dbg("[F4C] push e %08X d %.1f state %u busy %d cap %d wave %d\n", e, bd, MEM32(c + 0x58), busy, cap, wv);
                    }
                }
            }
            if (!getenv("TT_VS_OLDG7S") && !getenv("TT_VS_SVNOWAKE")) {   /* (G7S) the wave's tail: the last 3, or 15 s without a kill -> whoever is within 30 u walks in and swings, no turn-taking */
                static uint32_t g7s_kt, g7s_walk[SV_MAXF], g7s_push[SV_MAXF]; static int g7s_k = -1, g7s_w = -1; static unsigned g7s_n;
                if (sv_kills != g7s_k || sv_wave != g7s_w) { g7s_k = sv_kills; g7s_w = sv_wave; g7s_kt = now; }
                /* (G7Q) "15 s without a kill" only in the wave's tail (a third left, 4 at least): the long bot runs had it in the
                 * middle of a wave of captains (22 left, two heroes swamped, no kill) -- then every orc within 30 u swung at once,
                 * no turn-taking, and both heroes fell in 30 s with no kill at all */
                int g7q_left = sv_need - sv_kills, g7q_tail = getenv("TT_VS_OLDG7Q") || g7q_left <= (sv_need / 3 > 4 ? sv_need / 3 : 4);
                if (sv_need > 0 && (g7q_left <= 3 || (now - g7s_kt >= 15000u && g7q_tail)) && bd < 30.0f && !ords_blow(e, c, 0, now)) {
                    int g7s_did = 0;
                    if (bd > (svaim_reach() ? 3.4f : 4.0f)) { if (now - g7s_walk[i] >= 1000u) { g7s_walk[i] = now; ia1_chase(c, e, want, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++; g7s_did = 1; } }
                    else if (MEM32(c + 0x98) == want && now - g7s_push[i] >= 1200u) { uint32_t in = 0x14u; g7s_push[i] = now; if (svaim_reach()) { aim_turn(e, want, 1000u, 1000.0f); ++aim_snaps; } MEM32(c + 0xA0) = want; ct_blow(e, want, now, 0); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); g7s_did = 2; }
                    if (g7s_did && !(g7s_n++ & 31u)) tt_dbg("[G7S] t %u e %08X d %.1f left %d quiet %u ms: %s (n %u)\n", now, e, bd, sv_need - sv_kills, now - g7s_kt, g7s_did == 1 ? "walk in" : "swing", g7s_n);
                }
            }
            if (svai_on()) svai_step(i, e, c, want, bd, now);   /* (SVDIR) nobody stands about */
            if (MEM32(c + 0x98) != want) engage = 1;   /* (0x53AE0 would hide the change from the brain) */
            if (sv_chase25[i].e != e || sv_chase25[i].c != c || sv_chase25[i].hero != want) engage = 1;
            else if (now - sv_chase25[i].t >= (bd>6.0f && !getenv("TT_VS_OLDSVREACT") ? 1500u : 4000u)) {
                float advance = sv_chase25[i].distance - bd;
                /* A target already within swing range and actively fighting is
                   expected to stop advancing. Do not restart its engagement. */
                int fighting = !getenv("TT_VS_OLDCQ14Q") && bd <= 4.5f &&
                    fabsf(MEMF(e + 0xF8u) - MEMF(want + 0xF8u)) < 2.8f &&
                    (MEM32(c + 0x108u) || svst_charge(e, MEM32(c + 0x58u)));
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
                    if (svst_stand(e, MEM32(c + 0x58u)) && !getenv("TT_VS_OLDSVW10")) { uint32_t in5w = 5u;   /* (SVW10) 45 of 84 passive orcs that did not move sat in state 10: out to the hub, and held there */
                        MEM32(c + 0x38) &= ~0x20u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in5w); svw10_hold(e, c, now, bd, want); }
                    svbo2_pm_join(e, want); svbo2_passive(i, e, want, bd, 1);   /* (SVBO2) */
                }
                else svbo2_passive(i, e, want, bd, 0);
                sv_chase25[i].distance = bd; sv_chase25[i].t = now;
            }
            if (!getenv("TT_VS_OLDSVAM3") && MEM32(c + 4) == e && MEM32(c + 0x98u) == want && MEM32(c + 0xACu) != 3u && !(MEM32(c) & 0x68000u)) {
                /* (SVAM3) the campaign AI (0xB7DA0/0xB8000, every frame) holds input 6 -- hub 8, chase and fight -- only while
                 * the brain's mode c+0xAC is 3, the mode the campaign's attack order 0xC6010 gives; mode 1 (ours, and what an ally's message
                 * 0x1A writes back) sends input 8 and walks to a spot, and the Uruk hub drops to 10: the passive orcs */
                static unsigned am3n; uint32_t m0 = MEM32(c + 0xACu); MEM32(c + 0xACu) = 3u; ++am3n;
                if (am3n <= 40u || (getenv("TT_VS_SVLOG") && (m0 != 2u || am3n % 200u == 0u))) tt_dbg("[SVAM3] t %u e %08X hero %08X mode %u -> 3 state %u n %u\n", now, e, want, m0, MEM32(c + 0x58u), am3n);
            }
            if (engage && svbo2_on() && sv_chase25[i].e != e && bd > 3.6f && MEM32(c + 4) == e) {   /* (SVBO2) his first engage: walking at once */
                ia1_chase(c, e, want, 0, getenv("TT_VS_SVNOSIDE") ? 0u : 1u); sv_moves25++; ++svbo2_walks; }
            if (engage) {
                { uint32_t a[4]; a[0] = want; a[1] = 0x42C80000u; a[2] = getenv("TT_VS_OLDSVAM3") ? 1u : 3u; a[3] = 0x41200000u;   /* hero, 100.0, 1, 10.0: message 0x1A; (SVAM3) mode 3 */
                  if (getenv("TT_VS_SVREL") && MEM32(c + 0xB4) != want) tt_gcall(0x00054C00u, c, 1, &want);   /* relation (ret 4) */
                  sv_pm_join25(e, want); MEM32(c + 0x9C) = 0; tt_gcall(0x00054410u, c, 4, a); set++;
                  if (!getenv("TT_VS_SVNOALERT") && !getenv("TT_VS_SVNOIN8")) { uint32_t in8 = 8u, k;   /* the alert, as 0x54C50 loc_00054DDF */
                      tt_gcall(0x00055C70u, c + 0x20u, 1, &in8);
                      if (!getenv("TT_VS_OLDSVAM3")) { uint32_t in6 = 6u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in6); }   /* (SVAM3) the hub held this frame too */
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
                int g = !getenv("TT_VS_OLDF4G") && !sv44_play(), circ = svst_circ(e, gs);
                sv_f4g_reach = g ? (getenv("TT_VS_F4GBLOWD") ? (float)atof(getenv("TT_VS_F4GBLOWD")) : 3.6f) : 2.5f;
                sv_f4g_gap = 1500u;
                if (g) { int wv = sv_wave > 0 ? sv_wave : 1; sv_f4g_gap = wv >= 13 ? 900u : 1500u - 50u * (uint32_t)(wv - 1); }
                sv_f4g_gap = svcl_gap(e, sv_f4g_gap);   /* (SVCLASS) brutes slow, swift ones quick */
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
                        if (sv_chase25[i].od - bd < 1.0f && !getenv("TT_VS_SVNOEXIT5") && svst_leave(e, MEM32(c + 0x58))) { uint32_t in5 = 5u;
                            MEM32(c + 0x38) &= ~0x20u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in5); sv_exits25++; sv_chase25[i].pend = now | 1u;   /* (B25) graph t102: input 5 -> hub 8 */
                            svw10_hold(e, c, now, bd, want);   /* (SVW10) and input 6 keeps him on the hub */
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
    uint32_t pause_death,react_sent;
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
    float trp_from[2], trp_prev[2]; int trp_set, trp_walked;   /* (SVTRAP2) where the watch began, the last tick, whether he walked off his site */
    float j_at[3]; int j_set;   /* (SVJUMP) where it stood the last tick */
    int pulling, long_ingress;
    int badput;   /* (SVBADPUT) puts that never took */
    int hold_n;   /* (SVSEENPARK) parks put off while in view */
    uint32_t unseen_t; int32_t unseen_hp; int unseen_n, unseen_wave;   /* (SVUNSEEN) in view but not drawn: since when, its life then, strikes this wave */
    uint32_t frz_t, frz_st, frz_po; int32_t frz_hp; int frz_n, frz_wave; uint32_t frz_last, frz_c0, frz_c1, frz_still; float frz_at[2];   /* (SVFROZEN, SVFROZEN2) state, pose and life unchanged by a hero: since when, strikes */
    int state, saved, counted, scaled; int32_t hp0, hp;
    sv26_weapon26 *weapons; struct sv26_enemy26 *next;
} sv26_enemy26;
typedef struct { unsigned level; int zone; float p[3]; } sv26_seed26;
/* First row of each label is its explicit start/checkpoint. Corridor rows
 * share labels: they never add an unlock. Z is an anchor, verified by ray. */
#define SVSEEDS_OFF(l) ((unsigned)(l) | 0x100u)   /* (SVSEEDS) a row no level matches until checked */
static sv26_seed26 sv26_seeds26[] = {   /* (SVSEEDS) not const: svseeds_tick() switches its rows on and off */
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
    {11,3,{25.0f,-53.0f,25.2f}}, {11,3,{-12.0f,-10.0f,30.3f}},
    /* (SVSEEDS) extra wave sites, last so no index above moves; held off (SVSEEDS_OFF: a level no map has) until svseeds_tick()
     * checks them on the loaded level, and for good with TT_VS_OLDSVSEEDS=1. Never the first row of a zone. */
    {SVSEEDS_OFF(4),2,{224.0f,-123.0f,-12.00f}}, {SVSEEDS_OFF(4),2,{280.0f,-95.0f,-13.61f}},
    {SVSEEDS_OFF(4),3,{477.0f,-116.0f,-23.54f}},
    {SVSEEDS_OFF(5),2,{-7.5f,-230.0f,29.37f}},
    /* (SVROHAN) 16ROHAN1 (level 7), only read while svrohan_on(): cruce -> norte -> oeste -> sur -> este, first row per
     * zone its checkpoint. Every row is floor of P1's walkable piece (WALKDUMP survwf); the last row (the campaign start,
     * east wing) is there for the phase map: without it ~760 cells of the east ramp label as the cruce but are walked to
     * only through the east (svrohan_check.py) */
    {7,1,{24.0f,84.0f,16.80f}}, {7,1,{32.0f,61.0f,16.93f}},
    {7,2,{-54.0f,216.0f,0.89f}}, {7,2,{-35.0f,185.0f,0.70f}},
    {7,3,{-130.0f,20.0f,10.25f}}, {7,3,{-126.0f,24.0f,10.32f}},
    {7,4,{-28.0f,-172.0f,30.32f}}, {7,4,{-42.0f,-157.0f,30.32f}},
    {7,5,{128.0f,-26.0f,59.52f}}, {7,5,{124.0f,-43.0f,57.91f}},
    {7,5,{115.18f,137.51f,71.79f}}
};
/* (SVSEEDS) the phase map stays the old table: an extra row would pull up to ~1.900 floor cells of Amon Hen into the
 * next phase (WALKDUMP survXL, svseeds_relabel.py), and sv26_open_point walls the heroes by that map too */
static unsigned char svseeds_skip26[sizeof sv26_seeds26 / sizeof sv26_seeds26[0]];
static const float *svseeds_labelp26[sizeof sv26_seeds26 / sizeof sv26_seeds26[0]];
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
static int svrohan_on(void)   /* (SVROHAN) 16ROHAN1 Survival by five phases; TT_VS_OLDSVROHAN=1: the old free arena */
{ static int v = -1; if (v < 0) v = getenv("TT_VS_OLDSVROHAN") == NULL; return v; }
static int sv26_on(void)
{
    unsigned li;
    if (!sv_on()) return 0;
    li = MEM32(0x1BB2A4u);
    if (sv26_policy_level26 != coop_level_n) {
        sv26_policy_level26 = coop_level_n;
        sv26_policy26 = sv26_option26("TT_VS_OLD26", 0, 0, 1) != 1;
        tt_dbg("[SV26] policy level %u B26 %d\n", coop_level_n, sv26_policy26);
        if (li == 7u) tt_dbg("[SVROHAN] level 7 %s phases 5\n", svrohan_on() && sv26_policy26 ? "on" : "off");
    }
    return sv26_policy26 && ((li == 3u && getenv("TT_VS_SVBALIN")) || li == 4u || li == 5u || li == 9u || li == 10u || li == 11u
        || (li == 7u && svrohan_on()));
}
static int sv26_total26(void)
{ unsigned li = MEM32(0x1BB2A4u); return li == 3u ? 3 : li == 4u || li == 5u || li == 7u ? 5 : li == 9u ? 4 : 3; }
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
        if (svseeds_skip26[i]) continue;   /* (SVSEEDS) an extra wave site never draws the phase map */
        { const float *sp = svseeds_labelp26[i] ? svseeds_labelp26[i] : s->p;   /* (SVSEEDS) a moved row keeps its old spot here */
        dx = p[0] - sp[0]; dy = p[1] - sp[1]; dz = p[2] - sp[2]; }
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
    { extern int tt_sv_horde(void); if (tt_sv_horde()) {   /* (C34H) the whole wave */
        int hc = sv26_option26("TT_VS_SV26CAP", tt_sv_horde(), 1, SV_MAXF);
        if (!getenv("TT_VS_OLDLG2") && !getenv("TT_VS_SV26CAP")) {   /* (LG2) by the wave: the long bot runs had all 64 up in wave 1 (12 kills
                                                                       * wanted), 10-11 on one hero, both lives gone in wave 1. 8 + 4 a wave */
            int wc = 8 + 4 * (sv_wave > 0 ? sv_wave : 1); if (wc < hc) hc = wc; }
        return hc; } }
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
/* (SVGR) an actor the bad-ground test above calls off the floor, before it is hidden (SV) or sent back (CQ): the long bot runs
 * had 454 orcs a game hidden so, most of them 3 s after coming in and in a fight (vanishing in front of the heroes, back 80 u
 * away, and in 0.8 s back at the heroes again), and in Conquest one Isengard soldier sent back 60 u 277 times, so his side
 * could not advance. The test's ray (z+1 -> z-3) at his feet against the heroes' at theirs, the same height 11 u away: the
 * heroes had the floor at their feet, the actor two kinds of none -- (a) floating 5 u up (the floor 5 u below) or 2 u under
 * a floor above; (b) no floor within 5 up and 10 down at all, the heroes a few units off on one. (a) is put on that floor;
 * (b), with a hero within 30 u at its height (1.5) standing on one, counts as ground. Returns 1 put on the floor, 2 good
 * enough, 0 bad (as before). The hero test first: put on a floor 2 u above, an orc fighting heroes on the same level
 * would stand on an arch. The same one three times in 30 s: 0. TT_VS_OLDSVGR=1: off */
/* (SVSETTLE, 2026-12-20; from the CQ session's CQGND) vs_set_position leaves an actor at floor + 1.2 u (TT_VS_PLACEUP: a hero drops it,
 * an orc does not, he walks on floating at that height): the game's SetPosition at z itself, and every copy of his place */
static int sv_settle_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVSETTLE"); return v; }
static void sv_settle_at(uint32_t e, float x, float y, float z)
{
    if (e && e == vs_put_watch) vs_put_hit = 1;   /* (SVBOSSWARP) */
    uint32_t a3[3], sp = esp, r0 = eax, r1 = ecx, r2 = edx, b = MEM32(e + 0x494u); int k;
    memcpy(&a3[0], &x, 4); memcpy(&a3[1], &y, 4); memcpy(&a3[2], &z, 4);
    tt_gcall(0x000865D0u, e, 3, a3);
    esp = sp; eax = r0; ecx = r1; edx = r2;
    for (k = 0; k < 3; k++) {
        MEM32(e + 0x90u + 4u * k) = MEM32(e + 0x130u + 4u * k) = MEM32(e + 0x140u + 4u * k) = a3[k]; vs_put628(e, (uint32_t)k, a3[k]);
        if (b >= 0x80000000u && b < 0x88000000u) MEM32(b + 0xE8u + 4u * k) = a3[k];
    }
    MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
}
/* (SVGRDEEP, J36 2026-12-21) An orc knocked down on Amon Hen's slopes (x 130-180, y -140..-173) ends 1.1-6 u under the
 * floor the heroes stand on, often on a cell off the walk union (0/-1). SVGR's snap needs a walkable cell and casts its ray
 * from only 3 u over the orc, so it misses, and the orc is parked as "invalid_ground", re-admitted ~105 u off and brought
 * back by SVTAIL1, over and over (J36 sv_duo: 21 such parks, SVTAIL1 n 138, a wave's last orc 42 s away). Now, when a live
 * hero stands within 30 u and 0.3-6 u over the orc, the floor is looked for from over the hero's height, at the orc's
 * spot and then on the way to the hero, a walkable cell with room over it and within 2 u of the hero's height; the orc
 * is set down there. 6 a 30 s an orc. TT_VS_OLDSVGRDEEP=1: as before. Log [SVGRDEEP] */
static int svgr_deep(uint32_t e, const float *p)
{
    static uint32_t de[32], dt[32]; static unsigned dn[32], lg, miss;
    int h, k = (int)((e >> 4) & 31u), best = -1, s; float bd = 900.0f, hx = 0, hy = 0, hz = 0;
    if (getenv("TT_VS_OLDSVGRDEEP") || e < 0x10000u || e == coop_first_char || e == coop_p2) return 0;
    if (de[k] != e || coop_now() - dt[k] > 30000u) { de[k] = e; dt[k] = coop_now(); dn[k] = 0; }
    if (dn[k] >= 6u) return 0;
    for (h = 0; h < vs_nslots(); h++) { uint32_t a = vs_actor(h); float dx, dy, dz, d2;
        if (a < 0x10000u || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - p[0]; dy = MEMF(a + 0xF4) - p[1]; dz = MEMF(a + 0xF8) - p[2]; d2 = dx * dx + dy * dy;
        if (d2 < bd && dz > 0.3f && dz < 6.0f) { bd = d2; best = h; hx = MEMF(a + 0xF0); hy = MEMF(a + 0xF4); hz = MEMF(a + 0xF8); }
    }
    if (best < 0) return 0;
    if (vs_union_walk(p[0], p[1]) == 1) {   /* (on a walk cell: only when there is floor over him -- buried -- not a floor the ray
                                            * misses under an orc standing well, SVGRZ's case) */
        float o = vs_ray(p[0], p[1], hz + 2.5f, p[0], p[1], p[2] + 0.2f);
        if (!(o >= 0.0f && o < 1.0f)) return 0;
    }
    for (s = 0; s < 5; s++) {
        static const float fr[5] = { 0.0f, 0.25f, 0.5f, 0.75f, 0.9f };
        float x = p[0] + (hx - p[0]) * fr[s], y = p[1] + (hy - p[1]) * fr[s], top = hz + 2.5f, bot = hz - 3.0f, f, z, g[3];
        if ((x - hx) * (x - hx) + (y - hy) * (y - hy) < 1.0f) break;   /* (not on the hero) */
        if (vs_union_walk(x, y) != 1) continue;
        f = vs_ray(x, y, top, x, y, bot);
        if (!(f >= 0.0f && f < 1.0f)) continue;
        z = top + (bot - top) * f;
        if (fabsf(z - hz) > 2.0f) continue;
        {   float r = vs_ray(x, y, z + 0.15f, x, y, z + 2.2f); if (r >= 0.0f && r < 1.0f) continue; }   /* (room over it) */
        g[0] = x; g[1] = y; g[2] = z + 0.05f; dn[k]++;
        if (sv_settle_on()) sv_settle_at(e, g[0], g[1], g[2]); else vs_set_position(e, g);
        MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
        if (lg++ < 200u || getenv("TT_VS_SVLOG")) tt_dbg("[SVGRDEEP] t %u e %08X at %.1f %.1f %.1f (cell %d), P%d %.1f u off %.1f u over: set at %.1f %.1f %.2f (step %d), n %u\n",
            coop_now(), e, p[0], p[1], p[2], vs_union_walk(p[0], p[1]), best + 1, sqrtf(bd), hz - p[2], g[0], g[1], g[2], s, dn[k]);
        return 1;
    }
    if (miss++ < 60u) tt_dbg("[SVGRDEEP] t %u e %08X at %.1f %.1f %.1f: P%d %.1f u off %.1f u over, no floor on the way: as before\n",
        coop_now(), e, p[0], p[1], p[2], best + 1, sqrtf(bd), hz - p[2]);
    return 0;
}
static int vs_ground_rescue(uint32_t e, const float *p)
{
    static uint32_t re[32], rt[32], rzt[32]; static unsigned rn[32], lg, lgz; static float rz[32];
    float f, g[3]; int h, k = (int)((e >> 4) & 31u);
    if (getenv("TT_VS_OLDSVGR") || e < 0x10000u) return 0;
    if (re[k] != e || coop_now() - rt[k] > 30000u) { re[k] = e; rt[k] = coop_now(); rn[k] = 0; rzt[k] = 0; }
    /* (a snap counts, a keep does not) */
    for (h = 0; h < vs_nslots(); h++) { uint32_t a = vs_actor(h); float dx, dy, hz;
        if (a < 0x10000u || (int32_t)MEM32(a + 0x2FC) <= 0) continue;
        dx = MEMF(a + 0xF0) - p[0]; dy = MEMF(a + 0xF4) - p[1]; hz = MEMF(a + 0xF8);
        if (dx * dx + dy * dy < 900.0f && fabsf(hz - p[2]) < 1.5f && vs_ray(MEMF(a + 0xF0), MEMF(a + 0xF4), hz + 1.0f, MEMF(a + 0xF0), MEMF(a + 0xF4), hz - 3.0f) < 1.0f) {
            if (lg++ < 200u || getenv("TT_VS_SVLOG")) tt_dbg("[SVGR] t %u e %08X at %.1f %.1f %.1f: no floor seen, P%d %.1f u off at its height on one: kept, n %u\n",
                coop_now(), e, p[0], p[1], p[2], h + 1, sqrtf(dx * dx + dy * dy), rn[k]);
            return 2;
        }
    }
    if (rn[k] < 3u && vs_union_walk(p[0], p[1]) == 1 && (f = vs_ray(p[0], p[1], p[2] + 3.0f, p[0], p[1], p[2] - 8.0f)) < 1.0f) {
        g[0] = p[0]; g[1] = p[1]; g[2] = p[2] + 3.0f - 11.0f * f + 0.05f;
        if (fabsf(g[2] - p[2]) > 0.3f) {
            rn[k]++; if (sv_settle_on() && e != coop_first_char && e != coop_p2) sv_settle_at(e, g[0], g[1], g[2]); else vs_set_position(e, g); MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;   /* (SVSETTLE) on the floor, not 1.2 over it */
            if (lg++ < 200u || getenv("TT_VS_SVLOG")) tt_dbg("[SVGR] t %u e %08X at %.1f %.1f: z %.2f -> %.2f (the floor), n %u\n", coop_now(), e, p[0], p[1], p[2], g[2], rn[k]);
            return 1;
        }
    }
    if (svgr_deep(e, p)) return 1;   /* (SVGRDEEP) sunk under the hero's floor, or off the walk cells */
    /* (SVGRZ) No floor seen, yet standing: the ray misses floors the game itself walks on (Amon Hen solo: 365 orcs
     * hidden in 22 min, half of them in a fight, all on walkable cells, none falling). Only an orc whose height drops
     * (more than 4 u between two checks, or 25 u under the lowest hero) is really falling through the world: that one
     * goes as before. The first check only notes the height. TT_VS_OLDSVGRZ=1: off */
    if (!getenv("TT_VS_OLDSVGRZ") && vs_union_walk(p[0], p[1]) == 1) {
        float lz = 1e9f; uint32_t t = coop_now();
        for (h = 0; h < vs_nslots(); h++) { uint32_t a = vs_actor(h);
            if (a >= 0x10000u && (int32_t)MEM32(a + 0x2FC) > 0 && MEMF(a + 0xF8) < lz) lz = MEMF(a + 0xF8); }
        if (lz > 1e8f || p[2] > lz - 25.0f) {
            int fell = rzt[k] && t - rzt[k] < 8000u && rz[k] - p[2] > 4.0f, first = !rzt[k] || t - rzt[k] >= 8000u;
            float was = rz[k];
            rz[k] = p[2]; rzt[k] = t | 1u;
            if (!fell) {
                if (lgz++ < 300u) tt_dbg("[SVGRZ] t %u e %08X at %.1f %.1f %.1f: no floor seen, %s: kept\n", t, e, p[0], p[1], p[2],
                    first ? "height noted" : (fabsf(was - p[2]) < 0.6f ? "height steady" : "not falling"));
                return 2;
            }
            if (lgz++ < 300u) tt_dbg("[SVGRZ] t %u e %08X at %.1f %.1f %.1f: fell %.1f u: as before\n", t, e, p[0], p[1], p[2], was - p[2]);
        }
    }
    return 0;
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
    if (!getenv("TT_VS_OLDSVGROUND")) {
        /* (SVGROUND, jf4s) the first hit down is the highest surface: the ruins' arches and walls (z 6-12 at Amon Hen; the
         * user's video: orcs standing in the air, on the arches). Every surface under the column is tried and the one
         * nearest the asked height (the hero's ground) is taken */
        float ref = p[2], best = top + (bottom - top) * f, z = best; int k;
        for (k = 0; k < 4; k++) {
            float t2 = z - 0.6f, g;
            if (!(t2 > bottom + 0.2f)) break;
            g = vs_ray(p[0], p[1], t2, p[0], p[1], bottom);
            if (!(g >= 0.0f && g < 1.0f)) break;
            z = t2 + (bottom - t2) * g;
            {   /* a floor has room above it (an arch's underside, or the inside of a wall, has stone at once) */
                float h = vs_ray(p[0], p[1], z + 0.15f, p[0], p[1], z + 2.2f);
                if (h >= 0.0f && h < 1.0f) continue;
            }
            if (fabsf(z - ref) < fabsf(best - ref)) best = z;
        }
        p[2] = best + 0.05f;
    } else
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
static int sv_a10ns_far;   /* (A10NS) set: past 20 s with no site, a spot 30 u or more from every hero may be in view */
static int sv26_seen(const float *p)
{
    extern int tt_split_on_now(void), tt_split_marks_views(void), tt_split_mark_v;
    if (sv_a10ns_far) { int w, away = 1; for (w = 0; w < (sv_solo() ? 1 : 2); w++) if (!(sv26_distance(p, w) >= 30.0f)) away = 0; if (away) return 0; }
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
static struct { float p[3]; unsigned lv; uint32_t t, life; int hits; } sv_r3_ban[32]; static unsigned sv_r3_n;   /* (REV3S) spots where an orc was trapped */
/* (SVBAN) REV3S banned those spots for the whole level, for good (and across matches on the same level: coop_level_n
 * stays). "Trapped" also fires on an orc that only stood idle, so a good site got banned too; up to 32 spots of 8 u
 * piled up and the longer one played, the fewer sites were left: more [SV26] reject / no_site, then the fallbacks
 * (F4E, A10NS) put orcs nearer and in view -- "the more you play, the worse it gets". Now a ban lasts life ms
 * (90 s trapped, 180 s bad ground); the same spot banned a 3rd time stays banned for the level.
 * TT_VS_OLDSVBAN=1: as before. */
static void sv_r3_trap2(const float *q, uint32_t life)
{
    unsigned k, n = sv_r3_n < 32u ? sv_r3_n : 32u; uint32_t now = coop_now() | 1u;
    if (!getenv("TT_VS_OLDSVBAN")) for (k = 0; k < n; k++) if (sv_r3_ban[k].lv == coop_level_n) {
        float dx = q[0] - sv_r3_ban[k].p[0], dy = q[1] - sv_r3_ban[k].p[1];
        if (dx * dx + dy * dy < 64.0f && fabsf(q[2] - sv_r3_ban[k].p[2]) < 5.0f) {
            ++sv_r3_ban[k].hits; sv_r3_ban[k].t = now; if (life > sv_r3_ban[k].life) sv_r3_ban[k].life = life;
            if (getenv("TT_VS_SVLOG")) tt_dbg("[SVBAN] again t %u at %.1f %.1f %.1f hits %d%s\n", now, q[0], q[1], q[2], sv_r3_ban[k].hits, sv_r3_ban[k].hits >= 3 ? " (for the level)" : "");
            return; } }
    k = sv_r3_n++ % 32u; memcpy(sv_r3_ban[k].p, q, sizeof sv_r3_ban[k].p); sv_r3_ban[k].lv = coop_level_n;
    sv_r3_ban[k].t = now; sv_r3_ban[k].life = life; sv_r3_ban[k].hits = 1;
}
static void sv_r3_trap(const float *q) { sv_r3_trap2(q, 90000u); }
static int sv_r3_banned(const float *p)
{
    unsigned k, n = sv_r3_n < 32u ? sv_r3_n : 32u; uint32_t now = coop_now(); int old = getenv("TT_VS_OLDSVBAN") != NULL;
    if (getenv("TT_VS_OLDREV3S")) return 0;
    for (k = 0; k < n; k++) if (sv_r3_ban[k].lv == coop_level_n && (old || sv_r3_ban[k].hits >= 3 || now - sv_r3_ban[k].t < sv_r3_ban[k].life)) {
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
    if (!getenv("TT_VS_OLDSVBADPUT") && s->f4j_set && s->state == SV26_ACTIVE && !s->b45_contact && s->b45_admit
        && coop_now() - s->b45_admit < 6000u && strcmp(why, "far_3s") == 0) {   /* (SVBADPUT) admitted at a site, 3 s later far off
        * and/or deep under it: L8 coop Amon Hen, an old captain admitted 87 times in a row in wave 4, each time parked at 94.5 -67
        * 3 s later, sinking from z -134 to -200. Twice and he is left out for good */
        float ax = MEMF(e + 0xF0) - s->f4j_at[0], ay = MEMF(e + 0xF4) - s->f4j_at[1];
        if (ax * ax + ay * ay > 20.0f * 20.0f || MEMF(e + 0xF8) < s->f4j_at[2] - 15.0f) {
            ++s->badput;
            tt_dbg("[SVBADPUT] t %u e %08X admitted at %.1f %.1f %.1f, %u ms later at %.1f %.1f %.1f (n %d)%s\n", coop_now(), e,
                s->f4j_at[0], s->f4j_at[1], s->f4j_at[2], coop_now() - s->b45_admit, MEMF(e + 0xF0), MEMF(e + 0xF4), MEMF(e + 0xF8), s->badput,
                s->badput >= 2 ? ": left out" : "");
        }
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
    s->state = SV26_PARKED; s->far = 0; s->hold_n = 0;
    if ((sv44_play() || getenv("TT_VS_SVS2RECOVERY")) && strcmp(why, "maintain") != 0 &&
        sv26_nearest26((float[3]){MEMF(e + 0xF0u), MEMF(e + 0xF4u), MEMF(e + 0xF8u)}) <= 15.0f)
        sv48_hide(s);
    if (e == sv_boss_e) { sv13g_keep(e); sv_boss_e = 0; sv_boss_missing = 0; }
}
/* (SVSEENPARK) the bot runs: 278 of 539 'trapped' parks (REV3S) were in view, 23 u off on average (4-117): an orc gone before
 * the player's eyes. In view and within 60 u: not yet, sent at the nearest hero once more; 3 times and he goes anyway.
 * TT_VS_OLDSVSEENPARK=1: off */
/* (SVCLOSEDNEAR) the Westfold runs: 292 of 431 'closed' parks were within 20 u of a hero (the boss three times, full life).
 * Zones are the nearest seed, so 15 u off a hero can read as a shut zone, and a hero who goes down drops out of the
 * reachable count at once. A foe on known ground within 30 u of any hero, standing or down, stays.
 * TT_VS_OLDSVCLOSEDNEAR=1: off */
static int sv_closed_near(const float *p)
{
    static unsigned n;
    if (getenv("TT_VS_OLDSVCLOSEDNEAR") || sv26_zone(p) <= 0 || sv26_nearest26(p) >= 30.0f) return 0;
    if (n++ < 40u || !(n % 500u)) tt_dbg("[SVCLOSEDNEAR] t %u wave %d zone %d (reachable %d) at %.1f %.1f %.1f, %.1f u from a hero: kept (n %u)\n",
        coop_now(), sv_wave, sv26_zone(p), sv26_reachable26(), p[0], p[1], p[2], sv26_nearest26(p), n);
    return 1;
}
/* (SVNEARKEEP, 2026-12-22) the J39 bot hour: 47 live orcs parked 'standoff' 9 u off the hero on average, every one behind the
 * camera: the orc at your back was gone. Within 15 u an unseen orc is now brought in like a seen one (sv_f4m_step, over checked
 * ground) and parked only if he cannot be moved for 8 s; 'idle', 'trapped' and 'stuck' there are put off once the same way.
 * TT_VS_OLDSVNEARKEEP=1: as before. Log [SVNEARKEEP] */
static int sv_nearkeep_on(void) { return !getenv("TT_VS_OLDSVNEARKEEP"); }
static void sv_nearkeep(sv26_enemy26 *s, const float *p, const char *why)
{
    static unsigned n; float d; int who = 0; uint32_t h = sv_tail_hero(s->e, &d, &who);
    if (h) sv_tail_chase(s->e, h);
    if (n++ < 60u || !(n % 200u)) tt_dbg("[SVNEARKEEP] t %u wave %d e %08X %s unseen at %.1f u: brought in, not parked (n %u)\n",
        coop_now(), sv_wave, s->e, why, sv26_nearest26(p), n);
}
static int sv_seen_hold(sv26_enemy26 *s, const float *p, const char *why)
{
    uint32_t h; float d; int who = 0;
    if (sv_nearkeep_on() && !getenv("TT_VS_OLDSVSEENPARK") && !getenv("TT_VS_OLDF4M") && !sv44_play()
        && s->hold_n < 1 && !sv26_seen(p) && sv26_nearest26(p) <= 15.0f) {   /* (SVNEARKEEP) */
        ++s->hold_n; s->f4m_go = coop_now() | 1u; s->f4m_hp = (int32_t)MEM32(s->e + 0x2FC);
        sv_nearkeep(s, p, why);
        return 1;
    }
    if (getenv("TT_VS_OLDSVSEENPARK") || s->hold_n >= 3 || !sv26_seen(p) || sv26_nearest26(p) >= 60.0f) return 0;
    ++s->hold_n;
    h = sv_tail_hero(s->e, &d, &who);
    if (h) sv_tail_chase(s->e, h);
    { static unsigned n; if (n++ < 60u || !(n % 200u)) tt_dbg("[SVSEENPARK] t %u wave %d e %08X %s in view at %.1f u: put off (%d, n %u)\n",
        coop_now(), sv_wave, s->e, why, sv26_nearest26(p), s->hold_n, n); }
    return 1;
}
static void sv_badput_mark(uint32_t e)   /* (SVBADPUT) from sv_tail_bring */
{
    sv26_enemy26 *s = sv26_find26(e); if (!s) return;
    s->badput = 2;
    /* A boss no put can move (Westfold L8: brought 20 times, walking on 160 u from the heroes): out,
     * SV13G hands his health to the next captain, as when one falls under the map. TT_VS_OLDSVBADPARK=1: only not waited for */
    if (e == sv_boss_e && s->state == SV26_ACTIVE && !getenv("TT_VS_OLDSVBADPARK")) sv26_park26(s, "badput");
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
static int sv19_ghost(uint32_t e)
{
    sv26_enemy26 *s=sv26_find26(e);
    uint32_t now=coop_now(),age,dead;
    if (!s || s->state!=SV26_ACTIVE || !sv19_pause_ms) return 0;
    age=s->b45_admit?now-s->b45_admit:0;
    dead=s->pause_death?s->pause_death:s->dead;
    if ((dead && (int32_t)(dead-sv_wave_t0)<0) || (now-sv_wave_t0<500u && age>sv19_pause_ms)) {
        tt_dbg("[SVGHOSTKILL] e %08X wave %d age_ms %u pause_ms %u score only\n",e,sv_wave,age,sv19_pause_ms);
        return 1;
    }
    return 0;
}
static void sv19_react(uint32_t e,uint32_t c,uint32_t want,uint32_t now)
{
    sv26_enemy26 *s=sv26_find26(e);
    if (!s || s->state!=SV26_ACTIVE || !s->b45_admit || now-s->b45_admit>=1000u ||
        MEM32(c+4u)!=e || e==sv_boss_e) return;
    ia1_chase(c,e,want,0,getenv("TT_VS_SVNOSIDE")?0u:1u);
    if (!s->react_sent) {
        s->react_sent=1;
        tt_dbg("[SVREACT] e %08X first order after %u ms\n",e,now-s->b45_admit);
    }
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
    if (!getenv("TT_VS_SV26CANDLOG") || sv26_candlog26 >= 4000u) return sv26_candraw26(p, zone, who, hi, lo, ingress) && rsok(0, "site", p);   /* (RESPAWNOK) */
    memcpy(before, sv26_reject26, sizeof before); memcpy(in, p, sizeof in);
    r = sv26_candraw26(p, zone, who, hi, lo, ingress) && rsok(0, "site", p);
    for (j = 0; j < 7 && sv26_reject26[j] == before[j]; j++) {}
    sv26_candlog26++;
    tt_dbg("[SV26C] at %.1f %.1f %.1f gz %.1f want %d got %d d %.1f lo %.0f hi %.0f -> %s\n", in[0], in[1], in[2], p[2], zone, sv26_zone(p),
        sv26_distance(p, who), lo, hi, r ? "ok" : j == 0 ? "ground" : j == 1 ? "zone" : j == 2 ? "near" : j == 3 ? "far" : j == 4 ? "screen" : j == 6 ? "spread" : "?");
    return r;
}
/* (F4H) what the hero can be reached from: a flood over the open cells of his pathmap */
static struct { uint32_t q, t; int c, r, ok, reached; unsigned char *m; int *queue; uint32_t cap; unsigned short *d; } sv_f4h[2];   /* d (SPAWNSCORE): steps to the hero */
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
        if (sv_f4h[who].cap < n) { free(sv_f4h[who].m); free(sv_f4h[who].queue); free(sv_f4h[who].d); sv_f4h[who].d = (unsigned short *)calloc(n, sizeof(unsigned short));
            sv_f4h[who].m = (unsigned char *)malloc(n); sv_f4h[who].queue = (int *)malloc(n * sizeof(int));
            sv_f4h[who].cap = sv_f4h[who].m && sv_f4h[who].queue ? n : 0u; }
        if (!sv_f4h[who].cap) return -1;
        for (k = 0; k <= 2 && sc < 0; k++) for (dr = -k; dr <= k && sc < 0; dr++) for (dc = -k; dc <= k; dc++) {
            int cc = hc + dc, rr = hr + dr;
            if (cc >= 0 && rr >= 0 && cc < W && rr < H && sv_f4h_open(q, W, cc, rr)) { sc = cc; sr = rr; break; } }
        if (sc < 0) return -1;
        memset(sv_f4h[who].m, 0, n);
        if (sv_f4h[who].d) sv_f4h[who].d[sr * W + sc] = 0;
        sv_f4h[who].m[sr * W + sc] = 1; sv_f4h[who].queue[tail++] = sr * W + sc;
        while (head < tail) { int at = sv_f4h[who].queue[head++], ac = at % W, ar = at / W, j;
            static const int nc[4] = { 1, -1, 0, 0 }, nr[4] = { 0, 0, 1, -1 };
            for (j = 0; j < 4; j++) { int cc = ac + nc[j], rr = ar + nr[j], ix;
                if (cc < 0 || rr < 0 || cc >= W || rr >= H) continue;
                ix = rr * W + cc; if (sv_f4h[who].m[ix] || !sv_f4h_open(q, W, cc, rr)) continue;
                if (sv_f4h[who].d) sv_f4h[who].d[ix] = sv_f4h[who].d[at] < 65535u ? (unsigned short)(sv_f4h[who].d[at] + 1u) : 65535u;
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
/* ---------------- (SVSEEDS) more wave sites in Amon Hen and Fangorn, checked on the loaded level ----------------
 * The rows marked SVSEEDS_OFF at the end of sv26_seeds26, and one Fangorn SV2 row moved from (20,-190,25) to
 * (8,-176,27.85) (WALKDUMP finds no floor within 2 u of the old spot). On each level they stay off until the arena plays; then each
 * one must pass sv26_ground26 (union walk, ground ray, zone, vs_spot_ok, kill_z) AND sit in an open phase: the phase
 * map (the old table, see svseeds_skip26) must give its spot a zone from 1 to the one the row declares, or a wave
 * would come from a closed phase. A row that fails stays off (the moved row keeps its old spot). The hero's F4H reach is logged,
 * not required: a later phase is behind a gate at the start. TT_VS_OLDSVSEEDS=1: none of this, the old table. */
static struct { int ix; unsigned level; float from[3], to[3]; int moved, state; } svseeds_row[8];   /* state 0 off, 1 on, -1 refused */
static int svseeds_n = -1;
static unsigned svseeds_level = ~0u;
static int svseeds_ok = -1;
static int svseeds_pm(const float *p)   /* the first pathmap whose open cell holds p (its Z range too), -1 none */
{
    unsigned id;
    for (id = 0; id < 256u; id++) {
        uint32_t q = MEM32(0x41F428u + 0x1088u + 4u * id); float sz; int c, r, W, H;
        if (!vs_pm_ok(q)) continue;
        if (p[2] < MEMF(q + 0x50) - 2.0f || p[2] > MEMF(q + 0x60) + 2.0f) continue;
        sz = (float)(int32_t)MEM32(q + 0x68); W = (int)MEM32(q + 0x70); H = (int)MEM32(q + 0x74);
        if (!(sz > 0.0f)) continue;
        c = (int)floorf((p[0] - MEMF(q + 0x48)) / sz); r = (int)floorf((p[1] - MEMF(q + 0x4C)) / sz);
        if (c < 0 || r < 0 || c >= W || r >= H) continue;
        if (sv_f4h_open(q, W, c, r)) return (int)id;
    }
    return -1;
}
static int svseeds_on(void)
{
    if (svseeds_ok < 0) svseeds_ok = !(getenv("TT_VS_OLDSVSEEDS") && atoi(getenv("TT_VS_OLDSVSEEDS")));
    return svseeds_ok;
}
static void svseeds_init(void)
{
    static const float moved_from[3] = { 20.0f, -190.0f, 25.0f }, moved_to[3] = { 8.0f, -176.0f, 27.85f };
    int i, n = 0;
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]) && n < 8; i++) {
        sv26_seed26 *s = &sv26_seeds26[i];
        if (s->level & 0x100u) {
            svseeds_row[n].ix = i; svseeds_row[n].level = s->level & 0xFFu; svseeds_row[n].moved = 0;
            memcpy(svseeds_row[n].to, s->p, sizeof s->p); memcpy(svseeds_row[n].from, s->p, sizeof s->p); n++;
        } else if (s->level == 5u && s->zone == 2 && !memcmp(s->p, moved_from, sizeof moved_from)) {
            svseeds_row[n].ix = i; svseeds_row[n].level = 5u; svseeds_row[n].moved = 1;
            memcpy(svseeds_row[n].from, moved_from, sizeof moved_from); memcpy(svseeds_row[n].to, moved_to, sizeof moved_to); n++;
        }
    }
    svseeds_n = n;
    if (svseeds_on()) for (i = 0; i < n; i++) {   /* the phase map keeps the old table */
        if (svseeds_row[i].moved) svseeds_labelp26[svseeds_row[i].ix] = svseeds_row[i].from;
        else svseeds_skip26[svseeds_row[i].ix] = 1;
    }
    tt_dbg("[SVSEEDS] %s rows %d\n", svseeds_on() ? "on" : "off (TT_VS_OLDSVSEEDS=1)", n);
}
static void svseeds_off(int k)   /* back to the old table for this row */
{
    sv26_seed26 *s = &sv26_seeds26[svseeds_row[k].ix];
    if (svseeds_row[k].moved) memcpy(s->p, svseeds_row[k].from, sizeof s->p);
    else s->level = SVSEEDS_OFF(svseeds_row[k].level);
}
static void svseeds_tick(void)   /* sv_frame, every frame: cheap unless the level changed */
{
    unsigned li = MEM32(0x1BB2A4u); uint32_t w = MEM32(0x3C35A0u); int k;
    if (svseeds_n < 0) svseeds_init();
    if (!svseeds_on() || !svseeds_n) return;
    if (li != svseeds_level) {   /* a new level: every row off until the arena answers */
        for (k = 0; k < svseeds_n; k++) { svseeds_off(k); svseeds_row[k].state = 0; }
        svseeds_level = li;
    }
    if (vs_state != 0 || !vs_have || MEM32(0x4AD050u) != 6u || !coop_va_ok(w, 0x48u) || !coop_va_ok(MEM32(w + 0x44u), 0x50u)) return;
    for (k = 0; k < svseeds_n; k++) {
        sv26_seed26 *s = &sv26_seeds26[svseeds_row[k].ix];
        float p[3]; int label, ok, f4h; const char *why = "ok";
        if (svseeds_row[k].level != li || svseeds_row[k].state) continue;
        memcpy(p, svseeds_row[k].to, sizeof p);
        label = sv26_zone(p);
        ok = sv26_ground26(p, 6.0f, 18.0f);
        if (!ok) why = sv26_groundwhy26;
        else if (label < 1 || label > s->zone) why = "phase";   /* its spot must be open whenever its row is drawn */
        f4h = sv_f4h_reach(p, 0);
        if (ok && label >= 1 && label <= s->zone) {
            memcpy(s->p, p, sizeof p);   /* the Z the ray found */
            s->level = li; svseeds_row[k].state = 1;
        } else { svseeds_off(k); svseeds_row[k].state = -1; }
        tt_dbg("[SVSEEDS] level %u zone %d row %d %s %.2f %.2f %.2f -> %.2f %.2f %.2f %s phase %d union %d f4h %d pm %d%s\n",
               li, s->zone, svseeds_row[k].ix, svseeds_row[k].moved ? "move" : "add",
               svseeds_row[k].to[0], svseeds_row[k].to[1], svseeds_row[k].to[2], p[0], p[1], p[2],
               svseeds_row[k].state > 0 ? "accepted" : "refused", label, vs_union_walk(p[0], p[1]), f4h,
               svseeds_pm(p),
               svseeds_row[k].state > 0 ? "" : (svseeds_row[k].moved ? " (kept the old spot)" : ""));
        if (svseeds_row[k].state < 0) tt_dbg("[SVSEEDS] why %s\n", why);
    }
}
static void svrohan_tick(void)   /* (SVROHAN) once per level 7 load: each row's ground, label and reach, for the log only */
{
    static unsigned done = ~0u; unsigned li = MEM32(0x1BB2A4u); uint32_t w = MEM32(0x3C35A0u); int i, ok, bad = 0, n = 0;
    if (li != 7u || done == coop_level_n || !sv26_on()) return;
    if (vs_state != 0 || !vs_have || MEM32(0x4AD050u) != 6u || !coop_va_ok(w, 0x48u) || !coop_va_ok(MEM32(w + 0x44u), 0x50u)) return;
    done = coop_level_n;
    for (i = 0; i < (int)(sizeof sv26_seeds26 / sizeof sv26_seeds26[0]); i++) {
        float p[3]; int label;
        if (sv26_seeds26[i].level != 7u) continue;
        memcpy(p, sv26_seeds26[i].p, sizeof p);
        ok = sv26_ground26(p, 6.0f, 18.0f); label = sv26_zone(p); n++;
        if (!ok || label != sv26_seeds26[i].zone) bad++;
        tt_dbg("[SVROHAN] row %d zone %d %.2f %.2f %.2f ground %d %s z %.2f label %d f4h %d pm %d union %d\n", i,
               sv26_seeds26[i].zone, sv26_seeds26[i].p[0], sv26_seeds26[i].p[1], sv26_seeds26[i].p[2], ok,
               ok ? "ok" : sv26_groundwhy26, p[2], label, sv_f4h_reach(p, 0), svseeds_pm(p), vs_union_walk(p[0], p[1]));
    }
    tt_dbg("[SVROHAN] rows %d bad %d\n", n, bad);
}
/* SVSEEDZ: a path test of -1 is not proof of connectivity across floors.
 * Check both the seed/substitute and the final ground returned by the ray. */
static int sv19_seed_ok(const float *p,int who,int reach)
{
    static int enabled=-1;
    static unsigned skipped;
    static uint32_t last;
    uint32_t h,now; float dz;
    if (MEM32(0x1BB2A4u)!=4u) return 1;
    if (enabled<0) enabled=!getenv("TT_VS_OLDSVSEEDZ");
    if (!enabled) return 1;
    h=sv_hero(who);
    if (!coop_va_ok(h,0x500u)) return 0;
    dz=p[2]-MEMF(h+0xF8u);
    if (fabsf(dz)<=4.f) return 1;
    if (reach==-2) reach=sv_f4h_reach(p,who);
    if (reach==1) return 1;
    now=coop_now();
    /* (SVSEEDZ2, 2026-12-21) jefes35's bots (Gimli, Amon Hen): the hero up on the rock at 100 -103 (z 11, pathmap
     * 11: a grid of 21x11 cells, 231 in all) -- every spot on the ground round him is 10 u lower and off his little grid
     * (reach -1), so this skipped them all: 750 [SV49] no_site, wave 4 (3 orcs) 90 s, wave 5 empty for over 3 minutes, F4E
     * and A10NS refused too (they ask this). Pathmap 11 has seams to 12 and 17 (77 -101, 105 -99) and SVPMX walks orcs
     * through them. Now after 6 s with no site a spot of reach -1 (unknown, not "cut off") passes; reach 0 still never.
     * TT_VS_OLDSVSEEDZ2=1: as before. Log [SVSEEDZ2] */
    if (reach==-1 && !getenv("TT_VS_OLDSVSEEDZ2") && sv49_no_site_since && now-sv49_no_site_since>=(getenv("TT_VS_OLDSITE2")?6000u:1500u)) {   /* (SITE2) 6 s each: one orc every 6 s */
        static unsigned let; static uint32_t lt;
        ++let;
        if (let<=20u || now-lt>=5000u) { lt=now;
            tt_dbg("[SVSEEDZ2] P%d %.1f %.1f %.1f dz %.1f reach -1 let in after %u ms without a site (n %u)\n",who+1,p[0],p[1],p[2],dz,now-sv49_no_site_since,let); }
        return 1;
    }
    ++skipped;
    if (skipped<=8 || now-last>=2000u) {
        last=now;
        tt_dbg("[SVSEEDZ] skip P%d %.1f %.1f %.1f dz %.1f reach %d total %u\n",who+1,p[0],p[1],p[2],dz,reach,skipped);
    }
    return 0;
}
static int sv26_candraw26(float *p, int zone, int who, float hi, float lo, int ingress)
{
    if (!sv19_seed_ok(p,who,-2)) { ++sv26_reject26[1]; return 0; }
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
        if (!sv19_seed_ok(p,who,-2)) { ++sv26_reject26[1]; return 0; }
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
    if (!sv19_seed_ok(p,who,-2)) { ++sv26_reject26[1]; return 0; }
    return 1;
}
/* (A9SV) Exclusive substitution table for spawn/admission attempts only.
 * sv26_zone, sv26_ground26, sv26_candidate26 and F4H (sv_f4h_reach) are
 * never edited: every substitute is re-validated through those unmodified
 * functions, and discarded if it does not land in the zone the caller
 * expected, before it can replace an original coordinate. Keyed by level
 * and the original seed/table XY (sv26_seeds26 or sv45_table). Trial
 * values from PROMPT_PARA_CLAUDE_URGENTE.md sec. 3; left empty on purpose
 * for levels 6, 7 and 10, and for level 3 unless TT_VS_SVBALIN (sv26_on,
 * S:3243) makes that level reachable in SV at all. */
typedef struct { unsigned level; float from[2]; float to[3]; } a9sv_sub26;
static const a9sv_sub26 a9sv_subs26[] = {
    /* 5, S:3148 (zone 2) */
    {5u, {-35.0f, -270.0f}, {-33.5f, -272.5f, 25.67f}},
    {5u, {20.0f, -190.0f}, {-7.5f, -230.0f, 29.37f}},
    /* 9, S:3154-3157: the grid-2 catwalk, not the larger room */
    {9u, {-10.0f, 155.0f}, {-10.0f, 103.0f, 23.5f}},
    {9u, {170.0f, 155.0f}, {150.0f, 105.0f, 23.5f}},
    {9u, {88.0f, 20.0f}, {88.0f, 45.0f, 23.5f}},
    /* 4, S:3139-3145: same XY, only the ground-ray height hint changes;
     * try both candidate heights, higher first. */
    {4u, {133.0f, -65.0f}, {133.0f, -65.0f, 10.38f}},
    {4u, {133.0f, -65.0f}, {133.0f, -65.0f, 8.70f}},
    {4u, {122.7f, -40.3f}, {122.7f, -40.3f, 10.38f}},
    {4u, {122.7f, -40.3f}, {122.7f, -40.3f, 8.70f}},
    /* 4, S:3145 zone 4 (added in review): (550,-370) -> (547.5,-365.5,-62.23) */
    {4u, {550.0f, -370.0f}, {547.5f, -365.5f, -62.23f}},
    /* 11, S:3163-3165 */
    {11u, {45.0f, -120.0f}, {40.0f, -111.3f, 12.3f}},
    {11u, {25.0f, -72.0f}, {24.75f, -76.25f, 12.19f}},
    /* 3 optional, S:3130 */
    {3u, {0.622f, 5.878f}, {0.75f, 8.25f, 1.88f}},
};
static int a9sv_old26(void)
{
    static int v = -1;
    if (v < 0) v = getenv("TT_VS_OLDA9SV") != NULL;
    return v;
}
enum { A9SV_UNKNOWN, A9SV_BADU, A9SV_RAY, A9SV_FLOOR, A9SV_BLOCKED, A9SV_N };
static unsigned a9sv_tries26, a9sv_accepts26, a9sv_rejects26[A9SV_N];
static uint32_t a9sv_logt26;
static void a9sv_log26(unsigned level, int zwant, int zreal, const char *table, int row,
    int u, float ray, uint32_t pm, int f4h, const float *final, int ok)
{
    uint32_t now = coop_now();
    if (!getenv("TT_VS_SVLOG")) return;
    if (now - a9sv_logt26 < 2000u) return;
    a9sv_logt26 = now;
    tt_dbg("[A9SV] level %u zone_want %d zone_real %d table %s row %d U %d ray %.2f pm %u f4h %d at %.2f %.2f %.2f -> %s | tries %u accept %u badU %u ray %u floor %u blocked %u unknown %u\n",
        level, zwant, zreal, table, row, u, ray, pm, f4h, final[0], final[1], final[2], ok ? "accept" : "reject",
        a9sv_tries26, a9sv_accepts26, a9sv_rejects26[A9SV_BADU], a9sv_rejects26[A9SV_RAY],
        a9sv_rejects26[A9SV_FLOOR], a9sv_rejects26[A9SV_BLOCKED], a9sv_rejects26[A9SV_UNKNOWN]);
}
/* which-th substitute row for (level, origxy); 0 when exhausted. */
static int a9sv_sub_lookup26(unsigned level, const float *origxy, unsigned which, float *out)
{
    unsigned i, n = 0;
    for (i = 0; i < sizeof a9sv_subs26 / sizeof a9sv_subs26[0]; i++) {
        const a9sv_sub26 *sub = &a9sv_subs26[i];
        if (sub->level != level) continue;
        if (fabsf(sub->from[0] - origxy[0]) > 0.05f || fabsf(sub->from[1] - origxy[1]) > 0.05f) continue;
        if (n++ == which) { memcpy(out, sub->to, sizeof sub->to); return 1; }
    }
    return 0;
}
/* Try every substitute row for (level, origxy) in order; the first that
 * validates through the unmodified sv26_candidate26 AND lands in the
 * expected zone (zwant) replaces the original. Side-effect free and
 * returns 0 when TT_VS_OLDA9SV=1 or no row matches, so the caller's
 * existing original-candidate path then runs exactly as in g8s. */
static int a9sv_try26(unsigned level, const float *origxy, int zwant, int who,
    float hi, float lo, int ingress, float above, float below, unsigned row0, float *p)
{
    unsigned which = 0; float cand[3];
    if (a9sv_old26()) return 0;
    while (a9sv_sub_lookup26(level, origxy, which, cand)) {
        int u, zreal, ok; uint32_t h, pm = ~0u; float ray; int f4h;
        ++a9sv_tries26;
        u = vs_union_walk(cand[0], cand[1]);
        ray = vs_ray(cand[0], cand[1], cand[2] + above, cand[0], cand[1], cand[2] - below);
        zreal = sv26_zone(cand);
        h = who ? coop_p2 : coop_first_char; if (coop_va_ok(h, 0x500u)) pm = MEM32(h + 0x2ECu);
        f4h = sv_f4h_reach(cand, who);
        ok = 0;
        if (u == -1) ++a9sv_rejects26[A9SV_UNKNOWN];   /* no pathmap data: unknown, kept apart from confirmed-bad */
        else if (u != 1) ++a9sv_rejects26[A9SV_BADU];
        else if (!(ray >= 0.0f && ray < 1.0f)) ++a9sv_rejects26[A9SV_RAY];
        else if (zreal != zwant) ++a9sv_rejects26[A9SV_FLOOR];
        else if (!sv19_seed_ok(cand,who,f4h)) ++a9sv_rejects26[A9SV_BLOCKED];
        else if (!sv26_candidate26(cand, zwant, who, hi, lo, ingress)) ++a9sv_rejects26[A9SV_BLOCKED];
        else ok = 1;
        a9sv_log26(level, zwant, zreal, "sust", (int)(row0 + which), u, ray, pm, f4h, cand, ok);
        if (ok) { ++a9sv_accepts26; memcpy(p, cand, sizeof cand); return 1; }
        ++which;
    }
    return 0;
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
        if (a9sv_try26(li, sv26_seeds26[i].p, sv26_seeds26[i].zone, who, 120.0f, 30.0f, 2, 36.0f, 64.0f, (unsigned)i, p)
            || sv41_drought_candidate(p, who)) return 1;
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
    float bq[64][3], bdv[64]; int bi[64], bn = 0, bk;   /* (SVBO2) the valid ones, to pick among */
    for (i = 0; i < sizeof sv45_table / sizeof sv45_table[0]; ++i) {
        float d; int zq;
        if (sv45_table[i].level != li) continue;
        ++total; memcpy(q, sv45_table[i].p, sizeof q);
        if(trace48)tt_dbg("[SV48] candidate_before index %u at %.2f %.2f %.2f\n",i,q[0],q[1],q[2]);
        zq = sv26_zone(q);
        if (!a9sv_try26(li, sv45_table[i].p, zq, who, 100000.0f, minimum, 0, 6.0f, 18.0f, i, q)
            && !sv26_candidate26(q, zq, who, 100000.0f, minimum, 0)) continue;
        ++valid; d = sv26_distance(q, who);
        if (bn < 64) { memcpy(bq[bn], q, sizeof q); bdv[bn] = d; bi[bn++] = (int)i; }
        if (d < distance) { distance = d; best = (int)i; memcpy(chosen, q, sizeof chosen); }
    }
    /* Native/checkpoint anchors already known to the level code, not claimed as successful contacts. */
    for (i = 0; i < sizeof sv26_seeds26 / sizeof sv26_seeds26[0]; ++i) {
        float d; int zq;
        if (sv26_seeds26[i].level != li) continue;
        ++total; memcpy(q, sv26_seeds26[i].p, sizeof q);
        zq = sv26_zone(q);
        if (!a9sv_try26(li, sv26_seeds26[i].p, zq, who, 100000.0f, minimum, 0, 6.0f, 18.0f, i, q)
            && !sv26_candidate26(q, zq, who, 100000.0f, minimum, 0)) continue;
        ++valid; d = sv26_distance(q, who);
        if (bn < 64) { memcpy(bq[bn], q, sizeof q); bdv[bn] = d; bi[bn++] = 1000 + (int)i; }
        if (d < distance) { distance = d; best = 1000 + (int)i; memcpy(chosen, q, sizeof chosen); }
    }
    if (best >= 0 && (bk = svbo2_choose((const float (*)[3])bq, bdv, bn, who)) >= 0) {   /* (SVBO2) far off, at random: not the nearest */
        best = bi[bk]; distance = bdv[bk]; memcpy(chosen, bq[bk], sizeof chosen); }
    if (best >= 0 && svbo2_on() && !getenv("TT_VS_OLDSVFAR")) {
        /* (SVFAR, jf3y) the bots (L7 Westfold): a new game put the heroes at zone 5, and with no site 34-120 u off the nearest
         * valid one was kept -- checkpoint seeds of zones 3/4, 167-335 u off ("screen 0"): the orc wandered 15 s and SVTAIL1
         * brought it back, "they reappear at the far end of the map". Past 130 u (TT_VS_SVFARCAP) no site: the rings round
         * the hero (and F4E/A10NS) place it. TT_VS_OLDSVFAR=1: as before */
        const char *fc = getenv("TT_VS_SVFARCAP"); float cap = fc ? (float)atof(fc) : 130.0f;
        static unsigned svfar_n;
        if (distance > cap) {
            if (getenv("TT_VS_SVLOG") && (svfar_n++ < 40u || svfar_n % 100u == 0))
                tt_dbg("[SVFAR] site %d at %.0f %.0f d %.1f past %.0f: none (n %u)\n", best, chosen[0], chosen[1], distance, cap, svfar_n);
            return 0;
        }
    }
    {   /* (SVLOGTHR, jefes25) with no valid site this line came three times a frame (701 of 738 in jefes23's log, the
         * Lurtz fight): one in 100 then. TT_VS_OLDSVLOGTHR=1: every one */
        static unsigned nz;
        if (getenv("TT_VS_SVLOG") && (valid || getenv("TT_VS_OLDSVLOGTHR") || nz++ < 12u || nz % 100u == 0))
            tt_dbg("[SV45] sites t %u arena %u valid %d selected %d discarded %d min %.0f (no-site lines %u)\n",
                coop_now(), li, valid, best, total - valid, minimum, nz); }
    if (best < 0) return 0;
    memcpy(p, chosen, sizeof chosen); return 1;
}
/* (SVSTG) a playtest of jf4j: "between rounds every enemy pops out of thin air at once". The horde refilled every
 * 250 ms, up to 6 a refill, all 6 at the refill's one site (sv26_admit reuses a site within the same tick): a wave
 * of 12-20 appeared in about a second, in clumps, 40 u off. Now one a refill, the refill 450 ms while fewer than 4
 * stand, else 950 ms falling 55 ms a wave (at least 400); the site 52-101 u off and 12 u from any used in the last
 * 4 s. TT_VS_OLDSVSTG=1: as before */
static int svstg_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDSVSTG"); return v && tt_sv_horde(); }
static int svstg_cut(int bo2) { return getenv("TT_VS_OLDSVSTGCUT") ? 30 : (bo2 ? 30 : 18); }   /* (SVSTGCUT, jf4n) the far-only tries: 30 of 40, 18 of 24 (was 30 of 24: never the nearer fallback) */
static float svstg_site[8][2]; static uint32_t svstg_site_t[8]; static unsigned svstg_site_n;
static int svstg_close_recent(const float *p)
{
    int k; uint32_t now = coop_now();
    for (k = 0; k < 8; k++) { float dx = p[0] - svstg_site[k][0], dy = p[1] - svstg_site[k][1];
        if (svstg_site_t[k] && now - svstg_site_t[k] < 4000u && dx * dx + dy * dy < 144.0f) return 1; }
    return 0;
}
static void svstg_note_site(const float *p) { unsigned k = svstg_site_n++ & 7u; svstg_site[k][0] = p[0]; svstg_site[k][1] = p[1]; svstg_site_t[k] = coop_now() | 1u; }
/* (SVLULL, 2026-12-22) no orc within 26 u of any standing hero for 3 s with kills still to come: the reinforcement comes every 0.2 s,
 * from 40 u (still out of sight) and the short walks first, until one is on him again. TT_VS_OLDSVLULL=1: as before. Log [SVLULL] */
static int svll_now(void)
{
    static int on = -1, r; static uint32_t t, since; static unsigned n; uint32_t now = coop_now(); sv26_enemy26 *s; float p[3], b = 1e9f;
    if (on < 0) { on = !getenv("TT_VS_OLDSVLULL"); tt_dbg("[SVLULL] %s\n", on ? "on" : "off (TT_VS_OLDSVLULL)"); }
    if (!on || !tt_sv_horde() || sv_over) return 0;
    if (t && now - t < 200u) return r;
    if (now - t > 3000u) since = 0;   /* between waves nobody asks */
    t = now | 1u;
    for (s = sv26_enemies26; s; s = s->next) if (sv26_active(s->e)) { float d; sv26_xyz26(s->e, p); d = sv26_nearest26(p); if (d < b) b = d; }
    if (b < 26.0f) { if (r) tt_dbg("[SVLULL] t %u wave %d over after %u ms\n", now, sv_wave, now - since); since = 0; r = 0; return 0; }
    if (!since) since = now | 1u;
    if (!r && now - since >= 3000u) { r = 1; ++n; tt_dbg("[SVLULL] t %u wave %d nobody within 26 u for 3 s (nearest %.0f, %d in): hurry (n %u)\n", now, sv_wave, b < 1e8f ? b : -1.0f, sv26_count(), n); }
    return r;
}
static int svstg_gap(void)
{
    if (svll_now()) return 200;   /* (SVLULL) */
    int a = sv26_count(), g = 950 - 55 * (sv_wave > 1 ? sv_wave - 1 : 0);
    if (g < 400) g = 400;
    return a < 4 ? 450 : g;
}
#include "versus_svspawn.inc"   /* (SPAWNSCORE) the best of several sites */
static int sv26_spot26b(float *p, int who);
/* (SITE2, 2026-12-22) round 26: 327 [SV49] no_site, one enemy every 6.5 s. The hero in a low corner, no site round HIM; round the other
 * one there were. Now the other's are asked too. TT_VS_OLDSITE2=1: only his. Log [SITE2] */
static int sv26_spot26(float *p, int who)
{
    static int on = -1; static unsigned got, none; int r = sv26_spot26b(p, who); uint32_t o;
    if (on < 0) { const char *s = getenv("TT_VS_OLDSITE2"); on = !(s && atoi(s) == 1); }
    if (r || !on || svbo2_near || who < 0 || who > 1) return r;
    o = sv_hero(who ^ 1);
    if (!coop_va_ok(o, 0x500u) || coop_down[who ^ 1] || (int32_t)MEM32(o + 0x2FCu) <= 0) return 0;
    r = sv26_spot26b(p, who ^ 1); if (r) ++got; else ++none;
    if (r && (got <= 20u || got % 25u == 0)) tt_dbg("[SITE2] t %u wave %d no site round P%d, one round P%d at %.0f %.0f %.1f (got %u, none %u)\n", coop_now(), sv_wave, who + 1, 2 - who, p[0], p[1], p[2], got, none);
    return r;
}
static int sv26_spot26b(float *p, int who)
{
    extern int tt_sv_horde(void);
    if (tt_sv_horde() && !svbo2_near) {   /* (C34H) the horde: anywhere about the map 40-130 u off, out of sight, a way to him; (SVBO2) not for a bring */
        extern int tt_vs_spot_from(float x, float y, float lo, float want, float hi, float *p);
        static unsigned c34h_turn; uint32_t hh = who ? coop_p2 : coop_first_char; float hq[3], bp[3] = { 0.0f, 0.0f, 0.0f }, bs = -1e9f, bw = 0.0f; int k, got = 0, bo2 = svbo2_on();
        if (coop_va_ok(hh, 0x500u) && !coop_down[who]) {
            sv26_xyz26(hh, hq);
            for (k = 0; k < (bo2 ? 40 : 24); k++) {
                if (got && (got >= 8 || k >= svstg_cut(bo2))) break;   /* (SPAWNSCORE) */
                unsigned r = (++c34h_turn * 2654435761u) >> 7; float want = bo2 ? 42.0f + (float)(r % 60u) : 45.0f + (float)(r % 80u);
                float lo26 = 40.0f;
                if (svll_now()) want = 41.0f + (float)(r % 22u);   /* (SVLULL) */
                else if (svstg_on() && k < svstg_cut(bo2)) { want = 52.0f + (float)(r % 50u); lo26 = 50.0f; }   /* (SVSTG) 52-101 u off: they walk in, none pops up at 40 */
                if (k & 1) { float a = (float)((r >> 8) % 628u) * 0.01f; p[0] = hq[0] + want * cosf(a); p[1] = hq[1] + want * sinf(a); p[2] = hq[2]; }
                else if (!tt_vs_spot_from(hq[0], hq[1], lo26, want, 130.0f, p)) continue;
                if (svstg_on() && k < svstg_cut(bo2) && svstg_close_recent(p)) continue;   /* (SVSTG) not on top of a site used in the last 4 s */
                if (!getenv("TT_VS_OLDSVSPOTREACH") && k < (bo2 ? 32 : 18) && sv_f4h_reach(p, who) == 0) continue;   /* (SVSPOTREACH, jf4s) not where his map's
                    * cells lead nowhere near him (the user's run: orcs on pathmap 12 standing idle, the hero on 1); the last tries let it be */
                if (sv26_candidate26(p, sv26_zone(p), who, 130.0f, lo26, 0)) {
                    float s, w; if (!svss_on()) { svstg_note_site(p); return 1; }
                    s = svss_score(p, hq, who, &w); got++; if (s > bs) { bs = s; bw = w; memcpy(bp, p, sizeof bp); } }
            }
            if (got) { memcpy(p, bp, sizeof bp); svstg_note_site(p); svss_note(p, hq);   /* (SPAWNSCORE) */
                if (++svss_picks <= 60u || svss_picks % 20u == 0) tt_dbg("[SPAWNSCORE] t %u wave %d at %.0f %.0f: best of %d, score %.0f, walk %.0f u; sides %u %u %u %u %u %u %u %u (n %u)\n", coop_now(), sv_wave, p[0], p[1], got, bs, bw,
                    svss_sec[0], svss_sec[1], svss_sec[2], svss_sec[3], svss_sec[4], svss_sec[5], svss_sec[6], svss_sec[7], svss_picks);
                return 1; }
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
                if (a9sv_try26(li, sv26_seeds26[i].p, zone, who, hi, lo, ingress, 6.0f, 18.0f, (unsigned)i, p)
                    || sv26_candidate26(p, zone, who, hi, lo, ingress)) {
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
        if (!getenv("TT_VS_OLDREV3S")) { minimums[0] = svbo2_on() ? 32.0f : 28.0f; minimums[1] = svbo2_on() ? 28.0f : 24.0f; }   /* (REV3S) not in his face; (SVBO2) 32/28 */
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
        if (sv45_sites() && sv45_pick(p, who, r3 ? (svbo2_on() ? 30.0f : 28.0f) : 25.0f)) ok = 1;
        for (ring = 0; !ok && ring < 7; ++ring) for (angle = 0; angle < 24; ++angle) {
            float a = (float)((angle + (int)f4e_turn) % 24) * 0.261799388f, radius = (r3 ? 28.0f : 22.0f) + 6.0f * (float)ring;
            p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
            if (sv26_candidate26(p, sv26_zone(p), who, 70.0f, r3 ? 24.0f : 20.0f, 0)) { ok = 1; break; }
        }
        sv_f4e_occl = 0; f4e_turn += 5u;
        if (ok) { tt_dbg("[F4E] hidden site t %u who %d at %.1f %.1f %.1f d %.1f after %u ms\n", now, who + 1, p[0], p[1], p[2], sv26_distance(p, who), now - sv49_no_site_since); return 1; }
    }
    if (!sv44_play() && !getenv("TT_VS_OLDA10NS") && sv49_no_site_since && now - sv49_no_site_since >= 10000u) {
        /* (A10NS) still no site 10 s on (F4E found no hidden one either): the wave stood still, nothing came and the round
         * never ended ("orcs between rounds", rounds with no one -- REV2/REV3, the bots' [SV49] no_site). Two more steps, each
         * still on ground he can reach (F4H flood, asked again: its ban lifts at 8 s), never nearer than 18 u:
         *   10 s: a hidden spot 20-55 u round him;   20 s: also a spot in view if 30 u or more from every hero (32-67 u).
         * TT_VS_OLDA10NS=1: as before (none of this) */
        static unsigned a10ns_turn; int ok = 0, ring, angle, inview = now - sv49_no_site_since >= 20000u;
        sv_f4e_occl = 1; sv_a10ns_far = inview;
        for (ring = 0; !ok && ring < 8; ++ring) for (angle = 0; angle < 24; ++angle) {
            float a = (float)((angle + (int)a10ns_turn) % 24) * 0.261799388f, radius = (inview ? 32.0f : (svbo2_on() ? 24.0f : 20.0f)) + 5.0f * (float)ring;
            p[0] = hp[0] + radius * cosf(a); p[1] = hp[1] + radius * sinf(a); p[2] = hp[2];
            if (sv26_candidate26(p, sv26_zone(p), who, 75.0f, inview ? 30.0f : 18.0f, 0) && sv_f4h_reach(p, who) != 0) { ok = 1; break; }
        }
        sv_f4e_occl = 0; sv_a10ns_far = 0; a10ns_turn += 7u;
        { static unsigned n; if (n++ < 30u || n % 500u == 0)
            tt_dbg("[A10NS] t %u who %d after %u ms: %s%s at %.1f %.1f %.1f d %.1f (%u)\n", now, who + 1, now - sv49_no_site_since,
                   ok ? "site" : "none", inview ? " (in view allowed)" : "", p[0], p[1], p[2], sv26_distance(p, who), n); }
        if (ok) return 1;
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
    if (!getenv("TT_VS_OLDSVTRICKLE") && !svlz_pass(s->e)) {   /* (SVTRICKLE, 2026-12-20) jefes18: "20 in my face at once even when the round is
        * 10" (wave 1: 9 kills wanted, 11 standing; up to 10 within 15 u). At most 3 + wave standing (wave 1: 4, wave 6: 9, never past 12)
        * and never more than the kills left: they come in a stream, as CoD's zombies. TT_VS_SVTRICKLE=n the cap; TT_VS_OLDSVTRICKLE=1: as before */
        const char *tc = getenv("TT_VS_SVTRICKLE"); int tcap = tc ? atoi(tc) : 3 + (sv50r_on() ? sv_wave : sv_wave - sv_base);   /* (SV50R) the round itself, also when started from it */
        if (tcap > 12 && !tc) tcap = 12; if (tcap < 2) tcap = 2; if (tcap > left && left > 0) tcap = left;
        if (active >= tcap) return sv26_skip26(SV26_SKIP_CAP); }
    if (active >= sv26_cap() && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_CAP);
    if (b49 && active >= left + extra) {
        sv26_enemy26 *other;
        for (other = sv26_enemies26; other; other = other->next)
            if (other->unreachable && sv26_active(other->e)) --counted;
    }
    if (counted >= left + extra && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_LEFT);
    if (!sv26_foe26(s->e)) return sv26_skip26(SV26_SKIP_FOE);
    if (s->name != MEM32(s->e + 0x18)) return sv26_skip26(SV26_SKIP_IDENTITY);
    if (s->state == SV26_ACTIVE) return sv26_skip26(SV26_SKIP_ACTIVE);
    if (s->dead && (int32_t)(now - s->dead) < (int32_t)cooldown) return sv26_skip26(SV26_SKIP_DEAD);
    if (!sv_variant_ok25(s->e) && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_VARIANT);
    if (!sv50r_allow(s->e) && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_VARIANT);   /* (SV50R) not his turn in the round */
    if (coop_is_lurtz(s->e) && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_LURTZ);   /* (SVLURTZ) */
    if (s->badput >= 2 && !getenv("TT_VS_OLDSVBADPUT")) return sv26_skip26(SV26_SKIP_VARIANT);   /* (SVBADPUT) */
    who = sv26_assigned26();
    if (!getenv("TT_VS_OLDSVBOSSIN") && svlz_pass(s->e) && (sv19_r = sv19_enter2(s->e,who,p,now)) >= 0) {   /* (SVBOSSIN2) -1: the ordinary site below */
        if (!sv19_r) return sv26_skip26(SV26_SKIP_SPOT);
    } else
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
        if (!sv_variant_ok25(e) || !sv50r_allow(e) || coop_is_lurtz(e) || (s->dead && (int32_t)(now - s->dead) < (int32_t)cooldown)) {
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
    if (s->saved && !(s->bits & 0x20100u) && !getenv("TT_VS_OLDSVBITS")) {   /* (SVBITS, 2026-12-20) jefes18 video: Lurtz, parked with bits 0 at the
        * level start (not yet in the level), came back invisible and unhittable (AL J 0=0 for 97 s; 64 orcs parked with 29120). TT_VS_OLDSVBITS=1: as before */
        MEM32(e + 0x110) |= 0x29120u;
        tt_dbg("[SVBITS] admit e %08X saved bits %X: shown with 29120\n", e, s->bits); }
    else if (s->saved) MEM32(e + 0x110) = (MEM32(e + 0x110) & ~SV26_MASK) | s->bits;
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
        if (svpr_elite(e)) sv_f[i].elite = 1;   /* (SVPROF) */
        svvar_life(e, 1);   /* (SVVAR) assign after elite/escort decision, before HP */
        MEM32(e + 0x300) = (uint32_t)sv_hp_for(i); tt_foe_revive(e, sv_hp_for(i));
        tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        /* Same retirement-byte cleanup as the pre-B26 revive path. */
        MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        s->scaled = 1;
    }
    s->hp = (int32_t)MEM32(e + 0x2FC); s->saved = 0;
    svvar_life(e, 0);   /* (SVVAR) same life when re-admitted from parking */
    svvar_admitted(e);   /* (SVVAR) record actual admission */
    while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); }
    if (i >= 0) { sv_f[i].last_hp = s->hp; sv_f[i].dead_t = 0; }
    memcpy(sv26_recent26[sv26_recentnext26].p, p, sizeof p);
    sv26_recent26[sv26_recentnext26].t = now;
    sv26_recentnext26 = (sv26_recentnext26 + 1u) % SV26_RECENT_N;
    if (sv26_recentcount26 < SV26_RECENT_N) sv26_recentcount26++;
    sv26_lastadmit26 = now;
    s->f4j_at[0] = p[0]; s->f4j_at[1] = p[1]; s->f4j_at[2] = p[2]; s->f4j_set = 1;   /* (F4J) */
    s->pause_death=s->react_sent=0;
    if (!getenv("TT_VS_OLDSVBOSSIN") && svlz_pass(e))
        tt_dbg("[SVBOSSIN] admit %08X P%d d %.1f reach %d screen %d\n",e,who+1,sv26_distance(p,who),sv_f4h_reach(p,who),sv26_seen(p));
    s->b45_admit = now; s->b45_contact = 0; s->j_set = 0; s->still_since = s->idle_since49 = 0;
    s->ground_check = now + 800u + ((e >> 4) & 511u);
    s->bad_ground_since = 0;
    MEMF(e + 0x2B0u) = MEMF(e + 0x2B4u) = 0.0f;
    s->reach_plane=s->reach_progress=s->unreachable=0;
    s->r3_retry = 0; s->r3_t = s->r3_near = now | 1u; s->r3_best = 1e9f; s->r3_hp = (int32_t)MEM32(e + 0x2FC); s->r3_ranged = 0; s->trp_set = 0;   /* (REV3S, SVTRAP2) */
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV45] admit t %u arena %u wave %d e %08X name %08X at %.2f %.2f %.2f d1 %.2f d2 %.2f screen %d\n",
        now, MEM32(0x1BB2A4u), sv_wave, e, s->name, p[0], p[1], p[2] + 0.5f,
        sv26_distance(p, 0), sv26_distance(p, 1), sv26_seen(p));
    if (visible_revival) sv26_revivevisible26++;
    h = who ? coop_p2 : coop_first_char;
    if (coop_va_ok(c, 0x240u)) {
        tt_gcall(0x00053B30u, c, 0, NULL);
        tt_gcall(0x00053F20u, c, 1, &h);
        if (!getenv("TT_VS_SVNOCHASE") && !(MEM32(c) & 0x68000u)) {
            uint32_t alert[4] = { h, 0x42C80000u, getenv("TT_VS_OLDSVAM3") ? 1u : 3u, 0x41200000u };   /* (SVAM3) mode 3 */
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
    if (!sv_variant_ok25(s->e) && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_VARIANT);
    if (coop_is_lurtz(s->e) && !svlz_pass(s->e)) return sv26_skip26(SV26_SKIP_LURTZ);   /* (SVLURTZ) */
    if (s->badput >= 2 && !getenv("TT_VS_OLDSVBADPUT")) return sv26_skip26(SV26_SKIP_VARIANT);   /* (SVBADPUT) */
    who = sv26_assigned26();
    if (!getenv("TT_VS_OLDSVBOSSIN") && svlz_pass(s->e) && (sv19_r = sv19_enter2(s->e,who,p,now)) >= 0) {   /* (SVBOSSIN2) -1: the ordinary site below */
        if (!sv19_r) return sv26_skip26(SV26_SKIP_SPOT);
    } else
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
    if (s->saved && !(s->bits & 0x20100u) && !getenv("TT_VS_OLDSVBITS")) {   /* (SVBITS, 2026-12-20) jefes18 video: Lurtz, parked with bits 0 at the
        * level start (not yet in the level), came back invisible and unhittable (AL J 0=0 for 97 s; 64 orcs parked with 29120). TT_VS_OLDSVBITS=1: as before */
        MEM32(e + 0x110) |= 0x29120u;
        tt_dbg("[SVBITS] admit e %08X saved bits %X: shown with 29120\n", e, s->bits); }
    else if (s->saved) MEM32(e + 0x110) = (MEM32(e + 0x110) & ~SV26_MASK) | s->bits;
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
        if (svpr_elite(e)) sv_f[i].elite = 1;   /* (SVPROF) */
        if (sv41_on("TT_VS_SVNOCURVE") && sv_wave >= 3 && sv_mod != SVM_CAPTAINS) {
            unsigned chance = sv_mod == SVM_HUNT ? 30u : (unsigned)(sv_wave < 10 ? 2 * sv_wave : 20);
            sv_f[i].elite = ((e >> 4) ^ ((unsigned)sv_wave * 2654435761u)) % 100u < chance;
        }
        sv42_escort(i, e); /* already passed ordinary B26 site/identity/cap checks */
        svvar_life(e, 1);   /* (SVVAR) assign after elite/escort decision, before HP */
        MEM32(e + 0x300) = (uint32_t)sv_hp_for(i); tt_foe_revive(e, sv_hp_for(i));
        tt_gcall(0x00053000u, e + 0x3D8u, 1, &zero);
        /* Same retirement-byte cleanup as the pre-B26 revive path. */
        MEM8(e + 0x3B8) = 0; MEM32(e + 0x110) |= 0x9000u;
        s->scaled = 1;
    }
    s->hp = (int32_t)MEM32(e + 0x2FC); s->saved = 0;
    svvar_life(e, 0);   /* (SVVAR) same life when re-admitted from parking */
    svvar_admitted(e);   /* (SVVAR) record actual admission */
    while (s->weapons) { sv26_weapon26 *w = s->weapons; s->weapons = w->next; free(w); }
    if (i >= 0) { sv_f[i].last_hp = s->hp; sv_f[i].dead_t = 0; }
    memcpy(sv26_recent26[sv26_recentnext26].p, p, sizeof p);
    sv26_recent26[sv26_recentnext26].t = now;
    sv26_recentnext26 = (sv26_recentnext26 + 1u) % SV26_RECENT_N;
    if (sv26_recentcount26 < SV26_RECENT_N) sv26_recentcount26++;
    sv26_lastadmit26 = now;
    s->f4j_at[0] = p[0]; s->f4j_at[1] = p[1]; s->f4j_at[2] = p[2]; s->f4j_set = 1;   /* (F4J) */
    s->pause_death=s->react_sent=0;
    if (!getenv("TT_VS_OLDSVBOSSIN") && svlz_pass(e))
        tt_dbg("[SVBOSSIN] admit %08X P%d d %.1f reach %d screen %d\n",e,who+1,sv26_distance(p,who),sv_f4h_reach(p,who),sv26_seen(p));
    s->b45_admit = now; s->b45_contact = 0; s->j_set = 0;
    s->reach_plane=s->reach_progress=s->unreachable=0;
    s->r3_retry = 0; s->r3_t = s->r3_near = now | 1u; s->r3_best = 1e9f; s->r3_hp = (int32_t)MEM32(e + 0x2FC); s->r3_ranged = 0; s->trp_set = 0;   /* (REV3S, SVTRAP2) */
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
            if (coop_va_ok(e, 0x500u) && !getenv("TT_VS_OLDSVSTAY") && fabsf(MEMF(e + 0xF0) - sv26_between26[w][0]) < 1.5f
                && fabsf(MEMF(e + 0xF4) - sv26_between26[w][1]) < 1.5f) {   /* (SVSTAY) already where he stood: no set (it drops him from +1.2 u, a jolt) */
                tt_dbg("[SVSTAY] wave %d P%d kept at %.1f %.1f\n", sv_wave, w + 1, MEMF(e + 0xF0), MEMF(e + 0xF4)); }
            else if (coop_va_ok(e, 0x500u)) {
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
double svpay_points_now(void) { return sv30_points; }   /* (SVPAY) for its log, above */
static unsigned char sv30_moves[5][40], sv30_bought[5][40];
static int sv30_changed;
static uint32_t sv30_rng = 301u, sv30_buttons;
static float sv30_sites[3][3];
static int sv30_siteok[3];
static uint32_t sv30_sitetry;
static int sv30_menu, sv30_row, sv30_site = -1, sv30_neargate;
static int c6e_any;   /* (C6E) the shop opened with BACK, away from its spots */
static int c6e_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDC6E") == NULL; tt_dbg("[C6E] Survival economy: %s\n", v ? "start points, gates bought without waves, BACK shop" : "TT_VS_OLDC6E=1, as before"); } return v; }
static uint32_t svshop2_buy_t;   /* (SVSHOP2) the last buy press: its answer is shown for a moment, then the shop again */
static int svshop2_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDSVSHOP2") == NULL; tt_dbg("[SVSHOP2] shop: %s\n", v ? "player 1's own pad, between waves too, A or X buys, stick or d-pad picks, his hero's input held while it is open" : "TT_VS_OLDSVSHOP2=1, as before"); } return v; }
extern void tt_svshop_eat(uint32_t port, uint32_t ms); extern int tt_svshop_raw(uint32_t port, void *out, unsigned n);
/* (SVSHOP3, jefes25) the jefes23 playtest ("la tienda no vale para nada", log: "press 6" = A and the stick down in one frame,
 * so the row moved before the buy; BACK pressed again and again: the open shop was one line among the notices):
 * a buy press moves no row that frame nor for 250 ms after it, the stick must come back to the middle (|y| < 8000) before
 * it moves again, and the open shop is a panel in the middle of the screen (every row, its price green or red, the
 * answer to a buy in its foot). TT_VS_OLDSVSHOP3=1: as before. Log [SVSHOP3] */
static int svshop3_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDSVSHOP3") == NULL; tt_dbg("[SVSHOP3] shop: %s\n", v ? "panel, a buy moves no row, the stick re-centres" : "TT_VS_OLDSVSHOP3=1, as before"); } return v; }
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
    delta *= svpr_tab[svpr_k()].pay;   /* (SVPROF) */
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
    if (n < (svpace_on() ? svpace_specials() : sv_solo() ? 2 : 3)) return 0;   /* (SVPACE) none in the first 2, 1 till the 4th */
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
        plan = sv_wave - sv_base >= (svpace_on() ? 3 : 2) && sv_rand() % 100u < 40u;   /* (SVPACE) */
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
    if (!sv9u_on() || who != 0 || sv9u_charge >= SV9U_FULL || (svpace_on() && svpace_p() < 3)) return;   /* (SVPACE) */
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
    port = MEM32(0x1CB8B4u); if (svshop2_on()) { extern uint32_t coop_blk_val(int who, uint32_t a); port = coop_blk_val(0, 0x1CB8B4u); } if (port >= 4u) port = 0;   /* (SVSHOP2) player 1's own pad */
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
    port = MEM32(0x1CB8B4u); if (svshop2_on()) { extern uint32_t coop_blk_val(int who, uint32_t a); port = coop_blk_val(0, 0x1CB8B4u); } if (port >= 4u) port = 0;   /* (SVSHOP2) player 1's own pad */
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
    g8c_newgame();   /* (G8C) */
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
    port = MEM32(0x1CB8B4u); if (svshop2_on()) { extern uint32_t coop_blk_val(int who, uint32_t a); port = coop_blk_val(0, 0x1CB8B4u); } if (port >= 4u) port = 0;   /* (SVSHOP2) player 1's own pad */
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
    else { int j; for (i = 0, j = 1; j < sv9_nd; j++) if ((int32_t)(sv9_drop[j].t - sv9_drop[i].t) < 0) i = j; }   /* (the oldest gives way) */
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
    if (sv19_hud()) {
        int ly=sv_fin7_low+4;
        if (ly<84) ly=84;
        MEM32(el+0xC)=(uint32_t)(ly+32); /* stable even while F8B blinks */
        if (svdbg_on() && ly+54>170) { MEM32(el+8)=12u; MEM32(el+0x10)=466u; }
        else { MEM32(el+8)=50u; MEM32(el+0x10)=540u; }
    }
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
            sv9v_dur0 = sv9v_dur = 8.0f * (50.0f + 10.0f * (float)sv_wave) * sv50r_shield();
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
            vs_notice_post(tt_mode_text("SAPPER WITH ORTHANC'S FIRE: KILL HIM FROM AFAR!", "ZAPADOR CON FUEGO DE ORTHANC: MATALO DE LEJOS!"), 2600u, 1, 0xFF3030FFu, 1);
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
    if (sv30_points < (double)cost) { sv_msg(tt_mode_text("NOT ENOUGH POINTS", "FALTAN PUNTOS"), 900u); tt_dbg("[SVSHOPLOG] refused row %d price %d points %.0f: %s\n", sv30_row, cost, sv30_points, "NOT ENOUGH POINTS"); return; }
    if (sv30_row == 0 && g8c_shop()) {   /* (G8C) one more combo learned */
        if (!g8c_buy(0)) { sv_msg(tt_mode_text("YOU HAVE EVERY COMBO", "YA TIENES TODOS LOS COMBOS"), 1200u); tt_dbg("[SVSHOPLOG] refused row %d price %d points %.0f: %s\n", sv30_row, cost, sv30_points, "YOU HAVE EVERY COMBO"); return; }
        (void)id; (void)args;
    } else if (sv30_row == 0) {
        id = sv30_combo(h);
        if (id < 0) { sv_msg(tt_mode_text("COMBO: TRY OTHER ATTACKS", "COMBO: PRUEBA OTROS ATAQUES"), 1200u); tt_dbg("[SVSHOPLOG] refused row %d price %d points %.0f: %s\n", sv30_row, cost, sv30_points, "COMBO: TRY OTHER ATTACKS"); return; }
        args[0] = (uint32_t)id; args[1] = 1; args[2] = h;
        tt_gcall(0x000D2570u, 0, 3, args);
        if (!MEM8(0x4AC5B0u + h * 0x50u + (uint32_t)id)) {
            if (svshop2_on()) { sv_msg(tt_mode_text("COMBO NOT AVAILABLE", "COMBO NO DISPONIBLE"), 1200u); tt_dbg("[SVSHOP2] combo %d for hero %u refused by the game: no points taken\n", id, h); }   /* (was silent) */
            return;
        }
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
        if (sv_noup() || sv_up[0][k] >= 3 || (k == SVU_QUICK && sv_solo() && svh5_on())) {   /* (SVHUD5) alone there is nobody to raise: 300 points for nothing */ sv_msg(tt_mode_text("UPGRADE UNAVAILABLE", "MEJORA NO DISPONIBLE"), 900u); tt_dbg("[SVSHOPLOG] refused row %d price %d points %.0f: %s\n", sv30_row, cost, sv30_points, "UPGRADE UNAVAILABLE"); return; }
        sv_up[0][k]++;
        if (k == SVU_ARCHER) sv_ammo_add(0, 10);
    }
    sv30_points -= (double)cost;
    if (svshop2_on()) {   /* (SVSHOP2) say it was bought (it was silent: no telling a buy from nothing) */
        static const char *const bought_en[6] = { "COMBO", "POTION", "ARMOUR", "LIFE LEECH", "ARROWS", "REVIVE" };
        char b2[48]; snprintf(b2, sizeof b2, tt_mode_text("BOUGHT: %s (-%d)", "COMPRADO: %s (-%d)"),
            tt_mode_text(bought_en[sv30_row], sv30_names[sv30_row]), cost);
        sv_msg(b2, 1200u); sv_sfx25(3);
        tt_dbg("[SVSHOP2] bought row %d price %d points left %.0f wave %d state %d\n", sv30_row, cost, sv30_points, sv_wave, vs_state);
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] buy site %d row %d price %d points %.3f\n",
        sv30_site, sv30_row, cost, sv30_points);
}
static int svshop2_rawok;   /* (jefes23 SVSHOPLOG) */
/* (SVSHOP4, jefes42) BACK only opens the shop and only B closes it (four of six openings of a played match were closed by a second BACK).
 * Opened, no press counts until every button is up; a pad read that fails keeps the last one; the B that closes does nothing else to the hero
 * until it is up; pushed away from a stall it stays open. Every closing is logged with its time and why. TT_VS_OLDSVSHOP4: as before */
static int svshop4_wait, svshop4_open; static uint32_t svshop4_t, svshop4_drain;
static const char *svshop4_why;
static int svshop4_on(void) { static int v = -1; if (v < 0) { v = getenv("TT_VS_OLDSVSHOP4") == NULL; tt_dbg("[SVSHOP4] BACK opens, only B closes: %s\n", v ? "on" : "off"); } return v && svshop2_on(); }
static void svshop4_watch(void)   /* the opening and the closing, whoever did it */
{
    int o = sv30_menu != 0;
    if (o == svshop4_open) return;
    svshop4_open = o;
    if (o) { svshop4_t = coop_now(); svshop4_wait = 1; svshop4_why = NULL; }
    else tt_dbg("[SVSHOP4] shop closed at t %u after %u ms: %s\n", coop_now(), coop_now() - svshop4_t, svshop4_why ? svshop4_why : "out of the frame (oil, a new match)");
}
static void sv30_frame(void)
{
    uint32_t port, held, press; XBOX_INPUT_STATE st;
    int i, zone, oldsite, price; float p[3], dx, dy, dz;
    svh5_add[0] = 0; svh5_dir = NULL;   /* (SVHUD5) */
    if (!sv30_enabled(NULL)) { sv30_text[0] = 0; return; }
    if (!sv26_ready26 || !coop_va_ok(coop_first_char, 0x500u) ||
        (int32_t)MEM32(coop_first_char + 0x2FCu) <= 0 || coop_down[0] || vs_fell[0]) {
        if (svshop4_on()) { if (sv30_menu) svshop4_why = "the hero is down"; svshop4_drain = 0; }
        sv30_menu = 0; c6e_any = 0; sv30_text[0] = 0; sv30_buttons = 0xFFFFFFFFu; if (svshop4_on()) svshop4_watch(); return;
    }
    port = MEM32(0x1CB8B4u);
    if (svshop2_on()) { extern uint32_t coop_blk_val(int who, uint32_t a); port = coop_blk_val(0, 0x1CB8B4u); }   /* (SVSHOP2) player 1's own port: the frame
         * could run with player 2's context in place (port 1, no pad there) and BACK was never seen (jefes21: no shop open in a whole match) */
    if (port >= 4u) port = 0;
    memset(&st, 0, sizeof st);
    if (xbox_InputGetState(port, &st) == 0) {
        svshop2_rawok = 0;
        if (svshop2_on()) { XBOX_INPUT_STATE raw; if (tt_svshop_raw(port, &raw, sizeof raw)) { st = raw; svshop2_rawok = 1; } }   /* (SVSHOP2) as pressed, before the hold below */
        held = (st.Gamepad.bAnalogButtons[2] > 64 ? 4u : 0u)
            | (st.Gamepad.bAnalogButtons[1] > 64 ? 8u : 0u)
            | (st.Gamepad.wButtons & 3u)
            | (c6e_on() && (st.Gamepad.wButtons & 0x20u) ? 16u : 0u);   /* (C6E) BACK */
        if (svshop2_on() && sv30_menu) {   /* (SVSHOP2) in the shop: A buys as X does, the stick picks as the d-pad does */
            if (st.Gamepad.bAnalogButtons[0] > 64) held |= 4u;
            if (svshop3_on()) {   /* (SVSHOP3) one row per push of the stick: back to the middle before the next */
                static int armed3 = 1; int ly3 = st.Gamepad.sThumbLY;
                if (ly3 > -8000 && ly3 < 8000) armed3 = 1;
                else if (armed3 && (ly3 > 16000 || ly3 < -16000)) { held |= ly3 > 0 ? 1u : 2u; armed3 = 0; }
            } else {
            if (st.Gamepad.sThumbLY > 16000) held |= 1u;
            if (st.Gamepad.sThumbLY < -16000) held |= 2u;
            }
        }
        if (svshop2_on() && (held & 16u) && !(sv30_buttons & 16u)) tt_dbg("[SVSHOP2] BACK on port %u (context port %u) menu %d state %d\n", port, MEM32(0x1CB8B4u), sv30_menu, vs_state);
        if (svshop2_on() && sv30_menu && (held & ~sv30_buttons & 15u) && !getenv("TT_VS_OLDSVSHOPLOG"))   /* (jefes23 SVSHOPLOG) every press in the shop: jefes22 showed it open twice
            * and no buy nor refusal at all; the pad as read (A, B, X analog, the buttons), so the next log says where it stops */
            tt_dbg("[SVSHOPLOG] press %X in the shop: row %d points %.0f A %u B %u X %u buttons %04X raw %d\n", held & ~sv30_buttons & 15u, sv30_row, sv30_points,
                st.Gamepad.bAnalogButtons[0], st.Gamepad.bAnalogButtons[1], st.Gamepad.bAnalogButtons[2], st.Gamepad.wButtons, svshop2_rawok);
        if (svshop4_on() && (sv30_menu || svshop4_drain) && !svshop2_rawok && sv30_buttons != 0xFFFFFFFFu) held = sv30_buttons;   /* (SVSHOP4) the pad as pressed not read: what was held still is */
        press = held & ~sv30_buttons;
        sv30_buttons = held;
        if (svshop4_on()) {
            svshop4_watch();   /* (closed since the last frame by something else) */
            if (svshop4_wait) { if (held) press = 0; else svshop4_wait = 0; }
            if (svshop4_drain) {   /* the B that closed it */
                if (!sv30_menu && (held & 8u) && coop_now() - svshop4_drain < 3000u) tt_svshop_eat(port, 60u);
                else svshop4_drain = 0;
            }
        }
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
    if (!(c6e_any && sv30_menu) && !(svshop4_on() && sv30_menu) && (oldsite != sv30_site || sv30_site < 0)) sv30_menu = 0;   /* (SVSHOP4: pushed off the stall, still open) */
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
        if ((press & 8u) || (c6e_any && (press & 16u) && !svshop4_on())) { if (svshop4_on()) { svshop4_why = "B"; svshop4_drain = coop_now() | 1u; tt_svshop_eat(port, 60u); } sv30_menu = 0; c6e_any = 0; if (svshop3_on()) tt_dbg("[SVSHOP3] shop closed (press %X) points %.0f\n", press, sv30_points); }
        else {
            int mv3 = 1;
            if (svshop3_on()) {   /* (SVSHOP3) the buy's frame and the 250 ms after it move no row */
                if ((press & 4u) || (svshop2_buy_t && coop_now() - svshop2_buy_t < 250u)) mv3 = 0;
                if (!mv3 && (press & 3u)) { static int lg3; if (lg3++ < 30) tt_dbg("[SVSHOP3] move %X ignored: with or just after a buy (row %d)\n", press & 3u, sv30_row); }
            }
            if (mv3 && (press & 1u)) sv30_row = (sv30_row + rows - 1) % rows;
            if (mv3 && (press & 2u)) sv30_row = (sv30_row + 1) % rows;
            if (press & 4u) { svshop2_buy_t = coop_now() | 1u; if (svshop3_on()) tt_dbg("[SVSHOP3] buy row %d of %d points %.0f\n", sv30_row, rows, sv30_points); sv30_buy(); }
        }
    } else if (c6e_on() && (press & 16u) && sv30_enabled("TT_VS_SVNOSHOP")) {   /* (C6E) BACK: the shop here */
        sv30_menu = 1; c6e_any = 1;
        if (svshop3_on()) tt_dbg("[SVSHOP3] shop open (BACK) points %.0f rows %d\n", sv30_points, sv9d_rows());
        if (getenv("TT_VS_SVLOG")) tt_dbg("[C6E] shop open anywhere points %.0f\n", sv30_points);
    } else if (sv30_site >= 0 && (press & 4u)) {
        sv30_menu = 1;
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SV30] shop open site %d zone %d live_time 1\n",
            sv30_site, sv30_site == 0 ? 1 : sv30_site == 1 ? 2 : sv26_total26());
    }
    if (svshop4_on()) svshop4_watch();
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
        if (svshop2_on()) {   /* (SVSHOP2) the keys said in words; his hero holds still while it is open */
            char *k = strstr(sv30_text, "^v X B");
            if (k && (size_t)(k - sv30_text) + 24u < sizeof sv30_text) snprintf(k, sizeof sv30_text - (size_t)(k - sv30_text), "%s", tt_mode_text("^v A BUY B EXIT", "^v A COMPRA B SALE"));
            tt_svshop_eat(port, 150u);
        }
    }
    else if (sv30_neargate && !getenv("TT_VS_SVNOGATEHINT"))
        snprintf(sv30_text, sizeof sv30_text, tt_mode_text("ZONE LOCKED | %d POINTS | %s", "ZONA CERRADA | %d PUNTOS | %s"),
            300 * sv26_open26, sv30_gate_ready() ? tt_mode_text("# OPEN", "# ABRIR") : tt_mode_text("# OPEN AFTER WAVES", "# ABRIR TRAS OLEADAS"));
    else if (sv30_neargate) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("POINTS %d | # OPEN (%d)%s", "PUNTOS %d | # ABRIR (%d)%s"),
        (int)sv30_points, 300 * sv26_open26, sv30_gate_ready() ? "" : tt_mode_text(" MORE WAVES NEEDED", " FALTAN RONDAS"));
    else if (sv30_site >= 0 && !sv19_shop_panel()) snprintf(sv30_text, sizeof sv30_text,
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
            svh5_dir = t8 ? (!strcmp(d8, "AHEAD") ? tt_mode_text("ORCS AHEAD", "ORCOS DELANTE") : !strcmp(d8, "BEHIND") ? tt_mode_text("ORCS BEHIND", "ORCOS DETRAS") : t8) : NULL;   /* (SVHUD5) */
            if (t8) snprintf(sv30_text, sizeof sv30_text, tt_mode_text("WAVE %d - %d LEFT - ORCS %s", "OLEADA %d - QUEDAN %d - ORCOS %s"),
                sv_wave, sv_need > sv_kills ? sv_need - sv_kills : 0, t8);
        }
    }
    if (!getenv("TT_VS_OLDSVLEFTBOSS") && sv_need <= sv_kills && sv_boss_e && sv_boss_required && sv_standing(sv_boss_e)) {
        /* (SVLEFTBOSS) bots L8 Westfold: "QUEDAN 0" for minutes with the captain's bar up: the wave was waiting for him */
        char *z = strstr(sv30_text, "QUEDAN 0"), *y = strstr(sv30_text, " 0 LEFT");
        if (z && (z[8] == 0 || z[8] == ' ')) { char rest[128]; snprintf(rest, sizeof rest, "%s", z + 8); snprintf(z, sizeof sv30_text - (size_t)(z - sv30_text), "QUEDA JEFE%s", rest); }
        else if (y && (y[7] == 0 || y[7] == ' ')) { char rest[128]; snprintf(rest, sizeof rest, "%s", y + 7); snprintf(y, sizeof sv30_text - (size_t)(y - sv30_text), " BOSS LEFT%s", rest); }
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
            snprintf(svh5_add, sizeof svh5_add, "%s", add9);   /* (SVHUD5) */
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
/* (SVSHOP3, jefes25) the open shop as a panel: title and points, one row per item (name; price green if it can be
 * paid, red if not, grey if sold out), the chosen row lit, the keys (or the last buy's answer) in its foot.
 * Split screen keeps the old line (the HUD is cut per view there). */
static int svshop3_panel(void)
{
    extern int tt_split_marks_views(void);
    return svshop3_on() && svshop2_on() && sv30_menu && sv_on() && !sv_over && !tt_split_marks_views();
}
static void svshop3_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el, logt;
    static const char *const en3[6] = { "COMBO", "1 POTION", "ARMOUR", "LIFE LEECH", "ARROWS", "REVIVE" };
    int rows, r, keep, x0 = 140, w0 = 360, y0, rh = 26, n = 0, price, ok, h;
    char name[48], pr[24], t[64]; const char *foot; uint32_t fcol;
    if (!svshop3_panel() || tt_vs_results_shown() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (svh5_on()) { svh5_shop(tmpl); return; }   /* (SVHUD5) the list and its card */
    if (!el) el = xbox_ContiguousAlloc(40u * 0xDCu, 16u);   /* (5 + 3 a row + 2: ten rows fit) */
    if (!el) return;
    rows = sv9d_rows(); if (rows > 10) rows = 10;
    h = 40 + rows * rh + 42;
    y0 = (480 - h) / 2; if (y0 < 64) y0 = 64;
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 - 3, y0 - 3, w0 + 6, h + 6, 0xF0406080u);   /* bronze frame (ABGR) */
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0, y0, w0, h, 0xEC100C0Cu);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 8, y0 + 2, 150, 32, 0xFF40C0FFu, tt_mode_text("SHOP", "TIENDA"));
    snprintf(t, sizeof t, tt_mode_text("%d POINTS", "%d PUNTOS"), (int)sv30_points);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 - 188, y0 + 2, 180, 32, 0xFF80FFFFu, t);
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 + 8, y0 + 36, w0 - 16, 2, 0xFF40C0FFu);
    keep = sv30_row;
    for (r = 0; r < rows; r++) {
        int y = y0 + 40 + r * rh;
        sv30_row = r; ok = 1; price = 0;
        if (sv9l_istrap()) { snprintf(name, sizeof name, "%s", tt_mode_text("BOILING OIL", "ACEITE HIRVIENDO")); price = SV9L_PRICE; if (sv9l_until) ok = -1; }
        else if (sv9d_issharp()) {
            if (sv9d_sharp >= 3) { snprintf(name, sizeof name, "%s 3/3", tt_mode_text("SHARPEN", "AFILAR")); ok = -1; }
            else { snprintf(name, sizeof name, "%s %d/3", tt_mode_text("SHARPEN", "AFILAR"), sv9d_sharp + 1); price = sv9d_price(); }
        } else if (sv9c_isbox()) {
            price = sv9t_price();
            snprintf(name, sizeof name, "%s", price < SV9C_PRICE ? tt_mode_text("BOX AT THE FAIR", "COFRE DE FERIA") : tt_mode_text("MYSTERY BOX", "COFRE MISTERIOSO"));
        } else if (r < 6) { snprintf(name, sizeof name, "%s", tt_mode_text(en3[r], sv30_names[r])); price = sv30_prices[r]; }
        else { snprintf(name, sizeof name, "?"); ok = -1; }
        if (ok > 0 && sv30_points < (double)price) ok = 0;
        if (r == keep) cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 + 6, y + 1, w0 - 12, rh - 2, 0xD0285A8Cu);   /* the chosen row: amber */
        cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 12, y - 3, 230, 32, r == keep ? 0xFFFFFFFFu : 0xFFB4B4B4u, name);
        if (ok < 0) snprintf(pr, sizeof pr, "%s", tt_mode_text("SOLD OUT", "AGOTADO")); else snprintf(pr, sizeof pr, "%d", price);
        cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + w0 - 112, y - 3, 102, 32, ok < 0 ? 0xFF808080u : ok ? 0xFF50E050u : 0xFF4848FFu, pr);
    }
    sv30_row = keep;
    foot = tt_mode_text("A BUY  B EXIT  ^v CHOOSE", "A COMPRAR  B SALIR  ^v ELEGIR"); fcol = 0xFFC8C8C8u;
    if (svshop2_buy_t && coop_now() - svshop2_buy_t < 1500u && vs_text[0] && (int32_t)(coop_now() - vs_banner_until) < 0) { foot = vs_text; fcol = 0xFF40E0FFu; }
    cq_hud_bar(el + 0xDCu * (uint32_t)n++, x0 + 8, y0 + h - 40, w0 - 16, 2, 0xFF40C0FFu);
    cq_hud_text(el + 0xDCu * (uint32_t)n++, tmpl, x0 + 8, y0 + h - 36, w0 - 16, 32, fcol, foot);
    if (!logt || coop_now() - logt >= 5000u) { logt = coop_now() | 1u; tt_dbg("[SVSHOP3] panel rows %d row %d points %.0f box %d,%d %dx%d elements %d\n", rows, keep, sv30_points, x0, y0, w0, h, n); }
}
static void sv19_shop(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size,uint32_t alignment);
    extern int tt_split_marks_views(void);
    static uint32_t el;
    int x; char text[32];
    if (!sv30_enabled("TT_VS_SVNOPOINTS") || !sv26_ready26 || sv30_site<0 || sv30_menu ||
        sv30_neargate || vs_state!=0 || sv_over || tt_vs_results_shown() ||
        !coop_va_ok(tmpl,0xDCu) || tt_split_marks_views() || coop_now()-vs_round_t0<1200u ||
        (vs_notice_live && (int32_t)(vs_banner_until-coop_now())>0)) return;
    if (!el) el=xbox_ContiguousAlloc(2u*0xDCu,16u);
    if (!el) return;
    x=sv_solo()?420:214;
    snprintf(text,sizeof text,tt_mode_text("X SHOP %d","X COMPRAR %d"),(int)sv30_points);
    { int y5=svh5_bar_on()?300:390;   /* (SVHUD5) clear of the boss's bar and of the notices */
    cq_hud_bar(el,x,y5,212,36,0xD0141010u);
    cq_hud_text(el+0xDCu,tmpl,x+4,y5+2,204,32,0xFF80D0FFu,text); }
}
static const char *sv30_banner(void)
{
    static uint32_t last;
    int shop2 = svshop2_on() && sv30_menu;   /* (SVSHOP2) the open shop is shown over notices, and between waves */
    if (svshop3_panel()) return NULL;   /* (SVSHOP3) the panel shows it: the line shows the wave */
    if (!shop2 && sv_on() && (getenv("TT_VS_SVOLDHUD") || vs_notice_live || getenv("TT_VS_NOMSGQUEUE"))
        && vs_text[0] && (int32_t)(coop_now() - vs_banner_until) < 0) {
        uint32_t remaining = vs_banner_until - coop_now();
        if (getenv("TT_VS_NOMSGQUEUE") && sv44_notice(vs_text, remaining)) { vs_text[0] = 0; vs_banner_until = 0; }
        else if (!getenv("TT_VS_NOMSGQUEUE")) return NULL;
    }
    if (!sv30_enabled(NULL) || (vs_state != 0 && !(shop2 && vs_state == 1)) || sv_over || !sv26_ready26
        || tt_vs_results_shown() || (!shop2 && coop_now() - vs_round_t0 < 1200u)) return NULL;
    if (sv30_neargate && !sv30_menu && !getenv("TT_VS_SVNOGATEHINT")) return NULL;
    /* Brief native notices (including denial) remain readable. */
    if (sv19_shop_panel() && sv30_site>=0 && !sv30_neargate && !sv30_menu) return NULL;
    if ((getenv("TT_VS_NOMSGQUEUE") && coop_now() < sv_msg_until) || !sv30_text[0]) return NULL;
    if (getenv("TT_VS_SVLOG") && coop_now() - last >= 5000u) {
        last = coop_now(); tt_dbg("[SV30] hud menu %d row %d site %d gate %d: %s\n",
            sv30_menu, sv30_row, sv30_site, sv30_neargate, sv30_text);
    }
    return sv30_text;
}
static int sv30_text16(const char *t, uint16_t *u, int max)
{
    extern int tt_accents16(uint16_t *u, int n, int max); int i;
    if (t != sv30_text) return 0;
    for (i = 0; t[i] && i < max - 1; i++)
        u[i] = t[i] == '#' ? 0x25A1u : t[i] == '@' ? 0x25CBu : (uint8_t)t[i];
    u[i] = 0; return tt_accents16(u, i, max);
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
    if (sv50r_on()) z = sv50r_zone(sv_wave + 1);   /* (SV50R) the 6th and the 11th open a zone */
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
        else {
            /* (A9SV) try the seed's substitute(s) first, same checks, same zone. */
            unsigned j=i-nt,which; float sub[3]; int tried=0;
            if(sv26_seeds26[j].level!=li)continue;
            for(which=0;!a9sv_old26() && a9sv_sub_lookup26(li,sv26_seeds26[j].p,which,sub);++which) {
                int u=vs_union_walk(sub[0],sub[1]);
                float ray=vs_ray(sub[0],sub[1],sub[2]+6.0f,sub[0],sub[1],sub[2]-18.0f);
                int zreal=sv26_zone(sub),zwant=(int)sv26_seeds26[j].zone;
                int f4h=sv_f4h_reach(sub,who); uint32_t pm=coop_va_ok(h,0x500u)?MEM32(h+0x2ECu):~0u;
                int ok = u==1 && ray>=0.0f && ray<1.0f && zreal==zwant
                    && sv26_ground26(sub,6,18) && fabsf(sub[2]+.5f-MEMF(h+0xF8u))<=3 && !sv26_seen(sub);
                ++a9sv_tries26;
                if (ok) ++a9sv_accepts26;
                else if (u==-1) ++a9sv_rejects26[A9SV_UNKNOWN];
                else if (u!=1) ++a9sv_rejects26[A9SV_BADU];
                else if (!(ray>=0.0f && ray<1.0f)) ++a9sv_rejects26[A9SV_RAY];
                else if (zreal!=zwant) ++a9sv_rejects26[A9SV_FLOOR];
                else ++a9sv_rejects26[A9SV_BLOCKED];
                a9sv_log26(li, zwant, zreal, "sust", (int)(j*10u+which), u, ray, pm, f4h, sub, ok);
                if (ok) { memcpy(q, sub, sizeof q); tried = 1; break; }
            }
            if (!tried) memcpy(q,sv26_seeds26[j].p,sizeof q);
        }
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

static uint32_t svvar_draw_entry(uint32_t e);   /* (SVFROZEN) versus_svvar.inc */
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
    zona_learn_heroes();   /* (ZONA) */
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
        if (!getenv("TT_VS_OLDSVJUMP")) {   /* (SVJUMP, from Conquest's CQ2J) a foe that jumps 15 u+ in one tick (a native revive /
            * level script no code of ours logs) and lands within 40 u of a player, in view: hidden at once, brought back far off */
            if (s->j_set && e != sv_boss_e && now - s->b45_admit > 1000u) {
                float jx = p[0] - s->j_at[0], jy = p[1] - s->j_at[1];
                if (jx * jx + jy * jy > 225.0f && sv26_nearest26(p) < 40.0f && sv26_seen(p)) {
                    static int jn; if (jn++ < 60 || getenv("TT_VS_SVLOG"))
                        tt_dbg("[SVJUMP] t %u wave %d e %08X from %.1f %.1f to %.1f %.1f %.1f: %.1f u from a player, in view: parked\n",
                            now, sv_wave, e, s->j_at[0], s->j_at[1], p[0], p[1], p[2], sv26_nearest26(p));
                    s->j_set = 0; sv26_park26(s, "face_jump"); continue;
                }
            }
            memcpy(s->j_at, p, sizeof s->j_at); s->j_set = 1;
        }
        if (!getenv("TT_VS_OLDSVUNSEEN") && e != sv_boss_e && !coop_is_lurtz(e) && !coop_boss_kind(e)) {   /* (SVUNSEEN) an orc in
            * view, under 30 u from a hero, that no frame draws (+0x49C bit 0x100 off: the mark the unseen player 2 had, COOPUNSEEN) for 3 s,
            * unhurt and not swinging: parked, the ledger brings it back elsewhere. A second time in the wave: left out and its kill
            * counted. A playtest, Amon Hen wave 1 (jefes20): the last orc, a fresh clone, stood 15 s at 8-15 u from Aragorn, locked on
            * and never hit (+0x49C 8000/8400, the others 8100/8500); every park waited for it out of view, and the wave never ended */
            int32_t hpu = (int32_t)MEM32(e + 0x2FC); float du = sv26_nearest26(p);
            if (s->unseen_wave != sv_wave) { s->unseen_wave = sv_wave; s->unseen_n = 0; }
            if ((MEM32(e + 0x49C) & 0x100u) || MEM8(e + 0x466) || du >= 30.0f || hpu != s->unseen_hp || now - s->b45_admit < 1500u
                || coop_down[0] || vs_fell[0] || !sv26_seen(p)) { s->unseen_t = 0; s->unseen_hp = hpu; }
            else if (!s->unseen_t) s->unseen_t = now | 1u;
            else if (now - s->unseen_t >= 3000u) {
                ++s->unseen_n; s->unseen_t = 0;
                { static unsigned n; if (n++ < 60u || !(n % 100u)) tt_dbg("[SVUNSEEN] t %u wave %d e %08X in view %.1f u off, not drawn 3 s (+49C %08X +110 %08X hp %d pm %d): %s (n %d)\n",
                    now, sv_wave, e, du, MEM32(e + 0x49C), MEM32(e + 0x110), hpu, (int)MEM32(e + 0x2ECu), s->unseen_n >= 2 ? "left out, kill counted" : "parked", s->unseen_n); }
                if (s->unseen_n >= 2) { s->badput = 2; if (sv_kills < sv_need) ++sv_kills; }
                sv26_park26(s, "unseen"); continue;
            }
        }
        if ((svtp_park_e && e == svtp_park_e) || (svtp2_on() && svtp2_take(e))) { if (e == svtp_park_e) svtp_park_e = 0;   /* (SVTAILPARK) the tail no site could take; (SVTAILPARK2) per orc, this wave only */
            if (e != sv_boss_e && !coop_is_lurtz(e) && !coop_boss_kind(e)) { sv26_park26(s, "tail_nosite"); continue; } }
        if (!getenv("TT_VS_OLDSVFROZEN") && e != sv_boss_e && !coop_is_lurtz(e) && !coop_boss_kind(e) && !svbow_recent(e, now)) {   /* (SVFROZEN, 2026-12-21) jefes31,
            * Amon Hen wave 1: the last orc (a Fangorn donor, 81DF99E0) sat 50 s in state 6 / pose 0x29 at 1-20 u from Aragorn, unseen,
            * never hit (hp 150 to the end), marked; SVUNSEEN skips a "swinging" orc, A10WD would close the wave at 40 s and the player
            * quit at 38. Now an orc within 14 u of a hero whose state, pose and life stay the same 5 s: first its body is readied
            * (0x53000 on +0x3D8, as B24 does for a riser) and its swing flag cleared; 5 s more, parked (the ledger brings it back
            * fresh); a third time in the wave, left out and its kill counted. TT_VS_OLDSVFROZEN=1: off. Log tag [SVFROZEN] */
            int32_t hpf = (int32_t)MEM32(e + 0x2FC); float df = sv26_nearest26(p);
            uint32_t stf = MEM32(e + 0x408), pof = MEM32(e + 0x41C);
            /* (SVFROZEN2, 2026-12-22) state, pose and life alone also match a healthy orc that circles or waits his turn 5 s: J38, at
             * 20-30 fps, 15-35 a game were readied, parked in the player's view or had their kill given away, their clips running all
             * the while. Frozen now = no frame draws him, or his clip (+0x248 slot, +0x24C ms of the instance at +0x3D0) stands still;
             * one whose clip runs counts only after 20 s within 1 u of the same spot. The time adds up tick by tick, 100 ms at most
             * each, so a hitch of the whole game freezes nobody. TT_VS_OLDSVFROZEN2=1: as before. Log tag [SVFROZEN2] */
            int f2 = !getenv("TT_VS_OLDSVFROZEN2"); uint32_t fin = MEM32(e + 0x3D0), fdt = now - s->frz_last; s->frz_last = now;
            if (f2) {
                uint32_t c0 = 0, c1 = 0; int still;
                if (coop_va_ok(fin, 0x260u)) { c0 = MEM32(fin + 0x248u); c1 = MEM32(fin + 0x24Cu); }
                still = !(MEM32(e + 0x49C) & 0x100u) || (c0 == s->frz_c0 && c1 == s->frz_c1);
                s->frz_c0 = c0; s->frz_c1 = c1;
                if (s->frz_t && fdt > 100u) s->frz_t += fdt - 100u;   /* a long tick counts 100 ms */
                s->frz_still = still ? s->frz_still + (fdt < 100u ? fdt : 100u) : 0u;
                if (!still) {
                    float fx = p[0] - s->frz_at[0], fy = p[1] - s->frz_at[1];
                    if (fx * fx + fy * fy > 1.0f) { s->frz_t = 0; s->frz_at[0] = p[0]; s->frz_at[1] = p[1]; }
                }
            }
            if (s->frz_wave != sv_wave) { s->frz_wave = sv_wave; s->frz_n = 0; }
            if (hpf != s->frz_hp || stf != s->frz_st || pof != s->frz_po || df >= 14.0f || now - s->b45_admit < 3000u || coop_down[0] || vs_fell[0]) {
                s->frz_t = 0; s->frz_still = 0; s->frz_hp = hpf; s->frz_st = stf; s->frz_po = pof; }
            else if (!s->frz_t) s->frz_t = now | 1u;
            else if (f2 ? s->frz_still >= 5000u || now - s->frz_t >= 20000u : now - s->frz_t >= 5000u) {
                uint32_t lived = now - s->frz_t, stood = s->frz_still;
                uint32_t a0 = 0; int drawn = svvar_draw_entry(e) != 0;
                ++s->frz_n; s->frz_t = 0; s->frz_still = 0;
                { static unsigned n; if (n++ < 60u || !(n % 100u)) tt_dbg("[SVFROZEN%s] t %u wave %d e %08X %.1f u off, state %X pose %X swing %u hp %d %u ms unchanged, clip still %u ms (+49C %08X +110 %08X pm %d draw entry %d seen %d): %s (n %d)\n",
                    f2 ? "2" : "", now, sv_wave, e, df, stf, pof, (unsigned)MEM8(e + 0x466), hpf, lived, stood, MEM32(e + 0x49C), MEM32(e + 0x110), (int)MEM32(e + 0x2ECu), drawn, sv26_seen(p),
                    s->frz_n >= 3 ? "left out, kill counted" : s->frz_n == 2 ? "parked" : "readied", s->frz_n); }
                if (s->frz_n == 1) { MEM8(e + 0x466) = 0; tt_gcall(0x00053000u, e + 0x3D8u, 1, &a0); s->frz_st = MEM32(e + 0x408); s->frz_po = MEM32(e + 0x41C); }
                else { if (s->frz_n >= 3) { s->badput = 2; if (sv_kills < sv_need) ++sv_kills; }
                    sv26_park26(s, "frozen"); continue; }
            }
        }
        {   /* (ZONA) out of the heroes' floor, under it or over it: back where he stood; the third time, parked (the boss: put back only) */
            int zg = zona_guard(e, p, now, "SV");
            if (zg == 2 && e != sv_boss_e && !coop_is_lurtz(e) && !coop_boss_kind(e)) { sv26_park26(s, "outside"); continue; }
            if (zg) sv26_xyz26(e, p);
        }
        if ((int32_t)(now - s->ground_check) >= 0) {
            s->ground_check = now + 750u;
            if (!vs_bad_npc_ground(p, now - s->r3_near >= 3500u)) s->bad_ground_since = 0;
            else if (!s->bad_ground_since) s->bad_ground_since = now | 1u;
            else if ((int32_t)(now - s->bad_ground_since) >= (svwg_is(e) ? 5000 : 2200) && e != sv_boss_e
                     && !coop_is_lurtz(e) && !coop_boss_kind(e)) {
                if (getenv("TT_VS_SVGNDLOG")) {   /* (SVGND) which test said bad ground, and would a longer ray have found the floor */
                    static int gn; if (gn++ < 400) tt_dbg("[SVGND] t %u e %08X at %.2f %.2f %.2f cell %d near_ms %u ray13 %.2f ray36 %.2f ray510 %.2f knock %X\n",
                        now, e, p[0], p[1], p[2], vs_union_walk(p[0], p[1]), now - s->r3_near,
                        vs_ray(p[0], p[1], p[2] + 1.0f, p[0], p[1], p[2] - 3.0f), vs_ray(p[0], p[1], p[2] + 3.0f, p[0], p[1], p[2] - 6.0f),
                        vs_ray(p[0], p[1], p[2] + 5.0f, p[0], p[1], p[2] - 10.0f), MEM32(e + 0x49C));
           if (gn < 400) { int w; for (w = 0; w < 2; w++) { uint32_t a = w ? coop_p2 : coop_first_char; float hx, hy, hz;   /* (SVGND) the heroes: the same rays at their feet */
               if (a < 0x10000u) continue; hx = MEMF(a + 0xF0); hy = MEMF(a + 0xF4); hz = MEMF(a + 0xF8);
               tt_dbg("[SVGND]   P%d at %.2f %.2f %.2f d %.1f dz %.2f ray13 %.2f ray36 %.2f cell %d | orc 0x104 %.2f\n", w + 1, hx, hy, hz,
                   sqrtf((hx - p[0]) * (hx - p[0]) + (hy - p[1]) * (hy - p[1])), hz - p[2],
                   vs_ray(hx, hy, hz + 1.0f, hx, hy, hz - 3.0f), vs_ray(hx, hy, hz + 3.0f, hx, hy, hz - 6.0f), vs_union_walk(hx, hy), MEMF(e + 0x104)); } }
                }
                if (vs_ground_rescue(e, p)) { s->bad_ground_since = 0; continue; }   /* (SVGR) */
                sv_r3_trap2(p, 180000u);   /* (SVBAN) bad ground: 3 min */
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
                if (sv_seen_hold(s, p, "idle")) s->idle_t = now | 1u; else { sv26_idle26++; sv26_park26(s, "idle"); continue; }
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
                    if (sv_seen_hold(s, p, "stuck")) { s->stuck_t = now | 1u; s->stuck_from = s->stuck_best = d; }
                    else { sv26_stuck26++; sv26_park26(s, "stuck"); continue; }
                }
            }
        }
        if (!getenv("TT_VS_OLDREV3S") && s->r3_t) {   /* (REV3S) trapped: no blow either way, never at arm's length, no nearer */
            float dn = sv26_nearest26(p); int32_t hpn = (int32_t)MEM32(e + 0x2FC);
            int big = e == sv_boss_e || coop_is_lurtz(e) || coop_boss_kind(e) || sv_variant_actor25(e) == 3;
            /* (SVTRAP2, 2026-12-22) J38: 283 of 330 'trapped' orcs had walked more than 20 u from where they were let in -- they chased
             * a hero who runs, or SVTAIL1 had just brought them -- and yet both spots were barred (SVBAN: at the third time for the
             * whole level), so the sites ran out (Gimli: 83 'tail_nosite'). Now one who walks 12 u is on his way (60 s at most),
             * one put elsewhere starts afresh, bodies in contact (5.5 u) count as arm's length, and an orc who walked bars nothing.
             * TT_VS_OLDSVTRAP2=1: as before. Log tag [SVTRAP2] */
            int trp = !getenv("TT_VS_OLDSVTRAP2");
            if (trp) {
                float jx = p[0] - s->trp_prev[0], jy = p[1] - s->trp_prev[1], wx = p[0] - s->trp_from[0], wy = p[1] - s->trp_from[1];
                if (!s->trp_set || jx * jx + jy * jy > 36.0f) {
                    s->trp_set = 1; s->trp_walked = 0; s->trp_from[0] = p[0]; s->trp_from[1] = p[1];
                    s->r3_t = s->r3_near = now | 1u; s->r3_best = dn;
                } else if (wx * wx + wy * wy > 144.0f) {
                    s->trp_walked = 1; s->trp_from[0] = p[0]; s->trp_from[1] = p[1];
                    if (now - s->r3_t < 60000u) s->r3_near = now | 1u;
                }
                s->trp_prev[0] = p[0]; s->trp_prev[1] = p[1];
            }
            if (MEM8(e + 0x466) && dn > 8.0f && dn < 1e9f) s->r3_ranged = 1;
            if (big || s->r3_ranged || coop_down[0] || vs_fell[0] || (!sv_solo() && (coop_down[1] || vs_fell[1]))
                || hpn != s->r3_hp || dn <= (trp ? 5.5f : 3.5f) || dn >= 1e9f) {
                s->r3_t = s->r3_near = now | 1u; s->r3_hp = hpn; s->r3_best = dn;
            } else {
                if (dn < s->r3_best - 3.0f || s->r3_best >= 1e9f) { s->r3_best = dn; s->r3_near = now | 1u; }
                if (now - s->r3_t >= 20000u && now - s->r3_near >= 10000u && sv_seen_hold(s, p, "trapped")) {
                    s->r3_t = (now - 10000u) | 1u; s->r3_near = now | 1u;
                } else if (now - s->r3_t >= 20000u && now - s->r3_near >= 10000u) {
                    tt_dbg("[REV3S] trapped t %u wave %d e %08X d %.1f at %.1f %.1f %.1f site %.1f %.1f %.1f seen %d\n", now, sv_wave, e, dn,
                        p[0], p[1], p[2], s->f4j_at[0], s->f4j_at[1], s->f4j_at[2], sv26_seen(p));
                    if (!trp || !s->trp_walked) { sv_r3_trap(p); if (s->f4j_set) sv_r3_trap(s->f4j_at); }
                    else { static unsigned tn; if (tn++ < 40u || !(tn % 100u)) tt_dbg("[SVTRAP2] t %u wave %d e %08X walked here from %.1f %.1f: no spot barred (n %u)\n", now, sv_wave, e, s->f4j_at[0], s->f4j_at[1], tn); }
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
                if (!sv26_seen(p)) {
                    if (!sv_nearkeep_on()) { sv_f4m_parks++; sv26_park26(s, "standoff"); continue; }
                    sv_nearkeep(s, p, "standoff");   /* (SVNEARKEEP) */
                }
                s->f4m_go = now | 1u; sv_f4m_starts++;
            } else if (s->f4m_go) {
                if (!sv26_seen(p) && !sv_nearkeep_on()) { sv_f4m_parks++; sv26_park26(s, "standoff"); continue; }   /* (SVNEARKEEP) */
                if (!sv_f4m_step(s, p, pull_dt) && now - s->f4m_go >= 8000u) {
                    float fl[3]; memcpy(fl, p, sizeof fl);
                    if (sv26_ground26(fl, 1.5f, 3.0f)) sv28_flame(fl, 1.5f);
                    if (getenv("TT_VS_SVLOG")) tt_dbg("[F4M] give up t %u e %08X d %.1f slides %u\n", now, e, sv26_nearest26(p), sv_f4m_slides);
                    sv_f4m_parks++; sv26_park26(s, "standoff"); continue;
                }
                s->stuck_t = 0; s->idle_t = 0;
            }
        }
        if (!sv26_enemy_point26(p) && !sv_closed_near(p)) { sv26_park26(s, "closed"); continue; }   /* (SVCLOSEDNEAR) */
        if (sv26_nearest26(p) > (tt_sv_horde() ? 160.0f : 80.0f) && sv26_zone(p) <= sv26_open26) {   /* (C34H) the horde comes from far */
            if (!s->far) s->far = now | 1u;
            else if (now - s->far > 3000u) { sv26_park26(s, "far_3s"); continue; }
        } else s->far = 0;
        s->hp = (int32_t)MEM32(e + 0x2FC);
    }
    sv26_view26();
    if (now - sv26_refill26 >= (uint32_t)sv26_option26("TT_VS_SV26REFILL", svstg_on() ? svstg_gap() : tt_sv_horde() ? 250 : sv41_refill(), 50, 60000)) {   /* (SVSTG) */   /* (F4D) was 400; (C34H) the horde pours in */
        int c34h_n = 0;
        sv26_refill26 = now;
        if (!sv26_enemies26) sv26_skip26(SV26_SKIP_EMPTY);
        if (svlz_on() && sv50r_lurtz() && sv_boss_required && !sv_boss_e && !sv_over)   /* (SVLURTZ) the boss wave: Lurtz first */
            for (s = sv26_enemies26; s; s = s->next) if (coop_is_lurtz(s->e) && s->state != SV26_ACTIVE) {
                int a = sv26_admit(s, now); static unsigned lzn;
                if (a > 0 || (getenv("TT_VS_SVLOG") && lzn++ < 20u)) tt_dbg("[SVLURTZ] t %u wave %d: Lurtz %08X let in %d (state %d)\n", now, sv_wave, s->e, a, s->state);
                break; }
        { int mixed = svvar_refill(now);   /* (SVVAR) try one underrepresented native model first */
          if (mixed > 0) c34h_n = 1;
          s = sv26_enemies26;
          if (mixed >= 0 && !(mixed > 0 && (tt_sv_horde() ? svstg_on() : (!sv45_sites() || sv26_count() >= 8))))
          for (; s; s = s->next) {
            if (!sv26_foe26(s->e)) { sv26_skip26(SV26_SKIP_FOE); continue; }
            /* 1 admitted, -1 no destination for anyone this refill. */
            { int admitted = sv26_admit(s, now);
              if (admitted < 0 || (admitted > 0 && (tt_sv_horde() ? ++c34h_n >= (svstg_on() ? 1 : 6) : (!sv45_sites() || sv26_count() >= 8)))) break; }   /* (C34H) up to 6 a refill */
          }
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
                if (sv_seen_hold(s, p, "idle")) s->idle_t = now | 1u; else { sv26_idle26++; sv26_park26(s, "idle"); continue; }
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
                    if (sv_seen_hold(s, p, "stuck")) { s->stuck_t = now | 1u; s->stuck_from = s->stuck_best = d; }
                    else { sv26_stuck26++; sv26_park26(s, "stuck"); continue; }
                }
            }
        }
        if (!sv26_enemy_point26(p) && !sv_closed_near(p)) { sv26_park26(s, "closed"); continue; }   /* (SVCLOSEDNEAR) */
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
        if (svlz_on() && sv_boss_required && !sv_boss_e && !sv_over)   /* (SVLURTZ) the boss wave: Lurtz first */
            for (s = sv26_enemies26; s; s = s->next) if (coop_is_lurtz(s->e) && s->state != SV26_ACTIVE) {
                int a = sv26_admit(s, now); static unsigned lzn;
                if (a > 0 || (getenv("TT_VS_SVLOG") && lzn++ < 20u)) tt_dbg("[SVLURTZ] t %u wave %d: Lurtz %08X let in %d (state %d)\n", now, sv_wave, s->e, a, s->state);
                break; }
        { int mixed = svvar_refill(now);   /* (SVVAR) same priority in B44 rules */
          s = sv26_enemies26;
          if (mixed >= 0 && !(mixed > 0 && (!sv45_sites() || sv26_count() >= 8)))
          for (; s; s = s->next) {
            if (!sv26_foe26(s->e)) { sv26_skip26(SV26_SKIP_FOE); continue; }
            /* 1 admitted, -1 no destination for anyone this refill. */
            { int admitted = sv26_admit(s, now);
              if (admitted < 0 || (admitted > 0 && (!sv45_sites() || sv26_count() >= 8))) break; }
          }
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

/* (A10WD) the wave that still never ends.  SVTAIL1 brings back only unseen orcs past 40 u, and its last resort is for the
 * boss alone; F4K lowers the need to kills + 3 -- but when those last three stand out of reach (seen far off, stuck on a
 * ledge, a pathmap apart) nothing ever moves them, and "WAVE N" sits on screen with nobody to fight (user: "tras 3 rondas
 * no salen enemigos").  So, a kill clock of its own:
 *   40 s with no kill: every 3 s the farthest standing orc past 32 u is set down by a hero (out of sight if it can, else
 *   anywhere by him: FIN3's spot, 16-30 u) and sent at him; 12 at most a wave;
 *   the boss (his kills done) more than 40 u off for 30 s: the same, seen or not (SVTAIL1 waits for him out of sight);
 *   120 s with no kill (180 s while an orc stands within 10 u of a hero): the wave's kills are counted as done.
 * TT_VS_OLDA10WD=1: off.  Log tag [A10WD]. */
static uint32_t a10wd_t, a10wd_move_t, a10wd_boss_t; static int a10wd_wave = -100, a10wd_kills = -1, a10wd_moves;
static int a10wd_bring(uint32_t e, int i, uint32_t h, const char *what, float d, uint32_t now)
{
    float p[3];
    if (!sv_fin3_spot(p)) return 0;
    sv_put(e, p);
    if (i >= 0 && i < SV_MAXF) { sv_f[i].far_t = 0; sv_chase25[i].e = 0; }
    sv_tail_chase(e, h);
    ++a10wd_moves; a10wd_move_t = now | 1u;
    { static unsigned n; if (n++ < 40u || !(n % 200u)) tt_dbg("[A10WD] wave %d: %s %08X brought from %.0f u (no kill for %u s, n %d)\n", sv_wave, what, e, d, (now - a10wd_t) / 1000u, a10wd_moves); }
    return 1;
}
static void sv_a10wd(uint32_t now)
{
    /* (SVWARGTAIL, 2026-12-22) the last warg: his run takes him 30-50 u past the hero and back, and he was set down again every
     * 3 s in the middle of it (R50H round 26: brought from 32-34 u six times in 20 s, never a bite, then the wave closed over
     * him). A warg is fetched only from 90 u, no sooner than 10 s after the last time, and the last one has 45 s, not 25.
     * TT_VS_OLDSVWARGTAIL=1: as before. Log tag [SVWARGTAIL] */
    static int wt = -1; int wargs = 0;
    int i, near = 0, far_i = -1; float far_d = 32.0f; uint32_t far_h = 0;   /* (past FIN3's farthest ring, 30 u: one set down is not fetched again) */
    if (wt < 0) wt = !getenv("TT_VS_OLDSVWARGTAIL");
    if (getenv("TT_VS_OLDA10WD") || !sv_on() || sv_over || vs_state != 0 || sv_wave <= 0 || sv44_play()) return;
    if (a10wd_wave != sv_wave || a10wd_kills != sv_kills) {
        a10wd_wave = sv_wave; a10wd_kills = sv_kills; a10wd_t = now | 1u; a10wd_move_t = a10wd_boss_t = 0; a10wd_moves = 0; return; }
    if (sv_kills >= sv_need) {   /* (the boss alone is left) */
        uint32_t e = sv_boss_e, h; float d; int who = 0;
        a10wd_t = now | 1u;
        if (!sv_boss_required || !e || !coop_va_ok(e, 0x530u) || !sv_standing(e)) { a10wd_boss_t = 0; return; }
        h = sv_tail_hero(e, &d, &who);
        if (!h || d <= 40.0f) { a10wd_boss_t = 0; return; }
        if (!a10wd_boss_t) { a10wd_boss_t = now | 1u; return; }
        if (now - a10wd_boss_t >= 30000u && a10wd_bring(e, sv_find(e), h, "boss", d, now)) a10wd_boss_t = 0;
        return;
    }
    {   /* (SVTAILFAST) the wave's last 1-2 kills: the tail fetched from 20 s with no kill (not 40) and the wave closed at 60 s (not
         * 120/180: an orc standing near a hero for a minute without a blow is one no one can see or reach -- a playtest, Amon Hen
         * wave 1 at 8 of 9, the last orc unseen, then on another pathmap 35 u off: "the round ends and no other comes").
         * TT_VS_OLDSVTAILFAST=1: as before. Log tag [A10WD] */
    int tailfast = !getenv("TT_VS_OLDSVTAILFAST") && sv_need - sv_kills <= 2;
    int t2w = !getenv("TT_VS_OLDSVTAIL2");   /* (SVTAIL2) the tail fetched from 14 s (was 20), the wave closed at 40 s (was 60), 90 s with none near (was 120) */
    int svlast = tailfast && !getenv("TT_VS_OLDSVLAST") && sv_need - sv_kills <= 1;   /* (SVLAST, 2026-12-21) one orc left: fetched from
        * 10 s, the wave closed at 25 s with no kill (jefes31: the player gave up on the last one at 38 s). TT_VS_OLDSVLAST=1: off */
    if (now - a10wd_t < (svlast ? 10000u : tailfast ? (t2w ? 14000u : 20000u) : 40000u)) return;
    for (i = 0; i < sv_nf && i < SV_MAXF; i++) {
        uint32_t e = sv_f[i].e, h; float d; int who = 0;
        if (!sv_standing(e) || e == sv_boss_e || coop_is_lurtz(e)) continue;
        h = sv_tail_hero(e, &d, &who);
        if (!h) continue;
        if (d < 10.0f) near = 1;
        if (wt && svwg_is(e)) { ++wargs; if (d < 90.0f || (a10wd_move_t && now - a10wd_move_t < 10000u)) continue; }   /* (SVWARGTAIL) */
        if (d > far_d) { far_d = d; far_i = i; far_h = h; }
    }
    if (far_i >= 0 && a10wd_moves < 12 && (!a10wd_move_t || now - a10wd_move_t >= 3000u)) a10wd_bring(sv_f[far_i].e, far_i, far_h, "orc", far_d, now);
    if (now - a10wd_t >= (svlast ? (wargs ? 45000u : 25000u) : tailfast ? (t2w ? 40000u + (wargs ? 20000u : 0u) : 60000u) : near || svrk_active() ? 180000u : (t2w ? 90000u : 120000u)) && sv_tail_hero(coop_first_char, NULL, NULL)) {   /* (a hero standing: not while all wait to rise) */
        if (wargs) tt_dbg("[SVWARGTAIL] wave %d: %d wargs left, no kill for %u s\n", sv_wave, wargs, (now - a10wd_t) / 1000u);
        if (svlast) tt_dbg("[SVLAST] wave %d: the last orc, no kill for %u s: wave closed\n", sv_wave, (now - a10wd_t) / 1000u);
        tt_dbg("[A10WD] wave %d: no kill for %u s, kills %d of %d, %d brought, orc near %d tail %d: the wave's kills counted as done\n",
            sv_wave, (now - a10wd_t) / 1000u, sv_kills, sv_need, a10wd_moves, near, tailfast);
        sv_kills = sv_need; a10wd_kills = sv_kills;
        sv_say_ev(tt_mode_text("THE LAST ONES FLEE", "LOS ULTIMOS HUYEN"), 1);
    }
    }   /* (SVTAILFAST) */
}

static void sv_frame(uint32_t now)   /* (vs_frame, the enemies placed) the wave: the slain back, revives, rewards, the line on screen */
{
    sv12_lean_init();   /* (SV12A) */
    if (sv_on()) { svseeds_tick(); svrohan_tick(); }   /* (SVSEEDS) extra wave sites, checked on the loaded level; (SVROHAN) its rows' log */
    int i, w; static unsigned diag48; int trace48=getenv("TT_VS_SV48DIAG") && diag48++<100u;
    if (sv_on()) { if (vs_strip_on()) vs_strip_level(now,0); else c6v_tick(now); }
    if(trace48)tt_dbg("[SV48] frame_enter t %u state %d over %d\n",now,vs_state,sv_over);
    if (sv_on() && !sv_over) sv_bench(now);   /* (B20) alone: P2 kept out, the countdown and the wave's end too */
    if (sv_on() && !sv_over) sv11b_watch(now);   /* (F11B) the boss on the clock */
    if (sv_on() && !sv_over) sv10z_gap(now);   /* (F10Z) the next wave's warning */
    if (sv_on() && !sv_over) sv11a_watch();   /* (F11A) who went down */
    if (sv_on() && !sv_over) sv11c_watch(now);   /* (F11C) the arrows loosed */
    if (sv_on() && !sv_over) sv11e_frame(now);   /* (F11E) the sweep */
    if (sv_on() && !sv_over) g8_frame(now);   /* (G8C, G8R) */
    if (sv_on() && !sv_over && vs_state == 1 && sv26_on() && !getenv("TT_VS_OLDSVSTAY")) {   /* (SVSTAY, 2026-12-20) jefes18: "each round you respawn in
        * the same place": the hero was put back where the last wave ended (sv26_complete) after walking in the pause. Now the spot
        * follows him in the pause, so the next wave starts where he stands. TT_VS_OLDSVSTAY=1: as before */
        int k; for (k = 0; k < (sv_solo() ? 1 : 2); k++) { uint32_t h = k ? coop_p2 : coop_first_char;
            if (coop_va_ok(h, 0x500u) && (int32_t)MEM32(h + 0x2FCu) > 0) sv26_xyz26(h, sv26_between26[k]); }
    }
    if (sv_on() && !sv_over && vs_state==1 && sv26_on()) {
        sv26_enemy26 *s;
        if (!getenv("TT_VS_OLDSVGHOSTKILL")) for (s=sv26_enemies26;s;s=s->next) {
            if (s->state!=SV26_ACTIVE || !sv26_foe26(s->e) || s->name!=MEM32(s->e+0x18)) continue;
            if ((int32_t)MEM32(s->e+0x2FC)<=0 || (MEM32(s->e+0x49C)&0x40u)) {
                if (!s->pause_death) s->pause_death=now;
            } else s->pause_death=0;
        }
        if (!getenv("TT_VS_OLDSVNOFULLHP") && getenv("TT_VS_SVNOFULLHP"))
            for (w=0;w<(sv_solo()?1:2);++w) {
                uint32_t h=w?coop_p2:coop_first_char;
                sv19_hp[w]=coop_va_ok(h,0x500u) && !coop_down[w]?(int32_t)MEM32(h+0x2FCu):0;
            }
    }
    if (sv_on() && !sv_over && vs_state == 1 && sv26_on() && svshop2_on()) sv30_frame();   /* (SVSHOP2) the shop in the pause between waves too
         * (the quiet time to buy): it ran only while a wave was on */
    if (!sv_on() || vs_state != 0 || sv_over) return;
    svvar_frame(now);   /* (SVVAR) periodic active roster summary */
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
        sv_loot_frame(now); sv50b_frame(now); svrole_frame(now); sv_hunt(now); svaim_frame(now); svdr_tick(now);   /* (SVDIRREACH) */
        sv30_frame();
        sv_tail_frame(now);   /* (SVTAIL1) boss announced, far tail brought back, last resort */
        sv_a10wd(now);   /* (A10WD) no kill for long: the tail brought, seen or not; then the wave closed */
        if (!getenv("TT_VS_SVNOPULL") && (!sv41_on("TT_VS_SVNOGAPS")
            || MEM32(0x1BB2A4u) == 3u)) sv_pull25(now);
        goto sv26_heroes26;
    }
    if (!sv_old24()) { sv_boss_frame(now); sv_loot_frame(now); }
    sv_tail_frame(now);   /* (SVTAIL1) */
    sv_a10wd(now);   /* (A10WD) */
    sv_event_frame25(now);
    sv_spot_sample(now); sv_ev_frame(now); sv50b_frame(now); svrole_frame(now); sv_hunt(now); svaim_frame(now); svdr_tick(now);   /* (SVDIRREACH) */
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
            if (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(e) && !svvar_native_approved(e)) continue;   /* (SVVAR) selected native types can recycle */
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
                if (got < 0x10000u || MEM32(got) != 0x1741C0u || !sv_is_foe(got) || (sv_fix25("TT_VS_SVNOVAR") && sv_variant_actor25(got) && !svvar_native_approved(got))) { sv_f[i].dead_t = now | 1u; continue; }   /* (SVVAR) same identity check */
                if (got != e) { int32_t h0 = sv_f[i].hp0; j = sv_find(got);
                    if (j >= 0) { sv_f[j].e = e; sv_f[i].hp0 = sv_f[j].hp0; sv_f[j].hp0 = h0; sv_f[j].dead_t = now | 1u; sv_f[j].far_t = 0; }
                    sv_f[i].e = e = got; }
            }
            sv_f[i].elite = sv_mod == SVM_CAPTAINS || (sv_wave >= 3 && (int)(sv_rand() % 100u) < (sv_mod == SVM_HUNT ? 30 : (2 * sv_wave < 20 ? 2 * sv_wave : 20)));
            sv_put(e, p);
            svvar_life(e, 1);   /* (SVVAR) legacy riser: new life and new class */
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
            svvar_admitted(e);   /* (SVVAR) real legacy re-admission */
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
        if (now < sv_wrath_until && (int32_t)MEM32(e + 0x2FC) > 1 && (e != sv_boss_e || getenv("TT_VS_OLDSVWRATHBOSS"))) MEM32(e + 0x2FC) = 1u;   /* (WRATH; SVWRATHBOSS jf4l: not the boss, it left him at 1 health) */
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
        /* (SVLONG, J38 2026-12-21) the cap cut nearly every round of the bots' games, wave 13 from 50 kills to 12 at
         * 160 s with orcs still falling, and "QUEDAN" fell from 22 to 3 at once. Now it grows with the kills wanted (40 s + 4.5 s
         * each), waits while a kill is under 25 s old (up to twice the cap, 6 minutes at most), and takes the wave down one by one,
         * 1.2 s each, to the last three. TT_VS_OLDSVLONG=1: as before. Log [SVLONG] */
        static int lg_on = -1, lg_w = -1, lg_k = -1, lg_said; static uint32_t lg_kt, lg_dt, lg_r;
        if (lg_on < 0) { lg_on = !getenv("TT_VS_OLDSVLONG"); tt_dbg("[SVLONG] %s\n", lg_on ? "on" : "off (TT_VS_OLDSVLONG)"); }
        if (lg_on) {
            uint32_t age = now - vs_round_t0, top;
            if (lg_w != sv_wave || lg_r != vs_round_t0) { lg_w = sv_wave; lg_r = vs_round_t0; lg_k = sv_kills; lg_kt = lg_dt = now; lg_said = 0; }
            if (lg_k != sv_kills) { lg_k = sv_kills; lg_kt = now; }
            if (!getenv("TT_VS_F4KCAP") && !lg_said) cap = 40000u + 4500u * (uint32_t)sv_need;
            if (lg_said) cap = 0u;   /* once it has begun it goes on: sv_need itself is falling */
            top = cap * 2u > 360000u ? 360000u : cap * 2u; if (top < cap) top = cap;
            if (age >= cap && (now - lg_kt >= 25000u || (!lg_said && age >= top)) && now - lg_dt >= 1200u) {
                if (!lg_said) { lg_said = 1; tt_dbg("[SVLONG] t %u wave %d at %u s, last kill %u s ago: need %d comes down one by one (kills %d)\n",
                    now, sv_wave, age / 1000u, (now - lg_kt) / 1000u, sv_need, sv_kills); }
                lg_dt = now; --sv_need;
            }
        } else {
        if (sv_wave > 5) cap *= 2u;
        if (now - vs_round_t0 >= cap) {
            tt_dbg("[F4K] wave %d at %u s: need %d -> %d (kills %d)\n", sv_wave, (now - vs_round_t0) / 1000u, sv_need, sv_kills + 3, sv_kills);
            sv_need = sv_kills + 3;
        }
        }
    }
    if (sv_kills >= sv_need && (sv_old24() || !sv_boss_required) && !sv_hold_active25()
        && !(sv_batches25 > 0 && sv_event_enabled25(sv_event25))) {
        if (!sv_old24()) sv_loot_clear();
        int previous_zone = sv26_open26;
        if (sv26_on()) sv26_complete();
        if (!getenv("TT_VS_OLDSVGHOSTKILL")) sv19_pause_start=now;
        vs_state = 1; vs_t = now; tt_vs_st[0].rounds++; tt_vs_st[1].rounds++;
        sv_sfx25(2);
        snprintf(t, n, "WAVE %d CLEARED", sv_wave);
        if (!sv41_on("TT_VS_SVNOWARN")) { vs_say_big(t, 4000u); sv_msg_until = now + 4000u; }
        if (!sv_old24()) sv_upgrade();
        sv41_clear(t, n);
        if (sv26_on() && sv26_open26 > previous_zone)
            snprintf(t, n, tt_mode_text("WAVE CLEARED | ZONE %d OPEN", "OLEADA SUPERADA | ZONA %d ABIERTA"), sv26_open26);   /* (F10P) */
        if (sv50r_on() && sv_wave == 50) snprintf(t, n, "%s", tt_mode_text("50 WAVES: VICTORY! THE EYE STILL LOOKS FOR YOU", "50 OLEADAS: VICTORIA! PERO EL OJO TE BUSCA"));   /* (SV50EYE) and it goes on */
        if (sv41_on("TT_VS_SVNOWARN")) { uint32_t ms = sv50r_on() && sv_wave == 50 ? 9000u : 4000u; vs_say_big(t, ms); sv_msg_until = now + ms; }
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
    if (getenv("TT_VS_F4IGAP")) return (uint32_t)atoi(getenv("TT_VS_F4IGAP"));
    return sv50r_gap() ? sv50r_gap() : 8000u;   /* (SV50GAP) */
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
        snprintf(t, sizeof t, sv8i("REACHED WAVE %d (%d/%d)   RATING %c", "OLEADA %d ALCANZADA (%d/%d)  NOTA %c"), sv_wave, sv_kills, sv_need, g);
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
            snprintf(t, sizeof t, sv8i("TIME %u:%02u  PER WAVE %u:%02u  KILLS/MIN %d", "TIEMPO %u:%02u  OLEADA %u:%02u  BAJAS/MIN %d"),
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
#include "versus_svvar.inc"   /* (SVVAR) native mix */

/* (C6V, The128ReBits v2, 2026-11-16) the heroes' voices by map, as the user asked: "que los personajes digan cosas que
 * tengan frases del mapa y tal y que tenga un poco de vida".
 * The game's own lines (the streamed bank of each level, sound\S_WB_<LEVEL>.xwb: named waves, mono ADPCM) played at
 * Conquest's and Survival's moments: the start, a point taken or lost, the tickets low, a wave's horn, a boss, a wave
 * survived, the victory or the defeat. The game has no transcripts: the lines are chosen by map and by speaker, not by
 * what they say; versus\voces.txt next to the exe sets them by hand ("NIVEL EVENTO BANCO/ONDA", see c6v_load).
 * One mixer slot, one line at a time, TT_VS_VOGAP ms between lines (7000), the line a moment after its event (so the
 * horn is heard first); the dice local (never sv_rand: the voices are this machine's alone, the match's lockstep
 * untouched). Silent when the player is on the evil side (the heroes do not cheer Saruman's army).
 * TT_VS_OLDC6V=1: no voices. TT_VS_VOVOL=0..1 (0.9). Log [C6V] with TT_VS_SVLOG or TT_VS_CQLOG. */

#include <time.h>
#include "../../xboxrecomp-0.12.0/src/apu/apu.h"
enum { C6V_START, C6V_TAKE, C6V_LOST, C6V_WAVE, C6V_BOSS, C6V_CLEAR, C6V_WIN, C6V_LOW, C6V_LOSE, C6V_NEV };
static const char *const c6v_evname[C6V_NEV] = { "INICIO", "TOMA", "PIERDE", "OLEADA", "JEFE", "SUPERADA", "VICTORIA", "POCOS", "DERROTA" };
static const int c6v_chance[C6V_NEV] = { 100, 70, 70, 35, 100, 80, 100, 100, 60 };   /* (percent: a horn every batch would be chatter) */

/* level (tt_vs_level_index) -> its lines, "BANK/WAVE" (the English names; the language's prefix tried first) */
static const char *const c6v_l0[] = { "00ISUL1/IS_VO1", "00ISUL1/IS_VO5", "00ISUL1/IS_VO13", "00ISUL1/IS_VO42", "00ISUL1/IS_VO49", "00ISUL1/IS_VO71", "00ISUL1/IS_VO79", "00ISUL1/IS_VO88", "00ISUL1/IS_VO90", "00ISUL1/IS_VO91", NULL };
static const char *const c6v_l1[] = { "01WEAT1/WEA_VO15", "01WEAT1/WEA_VO16", "01WEAT1/WEA_VO17", "01WEAT1/FRxVO137", "01WEAT1/FRxVO6", NULL };
static const char *const c6v_l2[] = { "02GATE2/AR_VO46", "02GATE2/GIxVO42", "02GATE2/BAL_SE1", "04BALIN1/GA_VO4", "04BALIN1/AR_VO7", NULL };
static const char *const c6v_l3[] = { "04BALIN1/BAL_VO8A", "04BALIN1/BAL_VO8B", "04BALIN1/AR_VO7", "04BALIN1/GA_VO4", "04BALIN1/GIxVO22", "04BALIN1/LE_VO19A", "04BALIN1/AR_VO3", "04BALIN1/AR_VO29", "04BALIN1/IS_VO9", NULL };
static const char *const c6v_l4[] = { "13AMON1/ARxVO142", "13AMON1/GIxVO4", "13AMON1/GI_VO7", "13AMON1/LE_VO154", "13AMON1/LE_VO35", "13AMON1/TOPxVO5", NULL };
static const char *const c6v_l5[] = { "14FANG2/FA2_VO1C", "13AMON1/GI_VO7", "13AMON1/LE_VO35", "13AMON1/ARxVO142", NULL };
static const char *const c6v_l6[] = { "16ROHAN2/RO2_SE1", "16ROHAN2/RO2_SE3", "16ROHAN2/RO2_SE3b", "16ROHAN1/RO2xVO4", "16ROHAN1/RO2xVO12", "16ROHAN1/RO2xVO37", "16ROHAN1/AR_VO58B", NULL };
static const char *const c6v_l7[] = { "16ROHAN1/RO2xVO4", "16ROHAN1/RO2xVO12", "16ROHAN1/RO2xVO37", "16ROHAN1/RO1_VO25", "16ROHAN1/GI_VO37", "16ROHAN1/LE_VO36", "16ROHAN1/AR_VO58B", "16ROHAN1/AR_VO61", "16ROHAN1/GIxVO121", "16ROHAN1/GIxVO122", NULL };
static const char *const c6v_l8[] = { "16ROHAN3/RO3xVO2", "16ROHAN3/RO3_VO6", "16ROHAN3/RO3_VO7", "16ROHAN1/TOPxVO16", "16ROHAN1/TOP_VO9A", NULL };
static const char *const c6v_l9[] = { "17TOP1/TOP_VO11", "17TOP1/TOP_VO1A", "17TOP1/TOP_VO3A", "17TOP1/TOP_VO3D", "17TOP1/TOP_VO4D", "16ROHAN1/TOPxVO16", "16ROHAN1/TOP_VO9A", NULL };
static const char *const c6v_l10[] = { "18HOLE1/TOPxVO11", "17TOP1/TOP_VO1A", "17TOP1/TOP_VO3A", "17TOP1/TOP_VO4D", "20YARD1/GIxVO13", "20YARD1/AR_VO3B", NULL };
static const char *const c6v_l11[] = { "20YARD1/AR_VO12A", "20YARD1/AR_VO3B", "20YARD1/AR_VO8B", "20YARD1/AR_VO198", "20YARD1/GI_VO12A", "20YARD1/GI_VO19A", "20YARD1/GI_VO11C", "20YARD1/GI_VO72", "20YARD1/GIxVO13", "20YARD1/GIxVO77", "20YARD1/YA_VO11", "20YARD1/YA_VO4A", "20YARD1/YA_VO4B", "20YARD1/YAxVO15", NULL };
static const char *const c6v_l12[] = { "20YARD1/AR_VO12A", "20YARD1/GI_VO12A", "20YARD1/AR_VO3B", "13AMON1/LE_VO35", "13AMON1/GI_VO7", NULL };   /* (Orthanc's banks have no voices) */
static const char *const *const c6v_lines[14] = { c6v_l0, c6v_l1, c6v_l2, c6v_l3, c6v_l4, c6v_l5, c6v_l6, c6v_l7, c6v_l8, c6v_l9, c6v_l10, c6v_l11, c6v_l12, c6v_l12 };

/* versus\voces.txt: "NIVEL EVENTO BANCO/ONDA" (NIVEL 0-13 or *, EVENTO one of c6v_evname or *); '#' a comment.
 * A level and event with lines there use only those */
#define C6V_NOVR 128
static struct { int level, ev; char line[48]; } c6v_ovr[C6V_NOVR];
static int c6v_novr = -1;
static void c6v_load(void)
{
    extern int tt_c6v_file(const char *rel, char *out, size_t n);
    TT_LIBC(void *fopen(const char *, const char *)) TT_LIBC(char *fgets(char *, int, void *)) TT_LIBC(int fclose(void *))   /* (C6Vc: this file's own declarations, not stdio.h's) */
    char path[700], ln[160]; void *f;
    c6v_novr = 0;
    if (!tt_c6v_file("versus/voces.txt", path, sizeof path) || !(f = fopen(path, "r"))) return;
    while (fgets(ln, (int)sizeof ln, f) && c6v_novr < C6V_NOVR) {
        char a[16], b[16], c[48]; int ev = -2, i;
        if (ln[0] == '#' || sscanf(ln, "%15s %15s %47s", a, b, c) != 3) continue;
        if (!strcmp(b, "*")) ev = -1;
        for (i = 0; i < C6V_NEV; i++) if (!_stricmp(b, c6v_evname[i])) ev = i;
        if (ev == -2 || !strchr(c, '/')) continue;
        c6v_ovr[c6v_novr].level = strcmp(a, "*") ? atoi(a) : -1;
        c6v_ovr[c6v_novr].ev = ev;
        snprintf(c6v_ovr[c6v_novr].line, sizeof c6v_ovr[c6v_novr].line, "%s", c);
        c6v_novr++;
    }
    fclose(f);
    tt_dbg("[C6V] %s: %d lines by hand\n", path, c6v_novr);
}

static int c6v_on(void)
{
    static int v = -1;
    if (v < 0) {
        v = getenv("TT_VS_OLDC6V") == NULL;
        tt_dbg("[C6V] voices by map: %s\n", v ? "on (Conquest and Survival)" : "TT_VS_OLDC6V=1, none");
    }
    return v;
}
static int c6v_log(void) { return getenv("TT_VS_SVLOG") || getenv("TT_VS_CQLOG"); }
static uint32_t c6v_seed;
static uint32_t c6v_rand(void)   /* (local: never the match's sv_rand) */
{
    if (!c6v_seed) c6v_seed = 0x9E3779B9u ^ (uint32_t)(uintptr_t)&c6v_seed ^ (uint32_t)time(NULL);
    c6v_seed ^= c6v_seed << 13; c6v_seed ^= c6v_seed >> 17; c6v_seed ^= c6v_seed << 5;
    return c6v_seed;
}

/* the decoded lines, kept for ever (the mixer reads them while they sound) */
#define C6V_NCACHE 64
static struct { char key[48]; int16_t *pcm; size_t n; uint32_t rate; } c6v_cache[C6V_NCACHE];
static int c6v_ncache;
static int c6v_get(const char *line, int16_t **pcm, size_t *n, uint32_t *rate)
{
    extern int16_t *tt_bank_voice(const char *level, const char *name, size_t *n, uint32_t *rate);
    extern const char *tt_lang_code(void);
    static const char *const pre[4][2] = { { "es", "ES_" }, { "it", "IT_" }, { "fr", "FR_" }, { "de", "DE_" } };
    char bank[24], name[64]; const char *sl = strchr(line, '/'), *lc = tt_lang_code(); int i;
    for (i = 0; i < c6v_ncache; i++) if (!strcmp(c6v_cache[i].key, line)) {
        *pcm = c6v_cache[i].pcm; *n = c6v_cache[i].n; *rate = c6v_cache[i].rate; return *pcm != NULL;
    }
    if (!sl || sl - line >= (int)sizeof bank || c6v_ncache >= C6V_NCACHE) return 0;
    memcpy(bank, line, (size_t)(sl - line)); bank[sl - line] = 0;
    *pcm = NULL; *n = 0; *rate = 0;
    for (i = 0; i < 4 && !*pcm; i++) if (lc && !_strnicmp(lc, pre[i][0], 2)) {
        snprintf(name, sizeof name, "%s%s", pre[i][1], sl + 1);
        *pcm = tt_bank_voice(bank, name, n, rate);
    }
    if (!*pcm) *pcm = tt_bank_voice(bank, sl + 1, n, rate);
    if (*pcm && (!*n || !*rate)) { free(*pcm); *pcm = NULL; }
    snprintf(c6v_cache[c6v_ncache].key, sizeof c6v_cache[c6v_ncache].key, "%s", line);
    c6v_cache[c6v_ncache].pcm = *pcm; c6v_cache[c6v_ncache].n = *n; c6v_cache[c6v_ncache].rate = *rate;
    c6v_ncache++;
    if (!*pcm) tt_dbg("[C6V] %s: not found (or not mono ADPCM)\n", line);
    return *pcm != NULL;
}

static int c6v_slot = -2, c6v_pending = -1, c6v_last_pick = -1;
static uint32_t c6v_due, c6v_quiet_until, c6v_end;   /* (C6Vd: c6v_end, the line's end by the clock) */
static uint32_t c6v_gap(void) { const char *e = getenv("TT_VS_VOGAP"); int v = e ? atoi(e) : 7000; return (uint32_t)(v < 1000 ? 1000 : v > 120000 ? 120000 : v); }

/* an event: a line chosen a moment later (c6v_tick). evil: the player on the evil side (silent) */
static void c6v_event(int ev, int evil)
{
    if (ev < 0 || ev >= C6V_NEV || !c6v_on() || evil) return;
    if ((int)(c6v_rand() % 100u) >= c6v_chance[ev]) return;
    if (c6v_pending >= 0 && ev != C6V_WIN && ev != C6V_LOSE && ev != C6V_BOSS) return;   /* (the first one waiting keeps its turn; the big ones take it) */
    c6v_pending = ev;
    c6v_due = coop_now() + 500u + c6v_rand() % 700u;
}

static void c6v_tick(uint32_t now)
{
    const char *pool[24]; int np = 0, i, level, ev = c6v_pending, active = 0, pick;
    int16_t *pcm; size_t n; uint32_t rate; APUMixerVoice *v;
    if (ev < 0 || (int32_t)(now - c6v_due) < 0) return;
    if ((int32_t)(now - c6v_due) > 5000) { c6v_pending = -1; return; }   /* (stale: a pause, a load) */
    if (c6v_slot >= 0) apu_mixer_get_state(c6v_slot, NULL, &active, NULL);
    if (active && (int32_t)(now - c6v_end) < 1500) return;
    if (active) apu_mixer_stop(c6v_slot);   /* (C6Vd) no sound out: the mixer never ends it */
    if ((int32_t)(now - c6v_quiet_until) < 0 && ev != C6V_WIN && ev != C6V_LOSE) { c6v_pending = -1; return; }   /* (too soon after the last line: dropped) */
    c6v_pending = -1;
    level = (int)MEM32(0x1BB2A4u);   /* (tt_vs_level_index is defined further down) */
    if (c6v_novr < 0) c6v_load();
    for (i = 0; i < c6v_novr && np < 24; i++)
        if ((c6v_ovr[i].level == level || c6v_ovr[i].level < 0) && (c6v_ovr[i].ev == ev || c6v_ovr[i].ev < 0)) pool[np++] = c6v_ovr[i].line;
    if (!np && level >= 0 && level < 14) for (i = 0; c6v_lines[level][i] && np < 24; i++) pool[np++] = c6v_lines[level][i];
    if (!np) return;
    pick = (int)(c6v_rand() % (uint32_t)np);
    if (np > 1 && pick == c6v_last_pick) pick = (pick + 1) % np;   /* (not the same line twice running) */
    c6v_last_pick = pick;
    if (!c6v_get(pool[pick], &pcm, &n, &rate)) return;
    if (c6v_slot == -2) c6v_slot = apu_mixer_alloc_voice();
    if (c6v_slot < 0) { c6v_slot = -1; tt_dbg("[C6V] no mixer slot\n"); return; }
    if (!(v = apu_mixer_get_voice(c6v_slot))) return;
    apu_mixer_stop(c6v_slot);
    {   const char *e = getenv("TT_VS_VOVOL"); float vol = e ? (float)atof(e) : 0.9f;
        v->pcm_data = pcm; v->pcm_bytes = (uint32_t)(n * sizeof(int16_t)); v->num_channels = 1; v->sample_rate = rate;
        v->volume = vol < 0.0f ? 0.0f : vol > 1.0f ? 1.0f : vol; }
    apu_mixer_set_position(c6v_slot, 0);
    apu_mixer_play(c6v_slot, 0);
    c6v_end = now + (uint32_t)((uint64_t)n * 1000u / (rate ? rate : 44100u));   /* (C6Vd) */
    c6v_quiet_until = c6v_end + c6v_gap();
    if (c6v_log()) tt_dbg("[C6V] t %u level %d %s: %s (%.1f s)\n", now, level, c6v_evname[ev], pool[pick], rate ? (double)n / rate : 0.0);
}

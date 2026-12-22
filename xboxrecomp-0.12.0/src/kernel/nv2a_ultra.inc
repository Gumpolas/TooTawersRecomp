/*
 * nv2a_ultra.inc -- "Ultra textures": a high-resolution texture pack drawn
 * in place of the game's own textures (included by nv2a_sw3d.inc).
 *
 * The pack is the GameCube release's (Dolphin's tex1_<w>x<h>_<hash>_<fmt>
 * files), whose names hash the GameCube's texture data and so say nothing
 * about the Xbox's. Textures are paired by what they look like instead:
 * textures_ultra/index.bin holds, for every picture of the pack, a 16 x 16
 * average of it (its "signature"), and each texture the game decodes is
 * averaged the same way and given the pack's picture of the same shape that
 * is nearest -- when it is near enough, and clearly nearer than any other.
 *
 *   index.bin: "TTU1", u32 count, then count entries of
 *     char path[120]   the DDS, relative to the game's folder ('/')
 *     u16 w, h         its size
 *     u16 gw, gh       the GameCube texture's size (its shape)
 *     u8 sig[16][16][4] R G B A averages
 *
 * The pack's DDS files (BC7, full mip chains) are read on a thread of their
 * own when first matched, and made into GPU textures by the backend
 * (ultra_gpu_*), within a memory budget (RECOMP_ULTRA_MB, default 1536).
 * The options (2.0.4): GFX_ULTRA_TEXT ([Display] hires_menu_text, the menus' own pictures), GFX_ULTRA
 * ([Display] ultra_textures, the GLOS69 pack), GFX_ULTRA_CUSTOM ([Display] ultra_custom); RECOMP_ULTRA_ROOT is
 * the game's folder; RECOMP_ULTRA_LOG logs each pairing.
 *
 * (2.0.5) textures_custom: a player's own pictures, each named by the game
 * texture it replaces -- the ID RECOMP_TEX_DUMP (or a textures_dump folder)
 * gives it: "24F5177B.png", "24F5177B_boromir.dds", in textures_custom or any
 * folder inside it. PNG, BMP or DDS, any size; drawn as they are (no
 * matching by look, no transparency fix, no softened edges) and before
 * anything else (pairs.txt, the ui folder, the pack). The folder is looked
 * at again every 2 s while the game runs: a picture saved shows in the game
 * a moment later. A PNG, a BMP or a DDS that is not BC7 is made into a BC7
 * DDS once (textures_ultra/custom_cache), by the title's converter
 * (xbox_UltraSetConverter). RECOMP_ULTRA_CUSTOM_OFF: not looked at;
 * RECOMP_ULTRA_CUSTOM_NOWATCH: looked at once, at the start.
 */

#include <ctype.h>
#ifndef _WIN32
#include <dirent.h>
#endif

typedef struct {
    char path[120];
    uint16_t w, h, gw, gh;
    uint8_t sig[1024];
} UltraIdx;

typedef struct {
    volatile LONG state;     /* 0 none, 1 queued, 2 read (data), 3 on the GPU, -1 failed */
    uint8_t *data;           /* the levels, one after another */
    uint32_t size, w, h, levels, fmt;
    uint64_t used;
} UltraFile;

#define UPAIR_N 4096
static struct { uint32_t hash; int idx; } g_up[UPAIR_N];
static int g_upn;
static UltraIdx *g_ui;
static UltraFile *g_uf;
static int g_uin, g_ui_tried, g_uicap;
#define UMAP_N 16384
static struct { uint32_t hash; int idx; uint8_t used; } g_umap[UMAP_N];   /* (by the texture's content hash, so each is paired once) */
static int g_ultra_on = -1;
/* (2.0.4) which pictures are used, each its own setting: 1 the menus' and HUD's own (textures_ultra/, lang_cache/: "High resolution
 * menu text", GFX_ULTRA_TEXT, on unless turned off), 2 the GLOS69 pack's (GFX_ULTRA, "Ultra textures (GLOS69 pack)"), 4 textures_custom
 * (GFX_ULTRA_CUSTOM). g_ultra_on: any of them */
static int g_ultra_mask = 0;
/* (2.0.4) the port's own pictures that are words: the fonts and the words drawn as pictures (Level N, Upgrade points, the
 * ratings, Loading) -- "High resolution menu text" is these and the languages' fonts (lang_cache) only. The rest of
 * textures_ultra/ui (the HUD's icons, the upgrade screens, the level select's pictures, effects) goes with the Ultra
 * textures setting, as before the split (a playtest: the menu text setting turned the boss icons and upgrade screens on).
 * textures_ultra/ui_text.txt, if there, lists them instead (one ID a line) */
static const char *const ultra_text_ids[] = { "26629FC5", "29629FC5", "B0BF9CC5", "C8629FC5", "00E6ADA3", "4F653D1E", "6209C05A",
    "6FB14AD0", "713A99B7", "B8B78944", "BBBE1C9E", "DC117741", "EDEE04A1", "F04B9BDD", "0E3A4967", "3F0B24E8", "4B9129A4",
    "C84BD26B", "CC691DB3", "FC97D863" };
static const char *ultra_root(void);
static int ultra_id8eq(const char *a, const char *b) { int i; for (i = 0; i < 8; i++) if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i]) || !a[i]) return 0; return 1; }
static int ultra_text_pic(const char *p)
{
    static char ids[256][9]; static int n = -1; const char *b = strrchr(p, '/'); int i;
    if (n < 0) {
        char fp[600], ln[64]; FILE *f; n = 0;
        snprintf(fp, sizeof fp, "%s/textures_ultra/ui_text.txt", ultra_root());
        if ((f = fopen(fp, "r"))) { while (n < 256 && fgets(ln, sizeof ln, f)) if (isxdigit((unsigned char)ln[0])) { memcpy(ids[n], ln, 8); ids[n][8] = 0; n++; } fclose(f); }
        if (!n) for (i = 0; i < (int)(sizeof ultra_text_ids / sizeof ultra_text_ids[0]); i++) { snprintf(ids[n], 9, "%s", ultra_text_ids[i]); n++; }
    }
    b = b ? b + 1 : p;
    for (i = 0; i < n; i++) if (ultra_id8eq(b, ids[i])) return 1;
    return 0;
}
/* (2.0.4) textures_ultra/ui's pictures that stay with the GLOS69 setting even where they are drawn flat on the screen: the
 * boss and ally portraits (the boss HUD), the heroes' pictures of the upgrade and results screens (in tiles), and the weapons'
 * pictures. textures_ultra/ui_glos.txt, if there, lists them instead (one ID a line) */
static const char *const ultra_glos_ids[] = {
    "0A444729", "2A16053A", "9C980D01", "A7DB28D2", "DD6E2AF6", "F52A1E34", "914D601F",
    "038EB69F", "14B881F6", "14FAA3A1", "167097B1", "1ACD8336", "211FB59B", "35374E42", "3842A201", "3A9193EB", "4112AD8D",
    "69F36166", "7FC7627E", "80864497", "8570A416", "8917319D", "8AA8DBC9", "8DF5CEDF", "925EECA4", "9B1896C4", "9F3CE484",
    "A0537AFB", "A18D74A7", "AF77A077", "B0ED0931", "B3958E77", "CACD918A", "CB81CA16", "CD5F40C9", "CF9521B5", "D4DF1387",
    "DE4BAE08", "E0F5330B", "E67585F9", "E7835A25", "E9896A12", "ED0706DA", "F84E751C", "FB7A2D49", "FFA8E145",
    "022CF72F", "0AE4BA26", "0D126D2A", "12F79CDC", "2C1372E6", "324F2737", "44422DC1", "568C0603", "6527EE85", "659E1F91",
    "65E6E213", "66549F01", "6AA91405", "730F9529", "73434BEF", "75520A96", "7598D042", "7C4EC85C", "82DACE25", "8C0D560C",
    "A8F12F51", "A98217F3", "C2D652EC", "CC25A108", "CD1545BF", "D098E2DA", "D0DD57F3", "DDE995A9", "E2207F1B", "E35EC3F5",
    "E3C60347", "E44D2811", "E82D3A35", "EC56F270", "FE17902F", "FF8C1EBA" };
static int ultra_glos_pic(const char *p)
{
    static char ids[512][9]; static int n = -1; const char *b = strrchr(p, '/'); int i;
    if (n < 0) {
        char fp[600], ln[64]; FILE *f; n = 0;
        snprintf(fp, sizeof fp, "%s/textures_ultra/ui_glos.txt", ultra_root());
        if ((f = fopen(fp, "r"))) { while (n < 512 && fgets(ln, sizeof ln, f)) if (isxdigit((unsigned char)ln[0])) { memcpy(ids[n], ln, 8); ids[n][8] = 0; n++; } fclose(f); }
        if (!n) for (i = 0; i < (int)(sizeof ultra_glos_ids / sizeof ultra_glos_ids[0]); i++) { snprintf(ids[n], 9, "%s", ultra_glos_ids[i]); n++; }
    }
    b = b ? b + 1 : p;
    for (i = 0; i < n; i++) if (ultra_id8eq(b, ids[i])) return 1;
    return 0;
}
/* 1 "High resolution menu text", 2 "Ultra textures (GLOS69)", 4 textures_custom; 3: textures_ultra/ui's others -- with
 * either setting, but with the menu text setting alone only where drawn flat on the screen (the HUD, the menus, the pause
 * menu: ultra_sky_check), never on a character, a tree or a sprite in the world (a playtest: the Nazgul's armour and
 * Legolas changed with the menu text setting). RECOMP_ULTRA_OLDCATS: 2.0.4's first split (text pictures only) */
static int8_t *g_ucatc;
static int ultra_cat_raw(int idx)
{
    const char *p = g_ui[idx].path;
    if (!strncmp(p, "textures_custom/", 16)) return 4;
    if (!strncmp(p, "lang_cache/", 11)) return 1;
    if (!strncmp(p, "textures_ultra/ui/", 18)) {
        if (ultra_text_pic(p) || getenv("RECOMP_ULTRA_UIALLTEXT")) return 1;
        if (getenv("RECOMP_ULTRA_OLDCATS") || ultra_glos_pic(p)) return 2;
        return 3;
    }
    return 2;
}
static int ultra_cat(int idx)
{
    if (!g_ucatc) g_ucatc = (int8_t *)calloc((size_t)(g_uicap > 0 ? g_uicap : 1), 1);
    if (!g_ucatc || idx < 0 || idx >= g_uicap) return ultra_cat_raw(idx);
    if (!g_ucatc[idx]) g_ucatc[idx] = (int8_t)ultra_cat_raw(idx);
    return g_ucatc[idx];
}
static int ultra_cat_ok(int idx) { return idx >= 0 && idx < g_uin && (g_ultra_mask & ultra_cat(idx)) != 0; }
static long g_ultra_gfx_rev = -1;
static int g_ultra_log = -1;

/* (2.0.5) textures_custom: the pictures found, by the ID they replace */
#define UCUST_N 4096
typedef struct { uint32_t hash; int idx; long long mtime, size; int dolphin, sheet; } UltraCust;   /* (dolphin: named as the pack's; (2.0.5) sheet: "<skin ID>_sheet", a light sheet for that skin) */
static UltraCust g_ucust[UCUST_N];
static int g_ucustn;
static int (*g_uconv)(const char *src, const char *dds);
void xbox_UltraSetConverter(int (*fn)(const char *src, const char *dds)) { g_uconv = fn; }
/* (2.0.5) a picture's transparency made the game texture's (ultra_alpha_*): 0 as it is, (1 opaque: not used), 2 the game texture's transparency (the pack picture's did not match it), 3 a textures_custom picture with no
 * transparency of its own given the game texture's. Made once by the title (xbox_UltraSetAlphaFixer) into
 * textures_ultra/alpha_cache. RECOMP_ULTRA_ALPHA_OLD: as before (pictures whose transparency does not match kept out) */
static uint8_t *g_uamode;                 /* per picture, decided at its first pairing */
static uint8_t **g_uaalpha;               /* the game texture's alpha (modes 2, 3) */
static uint16_t *g_uaw, *g_uah;
static uint32_t *g_uahash;
static int (*g_ualphafix)(const char *src, const char *dds, int mode, const uint8_t *alpha, int aw, int ah);
void xbox_UltraSetAlphaFixer(int (*fn)(const char *, const char *, int, const uint8_t *, int, int)) { g_ualphafix = fn; }
static int ultra_is_custom(int idx) { return idx >= 0 && !strncmp(g_ui[idx].path, "textures_custom/", 16); }
/* (2.0.5) a textures_custom picture whose name ends "_solid" ("24F5177B_solid.png"): drawn exactly as it is, never given
 * the game texture's transparency (a picture meant to be solid where the game's texture is see-through) */
static int ultra_custom_solid(int idx)
{
    const char *b = strrchr(g_ui[idx].path, '/'), *e;
    size_t l;
    b = b ? b + 1 : g_ui[idx].path;
    e = strrchr(b, '.');
    l = e ? (size_t)(e - b) : strlen(b);
    return l >= 6 && (b[l - 6] == '_' || b[l - 6] == '-' || b[l - 6] == ' ')
        && tolower((unsigned char)b[l - 5]) == 's' && tolower((unsigned char)b[l - 4]) == 'o' && tolower((unsigned char)b[l - 3]) == 'l'
        && tolower((unsigned char)b[l - 2]) == 'i' && tolower((unsigned char)b[l - 1]) == 'd';
}
static int ultra_custom_is_dolphin(int idx) { int k; for (k = 0; k < g_ucustn; k++) if (g_ucust[k].idx == idx) return g_ucust[k].dolphin; return 0; }
static int ultra_custom_find(uint32_t hash)
{
    int k;
    for (k = 0; k < g_ucustn; k++) if (!g_ucust[k].dolphin && !g_ucust[k].sheet && g_ucust[k].hash == hash) return g_ucust[k].idx;
    return -2;
}
/* (2.0.5) a light sheet of one's own for a skin ("<skin ID>_sheet.png" in textures_custom): the extra heroes have none in the
 * game (they are drawn with one of the four heroes', or none). Drawn in place of whatever sheet that skin is drawn with,
 * on the select wheel and in the levels. Its index place, or -1 */
static int ultra_custom_sheet(uint32_t skin)
{
    int k;
    if (!(g_ultra_mask & 4) || !skin) return -1;
    for (k = 0; k < g_ucustn; k++) if (g_ucust[k].sheet && g_ucust[k].hash == skin) return g_ucust[k].idx;
    return -1;
}
/* (2.0.5) a textures_custom picture named as a pack picture ("tex1_256x256_..._14.png"): drawn wherever that pack
 * picture would be (paired by the pack picture's look, or by pairs.txt), by the index's place -> the picture's place */
static int *g_uredir;
static int ultra_redir(int r) { return (r >= 0 && (g_ultra_mask & 4) && g_uredir && r < g_uicap && g_uredir[r] >= 0) ? g_uredir[r] : r; }
static void ultra_alpha_set(int idx, int mode, uint32_t hash, const uint32_t *argb, int w, int h)
{
    if (!g_ualphafix || getenv("RECOMP_ULTRA_ALPHA_OLD")) return;
    if (!g_uamode) {
        g_uamode = (uint8_t *)calloc((size_t)g_uicap, 1);
        g_uaalpha = (uint8_t **)calloc((size_t)g_uicap, sizeof *g_uaalpha);
        g_uaw = (uint16_t *)calloc((size_t)g_uicap, 2); g_uah = (uint16_t *)calloc((size_t)g_uicap, 2);
        g_uahash = (uint32_t *)calloc((size_t)g_uicap, 4);
        if (!g_uamode || !g_uaalpha || !g_uaw || !g_uah || !g_uahash) { g_uamode = NULL; return; }
    }
    if (idx < 0 || idx >= g_uicap || g_uamode[idx] || g_uf[idx].state != 0) return;   /* (decided once, before it is read) */
    if (mode >= 2 && argb && w > 0 && h > 0) {
        uint8_t *a = (uint8_t *)malloc((size_t)w * h);
        int k;
        if (!a) return;
        for (k = 0; k < w * h; k++) a[k] = (uint8_t)(argb[k] >> 24);
        g_uaalpha[idx] = a; g_uaw[idx] = (uint16_t)w; g_uah[idx] = (uint16_t)h;
    }
    g_uahash[idx] = hash;
    g_uamode[idx] = (uint8_t)mode;
    if (g_ultra_log) { fprintf(stderr, "  [ULTRA] %08X: %s %s\n", hash, g_ui[idx].path, mode == 5 ? "a light sheet of its own (white, the shine in its transparency, or its brightness if it has none)" : mode == 4 ? "drawn white (the game's light sheet is)" : mode == 2 ? "given the game texture's transparency" : "given the game texture's transparency if it has none of its own"); fflush(stderr); }
}

/* (1.9.2) pictures the title makes while it runs (the game's fonts with a
 * language's letters added, upscaled: twotowers lang.c), paired with a
 * texture by its hash: xbox_UltraAddPair(hash, path relative to the game's
 * folder). Any thread; taken in by the renderer's next look. */
#define UADD_N 4096
static struct { uint32_t hash; char path[120]; } g_uadd[UADD_N];
static volatile LONG g_uaddn;
static int g_uadd_done;   /* (taken in so far) */
/* (1.9.9) a pair already given is not given again: the languages' fonts are paired again each time a file of the game
 * is loaded (each level, each menu), and after 512 of them every new one was dropped -- the text of the files loaded
 * later in a session (the levels' and menus' words in that language) lost its upscaled font */
static CRITICAL_SECTION g_uadd_lock;
static volatile LONG g_uadd_lock_state;   /* 0 not made, 1 being made, 2 ready */
void xbox_UltraAddPair(uint32_t hash, const char *path)
{
    LONG i, k;
    if (!path || strlen(path) >= 120) return;
    if (InterlockedCompareExchange(&g_uadd_lock_state, 1, 0) == 0) { InitializeCriticalSection(&g_uadd_lock); InterlockedExchange(&g_uadd_lock_state, 2); }
    while (g_uadd_lock_state != 2) Sleep(0);
    EnterCriticalSection(&g_uadd_lock);
    i = g_uaddn;
    for (k = 0; k < i; k++) if (g_uadd[k].hash == hash && !strcmp(g_uadd[k].path, path)) break;
    if (k == i) {
        if (i >= UADD_N) { static int told; if (!told++) { fprintf(stderr, "  [ULTRA] too many of the title's pictures paired (%d)\n", UADD_N); fflush(stderr); } }
        else {
            g_uadd[i].hash = hash;
            snprintf(g_uadd[i].path, sizeof g_uadd[i].path, "%s", path);
            InterlockedExchange(&g_uaddn, i + 1);
        }
    }
    LeaveCriticalSection(&g_uadd_lock);
}

static void ultra_adds(int all);
static const char *ultra_root(void)
{
    const char *r = getenv("RECOMP_ULTRA_ROOT");
    return r && r[0] ? r : ".";
}

/* a pairing's picture: the same path, or for one of the pack's (GLOS69/...)
 * the same file name -- the pack can sit one folder further down */
static int ultra_same_pic(const char *idx_path, const char *pair_path)
{
    const char *a, *b;
    if (!strcmp(idx_path, pair_path)) return 1;
    if (strncmp(pair_path, "GLOS69/", 7) || !strncmp(idx_path, "textures_ultra/", 15) || !strstr(idx_path, "GLOS69/")) return 0;
    a = strrchr(idx_path, '/'); b = strrchr(pair_path, '/');
    return a && b && !strcmp(a, b);
}

static void ultra_pairs(void)
{   /* pairings checked by eye: textures_ultra/pairs.txt, "HASH path" or "HASH -" */
    char ln[400], p[600];
    FILE *f;
    g_upn = 0;
    snprintf(p, sizeof p, "%s/textures_ultra/pairs.txt", ultra_root());
    f = fopen(p, "rb");
    while (f && fgets(ln, sizeof ln, f) && g_upn < UPAIR_N) {
        char hx[16], path[300];
        int i;
        if (ln[0] == '#' || sscanf(ln, "%15s %299s", hx, path) != 2) continue;
        g_up[g_upn].hash = (uint32_t)strtoul(hx, NULL, 16);
        g_up[g_upn].idx = -1;
        for (i = 0; i < g_uin; i++) if (ultra_same_pic(g_ui[i].path, path)) { g_up[g_upn].idx = i; break; }
        if (g_up[g_upn].idx < 0 && strcmp(path, "-")) continue;   /* (a picture not in the index) */
        g_upn++;
    }
    if (f) fclose(f);
}

/* (1.9) The index is made with room to grow: the pack, built while the game
 * runs (ultra_build_poll), is added after the pictures already there. */
#define UI_CAP_MIN 8192
static int ultra_index(void)
{
    char p[600];
    FILE *f;
    uint8_t hd[8];
    uint32_t n;
    if (g_ui_tried) return g_uin > 0;
    g_ui_tried = 1;
    snprintf(p, sizeof p, "%s/textures_ultra/index.bin", ultra_root());
    f = fopen(p, "rb");
    if (!f) { fprintf(stderr, "  [ULTRA] no texture pack index (%s)\n", p); fflush(stderr); return 0; }
    if (fread(hd, 1, 8, f) != 8 || memcmp(hd, "TTU1", 4)) { fclose(f); fprintf(stderr, "  [ULTRA] %s: not an index\n", p); return 0; }
    memcpy(&n, hd + 4, 4);
    if (n > 65536) n = 65536;
    g_uicap = n > UI_CAP_MIN ? (int)n : UI_CAP_MIN;
    g_ui = (UltraIdx *)calloc((size_t)g_uicap, sizeof *g_ui);
    g_uf = (UltraFile *)calloc((size_t)g_uicap, sizeof *g_uf);
    if (!g_ui || !g_uf) { fclose(f); return 0; }
    g_uin = (int)fread(g_ui, sizeof *g_ui, n, f);
    fclose(f);
    ultra_pairs();
    fprintf(stderr, "  [ULTRA] texture pack index: %d pictures, %d pairings checked by eye\n", g_uin, g_upn);
    fflush(stderr);
    return g_uin > 0;
}

/* (1.9) The GLOS69 pack is downloaded apart from the game and made ready
 * once (the launcher: ultra_build.h). Ultra textures turned on in the game's
 * menus with the pack there but not ready: RECOMP_ULTRA_BUILDER (the
 * launcher, --build-ultra) is started, and its pictures are taken in when
 * textures_ultra/built.txt appears. Until then the textures that ship with
 * the game (menus, HUD) are used. */
static int ultra_file_exists(const char *rel)
{
    char p[600];
    struct stat st;
    snprintf(p, sizeof p, "%s/%s", ultra_root(), rel);
    return stat(p, &st) == 0;
}
static int ultra_pack_there(void)
{
    static const char *cand[] = { "GLOS69", "GLOS69/GLOS69", "textures_ultra/GLOS69", "Load/Textures/GLOS69", "User/Load/Textures/GLOS69" };
    int i;
    for (i = 0; i < 5; i++) if (ultra_file_exists(cand[i])) return 1;
    return 0;
}
static void ultra_reload(void)
{
    char p[600];
    FILE *f;
    uint8_t hd[8];
    uint32_t n, i;
    UltraIdx e;
    snprintf(p, sizeof p, "%s/textures_ultra/index.bin", ultra_root());
    f = fopen(p, "rb");
    if (!f || fread(hd, 1, 8, f) != 8 || memcmp(hd, "TTU1", 4)) { if (f) fclose(f); return; }
    memcpy(&n, hd + 4, 4);
    if (!g_ui || (int)n > g_uicap) {
        fclose(f);
        fprintf(stderr, "  [ULTRA] the texture pack is ready: it is used from the next start\n"); fflush(stderr);
        return;
    }
    for (i = 0; i < n; i++) {
        if (fread(&e, sizeof e, 1, f) != 1) break;
        if ((int)i < g_uin) {
            if (strcmp(e.path, g_ui[i].path)) {   /* (made otherwise: not while running) */
                fclose(f);
                fprintf(stderr, "  [ULTRA] the texture pack is ready: it is used from the next start\n"); fflush(stderr);
                return;
            }
            continue;
        }
        g_ui[i] = e;
    }
    fclose(f);
    if ((int)i > g_uin) g_uin = (int)i;
    ultra_pairs();
    ultra_adds(1);
    memset(g_umap, 0, sizeof g_umap);   /* every texture paired again */
    xbox_tex_rev++;
    fprintf(stderr, "  [ULTRA] the texture pack is ready: %d pictures, %d pairings checked by eye\n", g_uin, g_upn);
    fflush(stderr);
}
static void ultra_build_poll(void)
{
    static int state = -1;   /* -1 not looked, 0 nothing to do, 1 building */
    static DWORD last;
    DWORD now = GetTickCount();
    if (state == 0) return;
    if (state < 0) {
        state = 0;
        if (!ultra_pack_there() || ultra_file_exists("textures_ultra/built.txt")) return;
        {
            const char *cmd = getenv("RECOMP_ULTRA_BUILDER");
            if (!cmd || !cmd[0]) return;
            fprintf(stderr, "  [ULTRA] the GLOS69 pack is not made ready yet: %s\n", cmd); fflush(stderr);
#ifdef _WIN32
            {
                STARTUPINFOA si; PROCESS_INFORMATION pi; char buf[1200];
                memset(&si, 0, sizeof si); si.cb = sizeof si; memset(&pi, 0, sizeof pi);
                snprintf(buf, sizeof buf, "%s", cmd);
                if (!CreateProcessA(NULL, buf, NULL, NULL, FALSE, 0, NULL, ultra_root(), &si, &pi)) return;
                CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
            }
#else
            {
                char buf[1300];
                snprintf(buf, sizeof buf, "%s >/dev/null 2>&1 &", cmd);
                if (system(buf) != 0) return;
            }
#endif
        }
        state = 1; last = now;
        return;
    }
    if (now - last < 2000) return;
    last = now;
    if (!ultra_file_exists("textures_ultra/built.txt")) return;
    state = 0;
    ultra_reload();
}

/* the title's pictures: in the index (paired by hash only) and the pairs */
static void ultra_adds(int all)
{
    int n = (int)g_uaddn, i, k;
    if (!g_ui || (!all && g_uadd_done >= n)) return;
    for (i = all ? 0 : g_uadd_done; i < n; i++) {
        int idx = -1;
        for (k = 0; k < g_uin; k++) if (!strcmp(g_ui[k].path, g_uadd[i].path)) { idx = k; break; }
        if (idx < 0 && g_uin < g_uicap) {
            idx = g_uin;
            memset(&g_ui[idx], 0, sizeof g_ui[idx]);
            snprintf(g_ui[idx].path, sizeof g_ui[idx].path, "%s", g_uadd[i].path);
            g_ui[idx].gw = 1; g_ui[idx].gh = 0;   /* (by hash only, never by look) */
            g_uin++;
        }
        if (idx < 0) continue;
        for (k = 0; k < g_upn && g_up[k].hash != g_uadd[i].hash; k++) ;
        if (k == g_upn && g_upn < UPAIR_N) g_upn++;
        if (k < UPAIR_N) { g_up[k].hash = g_uadd[i].hash; g_up[k].idx = idx; }
        if (g_ultra_log) fprintf(stderr, "  [ULTRA] %08X -> %s (the title's)\n", g_uadd[i].hash, g_uadd[i].path);
    }
    {   /* (paired again: one looked at before may be one of these). (2.0.1) Only those: the ones not paired before (none) and
         * the new hashes are looked at again; the pictures paired already keep their pair. A language pairs its fonts again
         * with each file of the game it loads, and the whole map was emptied each time: a picture that keeps changing (the
         * character wheel's names as it turns) is only paired from the map (ultra_lookup_known), and lost its sharp letters
         * after each menu or level in a language (a playtest: Old English). RECOMP_ULTRA_ADDCLEAR: as before */
        static int clr = -1; if (clr < 0) clr = getenv("RECOMP_ULTRA_ADDCLEAR") != NULL;
        if (clr || all) memset(g_umap, 0, sizeof g_umap);
        else {
            static struct { uint32_t hash; int idx; } keep[UMAP_N];
            int nk = 0, j, m;
            for (j = 0; j < UMAP_N; j++) {
                if (!g_umap[j].used || g_umap[j].idx < 0) continue;
                for (m = g_uadd_done; m < n && g_uadd[m].hash != g_umap[j].hash; m++) ;
                if (m < n) continue;
                keep[nk].hash = g_umap[j].hash; keep[nk].idx = g_umap[j].idx; nk++;
            }
            memset(g_umap, 0, sizeof g_umap);
            for (j = 0; j < nk; j++) {
                uint32_t q = (keep[j].hash * 2654435761u) & (UMAP_N - 1), c;
                for (c = 0; c < UMAP_N && g_umap[q].used; c++, q = (q + 1) & (UMAP_N - 1)) ;
                if (c < UMAP_N) { g_umap[q].used = 1; g_umap[q].hash = keep[j].hash; g_umap[q].idx = keep[j].idx; }
            }
        }
    }
    g_uadd_done = n;
    xbox_tex_rev++;
}

/* ---- (2.0.5) textures_custom ---- */
typedef struct { uint32_t hash; char path[120]; long long mtime, size; int dolphin, sheet; } UltraCustScan;
/* a picture's name as the pack's: its file name without the folder or the ending, in small letters */
static void ultra_pack_key(const char *path, char *key, size_t n)
{
    const char *b = strrchr(path, '/'), *e;
    size_t i, l;
    b = b ? b + 1 : path;
    e = strrchr(b, '.');
    l = e ? (size_t)(e - b) : strlen(b);
    if (l >= n) l = n - 1;
    for (i = 0; i < l; i++) key[i] = (char)tolower((unsigned char)b[i]);
    key[l] = 0;
    if (l > 6 && !strcmp(key + l - 6, "_solid")) key[l - 6] = 0;   /* (a custom picture's "_solid": not part of the pack's name) */
}
static int ultra_ext_is(const char *ext, const char *want)   /* (letters' case aside) */
{
    while (*ext && *want && tolower((unsigned char)*ext) == *want) { ext++; want++; }
    return !*ext && !*want;
}
static int ultra_custom_name(const char *name, uint32_t *hash)
{   /* "24F5177B.png", "24F5177B_x.dds", "24F5177B - x.bmp": the ID first (1); "tex1_256x256_<hash>_14.png": a pack
     * picture's name (2) */
    const char *ext;
    char hx[9];
    int i;
    ext = strrchr(name, '.');
    if ((name[0] == 't' || name[0] == 'T') && (name[1] == 'e' || name[1] == 'E') && (name[2] == 'x' || name[2] == 'X') && name[3] == '1' && name[4] == '_') {
        if (!ext || (!ultra_ext_is(ext, ".png") && !ultra_ext_is(ext, ".dds") && !ultra_ext_is(ext, ".bmp"))) return 0;
        *hash = 0;
        return 2;
    }
    for (i = 0; i < 8; i++) if (!isxdigit((unsigned char)name[i])) return 0;
    if (name[8] != '.' && name[8] != '_' && name[8] != '-' && name[8] != ' ') return 0;
    ext = strrchr(name, '.');
    if (!ext || (!ultra_ext_is(ext, ".png") && !ultra_ext_is(ext, ".dds") && !ultra_ext_is(ext, ".bmp"))) return 0;
    memcpy(hx, name, 8); hx[8] = 0;
    *hash = (uint32_t)strtoul(hx, NULL, 16);
    {   /* (2.0.5) "24F5177B_sheet.png" (or " sheet", "-sheet"): that skin's light sheet, not a picture for the ID */
        size_t l = (size_t)(ext - name);
        if (l >= 6 && (name[l - 6] == '_' || name[l - 6] == '-' || name[l - 6] == ' ') && tolower((unsigned char)name[l - 5]) == 's'
            && tolower((unsigned char)name[l - 4]) == 'h' && tolower((unsigned char)name[l - 3]) == 'e' && tolower((unsigned char)name[l - 2]) == 'e'
            && tolower((unsigned char)name[l - 1]) == 't') return 3;
    }
    return 1;
}
static void ultra_custom_add(UltraCustScan *v, int *n, const char *rel, const char *name, long long mtime, long long size)
{
    uint32_t h;
    int k, kind;
    char path[300];
    if (!(kind = ultra_custom_name(name, &h))) return;
    snprintf(path, sizeof path, "%s/%s", rel, name);
    if (strlen(path) >= 120) {
        static int told; if (!told++) { fprintf(stderr, "  [ULTRA] textures_custom: %s: the path is too long (keep it under 120 letters)\n", path); fflush(stderr); }
        return;
    }
    for (k = 0; k < *n; k++) {   /* (two pictures for one ID, or one pack name: the first by name wins) */
        int same;
        if (v[k].dolphin != (kind == 2) || v[k].sheet != (kind == 3)) continue;
        if (kind == 2) { char a[128], b[128]; ultra_pack_key(path, a, sizeof a); ultra_pack_key(v[k].path, b, sizeof b); same = !strcmp(a, b); }
        else same = v[k].hash == h;
        if (same) {
            if (strcmp(path, v[k].path) < 0) { snprintf(v[k].path, sizeof v[k].path, "%s", path); v[k].mtime = mtime; v[k].size = size; }
            return;
        }
    }
    if (*n >= UCUST_N) return;
    v[*n].hash = h; snprintf(v[*n].path, sizeof v[*n].path, "%s", path); v[*n].mtime = mtime; v[*n].size = size; v[*n].dolphin = kind == 2; v[*n].sheet = kind == 3;
    (*n)++;
}
static int ultra_is_originals(const char *n) { const char *o = "originals"; while (*n && *o && tolower((unsigned char)*n) == *o) { n++; o++; } return !*n && !*o; }
static void ultra_custom_walk(UltraCustScan *v, int *n, const char *rel, int depth)
{
    char dir[700];
    snprintf(dir, sizeof dir, "%s/%s", ultra_root(), rel);
#ifdef _WIN32
    {
        WIN32_FIND_DATAA fd;
        HANDLE hf;
        char pat[720];
        snprintf(pat, sizeof pat, "%s/*", dir);
        hf = FindFirstFileA(pat, &fd);
        if (hf == INVALID_HANDLE_VALUE) return;
        do {
            if (fd.cFileName[0] == '.') continue;
            if (ultra_is_originals(fd.cFileName)) continue;   /* (2.0.4: a character folder's copies of the game's own pictures, to start from: not used) */
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                char sub[300];
                if (depth < 4 && snprintf(sub, sizeof sub, "%s/%s", rel, fd.cFileName) < (int)sizeof sub) ultra_custom_walk(v, n, sub, depth + 1);
            } else
                ultra_custom_add(v, n, rel, fd.cFileName,
                                 (long long)(((unsigned long long)fd.ftLastWriteTime.dwHighDateTime << 32) | fd.ftLastWriteTime.dwLowDateTime),
                                 (long long)(((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow));
        } while (FindNextFileA(hf, &fd));
        FindClose(hf);
    }
#else
    {
        DIR *d = opendir(dir);
        struct dirent *de;
        if (!d) return;
        while ((de = readdir(d))) {
            char full[1000];
            struct stat st;
            if (de->d_name[0] == '.') continue;
            if (ultra_is_originals(de->d_name)) continue;   /* (2.0.4: a character folder's copies of the game's own pictures, to start from: not used) */
            snprintf(full, sizeof full, "%s/%s", dir, de->d_name);
            if (stat(full, &st)) continue;
            if (S_ISDIR(st.st_mode)) {
                char sub[300];
                if (depth < 4 && snprintf(sub, sizeof sub, "%s/%s", rel, de->d_name) < (int)sizeof sub) ultra_custom_walk(v, n, sub, depth + 1);
            } else
                ultra_custom_add(v, n, rel, de->d_name, (long long)st.st_mtime, (long long)st.st_size);
        }
        closedir(d);
    }
#endif
}
/* the folder looked at (at the start, then every 2 s): new and changed
 * pictures get a place of their own in the index (one already read keeps
 * its old place, unused), and every texture is paired again */
static void ultra_custom_scan(void)
{
    static UltraCustScan v[UCUST_N];
    static UltraCust nu[UCUST_N];
    int n = 0, i, k, changed = 0, added = 0;
    ultra_custom_walk(v, &n, "textures_custom", 0);
    for (i = 0; i < n; i++) {
        int idx = -1;
        for (k = 0; k < g_ucustn; k++)
            if (!strcmp(g_ui[g_ucust[k].idx].path, v[i].path) && g_ucust[k].mtime == v[i].mtime && g_ucust[k].size == v[i].size) { idx = g_ucust[k].idx; break; }
        if (idx < 0) {
            if (g_uin >= g_uicap) {
                static int told; if (!told++) { fprintf(stderr, "  [ULTRA] textures_custom: no more room for pictures; start the game again\n"); fflush(stderr); }
                continue;
            }
            idx = g_uin;
            memset(&g_ui[idx], 0, sizeof g_ui[idx]);
            snprintf(g_ui[idx].path, sizeof g_ui[idx].path, "%s", v[i].path);
            g_ui[idx].gw = 1; g_ui[idx].gh = 0;   /* (by its ID only, never by look) */
            memset(&g_uf[idx], 0, sizeof g_uf[idx]);
            g_uin++;
            added++;
            if (g_ultra_log) fprintf(stderr, "  [ULTRA] %08X -> %s (textures_custom)\n", v[i].hash, v[i].path);
        }
        nu[i].hash = v[i].hash; nu[i].idx = idx; nu[i].mtime = v[i].mtime; nu[i].size = v[i].size; nu[i].dolphin = v[i].dolphin; nu[i].sheet = v[i].sheet;
        if (i >= g_ucustn || g_ucust[i].hash != nu[i].hash || g_ucust[i].idx != idx || g_ucust[i].sheet != nu[i].sheet) changed = 1;
        if (v[i].sheet && idx >= 0) { static int told[64]; static int nt; int q; for (q = 0; q < nt && told[q] != idx; q++) {}
            if (q == nt && nt < 64) { told[nt++] = idx; fprintf(stderr, "  [ULTRA] textures_custom: %s: a light sheet (the shine) for skin %08X\n", v[i].path, v[i].hash); } }
    }
    if (n != g_ucustn) changed = 1;
    if (!changed) return;
    memcpy(g_ucust, nu, sizeof nu[0] * (size_t)n);
    g_ucustn = n;
    {   /* pictures named as the pack's: every index place with that name drawn as the picture */
        int nd = 0, nr = 0, j;
        for (k = 0; k < n; k++) nd += g_ucust[k].dolphin;
        if (nd && !g_uredir) g_uredir = (int *)malloc(sizeof(int) * (size_t)g_uicap);
        if (g_uredir) {
            for (j = 0; j < g_uicap; j++) g_uredir[j] = -1;
            for (k = 0; k < n; k++) {
                char ck[128];
                if (!g_ucust[k].dolphin) continue;
                ultra_pack_key(g_ui[g_ucust[k].idx].path, ck, sizeof ck);
                for (j = 0; j < g_uin; j++) {
                    char ik[128];
                    if (ultra_is_custom(j)) continue;
                    ultra_pack_key(g_ui[j].path, ik, sizeof ik);
                    if (!strcmp(ik, ck)) { g_uredir[j] = g_ucust[k].idx; nr++; }
                }
            }
            if (nd) { fprintf(stderr, "  [ULTRA] textures_custom: %d picture%s named as the pack's (%d place%s in the index)\n", nd, nd == 1 ? "" : "s", nr, nr == 1 ? "" : "s"); fflush(stderr); }
        }
    }
    memset(g_umap, 0, sizeof g_umap);   /* (every texture paired again) */
    xbox_tex_rev++;
    fprintf(stderr, "  [ULTRA] textures_custom: %d picture%s (%d new or changed)\n", n, n == 1 ? "" : "s", added);
    fflush(stderr);
}
static void ultra_custom_poll(void)
{
    static int state = -1;   /* -1 not looked yet, 0 off, 1 watching, 2 looked once */
    static DWORD last;
    DWORD now = GetTickCount();
    if (state == 0 || state == 2) return;
    if (state < 0) {
        if (getenv("RECOMP_ULTRA_CUSTOM_OFF")) { state = 0; return; }
        state = getenv("RECOMP_ULTRA_CUSTOM_NOWATCH") ? 2 : 1;
        last = now;
        ultra_custom_scan();
        return;
    }
    if (now - last < 2000) return;
    last = now;
    ultra_custom_scan();
}
/* the file to read for a picture of textures_custom: a BC7 DDS as it is,
 * anything else its BC7 copy in textures_ultra/custom_cache (made once,
 * named by the picture's path, time and size) */
static int ultra_custom_file(int idx, char *out, size_t outn)
{
    char src[700], cache[700], flat[200];
    const char *ext = strrchr(g_ui[idx].path, '.');
    struct stat st;
    int k;
    long long mt = 0, sz = 0;
    snprintf(src, sizeof src, "%s/%s", ultra_root(), g_ui[idx].path);
    if (ext && ultra_ext_is(ext, ".dds")) {   /* a BC7 DDS (DX10 header, format 98): as it is */
        FILE *f = fopen(src, "rb");
        uint8_t hd[148];
        uint32_t fmt = 0;
        int ok = f && fread(hd, 1, 148, f) == 148 && !memcmp(hd, "DDS ", 4) && !memcmp(hd + 84, "DX10", 4);
        if (ok) memcpy(&fmt, hd + 128, 4);
        if (f) fclose(f);
        if (ok && fmt == 98) { snprintf(out, outn, "%s", src); return 1; }
    }
    for (k = 0; k < g_ucustn; k++) if (g_ucust[k].idx == idx) { mt = g_ucust[k].mtime; sz = g_ucust[k].size; break; }
    snprintf(flat, sizeof flat, "%s", g_ui[idx].path + 16);
    for (k = 0; flat[k]; k++) if (flat[k] == '/' || flat[k] == '\\' || flat[k] == '.') flat[k] = '_';
    snprintf(cache, sizeof cache, "%s/textures_ultra/custom_cache/%s_%llx_%llx.dds", ultra_root(), flat, (unsigned long long)mt, (unsigned long long)sz);
    if (stat(cache, &st) == 0 && st.st_size > 148) { snprintf(out, outn, "%s", cache); return 1; }
    if (!g_uconv) { fprintf(stderr, "  [ULTRA] textures_custom: %s: save it as a BC7 DDS (this build cannot convert it)\n", g_ui[idx].path); fflush(stderr); return 0; }
    if (!g_uconv(src, cache)) { fprintf(stderr, "  [ULTRA] textures_custom: %s: could not be read (a PNG, a BMP or a BC7 DDS)\n", g_ui[idx].path); fflush(stderr); return 0; }
    if (g_ultra_log) { fprintf(stderr, "  [ULTRA] textures_custom: %s made ready\n", g_ui[idx].path); fflush(stderr); }
    snprintf(out, outn, "%s", cache);
    return 1;
}

/* the option, looked at again when the settings change (on: every texture
 * decoded again, to be paired) */
static int ultra_on(void)
{
    if (g_ultra_gfx_rev != xbox_gfx_rev) {
        int on, mask;
        g_ultra_gfx_rev = xbox_gfx_rev;
        mask = (xbox_GfxGet(GFX_ULTRA_TEXT) == 1 ? 1 : 0) | (xbox_GfxGet(GFX_ULTRA) == 1 ? 2 : 0) | (xbox_GfxGet(GFX_ULTRA_CUSTOM) == 1 ? 4 : 0);
        on = mask != 0;
        if (g_ultra_on >= 0 && mask != g_ultra_mask) { xbox_tex_rev++; memset(g_umap, 0, sizeof g_umap); }   /* (every texture paired again, by what is on now) */
        if (g_ultra_on < 0 || mask != g_ultra_mask) { fprintf(stderr, "  [ULTRA] high resolution menu text %s, GLOS69 pack %s, textures_custom %s\n", mask & 1 ? "on" : "off", mask & 2 ? "on" : "off", mask & 4 ? "on" : "off"); fflush(stderr); }
        g_ultra_on = on; g_ultra_mask = mask;
        if (g_ultra_log < 0) g_ultra_log = getenv("RECOMP_ULTRA_LOG") != NULL;
    }
    if (g_ultra_on == 1 && ultra_index()) { ultra_adds(0); if (g_ultra_mask & 2) ultra_build_poll(); if (g_ultra_mask & 4) ultra_custom_poll(); return 1; }
    return 0;
}

/* the 16 x 16 average (R G B A), as the index's were made */
static void ultra_sig(const uint32_t *argb, int w, int h, float *s)
{
    int x, y, xx, yy;
    for (y = 0; y < 16; y++) {
        int y0 = y * h / 16, y1 = (y + 1) * h / 16;
        if (y1 <= y0) y1 = y0 + 1;
        for (x = 0; x < 16; x++) {
            int x0 = x * w / 16, x1 = (x + 1) * w / 16;
            float a[4] = { 0, 0, 0, 0 }, k;
            if (x1 <= x0) x1 = x0 + 1;
            for (yy = y0; yy < y1; yy++)
                for (xx = x0; xx < x1; xx++) {
                    uint32_t v = argb[yy * w + xx];
                    a[0] += (float)((v >> 16) & 255); a[1] += (float)((v >> 8) & 255);
                    a[2] += (float)(v & 255); a[3] += (float)(v >> 24);
                }
            k = 1.0f / (float)((y1 - y0) * (x1 - x0));
            s[(y * 16 + x) * 4 + 0] = a[0] * k; s[(y * 16 + x) * 4 + 1] = a[1] * k;
            s[(y * 16 + x) * 4 + 2] = a[2] * k; s[(y * 16 + x) * 4 + 3] = a[3] * k;
        }
    }
}

/* how far apart two signatures are: the mean difference, alpha at half */
#define ULTRA_ERR_K (4.0f / (256.0f * 3.5f * 3.5f))
static float ultra_err_f(const float *s, const uint8_t *g, float stop)
{
    float e = 0;
    int i;
    stop /= ULTRA_ERR_K;
    for (i = 0; i < 1024; i += 4) {
        e += fabsf(s[i] - g[i]) + fabsf(s[i + 1] - g[i + 1]) + fabsf(s[i + 2] - g[i + 2]) + 0.5f * fabsf(s[i + 3] - g[i + 3]);
        if (e > stop) return 1e9f;
    }
    return e * ULTRA_ERR_K;
}
static float ultra_err_g(const uint8_t *a, const uint8_t *b)
{
    float e = 0;
    int i;
    for (i = 0; i < 1024; i += 4)
        e += (float)(abs(a[i] - b[i]) + abs(a[i + 1] - b[i + 1]) + abs(a[i + 2] - b[i + 2])) + 0.5f * (float)abs(a[i + 3] - b[i + 3]);
    return e * ULTRA_ERR_K;
}

/* the pack's picture for this texture, or -1 */
static int ultra_pick(const uint32_t *argb, int w, int h)
{
    float s[1024], top_e[8], mean = 0, var = 0, e, sec = 1e9f, std;
    int top_i[8], nt = 0, i, k, best;
    if (w < 4 || h < 4 || w * h < 64) return -1;
    ultra_sig(argb, w, h, s);
    for (i = 0; i < 1024; i++) if ((i & 3) != 3) mean += s[i];
    mean /= 768.0f;
    for (i = 0; i < 1024; i++) if ((i & 3) != 3) var += (s[i] - mean) * (s[i] - mean);
    std = sqrtf(var / 768.0f);
    for (i = 0; i < g_uin; i++) {
        const UltraIdx *u = &g_ui[i];
        if ((uint32_t)u->gw * (uint32_t)h != (uint32_t)u->gh * (uint32_t)w) continue;   /* (the same shape) */
        if (!(g_ultra_mask & ultra_cat(i))) continue;   /* (2.0.4: only the pictures turned on) */
        /* (2.0.5) never a textures_custom picture: those go by their ID (or, named as the pack's, in place of that pack
         * picture: ultra_redir). A light sheet ("<skin ID>_sheet.png", made from the skin's brightness) looked enough like
         * a dark skin to be taken for it: Sauron and the black Uruk-hai drawn black, with their grey sheet as the skin */
        if (ultra_is_custom(i)) continue;
        e = ultra_err_f(s, u->sig, nt < 8 ? 1e9f : top_e[7]);
        if (e >= 1e9f) continue;
        for (k = nt < 8 ? nt : 7; k > 0 && top_e[k - 1] > e; k--) { top_e[k] = top_e[k - 1]; top_i[k] = top_i[k - 1]; }
        top_e[k] = e; top_i[k] = i;
        if (nt < 8) nt++;
    }
    if (!nt) return -1;
    best = top_i[0]; e = top_e[0];
    for (k = 1; k < nt; k++)   /* the nearest that is another picture (not a copy of the best) */
        if (ultra_err_g(g_ui[best].sig, g_ui[top_i[k]].sig) > 4.0f) { sec = top_e[k]; break; }
    if (std < 6.0f) { if (!(e < 3.0f)) return -1; }   /* (a plain colour: only a very close one) */
    else if (!(e < 6.0f || (e < 10.0f && sec >= 2.0f * e) || (e < 12.0f && sec >= 3.0f * e))) return -1;
    return best;
}

/* (2.0.1) only what is known by the hash already (paired before, or a pair given by hash): no look-alike search. For a picture
 * that keeps changing -- the character wheel's name as the wheel turns, a new picture at each step -- the search is left out, and
 * the name lost its sharp letters while the wheel turned (a playtest); each of its pictures paired once is known from then on.
 * -2: not known */
static int ultra_lookup_known(uint32_t hash)
{
    uint32_t i = (hash * 2654435761u) & (UMAP_N - 1), n; int k;
    if ((g_ultra_mask & 4) && (k = ultra_custom_find(hash)) >= 0) return k;   /* (2.0.5: textures_custom first) */
    for (n = 0; n < UMAP_N; n++, i = (i + 1) & (UMAP_N - 1)) {
        if (!g_umap[i].used) break;
        if (g_umap[i].hash == hash) return g_umap[i].idx;
    }
    for (k = 0; k < g_upn; k++) if (g_up[k].hash == hash) { int r = ultra_redir(g_up[k].idx); return ultra_cat_ok(r) ? r : -1; }
    return -2;
}
/* by the texture's content hash, so each is paired once */
static int ultra_lookup(uint32_t hash, const uint32_t *argb, int w, int h)
{
    uint32_t i = (hash * 2654435761u) & (UMAP_N - 1), n;
    int r;
    for (n = 0; n < UMAP_N; n++, i = (i + 1) & (UMAP_N - 1)) {
        if (!g_umap[i].used) break;
        if (g_umap[i].hash == hash) return g_umap[i].idx;
    }
    {   /* textures the title keeps as they are (RECOMP_ULTRA_SKIP: hex hashes, as
         * RECOMP_TEX_DUMP names them -- e.g. the health pickup, which a mod recolours) */
        static uint32_t skip[64]; static int nskip = -1;
        int k;
        if (nskip < 0) {
            const char *e = getenv("RECOMP_ULTRA_SKIP");
            nskip = 0;
            while (e && *e && nskip < 64) {
                char *end;
                unsigned long v = strtoul(e, &end, 16);
                if (end == e) { e++; continue; }
                skip[nskip++] = (uint32_t)v;
                e = end;
            }
        }
        if ((g_ultra_mask & 4) && (r = ultra_custom_find(hash)) >= 0) goto store;   /* (2.0.5) textures_custom: before anything else */
        for (k = 0; k < nskip; k++) if (skip[k] == hash) { r = -1; goto store; }
        for (k = 0; k < g_upn; k++) if (g_up[k].hash == hash && ultra_cat_ok(ultra_redir(g_up[k].idx))) { r = g_up[k].idx; goto store; }
    }
    r = ultra_pick(argb, w, h);
store:
    r = ultra_redir(r);   /* (2.0.5: a pack picture replaced in textures_custom) */
    if (r >= 0 && !ultra_cat_ok(r)) r = -1;   /* (2.0.4: a picture whose setting is off) */
    /* (1.9.2) the title's own pictures (lang_cache: the language's fonts) are
     * paired by hash and carry no signature: not checked */
    if (r >= 0 && strncmp(g_ui[r].path, "lang_cache/", 11)) {
        /* (2.0.5) a textures_custom picture with no transparency of its own, for a game texture that has some: the
         * game texture's (a picture painted over and saved without its alpha still cuts out as the game's) */
        int k, opaque = 1;
        for (k = 0; k < w * h; k++) if ((argb[k] >> 24) != 0xFF) { opaque = 0; break; }
        int white = !opaque;
        for (k = 0; white && k < w * h; k++) if ((argb[k] & 0xFFFFFF) != 0xFFFFFF) white = 0;
        /* (2.0.4) a game texture that is solid (the characters' skins: their alpha all 255, which their lighting and shine take as
         * full) gets a picture drawn solid too: a pack picture's own alpha (the GameCube's, meant for something else) made them
         * see-through in places and flat, with no shine (a playtest: "too transparent ... the orcs don't have a shine"). A
         * textures_custom picture named by its ID keeps its own transparency only where the game's texture has some.
         * RECOMP_ULTRA_OLDALPHA2: as before (the picture's alpha on a solid texture) */
        static int oldsolid = -1; if (oldsolid < 0) oldsolid = getenv("RECOMP_ULTRA_OLDALPHA2") != NULL;
        if (ultra_is_custom(r) && !ultra_custom_is_dolphin(r)) {
            if (opaque && !oldsolid) ultra_alpha_set(r, 1, hash, argb, w, h);
            else if (!opaque && !ultra_custom_solid(r)) ultra_alpha_set(r, 3, hash, argb, w, h); }
        else if (opaque && !oldsolid && strncmp(g_ui[r].path, "textures_ultra/", 15)) ultra_alpha_set(r, 1, hash, argb, w, h);
        else if (!opaque && !white && !oldsolid && ultra_is_custom(r)) ultra_alpha_set(r, 2, hash, argb, w, h);   /* (a pack picture of yours: the game's transparency, its lighting with it) */
        /* (2.0.5) a light sheet (white, its alpha the light: the character wheel's shine over each hero) drawn white:
         * an upscale with other colours under its alpha darkened or tinted the hero instead */
        else if (white) ultra_alpha_set(r, 4, hash, argb, w, h);
        else if (!opaque && strncmp(g_ui[r].path, "textures_ultra/", 15)) {
        /* (1.8.2) a pack picture opaque where the game's texture is see-through
         * (GameCube pictures kept their transparency apart): a black box round
         * the picture -- the game's own texture is kept instead (alphafix.py
         * makes such pictures with the game's transparency). (2.0.5) Given
         * the game texture's transparency instead, when the title can */
        float gs[1024];
        int c, n = 0;
        ultra_sig(argb, w, h, gs);
        for (c = 0; c < 256; c++) {
            float ga = gs[c * 4 + 3], pa = (float)g_ui[r].sig[c * 4 + 3];
            if (ga < 100.0f && pa > ga + 80.0f) n++;   /* (opaque where the texture is see-through: a black box) */
            if (ga > 200.0f && pa < ga - 80.0f) n++;   /* (see-through where it is solid: panes of glass in the sky) */
        }
        if (n) {
            ultra_alpha_set(r, 2, hash, argb, w, h);
            if (!g_uamode || g_uamode[r] != 2) {
                if (g_ultra_log) fprintf(stderr, "  [ULTRA] %08X: %s kept out (its transparency is not the texture's)\n", hash, g_ui[r].path);
                r = -1;
            }
        }
        }
    }
    if (s_texdump_dir) {   /* (2.0.5) dumping: which picture each texture gets, in textures_dump/_pictures.txt */
        char fn[700]; FILE *o;
        snprintf(fn, sizeof fn, "%s/_pictures.txt", s_texdump_dir);
        if ((o = fopen(fn, "a"))) { fprintf(o, "%08X %dx%d %s\n", hash, w, h, r >= 0 ? g_ui[r].path : "(the game's own)"); fclose(o); }
    }
    if (n < UMAP_N) { g_umap[i].used = 1; g_umap[i].hash = hash; g_umap[i].idx = r; }
    if (g_ultra_log) {
        fprintf(stderr, "  [ULTRA] %08X %dx%d -> %s\n", hash, w, h, r >= 0 ? g_ui[r].path : "(none)");
        fflush(stderr);
    }
    return r;
}

/* ---- the files, read on a thread of their own ---- */
#define UQ_N 4096
static int g_uq[UQ_N];
static volatile LONG g_uq_head, g_uq_tail;
static HANDLE g_uq_ev;
static CRITICAL_SECTION g_uq_lock;
static volatile LONG g_uq_started;

/* (Android) a graphics chip with no BC7 (most phones'): each picture decoded here, on the loading thread, to plain
 * RGBA -- from the mip level no larger than RECOMP_ULTRA_MAXSIZE (1024 on a phone) -- set by the renderer */
static int g_ultra_rgba;
#define ULTRA_FMT_RGBA 0x41424752u
#if defined(__ANDROID__) || defined(__APPLE__)
extern int tt_bc7_unpack(const void *block, void *rgba64);
#else
static int tt_bc7_unpack(const void *block, void *rgba64) { (void)block; memset(rgba64, 0, 64); return 0; }
#endif
static int ultra_to_rgba(UltraFile *u)
{
    uint32_t cap = 1024, W = u->w, H = u->h, l, skip = 0, off = 0, total = 0, out = 0, lv;
    const char *e = getenv("RECOMP_ULTRA_MAXSIZE");
    uint8_t *rgba;
#if defined(__APPLE__)
    cap = 2048;   /* (a Mac: the pack's 2048 pictures whole; 4 bytes a texel, the Ultra budget still applies) */
#endif
    if (e && atoi(e) >= 64) cap = (uint32_t)atoi(e);
    while ((W > cap || H > cap) && skip + 1 < u->levels && W > 4 && H > 4) {
        off += ((W + 3) / 4) * ((H + 3) / 4) * 16; W /= 2; H /= 2; skip++;
    }
    lv = u->levels - skip;
    { uint32_t w2 = W, h2 = H; for (l = 0; l < lv; l++) { total += w2 * h2 * 4; w2 = w2 > 1 ? w2 / 2 : 1; h2 = h2 > 1 ? h2 / 2 : 1; } }
    rgba = (uint8_t *)malloc(total);
    if (!rgba) return 0;
    {
        uint32_t w2 = W, h2 = H;
        for (l = 0; l < lv; l++) {
            uint32_t bx, by, bw = (w2 + 3) / 4, bh = (h2 + 3) / 4;
            uint8_t blk[64];
            for (by = 0; by < bh; by++) for (bx = 0; bx < bw; bx++) {
                uint32_t r, c;
                tt_bc7_unpack(u->data + off + (by * bw + bx) * 16, blk);
                for (r = 0; r < 4 && by * 4 + r < h2; r++) for (c = 0; c < 4 && bx * 4 + c < w2; c++)
                    memcpy(rgba + out + (((by * 4 + r) * w2) + bx * 4 + c) * 4, blk + (r * 4 + c) * 4, 4);
            }
            off += bw * bh * 16; out += w2 * h2 * 4;
            w2 = w2 > 1 ? w2 / 2 : 1; h2 = h2 > 1 ? h2 / 2 : 1;
        }
    }
    free(u->data);
    u->data = rgba; u->size = total; u->w = W; u->h = H; u->levels = lv; u->fmt = ULTRA_FMT_RGBA;
    return 1;
}
static int ultra_read(int idx)
{
    char p[700];
    FILE *f;
    uint8_t hd[148];
    uint32_t w, h, mc, fmt, i, W, H, total = 0;
    long sz;
    UltraFile *u = &g_uf[idx];
    if (ultra_is_custom(idx)) {   /* (2.0.5) textures_custom: the file, or its BC7 copy */
        if (!ultra_custom_file(idx, p, sizeof p)) return 0;
        f = fopen(p, "rb");
    } else {   /* (1.8.2) a cut-out picture remade with its colour under the
         * transparent texels (textures_ultra/bleed, bleed.py): no dark rims */
        const char *bn = strrchr(g_ui[idx].path, '/');
        snprintf(p, sizeof p, "%s/textures_ultra/bleed/%s", ultra_root(), bn ? bn + 1 : g_ui[idx].path);
        f = fopen(p, "rb");
        if (!f) { snprintf(p, sizeof p, "%s/%s", ultra_root(), g_ui[idx].path); f = fopen(p, "rb"); }
    }
    if (!f) { fprintf(stderr, "  [ULTRA] cannot open %s\n", p); return 0; }
    if (g_uamode && g_uamode[idx] && g_ualphafix) {   /* (2.0.5) its transparency made the game texture's: a copy, made once */
        char c[700], flat[200];
        struct stat st;
        int k;
        fclose(f); f = NULL;
        snprintf(flat, sizeof flat, "%s", g_ui[idx].path);
        for (k = 0; flat[k]; k++) if (flat[k] == '/' || flat[k] == '\\' || flat[k] == '.' || flat[k] == ' ') flat[k] = '_';
        {   /* (named by the picture read too -- its time and size: a picture replaced is made again) */
            struct stat ss;
            unsigned long long mt = 0, sz = 0;
            if (stat(p, &ss) == 0) { mt = (unsigned long long)ss.st_mtime; sz = (unsigned long long)ss.st_size; }
            snprintf(c, sizeof c, "%s/textures_ultra/alpha_cache/%s_%d_%08X_%llx_%llx.dds", ultra_root(), flat, g_uamode[idx], g_uahash[idx], mt, sz);
        }
        if (stat(c, &st) == 0 && st.st_size > 148) { snprintf(p, sizeof p, "%s", c); f = fopen(p, "rb"); }
        else {
            char ok[720];
            snprintf(ok, sizeof ok, "%s.same", c);   /* (the picture had it already: read as it is) */
            if (stat(ok, &st) != 0) {
                int r = g_ualphafix(p, c, g_uamode[idx], g_uaalpha[idx], g_uaw[idx], g_uah[idx]);
                if (r == 1) { snprintf(p, sizeof p, "%s", c); if (g_ultra_log) { fprintf(stderr, "  [ULTRA] %s: its transparency made the game's\n", g_ui[idx].path); fflush(stderr); } }
                else if (r == 2) { FILE *m = fopen(ok, "wb"); if (m) fclose(m); }
            }
            f = fopen(p, "rb");
        }
        if (!f) { fprintf(stderr, "  [ULTRA] cannot open %s\n", p); return 0; }
    }
    if (fread(hd, 1, 148, f) != 148 || memcmp(hd, "DDS ", 4) || memcmp(hd + 84, "DX10", 4)) { fclose(f); return 0; }
    memcpy(&h, hd + 12, 4); memcpy(&w, hd + 16, 4); memcpy(&mc, hd + 28, 4); memcpy(&fmt, hd + 128, 4);
    if (!mc) mc = 1;
    if (fmt != 98 || !w || !h || w > 16384 || h > 16384 || (w & 3) || (h & 3)) { fclose(f); return 0; }
    for (i = 0, W = w, H = h; i < mc; i++) {
        total += ((W + 3) / 4) * ((H + 3) / 4) * 16;
        if (W == 1 && H == 1) { mc = i + 1; break; }
        W = W > 1 ? W / 2 : 1; H = H > 1 ? H / 2 : 1;
    }
    fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 148, SEEK_SET);
    if (sz < 148 + (long)total) { fclose(f); return 0; }
    u->data = (uint8_t *)malloc(total);
    if (!u->data) { fclose(f); return 0; }
    if (fread(u->data, 1, total, f) != total) { fclose(f); free(u->data); u->data = NULL; return 0; }
    fclose(f);
    u->size = total; u->w = w; u->h = h; u->levels = mc; u->fmt = fmt;
    if (g_ultra_rgba && !ultra_to_rgba(u)) { free(u->data); u->data = NULL; return 0; }
    return 1;
}
static DWORD WINAPI ultra_thread(LPVOID arg)
{
    (void)arg;
    for (;;) {
        int idx = -1;
        EnterCriticalSection(&g_uq_lock);
        if (g_uq_tail != g_uq_head) { idx = g_uq[g_uq_tail]; g_uq_tail = (g_uq_tail + 1) % UQ_N; }
        LeaveCriticalSection(&g_uq_lock);
        if (idx < 0) { WaitForSingleObject(g_uq_ev, 200); continue; }
        InterlockedExchange(&g_uf[idx].state, ultra_read(idx) ? 2 : -1);
    }
    return 0;
}
static void ultra_request(int idx)
{
    if (g_uf[idx].state != 0) return;
    if (!g_uq_started) {
        InitializeCriticalSection(&g_uq_lock);
        g_uq_ev = CreateEventA(NULL, FALSE, FALSE, NULL);
        g_uq_started = 1;
        CreateThread(NULL, 0, ultra_thread, NULL, 0, NULL);
    }
    EnterCriticalSection(&g_uq_lock);
    if ((g_uq_head + 1) % UQ_N != g_uq_tail) {
        g_uq[g_uq_head] = idx; g_uq_head = (g_uq_head + 1) % UQ_N;
        g_uf[idx].state = 1;
    }
    LeaveCriticalSection(&g_uq_lock);
    SetEvent(g_uq_ev);
}

/* the GPU's share: the backend says how much it holds, and lets the least
 * used go when it is over the budget */
static uint64_t g_ultra_bytes, g_ultra_clock;
static uint64_t ultra_budget(void)
{
    static uint64_t b;
#if defined(__ANDROID__)
    if (!b) { const char *e = getenv("RECOMP_ULTRA_MB"); b = (uint64_t)(e && atoi(e) > 64 ? atoi(e) : 400) << 20; }   /* (a phone's memory) */
#else
    if (!b) { const char *e = getenv("RECOMP_ULTRA_MB"); b = (uint64_t)(e && atoi(e) > 64 ? atoi(e) : 1536) << 20; }
#endif
    return b;
}

/* (1.8.2) the sky: the pack's sky pictures are not laid out as the Xbox's
 * box (its faces meet at other places, with other light): the box showed
 * its corners, the faces of two skies side by side. A pack picture drawn
 * as the sky is -- clamped both ways, depth tested but not written, 256 or
 * wider -- is kept out from then on, and the game's own sky drawn. */
static uint8_t *g_uban;
static int ultra_sky_check(int idx, const Texture *t, int ztest, int zwrite)
{
    if (!g_uban) { g_uban = (uint8_t *)calloc((size_t)g_uicap, 1); if (!g_uban) return 1; }   /* (2.0.5: the index's room, not its count: pictures are added while the game runs) */
    if (idx < 0 || idx >= g_uicap) return 1;
    if (g_uban[idx]) return 0;
    /* (2.0.4) with the menu text setting alone, textures_ultra/ui's others only on the screen's flat pieces (the pass-through
     * program: the HUD, the menus), never in the world */
    if (!(g_ultra_mask & 2) && ultra_cat(idx) == 3) {
        static uint8_t *seen; int flat = s_3d.mode == 2 && s_vpd_len <= 3, bit = flat ? 1 : 2;
        if (g_ultra_log) { if (!seen) seen = (uint8_t *)calloc((size_t)g_uicap, 1);
            if (seen && !(seen[idx] & bit)) { seen[idx] |= bit; fprintf(stderr, "  [ULTRA] %s: drawn %s\n", g_ui[idx].path, bit == 1 ? "on the screen" : "in the world"); fflush(stderr); } }
        /* (a picture drawn in the world once -- a leaf, a spark, a glow: the game draws some of its particles flat too -- is
         * the world's from then on, flat or not) */
        { static uint8_t *world; static int fp = -1; if (fp < 0) fp = getenv("RECOMP_ULTRA_FLATPARTICLES") != NULL;
          if (!world) world = (uint8_t *)calloc((size_t)g_uicap, 1);
          if (world && !flat) world[idx] = 1;
          if (world && world[idx] && !fp) return 0; }
        if (!flat) return 0;
    }
    if (strncmp(g_ui[idx].path, "textures_ultra/", 15) && !ultra_is_custom(idx) && t->addr_u == 3 && t->addr_v == 3 && ztest && !zwrite && t->width >= 256 && !getenv("RECOMP_ULTRA_SKY")) {
        g_uban[idx] = 1;
        if (g_ultra_log) { fprintf(stderr, "  [ULTRA] %s: drawn as the sky -- kept out\n", g_ui[idx].path); fflush(stderr); }
        return 0;
    }
    return 1;
}

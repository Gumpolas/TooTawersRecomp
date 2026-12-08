/* android_launcher.c -- (Android) the screen before the game, as the PC's launcher: Play, the mods, the textures
 * (high resolution text, the GLOS69 pack -- made ready here --, textures_custom, dumping), the graphics, the touch
 * controls. Everything is the game's ini (twotowers_recomp.ini in the game's folder), read by the game as it starts;
 * the F10 menu changes most of it while playing.
 *
 * Tapped: a row's value -- its left part back, the rest on; the list dragged up and down. A pad: up / down, left /
 * right, A or Start on Play. */
#include <dirent.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "tt_android.h"
#include "SDL_gamecontroller.h"
#include "tta_icon.h"

extern int tta_ui_begin(int *w, int *h);
extern void tta_ui_text(const char *t, float x, float y, float px, float r, float g, float b, float a);
extern float tta_ui_text_w(const char *t, float px);
extern void tta_ui_box(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a);
extern void tta_ui_ring(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a);
extern void tta_ui_textb(const char *t, float x, float y, float px, float r, float g, float b, float a);
extern float tta_ui_text_wb(const char *t, float px);
extern void tta_ui_image_set(const unsigned char *rgba, int w, int h);
extern int tta_ui_image_ready(void);
extern void tta_ui_image(float x, float y, float s, float a);
extern void tta_ui_end(void);
extern void tta_ui_done(void);
extern float tta_dpi(void);
extern uint32_t tta_pad_buttons(void);
extern float tt_android_screen_aspect(void);
extern volatile int g_tta_launcher;
extern int tt_android_ultra_needed(const char *game);
extern int tt_android_ultra_pack_there(const char *game);
extern int tt_android_ultra_build(const char *game, void (*progress)(double, const char *), char *err, int errn);
/* win32_compat's ini functions */
extern unsigned int GetPrivateProfileStringA(const char *sec, const char *key, const char *def, char *out, unsigned int n, const char *file);
extern int WritePrivateProfileStringA(const char *sec, const char *key, const char *val, const char *file);

#ifndef TT_ANDROID_VERSION
#define TT_ANDROID_VERSION "test"
#endif

typedef struct {
    const char *label, *sec, *key, *def;
    int n;
    const char *names[64];
    const char *vals[64];
    const char *hint;
} LItem;

static char s_aspect_phone_name[48], s_aspect_phone_val[16];
static char s_lang_codes[64][16];
static const char *s_lang_ptr[64];

static LItem s_items[] = {
    { "Game", NULL, NULL, NULL, 0, { 0 }, { 0 } },
    { "Language", "Language", "language", "en", 0, { 0 }, { 0 } },   /* (filled from lang/) */
    { "Frame rate", "Display", "fps", "30", 12, { "30 fps (original)", "60 fps", "75 fps", "90 fps", "100 fps", "120 fps", "144 fps", "165 fps", "200 fps", "240 fps", "300 fps", "Unlocked" },
      { "30", "60", "75", "90", "100", "120", "144", "165", "200", "240", "300", "unlocked" } },
    { "Button prompts", "Input", "prompts", "auto", 5, { "Automatic", "Xbox", "Xbox One", "PlayStation", "Keyboard" }, { "auto", "xbox", "xboxone", "playstation", "keyboard" } },
    { "Mods", NULL, NULL, NULL, 0, { 0 }, { 0 } },
    { "Extra heroes", "Mods", "extra_heroes", "0", 4, { "Off", "Unlock by playing", "All unlocked (testing)", "Unlocked from the start" }, { "0", "1", "2", "3" } },
    { "ECTS 2002 HUD", "Mods", "e3_hud", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Orange health pickups", "Mods", "e3_pickups", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Textures", NULL, NULL, NULL, 0, { 0 }, { 0 } },
    { "High resolution menu text", "Display", "hires_menu_text", "1", 2, { "Off", "On" }, { "0", "1" } },
    { "GLOS69 Ultra textures", "Display", "ultra_textures", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Custom textures", "Display", "ultra_custom", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Ultra texture size", "Android", "ultra_maxsize", "1024", 4, { "512", "1024", "2048", "4096" }, { "512", "1024", "2048", "4096" } },
    { "Texture dumping", "Mods", "texture_dump", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Graphics", NULL, NULL, NULL, 0, { 0 }, { 0 } },
    { "Quality preset", "Android", "graphics_preset", "custom", 4, { "Performance", "Balanced", "Quality", "Custom" }, { "performance", "balanced", "quality", "custom" } },
    { "Internal resolution", "Display", "render_scale", "1", 4, { "1x (640 x 480)", "1.5x (960 x 720)", "2x (1280 x 960)", "3x (1920 x 1440)" }, { "1", "1.5", "2", "3" } },
    { "Anti-aliasing", "Display", "antialiasing", "off", 4, { "Off", "FXAA", "MSAA 2x", "MSAA 4x" }, { "off", "fxaa", "msaa2", "msaa4" } },
    { "Anisotropic filtering", "Display", "anisotropic", "1", 5, { "Off", "2x", "4x", "8x", "16x" }, { "1", "2", "4", "8", "16" } },
    { "Aspect ratio", "Display", "aspect", "4:3", 6, { "4:3 (original)", "16:9", "16:10", "21:9", "32:9", s_aspect_phone_name }, { "4:3", "16:9", "16:10", "21:9", "32:9", s_aspect_phone_val } },
    { "Picture", "Display", "stretch", "0", 2, { "Keep shape", "Stretch to fill" }, { "0", "1" } },
    { "Fast shaders", "Android", "half_precision", "1", 2, { "Off", "On" }, { "0", "1" } },
    { "VSync", "Display", "vsync", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "FPS counter", "Display", "fps_counter", "0", 2, { "Off", "On" }, { "0", "1" } },
    { "Controls", NULL, NULL, NULL, 0, { 0 }, { 0 } },
    { "Touch controls", "Android", "touch_controls", "auto", 3, { "Automatic", "Always shown", "Off" }, { "auto", "always", "off" } },
    { "Button size", "Android", "touch_size", "1", 4, { "Small", "Normal", "Large", "Extra large" }, { "0.8", "1", "1.2", "1.4" } },
    { "Button opacity", "Android", "touch_opacity", "1", 4, { "Faint", "Normal", "Strong", "Solid" }, { "0.5", "1", "1.5", "2.2" } },
    { "Use fast cores only", "Android", "fast_cores", "1", 2, { "Off", "On" }, { "0", "1" } },
};
#define NI ((int)(sizeof s_items / sizeof s_items[0]))
static int s_cur[NI];
static const struct { const char *key, *hint; } s_hints[] = {
    { "fps", "Above 30 needs a fast device" },
    { "prompts", "The buttons shown in menus and tips" },
    { "extra_heroes", "Adds the bonus playable characters" },
    { "e3_hud", "The HUD from the 2002 preview build" },
    { "e3_pickups", "Health pickups as in the preview build" },
    { "hires_menu_text", "Sharper text in the menus" },
    { "ultra_textures", "Needs the GLOS69 pack" },
    { "ultra_custom", "Loads replacements from textures_custom" },
    { "ultra_maxsize", "Largest texture loaded. Lower uses less memory" },
    { "texture_dump", "Saves the game's textures for modding. Slow" },
    { "graphics_preset", "Sets resolution, anti-aliasing and filtering" },
    { "render_scale", "Never above the screen's own resolution" },
    { "half_precision", "Half precision colour maths. Turn off if colours look wrong" },
    { "aspect", "Widescreen shows more of the scene" },
    { "vsync", "Removes tearing. Can lower the frame rate" },
    { "touch_controls", "Automatic hides them while a controller is used" },
    { "fast_cores", "Keeps the game on the device's fastest cores" },
};
static char s_ini[600];

static int item_find(const char *key) { int i; for (i = 0; i < NI; i++) if (s_items[i].key && !strcmp(s_items[i].key, key)) return i; return -1; }
static void item_load(int i)
{
    char v[64];
    int k;
    LItem *it = &s_items[i];
    s_cur[i] = 0;
    if (!it->key) return;
    GetPrivateProfileStringA(it->sec, it->key, it->def, v, sizeof v, s_ini);
    for (k = 0; k < it->n; k++) if (!strcasecmp(v, it->vals[k])) { s_cur[i] = k; return; }
    if (!strcmp(it->key, "aspect")) {   /* (a number: the phone's shape, or near one of the list) */
        float a = (float)atof(v), x = 0, y = 0;
        if (sscanf(v, "%f:%f", &x, &y) == 2 && y > 0) a = x / y;
        if (fabsf(a - (float)atof(s_aspect_phone_val)) < 0.02f) s_cur[i] = 5;
        return;
    }
    for (k = 0; k < it->n; k++) if (!strcasecmp(it->def, it->vals[k])) s_cur[i] = k;
}
static void item_set(int i, int v)
{
    LItem *it = &s_items[i];
    if (!it->key || it->n <= 0) return;
    v = (v % it->n + it->n) % it->n;
    s_cur[i] = v;
    WritePrivateProfileStringA(it->sec, it->key, it->vals[v], s_ini);
    if (!strcmp(it->key, "graphics_preset") && v < 3) {   /* (as the F10 menu's preset) */
        static const int pv[3][3] = { { 0, 0, 0 }, { 0, 1, 2 }, { 1, 1, 3 } };
        int a = item_find("render_scale"), b = item_find("antialiasing"), c = item_find("anisotropic");
        s_cur[a] = pv[v][0]; WritePrivateProfileStringA("Display", "render_scale", s_items[a].vals[pv[v][0]], s_ini);
        s_cur[b] = pv[v][1]; WritePrivateProfileStringA("Display", "antialiasing", s_items[b].vals[pv[v][1]], s_ini);
        s_cur[c] = pv[v][2]; WritePrivateProfileStringA("Display", "anisotropic", s_items[c].vals[pv[v][2]], s_ini);
    } else if (!strcmp(it->key, "render_scale") || !strcmp(it->key, "antialiasing") || !strcmp(it->key, "anisotropic")) {
        int p = item_find("graphics_preset");
        s_cur[p] = 3; WritePrivateProfileStringA("Android", "graphics_preset", "custom", s_ini);
    }
}
static const char *lang_name(const char *c)
{
    static const char *const t[][2] = { { "en", "English" }, { "ang", "Old English" }, { "ang-Runr", "Old English (runes)" }, { "ar", "Arabic" },
        { "bg", "Bulgarian" }, { "cs", "Czech" }, { "cy", "Welsh" }, { "da", "Danish" }, { "de", "German" }, { "el", "Greek" }, { "es", "Spanish" },
        { "es-419", "Spanish (Latin America)" }, { "fi", "Finnish" }, { "fr", "French" }, { "he", "Hebrew" }, { "hi", "Hindi" }, { "hr", "Croatian" },
        { "hu", "Hungarian" }, { "id", "Indonesian" }, { "it", "Italian" }, { "ja", "Japanese" }, { "ko", "Korean" }, { "la", "Latin" },
        { "nb", "Norwegian" }, { "nl", "Dutch" }, { "non", "Old Norse" }, { "pl", "Polish" }, { "pt-BR", "Portuguese (Brazil)" },
        { "pt-PT", "Portuguese (Portugal)" }, { "ro", "Romanian" }, { "ru", "Russian" }, { "sk", "Slovak" }, { "sv", "Swedish" }, { "th", "Thai" },
        { "tr", "Turkish" }, { "uk", "Ukrainian" }, { "vi", "Vietnamese" }, { "zh-Hans", "Chinese (Simplified)" }, { "zh-Hant", "Chinese (Traditional)" } };
    int i;
    for (i = 0; i < (int)(sizeof t / sizeof t[0]); i++) if (!strcasecmp(c, t[i][0])) return t[i][1];
    return c;
}
static void lang_scan(void)
{
    char d[600];
    DIR *dd;
    struct dirent *de;
    int n = 0, i = item_find("language");
    snprintf(s_lang_codes[n++], sizeof s_lang_codes[0], "en");
    snprintf(d, sizeof d, "%s/lang", g_tta_dir);
    if ((dd = opendir(d))) {
        while ((de = readdir(dd)) != NULL && n < 60) {
            char t[700];
            struct stat st;
            if (de->d_name[0] == '.' || !strcmp(de->d_name, "en")) continue;
            snprintf(t, sizeof t, "%s/%s/text.txt", d, de->d_name);
            if (stat(t, &st) == 0) snprintf(s_lang_codes[n++], sizeof s_lang_codes[0], "%s", de->d_name);
        }
        closedir(dd);
    }
    {   /* (in order, English first) */
        int a, b;
        for (a = 1; a < n; a++) for (b = a + 1; b < n; b++) if (strcmp(s_lang_codes[a], s_lang_codes[b]) > 0) {
            char t[16]; memcpy(t, s_lang_codes[a], 16); memcpy(s_lang_codes[a], s_lang_codes[b], 16); memcpy(s_lang_codes[b], t, 16); }
    }
    for (int k = 0; k < n && k < 63; k++) { s_lang_ptr[k] = s_lang_codes[k]; s_items[i].names[k] = lang_name(s_lang_codes[k]); s_items[i].vals[k] = s_lang_codes[k]; }
    s_items[i].n = n < 63 ? n : 63;
}

/* touches, from the input thread */
static pthread_mutex_t s_tl = PTHREAD_MUTEX_INITIALIZER;
static struct { int what; float x, y; } s_tq[64];
static int s_tqn;
void tta_launcher_touch(int what, float x, float y)
{
    pthread_mutex_lock(&s_tl);
    if (s_tqn < 64) { s_tq[s_tqn].what = what; s_tq[s_tqn].x = x; s_tq[s_tqn].y = y; s_tqn++; }
    pthread_mutex_unlock(&s_tl);
}

/* the GLOS69 pack made ready, on a thread of its own */
static volatile int s_ub_state;   /* 0 idle, 1 running, 2 done, 3 failed */
static volatile double s_ub_frac;
static char s_ub_what[200], s_ub_err[300];
static void ub_progress(double f, const char *what) { s_ub_frac = f; snprintf(s_ub_what, sizeof s_ub_what, "%s", what ? what : ""); }
static void *ub_thread(void *a)
{
    (void)a;
    s_ub_state = tt_android_ultra_build(g_tta_dir, ub_progress, s_ub_err, sizeof s_ub_err) == 0 ? 2 : 3;
    return NULL;
}

static int exists(const char *rel)
{
    char p[700];
    struct stat st;
    snprintf(p, sizeof p, "%s/%s", g_tta_dir, rel);
    return stat(p, &st) == 0;
}

/* ---- the look ---- */
#define C_BG       0.067f, 0.071f, 0.082f
#define C_PANEL    0.094f, 0.098f, 0.114f
#define C_TEXT     0.93f, 0.93f, 0.95f
#define C_MUTED    0.58f, 0.60f, 0.65f
#define C_ACCENT   0.93f, 0.64f, 0.28f
#define C_OK       0.40f, 0.76f, 0.50f
#define C_WARN     0.90f, 0.66f, 0.30f
#define C_OFF      0.42f, 0.44f, 0.48f

typedef struct { float x0, y0, x1, y1; } Rect;
static int in_rect(Rect r, float x, float y) { return x >= r.x0 && x <= r.x1 && y >= r.y0 && y <= r.y1; }

static int is_toggle(const LItem *it) { return it->n == 2 && !strcmp(it->names[0], "Off") && !strcmp(it->names[1], "On"); }
static void text_r(const char *t, float xr, float y, float px, float r, float g, float b, float a) { tta_ui_text(t, xr - tta_ui_text_w(t, px), y, px, r, g, b, a); }
static void text_c(const char *t, float xc, float y, float px, float r, float g, float b, float a) { tta_ui_text(t, xc - tta_ui_text_w(t, px) * 0.5f, y, px, r, g, b, a); }
static void textb_c(const char *t, float xc, float y, float px, float r, float g, float b, float a) { tta_ui_textb(t, xc - tta_ui_text_wb(t, px) * 0.5f, y, px, r, g, b, a); }
static void hline(float x0, float x1, float y, float a) { tta_ui_box((x0 + x1) * 0.5f, y, (x1 - x0) * 0.5f, 0.5f, 0, 1, 1, 1, a); }
/* a status line: a dot, its name, its state on the right */
static void status_row(float x0, float x1, float y, float px, const char *name, const char *state, int good)
{
    float r = px * 0.18f;
    if (good > 0) tta_ui_box(x0 + r, y - px * 0.32f, r, r, r, C_OK, 1);
    else if (good == 0) tta_ui_box(x0 + r, y - px * 0.32f, r, r, r, C_WARN, 1);
    else tta_ui_ring(x0 + r, y - px * 0.32f, r, r, r, C_OFF, 1);
    tta_ui_text(name, x0 + r * 2 + px * 0.55f, y, px, C_TEXT, 1);
    text_r(state, x1, y, px, C_MUTED, 1);
}

#define NTAB 5
static int tab_of(int i) { int t = -1, k; for (k = 0; k <= i; k++) if (!s_items[k].key) t++; return t < 0 ? 0 : t; }
static const char *tab_name(int t) { int k, n = -1; for (k = 0; k < NI; k++) if (!s_items[k].key && ++n == t) return s_items[k].label; return ""; }

/* 1: Play */
int tt_android_launcher(void)
{
    int i, sel = -1, play = 0, w = 0, h = 0, pack = 0, need = 0, have_ui = 0, tab = 0;
    float scroll[NTAB] = { 0 }, drag_y = 0, down_x = 0, down_y = 0;
    int down = 0, dragging = 0;
    uint32_t prev_b = 0;
    Rect r_play = { 0 }, r_prep = { 0 }, r_tab[NTAB], r_list = { 0 };
    int row_item[64], nrow = 0;
    float row_y[64], row_h[64], ctl_x0 = 0;
    memset(r_tab, 0, sizeof r_tab);
    snprintf(s_ini, sizeof s_ini, "%s/twotowers_recomp.ini", g_tta_dir);
    {
        float sa = tt_android_screen_aspect();
        if (sa < 1.4f || sa > 3.5f) sa = 20.0f / 9.0f;
        snprintf(s_aspect_phone_name, sizeof s_aspect_phone_name, "Fit screen (%.2f:1)", sa);
        snprintf(s_aspect_phone_val, sizeof s_aspect_phone_val, "%.4f", sa);
    }
    lang_scan();
    for (i = 0; i < NI; i++) {
        int k;
        item_load(i);
        if (s_items[i].key) for (k = 0; k < (int)(sizeof s_hints / sizeof s_hints[0]); k++) if (!strcmp(s_hints[k].key, s_items[i].key)) s_items[i].hint = s_hints[k].hint;
    }
    g_tta_launcher = 1;
    while (!play) {
        float u, px, pad, sw, x0, x1, y, listh, total;
        uint32_t b, nb;
        if (!tta_ui_begin(&w, &h)) { usleep(100000); continue; }
        if (!tta_ui_image_ready()) tta_ui_image_set(tta_icon_rgba, TTA_ICON_W, TTA_ICON_W);
        u = fminf((float)h / 11.0f, tta_dpi() * 0.36f);
        px = u * 0.36f;
        pad = u * 0.55f;
        sw = fminf(fmaxf(w * 0.32f, u * 6.0f), u * 8.0f);
        {   /* (looked at once, and again when the pack has been made ready: it walks the pack's files) */
            static int seen_state = -1;
            if (seen_state != s_ub_state && s_ub_state != 1) {
                seen_state = s_ub_state;
                pack = tt_android_ultra_pack_there(g_tta_dir);
                need = pack && tt_android_ultra_needed(g_tta_dir);
                have_ui = exists("textures_ultra/index.bin");
            }
            if (s_ub_state == 1) need = 0;
        }

        /* ---- the side panel ---- */
        tta_ui_box(sw * 0.5f, h * 0.5f, sw * 0.5f, h * 0.5f + 4, 0, C_PANEL, 1);
        x0 = pad; x1 = sw - pad;
        {
            float is = u * 1.35f, ty;
            tta_ui_image(x0, pad, is, 1);
            ty = pad + is * 0.5f;
            tta_ui_textb("The Two Towers", x0 + is + u * 0.35f, ty - px * 0.15f, px * 1.25f, C_TEXT, 1);
            tta_ui_text("Recompiled", x0 + is + u * 0.35f, ty + px * 1.15f, px * 0.95f, C_MUTED, 1);
            y = pad + is + u * 0.55f;
        }
        {   /* Play */
            int playable = s_ub_state != 1;
            float bh = u * 1.1f;
            r_play.x0 = x0; r_play.x1 = x1; r_play.y0 = y; r_play.y1 = y + bh;
            if (playable) tta_ui_box((x0 + x1) * 0.5f, y + bh * 0.5f, (x1 - x0) * 0.5f, bh * 0.5f, u * 0.16f, C_ACCENT, 1);
            else tta_ui_box((x0 + x1) * 0.5f, y + bh * 0.5f, (x1 - x0) * 0.5f, bh * 0.5f, u * 0.16f, C_OFF, 0.5f);
            textb_c("Play", (x0 + x1) * 0.5f, y + bh * 0.5f + px * 0.42f, px * 1.25f, 0.09f, 0.08f, 0.07f, 1);
            y += bh + u * 0.75f;
        }
        /* what is there */
        tta_ui_textb("Status", x0, y, px * 0.8f, C_MUTED, 1);
        y += u * 0.62f;
        status_row(x0, x1, y, px * 0.92f, "Game data", "Ready", 1); y += u * 0.58f;
        status_row(x0, x1, y, px * 0.92f, "Menu textures", have_ui ? "Installed" : "Not installed", have_ui ? 1 : -1); y += u * 0.58f;
        r_prep.x1 = -1;
        if (s_ub_state == 1) {
            char t[32];
            float bw = x1 - x0, f = (float)s_ub_frac;
            snprintf(t, sizeof t, "%d%%", (int)(f * 100));
            status_row(x0, x1, y, px * 0.92f, "GLOS69 pack", t, 0); y += u * 0.38f;
            tta_ui_box(x0 + bw * 0.5f, y, bw * 0.5f, u * 0.05f, u * 0.05f, 1, 1, 1, 0.1f);
            if (f > 0.01f) tta_ui_box(x0 + bw * f * 0.5f, y, bw * f * 0.5f, u * 0.05f, u * 0.05f, C_ACCENT, 1);
            y += u * 0.45f;
            tta_ui_text(s_ub_what, x0, y, px * 0.75f, C_MUTED, 1);
        } else {
            const char *st = !pack ? "Not installed" : need ? "Needs setup" : "Ready";
            if (s_ub_state == 3) st = "Setup failed";
            status_row(x0, x1, y, px * 0.92f, "GLOS69 pack", st, !pack ? -1 : (need || s_ub_state == 3) ? 0 : 1); y += u * 0.45f;
            if (need && s_ub_state != 3) {
                float bh = u * 0.8f;
                r_prep.x0 = x0; r_prep.x1 = x1; r_prep.y0 = y; r_prep.y1 = y + bh;
                tta_ui_ring((x0 + x1) * 0.5f, y + bh * 0.5f, (x1 - x0) * 0.5f, bh * 0.5f, u * 0.14f, C_ACCENT, 1);
                textb_c("Set up GLOS69 pack", (x0 + x1) * 0.5f, y + bh * 0.5f + px * 0.33f, px * 0.92f, C_ACCENT, 1);
                y += bh + u * 0.4f;
                tta_ui_text("One time only. Takes a few minutes.", x0, y, px * 0.75f, C_MUTED, 1);
            } else if (s_ub_state == 3) {
                y += u * 0.2f;
                tta_ui_text(s_ub_err, x0, y, px * 0.72f, 0.92f, 0.45f, 0.4f, 1);
            }
        }
        tta_ui_text("Version " TT_ANDROID_VERSION, x0, h - pad, px * 0.75f, C_MUTED, 0.8f);

        /* ---- the tabs ---- */
        {
            float tx = sw + pad, th = u * 1.05f;
            int t;
            for (t = 0; t < NTAB; t++) {
                const char *nm = tab_name(t);
                float tw = tta_ui_text_wb(nm, px * 1.0f);
                r_tab[t].x0 = tx - u * 0.3f; r_tab[t].x1 = tx + tw + u * 0.3f; r_tab[t].y0 = 0; r_tab[t].y1 = th;
                tta_ui_textb(nm, tx, th * 0.5f + px * 0.4f + u * 0.1f, px, t == tab ? 0.93f : 0.58f, t == tab ? 0.93f : 0.60f, t == tab ? 0.95f : 0.65f, 1);
                if (t == tab) tta_ui_box(tx + tw * 0.5f, th - u * 0.03f, tw * 0.5f, u * 0.03f, u * 0.03f, C_ACCENT, 1);
                tx += tw + u * 0.85f;
            }
            hline(sw, (float)w, th, 0.08f);
            r_list.x0 = sw; r_list.x1 = (float)w; r_list.y0 = th + 1; r_list.y1 = (float)h;
        }

        /* ---- the rows of the tab ---- */
        {
            float lx0 = sw + pad, lx1 = w - pad, yy, sc;
            int t = -1;
            nrow = 0; total = 0;
            for (i = 0; i < NI && nrow < 64; i++) {
                if (!s_items[i].key) { t++; continue; }
                if (t != tab) continue;
                row_item[nrow] = i; row_h[nrow] = s_items[i].hint ? u * 1.22f : u * 0.95f;
                row_y[nrow] = total; total += row_h[nrow]; nrow++;
            }
            listh = r_list.y1 - r_list.y0 - u * 0.2f;
            if (scroll[tab] > total - listh) scroll[tab] = total - listh;
            if (scroll[tab] < 0) scroll[tab] = 0;
            sc = scroll[tab];
            ctl_x0 = lx1 - fminf(u * 4.6f, (lx1 - lx0) * 0.5f);
            for (i = 0; i < nrow; i++) {
                LItem *it = &s_items[row_item[i]];
                float ry = r_list.y0 + u * 0.1f + row_y[i] - sc, rhh = row_h[i], cy = ry + rhh * 0.5f;
                if (ry + rhh < r_list.y0 || ry > h) continue;
                if (row_item[i] == sel) tta_ui_box((lx0 + lx1) * 0.5f, cy, (lx1 - lx0) * 0.5f + u * 0.25f, rhh * 0.5f - 1, u * 0.12f, 1, 1, 1, 0.05f);
                if (it->hint) {
                    tta_ui_text(it->label, lx0, cy - px * 0.12f, px, C_TEXT, 1);
                    tta_ui_text(it->hint, lx0, cy + px * 1.0f, px * 0.78f, C_MUTED, 1);
                } else tta_ui_text(it->label, lx0, cy + px * 0.36f, px, C_TEXT, 1);
                if (is_toggle(it)) {
                    float tw = u * 0.95f, tht = u * 0.52f, on = (float)s_cur[row_item[i]], kx;
                    float tcx = lx1 - tw * 0.5f;
                    if (on > 0) tta_ui_box(tcx, cy, tw * 0.5f, tht * 0.5f, tht * 0.5f, C_ACCENT, 1);
                    else tta_ui_box(tcx, cy, tw * 0.5f, tht * 0.5f, tht * 0.5f, 1, 1, 1, 0.16f);
                    kx = on > 0 ? lx1 - tht * 0.5f : lx1 - tw + tht * 0.5f;
                    tta_ui_box(kx, cy, tht * 0.5f - u * 0.06f, tht * 0.5f - u * 0.06f, tht * 0.5f, 0.97f, 0.97f, 0.98f, 1);
                } else {
                    const char *v = it->names[s_cur[row_item[i]]] ? it->names[s_cur[row_item[i]]] : "";
                    float bh = u * 0.62f, cx = (ctl_x0 + lx1) * 0.5f;
                    tta_ui_box(cx, cy, (lx1 - ctl_x0) * 0.5f, bh * 0.5f, u * 0.12f, 1, 1, 1, 0.06f);
                    tta_ui_text("<", ctl_x0 + u * 0.25f, cy + px * 0.36f, px, C_MUTED, 1);
                    text_r(">", lx1 - u * 0.25f, cy + px * 0.36f, px, C_MUTED, 1);
                    text_c(v, cx, cy + px * 0.36f, px * 0.92f, C_TEXT, 1);
                }
                if (i + 1 < nrow) hline(lx0, lx1, ry + rhh, 0.06f);
            }
            if (total > listh) {   /* where the list is */
                float frac = sc / (total - listh), bh = listh * listh / total;
                tta_ui_box(w - u * 0.12f, r_list.y0 + u * 0.1f + (listh - bh) * frac + bh * 0.5f, u * 0.03f, bh * 0.5f, u * 0.03f, 1, 1, 1, 0.25f);
            }
            if (tab == NTAB - 1 || tab == 3) {
                yy = r_list.y0 + u * 0.1f + total - sc + u * 0.55f;
                if (yy < h - pad * 0.5f) tta_ui_text("More settings are in the game's F10 menu.", lx0, yy, px * 0.8f, C_MUTED, 1);
            }
        }
        tta_ui_end();

        /* touches */
        {
            int k, n;
            struct { int what; float x, y; } q[64];
            pthread_mutex_lock(&s_tl);
            n = s_tqn; memcpy(q, s_tq, sizeof q); s_tqn = 0;
            pthread_mutex_unlock(&s_tl);
            for (k = 0; k < n; k++) {
                float x = q[k].x, yq = q[k].y;
                if (q[k].what == 0) { down = 1; dragging = 0; down_x = x; down_y = yq; drag_y = yq; }
                else if (q[k].what == 1 && down) {
                    if (!dragging && fabsf(yq - down_y) > u * 0.3f && in_rect(r_list, down_x, down_y)) dragging = 1;
                    if (dragging) { scroll[tab] += drag_y - yq; drag_y = yq; }
                } else if (q[k].what == 2 && down) {
                    int t;
                    down = 0;
                    if (dragging) continue;
                    if (in_rect(r_play, down_x, down_y)) { if (s_ub_state != 1) play = 1; continue; }
                    if (r_prep.x1 > 0 && in_rect(r_prep, down_x, down_y) && s_ub_state == 0) {
                        pthread_t th; s_ub_state = 1; s_ub_frac = 0; s_ub_what[0] = 0;
                        pthread_create(&th, NULL, ub_thread, NULL); pthread_detach(th);
                        continue;
                    }
                    for (t = 0; t < NTAB; t++) if (in_rect(r_tab[t], down_x, down_y)) { tab = t; sel = -1; break; }
                    if (t < NTAB) continue;
                    if (in_rect(r_list, down_x, down_y)) {
                        float ly = down_y - r_list.y0 - u * 0.1f + scroll[tab];
                        int r;
                        for (r = 0; r < nrow; r++) if (ly >= row_y[r] && ly < row_y[r] + row_h[r]) {
                            int it = row_item[r];
                            sel = it;
                            if (!is_toggle(&s_items[it]) && down_x >= ctl_x0 && down_x < ctl_x0 + (w - pad - ctl_x0) * 0.4f) item_set(it, s_cur[it] - 1);
                            else item_set(it, s_cur[it] + 1);
                            break;
                        }
                    }
                } else if (q[k].what == 3) down = 0;
            }
        }
        /* a pad: up / down the rows, left / right the value, the shoulders the tabs, Start (or A on nothing) Play */
        b = tta_pad_buttons(); nb = b & ~prev_b; prev_b = b;
        if (nb & ((1u << SDL_CONTROLLER_BUTTON_START))) play = s_ub_state != 1;
        if (nb & (1u << SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) { tab = (tab + 1) % NTAB; sel = -1; }
        if (nb & (1u << SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) { tab = (tab + NTAB - 1) % NTAB; sel = -1; }
        if (nrow > 0 && (nb & ((1u << SDL_CONTROLLER_BUTTON_DPAD_DOWN) | (1u << SDL_CONTROLLER_BUTTON_DPAD_UP)))) {
            int r, cur = -1;
            for (r = 0; r < nrow; r++) if (row_item[r] == sel) cur = r;
            if (nb & (1u << SDL_CONTROLLER_BUTTON_DPAD_DOWN)) cur = cur < 0 ? 0 : (cur + 1) % nrow;
            else cur = cur < 0 ? nrow - 1 : (cur + nrow - 1) % nrow;
            sel = row_item[cur];
            listh = r_list.y1 - r_list.y0 - u * 0.2f;
            if (row_y[cur] < scroll[tab]) scroll[tab] = row_y[cur];
            if (row_y[cur] + row_h[cur] > scroll[tab] + listh) scroll[tab] = row_y[cur] + row_h[cur] - listh;
        }
        if (sel >= 0 && (nb & (1u << SDL_CONTROLLER_BUTTON_DPAD_RIGHT))) item_set(sel, s_cur[sel] + 1);
        if (sel >= 0 && (nb & (1u << SDL_CONTROLLER_BUTTON_DPAD_LEFT))) item_set(sel, s_cur[sel] - 1);
        if (nb & (1u << SDL_CONTROLLER_BUTTON_A)) { if (sel >= 0) item_set(sel, s_cur[sel] + 1); else play = s_ub_state != 1; }
        (void)tab_of;
        usleep(16000);
    }
    g_tta_launcher = 0;
    tta_ui_done();
    {   /* the settings that are the app's own, for the game: as its environment */
        char v[64];
        GetPrivateProfileStringA("Android", "ultra_maxsize", "1024", v, sizeof v, s_ini);
        if (!getenv("RECOMP_ULTRA_MAXSIZE")) setenv("RECOMP_ULTRA_MAXSIZE", v, 1);
        GetPrivateProfileStringA("Android", "half_precision", "1", v, sizeof v, s_ini);
        if (!getenv("RECOMP_GL_FP16")) setenv("RECOMP_GL_FP16", v[0] == '0' ? "0" : "1", 1);
    }
    return 1;
}

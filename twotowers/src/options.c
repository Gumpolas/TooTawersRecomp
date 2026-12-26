/* options.c -- the Options menu's own pages: General (the game's), Display
 * and Controls (the F10 settings), chosen first on a page of their own.
 *
 * The Options screen (front-end screen 5, and the pause screen's Options)
 * runs a loop of its own (0x0007AAF0) that draws its page with 0x0007A4D0:
 * the background (element 0x4338B8), the rows' names (font 1, the chosen one
 * 0xFF77EAF8, the others 0xFF9C978C), the values (font 1, three columns at x
 * 191, 309, 435), the markers (two layers each, 64x64: the set value's
 * flower, or on the chosen row the ring -- textures background+0xA0/+0x80
 * and +0x60/+0x40) and the volume sliders (402x32 bars, a marker on them).
 * Our pages are drawn with copies of those elements in place of the game's
 * (the wrapper of 0x0007A4D0, twotowers_manual.c), and while one is up the
 * game's page sees a controller at rest (tt_opt_filter): the presses are
 * ours. The mouse pointer (menus.c) works on them as on the game's: it
 * presses the d-pad and A for us.
 */
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* (C3c) the TT_... switches through tt_getenv's cache (tt_env.h); TT_ENV_OLDC3C=1: the CRT's getenv every time */
const char *tt_getenv(const char *name); int tt_env_old_c3c(void);
#define getenv(n) (tt_env_old_c3c() ? (getenv)(n) : tt_getenv(n))

extern ptrdiff_t xbox_GetMemoryOffset(void);
#define G8(a)  (*(volatile uint8_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
#define G16(a) (*(volatile uint16_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
#define G32(a) (*(volatile uint32_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
extern void tt_dbg(const char *fmt, ...);
extern const char *tt_mode_text(const char *english, const char *spanish);
extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args);
extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
extern int xbox_GfxItemCount(int id);
extern int xbox_GfxIndex(int id);
extern void xbox_GfxSetIndex(int id, int v);

/* gfx_menu.h order */
enum { GFX_FPS, GFX_FULLSCREEN, GFX_ASPECT, GFX_SCALE, GFX_ANISO, GFX_MIPS, GFX_AA,
       GFX_VSYNC, GFX_STRETCH, GFX_VP, GFX_BRIGHT, GFX_SHARP, GFX_COLOR,
       GFX_PROMPTS, GFX_HUDPOS, GFX_MENUFILL, GFX_MOVIEFILL, GFX_MOUSE, GFX_MOUSE_SENS, GFX_CURSOR_SIZE,
       GFX_MOUSE_AIM, GFX_MOUSE_INVERT, GFX_SPRINT, GFX_MOUSE_STEER, GFX_WINSIZE, GFX_ULTRA, GFX_ULTRA_TEXT, GFX_ULTRA_CUSTOM, GFX_WIDE_SCENES,
       GFX_FS_RES, GFX_E3HUD, GFX_E3PICKUPS, GFX_LOOK, GFX_LOOKSTR };
extern const char *xbox_GfxItemName(int id, int v);

/* the game's Options page elements we copy */
#define EL_SIZE   0xDCu
#define T_BG      0x4338B8u
#define T_LABEL   0x434FECu
#define T_VALUE   0x435514u
#define T_MARK1   0x433EBCu
#define T_MARK2   0x433F98u
#define T_BAR     0x433B4Cu
#define T_HELPI   0x435DACu
#define T_HELPT   0x435E88u
#define COL_ON    0xFF77EAF8u
#define COL_OFF   0xFF9C978Cu

enum { PG_HUB, PG_GENERAL, PG_DISPLAY, PG_CONTROLS, PG_COOP, PG_COOPMENU, PG_P2CTL, PG_GAME, PG_ONLINE };
enum { K_COLS, K_CYCLE, K_SLIDER, K_BIND, K_RESET, K_DEV, K_BIND2, K_RESET2, K_PAGE, K_VSHERO, K_NET, K_ONLINEPG };   /* (K_BIND: gfx is the action, input_bind.h; K_DEV: gfx is the player, 0-1; K_BIND2 / K_RESET2: player 2's controller; K_PAGE: A opens player 2's controls; K_VSHERO: a Versus hero, the arena or the rounds) */
typedef struct {
    const char *label;
    int gfx, kind;
    const char *names[24];    /* short names for the choices (columns, cycling) */
} Row;
static const Row s_display[] = {
    { "Frame Rate:", GFX_FPS, K_CYCLE, { "30", "60", "75", "90", "100", "120", "144", "165", "200", "240", "300", "Unlocked" } },   /* (2.0.4) the F10 panel's list, one setting: the 3 columns were its first 3 (Unlocked set 75) */
    { "Display Mode:", GFX_FULLSCREEN, K_COLS, { "Window", "Borderless", "Exclusive" } },
    { "Full Screen Res:", GFX_FS_RES, K_CYCLE, { 0 } },   /* (the monitor's own: their names from the settings) */
    { "Window Size:", GFX_WINSIZE, K_CYCLE, { "Automatic", "1280x720", "1280x960", "1600x900", "1920x1080", "1920x1200",
                                              "2560x1080", "2560x1440", "3440x1440", "3840x2160", "5120x1440" } },
    { "Aspect Ratio:", GFX_ASPECT, K_CYCLE, { "4:3", "16:9", "16:10", "21:9", "32:9", "Custom" } },
    { "Resolution:", GFX_SCALE, K_CYCLE, { "1x", "2x", "3x", "4x", "2160p", "5x", "6x", "7x", "8x", "9x", "10x", "11x", "12x" } },
    { "Anisotropic:", GFX_ANISO, K_SLIDER, { 0 } },
    { "Mipmaps:", GFX_MIPS, K_COLS, { "Off", "On" } },
    { "Hi-Res Menu Text:", GFX_ULTRA_TEXT, K_COLS, { "Off", "On" } },   /* (2.0.4) the three texture settings */
    { "Ultra (GLOS69):", GFX_ULTRA, K_COLS, { "Off", "On" } },
    { "Ultra (Custom):", GFX_ULTRA_CUSTOM, K_COLS, { "Off", "On" } },
    { "Wide Cutscenes:", GFX_WIDE_SCENES, K_COLS, { "Off", "On" } },
    { "Anti-aliasing:", GFX_AA, K_CYCLE, { "Off", "FXAA", "MSAA 2x", "MSAA 4x", "MSAA 8x", "MSAA 4x+FXAA", "MSAA 8x+FXAA" } },
    { "VSync:", GFX_VSYNC, K_COLS, { "Off", "On" } },
    { "Picture:", GFX_STRETCH, K_COLS, { "Keep Shape", "Stretch" } },
    { "Vertex Programs:", GFX_VP, K_COLS, { "CPU", "GPU" } },
    { "Brightness:", GFX_BRIGHT, K_SLIDER, { 0 } },
    { "Sharpening:", GFX_SHARP, K_SLIDER, { 0 } },
    { "Colour:", GFX_COLOR, K_COLS, { "Original", "Vivid", "Muted" } },
    { "Colour Grading:", GFX_LOOK, K_CYCLE, { "None", "Cinema", "Rich", "Shadow" } },   /* (2.0.4) under Colour, as in the F10 panel */
    { "Grading Amount:", GFX_LOOKSTR, K_CYCLE, { "25%", "50%", "75%", "Full" } },
    { "HUD Widescreen:", GFX_HUDPOS, K_COLS, { "Edges", "Centred" } },
    { "Menus:", GFX_MENUFILL, K_COLS, { "Fill", "Original" } },
    { "Movies:", GFX_MOVIEFILL, K_COLS, { "As Made", "Fill" } },
};
static const Row s_controls[] = {
    { "Button Prompts:", GFX_PROMPTS, K_CYCLE, { "Automatic", "Xbox", "Xbox One", "PlayStation", "Keyboard" } },
    { "Mouse Pointer:", GFX_MOUSE, K_COLS, { "On", "Off" } },
    { "Sensitivity:", GFX_MOUSE_SENS, K_SLIDER, { 0 } },
    { "Pointer Size:", GFX_CURSOR_SIZE, K_SLIDER, { 0 } },
    { "Mouse Aiming:", GFX_MOUSE_AIM, K_COLS, { "On", "Off" } },
    { "Invert Aiming:", GFX_MOUSE_INVERT, K_CYCLE, { "Off", "Up/Down", "Left/Right", "Both" } },
    { "Mouse Steering:", GFX_MOUSE_STEER, K_COLS, { "Off", "On" } },
};
/* the key bindings, after the settings on the Controls page (input_bind.h's
 * actions, in its order) */
#define BIND_N_ 25
static const char *const s_bind_label[BIND_N_] = {
    "A Button:", "B Button:", "X Button:", "Y Button:", "Black Button:", "White Button:",
    "Left Trigger:", "Right Trigger:", "Start:", "Back:", "D-pad Up:", "D-pad Down:", "D-pad Left:", "D-pad Right:",
    "L Stick Click:", "R Stick Click:", "Move Forward:", "Move Back:", "Move Left:", "Move Right:",
    "Look Up:", "Look Down:", "Look Left:", "Look Right:", "Walk:"
};
extern int  xbox_BindPad(int action);
extern int  xbox_BindIsButton(int action);
extern const char *xbox_BindPadName(int src);
extern void xbox_BindFormatKeys(int action, char *out, int n);
extern void xbox_BindAssignKey(int action, int vk);
extern void xbox_BindClearKeys(int action);
extern void xbox_BindAssignPad(int action, int src);
extern void xbox_BindResetAll(void);
extern const char *xbox_BindKeyName(int vk);
extern int  xbox_InputKeyDown(int vk);
extern volatile LONG xbox_fb_wheel;
#define BIND_PAD_N_ 17
static Row s_ctl_all[8 + BIND_N_ + 1];
/* player 2's controller (co-op): its own buttons (input_bind.c's second table, "p2pad_<action>" in [Controls]), which
 * controller it is, and a line showing what each connected controller presses now */
extern int  xbox_BindPad2(int action);
extern void xbox_BindAssignPad2(int action, int src);
extern void xbox_BindResetPad2(void);
extern int  xbox_BindPadP(int player, int action);   /* (2.1) players 2-4's controllers */
extern void xbox_BindAssignPadP(int player, int action, int src);
extern void xbox_BindResetPadP(int player);
extern int  xbox_InputPadCount(void);
extern void xbox_InputPadName(int k, char *out, int n);
extern int  xbox_InputPadPeek(int k, unsigned short *buttons, unsigned char *lt, unsigned char *rt, short *lx, short *ly, short *rx, short *ry);
extern int  xbox_InputPlayerPadIndex(int port);
#define P2BTN_N 16   /* the button actions, A to the right stick's click */
static Row s_p2ctl[P2BTN_N + 1];
static int s_np2ctl, s_ret_page = PG_COOP, s_ret_sel;
static int s_ctl_player = 2;   /* (2.1) whose controls the controls page shows: player 2, 3 or 4 (the K_PAGE row's gfx; 0 is 2) */

/* the co-op settings (the Co-op Options page), kept in the ini's [Coop]; the co-op code
 * (twotowers_manual.c) reads them with tt_coop_setting. Testing: TT_COOP_DIFFICULTY,
 * TT_COOP_ICONS, TT_COOP_ZOOMSET set one for the run (the ini is not changed). */
#define GFX_COOP 1000
enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N };   /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */   /* (CO_IMP: the solo game's Impossible, 1.9.7) */
static const char *const s_coop_key[CO_N] = { "difficulty", "player_icons", "camera_zoom", "p2_teleport", "p2_bot", "double_pickups", "impossible", "players", "replace_companions", "p3_bot", "p4_bot" };
static const char *const s_coop_env[CO_N] = { "TT_COOP_DIFFICULTY", "TT_COOP_ICONS", "TT_COOP_ZOOMSET", "TT_COOP_TELEPORT", "TT_COOP_P2BOT", "TT_COOP_PICKUPS", "TT_IMPOSSIBLE", "TT_COOP_PLAYERSSET", "TT_COOP_REPLACESET", "TT_COOP_P3BOTSET", "TT_COOP_P4BOTSET" };
static const int s_coop_cnt[CO_N] = { 4, 2, 3, 2, 2, 2, 2, 3, 2, 3, 3 }, s_coop_def[CO_N] = { 1, 1, 1, 1, 0, 1, 0, 0, 1, 2, 2 };
static int s_coop_v[CO_N] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
static const Row s_coop[] = {
    { "Players:", GFX_COOP + CO_PLAYERS, K_COLS, { "2", "3", "4" } },   /* (2.1) players 3 and 4 (twotowers_manual.c, coopslot.h) */
    { "Difficulty:", GFX_COOP + CO_DIFF, K_CYCLE, { "Easy", "Normal", "Expert", "Impossible" } },
    { "Player Icons:", GFX_COOP + CO_ICONS, K_COLS, { "Off", "On" } },
    { "Camera Zoom:", GFX_COOP + CO_ZOOM, K_COLS, { "Off", "Normal", "Wide" } },
    { "P2 Device:", 1, K_DEV, { 0 } },   /* (1.9.6's device choice, in place of 1.9.4's P2 Controller) */
    { "P2 Bot:", GFX_COOP + CO_BOT, K_COLS, { "Off", "On" } },   /* (When Idle and Always gone: idle cut in on a controller, a playtest) player 2 played by the co-op code (twotowers_manual.c coop_p2bot): (was: when his controller is idle, any input hands it over for 3 s), or always */
    { "P2 Controls", 2, K_PAGE, { 0 } },   /* player 2's own buttons (A: the page) */
    { "P3 Device:", 2, K_DEV, { 0 } },   /* (2.1) players 3 and 4's, as Co-op Options has them (the rows scroll) */
    { "P3 Bot:", GFX_COOP + CO_P3BOT, K_COLS, { "Off", "On", "Auto" } },
    { "P3 Controls", 3, K_PAGE, { 0 } },
    { "P4 Device:", 3, K_DEV, { 0 } },
    { "P4 Bot:", GFX_COOP + CO_P4BOT, K_COLS, { "Off", "On", "Auto" } },
    { "P4 Controls", 4, K_PAGE, { 0 } },
};
/* (1.9.6) Options > Co-op Options: the co-op settings, the pickups, each player's device and player 2's controls. The
 * Co-op menu (above) has seven of them, clear of its Help prompt */
static const Row s_coop_page[] = {
    { "Players:", GFX_COOP + CO_PLAYERS, K_COLS, { "2", "3", "4" } },   /* (2.1) */
    { "Difficulty:", GFX_COOP + CO_DIFF, K_CYCLE, { "Easy", "Normal", "Expert", "Impossible" } },
    { "Player Icons:", GFX_COOP + CO_ICONS, K_COLS, { "Off", "On" } },
    { "Camera Zoom:", GFX_COOP + CO_ZOOM, K_COLS, { "Off", "Normal", "Wide" } },
    { "P2, P3, P4 Teleport:", GFX_COOP + CO_TELE, K_COLS, { "Off", "On" } },
    { "P2 Bot:", GFX_COOP + CO_BOT, K_COLS, { "Off", "On" } },
    { "P3 Bot:", GFX_COOP + CO_P3BOT, K_COLS, { "Off", "On", "Auto" } },   /* (2.1) Auto: the bot plays him while he has no controller of his own */
    { "P4 Bot:", GFX_COOP + CO_P4BOT, K_COLS, { "Off", "On", "Auto" } },
    { "Replace Companions:", GFX_COOP + CO_REPLACE, K_COLS, { "Off", "On" } },   /* (2.1) a player's hero takes the place of the level's companion of that hero (twotowers_manual.c coop_replace_allies) */
    { "Pickups:", GFX_COOP + CO_PICK, K_COLS, { "Normal", "Double" } },   /* Double: a health or ammo pickup can be taken twice (twotowers_manual.c, sub_0008FC60) */
    { "P1 Device:", 0, K_DEV, { 0 } },
    { "P2 Device:", 1, K_DEV, { 0 } },
    { "P3 Device:", 2, K_DEV, { 0 } },   /* (2.1) */
    { "P4 Device:", 3, K_DEV, { 0 } },
    { "P2 Controls", 2, K_PAGE, { 0 } },
    { "P3 Controls", 3, K_PAGE, { 0 } },   /* (2.1) */
    { "P4 Controls", 4, K_PAGE, { 0 } },
};
/* (2.1) Online Options (the Online menu's last row; the co-op settings' own page for online play, kept apart from Co-op
 * Options'): what the host's game uses (its difficulty is the Online menu's), this machine's controls -- no bots, no
 * teleport, no graphics. Each player's device: the controller or the keys that play at this machine */
static const Row s_online_page[] = {
    { "Player Icons:", GFX_COOP + CO_ICONS, K_COLS, { "Off", "On" } },
    { "Camera Zoom:", GFX_COOP + CO_ZOOM, K_COLS, { "Off", "Normal", "Wide" } },
    { "Replace Companions:", GFX_COOP + CO_REPLACE, K_COLS, { "Off", "On" } },
    { "Pickups:", GFX_COOP + CO_PICK, K_COLS, { "Normal", "Double" } },
    { "P1 Device:", 0, K_DEV, { 0 } },
    { "P2 Device:", 1, K_DEV, { 0 } },
    { "P3 Device:", 2, K_DEV, { 0 } },
    { "P4 Device:", 3, K_DEV, { 0 } },
    { "Button Prompts:", GFX_PROMPTS, K_CYCLE, { "Automatic", "Xbox", "Xbox One", "PlayStation", "Keyboard" } },
    { "Mouse Aiming:", GFX_MOUSE_AIM, K_COLS, { "On", "Off" } },
    { "Invert Aiming:", GFX_MOUSE_INVERT, K_CYCLE, { "Off", "Up/Down", "Left/Right", "Both" } },
    { "Sensitivity:", GFX_MOUSE_SENS, K_SLIDER, { 0 } },
    { "P2 Controls", 0, K_PAGE, { 0 } },
};
static void coop_ini(char *p, int n)
{
    char *sl;
    GetModuleFileNameA(NULL, p, (DWORD)n);
    sl = strrchr(p, '\\'); if (!sl) sl = strrchr(p, '/');
    if (sl) *sl = 0;
#if defined(_WIN32)
    strncat(p, "\\twotowers_recomp.ini", (size_t)n - strlen(p) - 1);
#else
    strncat(p, "/twotowers_recomp.ini", (size_t)n - strlen(p) - 1);   /* (1.9.6: Linux, macOS -- the settings were not read) */
#endif
}
int tt_vs_cq_party(void);
const char *tt_coop_setting_env(int i) { return i >= 0 && i < CO_N ? s_coop_env[i] : "TT_UNUSED"; }   /* (2.1, online: the host's settings for every machine) */
int tt_coop_setting(int i)
{
    if (i < 0 || i >= CO_N) return 0;
    if (i == 1 && tt_vs_cq_party() && !getenv("TT_VS_CQOLDHUD")) return 0;
    if (s_coop_v[i] < 0) {
        char ini[MAX_PATH];
        const char *e = getenv(s_coop_env[i]);
        int v;
        coop_ini(ini, sizeof ini);
        v = e ? atoi(e) : (int)GetPrivateProfileIntA("Coop", s_coop_key[i], s_coop_def[i], ini);
        if (i == CO_BOT && v > 1) v = 1;   /* (an ini's old Always, 2: On) */
        s_coop_v[i] = v < 0 || v >= s_coop_cnt[i] ? s_coop_def[i] : v;
    }
    return s_coop_v[i];
}
static void coop_set(int i, int v);
void tt_coop_setting_set(int i, int v) { coop_set(i, v); }
static void coop_set(int i, int v)
{
    char ini[MAX_PATH], t[8];
    if (i < 0 || i >= CO_N || v < 0 || v >= s_coop_cnt[i]) return;
    s_coop_v[i] = v;
    if (getenv(s_coop_env[i])) return;
    coop_ini(ini, sizeof ini);
    snprintf(t, sizeof t, "%d", v);
    WritePrivateProfileStringA("Coop", s_coop_key[i], t, ini);
    tt_dbg("[OPTIONS] co-op %s = %d\n", s_coop_key[i], v);
}
/* a row's value: the F10 settings, or ours */
static int opt_count(int id) { return id >= GFX_COOP ? s_coop_cnt[id - GFX_COOP] : xbox_GfxItemCount(id); }
/* (2.0.4) the Sensitivity knob dragged by the mouse: shown at once, set on letting go -- set as it moved, the pointer's own speed
 * changed under the hand (and at Normal it goes back to the system pointer's place): the knob stuck or jumped (a playtest) */
static int s_sens_drag = -1;
static int opt_get(int id) { if (id == GFX_MOUSE_SENS && s_sens_drag >= 0) return s_sens_drag; return id >= GFX_COOP ? tt_coop_setting(id - GFX_COOP) : xbox_GfxIndex(id); }
static void opt_set(int id, int v) { if (id >= GFX_COOP) coop_set(id - GFX_COOP, v); else xbox_GfxSetIndex(id, v); }

/* (1.9.6) each co-op player's device (src/input/xinput_device.c): -1 automatic, 0 the keyboard and mouse, n the n-th
 * controller connected; kept in [Coop] p1_device / p2_device. In a co-op game with a human player 2 (the P2 Bot off)
 * the input runs as two players: automatic with one controller gives player 1 the keyboard and mouse and player 2
 * the controller; with two, one each. Player 2's hero reads input port 1 (twotowers_manual.c, coop_pad2) */
extern volatile int xbox_input_two_players;
extern int tt_coop_active(void);
extern volatile int xbox_input_dev_choice[4]; extern volatile int xbox_input_players;
extern int xbox_InputDeviceCount(void);
extern void xbox_InputDeviceName(int i, char *out, int n);
extern int xbox_InputPlayerDevice(int port);
extern int xbox_InputKeyboardPort(void);
static void coop_devices_load(void)
{
    static int done;
    char ini[MAX_PATH];
    if (done) return;
    done = 1;
    coop_ini(ini, sizeof ini);
    xbox_input_dev_choice[0] = (int)GetPrivateProfileIntA("Coop", "p1_device", -1, ini);
    xbox_input_dev_choice[1] = (int)GetPrivateProfileIntA("Coop", "p2_device", -1, ini);
    if (xbox_input_dev_choice[0] < -1) xbox_input_dev_choice[0] = -1;
    if (xbox_input_dev_choice[1] < -1) xbox_input_dev_choice[1] = -1;
    if (xbox_input_dev_choice[0] == 0 && xbox_input_dev_choice[1] == 0) xbox_input_dev_choice[1] = -1;
    xbox_input_dev_choice[2] = (int)GetPrivateProfileIntA("Coop", "p3_device", -1, ini);   /* (2.1) */
    xbox_input_dev_choice[3] = (int)GetPrivateProfileIntA("Coop", "p4_device", -1, ini);
    if (xbox_input_dev_choice[2] < -1) xbox_input_dev_choice[2] = -1;
    if (xbox_input_dev_choice[3] < -1) xbox_input_dev_choice[3] = -1;
}
static void coop_devices_save(void)
{
    char ini[MAX_PATH], v[16];
    coop_ini(ini, sizeof ini);
    snprintf(v, sizeof v, "%d", xbox_input_dev_choice[0]); WritePrivateProfileStringA("Coop", "p1_device", v, ini);
    snprintf(v, sizeof v, "%d", xbox_input_dev_choice[1]); WritePrivateProfileStringA("Coop", "p2_device", v, ini);
    snprintf(v, sizeof v, "%d", xbox_input_dev_choice[2]); WritePrivateProfileStringA("Coop", "p3_device", v, ini);
    snprintf(v, sizeof v, "%d", xbox_input_dev_choice[3]); WritePrivateProfileStringA("Coop", "p4_device", v, ini);
    tt_dbg("[OPTIONS] co-op devices: player 1 %d, player 2 %d\n", xbox_input_dev_choice[0], xbox_input_dev_choice[1]);
}
/* each frame (twotowers_manual.c, the controller read): two players' input while a co-op game wants a human player 2 */
void tt_coop_input_sync(void)
{
    int two; extern int tt_vs_cpu(int pl); extern volatile int tt_vs_menu_on;
    coop_devices_load();
    { extern int tt_coop_nplayers(void); int np = tt_coop_active() ? tt_coop_nplayers() : 2; xbox_input_players = np;   /* (2.1) three or four players: each his own device */
      two = tt_coop_active() && (!tt_coop_setting(CO_BOT) || np > 2) && !getenv("TT_COOP_PAD2SCRIPT"); }   /* (P2 Bot Off: a person plays player 2) */
    if (tt_vs_menu_on && tt_coop_active()) two = !tt_vs_cpu(1) && !getenv("TT_COOP_PAD2SCRIPT");   /* (v2, Versus: the menu's P2 Control -- the CPU's side needs no device; every device player 1's) */
    { extern int tt_net_on(void); if (tt_net_on()) { xbox_input_players = 1; two = 0; } }   /* (2.1, online: one player at each machine -- his pad and keys are player 1's port here, net.c sends them) */
    if (two != xbox_input_two_players) {
        xbox_input_two_players = two;
        tt_dbg("[COOPDEV] input as %s (devices: player 1 %d, player 2 %d)\n", two ? "two players" : "one player", xbox_input_dev_choice[0], xbox_input_dev_choice[1]);
    }
    if (two && getenv("TT_COOP_P1GUARD")) {   /* (2.0.1: off, as in 2.0.0 -- the devices as chosen) */   /* (2.0.1) player 1 left with no device (the others' choices took them all, a saved setup):
        * the keyboard back to him -- or no one could answer the menus or the pause */
        extern int xbox_InputPlayerHasDevice(int port); static DWORD lt;
        if (GetTickCount() - lt > 1000u) { int q; lt = GetTickCount();
            if (xbox_input_dev_choice[0] < 0 && !xbox_InputPlayerHasDevice(0))
                for (q = 1; q < 4; q++) if (xbox_input_dev_choice[q] == 0) { xbox_input_dev_choice[q] = -1; coop_devices_save();
                    tt_dbg("[COOPDEV] player 1 had no device: the keyboard back to him (player %d's choice now Auto)\n", q + 1); break; } }
    }
}
/* a player's device in words: what is chosen, and (automatic) what that is now */
static void dev_text(int pl, char *out, int n)
{
    int c = xbox_input_dev_choice[pl], now = xbox_InputPlayerDevice(pl);
    char nm[80];
    if (c < 0) {
        if (!xbox_input_two_players) snprintf(out, n, "Automatic");   /* (outside a co-op game every device is player 1's) */
        else if (now > 0) { xbox_InputDeviceName(now - 1, nm, sizeof nm); snprintf(out, n, "Automatic ({1})\x01%s", nm); }
        else snprintf(out, n, pl == xbox_InputKeyboardPort() ? "Automatic (Keyboard & Mouse)" : "Automatic (none connected)");
    } else if (c == 0) snprintf(out, n, "Keyboard & Mouse");
    else if (c > xbox_InputDeviceCount()) snprintf(out, n, "Controller %d (not connected)", c);
    else { xbox_InputDeviceName(c - 1, nm, sizeof nm); snprintf(out, n, "%d: {1}\x01%s", c, nm); }
}
/* the choices go round: automatic, the keyboard and mouse, each controller connected (not the other player's) */
/* (2.0.1) would player pl taking device v leave player 1 with none? (a playtest: players 2 to 4 given the keyboard and both
 * controllers, player 1 had nothing -- the menus and the pause would not answer). Player 1's own explicit device is never
 * taken; on Auto he has the keyboard when no one else chose it, else a controller no one else chose */
static int p1_left_without(int pl, int v)
{
    int ch[4], q, conn = xbox_InputDeviceCount(), used = 0, kb_taken = 0;
    for (q = 0; q < 4; q++) ch[q] = xbox_input_dev_choice[q];
    ch[pl] = v;
    if (ch[0] == 0) return v == 0;                 /* (his keyboard: not another's) */
    if (ch[0] > 0) return 0;                       /* (his controller: the duplicate check keeps it his) */
    for (q = 1; q < 4 && q < xbox_input_players; q++) { if (ch[q] == 0) kb_taken = 1; else if (ch[q] > 0 && ch[q] <= conn) used++; }
    return kb_taken && conn - used <= 0;
}
static void dev_change(int pl, int d)
{
    int vals[12], nv = 0, i, k, cur = xbox_input_dev_choice[pl], hi = xbox_InputDeviceCount();
    if (hi < 1) hi = 1;   /* (a controller can be chosen ahead of plugging it in) */
    if (hi > 8) hi = 8;
    vals[nv++] = -1;
    vals[nv++] = 0;
    for (k = 1; k <= hi; k++) vals[nv++] = k;
    if (cur > hi && nv < 12) vals[nv++] = cur;   /* (one chosen, unplugged since) */
    for (i = 0; i < nv && vals[i] != cur; i++) ;
    if (i == nv) i = 0;
    i = (i + d + nv) % nv;
    { int tries, q, taken;   /* (not another player's controller; 2.1: any of the four) */
      for (tries = 0; tries < nv; tries++) { taken = 0; for (q = 0; q < 4; q++) if (q != pl && vals[i] > 0 && vals[i] == xbox_input_dev_choice[q]) taken = 1;
          if (!taken && pl != 0 && getenv("TT_COOP_P1GUARD") && p1_left_without(pl, vals[i])) taken = 1;   /* (2.0.1) never player 1's device, nor the last one he could have */
          if (!taken) break; i = (i + d + nv) % nv; } }
    xbox_input_dev_choice[pl] = vals[i];
    if (vals[i] == 0) { int q; for (q = 0; q < 4; q++) if (q != pl && xbox_input_dev_choice[q] == 0) xbox_input_dev_choice[q] = -1; }   /* (the keyboard is one player's) */
    coop_devices_save();
}

static const char *s_hub[4] = { "General Options", "Display Options", "Controls", "Co-op Options" };   /* (1.9.7: Gameplay Options gone -- Impossible is on General Options' Difficulty and the New Game's) */
/* Co-op Options: on the front end's Options, and the pause menu's only in a co-op game */
extern int tt_coop_active(void);
/* (2.1) online (connected, or in an online game): General Options, Controls and Online Options -- no Display Options (each
 * machine's own, set before), no Co-op Options (bots, teleport: not online's) */
static const char *s_hub_net[3] = { "General Options", "Controls", "Online Options" };
static int hub_net(void) { extern int tt_net_on(void); return tt_net_on(); }
static int hub_n(void) { extern int tt_athelas(void); uint32_t fe = G32(0x4AD050u); if (hub_net() || tt_athelas()) return 3; /* (the Athelas edition: no co-op) */ return fe == 6 || fe == 8 ? (tt_coop_active() ? 4 : 3) : 4; }
static int hub_page(int i) { if (hub_net()) return i == 0 ? PG_GENERAL : i == 1 ? PG_CONTROLS : PG_ONLINE; return i == 0 ? PG_GENERAL : i == 1 ? PG_DISPLAY : i == 2 ? PG_CONTROLS : PG_COOP; }
static int s_online_hub;   /* (Online Options opened from the hub: Back goes there) */
static const char *hub_label(int i) { return hub_net() ? s_hub_net[i < 3 ? i : 2] : s_hub[i]; }
/* (1.9.7) Options > Gameplay Options: Impossible (the solo game's difficulty past Expert: any enemy's second blow fells
 * you; chosen on the New Game's difficulty screen too, right of Expert) */
static const Row s_game_page[] = {
    { "Impossible:", GFX_COOP + CO_IMP, K_COLS, { "Off", "On" } },
};
#define NROWS(a) ((int)(sizeof a / sizeof a[0]))
static int s_nctl;

static int s_page = PG_HUB, s_sel, s_hub_sel, s_top;
static int s_on_back;          /* (1.9.8) the Back leaf (bottom left) is the one chosen */
static uint32_t s_opt_obj;
static volatile int s_leave_pending, s_mouse_down; static volatile DWORD s_quiet_until, s_leave_t;     /* the Options screen's object (its draw's this) */
static void draw_back(void); static void back_activate(void); static int back_y(void); static int back_here(void);
static volatile uint32_t s_fe_before = 4;   /* the last screen before Options (5, both the main menu's and the pause's): tt_opt_filter */
/* the Co-op menu (menus.c: the main menu's Co-op opens the Options screen on this page): New Game and Load Game at the
 * top right, the co-op settings below. New / Load: the page leaves (B for the game) and menus.c, under a black cover,
 * presses that item of the main menu with co-op kept on (New Game: then the difficulty screen with the co-op
 * Difficulty as the game's). B: back to the main menu, co-op off */
volatile int tt_coop_screen_req, tt_coop_menu_go;
static int s_exit_frames; static void opt_leave(void);
static const char *const s_cm_top[2] = { "New Game", "Load Game" };
/* (1.9.7) the Versus menu (menus.c: the main menu's Versus opens Options on it): Start at the top right, then each
 * player's hero and the arena. Start goes as the Co-op menu's New Game (tt_coop_menu_go 1: the main menu's New Game
 * pressed under a cover, the difficulty confirmed); the new game then becomes the match (twotowers_manual.c,
 * sub_000D1C10: the arena's level, player 1's hero, player 2's). B: back to the main menu */
volatile int tt_vs_menu_on, tt_vs_screen_req, tt_vs_start_pending;
volatile int tt_sv_menu_on;   /* (B22) the menu screen opened from the main menu's Survival: Survival only */
static int vs_b22(void) { const char *e; return !getenv("TT_VS_OLD19") && !((e = getenv("TT_VS_OLD22")) && atoi(e) == 1) && !((e = getenv("TT_VS_OLD21")) && atoi(e) == 1) && !((e = getenv("TT_VS_OLD20")) && atoi(e) == 1); }
static int vs_svm(void) { return tt_sv_menu_on && vs_b22(); }
/* (B28) Conquest, its own item in the main menu: the same menu screen, mode 3 only (the Deeping Wall). TT_VS_OLD28=1: not there */
volatile int tt_cq_menu_on;
static int vs_cqm(void) { const char *e = getenv("TT_VS_OLD28"); return tt_cq_menu_on && !(e && atoi(e) == 1); }
static int s_vsmenu;   /* the Co-op menu page shows Versus' */
/* (2.1) the Online menu (net.c's lobby) on the same page: its rows are net.c's (K_NET, gfx the row) */
static int s_netmenu; volatile int tt_net_screen_req;
extern int tt_net_lobby_state(void); extern const char *tt_net_lobby_label(int row); extern void tt_net_lobby_value(int row, char *out, int n);
extern int tt_net_lobby_change(int row, int d); extern void tt_net_lobby_status(char *out, int n); extern void tt_net_lobby_type(int c);
extern void tt_net_lobby_host(void), tt_net_lobby_join(void), tt_net_lobby_leave(void); extern int tt_net_lobby_start(void);
extern int tt_net_lobby_ready(void); extern void tt_net_lobby_toggle_ready(void); extern int tt_net_coop_flow(void);
static void sound(uint32_t id, float pan);
/* (2.1) typing the address (row 5) and the port (row 6) in the Online menu: each key once a press (the '.' gave a row of dots: its
 * "seen" flag was the loop's own last key, cleared every frame), Backspace / Delete held repeats; while typing (and 0.6 s after a
 * key) the keys' other meanings are kept off -- Backspace is Back (it left the menu), the letters move (W / S off the row, A / D
 * changed the address) -- the arrows, a controller and the mouse still move. tt_net_typing: the row typed on, or -1 */
extern void tt_net_lobby_type_port(int c);
static volatile DWORD s_net_type_t;
static int net_type_row(void);
int tt_net_typing(void) { return net_type_row(); }
static void net_type_keys(int row)
{
    static unsigned char was[256]; static DWORD rep_t; static int lrow = -99; int vk;
    if (row != lrow && getenv("TT_NET_TYPELOG")) { tt_dbg("[NETTYPE] row %d\n", row); lrow = row; }
    if (row != 5 && row != 6) { memset(was, 1, sizeof was); return; }   /* (keys held as the row is reached: no press) */
    if (tt_net_lobby_state() != 0) return;
    for (vk = 8; vk < 256; vk++) { int d = xbox_InputKeyDown(vk), c = 0;
        if (vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON) continue;
        if (d && (!was[vk] || ((vk == 0x08 || vk == 0x2E) && GetTickCount() - rep_t > 60u && GetTickCount() - s_net_type_t > 400u))) {
            if (vk >= '0' && vk <= '9') c = vk; else if (vk >= 0x60 && vk <= 0x69) c = '0' + vk - 0x60;
            else if (vk == 0x08 || vk == 0x2E) c = 8;
            else if (row == 5 && (vk == 0xBE || vk == 0x6E)) c = '.';
            else if (row == 5 && vk == 0xBD) c = '-';
            else if (row == 5 && vk >= 'A' && vk <= 'Z') c = vk - 'A' + 'a';
            if (c) { if (row == 5) tt_net_lobby_type(c); else tt_net_lobby_type_port(c);
                if (getenv("TT_NET_TYPELOG")) tt_dbg("[NETTYPE] row %d key %02X -> '%c'\n", row, vk, c == 8 ? '<' : c);
                if (was[vk]) rep_t = GetTickCount(); else s_net_type_t = GetTickCount(); } }
        was[vk] = (unsigned char)d; }
}
static void net_top_action(int i)   /* Host Game / Join Game, Start Game / Leave */
{
    int st = tt_net_lobby_state(); sound(0xA9D, -1.0f);
    if (st == 0) { if (i == 0) tt_net_lobby_host(); else tt_net_lobby_join(); }
    else if (st == 1 && i == 0) { if (tt_net_lobby_start() == 2) {   /* (Co-op: the host on to the Co-op menu -- New or Load Game, his save, the select, the map) */
            extern volatile int tt_coop_menu_on; extern int tt_net_players(void); int np = tt_net_players();
            s_netmenu = 0; s_vsmenu = 0; tt_coop_menu_on = 1; s_page = PG_COOPMENU; s_sel = 0; s_top = 0;
            s_coop_v[CO_PLAYERS] = np - 2; s_coop_v[CO_BOT] = 0; s_coop_v[CO_P3BOT] = 0; s_coop_v[CO_P4BOT] = 0; s_coop_v[CO_TELE] = 0;   /* (for this game only: not written to the settings) */
            tt_dbg("[NETMENU] the host goes on to the Co-op menu (%d players)\n", np); return; } }
    else if (st == 3 && i == 0) tt_net_lobby_toggle_ready();
    else tt_net_lobby_leave();
    s_sel = 0;
}
static const Row s_netrows[] = { { "", 0, K_NET, { 0 } }, { "", 1, K_NET, { 0 } }, { "", 2, K_NET, { 0 } }, { "", 3, K_NET, { 0 } },
    { "", 4, K_NET, { 0 } }, { "", 5, K_NET, { 0 } }, { "", 6, K_NET, { 0 } }, { "Online Options", 0, K_ONLINEPG, { 0 } } };
extern const char *tt_vs_mode_label(int mode);
#define VS_NHERO 32   /* (NPC1: 24 with the yard troll; 31 with the playable extras; 32 with Gandalf the White) */
static const char *const s_vs_heroes[VS_NHERO][2] = {   /* (name for heroes.c and the co-op, title) */
    { "aragorn", "Aragorn" }, { "legolas", "Legolas" }, { "gimli", "Gimli" }, { "isildur", "Isildur" },
    { "boromir", "Boromir" }, { "gandalf", "Gandalf" }, { "frodo", "Frodo" }, { "lurtz", "Lurtz" },
    { "elrond", "Elrond" }, { "sauron", "Sauron" }, { "uruk", "Berserker" },
    { "troll", "Cave Troll" }, { "urukcap", "Uruk Captain" }, { "saruman", "Saruman" },   /* (1.9.9) */
    { "elvenwarrior", "Elven Warrior" },
    { "nazgul", "Nazgul" }, { "orc", "Shield Orc" }, { "eomer", "Eomer" },   /* (the elven warrior and the last three: Versus only) */
    { "ent", "Ent" },   /* (1.9.9: Fangorn's Treebeard -- Versus only, and in Troll Battle beside the cave troll) */
    { "urukhai", "Uruk-hai" },   /* (B14: Helm's Deep's Uruk-hai -- Versus only; TT_VS_OLD14 not in the list) */
    { "urukarcher", "Uruk Archer" },   /* (B15: Amon Hen's Uruk-hai archer -- Versus only; TT_VS_OLD15 not in the list) */
    { "rohanwarrior", "Rohan Warrior" }, { "rohanarcher", "Rohan Archer" },   /* (B17: the Rohirrim footmen -- Versus only; TT_VS_OLD17 not in the list) */
    { "yardtroll", "Yard Troll" },   /* (B18: the Westfold yard's troll -- Troll Battle only, the cave troll with his look; TT_VS_OLD18 not in the list) */
    { "orcmelee", "Orc Warrior" }, { "goblin", "Lesser Orc" }, { "goblinshield", "Orc Shieldbearer" }, { "orcarcher", "Orc Archer" },
    { "bomber", "Uruk Bomber" }, { "scout", "Uruk Scout" }, { "elfarcher", "Elven Archer" }, { "gandalfwhite", "Gandalf the White" } };   /* (NPC1: the levels' fighting extras -- Versus only; TT_VS_OLDNPC not in the list) */
#define VS_NPC1_HERO 24   /* (NPC1) the first of them */
#define VS_ENT_HERO 18
#define VS_URUKHAI_HERO 19
#define VS_URUKARCHER_HERO 20
#define VS_ROHANWARRIOR_HERO 21
#define VS_ROHANARCHER_HERO 22
#define VS_YARDTROLL_HERO 23
const char *tt_vs_hero_title_of(const char *key)   /* (B10a) a hero's title by its key, for the HUD's names; NULL: not in the list */
{
    int h;
    if (!key) return NULL;
    for (h = 0; h < VS_NHERO; h++) if (!_stricmp(key, s_vs_heroes[h][0])) return s_vs_heroes[h][1];
    return NULL;
}
static int s_vs_goal_i = 1;   /* (1.9.7) rounds to win: 3, 5, 7 */
static const char *const s_vs_goals[3] = { "First to 3", "First to 5", "First to 7" };
int tt_vs_goal_pick(void) { return 3 + 2 * s_vs_goal_i; }
/* (The128ReBits v2, B20) Survival: alone (P2 out of the game) or P1 + P2; the first wave. TT_VS_OLD20=1: as in B19 */
static int s_vs_sv_solo, s_vs_sv_start_i = 1;   /* (B21: the first wave itself, 1..50 one by one -- it was the index of 1/5/10/15/20) */
static const int s_vs_sv_starts[5] = { 1, 5, 10, 15, 20 };
#define VS_SV_MAXSTART 50
static int vs_old21(void) { const char *e = getenv("TT_VS_OLD21"); return e && atoi(e) == 1; }
static const char *vs_sv_start_name(void) { static char b[24]; snprintf(b, sizeof b, "Start: wave %d", s_vs_sv_start_i); return b; }
static int vs_old20(void) { const char *e = getenv("TT_VS_OLD20"); return e && atoi(e) == 1; }
int tt_vs_sv_solo(void) { if (getenv("TT_VS_SVSOLO")) return atoi(getenv("TT_VS_SVSOLO")) != 0; return !vs_old20() && s_vs_sv_solo; }
int tt_vs_sv_start(void) { return vs_old20() ? 1 : s_vs_sv_start_i; }
static int s_vs_hero[4] = { 0, 1, 2, 3 }, s_vs_arena, s_vs_mode;   /* (v2: players 3 and 4's too) */   /* mode 0 Deathmatch (the smaller arenas), 1 Find the Shield (the bigger) */
static const char *const s_vs_modes[4] = { "Deathmatch", "Troll Battle (giants)", "Survival (waves)", "Conquest (armies)" };   /* (B28: 3, from the main menu's Conquest only) */   /* (1.9.9: mode 1, both players the cave troll; v2: the giants' -- the troll or the Ent) */
static int s_vs_p4on = 1, s_vs_tp3, s_vs_tp4;   /* (2.0.1, Troll Battle of three or four: off here -- ours 1 vs 1; TT_VS_TROLLPLAYERS for test runs) */
#define VS_TROLL_HERO 11   /* (s_vs_heroes: the cave troll -- Troll Battle's only hero, in no other mode) */
/* the arenas: every level (the game's level index, its name; 2.0.0: Westfold too) */
static const struct { int level; const char *name; } s_vs_arenas[] = {
    { 1, "Weathertop" }, { 3, "Balin's Tomb" }, { 4, "Amon Hen" }, { 5, "Fangorn Forest" }, { 2, "Gates of Moria" },
    { 6, "Plains of Rohan" }, { 7, "Westfold" }, { 8, "Road to Helm's Deep" }, { 9, "The Deeping Wall" }, { 10, "The Breached Wall" },
    { 11, "Hornburg Courtyard" }, { 12, "Orthanc" }, { 13, "Orthanc Summit" }, { 0, "Mount Doom" } };
/* which mode each arena is for: the smaller ones Deathmatch, the bigger (room to run, the shield to find) Find the Shield */
/* (1.9.7) Find the Shield dropped for now: every arena is a Deathmatch arena */
/* (1.9.9) Troll Battle: Balin's Tomb (his own) and Amon Hen (Mount Doom taken out, a playtest); Deathmatch: every arena */
static int vs_arena_troll(int i) { return s_vs_arenas[i].level == 3 || s_vs_arenas[i].level == 4; }
/* (B19) Survival: the arenas with the level's own orcs (tt_vs_enemies_on) */
static int vs44_cqclassic(void)
{
    const char *s = getenv("TT_VS_CQCLASSIC");
    return s && !strcmp(s, "1");
}
static int vs_cqxm_on(void)   /* (CQXM) Army size for non-classic Conquest. */
{
    return s_vs_mode == 3 && vs_cqm() && !vs44_cqclassic() && !getenv("TT_VS_OLDCQXM");
}
/* B42C: own settings use the mod's existing coop_ini/Versus mechanism. */
static int vs42_difficulty[2] = { 1, 1 }, vs42_loaded;
static int vs42_record_arena = -2, vs42_record_ok;
static unsigned vs42_record_best;
static int vs42_menu_on(int mode)
{
    const char *all, *off;
    if (mode != 2 && mode != 3) return 0;
    if (mode == 3) return 0;
    all = getenv(mode == 2 ? "TT_VS_SVNO41" : "TT_VS_CQNO41");
    off = getenv(mode == 2 ? "TT_VS_SVNO42MENU" : "TT_VS_CQNO42MENU");
    return !(all && atoi(all) == 1) && !(off && atoi(off) == 1);
}
static int vs44_menu_diff(int mode)
{
    const char *s = getenv("TT_VS_SV41PLAY");
    return vs42_menu_on(mode) && (mode != 2 || (s && !strcmp(s, "1")));
}
static void vs42_load(void)
{
    char ini[MAX_PATH]; int i, d;
    if (vs42_loaded) return;
    coop_ini(ini, sizeof ini);
    for (i = 0; i < 2; ++i) {
        d = (int)GetPrivateProfileIntA("Versus", i ? "conquest_difficulty" : "survival_difficulty", 1, ini);
        vs42_difficulty[i] = d >= 0 && d <= 2 ? d : 1;
    }
    vs42_loaded = 1;
}
int tt_vs_mode_diff42(int mode)
{
    if (!vs42_menu_on(mode)) return 1;
    vs42_load(); return vs42_difficulty[mode == 3];
}
static void vs42_change(int mode, int d)
{
    char ini[MAX_PATH], value[4]; int i = mode == 3;
    if (!vs42_menu_on(mode)) return;
    vs42_load(); vs42_difficulty[i] = (vs42_difficulty[i] + (d < 0 ? 2 : 1)) % 3;
    coop_ini(ini, sizeof ini); snprintf(value, sizeof value, "%d", vs42_difficulty[i]);
    WritePrivateProfileStringA("Versus", i ? "conquest_difficulty" : "survival_difficulty", value, ini);
    if (getenv(i ? "TT_VS_CQLOG" : "TT_VS_SVLOG")) tt_dbg(i ? "[CQ42] menu difficulty %d env_override %d\n" : "[SV42] menu difficulty %d env_override %d\n",
        vs42_difficulty[i], getenv(i ? "TT_VS_CQDIFF" : "TT_VS_SVDIFF") != NULL);
}
static const char *vs42_diff_text(int mode)
{
    const char *names[3] = { tt_mode_text("Easy", "Facil"), "Normal", tt_mode_text("Hard", "Dificil") };
    static char text[24]; const char *s; int d;
    if (!vs42_menu_on(mode)) return "Normal";
    s = getenv(mode == 3 ? "TT_VS_CQDIFF" : "TT_VS_SVDIFF");
    d = s ? atoi(s) : tt_vs_mode_diff42(mode); if (d < 0 || d > 2) d = 1;
    snprintf(text, sizeof text, "%s%s", names[d], s ? " (ENV)" : ""); return text;
}
static int vs42_decimal(const char **cursor, unsigned *value)
{
    const char *p = *cursor; unsigned n = 0; int digits = 0;
    if (!vs42_menu_on(2)) return 0;
    while (*p >= '0' && *p <= '9') {
        unsigned d = (unsigned)(*p - '0');
        if (n > (2000000000u - d) / 10u) return 0;
        n = n * 10u + d; ++p; digits = 1;
    }
    if (!digits) return 0; *value = n; *cursor = p; return 1;
}
static void vs42_accept_record(const char *line, int arena)
{
    const char *p = line; unsigned ar, score;
    if (!vs42_menu_on(2) || strncmp(p, "SV41 ", 5u)) return;
    p += 5;
    if (!vs42_decimal(&p, &ar) || *p != ' ') return;
    while (*p == ' ') ++p;
    if (!vs42_decimal(&p, &score)) return;
    while (*p == ' ' || *p == '\t') ++p;
    if (!*p && ar == (unsigned)arena && score > vs42_record_best) vs42_record_best = score;
}
static void vs42_read_record(int arena)
{
    char path[1024], line[96], *slash; unsigned bytes = 0; size_t used = 0;
    DWORD length; FILE *f; int c, overflow = 0;
    const char *off = getenv("TT_VS_SVNOREC"), *scoreoff = getenv("TT_VS_SVNOSCORE");
    vs42_record_arena = arena; vs42_record_best = 0; vs42_record_ok = 0;
    if (!vs42_menu_on(2) || (off && atoi(off) == 1) || (scoreoff && atoi(scoreoff) == 1) || arena < 0) return;
    length = GetModuleFileNameA(NULL, path, (DWORD)sizeof path);
    if (!length || length >= sizeof path) return;
    slash = strrchr(path, '\\'); if (!slash) slash = strrchr(path, '/');
    if (!slash || (size_t)(slash - path) + 26u >= sizeof path) return;
    strcpy(slash + 1, "tt_survival_records.txt");
    f = fopen(path, "rb");
    if (!f) {
        DWORD attr = GetFileAttributesA(path), error = attr == INVALID_FILE_ATTRIBUTES ? GetLastError() : 0;
        vs42_record_ok = attr == INVALID_FILE_ATTRIBUTES && (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND);
    } else {
        vs42_record_ok = 1;
        while ((c = fgetc(f)) != EOF) {
            if (++bytes > 16777216u) { vs42_record_ok = 0; break; }
            if (c != '\n') {
                if (c == 0) overflow = 1;
                if (c != '\r') { if (used < sizeof line - 1u) line[used++] = (char)c; else overflow = 1; }
                continue;
            }
            line[used] = 0;
            if (!overflow) vs42_accept_record(line, arena);
            used = 0; overflow = 0;
        }
        if (ferror(f)) vs42_record_ok = 0;
        if (vs42_record_ok && used && !overflow) {
            line[used] = 0; vs42_accept_record(line, arena);
        }
        if (fclose(f)) vs42_record_ok = 0;
    }
    if (getenv("TT_VS_SVLOG")) tt_dbg("[SV42] menu record arena %d best %u ok %d\n", arena, vs42_record_best, vs42_record_ok);
}
static int vs_u203m(void) { return getenv("TT_VS_OLDU203M") == NULL; }   /* (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold */
static int vs_arena_surv(int i) { int l = s_vs_arenas[i].level; return (l == 3 && getenv("TT_VS_SVBALIN")) || l == 4 || l == 5 || l == 6 || (l == 7 && vs_u203m()) || l == 9 || l == 10 || l == 11; }
/* (B28) Conquest: the Deeping Wall (17TOP1), the one with its armies tried (B27) */
static int vs_arena_cq(int i) {
    int l = s_vs_arenas[i].level;
    const char *off = getenv("TT_VS_CQNOMAPS"), *all = getenv("TT_VS_CQNO41");
    return l == 9 || (!vs44_cqclassic() && !(off && atoi(off) == 1) && !(all && atoi(all) == 1)
        && !getenv("TT_VS_CQONLYTOP") && (l == 10 || l == 11 || (l == 4 && vs_u203m() && !getenv("TT_VS_CQNOAMON"))));
}
static int vs_arena_mode(int i) { return s_vs_mode == 1 ? (vs_arena_troll(i) ? 1 : -1) : s_vs_mode == 2 ? (vs_arena_surv(i) ? 2 : -1) : s_vs_mode == 3 ? (vs_arena_cq(i) ? 3 : -1) : 0; }
extern int tt_heroes_on(void);
static int vs_old19(void) { return getenv("TT_VS_OLD19") != NULL; }   /* (B19) rollback: no Survival */
int tt_newmodes_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("TT_VS_NEWMODES"); v = !e || atoi(e) == 1; } return v; }   /* Survival and Conquest (menus.c mm_sv_on): on; TT_VS_NEWMODES=0: not there */
static int vs_mode_open(int m) { if (m >= 2 && !tt_newmodes_on()) return 0; if (vs_cqm()) return m == 3; if (vs_svm()) return m == 2; if (m == 3) return 0; return m == 0 || (m == 1 && tt_heroes_on()) || (m == 2 && !vs_old19() && !vs_b22()); }   /* (B22: Survival from the main menu, the Versus menu without it) */
#define VS_NARENA ((int)(sizeof s_vs_arenas / sizeof s_vs_arenas[0]))
/* (The128ReBits v2, block 7) the map selector: Random, an arena of the mode drawn at the start ([Versus] arena_random=1),
 * and the arenas' pictures (vg_draw_gallery). TT_VS_OLD7=1: the arena row as before (the name only, no Random) */
static int s_vs_arena_rand;
static int vs_b7_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("TT_VS_OLD7"); v = !(e && atoi(e) == 1); tt_dbg("[B7] map selector: %s\n", v ? "the arenas' pictures and Random" : "TT_VS_OLD7=1, the arena row as before"); } return v; }
/* (The128ReBits v2) who plays each side: a person or the CPU at a level (twotowers_manual.c, coop_bot_versus: the levels'
 * reaction, aggression, defence, distance and attack rate). Kept in the ini, [Versus] p1_control / p2_control.
 * TT_VS_CPU1 / TT_VS_CPU2 (0-4) for test runs */
#define VS_NCTRL 5
static const char *const s_vs_ctrls[VS_NCTRL] = { "Human", "CPU - Easy", "CPU - Normal", "CPU - Hard", "CPU - Expert" };
static int s_vs_ctrl[4] = { -1, -1, -1, -1 };
static void vs_ctrl_load(void)
{
    static const char *const key[4] = { "p1_control", "p2_control", "p3_control", "p4_control" };
    char ini[MAX_PATH]; int pl;
    if (s_vs_ctrl[0] >= 0) return;
    coop_ini(ini, sizeof ini);
    for (pl = 0; pl < 4; pl++) {
        int v = (int)GetPrivateProfileIntA("Versus", key[pl], pl >= 2 || (pl && tt_coop_setting(CO_BOT) == 2) ? 2 : 0, ini);   /* (players 3 and 4: the CPU, Normal, at first) */
        s_vs_ctrl[pl] = v < 0 || v >= VS_NCTRL ? 0 : v;
    }
}
/* (2.0.4) Survival and Conquest are played, never watched: Survival's players and Conquest's player 1 are always Human
 * (the CPU choices off; the menu shows Human and < > leave it). Conquest's rival hero and party stay the CPU's
 * (vs_cpu_base). The saved controls are kept for the other modes. TT_VS_OLD_SVCPU: as before */
static int vs_sv_human(int pl)
{
    if (pl < 0 || pl > 3 || getenv("TT_VS_OLD_SVCPU")) return 0;
    if (s_vs_mode == 2) return !vs_old19() && !vs_old20();
    return s_vs_mode == 3 && pl == 0;
}
static int vs_ctrl_now(int pl) { return vs_sv_human(pl) ? 0 : s_vs_ctrl[pl]; }
static void vs_ctrl_change(int pl, int d)
{
    if (vs_sv_human(pl)) { tt_dbg("[VSMENU] player %d: Human (Survival and Conquest are Human only)\n", pl + 1); return; }
    static const char *const key[4] = { "p1_control", "p2_control", "p3_control", "p4_control" };
    char ini[MAX_PATH], t[8];
    vs_ctrl_load();
    s_vs_ctrl[pl] = (s_vs_ctrl[pl] + d + VS_NCTRL) % VS_NCTRL;
    coop_ini(ini, sizeof ini); snprintf(t, sizeof t, "%d", s_vs_ctrl[pl]);
    if (!getenv("TT_VS_CTRLNOSAVE")) WritePrivateProfileStringA("Versus", key[pl], t, ini);   /* (B10b: test runs keep the ini's) */
    tt_dbg("[VSMENU] player %d: %s\n", pl + 1, s_vs_ctrls[s_vs_ctrl[pl]]);
}
/* a side's control in the match: 0 a person, 1-4 the CPU's level. Only in a match started from the Versus menu (or with the
 * test switches TT_VS_CPU1..4) */
static int vs_cpu_base(int pl)
{
    char nm[16]; const char *e;
    if (pl < 0 || pl > 7) return 0;
    snprintf(nm, sizeof nm, "TT_VS_CPU%d", pl + 1); e = getenv(nm);
    if (e) { int v = atoi(e); return v < 0 ? 0 : v > 4 ? 4 : v; }
    if (pl >= 2 && pl <= 3 && tt_vs_cq_party()) return 2;
    if (pl == 1 && tt_vs_menu_on && s_vs_mode == 3 && vs_cqm() && !vs44_cqclassic()) return 2;
    if (pl >= 2 && getenv("TT_VS_N")) return 2;   /* (test runs of three or four: the extra players the CPU unless told) */
    if (pl >= 4) { int k; if (!tt_vs_menu_on) return 2; vs_ctrl_load(); for (k = 1; k < 4; k++) if (s_vs_ctrl[k] > 0) return s_vs_ctrl[k]; return 2; }   /* (B12: players 5-8 the CPU; B13: at the menu's bots' level) */
    if (!tt_vs_menu_on) return 0;
    vs_ctrl_load();
    return vs_ctrl_now(pl);
}
/* (The128ReBits v2, B10b) the pause's bot level (menus.c: X, the J key, or a click on the note's third line): every CPU player
 * of this match at that level from now on (tt_vs_cpu is read every frame), and the Versus menu's controls set to it when it
 * opens again (vb_after_match). TT_VS_OLD10PAUSE (or TT_VS_OLD10): as before */
static volatile int s_vs_cpu_over;
int tt_vs_cpu(int pl) { int v = vs_cpu_base(pl); return v > 0 && s_vs_cpu_over > 0 ? s_vs_cpu_over : v; }
int tt_vs_n(void);
int tt_vs_bots_level(void) { int k, n = tt_vs_n(), v; for (k = 0; k < n; k++) if ((v = tt_vs_cpu(k)) > 0) return v; return 0; }
void tt_vs_bots_cycle(const char *how)
{
    int v = tt_vs_bots_level();
    if (getenv("TT_VS_OLD10") || getenv("TT_VS_OLD10PAUSE") || v <= 0) return;
    s_vs_cpu_over = v % 4 + 1;
    tt_dbg("[UI10B] bots: %s (the pause, %s)\n", s_vs_ctrls[s_vs_cpu_over], how);
}
volatile int tt_vs_after_match;   /* (B10b) the results' choice: 1 Change heroes, 2 Swap sides (twotowers_manual.c) */
const char *tt_vs_ctrl_name(int pl) { return s_vs_ctrls[tt_vs_cpu(pl)]; }
/* (The128ReBits v2) how many fight: 1 vs 1; 2 vs 2 (players 1 and 3 against 2 and 4: no blow between team-mates, the
 * round the team's whose last one standing); every one for himself with three or four (the round the last one standing's,
 * a point to him). Players 3 and 4 wear player 1's and player 2's heroes (their own pick: the character select to come).
 * Kept in [Versus] format; Troll Battle stays 1 vs 1 (the giants' arenas are small). TT_VS_N (2-4) / TT_VS_TEAMS=1 for test runs */
#define VS_NFORMAT 6
static const char *const s_vs_formats[VS_NFORMAT] = { "1 vs 1", "2 vs 2 (P1+P3 vs P2+P4)", "Free for all - 3", "Free for all - 4", "Heroes vs Villains (2 vs 2)", "4 vs 4 (P1-P4 + 4 bots)" };
/* (The128ReBits v2, B13) 4 vs 4: players 1, 3, 5, 7 against 2, 4, 6, 8. Players 1-4 as in 2 vs 2 (a person or the CPU, their
 * heroes picked); 5-8 always the CPU (four pads at most), 5 and 7 in 1's and 3's heroes, 6 and 8 in 2's and 4's, at the first
 * CPU's level among 2-4 (Normal if none). Format 5, appended (an ini's old values keep their meaning). TT_VS_OLD13=1: as before */
#define VS_4V4 5
static int vs_b13_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("TT_VS_OLD13"), *f = getenv("TT_VS_4V4"); v = !(e && atoi(e) == 1) && f && atoi(f) == 1;   /* (B20: out of the row; TT_VS_4V4=1 brings it back) */
    tt_dbg("[B13] 4 vs 4: %s\n", v ? "a format of its own (TT_VS_4V4=1)" : "out of the menu (B20; TT_VS_4V4=1 brings it back)"); } return v; }
/* (The128ReBits v2, block 8) Heroes vs Villains: 2 vs 2 by sides -- player 1's side (his hero's: a hero or a villain) his and
 * player 3's, the other side players 2 and 4's (vs_hero_ok); the score HEROES x - y VILLAINS (tt_vs_side_name). Format 4, with
 * the Extra heroes mod only (the villains are extra heroes; without it, 2 vs 2). TT_VS_OLD8=1: as before (no such format);
 * test runs: TT_VS_N=4 TT_VS_TEAMS=1 TT_VS_HVV=1 */
#define VS_HVV 4
extern int tt_heroes_on(void);
static int vs_b8_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("TT_VS_OLD8"); v = !(e && atoi(e) == 1); tt_dbg("[B8] heroes vs villains: %s\n", v ? "a format of its own" : "TT_VS_OLD8=1, as before"); } return v; }
static int vs_hvv_open(void) { return vs_b8_on() && tt_heroes_on(); }
static int s_vs_format = -1;
static void vs_format_load(void)
{
    char ini[MAX_PATH]; int v;
    if (s_vs_format >= 0) return;
    coop_ini(ini, sizeof ini);
    v = (int)GetPrivateProfileIntA("Versus", "format", 0, ini);
    s_vs_format = v < 0 || v >= VS_NFORMAT ? 0 : v;
    if (s_vs_format == VS_HVV && !vs_hvv_open()) s_vs_format = 1;   /* (block 8: without the extra heroes, 2 vs 2) */
    if (s_vs_format == VS_4V4 && !vs_b13_on()) s_vs_format = 1;   /* (B13: TT_VS_OLD13, 2 vs 2) */
}
static int vs_format_cur(void) { vs_format_load(); return s_vs_format; }
static void vs_format_change(int d)
{
    char ini[MAX_PATH], t[8];
    vs_format_load();
    s_vs_format = (s_vs_format + d + VS_NFORMAT) % VS_NFORMAT;
    if (s_vs_format == VS_HVV && !vs_hvv_open()) s_vs_format = (s_vs_format + d + VS_NFORMAT) % VS_NFORMAT;   /* (block 8: passed over) */
    if (s_vs_format == VS_4V4 && !vs_b13_on()) s_vs_format = (s_vs_format + d + VS_NFORMAT) % VS_NFORMAT;   /* (B13: TT_VS_OLD13, passed over) */
    if (s_vs_format == VS_HVV && !vs_hvv_open()) s_vs_format = (s_vs_format + d + VS_NFORMAT) % VS_NFORMAT;   /* (B13: from 4 vs 4 back, Heroes vs Villains closed) */
    coop_ini(ini, sizeof ini); snprintf(t, sizeof t, "%d", s_vs_format);
    WritePrivateProfileStringA("Versus", "format", t, ini);
    tt_dbg("[VSMENU] format: %s\n", s_vs_formats[s_vs_format]);
}
int tt_vs_cq_party(void)
{
    extern int tt_vs_conquest(void);
    extern int tt_vs_arena_level(void);
    extern int tt_cq_player_villain(void);
    const char *setting = getenv("TT_VS_CQPLAYERPARTY");
    return (!setting || atoi(setting) == 1) && !getenv("TT_VS_NO4P") && tt_vs_conquest() &&
        !vs44_cqclassic() && tt_vs_arena_level() == 10 && !tt_cq_player_villain();
}
/* (CQX) Amon Hen's Conquest from scratch: each army's size, 10 or 15 a side (the ini's [Versus] cqsize; the Versus menu's
 * "Army" item sets it; TT_VS_CQSIZE overrides) */
static int s_tas_cqsize;   /* (TAS) a recording's, while it plays */
int tt_vs_cqx_menu_size(void)
{
    char ini[MAX_PATH]; int v;
    if (s_tas_cqsize) return s_tas_cqsize;
    coop_ini(ini, sizeof ini);
    v = (int)GetPrivateProfileIntA("Versus", "cqsize", getenv("TT_VS_OLDCQ15") ? 10 : 15, ini);   /* (CQ15) Amon Hen: 15 vs 15 unless picked (TT_VS_OLDCQ15=1: 10) */
    return v >= 13 ? 15 : 10;
}
void tt_vs_cqx_menu_set(int v)
{
    char ini[MAX_PATH], t[8];
    coop_ini(ini, sizeof ini); snprintf(t, sizeof t, "%d", v >= 13 ? 15 : 10);
    WritePrivateProfileStringA("Versus", "cqsize", t, ini);
}
/* (CQ3) simple Conquest's classes: 0 sword (the side's soldier), 1 archer (its archer), 2 pike (long lunges: Rohan's soldier
 * on his lunge, Isengard's Uruk scout) -- the body P1 plays the whole match, chosen in the menu's "Class" row (the ini's
 * [Versus] cqclass; TT_VS_CQCLASS overrides, the bots). -1: no classes (another mode, TT_VS_OLDCQ3) */
static int s_cq3_class = -1;
int tt_vs_cq_side_menu(void);
static int cq3_menu_class(void)
{
    if (s_cq3_class < 0) { char ini[MAX_PATH]; coop_ini(ini, sizeof ini); s_cq3_class = (int)GetPrivateProfileIntA("Versus", "cqclass", 0, ini); if (s_cq3_class < 0 || s_cq3_class > 2) s_cq3_class = 0; }
    return s_cq3_class;
}
static void cq3_menu_set(int v)
{
    char ini[MAX_PATH], t[8];
    s_cq3_class = (v % 3 + 3) % 3;
    coop_ini(ini, sizeof ini); snprintf(t, sizeof t, "%d", s_cq3_class);
    WritePrivateProfileStringA("Versus", "cqclass", t, ini);
    tt_dbg("[CQ3] menu class %d\n", s_cq3_class);
}
int tt_vs_cq_class(void)
{
    extern int tt_cq19_class_live(void);
    const char *e;
    /* (CQ19K2, Claude 19) a match started by TT_VS_CONQUEST=1 (the .bat way, no menu) has tt_vs_menu_on 0: the class picked on
     * death was deployed (body, weapon) but the class rules stayed the menu's. tt_cq19_class_live answers only inside a
     * Conquest match of this level. TT_VS_OLDCQ19K2=1: only matches started from the menu, as Codex 19 wrote it. */
    if ((tt_vs_menu_on || (getenv("TT_VS_CONQUEST") && !getenv("TT_VS_OLDCQ19K2"))) && !tt_vs_start_pending && !getenv("TT_VS_OLDCQ19K")) {
        int cls=tt_cq19_class_live();
        if (cls>=0) return cls;
    }
    e = getenv("TT_VS_CQCLASS");
    if (getenv("TT_VS_OLDCQ3")) return -1;
    if (e && *e) { int v = atoi(e); return v < 0 || v > 2 ? -1 : v; }
    return tt_vs_cq_side_menu() >= 0 ? cq3_menu_class() : -1;
}
static const char *cq3_class_name(int c)
{
    return c == 1 ? tt_mode_text("Archer", "Arquero") : c == 2 ? tt_mode_text("Pike", "Pica") : tt_mode_text("Sword", "Espada");
}
int tt_vs_n(void)
{
    if (tt_vs_cq_party()) return 4;
    const char *e = getenv("TT_VS_N");
    if (e) { int v = atoi(e); return v < 2 ? 2 : v > 8 ? 8 : v > 4 && getenv("TT_VS_NO8P") ? 4 : v; }   /* (B12: 5 to 8, a probe) */
    if (!tt_vs_menu_on || s_vs_mode != 0) return 2;   /* (B19: Survival P1 + P2) */
    vs_format_load();
    return s_vs_format == 0 ? 2 : s_vs_format == 2 ? 3 : s_vs_format == VS_4V4 ? 8 : 4;   /* (B13: 4 vs 4, eight) */
}
int tt_vs_teams(void)
{
    if (getenv("TT_VS_N")) return getenv("TT_VS_TEAMS") != NULL && (tt_vs_n() == 4 || tt_vs_n() == 6 || tt_vs_n() == 8);
    return tt_vs_menu_on && s_vs_mode == 0 && (vs_format_load(), s_vs_format == 1 || s_vs_format == VS_HVV || s_vs_format == VS_4V4);   /* (B13: 4 vs 4 by sides) */
}
/* (block 8) the villains: Lurtz, Sauron, the Berserker, the cave troll, the Uruk captain, Saruman, the Nazgul, the shield orc */
static int vs_villain_name(const char *n);
const char *tt_vs_hero_name(int pl);
int tt_vs_sv_side(void)   /* (B21) Survival's side by P1's hero: 0 the Free Peoples, 1 Isengard's, 2 Mordor's; TT_VS_SVSIDE; TT_VS_OLD21=1: 0 */
{
    static const char *const ise[8] = { "lurtz", "uruk", "urukcap", "saruman", "urukhai", "urukarcher", "bomber", "scout" }; const char *n; int i;   /* (NPC1: the Uruk bomber and scout) */
    if (getenv("TT_VS_SVSIDE")) return atoi(getenv("TT_VS_SVSIDE")) % 3;
    if (vs_old21()) return 0;
    n = tt_vs_hero_name(0); if (!vs_villain_name(n)) return 0;
    for (i = 0; i < 8; i++) if (!_stricmp(n, ise[i])) return 1;
    return 2;
}
static int vs_villain_name(const char *n) { static const char *const v[] = { "lurtz", "sauron", "uruk", "troll", "urukcap", "saruman", "nazgul", "orc", "urukhai", "urukarcher", "yardtroll", "orcmelee", "goblin", "goblinshield", "orcarcher", "bomber", "scout" }; int i; for (i = 0; i < 17; i++) if (n && !_stricmp(n, v[i])) return 1; return 0; }
int tt_cq_player_villain(void)
{
    return !getenv("TT_VS_CQNOFACTIONS") && vs_villain_name(tt_vs_hero_name(0));
}
int tt_vs_hvv(void)
{
    if (!vs_b8_on()) return 0;
    if (getenv("TT_VS_N")) return getenv("TT_VS_HVV") != NULL && tt_vs_teams();
    return tt_vs_menu_on && s_vs_mode == 0 && (vs_format_load(), s_vs_format == VS_HVV);
}
const char *tt_vs_hero_name(int pl);
/* the side's name for the score: team 0 player 1's, team 1 player 2's (HEROES or VILLAINS); NULL: not Heroes vs Villains,
 * or both the same side (a test run so set) */
const char *tt_vs_side_name(int team)
{
    int a, b;
    if (!tt_vs_hvv()) return NULL;
    a = vs_villain_name(tt_vs_hero_name(0)); b = vs_villain_name(tt_vs_hero_name(1));
    if (a == b) return NULL;
    return ((team & 1) ? b : a) ? "VILLAINS" : "HEROES";
}
static int s_vs_camera = -1;
int tt_vs_camera_mode(void)
{
    if (s_vs_camera < 0) { char ini[MAX_PATH]; coop_ini(ini, sizeof ini);
        s_vs_camera = GetPrivateProfileIntA("Versus", "camera", 0, ini) == 1 ? 1 : 0; }
    return s_vs_camera;
}
static const Row s_vsrows[] = {
    { "Player 1:", 0, K_VSHERO, { 0 } },
    { "P1 Control:", 5, K_VSHERO, { 0 } },   /* (v2, gfx 5/6: Human or CPU and its level) */
    { "Player 2:", 1, K_VSHERO, { 0 } },
    { "P2 Control:", 6, K_VSHERO, { 0 } },
    { "Players:", 7, K_VSHERO, { 0 } },      /* (v2, gfx 7: 1 vs 1, 2 vs 2, free for all) */
    { "Player 3:", 10, K_VSHERO, { 0 } },    /* (v2, gfx 10/11: players 3 and 4's heroes; 8/9 their control) */
    { "P3 Control:", 8, K_VSHERO, { 0 } },
    { "Player 4:", 11, K_VSHERO, { 0 } },
    { "P4 Control:", 9, K_VSHERO, { 0 } },
    { "Arena:", 2, K_VSHERO, { 0 } },   /* (gfx 2: the arena, shown as the heroes are) */
    { "Rounds to win:", 3, K_VSHERO, { 0 } },   /* (1.9.7, gfx 3: first to 3, 5 or 7) */
    { "Mode:", 4, K_VSHERO, { 0 } },   /* (1.9.9, gfx 4: Deathmatch or Troll Battle) */
    { "Camera:", 12, K_VSHERO, { 0 } },   /* (v2, gfx 12: follow the one human player, or the whole fight; [Versus] camera) */
};
static const Row s_vsrowsffa[] = {   /* (2.1) Free-for-all: three or four heroes (gfx 7: player 4 on or off) */
    { "Mode:", 4, K_VSHERO, { 0 } },
    { "Player 1:", 0, K_VSHERO, { 0 } },
    { "Player 2:", 1, K_VSHERO, { 0 } },
    { "Player 3:", 5, K_VSHERO, { 0 } },
    { "Player 4:", 6, K_VSHERO, { 0 } },
    { "Player 4 Plays:", 7, K_VSHERO, { 0 } },
    { "Arena:", 2, K_VSHERO, { 0 } },
    { "Rounds to win:", 3, K_VSHERO, { 0 } },
};
static const Row s_vsrows4[] = {   /* (2.1) Team Deathmatch: four heroes (gfx 5 and 6: players 3 and 4) */
    { "Mode:", 4, K_VSHERO, { 0 } },
    { "Team 1 - P1:", 0, K_VSHERO, { 0 } },
    { "Team 2 - P2:", 1, K_VSHERO, { 0 } },
    { "Team 1 - P3:", 5, K_VSHERO, { 0 } },
    { "Team 2 - P4:", 6, K_VSHERO, { 0 } },
    { "Arena:", 2, K_VSHERO, { 0 } },
    { "Rounds to win:", 3, K_VSHERO, { 0 } },
};
static const Row s_vsrowstroll[] = {   /* (2.0.1) Troll Battle: players 3 and 4 if wanted (gfx 8, 9) -- three or four, each for himself */
    { "Mode:", 4, K_VSHERO, { 0 } },
    { "Player 1:", 0, K_VSHERO, { 0 } },
    { "Player 2:", 1, K_VSHERO, { 0 } },
    { "Player 3 Plays:", 8, K_VSHERO, { 0 } },
    { "Player 4 Plays:", 9, K_VSHERO, { 0 } },
    { "Arena:", 2, K_VSHERO, { 0 } },
    { "Rounds to win:", 3, K_VSHERO, { 0 } },
};
static int vs_troll_np(void) { const char *e = getenv("TT_VS_TROLLPLAYERS"); if (e) return atoi(e) >= 4 ? 4 : atoi(e) == 3 ? 3 : 2; return s_vs_tp3 ? (s_vs_tp4 ? 4 : 3) : 2; }
static int vs_format_cur(void);
int tt_vs_team_mode(void) { int f; if (s_vs_mode != 0) return 0; f = vs_format_cur(); return f == 1 || f == 4 || f == 5; }   /* (C1) 2.0.1's Team Deathmatch: our 2 vs 2, Heroes vs Villains, 4 vs 4 */
int tt_vs_ffa_mode(void) { int f = s_vs_mode == 0 ? vs_format_cur() : -1; return f == 2 || f == 3 || ((s_vs_mode == 1 || getenv("TT_VS_TROLL")) && vs_troll_np() > 2); }   /* (C1) 2.0.1's Free-for-all: our Free for all 3 / 4 */
int tt_vs_ffa_players(void) { if (s_vs_mode == 1 || getenv("TT_VS_TROLL")) return vs_troll_np(); return s_vs_mode == 0 && vs_format_cur() == 2 ? 3 : 4; }
extern int tt_heroes_on(void);
/* who may be which: the extra heroes with the Extra heroes mod on; player 1 on Weathertop as Aragorn or an extra
 * hero (the level has no Legolas, Gimli or Isildur of its own); never both the same */
static int vs_hero_mode_ok(int pl, int h)
{
    extern int tt_not_ours(const char *n);
    if (h < 0 || h >= VS_NHERO) return 0;
    if (h >= 4 && (!tt_heroes_on() || tt_not_ours(s_vs_heroes[h][0]))) return 0;
    if (h == VS_URUKHAI_HERO && getenv("TT_VS_OLD14")) return 0;   /* (B14) rollback: no Uruk-hai */
    if (h == VS_URUKARCHER_HERO && getenv("TT_VS_OLD15")) return 0;   /* (B15) rollback: no Uruk archer */
    if ((h == VS_ROHANWARRIOR_HERO || h == VS_ROHANARCHER_HERO) && getenv("TT_VS_OLD17")) return 0;   /* (B17) rollback: no Rohirrim */
    if (h == VS_YARDTROLL_HERO && getenv("TT_VS_OLD18")) return 0;   /* (B18) rollback: no yard troll */
    if (h >= VS_NPC1_HERO && getenv("TT_VS_OLDNPC")) return 0;   /* (NPC1) rollback: no playable extras */
    /* (The128ReBits v2) the battles by size: Deathmatch the heroes of a man's size, Troll Battle the giants -- the cave troll and
     * the Ent (1.9.9 had the Ent in Deathmatch, but his blows go over a man's head: a playtest, "the Ent doesn't hit Aragorn").
     * The troll against the troll as in 1.9.9; [Versus] giants_in_deathmatch=1 the Ent in Deathmatch again */
    if (s_vs_mode == 3 && !vs44_cqclassic()) {
        if (getenv("TT_VS_CQNOFACTIONS") && vs_villain_name(s_vs_heroes[h][0])) return 0;
        if (!getenv("TT_VS_CQOLDHOLEPARTY") && s_vs_arenas[s_vs_arena].level == 10 &&
            !vs_villain_name(s_vs_heroes[h][0]) && h > 2) return 0;
        if (h == VS_TROLL_HERO && !getenv("TT_VS_CQNOFACTIONS")) return 1;
    }
    if (s_vs_mode == 1) return h == VS_TROLL_HERO || h == VS_ENT_HERO || h == VS_YARDTROLL_HERO;
    if (h == VS_TROLL_HERO || h == VS_YARDTROLL_HERO) return 0;
    if (h == VS_ENT_HERO) {   /* (2.0.4) the ini read at most every 2 s: read here for every hero test, many a frame in the Versus menu's grid,
         * it took the menu from 700 to under 90 fps (a playtest log: 11.5 ms of the game's code a frame) */
        static int v = -1; static DWORD at;
        if (v < 0 || GetTickCount() - at > 2000u) { char ini[MAX_PATH]; coop_ini(ini, sizeof ini); v = GetPrivateProfileIntA("Versus", "giants_in_deathmatch", 0, ini) != 0; at = GetTickCount(); }
        return v;
    }
    if (pl == 0 && s_vs_arenas[s_vs_arena].level == 1 && h >= 1 && h <= 3 && getenv("TT_VS_HEROBYARENA")) return 0;
    return 1;   /* (1.9.9: the same hero for both if they like -- player 2 the other's copy) */
}
/* (block 8) Heroes vs Villains: player 1 any; player 3 of his side, players 2 and 4 of the other */
static int vs_hero_ok(int pl, int h)
{
    if (!vs_hero_mode_ok(pl, h)) return 0;
    if (pl == 0 || s_vs_mode != 0 || !vs_hvv_open() || (vs_format_load(), s_vs_format != VS_HVV)) return 1;
    return vs_villain_name(s_vs_heroes[h][0]) == (vs_villain_name(s_vs_heroes[s_vs_hero[0]][0]) ^ (pl & 1));
}
/* (1.9.8) Weathertop has no Legolas, Gimli or Isildur of its own for player 1: those heroes for him take the arena off
 * the list, rather than the arena (the first, so it seemed always) taking them off his (a playtest: "Gimli can be picked
 * only for player 2") */
static int vs_arena_ok(int i) { return !(s_vs_arenas[i].level == 1 && s_vs_hero[0] >= 1 && s_vs_hero[0] <= 3 && !tt_heroes_on()) || getenv("TT_VS_HEROBYARENA"); }   /* (with the Extra heroes mod: he is hero 4 there wearing the pick, heroes.c) */
static int vs_arena_list(int *out) { int i, n = 0; for (i = 0; i < VS_NARENA; i++) if (vs_arena_mode(i) == s_vs_mode && vs_arena_ok(i)) out[n++] = i; return n; }   /* (block 7: the mode's arenas open to player 1's hero) */
static void vs_fix(void);
/* (block 7) Random: one of them drawn at the start (TT_VS_ARENAROLL=n: a fixed draw, testing) */
/* CQ19U: pointer_frame owns the cursor each frame. Override only while the
 * CQ loading screen owns focus. Do not change the Win32 ShowCursor counter. */
static void cq19u_cursor(int start)
{
    extern volatile int xbox_fb_hide_cursor;
    extern int xbox_InputGameInFront(void), xbox_GfxMenuIsOpen(void);
    static int loading;
    static DWORD began;
#if defined(_WIN32)   /* (elsewhere fb_present.c's SDL cursor follows xbox_fb_hide_cursor by itself) */
    static HCURSOR saved;
#endif
    if (start>0 && s_vs_mode==3 && vs_cqm() && !getenv("TT_VS_OLDCQ19U")) {
        loading=1; began=GetTickCount();
        tt_dbg("[CQ19U] cursor loading\n");
    }
    if (!loading) return;
    if (start<0 || !vs_cqm() || s_vs_mode!=3 || GetTickCount()-began>120000u ||
        (!start && !tt_vs_start_pending && !tt_coop_menu_go && G32(0x4AD050u)!=6u && GetTickCount()-began>1500u)) {
        loading=0;
#if defined(_WIN32)
        if (saved && !GetCursor() && xbox_InputGameInFront()) SetCursor(saved);
        saved=NULL;
#endif
        tt_dbg("[CQ19U] cursor released to menu or gameplay\n");
        return;
    }
    if (!xbox_InputGameInFront() || xbox_GfxMenuIsOpen()) return;
    xbox_fb_hide_cursor=1;
#if defined(_WIN32)
    if (GetCursor()) saved=SetCursor(NULL);
#endif
}
void tt_cq19u_loaded(void) { cq19u_cursor(-1); }
static void vs_arena_roll(void)
{
    int l[VS_NARENA], n; const char *e = getenv("TT_VS_ARENAROLL"); uint32_t s;
    cq19u_cursor(1);
    if (!s_vs_arena_rand || !vs_b7_on()) return;
    if ((n = vs_arena_list(l)) <= 0) { tt_dbg("[VSMENU] arena: Random, none to draw from: %s stays\n", s_vs_arenas[s_vs_arena].name); return; }
    s = (e ? (uint32_t)atoi(e) : (uint32_t)GetTickCount()) * 2654435761u;
    s_vs_arena = l[(s >> 16) % (uint32_t)n];
    vs_fix();
    tt_dbg("[VSMENU] arena: Random -> %s (level %d, one of %d)\n", s_vs_arenas[s_vs_arena].name, s_vs_arenas[s_vs_arena].level, n);
}
static void vs_fix(void)
{
    int pl, k;
    for (k = 0; k < VS_NARENA && (vs_arena_mode(s_vs_arena) != s_vs_mode || !vs_arena_ok(s_vs_arena)); k++) s_vs_arena = (s_vs_arena + 1) % VS_NARENA;   /* (an arena of the mode, open to player 1's hero) */
    for (pl = 0; pl < 4; pl++) if (!vs_hero_ok(pl, s_vs_hero[pl])) for (k = 0; k < VS_NHERO; k++) if (vs_hero_ok(pl, k)) { s_vs_hero[pl] = k; break; }
}
static void vs_hero_change(int pl, int d)
{
    int k, h;
    if (pl == 12) { char ini[MAX_PATH], v[4]; s_vs_camera = tt_vs_camera_mode() ^ 1;
        coop_ini(ini, sizeof ini); snprintf(v, sizeof v, "%d", s_vs_camera); WritePrivateProfileStringA("Versus", "camera", v, ini); return; }
    if (pl == 5 || pl == 6) { vs_ctrl_change(pl - 5, d); return; }   /* (v2) Human / CPU */
    if (pl == 7) {   /* (v2) how many fight (Troll Battle: 1 vs 1) */
        if (s_vs_mode == 0) vs_format_change(d);
        else if (s_vs_mode == 2 && !vs_old20()) {
            s_vs_sv_solo ^= 1;
            tt_dbg("[VSMENU] survival: %s\n", s_vs_sv_solo ? "solo" : "P1 + P2");
        }
        else if (vs_cqxm_on()) {   /* (CQXM) Toggle and report the saved size. */
            tt_vs_cqx_menu_set(tt_vs_cqx_menu_size() == 15 ? 10 : 15);
            tt_dbg("[VSMENU] conquest army: %d\n", tt_vs_cqx_menu_size());
        }
        return;
    }
    if (pl == 8 || pl == 9) { vs_ctrl_change(pl - 6, d); return; }      /* (v2) players 3 and 4: Human / CPU */
    if (pl == 10 || pl == 11) {   /* (v2) players 3 and 4's heroes (when they play) */
        int q = pl - 8;
        if (tt_vs_n() <= q) return;
        h = s_vs_hero[q];
        for (k = 0; k < VS_NHERO; k++) { h = (h + d + VS_NHERO) % VS_NHERO; if (vs_hero_ok(q, h)) { s_vs_hero[q] = h; tt_dbg("[VSMENU] player %d: %s\n", q + 1, s_vs_heroes[h][1]); return; } }
        return;
    }
    if (pl == 3 && s_vs_mode == 2 && !vs_old20()) {   /* (B20; B21: any from 1 to 50, one by one -- TT_VS_OLD21=1: 1/5/10/15/20) */
        if (vs_old21()) { int k2, j = 0; for (k2 = 0; k2 < 5; k2++) if (s_vs_sv_starts[k2] <= s_vs_sv_start_i) j = k2; s_vs_sv_start_i = s_vs_sv_starts[(j + (d < 0 ? 4 : 1)) % 5]; }
        else s_vs_sv_start_i = (s_vs_sv_start_i - 1 + (d < 0 ? VS_SV_MAXSTART - 1 : 1)) % VS_SV_MAXSTART + 1;
        tt_dbg("[VSMENU] survival: first wave %d\n", s_vs_sv_start_i); return; }
    if (pl == 3) { s_vs_goal_i = (s_vs_goal_i + d + 3) % 3; return; }   /* (rounds to win) */
    if (pl == 4) { int was = s_vs_mode, k; if (!tt_heroes_on() && vs_old19()) return;   /* (B19: Deathmatch -> Troll Battle -> Survival, the open ones) */
        for (k = 0; k < 4; k++) { s_vs_mode = (s_vs_mode + (d < 0 ? 3 : 1)) % 4; if (vs_mode_open(s_vs_mode)) break; }   /* (B28: 4, Conquest open from its own item only) */
        if (was == 1 && s_vs_mode != 1) { s_vs_hero[0] = 0; s_vs_hero[1] = 1; s_vs_hero[2] = 2; s_vs_hero[3] = 3; } vs_fix(); tt_dbg("[VSMENU] mode: %s\n", s_vs_modes[s_vs_mode]); return; }   /* (1.9.9) the mode */
    if (pl == 2 && vs_b7_on()) {   /* (block 7: the mode's arenas, then Random) */
        int l[VS_NARENA], n = vs_arena_list(l), p = n, k;
        for (k = 0; k < n; k++) if (l[k] == s_vs_arena && !s_vs_arena_rand) p = k;
        p = (p + d + 2 * (n + 1)) % (n + 1); s_vs_arena_rand = p == n; if (p < n) s_vs_arena = l[p];
        vs_fix(); tt_dbg("[VSMENU] arena: %s\n", s_vs_arena_rand ? "Random" : s_vs_arenas[s_vs_arena].name); return;
    }
    if (pl == 2) { int k; for (k = 0; k < VS_NARENA; k++) { s_vs_arena = (s_vs_arena + d + VS_NARENA) % VS_NARENA; if (vs_arena_mode(s_vs_arena) == s_vs_mode && vs_arena_ok(s_vs_arena)) break; } vs_fix(); return; }   /* (the arena row: the mode's) */
    h = s_vs_hero[pl];
    for (k = 0; k < VS_NHERO; k++) { h = (h + d + VS_NHERO) % VS_NHERO; if (vs_hero_ok(pl, h)) { s_vs_hero[pl] = h; vs_fix(); return; } }
}
/* (The128ReBits v2) the picks kept: [Versus] p1_hero..p4_hero (the heroes' names), arena (the level), rounds (3, 5, 7),
 * mode (0 Deathmatch, 1 Troll Battle) -- read when the Versus menu opens, written as they change and at Start */
static void vs_picks_load(void)
{
    char ini[MAX_PATH], v[32], key[12]; int pl, h, i;
    coop_ini(ini, sizeof ini);
    i = (int)GetPrivateProfileIntA("Versus", "mode", 0, ini); s_vs_mode = i >= 1 && i <= 2 && vs_mode_open(i) ? i : 0;
    if (vs_svm()) s_vs_mode = 2;   /* (B22) */
    if (vs_cqm()) s_vs_mode = 3;   /* (B28) */
    i = (int)GetPrivateProfileIntA("Versus", "rounds", 5, ini); s_vs_goal_i = i == 3 ? 0 : i == 7 ? 2 : 1;
    i = (int)GetPrivateProfileIntA("Versus", "arena", -1, ini);
    if (vs_svm()) i = (int)GetPrivateProfileIntA("Versus", "survival_arena", i, ini);   /* (B22: its own) */
    if (vs_cqm()) i = (int)GetPrivateProfileIntA("Versus", "conquest_arena", 9, ini);   /* (B28: its own) */
    for (h = 0; h < VS_NARENA; h++) if (s_vs_arenas[h].level == i) s_vs_arena = h;
    s_vs_arena_rand = vs_b7_on() && GetPrivateProfileIntA("Versus", "arena_random", 0, ini) == 1;   /* (block 7) */
    s_vs_sv_solo = GetPrivateProfileIntA("Versus", "survival_solo", 0, ini) == 1;   /* (B20) */
    i = (int)GetPrivateProfileIntA("Versus", "survival_start", 1, ini); s_vs_sv_start_i = i >= 1 && i <= VS_SV_MAXSTART ? i : 1;   /* (B21: the wave itself) */
    for (pl = 0; pl < 4; pl++) {
        snprintf(key, sizeof key, "p%d_hero", pl + 1);
        GetPrivateProfileStringA("Versus", key, "", v, sizeof v, ini);
        for (h = 0; h < VS_NHERO; h++) if (!_stricmp(v, s_vs_heroes[h][0])) s_vs_hero[pl] = h;
    }
    vs_fix();
}
static void vs_picks_save(void)
{
    char ini[MAX_PATH], v[16], key[12]; int pl;
    coop_ini(ini, sizeof ini);
    for (pl = 0; pl < 4; pl++) { snprintf(key, sizeof key, "p%d_hero", pl + 1); WritePrivateProfileStringA("Versus", key, s_vs_heroes[s_vs_hero[pl]][0], ini); }
    snprintf(v, sizeof v, "%d", s_vs_arenas[s_vs_arena].level); WritePrivateProfileStringA("Versus", vs_svm() ? "survival_arena" : vs_cqm() ? "conquest_arena" : "arena", v, ini);   /* (B22; B28) */
    if (vs_b7_on()) WritePrivateProfileStringA("Versus", "arena_random", s_vs_arena_rand ? "1" : "0", ini);   /* (block 7) */
    snprintf(v, sizeof v, "%d", 3 + 2 * s_vs_goal_i); WritePrivateProfileStringA("Versus", "rounds", v, ini);
    if (!vs_svm() && !vs_cqm()) { snprintf(v, sizeof v, "%d", s_vs_mode); WritePrivateProfileStringA("Versus", "mode", v, ini); }   /* (B22: the Versus menu's mode kept) */
    if (!vs_old20()) { WritePrivateProfileStringA("Versus", "survival_solo", s_vs_sv_solo ? "1" : "0", ini);   /* (B20) */
        snprintf(v, sizeof v, "%d", s_vs_sv_start_i); WritePrivateProfileStringA("Versus", "survival_start", v, ini); }
}
/* the match asked for (twotowers_manual.c at the new game) */
int tt_vs_cq_side_menu(void);   /* (FIN9) */
int tt_vs_survival(void);
static const char *vs_hero_raw(int pl)   /* (TT_VS_HERO1..4: test runs; a test run of three or four without HERO3/4: players 1 and 2's) */
{
    char nm[16]; const char *e;
    pl &= 7;
    snprintf(nm, sizeof nm, "TT_VS_HERO%d", pl + 1); e = getenv(nm);
    if (e) return e;
    if (pl == 1 && tt_vs_survival() && tt_vs_sv_solo())
        return !_stricmp(vs_hero_raw(0), "legolas") ? "aragorn" : "legolas";
    if (pl < 2 && tt_vs_cq_side_menu() >= 0) { int v = tt_vs_cq_side_menu(), c = tt_vs_cq_class();   /* (CQ3) the class's body */
        if (pl == 0 && c == 1) return v ? "urukarcher" : "rohanarcher";
        if (pl == 0 && c == 2) return v ? "scout" : "rohanwarrior";
        return pl == 0 ? (v ? "urukhai" : "rohanwarrior") : (v ? "lurtz" : "aragorn"); }   /* (FIN9) the side's soldier, its hero the twin */
    if (pl >= 4) return vs_hero_raw(pl - 4);   /* (B12: players 5-8 as 1-4) */
    if (pl >= 2 && !tt_vs_menu_on) return vs_hero_raw(pl - 2);
    return s_vs_heroes[s_vs_hero[pl]][0];
}
/* (B18) the yard troll: the cave troll ("troll") to the game, his look apart (tt_vs_hero_yard, heroes.c) */
int tt_vs_hero_yard(int pl) { const char *r = vs_hero_raw(pl); return r && !_stricmp(r, "yardtroll") && !getenv("TT_VS_OLD18"); }
const char *tt_vs_hero_name(int pl)
{
    if (pl >= 2 && pl < 4 && tt_vs_cq_party()) {
        static const char *const party[] = { "aragorn", "legolas", "gimli" };
        const char *player = vs_hero_raw(0);
        int i, selected = 0;
        for (i = 0; i < 3; ++i) {
            if (!_stricmp(player, party[i])) continue;
            if (selected++ == pl - 2) return party[i];
        }
    }
    const char *r = vs_hero_raw(pl);
    return r && !_stricmp(r, "yardtroll") ? "troll" : r;
}
/* (C1, 2.0.1's) a match of three or four starting: players 3's and 4's heroes to the co-op's picks (tt_coop_px_char, heroes.c) */
static void vs_px_picks(void)
{
    extern char tt_coop_px_selected[2][32]; int k;
    if (!s_vsmenu || tt_vs_n() < 3) return;
    for (k = 0; k < 2; k++) snprintf(tt_coop_px_selected[k], 32, "%s", tt_vs_hero_name(2 + k));
    tt_dbg("[VSMENU] %d players: player 3 %s, player 4 %s (to the co-op's picks)\n", tt_vs_n(), tt_vs_hero_name(2), tt_vs_hero_name(3));
}
int tt_vs_mode(void) { const char *e = getenv("TT_VS_MODE"); return e ? atoi(e) : 0; }   /* (Find the Shield: TT_VS_MODE=1, testing only) */
int tt_vs_troll_mode(void) { return getenv("TT_VS_TROLL") ? 1 : s_vs_mode == 1; }   /* (1.9.9) Troll Battle */
int tt_vs_survival(void) { return getenv("TT_VS_TROLL") ? 0 : getenv("TT_VS_SURVIVAL") ? 1 : s_vs_mode == 2 && !vs_old19() && tt_newmodes_on(); }   /* (B19) Survival */
int tt_vs_conquest(void) { const char *e = getenv("TT_VS_CONQUEST"); if (e) return atoi(e) == 1; return tt_vs_menu_on && s_vs_mode == 3 && vs_cqm() && tt_newmodes_on(); }   /* (B28) Conquest: from its own menu item (TT_VS_CONQUEST=1 for the bots) */
int tt_vs_surv_best(int waves)   /* (B19) the waves survived: the best on record before ([Versus] survival_best); a better one kept */
{
    char ini[MAX_PATH], v[16]; int best;
    coop_ini(ini, sizeof ini); best = (int)GetPrivateProfileIntA("Versus", "survival_best", 0, ini);
    if (waves > best) { snprintf(v, sizeof v, "%d", waves); WritePrivateProfileStringA("Versus", "survival_best", v, ini); }
    tt_dbg("[SURV] record: %d waves before, %d now\n", best, waves);
    return best;
}
int tt_vs_arena_level(void) { const char *e = getenv("TT_VS_ARENA"); return e ? atoi(e) : s_vs_arenas[s_vs_arena].level; }   /* (the game's level index, table 0x17B7A4) */
/* (C6S) the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions */
static int c6s_on(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDC6S") == NULL; return v; }
const char *tt_cq_faction_at(int level, int villain)
{
    int g = 1, b = 0;   /* good: 0 Rohan, 1 the Fellowship, 2 the Last Alliance; evil: 0 Isengard, 1 Moria, 2 Mordor */
    if (level >= 6 && level <= 11) g = 0, b = 0;   /* (Rohan's fields and Helm's Deep) */
    else if (level == 2 || level == 3) g = 1, b = 1;   /* (Moria's gate, Balin's tomb) */
    else if (level == 1) g = 1, b = 2;   /* (Weathertop: the Nazgul) */
    else if (level == 0) g = 2, b = 2;   /* (Mount Doom: the prologue) */
    else if (level == 4 && !getenv("TT_VS_OLDCQX")) g = 0, b = 0;   /* (CQX, 2026-12-01: Amon Hen made from scratch is Rohan against Isengard) */
    if (villain) return b == 0 ? "ISENGARD" : b == 1 ? "MORIA" : "MORDOR";
    return g == 0 ? "ROHAN" : g == 1 ? tt_mode_text("FELLOWSHIP", "COMUNIDAD") : tt_mode_text("LAST ALLIANCE", "ULTIMA ALIANZA");
}
static int c6s_menu(void) { return c6s_on() && s_vs_mode == 3 && vs_cqm() && !vs44_cqclassic(); }   /* (simple Conquest's menu) */
static const char *c6s_menu_faction(int villain) { return tt_cq_faction_at(s_vs_arenas[s_vs_arena].level, villain); }
/* (FIN9) simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid */
static int fin9_on(void) { return c6s_menu() && !getenv("TT_VS_OLDFIN9"); }
static int fin9_side(void) { return !!vs_villain_name(s_vs_heroes[s_vs_hero[0]][0]); }
int tt_vs_cq_side_menu(void) { return tt_vs_menu_on && !getenv("TT_VS_CONQUEST") && fin9_on() ? fin9_side() : -1; }
/* (2.1) the Co-op menu as the online host reaches it (Start Game in the Online menu): only what this game's look is -- the players,
 * bots, devices and controls are the online game's own (each machine's own controller settings), not this menu's */
static const Row s_coop_online[] = {
    { "Player Icons:", GFX_COOP + CO_ICONS, K_COLS, { "Off", "On" } },
    { "Camera Zoom:", GFX_COOP + CO_ZOOM, K_COLS, { "Off", "Normal", "Wide" } },
};
static const Row *cm_rows(int *n) { if (!s_netmenu && !s_vsmenu && tt_net_coop_flow()) { *n = (int)(sizeof s_coop_online / sizeof s_coop_online[0]); return s_coop_online; } if (s_netmenu) { *n = (int)(sizeof s_netrows / sizeof s_netrows[0]); return s_netrows; } if (s_vsmenu) { *n = (int)(sizeof s_vsrows / sizeof s_vsrows[0]); return s_vsrows; } *n = (int)(sizeof s_coop / sizeof s_coop[0]); return s_coop; }
static int cm_ntop(void) { if (s_netmenu) { int st = tt_net_lobby_state(); return st == 2 ? 1 : 2; } return s_vsmenu ? 1 : 2; }
static int net_type_row(void) { int r; if (!s_netmenu || s_page != PG_COOPMENU || tt_net_lobby_state() != 0) return -1; r = s_sel - cm_ntop(); return r == 5 || r == 6 ? r : -1; }   /* (2.1) the Online menu's address or port row chosen, not yet hosting or joined */
static const char *cm_top(int i)
{
    if (s_netmenu) { int st = tt_net_lobby_state(); return st == 0 ? (i ? "Join Game" : "Host Game") : st == 1 ? (i ? "Leave" : "Start Game") : st == 3 ? (i ? "Leave" : tt_net_lobby_ready() ? "Not Ready" : "Ready") : "Leave"; }
    return s_vsmenu ? "Start Match" : s_cm_top[i];
}   /* (1.9.8: "Start Match", its own words -- "Start" is the button's name in the languages) */
#define CM_TITLEY 22               /* the title, then New Game and Load Game, in the middle at the top, in the main menu's font
                                    * (its table's elements 8..11 at 0x432728: their x, width and font kept) */
#define CM_TOPY 62
#define CM_TOPSTEP 36
#define MM_EL(i) (0x432728u + (uint32_t)(i) * EL_SIZE)
#define CM_ROWY (s_vsmenu ? 128 : 150)
#define CM_STEP (s_netmenu ? 33 : s_vsmenu ? 23 : 38)   /* (2.1: the Online menu's eight rows, closer; v2: Versus' twelve, closer still) */
static int cm_nrows(void) { int n; cm_rows(&n); return n; }
/* (2.1) the Co-op menu's rows scroll: seven shown (clear of Help), the chosen one kept in view */
#define CM_SHOWN 7
static int s_cm_rtop;
static int cm_rtop(int nr)
{
    int rs = s_sel - cm_ntop();
    if (s_netmenu || s_vsmenu || nr <= CM_SHOWN) { s_cm_rtop = 0; return 0; }
    if (rs >= 0 && rs < s_cm_rtop) s_cm_rtop = rs;
    if (rs >= s_cm_rtop + CM_SHOWN) s_cm_rtop = rs - CM_SHOWN + 1;
    if (s_cm_rtop > nr - CM_SHOWN) s_cm_rtop = nr - CM_SHOWN; if (s_cm_rtop < 0) s_cm_rtop = 0;
    return s_cm_rtop;
}
#define CM_N (cm_ntop() + cm_nrows())
static DWORD s_drawn;            /* the Options page last drawn (ticks) */
static volatile unsigned s_frames, s_drawn_frame;   /* (1.9.3) the game's frames, and the last with Options drawn */
static uint32_t s_mem;           /* our elements and words, in the game's memory */
#define MEM_SIZE 0x14000u
#define MAX_EL   240   /* (v2: the Versus character select's pictures and cards) */
static int s_nel;
static uint32_t s_txt;           /* next free word */

/* (signed: the stamp is the tick | 1, a millisecond ahead of the clock while
 * it reads the same -- 15 ms at a time on Windows -- and unsigned that read
 * as four billion ms ago: the page "closed" and reset to General Options
 * many times a second, and the pad went to the game's page) */
static int since_drawn(void) { return (int)(GetTickCount() - s_drawn); }
static int opt_up(void) { return s_drawn && since_drawn() < 400; }
int tt_opt_up(void) { return opt_up(); }
static int ours(void) { return opt_up() && s_page != PG_GENERAL; }
int tt_opt_ours(void) { return ours(); }

extern int tt_tr16(const char *en, uint16_t *out, int max); extern int tt_tr16n(const char *en, uint16_t *out, int max); extern int tt_tr16s(const char *tmpl, const char *a1, uint16_t *out, int max);
static uint32_t word(const char *t)
{
    uint32_t a = s_txt;
    uint16_t u[256];
    const char *sep = strchr(t, '\x01');   /* (1.9.8) "template\x01name": the template's {1} the name (dev_text) */
    int i, n;
    if (sep) { char tm[200]; snprintf(tm, sizeof tm, "%.*s", (int)(sep - t), t); n = tt_tr16s(tm, sep + 1, u, 256); }
    else n = tt_tr16n(t, u, 256);   /* in the chosen language (lang.c; its numbers kept: tt_tr16n) */
    for (i = 0; i < n; i++) G16(a + 2 * i) = u[i];
    G16(a + 2 * i) = 0;
    s_txt += (uint32_t)(2 * i + 2 + 2) & ~3u;
    return a;
}
static uint32_t el_from(uint32_t tmpl)
{
    uint32_t e, i;
    if (s_nel >= MAX_EL) return 0;
    e = s_mem + (uint32_t)s_nel++ * EL_SIZE;
    for (i = 0; i < EL_SIZE; i += 4) G32(e + i) = G32(tmpl + i);
    G8(e + 0x24) = 1;
    return e;
}
static void draw(uint32_t e) { if (e) tt_gcall(0x000C8940u, e, 0, NULL); }
static void text_el(uint32_t tmpl, int x, int y, int w, uint32_t col, const char *t)
{
    uint32_t e = el_from(tmpl);
    if (!e) return;
    G32(e + 8) = (uint32_t)x; G32(e + 0xC) = (uint32_t)y;
    if (w > 0) G32(e + 0x10) = (uint32_t)w;
    G32(e + 0x20) = col;
    G32(e + 0x34) = word(t);
    draw(e);
}
/* a marker (flower, or the ring on the chosen row) with its middle at (cx, cy) */
static void marker(int cx, int cy, int ring)
{
    uint32_t base = G32(T_BG + 0xB8), e1 = el_from(T_MARK1), e2 = el_from(T_MARK2);
    if (!e1 || !e2 || base < 0x10000u) return;
    G32(e1 + 8) = G32(e2 + 8) = (uint32_t)(cx - 32);
    G32(e1 + 0xC) = G32(e2 + 0xC) = (uint32_t)(cy - 32);
    G32(e1 + 0xB8) = base + (ring ? 0x60u : 0xA0u);
    G32(e2 + 0xB8) = base + (ring ? 0x40u : 0x80u);
    if (ring && (s_page == PG_COOPMENU || s_page == PG_COOP) && !getenv("TT_COOP_RINGOVER")) {   /* (co-op pages: the ring drawn over the
        * words hid the chosen one -- the game draws markers after text, whatever the order -- so there it is smaller, 36
        * units, just left of the word: cx is the word's x + 64 here) TT_COOP_RINGOVER: as before */
        G32(e1 + 8) = G32(e2 + 8) = (uint32_t)(cx - 64 - 38);
        G32(e1 + 0xC) = G32(e2 + 0xC) = (uint32_t)(cy - 18);
        G32(e1 + 0x10) = G32(e2 + 0x10) = 36; G32(e1 + 0x14) = G32(e2 + 0x14) = 36;
    }
    draw(e1); draw(e2);
}

static const Row *rows(int *n)
{
    if (s_page == PG_DISPLAY) { *n = NROWS(s_display); return s_display; }
    if (s_page == PG_COOPMENU) { coop_devices_load(); return cm_rows(n); }
    if (s_page == PG_COOP) { coop_devices_load(); *n = NROWS(s_coop_page); return s_coop_page; }
    if (s_page == PG_ONLINE) { coop_devices_load(); *n = NROWS(s_online_page); return s_online_page; }
    if (s_page == PG_P2CTL) {
        if (!s_np2ctl) {   /* a row per button (players 2-4's controllers have no keys), then Reset */
            static const char *const rl[3] = { "Reset P2 Controls", "Reset P3 Controls", "Reset P4 Controls" };
            int i;
            for (i = 0; i < P2BTN_N; i++) { Row w = { s_bind_label[i], i, K_BIND2, { 0 } }; s_p2ctl[s_np2ctl++] = w; }
            { Row w = { rl[s_ctl_player - 2], 0, K_RESET2, { 0 } }; s_p2ctl[s_np2ctl++] = w; }
        }
        *n = s_np2ctl; return s_p2ctl;
    }
    if (s_page == PG_GAME) { *n = NROWS(s_game_page); return s_game_page; }
    if (s_page == PG_CONTROLS) {
        if (!s_nctl) {   /* the settings, then a row per action, then Reset */
            int i;
            for (i = 0; i < NROWS(s_controls) && i < 8; i++) s_ctl_all[s_nctl++] = s_controls[i];
            for (i = 0; i < BIND_N_; i++) { Row w = { s_bind_label[i], i, K_BIND, { 0 } }; s_ctl_all[s_nctl++] = w; }
            { Row w = { "Reset Controls", 0, K_RESET, { 0 } }; s_ctl_all[s_nctl++] = w; }
        }
        *n = s_nctl; return s_ctl_all;
    }
    *n = 0;
    return NULL;
}
static volatile int s_cap;          /* a key being taken for s_sel's action: 1 waiting, 2 waiting for every key to be let go */
/* one of the co-op pages is up (the first page, which leads to Co-op Options, Co-op Options, the Co-op menu, player 2's controls) and no
 * key is being taken: every controller drives it (menus.c merges them; a playtest: only player 1's did) */
int tt_opt_coop_page(void) { return ours() && !s_cap && (s_page == PG_HUB || s_page == PG_COOP || s_page == PG_COOPMENU || s_page == PG_P2CTL || s_page == PG_ONLINE); }
static unsigned char s_cap_held[256];
#define ROW_Y0   28
#define ROW_STEP 52
#define ROW_SHOWN 7
static const int s_colx[3] = { 222, 340, 466 };   /* (the game's 191, 309, 435, moved over for longer names) */

/* a row's value(s) at height y (sel: the chosen row) */
static void draw_value(const Row *w, int y, int sel)
{
    int k, cnt = w->kind >= K_BIND ? 0 : opt_count(w->gfx), cur = w->kind >= K_BIND ? 0 : opt_get(w->gfx);
    if (w->kind == K_DEV) {   /* (1.9.6) a player's device */
        char v[120];
        dev_text(w->gfx, v, sizeof v);
        text_el(T_VALUE, s_colx[0] - 8, y, 0, COL_OFF, "<");
        text_el(T_VALUE, s_colx[0] + 12, y, 340, sel ? COL_ON : COL_OFF, v);
        text_el(T_VALUE, 585, y, 40, COL_OFF, ">");
    } else if (w->kind == K_BIND) {
        /* its keys, and (a button) the controller's button for it */
        char v[96];
        if (sel && s_cap == 1) snprintf(v, sizeof v, "Press a key...  (Esc: cancel, Delete: clear)");
        else xbox_BindFormatKeys(w->gfx, v, sizeof v);
        text_el(T_VALUE, 222, y, sel && s_cap == 1 ? 400 : 260, sel && s_cap == 1 ? COL_ON : COL_OFF, v);
        if (!(sel && s_cap == 1)) {
            if (xbox_BindIsButton(w->gfx)) {
                snprintf(v, sizeof v, sel ? "< %s >" : "%s", xbox_BindPadName(xbox_BindPad(w->gfx)));
                text_el(T_VALUE, 490, y, 140, sel ? COL_ON : COL_OFF, v);
            } else if (w->gfx >= 20 && w->gfx <= 23) text_el(T_VALUE, 490, y, 140, COL_OFF, "R Stick");
            else if (w->gfx == 24) text_el(T_VALUE, 490, y, 140, COL_OFF, "Stick");
            else text_el(T_VALUE, 490, y, 140, COL_OFF, "L Stick");
        }
    } else if (w->kind == K_BIND2) {   /* player 2's controller: the button on it that does this */
        char v[48];
        snprintf(v, sizeof v, sel ? "< %s >" : "%s", xbox_BindPadName(xbox_BindPadP(s_ctl_player, w->gfx)));
        text_el(T_VALUE, 300, y, 220, sel ? COL_ON : COL_OFF, v);
    } else if (w->kind == K_RESET || w->kind == K_RESET2) {
        if (sel) marker(250, y + 17, 1);
    } else if (w->kind == K_PAGE) {
        text_el(T_VALUE, s_colx[0], y, 300, sel ? COL_ON : COL_OFF, "Press A");
    } else if (w->kind == K_COLS) {
        for (k = 0; k < cnt && k < 3; k++) {
            if (k == cur) marker(s_colx[k] + 64, y + 17, sel);
            text_el(T_VALUE, s_colx[k], y, 0, COL_OFF, w->names[k] ? w->names[k] : "");
        }
    } else if (w->kind == K_CYCLE) {
        /* the choice in the middle, arrows either side */
        if (cur >= 0 && cur < 24) {
            marker(s_colx[1] + 64, y + 17, sel);
            text_el(T_VALUE, s_colx[1], y, 0, COL_OFF, w->names[cur] ? w->names[cur] : xbox_GfxItemName(w->gfx, cur));
        }
        text_el(T_VALUE, s_colx[0], y, 0, COL_OFF, "<");
        text_el(T_VALUE, s_colx[2], y, 0, COL_OFF, ">");
    } else {
        uint32_t b = el_from(T_BAR);
        if (b) { G32(b + 8) = 230; G32(b + 0xC) = (uint32_t)y; draw(b); }
        if (cnt > 1) marker(262 + (317 * cur) / (cnt - 1), y + 25, sel);
    }
}
static void draw_pad_line(int y);
/* a line in the main menu's font (a copy of its New Game element: x, width and font as the game has them) at y */
static void mm_text(int y, uint32_t col, const char *t)
{
    uint32_t e = el_from(MM_EL(8));
    if (!e) return;
    G32(e + 0xC) = (uint32_t)y;
    G32(e + 0x20) = col;
    G32(e + 0x34) = word(t);
    draw(e);
}
/* ---- (The128ReBits v2) the Versus menu as a character select: a grid of the heroes' pictures, a card per player, the
 * match's settings at the right. [Versus] text_menu=1 (or TT_VS_TEXTMENU=1): the list of rows as before.
 * The players choose in turn (the controllers are merged on this page, menus.c: one cursor moves at a time, in the
 * colour of the player choosing); A takes the hero and passes to the next player; B gives the last choice back (none:
 * back to the main menu, as before); Start, or Start Match, begins with what is chosen, checked once more (vs_fix). The
 * mouse: a picture chooses for the player whose turn it is, a card makes it that player's turn, a setting's left half
 * goes back and its right half on. The pictures: tt_vs_portrait_pixels (heroes.c) -- the game's own art, or the
 * player's versus\portraits\<name>.bmp; a hero with neither shows his name ---- */
static int s_vg = -1, s_vg_turn, s_vg_ready[4], s_vg_cur, s_vg_focus, s_vg_row;
static int s_vg_help, s_vg_lock, s_vg_lock_d;   /* (B10b) the rules shown; a choice not open shown (1 Heroes vs Villains, 2 2 vs 2 in Troll Battle, 3 Troll Battle) */
static const uint32_t s_vg_col0[4] = { 0xFF3C50E8u, 0xFFF08C4Au, 0xFF58C858u, 0xFF3CC8F0u };   /* the players' colours (A B G R, as the game's) */
/* (2.0.4) in a team mode (2 vs 2, Heroes vs Villains, 4 vs 4) each player in his side's colour, as in the match: team 1
 * (players 1 and 3) orange, team 2 (players 2 and 4) red. TT_VS_OLDCOLS / TT_VS_OLDMENUCOL: the four colours always */
int tt_vs_team_mode(void);
static uint32_t vg_pcol(int k) { k &= 3; if (tt_vs_team_mode() && !getenv("TT_VS_OLDCOLS") && !getenv("TT_VS_OLDMENUCOL")) return (k & 1) ? 0xFF2828FFu : 0xFF1888FFu; return s_vg_col0[k]; }   /* (the match's own red and orange, to the shade) */
#define VG_X0 14                /* the grid: 5 across, 64-unit pictures 68 apart */
#define VG_Y0 64
static int vg_compact(void);   /* (U203) 24 heroes and Random: 6 across at 56 (the 5th row ran under the players' cards) */
static int vg_seven(void);
static int vg_eight(void);
#define VG_PITCH (vg_eight() ? 45 : vg_seven() ? 50 : vg_compact() ? 56 : 68)
#define VG_CELL (vg_eight() ? 41 : vg_seven() ? 46 : vg_compact() ? 52 : 64)
#define VG_COLS (vg_eight() ? 8 : vg_seven() ? 7 : vg_compact() ? 6 : 5)
#define VG_PX 392               /* the settings' column (the Start marker left of it, clear of the grid) */
#define VG_PY 64
#define VG_PSTEP 24
#define VG_NROW 10
#define VG_CY 346               /* the players' cards: the player, his control, his hero, ready or not */
#define VG_CW 148
#define VG_CH 82
static int vm_on(void), vm_cx(int k), vm_cw(void), vm_cy(void), vm_ch(void), vm_gcols(void), vm_gpitch(void), vm_gcell(void);   /* (2.0.6) the page drawn anew: menu_modes.inc */
static void vm_draw(void);
static const char *const s_vg_rowname[VG_NROW] = { "Start Match", "Players:", "Arena:", "Rounds:", "Mode:", "Camera:", "P1:", "P2:", "P3:", "P4:" };
static int vg_on(void)
{
    if (s_vg < 0) {
        char ini[MAX_PATH]; const char *e = getenv("TT_VS_TEXTMENU");
        coop_ini(ini, sizeof ini);
        s_vg = e ? atoi(e) == 0 : GetPrivateProfileIntA("Versus", "text_menu", 0, ini) != 1;
        tt_dbg("[VSGRID] the Versus menu: %s\n", s_vg ? "the character select" : "the list (text_menu=1)");
    }
    return s_vg;
}
static int vg_n(void);
static int vg_side_row(int r)   /* (CQXM) Use the spare Rounds row for Side when Army is shown. */
{
    return r == (vs_cqxm_on() ? 3 : 1) && c6s_menu();
}
static int vg_class_row(int r)   /* (CQ3) simple Conquest's Class in the Camera row's place (hidden there) */
{
    return r == 5 && vs_cqxm_on() && c6s_menu() && !getenv("TT_VS_OLDCQ3");
}
/* (B22) the Survival menu: no Mode row, no rows for players not playing; the rest packed up */
static int vg_hide(int i)
{
    if (vg_class_row(i)) return 0;   /* (CQ3) */
    if (vs_cqxm_on()) {   /* (CQXM) Show Army and keep Side when enabled. */
        if (i == 1) return 0;
        if (i == 3) return !vg_side_row(i);
    }
    if (vs_cqm() && (i == 3 || (i == 5 && !vs44_cqclassic()))) return 1;
    if (vs_cqm() && !vs44_cqclassic() && i == 1 && !c6s_menu()) return 1;   /* (C6S: shown as "Side:") */
    return (vs_svm() || vs_cqm()) && ((i == 4 && !vs44_menu_diff(s_vs_mode)) || (i >= 6 && i - 6 >= vg_n()));
}
static int vg_vy(int i) { int k, v = 0; for (k = 0; k < i; k++) if (!vg_hide(k)) v++; return VG_PY + v * VG_PSTEP; }
static int vg_n(void) { if (s_vs_mode == 3 && vs_cqm() && !vs44_cqclassic()) return 1;
    if (s_vs_mode == 2 && s_vs_sv_solo && !vs_old20() && !getenv("TT_VS_OLD21")) return 1;   /* (B21) Survival alone: one player in the menu */
    if (s_vs_mode != 0) return 2; vs_format_load(); return s_vs_format == 0 ? 2 : s_vs_format == 2 ? 3 : 4; }
static int vg_list(int *out) { int h, n = 0; for (h = 0; h < VS_NHERO; h++) if (vs_hero_mode_ok(1, h)) out[n++] = h; return n; }   /* (the mode's heroes; block 8: the other side's dimmed) */
static int vg_pos(int h) { int l[VS_NHERO], n = vg_list(l), i; for (i = 0; i < n; i++) if (l[i] == h) return i; return 0; }
static int vg_compact(void) { static int off = -1; int l[VS_NHERO]; if (off < 0) off = getenv("TT_VS_OLDGRID") != NULL; return !off && vg_list(l) + 1 > 20; }
static int vg_seven(void) { int l[VS_NHERO]; return vg_compact() && vg_list(l) + 1 > 30; }   /* (2.0.6) a sixth row would run under the players' cards: 7 across at 48 */
static int vg_eight(void) { return vm_on() && vg_compact(); }   /* (2.0.6) the new page has two lines of text under the grid: 8 across, five rows at most */
static void vg_reset(void)
{
    s_vg_turn = 0; s_vg_focus = 0; s_vg_row = 0; s_vg_help = 0; s_vg_lock = 0;
    memset(s_vg_ready, 0, sizeof s_vg_ready);
    s_vg_cur = vg_pos(s_vs_hero[0]);
    vs42_record_arena = -2;
}
/* B kept on the page (a choice to give back, or the settings to leave): menus' B (tt_opt_filter) goes to the main menu */
static int vg_b_local(void)
{
    int k, np;
    if (!s_vsmenu || !vg_on()) return 0;
    if (fin9_on()) return s_vg_help;   /* (FIN9) B: back to the main menu */
    if (s_vg_focus == 1 || s_vg_help) return 1;
    for (k = 0, np = vg_n(); k < np; k++) if (s_vg_ready[k]) return 1;
    return 0;
}
/* the pictures: a 64 x 64 swizzled 32-bit texture each, made once -- a copy of the Options markers' texture object and
 * header (64 x 64) with our own pixels, as the background's (draw_coopmenu); never written again (the renderer knows a
 * texture by a few hundred of its bytes: one changed in place may not show). [VS_NHERO]: white, for frames and panels */
/* (2.0.4) the menu's pictures in textures_custom's folders (Versus menu/<hero>, Versus menu/Arena - <arena>): once each, while
 * Ultra textures (custom) is on -- a picture of yours there, by its ID, replaces it (tt_texcat_watch, nv2a_sw3d.inc) */
static void vg_tc_watch(uint32_t obj, const char *name)
{
    extern int tt_texcat_watch(uint32_t data_off, const char *name); static uint32_t done[96]; static int nd; int k; uint32_t blk;
    for (k = 0; k < nd; k++) if (done[k] == obj) return;
    blk = G32(obj + 0x10); if (!blk) return;
    if (tt_texcat_watch(G32(blk + 0x30), name) && nd < 96) done[nd++] = obj;
}
static uint32_t s_vg_tex[VS_NHERO + 1]; static signed char s_vg_tex_st[VS_NHERO + 1];
static int s_vg_made;                               /* (2.0.6) a character's picture made this frame: the next waits its own (each reads a level's file) */
extern int tt_picture_ready(const char *n), tt_figure_ready(const char *n), tt_pictures_next(int make);   /* (heroes.c) kept on the disc already: no wait */
static uint32_t ro_tex_have(const char *vskey);     /* (2.0.6, roster.inc) the campaign's select has made it already */
static uint32_t vg_tex_have(const char *vskey) { int i; for (i = 0; i < VS_NHERO; i++) if (s_vg_tex_st[i] == 1 && !strcmp(s_vs_heroes[i][0], vskey)) return s_vg_tex[i]; return 0; }
static uint32_t vg_tex(int i)
{
    if (!s_vg_tex_st[i] && i < VS_NHERO && (s_vg_tex[i] = ro_tex_have(s_vs_heroes[i][0])) != 0) s_vg_tex_st[i] = 1;
    if (!s_vg_tex_st[i] && (i == VS_NHERO || !s_vg_made || tt_picture_ready(s_vs_heroes[i][0]))) {
        extern int tt_vs_portrait_pixels_n(const char *name, int N, uint32_t *out);
        static uint32_t px[128 * 128]; const uint32_t N = i == VS_NHERO ? 64u : 128u;   /* (2.0.6) 128: his bust, clear at any size of window */
        uint32_t base = G32(T_BG + 0xB8), so = base >= 0x80000000u && base < 0x84000000u ? base + 0x40u : 0, sd = so ? G32(so + 0x10) : 0, blk, obj, k;
        s_vg_tex_st[i] = -1;
        if (!(sd >= 0x80000000u && sd < 0x84000000u && G32(sd + 4) == 64u && G32(sd + 8) == 64u)) {
            static int lg; if (!lg++) tt_dbg("[VSGRID] no 64 x 64 texture to copy (marker texture %08X: %u x %u)\n", sd, sd >= 0x80000000u && sd < 0x84000000u ? G32(sd + 4) : 0, sd >= 0x80000000u && sd < 0x84000000u ? G32(sd + 8) : 0);
            return 0;
        }
        if (i == VS_NHERO) { for (k = 0; k < 64u * 64u; k++) px[k] = 0xFFFFFFFFu; }
        else if (s_vg_made |= !tt_picture_ready(s_vs_heroes[i][0]), !tt_vs_portrait_pixels_n(s_vs_heroes[i][0], 128, px)) { tt_dbg("[VSGRID] %s: no picture (his name shown)\n", s_vs_heroes[i][1]); return 0; }
        if (!(blk = xbox_ContiguousAlloc(0x80u + N * N * 4u, 4096u)) || !(obj = xbox_ContiguousAlloc(0x40u, 16u))) return 0;
        for (k = 0; k < 0x80u; k += 4) G32(blk + k) = G32(sd + k);
        G32(blk + 4) = N; G32(blk + 8) = N;
        G32(blk + 0x38) = N == 128u ? (G32(sd + 0x38) & 0xFFu) | 0x07710600u : (G32(sd + 0x38) & ~0xFF00u) | 0x0600u;
        G32(blk + 0x3C) = 0;
        G32(blk + 0x30) = (blk + 0x80u) & 0x03FFFFFFu;
        for (k = 0; k < N * N; k++) G32(blk + 0x80u + 4 * k) = px[k];
        for (k = 0; k < 0x20u; k += 4) G32(obj + k) = G32(so + k);
        G32(obj + 0x10) = blk;
        s_vg_tex[i] = obj; s_vg_tex_st[i] = 1;
        if (i < VS_NHERO) tt_dbg("[VSGRID] %s: picture, texture %08X (format %08X -> %08X)\n", s_vs_heroes[i][1], obj, G32(sd + 0x38), G32(blk + 0x38));
    }
    if (s_vg_tex_st[i] == 1 && i < VS_NHERO) { char nm[64]; snprintf(nm, sizeof nm, "Versus menu/%s", s_vs_heroes[i][1]); vg_tc_watch(s_vg_tex[i], nm); }
    return s_vg_tex_st[i] == 1 ? s_vg_tex[i] : 0;
}
static void vg_quad(uint32_t obj, int x, int y, int w, int h, uint32_t col)
{
    uint32_t e;
    if (!obj || !(e = el_from(T_BG))) return;
    G32(e + 8) = (uint32_t)x; G32(e + 0xC) = (uint32_t)(y * 14 / 15); G32(e + 0x10) = (uint32_t)w; G32(e + 0x14) = (uint32_t)((y + h) * 14 / 15 - y * 14 / 15);   /* (the background's 640 x 448 units; the text's are 640 x 480) */
    { uint32_t tw = G32(G32(obj + 0x10) + 4); if (tw != 128u) tw = 64u; G32(e + 0x18) = tw; G32(e + 0x1C) = tw; }   /* (2.0.6: the characters' pictures are 128) */
    G32(e + 0x20) = col; G32(e + 0xB8) = obj;
    draw(e);
}
static void vg_frame(int x, int y, int w, int h, int t, uint32_t col)
{
    uint32_t o = vg_tex(VS_NHERO);
    vg_quad(o, x, y, w, t, col); vg_quad(o, x, y + h - t, w, t, col);
    vg_quad(o, x, y + t, t, h - 2 * t, col); vg_quad(o, x + w - t, y + t, t, h - 2 * t, col);
}
static void vg_value(int r, char *t, int n)
{
    static const char *const fmt[VS_NFORMAT] = { "1 vs 1", "2 vs 2 (teams)", "Free for all - 3", "Free for all - 4", "Heroes/Villains", "4 vs 4 (teams)" };
    int np = vg_n();
    t[0] = 0;
    if (r == 1 && vs_cqxm_on()) snprintf(t, n, "%s", tt_vs_cqx_menu_size() == 15 ? "15 vs 15" : "10 vs 10");   /* (CQXM) Army size in the grid. */
    else if (vg_side_row(r)) snprintf(t, n, "%s", c6s_menu_faction(vs_villain_name(s_vs_heroes[s_vs_hero[0]][0])));   /* (CQXM) Side's faction. */
    else if (vg_class_row(r)) snprintf(t, n, "%s", cq3_class_name(cq3_menu_class()));   /* (CQ3) */
    else if (r == 1) snprintf(t, n, "%s", s_vs_mode == 3 ? (vs44_cqclassic() ? "1 vs 1" : tt_mode_text("Solo vs army", "Solo vs ejercito")) : s_vs_mode == 1 ? "1 vs 1" : s_vs_mode == 2 ? (s_vs_sv_solo && !vs_old20() ? "Solo" : "P1 + P2") : (vs_format_load(), fmt[s_vs_format]));
    else if (r == 2) {   /* (the column holds some 16 letters: the longer names shortened) */
        const char *a = s_vs_arena_rand && vs_b7_on() ? "Random" : s_vs_arenas[s_vs_arena].name;
        snprintf(t, n, "%s", !strcmp(a, "Road to Helm's Deep") ? "To Helm's Deep" : !strcmp(a, "Hornburg Courtyard") ? "Hornburg" : !strncmp(a, "The ", 4) ? a + 4 : a);
    }
    else if (r == 3 && vs_svm()) snprintf(t, n, "%d", s_vs_sv_start_i);   /* (B22: under "Wave:") */
    else if (r == 3) snprintf(t, n, "%s", s_vs_mode == 2 && !vs_old20() ? vs_sv_start_name() : s_vs_goals[s_vs_goal_i]);
    else if (r == 4 && (vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode)) snprintf(t, n, "%s", vs42_diff_text(s_vs_mode));
    else if (r == 4) snprintf(t, n, "%s", tt_vs_mode_label(s_vs_mode));
    else if (r == 5) snprintf(t, n, "%s", tt_vs_camera_mode() ? "Whole fight" : "Follow player");
    else if (r >= 6) { if (r - 6 >= np) snprintf(t, n, "Not playing"); else { vs_ctrl_load(); snprintf(t, n, "%s", s_vs_ctrls[vs_ctrl_now(r - 6)]); } }
}
/* (The128ReBits v2, block 7) the map selector: while the Arena row is chosen, the mode's arenas' pictures in the heroes'
 * place (tt_vs_arena_pixels, heroes.c: the game's level-select medallions, Isengard's still for Orthanc's two), Random
 * last; left and right as before go through them. The textures made as the heroes' (vg_tex). TT_VS_OLD7=1: as before */
static uint32_t s_vg_atex[VS_NARENA + 1]; static signed char s_vg_atex_st[VS_NARENA + 1];   /* ([VS_NARENA]: Random's) */
static uint32_t vg_atex(int a)
{
    if (!s_vg_atex_st[a]) {
        extern int tt_vs_arena_pixels_n(int level, int N, uint32_t *out);
        static uint32_t px[128 * 128];   /* (2.0.6: 64 before) */
        uint32_t base = G32(T_BG + 0xB8), so = base >= 0x80000000u && base < 0x84000000u ? base + 0x40u : 0, sd = so ? G32(so + 0x10) : 0, blk, obj, k;
        const char *nm = a < VS_NARENA ? s_vs_arenas[a].name : "Random";
        s_vg_atex_st[a] = -1;
        if (!(sd >= 0x80000000u && sd < 0x84000000u && G32(sd + 4) == 64u && G32(sd + 8) == 64u)) return 0;
        if (!tt_vs_arena_pixels_n(a < VS_NARENA ? s_vs_arenas[a].level : -1, 128, px)) { tt_dbg("[B7] %s: no picture (its name shown)\n", nm); return 0; }
        if (!(blk = xbox_ContiguousAlloc(0x80u + sizeof px, 4096u)) || !(obj = xbox_ContiguousAlloc(0x40u, 16u))) return 0;
        for (k = 0; k < 0x80u; k += 4) G32(blk + k) = G32(sd + k);
        G32(blk + 4) = 128u; G32(blk + 8) = 128u;
        G32(blk + 0x38) = (G32(sd + 0x38) & 0xFFu) | 0x07710600u;   /* (2^7 x 2^7, one level) */
        G32(blk + 0x3C) = 0;
        G32(blk + 0x30) = (blk + 0x80u) & 0x03FFFFFFu;
        for (k = 0; k < 128u * 128u; k++) G32(blk + 0x80u + 4 * k) = px[k];
        for (k = 0; k < 0x20u; k += 4) G32(obj + k) = G32(so + k);
        G32(obj + 0x10) = blk;
        s_vg_atex[a] = obj; s_vg_atex_st[a] = 1;
        tt_dbg("[B7] %s: picture, texture %08X\n", nm, obj);
    }
    if (s_vg_atex_st[a] == 1) { char nm[64]; snprintf(nm, sizeof nm, "Versus menu/Arena - %s", a < VS_NARENA ? s_vs_arenas[a].name : "Random"); vg_tc_watch(s_vg_atex[a], nm); }
    return s_vg_atex_st[a] == 1 ? s_vg_atex[a] : 0;
}
static int vg_gallery(void) { return vs_b7_on() && s_vg_focus == 1 && s_vg_row == 2; }
static int vg_gallery_list(int *l, int *cur)   /* the mode's arenas, then Random (VS_NARENA); *cur the chosen one's place */
{
    int n = vs_arena_list(l), i;
    *cur = n;
    for (i = 0; i < n; i++) if (l[i] == s_vs_arena && !s_vs_arena_rand) *cur = i;
    l[n++] = VS_NARENA;
    return n;
}
static void vg_draw_gallery(uint32_t white)
{
    int l[VS_NARENA + 1], cur, n = vg_gallery_list(l, &cur), i, x, y;
    static int logged;
    if (!logged) { logged = 1; tt_dbg("[B7] the arenas' pictures shown: %d (Random last)\n", n); }
    for (i = 0; i < n; i++) {
        uint32_t o = vg_atex(l[i]);
        x = VG_X0 + (i % VG_COLS) * VG_PITCH; y = VG_Y0 + (i / VG_COLS) * VG_PITCH;
        vg_quad(white, x - 2, y - 2, VG_CELL + 4, VG_CELL + 4, 0xFF38424Au);
        if (o) vg_quad(o, x, y, VG_CELL, VG_CELL, 0xFFFFFFFFu);
        else { vg_quad(white, x, y, VG_CELL, VG_CELL, 0xFF14181Cu); text_el(T_VALUE, x - 16, y + 21, VG_CELL + 32, COL_OFF, l[i] < VS_NARENA ? s_vs_arenas[l[i]].name : "Random"); }
    }
    x = VG_X0 + (cur % VG_COLS) * VG_PITCH; y = VG_Y0 + (cur / VG_COLS) * VG_PITCH;
    vg_frame(x - 5, y - 5, VG_CELL + 10, VG_CELL + 10, 4, COL_ON);
    text_el(T_VALUE, VG_X0, VG_Y0 + ((n + VG_COLS - 1) / VG_COLS) * VG_PITCH + 2, VG_COLS * VG_PITCH - 4, COL_ON, s_vs_arena_rand ? "Random" : s_vs_arenas[s_vs_arena].name);
}
/* ---- (The128ReBits v2, B10b) the character select's additions: a Random cell after the heroes (one drawn for the player
 * choosing); Y (the I key, or a click on its hint at the bottom left) fills the places not chosen with the CPU (the level of
 * the CPU already there, else Normal; each a hero of his side not taken) -- all chosen, it changes the bots' level; X (the J
 * key, or a click on Help) the rules; a choice not open shown in grey with its reason. The card of the one choosing says the
 * hero's side. Swap sides / the pause's bot level carried back from the match (vb_after_match).
 * TT_VS_OLD10GRID (Random, Fill), TT_VS_OLD10TEXT (the rules, the reasons) or TT_VS_OLD10: as before */
static void move_sound(void); static void sound(uint32_t id, float pan); static void vg_unready(const int *was, int skip); static int back_y(void);
static int vb_grid_on(void) { return !getenv("TT_VS_OLD10") && !getenv("TT_VS_OLD10GRID"); }
static int vb_text_on(void) { return !getenv("TT_VS_OLD10") && !getenv("TT_VS_OLD10TEXT"); }
static int vb_ncell(int n) { return n + (n > 0 && vb_grid_on()); }
static int vb_random(int n) { return vb_grid_on() && n > 0 && s_vg_cur == n; }
static const char *vb_side(int h)
{
    const char *nm = s_vs_heroes[h][0];
    return !strcmp(nm, "troll") || !strcmp(nm, "ent") || !strcmp(nm, "yardtroll") ? "Giant" : vs_villain_name(nm) ? "Villain" : "Hero";
}

static const char *vg_choice_status(int h, int ready, int choosing, int random)
{
    if (ready) return tt_mode_text("Ready", "Listo");
    if (!choosing) return tt_mode_text("Waiting", "En espera");
    if (h < 0) return tt_mode_text("Choosing", "Eligiendo");
    if (random) return tt_mode_text("Any hero", "Al azar");
    if (s_vs_mode == 3)
        return c6s_menu() ? c6s_menu_faction(vs_villain_name(s_vs_heroes[h][0]))   /* (C6S) */
            : vs_villain_name(s_vs_heroes[h][0]) ? tt_mode_text("Villains", "Villanos") : tt_mode_text("Heroes", "Heroes");
    if (vs_villain_name(s_vs_heroes[h][0])) return tt_mode_text("Villain", "Villano");
    return !strcmp(vb_side(h), "Giant") ? tt_mode_text("Giant", "Gigante") : tt_mode_text("Hero", "Heroe");
}
static int vb_taken(int k, int h) { int j, np = vg_n(); for (j = 0; j < np; j++) if (j != k && s_vg_ready[j] && s_vs_hero[j] == h) return 1; return 0; }
static void vb_fill(void)
{
    int np = vg_n(), k, i, v = 2, filled = 0, any = 0, was[4];
    vs_ctrl_load();
    for (k = 1; k < np; k++) if (s_vs_ctrl[k] > 0) { v = s_vs_ctrl[k]; break; }
    for (k = 1; k < np; k++) {
        int h = s_vs_hero[k];
        if (s_vg_ready[k]) continue;
        if (s_vs_ctrl[k] == 0) vs_ctrl_change(k, v);
        if (!vs_hero_ok(k, h) || vb_taken(k, h)) {
            int lst[VS_NHERO], n = vg_list(lst), first = -1;
            for (i = 0, h = -1; i < n; i++) if (vs_hero_ok(k, lst[i])) { if (first < 0) first = lst[i]; if (!vb_taken(k, lst[i])) { h = lst[i]; break; } }
            if (h < 0) h = first >= 0 ? first : s_vs_hero[k];
        }
        s_vs_hero[k] = h; s_vg_ready[k] = 1; filled++;
        tt_dbg("[UI10B] fill: player %d %s (%s)\n", k + 1, s_vs_heroes[h][1], s_vs_ctrls[vs_ctrl_now(k)]);
    }
    if (filled) {
        memcpy(was, s_vs_hero, sizeof was); vs_fix(); vg_unready(was, -1);
        for (k = 0; k < np && s_vg_ready[k]; k++) { }
        if (k < np) { s_vg_turn = k; s_vg_focus = 0; s_vg_cur = vg_pos(s_vs_hero[k]); }
        else { s_vg_turn = np; s_vg_focus = 1; s_vg_row = 0; }
        vs_picks_save(); sound(0xA9D, -1.0f);
        tt_dbg("[UI10B] fill: %d with the CPU\n", filled);
        return;
    }
    for (k = 1; k < np; k++) if (s_vs_ctrl[k] > 0) { any = 1; vs_ctrl_change(k, v % 4 + 1 - s_vs_ctrl[k]); }
    if (any) { move_sound(); tt_dbg("[UI10B] fill: all chosen, the bots now %s\n", s_vs_ctrls[v % 4 + 1]); }
}
static int vb_lock(int r, int d)   /* (vg_row_change) 1: the change not made, its reason shown */
{
    if (!vb_text_on()) return 0;
    if (r == 1 && s_vg_lock == 1 && d != s_vg_lock_d) { s_vg_lock = 0; move_sound(); return 1; }   /* (back from the one not open) */
    if (r == 1 && s_vs_mode != 0 && !(s_vs_mode == 2 && !vs_old20())) { s_vg_lock = 2; move_sound(); tt_dbg("[UI10B] locked: 2 vs 2 (Troll Battle / Survival)\n"); return 1; }
    if (r == 4 && !tt_heroes_on() && vs_old19()) { s_vg_lock = 3; move_sound(); tt_dbg("[UI10B] locked: Troll Battle (needs Extra heroes)\n"); return 1; }
    if (r == 1 && vs_b8_on() && !vs_hvv_open()) {
        int nx; vs_format_load(); nx = (s_vs_format + d + VS_NFORMAT) % VS_NFORMAT;
        if (nx == VS_HVV && !(s_vg_lock == 1 && s_vg_lock_d == d)) { s_vg_lock = 1; s_vg_lock_d = d; move_sound(); tt_dbg("[UI10B] locked: Heroes vs Villains (needs Extra heroes)\n"); return 1; }
    }
    s_vg_lock = 0;
    return 0;
}
static int vb_lockval(int i, char *t, int n)
{
    if (!s_vg_lock || i != (s_vg_lock == 3 ? 4 : 1)) return 0;
    snprintf(t, n, "%s", s_vg_lock == 1 ? "Heroes/Villains" : s_vg_lock == 2 ? "2 vs 2 (teams)" : "Troll Battle");
    return 1;
}
static void vb_reason(void)
{
    const char *a = NULL, *b = NULL; int lk = 0;
    if (!vb_text_on() || s_vg_focus != 1 || s_vg_help) return;
    if (s_vg_row == 1 && vs_cqxm_on()) return;   /* (CQXM) The Army row has no Side hint. */
    if (vg_class_row(s_vg_row)) {   /* (CQ3) what the class plays like */
        int c = cq3_menu_class();
        a = getenv("TT_VS_OLDCQ3T") ? (c == 1 ? tt_mode_text("Bow, 60 arrows", "Arco, 60 flechas") : c == 2 ? tt_mode_text("Long lunges, hits at reach", "Estocadas largas, golpe a distancia") : tt_mode_text("Sword: tough, hard blows", "Espada: aguante, golpe fuerte"))
            : c == 1 ? tt_mode_text("Bow: refills, strong from afar", "Arco: recarga, fuerte de lejos") : c == 2 ? tt_mode_text("Pike: fells bosses, no shield", "Pica: tumba jefes, sin escudo") : tt_mode_text("Sword: shield, hunts archers", "Espada: escudo, caza arqueros");   /* (CQ3T) */
        b = tt_mode_text("< > to change class", "< > cambia de clase");
        text_el(T_VALUE, VG_PX, 303, 240, 0xFF5C5850u, a); text_el(T_VALUE, VG_PX, 319, 240, 0xFF5C5850u, b);
        return;
    }
    if (s_vg_row == 1 && s_vs_mode == 1) { a = "Troll Battle is"; b = "1 vs 1 only"; lk = s_vg_lock == 2; }
    else if ((s_vg_row == 1 || vg_side_row(s_vg_row)) && s_vs_mode == 3 && !vs44_cqclassic()) { a = tt_mode_text("Single player", "Un jugador"); b = c6s_menu() ? tt_mode_text("< > to change side", "< > cambia de bando") : tt_mode_text("Capture the control points", "Captura los puntos"); }   /* (CQXM) Show the hint on Side's row. */
    else if (s_vg_row == 1 && s_vs_mode == 2 && vs_old20()) { a = "Survival is"; b = "P1 + P2 only"; lk = s_vg_lock == 2; }
    else if (s_vg_row == 1 && s_vs_mode == 2) { a = s_vs_sv_solo ? "Solo: P2 sits out" : "P1 + P2: together"; b = "< > to change"; }
    else if (s_vg_row == 3 && s_vs_mode == 2 && !vs_old20()) { a = "Survival:"; b = "the first wave"; }
    else if (s_vg_row == 1 && vs_b8_on() && !vs_hvv_open()) { a = "Heroes vs Villains:"; b = "needs Extra heroes"; lk = s_vg_lock == 1; }
    else if (s_vg_row == 4 && !tt_heroes_on() && vs_old19()) { a = "Troll Battle:"; b = "needs Extra heroes"; lk = s_vg_lock == 3; }
    if (!a) return;
    text_el(T_VALUE, VG_PX, 303, 240, lk ? COL_ON : 0xFF5C5850u, a);
    text_el(T_VALUE, VG_PX, 319, 240, lk ? COL_ON : 0xFF5C5850u, b);
}
/* (CQPICK, 2026-12-20) the user: picking the class in a menu row is "muy cutre", he wants it "al iniciar la partida y que te
 * diga las cosas". Start Match in simple Conquest (the Class row shown) opens this page first, in the rules' place
 * (s_vg_help 2, so every "rules shown" guard hides the grid and the hints): the three classes side by side, what each does
 * in numbers (CQ3T, versus_cqboss.inc), < > or a click to choose, A / START / a second click to start, B back.
 * TT_VS_OLDCQPICK=1: Start Match starts at once, as before (the Class row stays either way) */
static int cqpick_on(void)
{
    return vg_class_row(5) && !getenv("TT_VS_OLDCQPICK") && !getenv("TT_VS_CQCLASS");
}
static void cqpick_draw(uint32_t white)
{
    static const char *const en[3][5] = {
        { "SWORD", "+25% health", "Shield: arrows 25%", "Hunts archers +50%", "Weak on bosses" },
        { "ARCHER", "Bow, 60 arrows", "Quiver refills", "+30% from 15 u", "Dagger weak, -15% hp" },
        { "PIKE", "Long lunge: reach", "x1.5 on bosses", "-25% hurt on a flag", "No shield: arrows 80%" } };
    static const char *const es[3][5] = {
        { "ESPADA", "+25% de vida", "Escudo: flechas 25%", "Caza arqueros +50%", "Floja contra jefes" },
        { "ARQUERO", "Arco, 60 flechas", "Flechas que vuelven", "+30% desde 15 u", "Daga floja, -15% vida" },
        { "PICA", "Estocada larga", "x1,5 a los jefes", "-25% dano en bandera", "Sin escudo: flechas 80%" } };
    int c, i, cur = cq3_menu_class();
    vg_quad(white, 14, 60, 612, 282, 0xE8000000u);
    vg_frame(14, 60, 612, 282, 2, COL_ON);
    text_el(T_LABEL, 26, 66, 590, COL_ON, tt_mode_text("CHOOSE YOUR CLASS", "ELIGE TU CLASE"));
    for (c = 0; c < 3; c++) {
        int x = 24 + c * 200, sel = c == cur;
        const char *const *ln = tt_mode_text("en", "es")[1] == 's' ? es[c] : en[c];
        vg_quad(white, x, 92, 192, 200, sel ? 0xFF3A4A20u : 0xFF202020u);
        vg_frame(x, 92, 192, 200, sel ? 3 : 1, sel ? COL_ON : COL_OFF);
        for (i = 0; i < 5; i++) text_el(T_VALUE, x + 8, 100 + i * 34 + (i ? 10 : 0), 180, i == 0 ? (sel ? COL_ON : 0xFFFFFFFFu) : (sel ? 0xFFFFFFFFu : COL_OFF), ln[i]);
    }
    text_el(T_LABEL, 26, 302, 590, 0xFFFFFFFFu, tt_mode_text("< > choose   A: start   B: back", "< > elige   A: empezar   B: volver"));
}
static void vb_help_draw(uint32_t white)
{
    static const char *const ln[] = { "VERSUS RULES", "1 vs 1: knock out your rival.", "2 vs 2: P1 and P3 against P2 and P4.",
        "Team-mates can't hurt each other.", "The last team standing wins the round.", "Free for all: 3 or 4 players, the last",
        "one standing wins the round.", "Heroes vs Villains: 2 vs 2 by sides", "(needs Extra heroes).", "Win the rounds set in Rounds.",
        "Y: fill empty slots with the CPU.", "Keyboard: X is J, Y is I.", "X, A or B: close this help." };
    int i;
    if (!s_vg_help) return;
    if (s_vg_help == 2) { cqpick_draw(white); return; }   /* (CQPICK) */
    vg_quad(white, 14, 60, 612, 282, 0xE8000000u);   /* (the grid's and the settings' place: the font is wide) */
    vg_frame(14, 60, 612, 282, 2, COL_ON);
    for (i = 0; i < (int)(sizeof ln / sizeof ln[0]); i++) text_el(T_LABEL, 26, 66 + i * 20, 590, i == 0 ? COL_ON : 0xFFFFFFFFu, ln[i]);
}
static void vb_hint(void)
{
    int np = vg_n(), k, open = 0, lv = 0; char t[48];
    if (!vb_grid_on() || s_vg_help) return;
    vs_ctrl_load();
    for (k = 1; k < np; k++) { if (!s_vg_ready[k]) open = 1; if (!lv && vs_ctrl_now(k) > 0) lv = vs_ctrl_now(k); }
    if (open) snprintf(t, sizeof t, "%s", vs_sv_human(0) ? "Y: Pick the rest" : "Y: Fill with CPU");
    else if (lv) snprintf(t, sizeof t, "Y: Bot level %s", s_vs_ctrls[lv] + 6);
    else return;
    text_el(T_LABEL, 24, back_y(), 0, COL_OFF, t);
}
static void vb_after_match(void)   /* (the Versus menu opened) */
{
    int k, np, a = tt_vs_after_match;
    tt_vs_after_match = 0;
    if (s_vs_cpu_over > 0) {
        int v = s_vs_cpu_over; s_vs_cpu_over = 0; vs_ctrl_load();
        for (k = 0; k < 4; k++) if (s_vs_ctrl[k] > 0 && s_vs_ctrl[k] != v) vs_ctrl_change(k, v - s_vs_ctrl[k]);
        tt_dbg("[UI10B] the pause's bot level kept: %s\n", s_vs_ctrls[v]);
    }
    if (a == 2 && vs_cqm() && !vs44_cqclassic()) {
        int previous_side = vs_villain_name(s_vs_heroes[s_vs_hero[0]][0]);
        for (k = 0; k < VS_NHERO; ++k) {
            if (!vs_hero_mode_ok(0, k) || vs_villain_name(s_vs_heroes[k][0]) == previous_side) continue;
            s_vs_hero[0] = k;
            vs_fix();
            vs_picks_save();
            break;
        }
        s_vg_ready[0] = 0;
        s_vg_turn = 0;
        s_vg_cur = vg_pos(s_vs_hero[0]);
        s_vg_focus = 0;
    } else if (a == 2) {
        np = vg_n(); k = s_vs_hero[0]; s_vs_hero[0] = s_vs_hero[1]; s_vs_hero[1] = k;
        if (np == 4) { k = s_vs_hero[2]; s_vs_hero[2] = s_vs_hero[3]; s_vs_hero[3] = k; }
        vs_fix(); vs_picks_save();
        for (k = 0; k < np; k++) s_vg_ready[k] = 1;
        s_vg_turn = np; s_vg_focus = 1; s_vg_row = 0;
        tt_dbg("[UI10B] after the match: sides swapped, all ready (P1 %s, P2 %s)\n", s_vs_heroes[s_vs_hero[0]][1], s_vs_heroes[s_vs_hero[1]][1]);
    } else if (a == 1) tt_dbg("[UI10B] after the match: change heroes\n");
}
/* (B16) a name with no picture in its cell: a word a line; one word with a hyphen ("Uruk-hai"), split after it */
static void vg_name(int x, int y, uint32_t tc, const char *nm)
{
    const char *sp = strchr(nm, ' ');
    char t[96];
    int hy = 0;
    if (!sp && !getenv("TT_VS_OLDGRIDNAMES") && strlen(nm) > 6 && (sp = strchr(nm, '-')) != NULL) hy = 1;
    if (sp) {
        snprintf(t, sizeof t, "%.*s", (int)(sp - nm) + hy, nm);
        text_el(T_VALUE, x - 16, y + 10, VG_CELL + 32, tc, t);
        text_el(T_VALUE, x - 16, y + 32, VG_CELL + 32, tc, sp + 1);
    } else text_el(T_VALUE, x - 16, y + 21, VG_CELL + 32, tc, nm);
}
static void vg_draw(void)
{
    if (vm_on()) { vm_draw(); return; }
    s_vg_made = 0;   /* (2.0.6) menu_modes.inc */
    int lst[VS_NHERO], n = vg_list(lst), np = vg_n(), i, k;
    uint32_t white = vg_tex(VS_NHERO);
    char t[96];
    int oldnm = getenv("TT_VS_OLDGRIDNAMES") != NULL;   /* (B16) */
    if (s_vg_turn > np) s_vg_turn = np;
    if (s_vg_cur >= vb_ncell(n)) s_vg_cur = vb_ncell(n) - 1;   /* (B10b: Random after the heroes) */
    if (s_vg_cur < 0) s_vg_cur = 0;
    if (fin9_on()) { s_vg_ready[0] = 1; s_vg_turn = np; if (s_vg_focus == 0) { s_vg_focus = 1; s_vg_row = 0; } n = 0; }   /* (FIN9) no grid */
    if (vg_gallery()) { vg_draw_gallery(white); n = 0; }
    if (s_vg_help) n = 0;   /* (B10b: the rules in the grid's place) */   /* (block 7: the Arena row chosen, the arenas in the heroes' place) */
    for (i = 0; i < n; i++) {   /* the grid */
        int x = VG_X0 + (i % VG_COLS) * VG_PITCH, y = VG_Y0 + (i / VG_COLS) * VG_PITCH;
        uint32_t o = vg_tex(lst[i]);
        int dim = s_vg_turn < np && !vs_hero_ok(s_vg_turn, lst[i]);   /* (block 8: the other side's dimmed) */
        uint32_t tc = dim ? 0xFF5C5850u : COL_OFF;
        vg_quad(white, x - 2, y - 2, VG_CELL + 4, VG_CELL + 4, 0xFF38424Au);
        if (o) vg_quad(o, x, y, VG_CELL, VG_CELL, dim ? 0xFF404040u : 0xFFFFFFFFu);
        else {   /* no picture: his name, a word a line */
            vg_quad(white, x, y, VG_CELL, VG_CELL, 0xFF14181Cu);
            if (oldnm) vg_name(x, y, tc, s_vs_heroes[lst[i]][1]);
        }
    }
    if (n > 0 && vb_grid_on()) {   /* (B10b) Random */
        int x = VG_X0 + (n % VG_COLS) * VG_PITCH, y = VG_Y0 + (n / VG_COLS) * VG_PITCH;
        vg_quad(white, x - 2, y - 2, VG_CELL + 4, VG_CELL + 4, 0xFF38424Au);
        vg_quad(white, x, y, VG_CELL, VG_CELL, 0xFF14181Cu);
        if (oldnm) { text_el(T_VALUE, x - 16, y + 10, VG_CELL + 32, COL_ON, "?"); text_el(T_VALUE, x - 16, y + 32, VG_CELL + 32, COL_OFF, "Random"); }
    }
    if (!oldnm) {   /* (B16) the names after every square: a long one no longer under the next cell's */
        for (i = 0; i < n; i++) if (!vg_tex(lst[i])) {
            int x = VG_X0 + (i % VG_COLS) * VG_PITCH, y = VG_Y0 + (i / VG_COLS) * VG_PITCH;
            vg_name(x, y, s_vg_turn < np && !vs_hero_ok(s_vg_turn, lst[i]) ? 0xFF5C5850u : COL_OFF, s_vs_heroes[lst[i]][1]);
        }
        if (n > 0 && vb_grid_on()) {
            int x = VG_X0 + (n % VG_COLS) * VG_PITCH, y = VG_Y0 + (n / VG_COLS) * VG_PITCH;
            text_el(T_VALUE, x - 16, y + 21, VG_CELL + 32, COL_ON, "?");   /* (B16) "?" alone: "Random" ran into the name left of it */
        }
    }
    for (k = 0; k < np; k++) if (n > 0 && s_vg_ready[k] && k != s_vg_turn) {   /* the chosen: each player's corner of his hero's picture */
        int p = vg_pos(s_vs_hero[k]), x = VG_X0 + (p % VG_COLS) * VG_PITCH + ((k & 1) ? VG_CELL - 16 : 0), y = VG_Y0 + (p / VG_COLS) * VG_PITCH + ((k & 2) ? VG_CELL - 16 : 0);
        vg_quad(white, x - 1, y - 1, 18, 18, 0xFF000000u);
        vg_quad(white, x, y, 16, 16, vg_pcol(k));
    }
    if (s_vg_turn < np && n > 0) {   /* the cursor of the one choosing */
        int x = VG_X0 + (s_vg_cur % VG_COLS) * VG_PITCH, y = VG_Y0 + (s_vg_cur / VG_COLS) * VG_PITCH;
        vg_frame(x - 5, y - 5, VG_CELL + 10, VG_CELL + 10, 4, s_vg_focus == 0 ? vg_pcol(s_vg_turn) : (vg_pcol(s_vg_turn) & 0x00FFFFFFu) | 0x70000000u);
    }
    if (s_vg_lock && !(s_vg_focus == 1 && s_vg_row == (s_vg_lock == 3 ? 4 : 1))) s_vg_lock = 0;   /* (B10b) */
    for (i = 0; i < VG_NROW; i++) {   /* the settings */
        int y = vg_vy(i), sel = s_vg_focus == 1 && s_vg_row == i, off = i >= 6 && i - 6 >= np;
        if (vg_hide(i)) continue;
        uint32_t c = sel ? COL_ON : off ? 0xFF5C5850u : i >= 6 ? vg_pcol(i - 6) : COL_OFF;
        if (i == 0) { text_el(T_LABEL, VG_PX, y, 0, sel ? COL_ON : (s_vg_turn >= np ? 0xFFFFFFFFu : COL_OFF), "Start Match"); continue; }
        const char *label = s_vg_rowname[i];
        if (i == 1 && vs_cqxm_on()) label = tt_mode_text("Army:", "Ejercito:");   /* (CQXM) Label the Army row. */
        else if (vg_side_row(i)) label = tt_mode_text("Side:", "Bando:");   /* (CQXM) Label the Side row. */
        else if (vg_class_row(i)) label = tt_mode_text("Class:", "Clase:");   /* (CQ3) */
        text_el(T_LABEL, VG_PX, y, 0, c, i == 4 && (vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode) ? tt_mode_text("Difficulty:", "Dificultad:") : i == 3 && vs_svm() ? tt_mode_text("Wave:", "Oleada:") : label);
        vg_value(i, t, sizeof t);
        text_el(T_VALUE, VG_PX + 64, y, 180, vb_lockval(i, t, sizeof t) ? 0xFF5C5850u : sel ? COL_ON : off ? 0xFF5C5850u : COL_OFF, t);
    }
    if (s_vg_focus == 1) marker(VG_PX + 64, vg_vy(s_vg_row) + 17, 1);
    for (k = 0; k < np; k++) {   /* the players' cards */
        int x = 20 + k * (VG_CW + 4), y = VG_CY, act = k == s_vg_turn;
        int h = act && s_vg_focus == 0 && n > 0 && s_vg_cur < n ? lst[s_vg_cur] : s_vs_hero[k], rnd = act && s_vg_focus == 0 && vb_random(n);
        vg_quad(white, x, y, VG_CW, VG_CH, 0xC0000000u);
        vg_quad(white, x, y, VG_CW, 4, vg_pcol(k));
        if (act) vg_frame(x, y, VG_CW, VG_CH, 2, vg_pcol(k));
        vs_ctrl_load();
        if (s_vs_mode == 0 && vg_n() == 4 && s_vs_format == VS_HVV) snprintf(t, sizeof t, "P%d - %s", k + 1, vs_villain_name(s_vs_heroes[s_vs_hero[k & 1]][0]) ? "Villains" : "Heroes");   /* (block 8) */
        else if (s_vs_mode == 0 && vg_n() == 4 && (s_vs_format == 1 || s_vs_format == VS_4V4)) snprintf(t, sizeof t, s_vs_format == VS_4V4 ? "P%d+%d - Team %d" : "P%d - Team %d", k + 1, s_vs_format == VS_4V4 ? k + 5 : (k & 1) + 1, (k & 1) + 1);   /* (B13: with his bot, "P1+5 - Team 1") */
        else snprintf(t, sizeof t, "P%d", k + 1);
        text_el(T_VALUE, x, y + 3, VG_CW, vg_pcol(k), t);
        text_el(T_VALUE, x, y + 20, VG_CW, COL_OFF, s_vs_ctrls[vs_ctrl_now(k)]);
        if (fin9_on()) {   /* (FIN9) the side, and the soldier who ascends to its hero */
            text_el(T_VALUE, x, y + 20, VG_CW, 0xFFFFFFFFu, c6s_menu_faction(fin9_side()));
            { int c3 = tt_vs_cq_class(); const char *who = fin9_side() ? (c3 == 1 ? tt_mode_text("Uruk Archer", "Uruk arquero") : c3 == 2 ? tt_mode_text("Uruk Pikeman", "Uruk lancero") : "Uruk-hai")
                : (c3 == 1 ? tt_mode_text("Rohan Archer", "Arquero") : c3 == 2 ? tt_mode_text("Rohan Pikeman", "Lancero") : tt_mode_text("Soldier", "Soldado"));   /* (CQ3) */
              text_el(T_VALUE, x, y + 37, VG_CW, COL_OFF, who); }
            text_el(T_VALUE, x, y + 54, VG_CW, 0xFF80E080u, fin9_side() ? "> Lurtz" : "> Aragorn");
            continue;
        }
        text_el(T_VALUE, x, y + 37, VG_CW, act || s_vg_ready[k] ? 0xFFFFFFFFu : COL_OFF, rnd ? "Random" : s_vs_heroes[h][1]);
        text_el(T_VALUE, x, y + 54, VG_CW, s_vg_ready[k] ? 0xFF80E080u : COL_OFF,
            vg_choice_status(act && s_vg_focus == 0 && n > 0 && vb_text_on() ? h : -1, s_vg_ready[k], act, rnd));
    }
    if (vs_svm() && vs42_menu_on(2) && !s_vg_help) {
        int arena = s_vs_arena_rand ? -1 : s_vs_arenas[s_vs_arena].level;
        if (arena != vs42_record_arena) vs42_read_record(arena);
        if (arena < 0) snprintf(t, sizeof t, "Record: por arena");
        else if (!vs42_record_ok) snprintf(t, sizeof t, "Record: N/D");
        else snprintf(t, sizeof t, "Record: %u", vs42_record_best);
        text_el(T_VALUE, VG_PX, 268, 240, COL_OFF, t);
    }
    vb_reason(); vb_help_draw(white); vb_hint();   /* (B10b) */
}
static void draw_coopmenu(void)
{
    int i, k;
    s_nel = 0;
    s_txt = s_mem + MAX_EL * EL_SIZE;
    if (getenv("TT_COOP_BGLOG")) { static int n; if (!n++) { uint32_t t = G32(T_BG + 0xB8), q; tt_dbg("[COOPBG] element:"); for (q = 0; q < 0xDC; q += 4) tt_dbg(" %X:%08X", q, G32(T_BG + q)); tt_dbg("\n[COOPBG] +B8 %08X:", t);
        if (t >= 0x10000u) for (q = 0; q < 0xC0; q += 4) tt_dbg(" %X:%08X", q, G32(t + q)); tt_dbg("\n"); } }
    {   /* its own background (the three hunters, UI\stills3.BFF key 2; heroes.c makes the pixels): the
         * Options background's element (640 x 448 quad, a 512 x 256 texture: +0x18/+0x1C) drawn with a texture of our
         * own -- a copy of its texture object {0x1709C4, 0, 0, 0, data} and of its data's 0x80 header (format byte
         * DXT1 0x0C -> swizzled A8R8G8B8 0x06, the pixels' physical address at +0x30), then 512 x 256 x 4 bytes.
         * Not readable: the Options one. TT_COOP_OLDBG: the Options one. */
        static uint32_t blks[3], objs[3]; static int states[3];   /* 0 not tried, 1 ready, -1 failed; [1] Versus' own (versus\menu_bg.bmp); [2] (2.1) online's (versus\online_bg.bmp) */
        int bi = s_netmenu || (!s_vsmenu && tt_net_coop_flow()) ? 2 : s_vsmenu ? 1 : 0;
        uint32_t blk = blks[bi], obj = objs[bi]; int state = states[bi];
        uint32_t so = G32(T_BG + 0xB8), sd = so >= 0x80000000u && so < 0x88000000u ? G32(so + 0x10) : 0, e;
        if (!state && sd >= 0x80000000u && sd < 0x88000000u && G32(sd + 4) == 512u && G32(sd + 8) == 256u && !getenv("TT_COOP_OLDBG")) {
            extern int tt_coop_menu_bg_pixels(uint32_t *out); extern int tt_vs_image_pixels(const char *file, uint32_t *out, float k); static uint32_t px[512 * 256]; uint32_t k;
            state = -1;
            if ((bi == 2 ? (tt_vs_image_pixels("online_bg.bmp", px, 0.6f) || tt_coop_menu_bg_pixels(px)) : s_vsmenu ? (tt_vs_image_pixels("menu_bg.bmp", px, 0.55f) || tt_coop_menu_bg_pixels(px)) : tt_coop_menu_bg_pixels(px)) && (blk = xbox_ContiguousAlloc(0x80u + sizeof px, 4096u)) != 0 && (obj = xbox_ContiguousAlloc(0x40u, 16u)) != 0) {
                for (k = 0; k < 0x80u; k += 4) G32(blk + k) = G32(sd + k);
                G32(blk + 0x38) = (G32(sd + 0x38) & ~0xFF00u) | 0x0600u;
                G32(blk + 0x3C) = 0;
                G32(blk + 0x30) = (blk + 0x80u) & 0x03FFFFFFu;
                for (k = 0; k < 512u * 256u; k++) G32(blk + 0x80u + 4 * k) = px[k];
                for (k = 0; k < 0x20u; k += 4) G32(obj + k) = G32(so + k);
                G32(obj + 0x10) = blk;
                state = 1;
                tt_dbg("[COOPMENU] background: the three hunters (stills3 key 2), texture %08X, format %08X -> %08X\n", obj, G32(sd + 0x38), G32(blk + 0x38));
            } else tt_dbg("[COOPMENU] background: the still could not be made, the Options one stays\n");
            blks[bi] = blk; objs[bi] = obj; states[bi] = state;
        }
        if (state == 1 && !getenv("TT_COOP_OLDBG") && (e = el_from(T_BG)) != 0) { G32(e + 0xB8) = obj; draw(e); }
        else draw(T_BG);
    }
    if (getenv("TT_COOP_ELLOG")) { static int n; if (!n++) { uint32_t t[4] = { T_LABEL, T_MARK1, T_MARK2, MM_EL(8) }, q; int j;
        for (j = 0; j < 4; j++) { tt_dbg("[COOPEL] %08X:", t[j]); for (q = 0; q < 0x40; q += 4) tt_dbg(" %X:%08X", q, G32(t[j] + q)); tt_dbg("\n"); } } }
    if (s_vsmenu && vg_on()) { mm_text(CM_TITLEY, 0xFFFFFFFFu, vs_svm() || vs_cqm() ? tt_vs_mode_label(s_vs_mode) : "Versus"); vs_fix(); vg_draw(); draw(T_HELPI); draw(T_HELPT); return; }   /* (v2: the character select) */
    mm_text(CM_TITLEY, 0xFFFFFFFFu, s_netmenu || (!s_vsmenu && tt_net_coop_flow()) ? "Online" : s_vsmenu ? (vs_svm() || vs_cqm() ? tt_vs_mode_label(s_vs_mode) : "Versus") : "Co-op");   /* (2.1: the online host's Co-op menu too) */
    if (s_netmenu) { char st[200]; tt_net_lobby_status(st, sizeof st); text_el(T_VALUE, 24, CM_ROWY - 26, 600, 0xFFFFFFFFu, st); }
    for (i = 0; i < cm_ntop(); i++) mm_text(CM_TOPY + i * CM_TOPSTEP, s_sel == i && !s_on_back ? COL_ON : COL_OFF, cm_top(i));
    { int nr; const Row *rr = cm_rows(&nr);
    if (s_vsmenu) vs_fix();
    int rt = cm_rtop(nr), shown = s_netmenu || s_vsmenu ? nr : CM_SHOWN;
    if (rt > 0) text_el(T_VALUE, 560, CM_ROWY - 22, 0, COL_OFF, "...");
    if (rt + shown < nr) text_el(T_VALUE, 560, CM_ROWY + shown * CM_STEP - 6, 0, COL_OFF, "...");
    for (i = rt; i < nr && i < rt + shown; i++) {
        const Row *w = &rr[i];
        int y = CM_ROWY + (i - rt) * CM_STEP, sel = s_sel == i + cm_ntop() && !s_on_back;
        if (w->kind == K_ONLINEPG) { text_el(T_LABEL, 24, y, 0, sel ? COL_ON : COL_OFF, w->label); continue; }
        if (w->kind == K_NET) {
            char v[160]; tt_net_lobby_value(w->gfx, v, sizeof v);
            text_el(T_LABEL, 24, y, 0, sel ? COL_ON : COL_OFF, tt_net_lobby_label(w->gfx));
            text_el(T_VALUE, s_colx[0] - 8, y, 0, COL_OFF, "<");
            text_el(T_VALUE, s_colx[0] + 12, y, 340, sel ? COL_ON : COL_OFF, v);
            text_el(T_VALUE, 585, y, 40, COL_OFF, ">");
            continue;
        }
        text_el(T_LABEL, 24, y, 0, sel ? COL_ON : COL_OFF, w->label);
        if (w->kind == K_VSHERO) {
            text_el(T_VALUE, s_colx[0] - 8, y, 0, COL_OFF, "<");
            char t3[96];
            if (w->gfx == 12) snprintf(t3, sizeof t3, "%s", tt_vs_camera_mode() ? "Whole fight" : "Follow player");
            if (w->gfx == 7 && vs_cqxm_on()) {   /* (CQXM) Army size in the text menu. */
                snprintf(t3, sizeof t3, "%s", tt_vs_cqx_menu_size() == 15
                    ? tt_mode_text("Army: 15 vs 15", "Ejercito: 15 vs 15")
                    : tt_mode_text("Army: 10 vs 10", "Ejercito: 10 vs 10"));
            }
            else if (w->gfx == 7) snprintf(t3, sizeof t3, "%s", s_vs_mode == 3 ? (vs44_cqclassic() ? tt_mode_text("1 vs 1 + armies", "1 vs 1 + ejercitos") : tt_mode_text("Solo vs army", "Solo vs ejercito")) : s_vs_mode == 1 ? "1 vs 1 (Troll Battle)" : s_vs_mode == 2 ? (s_vs_sv_solo && !vs_old20() ? tt_mode_text("Solo (Survival)", "Solo (Supervivencia)") : tt_mode_text("P1 + P2 (Survival)", "P1 + P2 (Supervivencia)")) : (vs_format_load(), s_vs_formats[s_vs_format]));
            if (w->gfx == 8 || w->gfx == 9) {   /* players 3 and 4: their control */
                vs_ctrl_load();
                if (tt_vs_n() < w->gfx - 5) snprintf(t3, sizeof t3, "Not playing");
                else snprintf(t3, sizeof t3, "%s", s_vs_ctrls[vs_ctrl_now(w->gfx - 6)]);
            }
            if (w->gfx == 10 || w->gfx == 11) {   /* their heroes */
                if (tt_vs_n() < w->gfx - 7) snprintf(t3, sizeof t3, "Not playing");
                else snprintf(t3, sizeof t3, "%s", s_vs_heroes[s_vs_hero[w->gfx - 8]][1]);
            }
            text_el(T_VALUE, s_colx[0] + 12, y, 340, sel ? COL_ON : COL_OFF, w->gfx >= 7 ? t3 : w->gfx >= 5 ? (vs_ctrl_load(), s_vs_ctrls[vs_ctrl_now(w->gfx - 5)]) : w->gfx == 4 ? s_vs_modes[s_vs_mode] : w->gfx == 3 ? (s_vs_mode == 2 && !vs_old20() ? vs_sv_start_name() : s_vs_goals[s_vs_goal_i]) : w->gfx == 2 ? (s_vs_arena_rand && vs_b7_on() ? "Random" : s_vs_arenas[s_vs_arena].name) : s_vs_heroes[s_vs_hero[w->gfx]][1]);
            text_el(T_VALUE, 585, y, 40, COL_OFF, ">");
            continue;
        }
        draw_value(w, y, sel);
    } }
    if (!getenv("TT_NOBACKLEAF")) draw_back();
    draw(T_HELPI);
    draw(T_HELPT);
}
/* the line on player 2's controls page: each connected controller and what it presses now, and which is player 2's */
static void draw_pad_line(int y)
{
    static const struct { unsigned short m; const char *n; } bn[] = {
        { 0x1000, "A" }, { 0x2000, "B" }, { 0x4000, "X" }, { 0x8000, "Y" }, { 0x0100, "LB" }, { 0x0200, "RB" },
        { 0x0010, "Start" }, { 0x0020, "Back" }, { 0x0001, "Up" }, { 0x0002, "Down" }, { 0x0004, "Left" }, { 0x0008, "Right" },
        { 0x0040, "LS" }, { 0x0080, "RS" } };
    char line[160], nm[48];
    int k, n = xbox_InputPadCount(), p2 = xbox_InputPlayerPadIndex(s_ctl_player - 1), used = 0;   /* (2.1: the player whose page it is) */
    if (n <= 0) { text_el(T_VALUE, 24, y, 600, COL_OFF, "No controller connected"); return; }
    for (k = 0; k < n && k < 4; k++) {
        unsigned short b = 0; unsigned char lt = 0, rt = 0; short lx = 0, ly = 0, rx = 0, ry = 0; int j, any = 0;
        char pr[64]; int pu = 0;
        pr[0] = 0;
        if (xbox_InputPadPeek(k, &b, &lt, &rt, &lx, &ly, &rx, &ry)) {
            for (j = 0; j < (int)(sizeof bn / sizeof bn[0]); j++) if (b & bn[j].m) { pu += snprintf(pr + pu, sizeof pr - (size_t)pu, "%s%s", any ? " " : "", bn[j].n); any = 1; if (pu > 40) break; }
            if (lt > 30 && pu < 50) { pu += snprintf(pr + pu, sizeof pr - (size_t)pu, "%sLT", any ? " " : ""); any = 1; }
            if (rt > 30 && pu < 50) { pu += snprintf(pr + pu, sizeof pr - (size_t)pu, "%sRT", any ? " " : ""); any = 1; }
            if ((lx > 16000 || lx < -16000 || ly > 16000 || ly < -16000) && pu < 50) { pu += snprintf(pr + pu, sizeof pr - (size_t)pu, "%sL stick", any ? " " : ""); any = 1; }
            if ((rx > 16000 || rx < -16000 || ry > 16000 || ry < -16000) && pu < 50) { pu += snprintf(pr + pu, sizeof pr - (size_t)pu, "%sR stick", any ? " " : ""); any = 1; }
        }
        xbox_InputPadName(k, nm, sizeof nm);
        used += snprintf(line + used, sizeof line - (size_t)used, "%s%d%s: %s", k ? "   " : "", k + 1, k == p2 ? (s_ctl_player == 3 ? " (P3)" : s_ctl_player == 4 ? " (P4)" : " (P2)") : "", any ? pr : "-");
        if (used >= (int)sizeof line - 1) break;
        (void)nm;
    }
    text_el(T_VALUE, 24, y, 600, COL_ON, line);
}
static int row_locked(const Row *w);
static void draw_page(void)
{
    int n, i;
    const Row *r = rows(&n);
    s_nel = 0;
    s_txt = s_mem + MAX_EL * EL_SIZE;
    draw(T_BG);
    if (s_page == PG_HUB) {
        for (i = 0; i < hub_n(); i++)
            text_el(T_LABEL, 200, 150 + i * 60, 300, i == s_hub_sel && !s_on_back ? COL_ON : COL_OFF, hub_label(i));
    } else if (r) {
        if (s_sel < s_top) s_top = s_sel;
        if (s_sel >= s_top + ROW_SHOWN) s_top = s_sel - ROW_SHOWN + 1;
        for (i = s_top; i < n && i < s_top + ROW_SHOWN; i++) {
            const Row *w = &r[i];
            int y = ROW_Y0 + (i - s_top) * ROW_STEP, sel = i == s_sel && !s_on_back;
            text_el(T_LABEL, 24, y, 0, row_locked(w) ? (sel ? 0xFF8A8A80u : 0xFF4C4A46u) : sel ? COL_ON : COL_OFF, w->label);   /* (locked: dim) */
            draw_value(w, y, sel);
        }
        if (s_top > 0) text_el(T_VALUE, 560, 4, 0, COL_OFF, "...");
        if (s_top + ROW_SHOWN < n) text_el(T_VALUE, 560, ROW_Y0 + ROW_SHOWN * ROW_STEP - 10, 0, COL_OFF, "...");
        if (s_page == PG_P2CTL) draw_pad_line(ROW_Y0 + ROW_SHOWN * ROW_STEP + 14);   /* (below the rows) */
    }
    if (!getenv("TT_NOBACKLEAF")) draw_back();
    draw(T_HELPI);
    draw(T_HELPT);
}

/* the Options page's drawing (0x0007A4D0): 1 = ours drawn in its place */
int tt_opt_draw(uint32_t obj)
{
    if (tt_vs_screen_req || tt_coop_screen_req || tt_net_screen_req) cq19u_cursor(-1);
    s_opt_obj = obj;
    /* Options just opened: the first page. (1.9.3: frames gone by without
     * it, not time -- a new full-screen resolution held the picture for
     * longer than 400 ms and the page went back to the first one) */
    if (!s_drawn || s_frames - s_drawn_frame > 3) { s_page = PG_HUB; s_hub_sel = 0; s_exit_frames = 0; s_on_back = 0; }
    if (tt_net_screen_req) { tt_net_screen_req = 0; s_netmenu = 1; s_vsmenu = 0; s_page = PG_COOPMENU; s_sel = 0; s_top = 0; tt_dbg("[NETMENU] the Online menu opened\n"); { extern void xbox_KeyScriptArm(void); xbox_KeyScriptArm(); } { extern void tt_net_heroes_check(void); tt_net_heroes_check(); } }
    if (tt_coop_screen_req) { tt_coop_screen_req = 0; s_netmenu = 0; s_vsmenu = 0; s_page = PG_COOPMENU; s_sel = 0; s_top = 0; tt_dbg("[COOPMENU] the Co-op menu opened\n"); }
    if (tt_vs_screen_req) { tt_vs_screen_req = 0; s_netmenu = 0; s_vsmenu = 1; s_page = PG_COOPMENU; s_sel = 0; s_top = 0; vs_picks_load(); vg_reset(); vb_after_match(); tt_dbg("[VSMENU] the %s menu opened\n", vs_svm() ? "Survival" : vs_cqm() ? "Conquest" : "Versus"); }
    s_drawn = GetTickCount() | 1;
    s_drawn_frame = s_frames;
    if (getenv("TT_NOOPTPAGES")) s_page = PG_GENERAL;
    if (s_page == PG_GENERAL) return 0;
    if (!s_mem) {
        s_mem = xbox_ContiguousAlloc(MEM_SIZE, 4096);
        if (!s_mem) { s_page = PG_GENERAL; return 0; }
    }
    if (s_page == PG_COOPMENU) draw_coopmenu(); else draw_page();
    return 1;
}

/* ---- the controller: ours while our page is up ---- */
typedef struct { uint16_t wButtons; uint8_t bAnalogButtons[8]; int16_t sThumbLX, sThumbLY, sThumbRX, sThumbRY; } XPad;
typedef struct { uint32_t dwPacketNumber; XPad Gamepad; } XState;
enum { B_UP = 1, B_DOWN = 2, B_LEFT = 4, B_RIGHT = 8, B_A = 16, B_B = 32, B_START = 64, B_X = 128, B_Y = 256 };   /* (B10b: X and Y, the Versus menu's) */
static volatile uint32_t s_held_acc;   /* what was held since the last frame (the input thread) */
static volatile uint32_t s_held_last;  /* (1.9.3) what the pad's last read held (the input thread) */
static volatile int s_b_block;         /* B took us back to the first page: the game does not see it until let go */
void tt_opt_filter(unsigned long port, XState *st)
{
    {   uint32_t fe = G32(0x4AD050u); if (fe != 5) s_fe_before = fe; }   /* (row_locked: Options opened from play) */
    XPad *p = &st->Gamepad;
    uint32_t h = 0;
    /* (just left by Back) -- (1.9.8) only once set: unset (0), "0 - now" read as later than now once the PC had been up
     * 24.9 days (GetTickCount past 2^31), and every press of every pad was zeroed here, on every screen -- Start and Enter
     * did nothing on the title (a player's PC: 2,161,357,656 ms up) */
    if (s_quiet_until && (int32_t)(s_quiet_until - GetTickCount()) > 0) { memset(p, 0, sizeof *p); s_held_last = 0; return; }
    if (!opt_up()) { s_held_last = 0; return; }
    if (p->wButtons & 1) h |= B_UP;
    if (p->wButtons & 2) h |= B_DOWN;
    if (p->wButtons & 4) h |= B_LEFT;
    if (p->wButtons & 8) h |= B_RIGHT;
    if (p->sThumbLY > 16000) h |= B_UP;
    if (p->sThumbLY < -16000) h |= B_DOWN;
    if (p->sThumbLX < -16000) h |= B_LEFT;
    if (p->sThumbLX > 16000) h |= B_RIGHT;
    if (p->bAnalogButtons[0] > 30) h |= B_A;
    if (p->bAnalogButtons[1] > 30) h |= B_B;
    if (p->wButtons & 0x20) h |= B_B;   /* Back (Tab, Backspace by default): out of the Options pages, as B */
    if (p->wButtons & 0x10) h |= B_START;
    if (s_page == PG_COOPMENU) { if (p->bAnalogButtons[2] > 30) h |= B_X; if (p->bAnalogButtons[3] > 30) h |= B_Y; }   /* (B10b: the character select's rules and Fill) */
    if (net_type_row() >= 0 && (xbox_InputKeyDown(0x08) || xbox_InputKeyDown(0x2E) || GetTickCount() - s_net_type_t < 600u)) {   /* (2.1) typing the address or the port: Backspace
        * takes a character off, it is not Back; and the keys typed don't move -- the letters are the left stick (only the arrows, the d-pad, move) */
        h &= ~(uint32_t)B_B; p->wButtons &= (uint16_t)~0x20u; p->bAnalogButtons[1] = 0;
        if (!xbox_InputKeyDown(0x26) && !xbox_InputKeyDown(0x28)) { h &= ~(uint32_t)(B_UP | B_DOWN); p->sThumbLY = 0; p->wButtons &= (uint16_t)~3u; }
        h &= ~(uint32_t)(B_LEFT | B_RIGHT); p->sThumbLX = 0; p->wButtons &= (uint16_t)~0xCu; }
    if (net_type_row() >= 0 && (xbox_InputKeyDown(0x08) || xbox_InputKeyDown(0x2E))) { h &= ~(uint32_t)B_B; p->wButtons &= (uint16_t)~0x20u; p->bAnalogButtons[1] = 0; }
    { extern int tt_net_joiner_waiting(void);   /* (2.1) a joiner while the host picks the save, the mission and the heroes: no input at all here */
      if (s_netmenu && s_page == PG_COOPMENU && tt_net_joiner_waiting()) { memset(p, 0, sizeof *p); h = 0; } }
    s_held_acc |= h;
    s_held_last = h;
    if (s_b_block) {
        if (h & B_B) p->bAnalogButtons[1] = 0;
        else s_b_block = 0;
    }
    if (s_page == PG_COOPMENU && (h & B_B) && vg_b_local()) { memset(p, 0, sizeof *p); return; }   /* (v2, the character select: B gives a choice back -- not to the main menu) */
    if (s_page == PG_GENERAL) {
        /* the game's page: all but B and Back (back to our first page) */
        p->bAnalogButtons[1] = 0;
        p->wButtons &= (uint16_t)~0x20u;
        return;
    }
    if (s_page == PG_COOPMENU && s_exit_frames > 0) {   /* New / Load chosen: the game leaves Options (B held a few frames) */
        /* (2.0.4) held on every pad the game reads for 200 ms, not 8 reads: after a match and the way back to the Versus menu the
         * game listens on another port, the 8 reads went to the others and Start Match left the screen black on Options (a
         * playtest: "happens often when leaving a game back to the versus menu then starting a new match"); and again every 1.5 s
         * while Options stays (tt_opt_tick). TT_OPT_OLDEXIT: as before */
        static uint32_t t0; uint32_t now = GetTickCount();
        memset(p, 0, sizeof *p); p->bAnalogButtons[1] = 255;
        if (getenv("TT_OPT_OLDEXIT")) { s_exit_frames--; return; }
        if (!t0 || s_exit_frames == 8) { t0 = now; s_exit_frames = 7; }
        if (now - t0 > 200u) { s_exit_frames = 0; t0 = 0; }
        return;
    }
    {   /* (1.9.8) B or Back on the first page or the Co-op / Versus menu, from any device: every pad the game reads gets
         * it for a moment. The game leaves Options on the port it listens to (the one that started the game or the pause),
         * which after a change of co-op devices could be a device other than the one in hand -- B did nothing, on the keys
         * or the controller (a playtest). TT_OPT_BACKONEPORT: as before */
        static DWORD back_until, back_t; static int one = -1;
        if (one < 0) one = getenv("TT_OPT_BACKONEPORT") != NULL;
        if (!one && (s_page == PG_HUB || s_page == PG_COOPMENU) && !(s_page == PG_COOPMENU && s_exit_frames > 0)) {
            if ((h & B_B) && !s_b_block && GetTickCount() - back_t > 400u) { back_t = GetTickCount(); back_until = (back_t + 70u) | 1u; tt_dbg("[OPTIONS] back from port %lu (the game's port %u): to every pad\n", port, G32(0x1CB8B4u)); }
            if (back_until && (int32_t)(back_until - GetTickCount()) > 0 && !s_b_block) { h |= B_B; p->bAnalogButtons[1] = 255; }
        }
    }
    if (s_page == PG_COOPMENU && (h & B_B) && !s_b_block) {   /* B: back to the main menu, co-op off */
        extern volatile int tt_coop_menu_on;
        if (s_netmenu || tt_net_coop_flow()) { tt_net_lobby_leave(); s_netmenu = 0; }
        if (tt_coop_menu_on && !tt_coop_menu_go) { tt_coop_menu_on = 0; tt_vs_menu_on = 0; tt_sv_menu_on = 0; tt_cq_menu_on = 0; tt_vs_start_pending = 0; tt_dbg("[COOPMENU] back: co-op off\n"); }
        if (p->wButtons & 0x20) { p->wButtons &= (uint16_t)~0x20u; p->bAnalogButtons[1] = 255; }
        return;
    }
    if (s_page == PG_HUB && (h & B_B) && !s_b_block) {   /* B on the first page: the game leaves Options (Back as B) */
        /* (with two players the game often missed that B, after a change of devices: a playtest, six presses to leave; left as the Back leaf does) */
        if (xbox_input_two_players && !s_leave_pending && !getenv("TT_OPT_BACKONEPORT")) { tt_dbg("[OPTIONS] B on the first page: leaving\n"); back_activate(); }
        if (p->wButtons & 0x20) { p->wButtons &= (uint16_t)~0x20u; p->bAnalogButtons[1] = 255; }
        return;
    }
    /* our page: the game's sees nothing */
    memset(p, 0, sizeof *p);
}

static void sound(uint32_t id, float pan)
{
    uint32_t a[6];
    float one = 1.0f, zero = 0.0f;
    memcpy(&a[1], &one, 4); memcpy(&a[2], &zero, 4); memcpy(&a[3], &pan, 4); memcpy(&a[4], &one, 4);
    a[0] = id; a[5] = 0;
    tt_gcall(0x000C3640u, 0, 6, a);
}
static void move_sound(void) { sound(0xA9D, -1.0f); sound(0xA9E, 1.0f); }
void tt_opt_move_sound(void) { move_sound(); }
/* (1.9.8) the Back leaf, bottom left on our pages: with the keys, a controller or the mouse. On a page it goes back to the
 * first page (player 2's controls: where they were opened from); on the first page and the Co-op / Versus menu it leaves
 * Options as the game's own B does (0x0007AF8F: its sound, the music faded unless going back to play, the next screen
 * +4 = where it came from +8, state +0x10 = 3) -- without a pad press at all: B could not get out after a change of the
 * co-op devices (a playtest: neither the keys nor the controller) */
static int back_y(void) { int y = (int)G32(T_HELPT + 0xC); return y > 300 && y < 470 ? y : 428; }
static void back_activate(void)
{
    uint32_t o = s_opt_obj;
    s_on_back = 0;
    if (s_page == PG_P2CTL) { s_page = s_ret_page; s_sel = s_ret_sel; s_top = 0; move_sound(); return; }
    if (s_page == PG_ONLINE && s_online_hub) { s_page = PG_HUB; s_online_hub = 0; move_sound(); return; }
    if (s_page == PG_ONLINE) { s_page = PG_COOPMENU; s_netmenu = 1; s_sel = cm_ntop() + NROWS(s_netrows) - 1; s_top = 0; move_sound(); return; }
    if (s_page != PG_HUB && s_page != PG_COOPMENU) { s_page = PG_HUB; s_b_block = 1; move_sound(); return; }
    if (s_page == PG_COOPMENU) return;
    /* the first page: Options is left once every button and the mouse are let go, and the next screen gets no input for
     * a moment (a playtest: the press that chose Back went on to choose on the main menu -- New Game, its difficulty) */
    s_leave_pending = 1; s_leave_t = GetTickCount();
    return;
    if (s_page == PG_COOPMENU) {
        extern volatile int tt_coop_menu_on;
        if (tt_coop_menu_go || s_exit_frames > 0) return;
        if (tt_coop_menu_on) { tt_coop_menu_on = 0; tt_vs_menu_on = 0; tt_sv_menu_on = 0; tt_cq_menu_on = 0; tt_vs_start_pending = 0; tt_dbg("[COOPMENU] back (the Back leaf): co-op off\n"); }
    }
    (void)o;
}
static void opt_leave(void)
{
    uint32_t o = s_opt_obj;
    s_leave_pending = 0;
    if (o < 0x10000u || G32(o + 0x10) != 2u) { tt_dbg("[OPTIONS] Back: the screen not ready (state %u)\n", o >= 0x10000u ? G32(o + 0x10) : 0); return; }
    {   uint32_t a[7] = { 0xA91, 0x3F800000u, 0, 0, 0x3F800000u, 0, 0 };
        tt_gcall(0x000C3680u, 0, 7, a); }
    if (G32(o + 8) != 6u) tt_gcall(0x000C35E0u, 0, 0, NULL);
    G32(o + 4) = G32(o + 8); G32(o + 0x10) = 3u; G32(o + 0x14) = 0x3F800000u;
    tt_dbg("[OPTIONS] Back: Options left for screen %u\n", G32(o + 8));
    s_quiet_until = (GetTickCount() + 350u) | 1u;
}
static int back_here(void) { return s_page != PG_COOPMENU && s_page != PG_GENERAL && !getenv("TT_NOBACKLEAF"); }
static void draw_back(void) { if (!back_here()) return; text_el(T_LABEL, 40, back_y(), 0, s_on_back ? COL_ON : COL_OFF, "Back"); }   /* (Versus: the countdown's tick) */

/* the co-op Difficulty and P2 Bot locked during play (the pause's Co-op Options: screens 6 / 8 are play's): set on the main
 * menu's Co-op menu or Options only (the owner asked). Drawn dim; left / right and clicks do nothing. TT_COOP_NOLOCK: off */
static int row_locked(const Row *w)
{
    uint32_t fe = s_fe_before;
    if (getenv("TT_COOP_LOCKLOG")) { static DWORD lt; if (GetTickCount() - lt > 1000) { lt = GetTickCount(); tt_dbg("[OPTIONS] lock check: screen %u, before it %u\n", G32(0x4AD050u), fe); } }
    return G32(0x4AD050u) == 5 && (fe == 6 || fe == 8) && (w->gfx == GFX_COOP + CO_DIFF || w->gfx == GFX_COOP + CO_BOT) && (w->kind == K_CYCLE || w->kind == K_COLS) && !getenv("TT_COOP_NOLOCK");
}
static void change(const Row *w, int d)
{
    int cnt, cur, v;
    if (row_locked(w)) { static DWORD lt; if (GetTickCount() - lt > 1000) { lt = GetTickCount(); tt_dbg("[OPTIONS] %s locked during play\n", w->label); } return; }
    if (w->kind == K_BIND) {   /* left / right: the controller's button for it */
        if (xbox_BindIsButton(w->gfx)) {
            xbox_BindAssignPad(w->gfx, (xbox_BindPad(w->gfx) + d + BIND_PAD_N_) % BIND_PAD_N_);
            move_sound();
        }
        return;
    }
    if (w->kind == K_DEV) { dev_change(w->gfx, d); move_sound(); return; }
    if (w->kind == K_BIND2) {   /* player 2's controller: the button on it for this */
        xbox_BindAssignPadP(s_ctl_player, w->gfx, (xbox_BindPadP(s_ctl_player, w->gfx) + d + BIND_PAD_N_) % BIND_PAD_N_);
        tt_dbg("[OPTIONS] player %d's %s %s\n", s_ctl_player, w->label, xbox_BindPadName(xbox_BindPadP(s_ctl_player, w->gfx)));
        move_sound();
        return;
    }
    if (w->kind == K_RESET || w->kind == K_RESET2 || w->kind == K_PAGE) return;
    cnt = opt_count(w->gfx); cur = opt_get(w->gfx); v = cur + d;
    if (cnt <= 0) return;
    if (w->kind == K_CYCLE) v = (v + cnt) % cnt;
    else if (w->kind == K_COLS && cnt > 3) { if (v < 0) v = 0; if (v > 2) v = 2; }
    if (v < 0 || v >= cnt || v == cur) return;
    opt_set(w->gfx, v);
    move_sound();
}

/* A on a row: a binding takes the next key, Reset puts them all back */
static void activate(const Row *w)
{
    int vk;
    if (w->kind == K_BIND) {
        for (vk = 1; vk < 256; vk++) s_cap_held[vk] = (unsigned char)xbox_InputKeyDown(vk);   /* (the key or click that started it) */
        s_cap = 1;
        sound(0xA9D, -1.0f);
    } else if (w->kind == K_RESET) {
        xbox_BindResetAll();
        sound(0xA9D, -1.0f);
    } else if (w->kind == K_RESET2) {
        xbox_BindResetPadP(s_ctl_player);
        tt_dbg("[OPTIONS] player %d's controls reset\n", s_ctl_player);
        sound(0xA9D, -1.0f);
    } else if (w->kind == K_BIND2) change(w, 1);
    else if (w->kind == K_PAGE) {   /* player 2's controls; B comes back here */
        s_ret_page = s_page; s_ret_sel = s_sel;
        s_page = PG_P2CTL; s_sel = 0; s_top = 0;
        s_ctl_player = w->gfx >= 2 && w->gfx <= 4 ? w->gfx : 2; s_np2ctl = 0;   /* (2.1: its rows made again, for this player) */
        tt_dbg("[OPTIONS] player %d's controls opened\n", s_ctl_player);
        sound(0xA9D, -1.0f);
    } else if (w->kind == K_CYCLE || w->kind == K_DEV) change(w, 1);
}
/* taking a key: the first key or mouse button to go down (Esc cancels,
 * Delete clears the action's keys); then nothing until every one is let go */
static void capture_poll(void)
{
    int vk, any = 0, n;
    const Row *r = rows(&n);
    for (vk = 1; vk < 256; vk++) {
        int d = xbox_InputKeyDown(vk);
        any |= d;
        if (s_cap == 1 && d && !s_cap_held[vk]) {
            if (vk == VK_F10 || vk == VK_F11 || vk == VK_LWIN || vk == VK_RWIN) continue;
            if (vk == VK_LSHIFT || vk == VK_RSHIFT || vk == VK_LCONTROL || vk == VK_RCONTROL
                || vk == VK_LMENU || vk == VK_RMENU) continue;   /* (the generic one reports too) */
            if (r && s_sel < n && r[s_sel].kind == K_BIND) {
                if (vk == VK_DELETE) xbox_BindClearKeys(r[s_sel].gfx);
                else if (vk != VK_ESCAPE) xbox_BindAssignKey(r[s_sel].gfx, vk);
                tt_dbg("[OPTIONS] %s %s\n", r[s_sel].label, vk == VK_ESCAPE ? "(cancelled)" : vk == VK_DELETE ? "cleared" : xbox_BindKeyName(vk));
            }
            move_sound();
            s_cap = 2;
        }
        if (s_cap == 1) s_cap_held[vk] = (unsigned char)d;
    }
    if (s_cap == 2 && !any) s_cap = 0;
}

/* (The128ReBits v2) the Versus character select's input (vg_draw): the pad's presses and the mouse */
static void vg_start(void);
static int vg_go(void)   /* (CQPICK) Start Match: the class page first; 1 when the page opened */
{
    if (cqpick_on() && s_vg_help != 2) { s_vg_help = 2; move_sound(); tt_dbg("[CQPICK] class page, class %d\n", cq3_menu_class()); return 1; }
    vg_start(); return 0;
}
static void vg_start(void)
{
    vs_fix(); vs_arena_roll(); vs_picks_save(); s_vg_help = 0; s_vg_lock = 0;
    s_sel = 0; tt_coop_menu_go = 1; s_exit_frames = 8;
    tt_vs_start_pending = 1; tt_vs_menu_on = 1;
    sound(0xA9D, -1.0f);
    tt_dbg("[COOPMENU] Start Match chosen (Versus, the character select)\n");
    tt_dbg("[VSMENU] match: %s, player 1 %s (%s), player 2 %s (%s), arena %s\n", s_vs_modes[s_vs_mode], tt_vs_hero_name(0), tt_vs_ctrl_name(0), tt_vs_hero_name(1), tt_vs_ctrl_name(1), s_vs_arenas[s_vs_arena].name);
    if (tt_vs_n() > 2) tt_dbg("[VSMENU] %d players: player 3 %s (%s), player 4 %s (%s)\n", tt_vs_n(), tt_vs_hero_name(2), tt_vs_ctrl_name(2), tt_vs_n() > 3 ? tt_vs_hero_name(3) : "-", tt_vs_ctrl_name(3));
    if (tt_vs_hvv()) tt_dbg("[B8] heroes vs villains: P1+P3 %s, P2+P4 %s\n", tt_vs_side_name(0) ? tt_vs_side_name(0) : "?", tt_vs_side_name(1) ? tt_vs_side_name(1) : "?");
    vs_px_picks();   /* (2.0.4) players 3 and 4 as chosen here too: the character select's Start Match left them the co-op's
                      * stand-ins, Legolas and Gimli (a playtest: the Rohan Warrior and the Uruk Archer came in as them) */
}
/* (block 8) a chosen hero changed by vs_fix (player 1 to the other side in Heroes vs Villains): that player chooses again */
static void vg_unready(const int *was, int skip)
{
    int k, np = vg_n(), first = -1;
    for (k = 0; k < np; k++) if (k != skip && s_vg_ready[k] && s_vs_hero[k] != was[k]) {
        s_vg_ready[k] = 0; if (first < 0) first = k;
        tt_dbg("[B8] player %d's hero changed (%s): to choose again\n", k + 1, s_vs_heroes[s_vs_hero[k]][1]); }
    if (first >= 0 && s_vg_turn > first && skip < 0) { s_vg_turn = first; s_vg_cur = vg_pos(s_vs_hero[first]); }
}
static void vg_pick(int idx)
{
    int lst[VS_NHERO], n = vg_list(lst), np = vg_n(), k, was[4];
    if (vb_grid_on() && idx == n && n > 0 && s_vg_turn < np) {   /* (B10b) Random: one of the heroes open to him */
        int ok[VS_NHERO], m = 0, i;
        for (i = 0; i < n; i++) if (vs_hero_ok(s_vg_turn, lst[i])) ok[m++] = i;
        if (m <= 0) return;
        idx = ok[(((uint32_t)GetTickCount() * 2654435761u) >> 16) % (uint32_t)m];
        tt_dbg("[UI10B] Random -> %s (player %d)\n", s_vs_heroes[lst[idx]][1], s_vg_turn + 1);
    }
    if (s_vg_turn >= np || idx < 0 || idx >= n || !vs_hero_ok(s_vg_turn, lst[idx])) return;
    memcpy(was, s_vs_hero, sizeof was);
    s_vs_hero[s_vg_turn] = lst[idx]; s_vg_ready[s_vg_turn] = 1;
    vs_fix(); vg_unready(was, s_vg_turn);
    tt_dbg("[VSGRID] player %d: %s\n", s_vg_turn + 1, s_vs_heroes[s_vs_hero[s_vg_turn]][1]);
    if (vs_cqm() && np > 1 && s_vg_turn == 0 && !s_vg_ready[1]) {   /* (B28) Conquest: player 2 is the other army's hero, the CPU's (Normal; the ini's p2_control not written) -- a villain for a hero, a hero for a villain */
        int p1v = vs_villain_name(s_vs_heroes[s_vs_hero[0]][0]), i, h = -1;
        vs_ctrl_load(); if (s_vs_ctrl[1] <= 0) s_vs_ctrl[1] = 2;
        for (i = 0; i < n && h < 0; i++) if (lst[i] != s_vs_hero[0] && vs_hero_ok(1, lst[i]) && vs_villain_name(s_vs_heroes[lst[i]][0]) != p1v && strcmp(vb_side(lst[i]), "Giant")) h = lst[i];
        if (h >= 0) { s_vs_hero[1] = h; s_vg_ready[1] = 1; tt_dbg("[B28] Conquest: player 2 the CPU's %s\n", s_vs_heroes[h][1]); }
    }
    for (k = 0; k < np && s_vg_ready[k]; k++) { }
    if (k < np) { s_vg_turn = k; s_vg_cur = vg_pos(s_vs_hero[k]); }
    else { s_vg_turn = np; s_vg_focus = 1; s_vg_row = 0; }   /* (all chosen: on Start Match) */
    vs_picks_save();
    sound(0xA9D, -1.0f);
}
static void vg_undo(void)   /* B: the settings left, or the last choice given back */
{
    int k, np = vg_n();
    if (s_vg_focus == 1 && s_vg_turn < np) { s_vg_focus = 0; move_sound(); return; }
    for (k = np - 1; k >= 0 && !s_vg_ready[k]; k--) { }
    if (k >= 0) { s_vg_ready[k] = 0; s_vg_turn = k; s_vg_cur = vg_pos(s_vs_hero[k]); tt_dbg("[VSGRID] player %d chooses again\n", k + 1); }
    s_vg_focus = 0;
    move_sound();
}
/* (C6S) the other side: the hero he last had there, else the first open one (no giants) */
static void c6s_side_change(void)
{
    static int last[2] = { -1, -1 };
    int lst[VS_NHERO], n = vg_list(lst), cur = !!vs_villain_name(s_vs_heroes[s_vs_hero[0]][0]), want = !cur, i, h = -1, was[4];
    last[cur] = s_vs_hero[0];
    if (last[want] >= 0) for (i = 0; i < n; i++) if (lst[i] == last[want] && vs_hero_ok(0, lst[i])) h = lst[i];
    for (i = 0; i < n && h < 0; i++)
        if (vs_hero_ok(0, lst[i]) && !!vs_villain_name(s_vs_heroes[lst[i]][0]) == want && strcmp(vb_side(lst[i]), "Giant")) h = lst[i];
    if (h < 0) { tt_dbg("[C6S] no hero open on the other side\n"); return; }
    memcpy(was, s_vs_hero, sizeof was);
    s_vs_hero[0] = h; vs_fix(); vg_unready(was, 0);
    s_vg_cur = vg_pos(s_vs_hero[0]); vs_picks_save(); move_sound();
    tt_dbg("[C6S] side: %s (%s)\n", c6s_menu_faction(want), s_vs_heroes[s_vs_hero[0]][1]);
}
static void vg_row_change(int r, int d)
{
    static const int gfx[VG_NROW] = { -1, 7, 2, 3, 4, 12, 5, 6, 8, 9 };
    int np;
    if (r <= 0 || r >= VG_NROW) return;
    if (r == 1 && vs_cqxm_on()) {   /* (CQXM) Toggle Army before the old player-format locks. */
        vs_hero_change(gfx[r], d);
        move_sound();
        return;
    }
    if (vg_side_row(r)) { (void)d; c6s_side_change(); return; }   /* (CQXM) Change Side before the format locks. */
    if (vg_class_row(r)) { cq3_menu_set(cq3_menu_class() + (d < 0 ? 2 : 1)); move_sound(); return; }   /* (CQ3) */
    if (r == 4 && (vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode)) {
        vs42_change(s_vs_mode, d); move_sound(); return;
    }
    if (vb_lock(r, d)) return;   /* (B10b) */
    if (r >= 6 && r - 6 >= vg_n()) return;
    if (r == 4 && !tt_heroes_on() && vs_old19()) return;
    if (r == 1 && s_vs_mode != 0 && !(s_vs_mode == 2 && !vs_old20())) return;
    { int was[4]; memcpy(was, s_vs_hero, sizeof was); vs_hero_change(gfx[r], d); vg_unready(was, -1); }   /* (block 8) */
    if (r == 4) { vg_reset(); s_vg_focus = 1; s_vg_row = 4; }   /* (another mode, other heroes: all choose again) */
    np = vg_n();
    if (r == 1) { int k; for (k = 0; k < np && s_vg_ready[k]; k++) { } s_vg_turn = k; }   /* (more or fewer players: the first without a hero chooses) */
    vs_picks_save();
    move_sound();
}
static void vg_tick(uint32_t edge)
{
    int lst[VS_NHERO], n = vg_list(lst), np = vg_n();
    if (s_vg_help == 2) {   /* (CQPICK) */
        if (edge & (B_LEFT | B_RIGHT)) { cq3_menu_set(cq3_menu_class() + ((edge & B_LEFT) ? 2 : 1)); move_sound(); }
        if (edge & (B_A | B_START)) { tt_dbg("[CQPICK] start as class %d\n", cq3_menu_class()); vg_start(); return; }
        if (edge & B_B) { s_vg_help = 0; s_b_block = 1; move_sound(); }
        return;
    }
    if (s_vg_help) { if (edge & (B_A | B_B | B_X | B_START)) { s_vg_help = 0; if (edge & B_B) s_b_block = 1; move_sound(); } return; }   /* (B10b) */
    if (fin9_on()) { s_vg_ready[0] = 1; s_vg_turn = np; if (s_vg_focus == 0) { s_vg_focus = 1; s_vg_row = 0; } }   /* (FIN9) */
    if (edge & B_START) { vg_go(); return; }   /* (CQPICK) */
    if (edge & B_B) { if (vg_b_local()) { vg_undo(); s_b_block = 1; } return; }
    if ((edge & B_X) && vb_text_on()) { s_vg_help = 1; move_sound(); tt_dbg("[UI10B] the rules shown (X)\n"); return; }
    if ((edge & B_Y) && vb_grid_on()) { vb_fill(); return; }
    if (s_vg_focus == 0) {
        int c = s_vg_cur; n = vb_ncell(n);   /* (B10b: Random) */
        if (s_vg_turn >= np || n <= 0) { if (edge & (B_UP | B_DOWN | B_LEFT | B_RIGHT | B_A)) { s_vg_focus = 1; move_sound(); } return; }
        if (edge & B_LEFT) { if (c % VG_COLS > 0) c--; }
        if (edge & B_RIGHT) { if (c % VG_COLS < VG_COLS - 1 && c + 1 < n) c++; else { s_vg_focus = 1; s_vg_row = 0; move_sound(); return; } }
        if (edge & B_UP) { if (c - VG_COLS >= 0) c -= VG_COLS; }
        if (edge & B_DOWN) { if (c + VG_COLS < n) c += VG_COLS; else if (c / VG_COLS < (n - 1) / VG_COLS) c = n - 1; }
        if (c != s_vg_cur) { s_vg_cur = c; move_sound(); }
        if (edge & B_A) vg_pick(s_vg_cur);
        return;
    }
    if (edge & B_UP) { int r = s_vg_row - 1; while (r > 0 && vg_hide(r)) r--; if (r >= 0) { s_vg_row = r; move_sound(); } }   /* (B22: past the hidden rows) */
    if (edge & B_DOWN) { int r = s_vg_row + 1; while (r < VG_NROW && vg_hide(r)) r++; if (r < VG_NROW) { s_vg_row = r; move_sound(); } }
    if (edge & (B_LEFT | B_RIGHT)) {
        if (s_vg_row == 0) { if ((edge & B_LEFT) && s_vg_turn < np) { s_vg_focus = 0; move_sound(); } }
        else vg_row_change(s_vg_row, (edge & B_LEFT) ? -1 : 1);
    }
    if (edge & B_A) { if (s_vg_row == 0) vg_go(); else vg_row_change(s_vg_row, 1); }   /* (CQPICK) */
}
static int vg_mouse(float x, float y, int moved, int clk)
{
    int lst[VS_NHERO], n = vg_list(lst), np = vg_n(), i;
    if (!moved && !clk) return 1;
    if (clk && getenv("TT_MOUSELOG")) tt_dbg("[VGMOUSE] click at %.0f,%.0f: focus %d row %d cell %d gallery %d help %d\n", x, y, s_vg_focus, s_vg_row, s_vg_cur, vg_gallery(), s_vg_help);
    if (s_vg_help == 2) {   /* (CQPICK) a click on a class: that class; on the chosen one again: start */
        int c = x >= 24 && x < 624 && y >= 92 && y < 292 ? (int)(x - 24) / 200 : -1;
        if (c >= 0 && c < 3 && clk) { if (c == cq3_menu_class()) vg_start(); else { cq3_menu_set(c); move_sound(); } }
        return 1;
    }
    if (s_vg_help) { if (clk) { s_vg_help = 0; move_sound(); } return 1; }   /* (B10b: a click closes the rules) */
    if (vg_gallery()) {   /* (block 7) an arena's picture: that arena; elsewhere over the gallery nothing */
        int l[VS_NARENA + 1], cur, na = vg_gallery_list(l, &cur);
        for (i = 0; i < na; i++) {
            int gc = vm_on() ? vm_gcols() : VG_COLS, gp = vm_on() ? vm_gpitch() : VG_PITCH, gs = vm_on() ? vm_gcell() + 4 : VG_CELL;   /* (2.0.6) */
            int cx = VG_X0 + (i % gc) * gp, cy = VG_Y0 + (i / gc) * gp;
            if (x < cx || x >= cx + gs || y < cy || y >= cy + gs) continue;
            if (clk && i != cur) { s_vs_arena_rand = l[i] == VS_NARENA; if (l[i] < VS_NARENA) s_vs_arena = l[i]; vs_fix(); vs_picks_save(); move_sound();
                tt_dbg("[VSMENU] arena: %s (mouse)\n", s_vs_arena_rand ? "Random" : s_vs_arenas[s_vs_arena].name); }
            return 1;
        }
        if (x < VG_PX - 4 && y < VG_CY) return 1;
    }
    for (i = 0; i < vb_ncell(n); i++) {   /* a picture (B10b: Random last) */
        int cx = VG_X0 + (i % VG_COLS) * VG_PITCH, cy = VG_Y0 + (i / VG_COLS) * VG_PITCH;
        if (x < cx || x >= cx + VG_CELL || y < cy || y >= cy + VG_CELL) continue;
        if (s_vg_turn >= np) return 1;   /* (all chosen: a card gives one back) */
        if (s_vg_focus != 0 || s_vg_cur != i) { s_vg_focus = 0; s_vg_cur = i; move_sound(); }
        if (clk) vg_pick(i);
        return 1;
    }
    for (i = 0; i < np; i++) {   /* a card: that player's turn */
        int cx = vm_on() ? vm_cx(i) : 20 + i * (VG_CW + 4), cw = vm_on() ? vm_cw() : VG_CW, cy = vm_on() ? vm_cy() : VG_CY, ch = vm_on() ? vm_ch() : VG_CH;   /* (2.0.6) */
        if (x < cx || x >= cx + cw || y < cy || y >= cy + ch) continue;
        if (clk) { s_vg_ready[i] = 0; s_vg_turn = i; s_vg_focus = 0; s_vg_cur = vg_pos(s_vs_hero[i]); move_sound(); tt_dbg("[VSGRID] player %d chooses again (mouse)\n", i + 1); }
        return 1;
    }
    if (y >= back_y() - 4 && y < back_y() + 24) {   /* (B10b) the hint at the bottom left: Y's; the Help prompt: the rules */
        if (vb_grid_on() && x >= 20 && x < 280) { if (clk) vb_fill(); return 1; }
        if (vb_text_on() && x >= 284 && x < 372) { if (clk) { s_vg_help = 1; move_sound(); tt_dbg("[UI10B] the rules shown (mouse)\n"); } return 1; }
    }
    for (i = 0; i < VG_NROW; i++) {   /* a setting */
        int ry = vg_vy(i) + (getenv("TT_VS_OLDROWHIT") ? 0 : 4);   /* (2.0.4) the row's box on its words: they sit 16 below the row's top
            * (the marker's 17), the box was 4 too high -- a click on Start Match's lower half went to Players (a playtest) */
        if (vg_hide(i)) continue;
        if (x < VG_PX - 4 || x >= 636 || y < ry - (i == 0 ? 6 : 0) || y >= ry + VG_PSTEP) continue;   /* (Start Match: a little more room above) */
        /* (2.0.4) the arenas' pictures open (the Arena row chosen): passing over the other rows on the way to them leaves them open --
         * the rows between closed them and the heroes' grid came back under the pointer, a click there chose a hero (a playtest: the
         * arena select "jumps to something else"). Another row by a click, or the pointer resting on it 0.35 s. TT_VS_OLDGALHOVER: as before */
        if (vg_gallery() && i != 2 && !clk && !getenv("TT_VS_OLDGALHOVER")) {
            static int hr = -1; static uint32_t ht;
            if (hr != i) { hr = i; ht = GetTickCount(); return 1; }
            if (GetTickCount() - ht < 350u) return 1;
            hr = -1; }
        if (s_vg_focus != 1 || s_vg_row != i) { s_vg_focus = 1; s_vg_row = i; move_sound(); }
        if (clk) { if (i == 0) vg_go(); else vg_row_change(i, x < VG_PX + 64 + 93 ? -1 : 1); }   /* (CQPICK) */
        return 1;
    }
    return 1;
}

/* a frame (menus.c's tick) */
void tt_opt_tick(void)
{
    s_frames++;
    cq19u_cursor(0);
    { extern int tt_net_chat_open(void); if (tt_net_chat_open()) return; }   /* (2.1: the online chat has the keyboard) */
    static uint32_t prev;
    static DWORD rep_t;
    /* (1.9.3) what the pad's last read holds, and anything pressed since the
     * last frame: at a high frame rate most frames see no read, and taken as
     * let go there, every read was a new press -- a held stick or d-pad ran
     * down the page */
    uint32_t now = s_held_acc | s_held_last, edge, rep = 0;
    s_held_acc = 0;
    static int was_up;
    {   /* (2.1) the Online menu left (B, Escape, a click elsewhere, the menu closed): out of the online game too -- hosting or
         * joined, every player back to Host Game / Join Game */
        static int net_was;
        if (s_netmenu && opt_up() && s_page == PG_COOPMENU) net_was = 1;
        else if (net_was && tt_net_coop_flow()) net_was = 0;   /* (the host on his way to the map: still connected) */
        else if (net_was && (s_page == PG_ONLINE || (s_page == PG_P2CTL && s_ret_page == PG_ONLINE)) && opt_up()) ;   /* (its Online Options: still in the online game) */
        else if (net_was) { net_was = 0; s_netmenu = 0; s_sel = 0; if (tt_net_lobby_state()) { tt_dbg("[NETMENU] the Online menu left: out of the online game\n"); tt_net_lobby_leave(); } }
    }
    if (!opt_up()) { prev = 0; s_cap = 0; s_leave_pending = 0; was_up = 0; return; }
    if (!was_up) {   /* (1.9.8) just opened: what is held (A that chose Options on the pause page) is no press here -- it opened
                      * General Options at once, a playtest, until tried a few times */
        was_up = 1; prev = now | B_A | B_START | B_B | B_X | B_Y; return; }
    if (s_leave_pending) { if ((!now && !s_mouse_down) || GetTickCount() - s_leave_t > 2000u) opt_leave(); prev = now; return; }
    if (s_cap) { capture_poll(); prev = now; return; }   /* (keys held over it make no press after) */
    {   /* the mouse wheel: the page's rows up or down (on the first page, its choice) */
        static LONG wseen;
        LONG w = xbox_fb_wheel, dw = w - wseen;
        wseen = w;
        if (dw && ours()) {
            int n;
            const Row *r = rows(&n);
            if (s_page == PG_HUB) {
                int v = s_hub_sel - (int)dw;
                if (v < 0) v = 0;
                if (v > hub_n() - 1) v = hub_n() - 1;
                if (v != s_hub_sel) { s_hub_sel = v; move_sound(); }
            } else if (s_page == PG_COOPMENU) {   /* (2.1) the Co-op menu's rows: the view moves, the choice kept in it (on New / Load Game: left there) */
                if (getenv("TT_WHEELLOG")) tt_dbg("[COOPMENU] wheel %ld: rows %d, view at %d\n", (long)dw, n, s_cm_rtop);
                if (!s_netmenu && !s_vsmenu && n > CM_SHOWN) {
                    int t = s_cm_rtop - (int)dw, mx = n - CM_SHOWN, nt = cm_ntop();
                    if (t < 0) t = 0;
                    if (t > mx) t = mx;
                    if (t != s_cm_rtop) {
                        s_cm_rtop = t;
                        if (s_sel >= nt && s_sel - nt < t) s_sel = nt + t;
                        if (s_sel >= nt && s_sel - nt > t + CM_SHOWN - 1) s_sel = nt + t + CM_SHOWN - 1;
                        move_sound();
                    }
                }
            } else if (r && n > 0) {
                int t = s_top - (int)dw, mx = n > ROW_SHOWN ? n - ROW_SHOWN : 0;
                if (t < 0) t = 0;
                if (t > mx) t = mx;
                if (t != s_top) {
                    s_top = t;
                    if (s_sel < s_top) s_sel = s_top;
                    if (s_sel > s_top + ROW_SHOWN - 1) s_sel = s_top + ROW_SHOWN - 1;
                    move_sound();
                }
            }
        }
    }
    edge = now & ~prev;
    /* held: again after 0.4 s, then every 0.12 s */
    if ((now & (B_UP | B_DOWN | B_LEFT | B_RIGHT)) && !(edge & (B_UP | B_DOWN | B_LEFT | B_RIGHT))) {
        if (GetTickCount() - rep_t > 400) { rep = now & (B_UP | B_DOWN | B_LEFT | B_RIGHT); rep_t = GetTickCount() - 280; }
    } else rep_t = GetTickCount();
    prev = now;
    edge |= rep;
    if (s_on_back && back_here()) {   /* (1.9.8) the Back leaf chosen */
        if (edge & (B_UP | B_RIGHT)) { s_on_back = 0; move_sound(); }
        else if (edge & (B_A | B_START)) back_activate();
        else if (edge & B_B) { s_on_back = 0; if (s_page != PG_HUB && s_page != PG_COOPMENU) back_activate(); }
        return;
    }
    if (s_page == PG_COOPMENU) {
        {   /* (2.0.4) the choice made and Options still up 1.5 s on: B again (a black screen otherwise, the cover on and no way on) */
            static uint32_t gt; static int tries;
            if (!tt_coop_menu_go || s_exit_frames > 0 || G32(0x4AD050u) != 5 || getenv("TT_OPT_OLDEXIT")) { if (!tt_coop_menu_go) { gt = 0; tries = 0; } }
            else if (!gt) gt = GetTickCount();
            else if (GetTickCount() - gt > 1500u && tries < 6) { uint32_t o = s_opt_obj;
                gt = GetTickCount(); tries++; s_exit_frames = 8;
                tt_dbg("[COOPMENU] still on Options after the choice: out again (%d) -- its state %u, to screen %u, next %u\n", tries, o >= 0x10000u ? G32(o + 0x10) : 0, o >= 0x10000u ? G32(o + 8) : 0, o >= 0x10000u ? G32(o + 4) : 0);
                if (tries >= 2 && o >= 0x10000u && !getenv("TT_OPT_NOFORCEEXIT")) {   /* (2.0.4) B not taken (after a match and the way back): left
                    * as our Back leaf leaves it, for the main menu -- the screen it was to go back to may be play's, from the pause */
                    if (G32(o + 8) != 4u) { tt_dbg("[COOPMENU] Options was to go back to screen %u: the main menu instead\n", G32(o + 8)); G32(o + 8) = 4u; }
                    if (G32(o + 0x10) == 2u) opt_leave(); } }
        }
        if (s_exit_frames > 0 || tt_coop_menu_go || G32(0x4AD050u) != 5) return;
        if (s_vsmenu && vg_on()) { vg_tick(edge); return; }
        if (edge & B_UP) { if (s_sel > 0) { s_sel--; move_sound(); } }
        if (edge & B_DOWN) { if (s_sel < CM_N - 1) { s_sel++; move_sound(); } else if (back_here()) { s_on_back = 1; move_sound(); return; } }
        {   int nr, nt = cm_ntop(); const Row *rr = cm_rows(&nr);
            if (s_netmenu) {
                if (s_sel >= nt && (edge & (B_LEFT | B_RIGHT)) && tt_net_lobby_change(rr[s_sel - nt].gfx, (edge & B_LEFT) ? -1 : 1)) move_sound();
                if (s_sel < nt && (edge & (B_A | B_START))) net_top_action(s_sel);
                if (s_sel >= nt && rr[s_sel - nt].kind == K_ONLINEPG && (edge & (B_A | B_START))) { s_page = PG_ONLINE; s_sel = 0; s_top = 0; sound(0xA9D, -1.0f); tt_dbg("[NETMENU] Online Options\n"); return; }
                if (s_sel > CM_N - 1) s_sel = CM_N - 1;
                net_type_keys(s_sel - nt);   /* (2.1) the address and the port typed on their rows */
                return;
            }
            if (s_sel >= nt && (edge & (B_LEFT | B_RIGHT))) {
                const Row *w = &rr[s_sel - nt]; int d = (edge & B_LEFT) ? -1 : 1;
                if (w->kind == K_VSHERO) { vs_hero_change(w->gfx, d); move_sound(); }
                else change(w, d);
            }
            if (s_sel >= nt && (edge & B_A) && rr[s_sel - nt].kind != K_VSHERO) { activate(&rr[s_sel - nt]); return; }   /* (P2 Controls: its page; the press is used up -- going on, it chose New Game on the new page's first row) */
            if (s_sel < nt && (edge & (B_A | B_START))) {
                tt_coop_menu_go = s_sel + 1; s_exit_frames = 8;
                if (s_vsmenu) { tt_vs_start_pending = 1; tt_vs_menu_on = 1; vs_arena_roll(); vs_picks_save(); }
                sound(0xA9D, -1.0f);
                tt_dbg("[COOPMENU] %s chosen%s\n", cm_top(s_sel), s_vsmenu ? " (Versus)" : "");
                if (s_vsmenu) tt_dbg("[VSMENU] match: %s, player 1 %s (%s), player 2 %s (%s), arena %s\n", s_vs_modes[s_vs_mode], tt_vs_hero_name(0), tt_vs_ctrl_name(0), tt_vs_hero_name(1), tt_vs_ctrl_name(1), s_vs_arenas[s_vs_arena].name);
                if (s_vsmenu && tt_vs_n() > 2) tt_dbg("[VSMENU] %d players: player 3 %s (%s), player 4 %s (%s)\n", tt_vs_n(), tt_vs_hero_name(2), tt_vs_ctrl_name(2), tt_vs_n() > 3 ? tt_vs_hero_name(3) : "-", tt_vs_ctrl_name(3));
                vs_px_picks();
            }
        }
        return;
    }
    if (s_page == PG_GENERAL) {
        if (edge & B_B) { s_page = PG_HUB; s_b_block = 1; move_sound(); }
        return;
    }
    if (s_page == PG_HUB) {
        if (edge & B_UP) { if (s_hub_sel > 0) { s_hub_sel--; move_sound(); } }
        if (edge & B_DOWN) { if (s_hub_sel < hub_n() - 1) { s_hub_sel++; move_sound(); } else if (back_here()) { s_on_back = 1; move_sound(); return; } }
        if (edge & (B_A | B_START)) {
            s_page = hub_page(s_hub_sel); s_online_hub = s_page == PG_ONLINE;
            s_sel = 0; s_top = 0;
            sound(0xA9D, -1.0f);
        }
        return;
    }
    {
        int n;
        const Row *r = rows(&n);
        if (!r) return;
        if (edge & B_B) {
            if (s_page == PG_P2CTL) { s_page = s_ret_page; s_sel = s_ret_sel; s_top = 0; }   /* (back where it was opened: Co-op Options or the Co-op menu) */
            else if (s_page == PG_ONLINE && s_online_hub) { s_page = PG_HUB; s_online_hub = 0; }
            else if (s_page == PG_ONLINE) { s_page = PG_COOPMENU; s_netmenu = 1; s_sel = cm_ntop() + NROWS(s_netrows) - 1; s_top = 0; }   /* (2.1: back to the Online menu) */
            else s_page = PG_HUB;
            s_b_block = 1; move_sound(); return;
        }
        if (edge & B_UP) { if (s_sel > 0) { s_sel--; move_sound(); } }
        if (edge & B_DOWN) { if (s_sel < n - 1) { s_sel++; move_sound(); } else if (back_here()) { s_on_back = 1; move_sound(); return; } }
        if (edge & B_LEFT) change(&r[s_sel], -1);
        if (edge & B_RIGHT) change(&r[s_sel], 1);
        if (edge & B_A) activate(&r[s_sel]);
    }
}

/* ---- the mouse on our pages (menus.c, each frame the pointer is up):
 * our rows are known here, so the pointer chooses and clicks them directly
 * (menus.c's way for the game's pages -- walking the chosen one there with
 * up / down presses -- went back and forth between two rows at a high frame
 * rate and a click could open a page and leave it at once). (x, y) in the
 * page's 640 x 480; moved: the pointer moved this frame; clk: a click;
 * down: the button held. 1 = ours (menus.c does nothing more). ---- */
int tt_opt_mouse(float x, float y, int moved, int clk, int down)
{
    { extern int tt_net_joiner_waiting(void); if (s_netmenu && s_page == PG_COOPMENU && tt_net_joiner_waiting()) return 1; }   /* (2.1: no input while the host chooses) */
    static int drag = -1;
    int n, i;
    const Row *r;
    s_mouse_down = down;
    if (!ours()) { if (s_sens_drag >= 0) { int v = s_sens_drag; s_sens_drag = -1; opt_set(GFX_MOUSE_SENS, v); } drag = -1; return 0; }
    if (s_leave_pending) return 1;
    if (getenv("TT_MOUSELOG")) {   /* testing */
        static int lp = -1, lh = -1, ls = -1;
        if (lp != s_page || lh != s_hub_sel || ls != s_sel) { tt_dbg("[OPTM] page %d hub %d sel %d at %.0f,%.0f clk %d\n", s_page, s_hub_sel, s_sel, x, y, clk); lp = s_page; lh = s_hub_sel; ls = s_sel; }
    }
    if (back_here() && !s_cap) {   /* (1.9.8) the Back leaf */
        int over = x >= 20.0f && x < 150.0f && fabsf(y - (float)(back_y() + 15)) < 18.0f;
        if (over && (moved || clk) && !s_on_back) { s_on_back = 1; move_sound(); }
        if (over && clk) { back_activate(); return 1; }
        if (over) return 1;
        if (moved && s_on_back) s_on_back = 0;
    }
    if (s_page == PG_COOPMENU) {
        int hit = -1, k2;
        if (s_exit_frames > 0 || tt_coop_menu_go || G32(0x4AD050u) != 5) return 1;
        if (s_vsmenu && vg_on()) return vg_mouse(x, y, moved, clk);
        int nr, nt = cm_ntop(); const Row *rr = cm_rows(&nr);
        for (i = 0; i < nt; i++) if (x >= 200 && x < 440 && fabsf(y - (CM_TOPY + i * CM_TOPSTEP + 15)) < CM_TOPSTEP * 0.5f) hit = i;
        { int rt = cm_rtop(nr), shown = s_netmenu || s_vsmenu ? nr : CM_SHOWN;   /* (2.1: the rows in view) */
          for (i = rt; i < nr && i < rt + shown; i++) if (x >= 10 && x < 630 && fabsf(y - (CM_ROWY + (i - rt) * CM_STEP + 17)) < CM_STEP * 0.5f) hit = i + nt; }
        if (hit >= 0 && (moved || clk) && hit != s_sel) { s_sel = hit; move_sound(); }
        if (hit >= 0 && clk) {
            if (hit < nt && s_netmenu) { net_top_action(hit); return 1; }   /* (2.1: the Online menu's own -- not the Co-op menu's New / Load Game) */
            if (hit >= nt && s_netmenu && rr[hit - nt].kind == K_ONLINEPG) { s_page = PG_ONLINE; s_sel = 0; s_top = 0; sound(0xA9D, -1.0f); return 1; }
            if (hit >= nt && s_netmenu) { if (tt_net_lobby_change(rr[hit - nt].gfx, x < (s_colx[0] + 600) / 2 ? -1 : 1)) move_sound(); return 1; }
            if (hit < nt) { tt_coop_menu_go = hit + 1; s_exit_frames = 8; if (s_vsmenu) { tt_vs_start_pending = 1; tt_vs_menu_on = 1; vs_arena_roll(); vs_picks_save(); vs_px_picks(); } sound(0xA9D, -1.0f); tt_dbg("[COOPMENU] %s chosen (mouse)\n", cm_top(hit)); }
            else { const Row *w = &rr[hit - nt]; int cnt;
                if (w->kind == K_VSHERO) {   /* (1.9.7) the left half of the value (its "<" too) back, the right half (">") on */
                    if (x >= s_colx[0] - 60) { vs_hero_change(w->gfx, x < (s_colx[0] + 600) / 2 ? -1 : 1); move_sound(); } return 1; }
                if (w->kind == K_PAGE) activate(w);
                else if (w->kind == K_DEV) { dev_change(w->gfx, x < (s_colx[0] + 600) / 2 ? -1 : 1); move_sound(); }   /* (2.1: a device row by mouse: left half back, right half on) */
                else if (w->kind == K_CYCLE) { if (x >= s_colx[0] - 8 && x < s_colx[1] - 4) change(w, -1); else if (x >= s_colx[1] - 4 && x < s_colx[2] + 60) change(w, 1); }
                else { cnt = opt_count(w->gfx);
                    for (k2 = 0; k2 < cnt && k2 < 3; k2++) if (x >= s_colx[k2] - 8 && x < s_colx[k2] + 120 && k2 != opt_get(w->gfx)) { opt_set(w->gfx, k2); move_sound(); } } }
        }
        return 1;
    }
    if (s_page == PG_HUB) {
        int hit = -1;
        for (i = 0; i < hub_n(); i++)
            if (x >= 180 && x < 520 && fabsf(y - (150 + i * 60 + 15)) < 30) hit = i;
        if (hit >= 0 && (moved || clk) && hit != s_hub_sel) { s_hub_sel = hit; move_sound(); }
        if (hit >= 0 && clk) {
            s_page = hub_page(hit); s_online_hub = s_page == PG_ONLINE;
            s_sel = 0; s_top = 0;
            sound(0xA9D, -1.0f);
        }
        return 1;
    }
    if (s_cap) return 1;   /* taking a key (a click is one too) */
    r = rows(&n);
    if (!r) return 1;
    if (!down) {
        if (s_sens_drag >= 0) { int v = s_sens_drag; s_sens_drag = -1; if (v != opt_get(GFX_MOUSE_SENS)) opt_set(GFX_MOUSE_SENS, v); }   /* (2.0.4) let go: set */
        drag = -1;
    }
    if (drag >= 0 && drag < n && r[drag].kind == K_SLIDER) {   /* a knob dragged */
        int cnt = opt_count(r[drag].gfx), v;
        if (cnt > 1) {
            v = (int)floorf((x - 262.0f) / 317.0f * (cnt - 1) + 0.5f);
            if (v < 0) v = 0;
            if (v > cnt - 1) v = cnt - 1;
            if (r[drag].gfx == GFX_MOUSE_SENS && !getenv("TT_OLDSENSDRAG")) { if (v != opt_get(GFX_MOUSE_SENS)) { s_sens_drag = v; move_sound(); } }
            else if (v != opt_get(r[drag].gfx)) { opt_set(r[drag].gfx, v); move_sound(); }
        }
        return 1;
    }
    /* the "..." above and below: a click scrolls */
    if (clk && y < ROW_Y0 - 4 && s_top > 0) { s_sel = s_top - 1; move_sound(); return 1; }
    if (clk && y > ROW_Y0 + ROW_SHOWN * ROW_STEP - 14 && y < ROW_Y0 + ROW_SHOWN * ROW_STEP + 20 && s_top + ROW_SHOWN < n) {
        s_sel = s_top + ROW_SHOWN; move_sound(); return 1;
    }
    for (i = s_top; i < n && i < s_top + ROW_SHOWN; i++) {
        const Row *w = &r[i];
        int ry = ROW_Y0 + (i - s_top) * ROW_STEP, cnt, k;
        if (fabsf(y - (ry + 17)) >= ROW_STEP * 0.5f || x < 10 || x > 630) continue;
        if ((moved || clk) && s_sel != i) { s_sel = i; move_sound(); }
        if (!clk) return 1;
        if (w->kind == K_BIND) {   /* its keys: take a new one; the controller's button: the next */
            if (x >= 480 && xbox_BindIsButton(w->gfx)) change(w, x < 500 ? -1 : 1);
            else if (x >= 200 && x < 480) activate(w);
            return 1;
        }
        if (w->kind == K_RESET || w->kind == K_RESET2) { if (x < 330) activate(w); return 1; }
        if (w->kind == K_PAGE) { activate(w); return 1; }
        if (w->kind == K_BIND2) { if (x >= 290 && x < 530) change(w, x < 410 ? -1 : 1); return 1; }
        if (w->kind == K_DEV) { if (x >= s_colx[0] - 20) change(w, x < s_colx[0] + 6 ? -1 : 1); return 1; }
        cnt = opt_count(w->gfx);
        if (w->kind == K_COLS) {
            for (k = 0; k < cnt && k < 3; k++)
                if (x >= s_colx[k] - 8 && x < s_colx[k] + 120 && k != opt_get(w->gfx)) { opt_set(w->gfx, k); move_sound(); }
        } else if (w->kind == K_CYCLE) {
            if (x >= s_colx[0] - 8 && x < s_colx[1] - 4) change(w, -1);
            else if (x >= s_colx[1] - 4 && x < s_colx[2] + 60) change(w, 1);
        } else if (x >= 222 && x < 600) {   /* the slider: the knob to the click, and dragged while held */
            drag = i;
            return tt_opt_mouse(x, y, 0, 0, 1);
        }
        return 1;
    }
    return 1;
}

int tt_coop_setting_replace(void) { return tt_coop_setting(CO_REPLACE); }

/* (TAS, versus_tas.inc) every choice of the menus a match is made from, as numbers: set 0 into w (their count returned),
 * 1 from it (n of them; a file with fewer leaves the rest). New ones go at the end */
int tt_tas_menu(int32_t *w, int n, int set)
{
    int k = 0, i, v; extern volatile int tt_coop_menu_on;
#define TAS_V(x) do { if (k < n) { if (set) x = w[k]; else w[k] = (int32_t)x; } k++; } while (0)
    if (!set) { for (i = 0; i < CO_N; i++) (void)tt_coop_setting(i); cq3_menu_class(); vs42_load(); vs_ctrl_load(); vs_format_load(); (void)tt_vs_camera_mode(); }   /* (from the ini first) */
    TAS_V(tt_vs_menu_on); TAS_V(tt_sv_menu_on); TAS_V(tt_cq_menu_on); TAS_V(tt_coop_menu_on); TAS_V(s_vsmenu);
    for (i = 0; i < 16; i++) { v = i < CO_N ? s_coop_v[i] : -1; TAS_V(v); if (set && k <= n && i < CO_N) s_coop_v[i] = v; }
    TAS_V(s_vs_goal_i); TAS_V(s_vs_sv_solo); TAS_V(s_vs_sv_start_i);
    for (i = 0; i < 4; i++) TAS_V(s_vs_hero[i]);
    TAS_V(s_vs_arena); TAS_V(s_vs_mode); TAS_V(s_vs_p4on); TAS_V(s_vs_tp3); TAS_V(s_vs_tp4);
    TAS_V(vs42_difficulty[0]); TAS_V(vs42_difficulty[1]); TAS_V(vs42_loaded); TAS_V(s_vs_arena_rand);
    for (i = 0; i < 4; i++) TAS_V(s_vs_ctrl[i]);
    TAS_V(s_vs_cpu_over); TAS_V(s_vs_format); TAS_V(s_cq3_class); TAS_V(s_vs_camera);
    v = tt_vs_cqx_menu_size(); TAS_V(v); if (set && k <= n) s_tas_cqsize = v;
#undef TAS_V
    if (set) {   /* (a file from elsewhere: nothing out of its table) */
        if (s_vs_mode < 0 || s_vs_mode > 3) s_vs_mode = 0;
        if (s_vs_arena < 0 || s_vs_arena >= VS_NARENA) s_vs_arena = 0;
        for (i = 0; i < 4; i++) if (s_vs_hero[i] < 0 || s_vs_hero[i] >= VS_NHERO) s_vs_hero[i] = 0;
        for (i = 0; i < CO_N; i++) if (s_coop_v[i] >= s_coop_cnt[i]) s_coop_v[i] = s_coop_def[i];
        vs_px_picks(); tt_dbg("[TAS] the menu's choices put back: mode %d, arena %d, hero %d\n", s_vs_mode, s_vs_arena, s_vs_hero[0]); }
    return k < n ? k : n;
}
void tt_tas_ini(char *out, int n) { coop_ini(out, n); }

#include "roster.inc"      /* the campaign's character grid, over the character select */
#include "menu_modes.inc"  /* (2.0.6) the Versus, Survival and Conquest pages */
#include "tt_hwatch.inc"   /* (testing) who writes over a word of the game's memory */

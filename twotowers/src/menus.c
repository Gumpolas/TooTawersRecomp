/* menus.c -- the main menu's Exit, and the mouse in the menus.
 *
 * The front end draws its screens from "elements" (0xDC bytes each, the
 * same kind the HUD uses): +0x08 x, +0x0C y, +0x10 w, +0x14 h (640x480),
 * +0x20 colour (0xAARRGGBB), +0x24 on, +0x2C font, +0x30 1 for text,
 * +0x34 the text (UTF-16, in the string table). Each is drawn by
 * 0x000C8940 (thiscall); the wrapper there (twotowers_manual.c) tells
 * tt_menu_el which ones were drawn this frame.
 *
 * The main menu (front-end screen 4; its object at 0x4AD050 + 0x3864:
 * +0x10 its state, 0 the menu, 1 "press start", 3 the difficulty; +0x14
 * the item chosen, 0..3) draws New Game, Load Game, Options and Credits as
 * elements 8..11 of its table at 0x432728 (y 260, 290, 320, 350; the chosen
 * one in 0xFF9FD2F0, the others 0xFF28364E) and a glowing swoosh behind the
 * chosen one (the object at 0x4A02F8, moved by 0x000CB590). Exit is item 4:
 * an element of ours (a copy of Credits' at y 380, the text "Exit") drawn
 * with them; the menu's own code treats a choice past 3 as nothing, so only
 * moving down from Credits (0x00079180) and the colours (0x00079870) need
 * help, and pressing A or Start on it ends the game.
 */
#include <ctype.h>
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "tt_env.h"   /* (1.9.3) getenv looked up once per name */
#include <string.h>
#include <math.h>

extern ptrdiff_t xbox_GetMemoryOffset(void);
#define G8(a)  (*(volatile uint8_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
#define G16(a) (*(volatile uint16_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
#define G32(a) (*(volatile uint32_t *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
#define GF(a)  (*(volatile float *)(xbox_GetMemoryOffset() + (uint32_t)(a)))
extern void tt_dbg(const char *fmt, ...);
extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args);

#define FE_SCREEN   0x4AD050u
#define MM_OBJ      (0x4AD050u + 0x3864u)   /* the main menu screen */
#define MM_TABLE    0x432728u               /* its elements */
#define EL_SIZE     0xDCu
#define MM_CREDITS  (MM_TABLE + 11 * EL_SIZE)
#define MM_SWOOSH   0x4A02F8u
#define COL_ON      0xFF9FD2F0u
#define COL_OFF     0xFF28364Eu
/* ours, in guest memory nothing else uses (after the ECTS HUD's two elements
 * at 0x4BA000, the tail of the developer-switch table retail never fills) */
#define EXIT_EL     0x4BA400u
#define EXIT_TXT    0x4BA500u
/* Co-op (twotowers_manual.c's co-op): item 4, under Credits; Exit moves down to item 5. Choosing it turns co-op on
 * and hands the press to the game as Load Game (its own save, character select and mission map follow); New Game
 * or Load Game turn it off. Its element sits after the ECTS HUD's (0x4BA1C0, text 0x4BA2A0). */
#define COOP_EL     0x4BA1C0u
#define COOP_TXT    0x4BA2A0u
#define ITEM_COOP   4
#define ITEM_VS     5   /* (1.9.7) Versus, under Co-op: Exit moves down to item 6 */
/* (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there */
/* (2.0.4) Survival and Conquest taken out of the release (too much to keep working on every map): since then finished and back in: TT_VS_NEWMODES=0 takes them out */
static int mm_sv_on(void) { const char *e; extern int tt_newmodes_on(void); return tt_newmodes_on() && !getenv("TT_VS_OLD19") && !((e = getenv("TT_VS_OLD22")) && atoi(e) == 1) && !((e = getenv("TT_VS_OLD21")) && atoi(e) == 1) && !((e = getenv("TT_VS_OLD20")) && atoi(e) == 1); }
/* (B28) Conquest, its own mode under Survival. TT_VS_OLD28=1: not there */
static int mm_cq_on(void) { const char *e = getenv("TT_VS_OLD28"); return mm_sv_on() && !(e && atoi(e) == 1); }
/* (2.0.4) Survival and Conquest in a column of their own at the right of the main menu (right from any item, left or B back),
 * the list as it was: Co-op, Versus, Exit. Their item numbers follow Exit's */
#define ITEM_EXIT   6
#define ITEM_SV     7
#define ITEM_CQ     8
#define SIDE_CX     512   /* the column's middle (640-wide frame) */
#define SIDE_W      250
static int s_side_from = ITEM_VS;   /* (the list's item the column was entered from: left goes back there) */
static uint32_t s_vs_el, s_vs_txt;   /* its element and words (contiguous memory of ours) */
static uint32_t s_sv_el, s_sv_txt;   /* (B22) Survival's */
static uint32_t s_cq_el, s_cq_txt;   /* (B28) Conquest's */
extern volatile int tt_vs_menu_on, tt_vs_screen_req, tt_sv_menu_on, tt_cq_menu_on;
extern volatile int tt_coop_menu_on;

static int exit_on(void)
{
    static int on = -1;
    if (on < 0) { const char *e = getenv("TT_NOEXIT"); on = !(e && *e && *e != '0'); }
    return on;
}

/* ---- the elements drawn this frame ---- */
#define MAXEL 256
static uint32_t s_el[2][MAXEL], s_ret[2][MAXEL];
static int s_nel[2], s_cur;
static unsigned s_frame_seen;
static volatile uint32_t s_tint_el, s_tint_col, s_tint_saved, s_tint_on;
/* and its leaf drawn lit: the leaf's picture (+0xB8) swapped for the lit one */
static volatile uint32_t s_tint2_el, s_tint2_tex, s_tint2_dim, s_tint2_saved, s_tint2_on;
/* the title screen's "Press START button": the key when it is played with
 * the keyboard ("Press Enter", the key bound to Start) */
#define PRESS_EL   (0x432728u + 4 * 0xDCu)
#define PRESS_TXT  0x4BA540u
static uint32_t s_press_saved;
static int s_press_on;
static int press_kb(void)
{
    extern int xbox_GfxGet(int id);
    extern int xbox_InputLastDevice(void);
    int pr = xbox_GfxGet(13);      /* Button prompts: 0 automatic .. 4 keyboard */
    if (pr == 4) return 1;
    return pr == 0 && xbox_InputLastDevice() != 0;   /* (automatic: unless a pad was used last) */
}
volatile uint32_t tt_unav_word_el, tt_unav_text;   /* (heroes.c, co-op) the label word to read "Unavailable" in this draw */
static uint32_t s_unav_saved; static int s_unav_on;
/* co-op: the story's levels play once. On the mission select (screen 1; place n is level n, 0-13), a level any hero
 * has completed (0x000D2420's bytes: 0x4AB68F + hero * 15 + level) is "Already Beaten" in a co-op game: its hero lines
 * (elements 0x42D590, 0x42D66C, 0x42D748, 0x42D824, filled by 0x00075250) give way to those words, and A / Start on it
 * do nothing. Once the game is finished (a hero has completed level 11, Hornburg Courtyard, or 13, the secret mission) the
 * levels are open again. Only 13 counted before, so a finished game kept them locked (a playtest). TT_COOP_NOLEVELLOCK: off */
extern volatile int tt_coop_menu_on;
static int coop_game_cleared(void) { int h; if (getenv("TT_COOP_TESTCLEARED")) return 1; if (getenv("TT_COOP_TESTNOTCLEARED")) return 0;   /* (test: as cleared, or not) */
    for (h = 1; h <= 4; h++) if (G8(0x4AB68Fu + (uint32_t)h * 15u + 11u) == 1 || G8(0x4AB68Fu + (uint32_t)h * 15u + 13u) == 1) return 1; return 0; }
int tt_coop_level_locked(int lv)
{
    int h;
    if (!tt_coop_menu_on || lv < 0 || lv > 13 || getenv("TT_COOP_NOLEVELLOCK") || coop_game_cleared()) return 0;
    {   extern int tt_heroes_h4_guest_rec(void); int h4 = !tt_heroes_h4_guest_rec() || getenv("TT_COOP_LOCKH4OLD");   /* (2.0.1) hero 4's row only while it is Isildur's: an extra hero's records
                                                                                     * are swapped in there while he is in front on the select -- Boromir's own
                                                                                     * finish of the Gates of Moria made it "Already Beaten" and his pick did nothing
                                                                                     * (a playtest) */
        if (getenv("TT_COOP_TESTZEROLV") && h4) { static int z; if (!z) { int q; z = 1; for (q = 1; q <= 4; q++) G8(0x4AB68Fu + (uint32_t)q * 15u + (uint32_t)atoi(getenv("TT_COOP_TESTZEROLV"))) = 0; } }   /* (test: that level nobody's yet) */
        for (h = 1; h <= (h4 ? 4 : 3); h++) if (G8(0x4AB68Fu + (uint32_t)h * 15u + (uint32_t)lv) == 1) return 1; }   /* (test: hero 4's row alone) */
    return 0;
}
static uint32_t s_beaten_txt, s_beaten_saved34; static int s_beaten_on, s_beaten_hid[3];
static int beaten_here(void) { int c = (int)G32(0x4AD050u + 8u + 0x10u); return G32(0x4AD050u) == 1 && c >= 0 && c <= 13 && tt_coop_level_locked(c); }
#define SHOP_REPLAY_LEAF 0x00425520u   /* the upgrade shop's Replay: its leaf (42, 373) and its word (11, 419) */
#define SHOP_REPLAY_WORD 0x004256D8u
#define STATS_REPLAY_LEAF 0x00426CD0u   /* the mission stats' Replay: its leaf (42, 373) and its word (11, 419) */
#define STATS_REPLAY_WORD 0x00426E88u
static int s_replay_hidden[4];
static int replay_slot(uint32_t el) { return el == SHOP_REPLAY_LEAF ? 0 : el == SHOP_REPLAY_WORD ? 1 : el == STATS_REPLAY_LEAF ? 2 : el == STATS_REPLAY_WORD ? 3 : -1; }
/* (1.9.7) Impossible on New Game's difficulty screen: a fourth word of ours right of Expert (a copy of Expert's
 * element), the four spread over the row. Its state is the setting (Gameplay Options' Impossible); the game's own
 * cursor stays on Expert while it is chosen (imp_screen) */
#define DIFF_EASY   0x00432B74u
#define DIFF_NORMAL 0x00432C50u
#define DIFF_EXPERT 0x00432D2Cu
static uint32_t s_imp_el, s_imp_txt;
static volatile int s_diff_swoosh = -1;
static int diff_here(void);
int tt_diff_swoosh_x(int k, int def) { static const int cxs[3] = { 85, 228, 375 }; return diff_here() && k >= 0 && k < 3 && !getenv("TT_NODIFFSWOOSH") ? cxs[k] : def; }   /* (2.1) the game's own swoosh for Easy, Normal, Expert at the words diff_layout moved, as the mouse's */   /* (2.1) the swoosh to difficulty k (0 Easy .. 3 Impossible) at the next draw: the mouse's choices and Impossible have it too */
static int diff_here(void) { return G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 3 && G32(MM_OBJ + 4) != 6 && !tt_coop_menu_on && !tt_vs_menu_on && !getenv("TT_NOIMPWORD"); }
static void diff_layout(uint32_t el)
{
    static const int cx[3] = { 85, 228, 375 };
    int k = el == DIFF_EASY ? 0 : el == DIFF_NORMAL ? 1 : el == DIFF_EXPERT ? 2 : -1;
    extern int tt_coop_setting(int i);
    if (k < 0 || !diff_here()) return;
    G32(el + 8) = (uint32_t)(cx[k] - 85); G32(el + 0x10) = 170;
    if (k == 2 && tt_coop_setting(6) == 1) G32(el + 0x20) = 0xFF28364Eu;   /* (Impossible chosen: Expert dim) */
}
static void diff_imp_draw(void)
{
    extern int tt_coop_setting(int i); extern int tt_tr16(const char *en, uint16_t *out, int max);
    uint16_t t[24]; int n, i;
    if (!diff_here()) return;
    if (!s_imp_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_imp_el = xbox_ContiguousAlloc(0x200, 16u); s_imp_txt = s_imp_el ? s_imp_el + 0x100 : 0; }
    if (!s_imp_el) return;
    for (i = 0; i < (int)EL_SIZE; i += 4) G32(s_imp_el + (uint32_t)i) = G32(DIFF_EXPERT + (uint32_t)i);
    n = tt_tr16("Impossible", t, 24);
    for (i = 0; i < n; i++) G16(s_imp_txt + 2u * (uint32_t)i) = t[i];
    G16(s_imp_txt + 2u * (uint32_t)n) = 0;
    G32(s_imp_el + 0x34) = s_imp_txt;
    G32(s_imp_el + 8) = 460; G32(s_imp_el + 0x10) = 170;
    G32(s_imp_el + 0x20) = tt_coop_setting(6) == 1 && G32(MM_OBJ + 0x18) == 2 ? 0xFF9FD2F0u : 0xFF28364Eu;
    G8(s_imp_el + 0x24) = 1;
    if (s_diff_swoosh >= 0) { int k = s_diff_swoosh; s_diff_swoosh = -1;   /* (the game's own, at its row's height 0x18A, across from the word's middle: 85, 228, 375; ours 545) */
        if (k <= 3 && !getenv("TT_NODIFFSWOOSH")) { static const int cxs[4] = { 85, 228, 375, 545 }; uint32_t a[3] = { 0x1A, (uint32_t)cxs[k], 0x18Au }; tt_gcall(0x000CB590u, 0x4A02F8u, 3, a); } }
    tt_gcall(0x000C8940u, s_imp_el, 0, NULL);
}
/* (1.9.7) and on Options > General Options' Difficulty row (the game's own page: the words at y 333, a ring pair over
 * the chosen at y 318): a fourth column, Impossible, the four spread over the row; chosen, the game's Expert is kept
 * underneath with its ring hidden */
#define GO_LBL      0x00435438u   /* "Difficulty:" (lit 0xFF77EAF8 while its row is the cursor's) */
static const uint32_t s_go_word[3] = { 0x00435B18u, 0x00435BF4u, 0x00435CD0u };
static const uint32_t s_go_ring[3][2] = { { 0x00434AC4u, 0x00434BA0u }, { 0x00434C7Cu, 0x00434D58u }, { 0x00434E34u, 0x00434F10u } };
static uint32_t s_go_el;   /* ours: the word, then the ring pair */
static volatile int s_go_expert, s_go_row, s_go_seen;   /* the game's Expert chosen, the row the cursor's, seen this frame */
static int s_go_hid[2];
static DWORD s_go_t;   /* (2.0.4) when the row was last seen: its cursor and Expert are this moment's, not a page's ago */
static int s_go_imp_pending;   /* (2.0.4) a click on Impossible while another difficulty was chosen: Impossible once Expert is */
static int s_imp_hover;   /* (2.0.4) New Game's Impossible set by the pointer passing over it only */
static int go_here(void) { return (G32(FE_SCREEN) == 5 || G32(FE_SCREEN) == 8 || G32(FE_SCREEN) == 6) && G32(s_go_word[2] + 0x0C) == 333u && G32(s_go_word[2] + 0x30) == 1u && !getenv("TT_NOIMPWORD"); }
static void go_layout(uint32_t el)
{
    static const int cx[4] = { 255, 373, 499, 590 };   /* (the game's own three kept where they are: its cursor's glow is drawn there) */
    extern int tt_coop_setting(int i); extern void tt_coop_setting_set(int i, int v);
    int k;
    if (!go_here()) { s_go_imp_pending = 0; return; }
    for (k = 0; k < 3; k++) {
        if (el == s_go_word[k]) { if (k == 2) G32(el + 8) = (uint32_t)(cx[k] - 64 - 8); if (k == 2) { s_go_seen = 1; s_go_row = G32(GO_LBL + 0x20) == 0xFF77EAF8u; s_go_t = GetTickCount(); } }
        if (el == s_go_ring[k][0] || el == s_go_ring[k][1]) {
            int j = el == s_go_ring[k][1];
            if (k == 2) {
                s_go_expert = G8(el + 0x24) != 0 || s_go_hid[j];
                if (s_go_expert && s_go_imp_pending && j == 0) { s_go_imp_pending = 0; tt_coop_setting_set(6, 1); tt_dbg("[MENU] General Options: Impossible (click, by Expert)\n"); }
                if (!s_go_expert && tt_coop_setting(6) == 1 && j == 0) { tt_coop_setting_set(6, 0); tt_dbg("[MENU] General Options: Impossible off (another difficulty)\n"); }
                if (tt_coop_setting(6) == 1 && G8(el + 0x24)) { s_go_hid[j] = 1; G8(el + 0x24) = 0; }
            }
        }
    }
}
static void go_done(uint32_t el)
{
    extern int tt_coop_setting(int i); extern int tt_tr16(const char *en, uint16_t *out, int max);
    int j;
    for (j = 0; j < 2; j++) if (el == s_go_ring[2][j] && s_go_hid[j]) { G8(el + 0x24) = 1; s_go_hid[j] = 0; }
    if (el != s_go_word[2] || !go_here()) return;
    if (!s_go_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_go_el = xbox_ContiguousAlloc(0x400, 16u); }
    if (!s_go_el) return;
    {   uint32_t w = s_go_el, t = s_go_el + 0x300, i; uint16_t tx[24]; int n = tt_tr16("Impossible", tx, 24), imp = tt_coop_setting(6) == 1;
        for (j = 0; j < 2; j++) { uint32_t r = s_go_el + 0xDC * (uint32_t)(j + 1);
            for (i = 0; i < EL_SIZE; i += 4) G32(r + i) = G32(s_go_ring[2][j] + i);
            G32(r + 8) = 590 - 32; G8(r + 0x24) = (uint8_t)imp;
            tt_gcall(0x000C8940u, r, 0, NULL); }
        for (i = 0; i < EL_SIZE; i += 4) G32(w + i) = G32(el + i);
        for (i = 0; i < (uint32_t)n; i++) G16(t + 2 * i) = tx[i];
        G16(t + 2 * (uint32_t)n) = 0; G32(w + 0x34) = t; G32(w + 8) = 590 - 64; G8(w + 0x24) = 1;
        tt_gcall(0x000C8940u, w, 0, NULL);
    }
}
/* (2.0.6) the roster (roster.inc) over the character select: the select's own elements are not drawn meanwhile (their words
 * would show through it: the game puts words over pictures whatever the order) */
extern int tt_roster_open(void); extern int tt_select_places(void);
static uint32_t s_ro_hid_el; static uint8_t s_ro_hid_v;
int tt_menu_kb(void) { return press_kb(); }
void tt_menu_el(uint32_t el, uint32_t ret)
{
    if (ret >= 0x00076E00u && ret < 0x00077000u && el >= 0x10000u && el < 0x04000000u && G32(FE_SCREEN) == 1 && tt_roster_open()) { s_ro_hid_el = el; s_ro_hid_v = G8(el + 0x24); G8(el + 0x24) = 0; }
    else if (el >= 0x0042DAB8u && el < 0x0042E198u && G32(FE_SCREEN) == 1 && (tt_roster_open() || (tt_select_places() > 5 && G32(el + 0x20) >> 24 < 0x80u))) { s_ro_hid_el = el; s_ro_hid_v = G8(el + 0x24); G8(el + 0x24) = 0; }   /* the game's words under its four ("Level 3"): not over the roster, and only the front one's in a full ring */
    if ((el == 0x0042D590u || el == 0x0042D66Cu || el == 0x0042D748u || el == 0x0042D824u) && ret == 0x00076F17u && beaten_here()) {   /* (co-op: "Already Beaten" in the hero lines' place) */
        if (el == 0x0042D590u) {
            if (!s_beaten_txt) {
                extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); extern int tt_tr16(const char *en, uint16_t *out, int max);
                uint16_t t[48]; int i, n = tt_tr16("Already Beaten", t, 47);
                if ((s_beaten_txt = xbox_ContiguousAlloc(128, 16u)) != 0) { for (i = 0; i < n; i++) G16(s_beaten_txt + 2 * i) = t[i]; G16(s_beaten_txt + 2 * i) = 0; }
            }
            if (s_beaten_txt) { s_beaten_saved34 = G32(el + 0x34); G32(el + 0x34) = s_beaten_txt; s_beaten_on = 1; }
        } else { int k = el == 0x0042D66Cu ? 0 : el == 0x0042D748u ? 1 : 2; s_beaten_hid[k] = G8(el + 0x24) + 1; G8(el + 0x24) = 0; }
    }
    diff_layout(el);
    go_layout(el);
    if (getenv("TT_GOLOG") && go_here()) { int x = (int)G32(el + 8), y = (int)G32(el + 0xC); static DWORD lt; static int n;
        if (y >= 290 && y <= 360 && x >= 420 && x <= 560 && n < 40 && GetTickCount() - lt > 50) { lt = GetTickCount(); n++; tt_dbg("[GOLOG] %08X x %d y %d w %d h %d on %u tex %08X col %08X from %08X\n", el, x, y, (int)G32(el + 0x10), (int)G32(el + 0x14), G8(el + 0x24), G32(el + 0xB8), G32(el + 0x20), ret); } }
    {   /* co-op: Replay not drawn on the shops, nor on player 2's stats screen (only player 1's stats keep the
         * game's Replay: the screens follow each other) */
        extern int tt_coop_post_on(void); extern int tt_coop_post_ph; int k = replay_slot(el);
        if (k >= 0 && tt_coop_post_on() && ((k < 2 && G32(0x4AD050u) == 10) || (k >= 2 && G32(0x4AD050u) == 9 && tt_coop_post_ph == 1)) && G8(el + 0x24)) {
            s_replay_hidden[k] = 1; G8(el + 0x24) = 0;
            if (k == 2) { static uint32_t lt; if (GetTickCount() - lt > 5000u) tt_dbg("[COOPPOST] player 2's stats screen: Replay not drawn\n"); lt = GetTickCount(); } }
    }
    if (el && el == tt_unav_word_el && tt_unav_text) { s_unav_saved = G32(el + 0x34); G32(el + 0x34) = tt_unav_text; s_unav_on = 1; }   /* (the label routine sets the word every frame, just before this draw) */
    if (el < 0x10000u || (el >= 0x04000000u && (el < 0x80000000u || el >= 0x88000000u))) return;
    if (el == PRESS_EL && G32(0x4AD050u) == 4 && press_kb()) {
        extern const char *xbox_BindKeyName(int vk);
        extern int xbox_BindKey(int a, int i);
        extern int tt_tr16(const char *en, uint16_t *out, int max);
        uint16_t t[64], kw[32];
        const char *k = xbox_BindKey(8, 0) ? xbox_BindKeyName(xbox_BindKey(8, 0)) : "Enter";
        int i, n = tt_tr16("Press {k}", t, 64), kn = tt_tr16(k && *k ? k : "Enter", kw, 32), o = 0;
        for (i = 0; i < n && o < 30; i++) {   /* (the words in the chosen language: lang.c) */
            if (t[i] == '{' && i + 2 < n && t[i + 1] == 'k' && t[i + 2] == '}') {
                int j;
                for (j = 0; j < kn && o < 30; j++) G16(PRESS_TXT + 2 * o++) = kw[j];
                i += 2;
            } else G16(PRESS_TXT + 2 * o++) = t[i];
        }
        G16(PRESS_TXT + 2 * o) = 0;
        s_press_saved = G32(el + 0x34); G32(el + 0x34) = PRESS_TXT; s_press_on = 1;
    }
    if (el == s_tint_el && s_tint_el) { s_tint_saved = G32(el + 0x20); G32(el + 0x20) = s_tint_col; s_tint_on = 1; }
    if (el == s_tint2_el && s_tint2_el && s_tint2_tex && G32(el + 0xB8) == s_tint2_dim) { s_tint2_saved = G32(el + 0xB8); G32(el + 0xB8) = s_tint2_tex; s_tint2_on = 1; }
    if (s_nel[s_cur] < MAXEL) { s_ret[s_cur][s_nel[s_cur]] = ret; s_el[s_cur][s_nel[s_cur]++] = el; }
    if (getenv("TT_ELDUMP") && (int)G32(FE_SCREEN) == atoi(getenv("TT_ELDUMP")) && (G32(FE_SCREEN) != 4 || G32(MM_OBJ + 0x10) == 3)) { static uint32_t seen[64]; static int ns; int i; for (i = 0; i < ns && seen[i] != el; i++) ;
        if (i == ns && ns < 64) { char t[40]; int k; uint32_t tp = G32(el + 0x34); seen[ns++] = el;
            for (k = 0; k < 30 && tp >= 0x10000u && G16(tp + 2 * k); k++) t[k] = (char)G16(tp + 2 * k); t[k] = 0;
            tt_dbg("[ELDUMP] %08X from %08X: x %d y %d w %d h %d col %08X on %u font %d text %u '%s' tex %08X\n", el, ret, (int)G32(el + 8), (int)G32(el + 0xC), (int)G32(el + 0x10), (int)G32(el + 0x14), G32(el + 0x20), G8(el + 0x24), (int)G32(el + 0x2C), G32(el + 0x30), t, G32(el + 0xB8)); } }
}
/* text drawn outside the elements (0x0003F1C0, in the box last set by
 * 0x0007E500, in the colour at 0x3A783C) */
typedef struct { int x, y, w, h; uint32_t col, txt, ret; } TextDraw;
#define MAXTX 128
static TextDraw s_tx[2][MAXTX];
static int s_ntx[2];
static int s_box[4];
void tt_menu_box(int x, int y, int w, int h) { s_box[0] = x; s_box[1] = y; s_box[2] = w; s_box[3] = h; }
void tt_menu_text(uint32_t txt, uint32_t ret)
{
    TextDraw *t;
    if (ret >= 0x000C8940u && ret < 0x000C9054u) return;   /* an element's (tt_menu_el) */
    if (s_ntx[s_cur] >= MAXTX) return;
    t = &s_tx[s_cur][s_ntx[s_cur]++];
    t->x = s_box[0]; t->y = s_box[1]; t->w = s_box[2]; t->h = s_box[3];
    t->col = G32(0x3A783C); t->txt = txt; t->ret = ret;
}
/* lists drawn by the game's list (0x000D0700: dialogs' Yes / No and the
 * like): +0xF0 the chosen item, +0xF4 the first shown, +0xF8 how many,
 * +0x100 how many shown, +0xC0 a byte each (0: can't be chosen), +0x1C4 the
 * font (the rows' height) */
typedef struct { uint32_t obj; int x, y; } ListDraw;
#define MAXLS 8
static ListDraw s_ls[2][MAXLS];
static int s_nls[2];
void tt_menu_list(uint32_t obj, int x, int y)
{
    int i;
    for (i = 0; i < s_nls[s_cur]; i++) if (s_ls[s_cur][i].obj == obj) { s_ls[s_cur][i].x = x; s_ls[s_cur][i].y = y; return; }
    if (s_nls[s_cur] < MAXLS) { s_ls[s_cur][s_nls[s_cur]].obj = obj; s_ls[s_cur][s_nls[s_cur]].x = x; s_ls[s_cur][s_nls[s_cur]].y = y; s_nls[s_cur]++; }
}
/* after it is drawn: its own colour back */
void tt_menu_el_done(uint32_t el)
{
    if (s_ro_hid_el && el == s_ro_hid_el) { G8(el + 0x24) = s_ro_hid_v; s_ro_hid_el = 0; }
    if (el == 0x0042D590u && s_beaten_on) { G32(el + 0x34) = s_beaten_saved34; s_beaten_on = 0; }
    if (el == 0x0042D66Cu || el == 0x0042D748u || el == 0x0042D824u) { int k = el == 0x0042D66Cu ? 0 : el == 0x0042D748u ? 1 : 2; if (s_beaten_hid[k]) { G8(el + 0x24) = (uint8_t)(s_beaten_hid[k] - 1); s_beaten_hid[k] = 0; } }
    { int k = replay_slot(el); if (k >= 0 && s_replay_hidden[k]) { s_replay_hidden[k] = 0; G8(el + 0x24) = 1; } }
    if (s_unav_on && el == tt_unav_word_el) { G32(el + 0x34) = s_unav_saved; s_unav_on = 0; }
    if (G32(FE_SCREEN) == 1) { extern void tt_map_research(void); tt_map_research(); }
    if (el == 0x00430ADCu) { extern void tt_coop_select_draw(void); extern void tt_roster_draw(void); if (!tt_roster_open()) tt_coop_select_draw(); tt_roster_draw(); }   /* the character select's last element (Help): co-op's prompt on top */
    if (el == DIFF_EXPERT) diff_imp_draw();
    go_done(el);
    if (s_tint_on && el == s_tint_el) { G32(el + 0x20) = s_tint_saved; s_tint_on = 0; }
    if (s_press_on && el == PRESS_EL) { G32(el + 0x34) = s_press_saved; s_press_on = 0; }
    if (s_tint2_on && el == s_tint2_el) { G32(el + 0xB8) = s_tint2_saved; s_tint2_on = 0; }
}
/* a frame of the front end begins (the main loop's tick): the list just drawn becomes "last frame's" */
static void el_flip(void)
{
    s_cur ^= 1;
    s_nel[s_cur] = 0;
    s_ntx[s_cur] = 0;
    s_nls[s_cur] = 0;
    s_frame_seen++;
}
static void el_log(void)
{
    static DWORD last;
    int i, p = s_cur ^ 1;
    if (!getenv("TT_MENULOG") || GetTickCount() - last < 1500) return;
    last = GetTickCount();
    tt_dbg("[MENU] screen %u: %d elements drawn\n", G32(FE_SCREEN), s_nel[p]);
    for (i = 0; i < s_nel[p]; i++) {
        uint32_t e = s_el[p][i], t = G32(e + 0x34);
        char s[48]; int k = 0;
        if (G32(e + 0x30) == 1 && t >= 0x10000u && t < 0x88000000u)
            for (; k < 40 && G16(t + 2 * k); k++) s[k] = (char)(G16(t + 2 * k) < 128 ? G16(t + 2 * k) : '?');
        s[k] = 0;
        tt_dbg("[MENU]  %08X r%06X xy %d,%d wh %d,%d col %08X on %u f %u t %u 18 %X 1C %X %s\n", e,
               s_ret[p][i], (int)G32(e + 8), (int)G32(e + 0xC), (int)G32(e + 0x10), (int)G32(e + 0x14), G32(e + 0x20), G8(e + 0x24),
               G32(e + 0x2C), G32(e + 0x30), G32(e + 0x18), G32(e + 0x1C), s);
        if (getenv("TT_MENULOG_B8") && !G32(e + 0x30)) tt_dbg("[MENU]   tex %08X +4 %u +B8 %08X +BC %08X +28 %08X\n", e, G32(e + 4), G32(e + 0xB8), G32(e + 0xBC), G32(e + 0x28));
        if (G32(e + 0x10) == 96 && G32(e + 0x14) == 75) {   /* a leaf: all of it */
            char hx[0xDC * 3 + 1]; int b;
            for (b = 0; b < 0xDC; b++) snprintf(hx + 3 * b, 4, "%02X ", G8(e + b));
            tt_dbg("[MENU]   leaf %08X: %s\n", e, hx);
        }
    }
    for (i = 0; i < s_nls[p]; i++) {
        uint32_t o = s_ls[p][i].obj;
        tt_dbg("[MENU]  list %08X at %d,%d: chosen %u, first %u, %u items, %u shown, font %u, flags %02X %02X\n", o, s_ls[p][i].x, s_ls[p][i].y,
               G32(o + 0xF0), G32(o + 0xF4), G32(o + 0xF8), G32(o + 0x100), G32(o + 0x1C4), G8(o + 0xFC), G8(o + 0xFD));
    }
    for (i = 0; i < s_ntx[p]; i++) {
        TextDraw *t = &s_tx[p][i];
        char s[48]; int k = 0;
        if (t->txt >= 0x10000u && t->txt < 0x88000000u)
            for (; k < 40 && G16(t->txt + 2 * k); k++) s[k] = (char)(G16(t->txt + 2 * k) < 128 ? G16(t->txt + 2 * k) : '?');
        s[k] = 0;
        tt_dbg("[MENU]  text r%06X xy %d,%d wh %d,%d col %08X %s\n", t->ret, t->x, t->y, t->w, t->h, t->col, s);
    }
}

/* ---- the main menu's Exit ---- */
static volatile int s_exit_go;   /* A / Start on Exit (the input thread) -> the game thread ends the game */
static int mm_here(uint32_t scr) { return scr == MM_OBJ && G32(FE_SCREEN) == 4 && G32(scr + 0x10) == 0; }
/* the items still shown: the menu, or its fade out to another screen (state 3 with +4, the next screen, set to Credits,
 * the saves or Options; with +4 unchanged state 3 is New Game's difficulty, the items gone) */
static int mm_shown(uint32_t scr)
{
    uint32_t nx = G32(scr + 4);
    return mm_here(scr) || (scr == MM_OBJ && G32(FE_SCREEN) == 4 && G32(scr + 0x10) == 3 && (nx == 2 || nx == 3 || nx == 5));
}
static int s_coop_opening;   /* Co-op chosen: the game leaves as for Options (item 2), Co-op stays lit */
static volatile DWORD s_open_t; static volatile int s_open_item, s_open_tries;   /* (1.9.7) when, which, and our own presses since (the game not taking the player's) */
static int s_coop_keep;      /* the next New / Load press is the Co-op menu's (co-op kept on) */
static volatile int tt_coop_cover;   /* the Co-op menu's New / Load on their way: the screen black (ptr_overlay) */
/* (1.9.7) the game's own step between its items (Options to Credits), for ours under them: with Versus, three
 * items at 30 apart reached into the Help prompt */
static int32_t mm_step(void)
{
    int32_t d = (int32_t)G32(MM_CREDITS + 0x0C) - (int32_t)G32(MM_CREDITS - EL_SIZE + 0x0C);
    return d >= 16 && d <= 40 ? d : 26;
}
extern int tt_athelas(void);   /* (heroes.c) the edition for the Athelas launcher: no Co-op and no Versus, Exit two rows higher */
static void exit_el_setup(void)
{
    extern int tt_tr16(const char *en, uint16_t *out, int max);
    uint16_t txt[24];
    uint32_t i, n = (uint32_t)tt_tr16("Exit", txt, 24);   /* (in the chosen language: lang.c) */
    for (i = 0; i < EL_SIZE; i += 4) G32(EXIT_EL + i) = G32(MM_CREDITS + i);
    G32(EXIT_EL + 0x0C) = G32(MM_CREDITS + 0x0C) + (tt_athelas() ? 1 : 3) * mm_step();   /* (under Co-op and Versus) */
    for (i = 0; i < n; i++) G16(EXIT_TXT + 2 * i) = txt[i];
    G16(EXIT_TXT + 2 * i) = 0;
    G32(EXIT_EL + 0x34) = EXIT_TXT;
    n = (uint32_t)tt_tr16("Co-op", txt, 24);
    for (i = 0; i < EL_SIZE; i += 4) G32(COOP_EL + i) = G32(MM_CREDITS + i);
    G32(COOP_EL + 0x0C) = G32(MM_CREDITS + 0x0C) + mm_step();
    for (i = 0; i < n; i++) G16(COOP_TXT + 2 * i) = txt[i];
    G16(COOP_TXT + 2 * i) = 0;
    G32(COOP_EL + 0x34) = COOP_TXT;
    if (!s_vs_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_vs_el = xbox_ContiguousAlloc(0x200, 16u); s_vs_txt = s_vs_el ? s_vs_el + 0x100 : 0; }
    if (s_vs_el) {
        n = (uint32_t)tt_tr16("Versus", txt, 24);
        for (i = 0; i < EL_SIZE; i += 4) G32(s_vs_el + i) = G32(MM_CREDITS + i);
        G32(s_vs_el + 0x0C) = G32(MM_CREDITS + 0x0C) + 2 * mm_step();
        for (i = 0; i < n; i++) G16(s_vs_txt + 2 * i) = txt[i];
        G16(s_vs_txt + 2 * i) = 0;
        G32(s_vs_el + 0x34) = s_vs_txt;
    }
    if (!mm_sv_on()) return;
    if (!s_sv_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_sv_el = xbox_ContiguousAlloc(0x200, 16u); s_sv_txt = s_sv_el ? s_sv_el + 0x100 : 0; }
    if (s_sv_el) {   /* (B22) */
        n = (uint32_t)tt_tr16("Survival", txt, 24);
        for (i = 0; i < EL_SIZE; i += 4) G32(s_sv_el + i) = G32(MM_CREDITS + i);
        G32(s_sv_el + 0x08) = SIDE_CX - SIDE_W / 2; G32(s_sv_el + 0x10) = SIDE_W;   /* (2.0.4) the right-hand column */
        G32(s_sv_el + 0x0C) = G32(MM_CREDITS + 0x0C);
        for (i = 0; i < n; i++) G16(s_sv_txt + 2 * i) = txt[i];
        G16(s_sv_txt + 2 * i) = 0;
        G32(s_sv_el + 0x34) = s_sv_txt;
    }
    if (!mm_cq_on()) return;
    if (!s_cq_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_cq_el = xbox_ContiguousAlloc(0x200, 16u); s_cq_txt = s_cq_el ? s_cq_el + 0x100 : 0; }
    if (s_cq_el) {   /* (B28) */
        n = (uint32_t)tt_tr16("Conquest", txt, 24);
        for (i = 0; i < EL_SIZE; i += 4) G32(s_cq_el + i) = G32(MM_CREDITS + i);
        G32(s_cq_el + 0x08) = SIDE_CX - SIDE_W / 2; G32(s_cq_el + 0x10) = SIDE_W;
        G32(s_cq_el + 0x0C) = G32(MM_CREDITS + 0x0C) + mm_step();
        for (i = 0; i < n; i++) G16(s_cq_txt + 2 * i) = txt[i];
        G16(s_cq_txt + 2 * i) = 0;
        G32(s_cq_el + 0x34) = s_cq_txt;
    }
}
static void play_sound(uint32_t id, float pan)
{
    uint32_t a[6];
    float one = 1.0f, zero = 0.0f;
    memcpy(&a[1], &one, 4); memcpy(&a[2], &zero, 4); memcpy(&a[3], &pan, 4); memcpy(&a[4], &one, 4);
    a[0] = id; a[5] = 0;
    tt_gcall(0x000C3640u, 0, 6, a);
}
static void swoosh_to(int idx)
{
    uint32_t a[3] = { 0x1A, 0x140, (uint32_t)((idx - (idx == ITEM_EXIT && tt_athelas() ? 2 : 0)) * 0x1C + 0x104) };
    if (idx >= ITEM_SV) {   /* (2.0.4) the right-hand column: across from its word, at its height (Credits', row 3, by its element's y) */
        uint32_t el = idx == ITEM_SV ? s_sv_el : s_cq_el;
        if (!el) return;
        a[1] = (uint32_t)SIDE_CX; a[2] = (uint32_t)((int)G32(el + 0xC) + (3 * 0x1C + 0x104) - (int)G32(MM_CREDITS + 0x0C));
    }
    tt_gcall(0x000CB590u, MM_SWOOSH, 3, a);
}
/* the main menu's "down" (0x00079180): from Credits to Exit; 1 = done here */
int tt_mm_down(uint32_t scr)
{
    uint32_t cur = G32(scr + 0x14), to = cur + 1;
    if (getenv("TT_MMLOG")) tt_dbg("[MMDOWN] scr %08X cur %u here %d sub %u screen %u\n", scr, cur, mm_here(scr), G32(scr + 0x10), G32(FE_SCREEN));
    if (mm_here(scr) && cur >= ITEM_SV) return 1;   /* (2.0.4: the right-hand column moves by side_pad) */
    if (!mm_here(scr) || cur < 3 || to > (uint32_t)(exit_on() ? ITEM_EXIT : ITEM_VS)) return 0;   /* Credits -> Co-op -> Versus -> Exit */
    if (to == ITEM_COOP && tt_athelas()) { if (!exit_on()) return 0; to = ITEM_EXIT; }
    G32(scr + 0x14) = to;
    swoosh_to((int)to);
    play_sound(0xA9D, -1.0f);   /* (the game's two cues for a move) */
    play_sound(0xA9E, 1.0f);
    return 1;
}
/* its colours (0x00079870), after the game's: Credits dimmed, Exit lit (the
 * game's own write for a choice of 4 lands past its table: put back) */
static uint32_t s_keep, s_keep2;
/* (1.9.7) a safety net for Co-op and Versus (items 4 and 5, which the game has no screen for): a press the game saw
 * before tt_mm_input could hand it on as Options left the main menu for the screen in its +4 (0, none: a black
 * screen, the front end calling a null screen object at 0x000D1907, in a playtest with the mouse). While one of them
 * is chosen the menu's next screen is Options (5), and if the game leaves that way by itself, Options opens on the
 * Co-op or Versus menu (mm_net_tick) */
static volatile uint32_t s_net_item;
static void mm_net(uint32_t scr)
{
    uint32_t c;
    if (scr != MM_OBJ || G32(FE_SCREEN) != 4 || G32(scr + 0x10) != 0 || getenv("TT_TEST_NONET")) return;
    c = G32(scr + 0x14);
    if (c == ITEM_COOP || c == ITEM_VS || (c == ITEM_SV && mm_sv_on()) || (c == ITEM_CQ && mm_cq_on())) { G32(scr + 4) = 5; s_net_item = c; }
    else if (s_net_item) { if (G32(scr + 4) == 5 && c != 2) G32(scr + 4) = 0; s_net_item = 0; }   /* (on Options -- where the press on Co-op or Versus is handed over -- its 5 stays) */
}
static void mm_net_tick(void)
{
    extern volatile int tt_coop_screen_req;
    uint32_t c = s_net_item;
    if (!c || G32(FE_SCREEN) != 5) return;
    s_net_item = 0;
    if (tt_coop_screen_req || tt_vs_screen_req || s_coop_opening) return;   /* (the press went as ours) */
    { int sv = c == ITEM_SV && mm_sv_on(), cq = c == ITEM_CQ && mm_cq_on();   /* (B22; B28) */
    tt_coop_menu_on = 1; tt_vs_menu_on = c == ITEM_VS || sv || cq; tt_sv_menu_on = sv; tt_cq_menu_on = cq; if (c == ITEM_VS || sv || cq) tt_vs_screen_req = 1; else tt_coop_screen_req = 1;
    tt_dbg("[MENU] %s pressed through to the game: opened as its menu (Options)\n", cq ? "Conquest" : sv ? "Survival" : c == ITEM_VS ? "Versus" : "Co-op"); }
}
/* (1.9.7) the last guard, on the game thread each frame (the pad poll, twotowers_manual.c): the main menu on its way
 * out (state not 0) with a next screen the front end has no object for (+4 outside 1-11) -- left that way by a press on
 * Co-op or Versus the game took as itself (a black screen: the front end calling a null screen object). It goes to
 * Options, opened as the menu chosen last (s_mm_last) */
static volatile uint32_t s_mm_last;
volatile int tt_vs_return;   /* (1.9.7) 1: a Versus match over, the game to be left (the pause menu's Exit to Menu, Yes); 2: a Versus
                               * game left: through the map and the main menu to the Versus menu (vs_return_nav) */
volatile int tt_vs_played;   /* a Versus level was played (twotowers_manual.c): its leaving goes back to the Versus menu */
static volatile int s_vs_cover;
/* (1.9.7) Versus' progress kept apart from the campaign's: its menu opening keeps the save data's progress (the hero
 * records, levels, upgrades: 0x4AB598-0x4AC740) and the extra heroes' records (heroes.c); Versus' new game and its top
 * level for both players then change only those copies' places, and leaving Versus (its menu closed, out of play) puts
 * everything back as it was, so nothing of it reaches a save or records.dat. TT_VS_NOKEEP: off */
#define VSK_A 0x4AB598u
#define VSK_N (0x4AC740u - 0x4AB598u)
static uint8_t s_vsk[VSK_N]; static int s_vsk_on;
static void vs_keep_tick(void)
{
    extern int tt_vs_on(void); extern void tt_heroes_vs_keep(int keep); extern void tt_vs_exp_restore(void);
    uint32_t fe = G32(FE_SCREEN), i;
    if (getenv("TT_VS_NOKEEP")) return;
    if (!s_vsk_on && tt_vs_menu_on && fe != 6 && fe != 8) {
        for (i = 0; i < VSK_N; i++) s_vsk[i] = G8(VSK_A + i);
        tt_heroes_vs_keep(1); s_vsk_on = 1;
        tt_dbg("[VS] the campaign's progress kept while Versus is in use\n");
    } else if (s_vsk_on && !tt_vs_menu_on && !tt_vs_on() && fe != 6 && fe != 8) {
        tt_vs_exp_restore();
        for (i = 0; i < VSK_N; i++) G8(VSK_A + i) = s_vsk[i];
        tt_heroes_vs_keep(0); s_vsk_on = 0;
        tt_dbg("[VS] Versus left: the campaign's progress put back\n");
    }
}
static float mm_f(uint32_t a) { uint32_t v = G32(a); float f; memcpy(&f, &v, 4); return f; }
void tt_mm_guard(void)
{
    vs_keep_tick();
    { extern void tt_ach_tick(void); tt_ach_tick(); }   /* (1.9.7: what the saves hold, now and then) */
    { extern void tt_vs_install(void); tt_vs_install(); }
    extern volatile int tt_coop_screen_req; uint32_t nx, st, it;
    if (getenv("TT_MM_GUARDLOG")) { static uint32_t lf; if (G32(FE_SCREEN) != lf) { lf = G32(FE_SCREEN); tt_dbg("[MENU] guard: screen %u\n", lf); } }
    if (tt_vs_played && G32(FE_SCREEN) == 6) {   /* a Versus game left from the pause menu: to the main menu (4), not the map (1) */
        uint32_t pl = G32(0x4AD054u);
        if (pl >= 0x10000u && G32(pl + 4) == 1u) { G32(pl + 4) = 4u; tt_dbg("[VSMENU] a Versus game left: to the main menu, then the Versus menu\n"); }
    }
    if (G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 1 && getenv("TT_TITLELOG")) {   /* (1.9.8, research) the title: the game's copy of pad 0 at each poll while anything shows ([TITLEPAD]) */
        static int n; static uint32_t lk; uint32_t b = G32(0x6B2758u), h = G32(0x6B278Cu), u = G32(0x6B2784u), k = b ^ (h << 8) ^ (u << 16) ^ G32(0x1CB8B4u);
        if ((b || h || u) && k != lk && n < 150) { n++; lk = k; tt_dbg("[TITLEPAD] t %lu copy %08X held %08X used %08X primary %d timer %.3f flag %u\n", (unsigned long)GetTickCount(), b, h, u, (int)G32(0x1CB8B4u), mm_f(MM_OBJ + 0x1FC), G8(0x4338B4u)); }
    }
    if (G32(FE_SCREEN) != 4) return;
    st = G32(MM_OBJ + 0x10); it = G32(MM_OBJ + 0x14); nx = G32(MM_OBJ + 4);
    if (getenv("TT_MM_GUARDLOG")) { static uint32_t sig; uint32_t g = st * 1000003u + it * 1009u + nx; if (g != sig) { sig = g; tt_dbg("[MENU] guard sees: state %u item %u next %u\n", st, it, nx); } }
    if (st == 0 && G32(MM_OBJ + 0x204) == 3 && nx == 0 && it >= 1 && it <= 3 && mm_f(MM_OBJ + 0x1FC) > mm_f(0x18AC58u) && !getenv("TT_MM_NONEXTFIX")) {   /* (its idle time not out: out, the title comes back, 0x0007A12E) */   /* (2.0.1) the main menu leaving on Load
         * Game, Options or Credits with no next screen (the item changed after the press was taken: a black screen, the front end calling
         * screen 0's null object, 0x000D1907): the item's own screen, as the game sets it at the press (0x00079EB5) */
        G32(MM_OBJ + 4) = nx = it == 1 ? 3u : it == 2 ? 5u : 2u; tt_dbg("[MENU] guard: the main menu leaving on item %u with no next screen: screen %u\n", it, nx); }
    if (st == 0 && (it == ITEM_COOP || it == ITEM_VS || (it == ITEM_SV && mm_sv_on()) || (it == ITEM_CQ && mm_cq_on()))) { s_mm_last = it; G32(MM_OBJ + 4) = 5; s_net_item = it; }   /* (before the game's update this frame: a press it takes as itself leaves for Options, mm_net_tick opening ours) */
    if (st == 0 || it == 0 || (nx >= 1 && nx <= 11)) return;   /* (New Game, item 0, leaves with +4 unchanged: its difficulty) */
    tt_dbg("[MENU] guard: the main menu leaving (state %u, item %u) for screen %u: Options, as the %s menu\n", st, it, nx, s_mm_last == ITEM_VS ? "Versus" : s_mm_last == ITEM_SV && mm_sv_on() ? "Survival" : s_mm_last == ITEM_CQ && mm_cq_on() ? "Conquest" : "Co-op");
    G32(MM_OBJ + 4) = 5;
    if (!tt_coop_screen_req && !tt_vs_screen_req) {
        int sv = s_mm_last == ITEM_SV && mm_sv_on(), cq = s_mm_last == ITEM_CQ && mm_cq_on();   /* (B22; B28) */
        tt_coop_menu_on = 1; tt_vs_menu_on = s_mm_last == ITEM_VS || sv || cq; tt_sv_menu_on = sv; tt_cq_menu_on = cq;
        if (s_mm_last == ITEM_VS || sv || cq) tt_vs_screen_req = 1; else tt_coop_screen_req = 1;
    }
}
static uint32_t s_keep3, s_keep4, s_keep5;
void tt_mm_colors_pre(uint32_t scr) { s_keep = G32(MM_TABLE + 12 * EL_SIZE + 0x20); s_keep2 = G32(MM_TABLE + 13 * EL_SIZE + 0x20); s_keep3 = G32(MM_TABLE + 14 * EL_SIZE + 0x20); s_keep4 = G32(MM_TABLE + 15 * EL_SIZE + 0x20); s_keep5 = G32(MM_TABLE + 16 * EL_SIZE + 0x20); (void)scr; }
/* (2.1) Online: to the right of the main menu's items (right from any of them, left or B back), its own menu (options.c's
 * page over the Options screen, as Co-op's: net.c's lobby) -- hosting or joining a game played over the network, apart from
 * the local Co-op and Versus. Back from an online game the game opens it again by itself (net.c, TT_NET_LOBBY) */
static volatile int s_on_sel, s_on_pass, s_on_auto = -1, s_on_drawn, s_on_swoosh;   /* (s_on_swoosh: the menu's swoosh to Online, at its next draw) */
static uint32_t s_on_el, s_on_txt;
extern volatile int tt_net_screen_req;
/* (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) */
static int online_on(void) { static int v = -1; if (v < 0) v = getenv("TT_ONLINE") || getenv("TT_NET_LOBBY") || getenv("TT_NET"); return v; }
static void online_draw(uint32_t scr)
{
    if (!online_on()) return;
    extern int tt_tr16(const char *en, uint16_t *out, int max);
    uint16_t txt[24]; uint32_t i, n;
    if (s_on_auto < 0) { extern int tt_net_lobby_page_wanted(void); s_on_auto = tt_net_lobby_page_wanted() ? 1 : 0; }
    s_on_drawn = 1;
    if (!s_on_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_on_el = xbox_ContiguousAlloc(0x200, 16u); s_on_txt = s_on_el ? s_on_el + 0x100 : 0; if (!s_on_el) return; }
    n = (uint32_t)tt_tr16("Online", txt, 24);
    for (i = 0; i < EL_SIZE; i += 4) G32(s_on_el + i) = G32(COOP_EL + i);
    G32(s_on_el + 0x08) = G32(COOP_EL + 0x08) + (getenv("TT_ONLINE_DX") ? (uint32_t)atoi(getenv("TT_ONLINE_DX")) : 150u);
    if (!getenv("TT_ONLINE_WIDEBOX")) { int w0 = (int)G32(s_on_el + 0x10), x0 = (int)G32(s_on_el + 0x08);   /* (2.1) its box just the word's (160), its middle kept: as wide as the
        * row (440) the wide-screen HUD placed it as the middle's while the pointer test took it for the right side's -- the word drawn one place, the
        * pointer read another; to its left the game's own Credits took the click, a playtest */
        if (w0 > 160) { G32(s_on_el + 0x08) = (uint32_t)(x0 + (w0 - 160) / 2); G32(s_on_el + 0x10) = 160u; } }
    G32(s_on_el + 0x0C) = G32(MM_CREDITS + 0x0C) + mm_step() * 3 / 2;   /* (beside Co-op and Versus) */
    for (i = 0; i < n; i++) G16(s_on_txt + 2 * i) = txt[i];
    G16(s_on_txt + 2 * i) = 0;
    G32(s_on_el + 0x34) = s_on_txt;
    G32(s_on_el + 0x20) = s_on_sel && mm_here(scr) ? COL_ON : COL_OFF;
    if (getenv("TT_ONLINE_LOG")) { static int n; if (n++ < 3) tt_dbg("[MENU] Online at %d,%d; Co-op at %d,%d; credits at %d,%d; step %d\n", (int)G32(s_on_el + 8), (int)G32(s_on_el + 0xC), (int)G32(COOP_EL + 8), (int)G32(COOP_EL + 0xC), (int)G32(MM_CREDITS + 8), (int)G32(MM_CREDITS + 0xC), mm_step()); }
    G8(s_on_el + 0x24) = 1;
    if (s_on_swoosh) { s_on_swoosh = 0;   /* (2.1) the swoosh the game's items have, to Online's word: as the game's, at its height (the items' swoosh is
                                            * 0x104 + 28 a row; Credits', row 3, by its element's y), across from the middle of the word */
        if (s_on_sel && mm_here(scr) && !getenv("TT_ONLINE_NOSWOOSH")) { uint32_t a[3]; int cx = (int)G32(s_on_el + 8) + (int)G32(s_on_el + 0x10) / 2;
            a[0] = 0x1A; a[1] = (uint32_t)cx; a[2] = (uint32_t)((int)G32(s_on_el + 0xC) + (3 * 0x1C + 0x104) - (int)G32(MM_CREDITS + 0x0C));
            tt_gcall(0x000CB590u, MM_SWOOSH, 3, a); } }
    tt_gcall(0x000C8940u, s_on_el, 0, NULL);
}
void tt_mm_colors_post(uint32_t scr)
{
    if (G32(scr + 0x14) >= 4) { G32(MM_TABLE + 12 * EL_SIZE + 0x20) = s_keep; G32(MM_TABLE + 13 * EL_SIZE + 0x20) = s_keep2; G32(MM_TABLE + 14 * EL_SIZE + 0x20) = s_keep3; if (mm_sv_on()) G32(MM_TABLE + 15 * EL_SIZE + 0x20) = s_keep4; if (mm_cq_on()) G32(MM_TABLE + 16 * EL_SIZE + 0x20) = s_keep5; }   /* (its write for a choice of 4 or 5 lands past its table; B22: 7, element 15) */
    if (s_coop_opening && mm_shown(scr)) G32(MM_TABLE + 10 * EL_SIZE + 0x20) = COL_OFF;   /* (Options, the item the game was handed) */
    mm_net(scr);
    if (!mm_here(scr)) return;
    if (G32(scr + 0x14) >= 4) G32(MM_CREDITS + 0x20) = COL_OFF;
    if (s_on_sel && G32(scr + 0x14) <= 3) G32(MM_TABLE + (8 + G32(scr + 0x14)) * EL_SIZE + 0x20) = COL_OFF;   /* (2.1: Online lit instead) */
    if (s_exit_go) {
        extern void xbox_FramebufferRequestClose(void);
        s_exit_go = 0;
        tt_dbg("[MENU] Exit chosen: the game ends\n");
        xbox_FramebufferRequestClose();
    }
}
/* drawn with the menu's items (0x00078F50, after the game's) */
/* (1.9.7) with Versus the items reach the Help prompt (the main menu's own elements 2, icon, and 3, words, at the
 * bottom middle, y 428-455; the items 30 apart from 260, Exit now at 440): it goes to the bottom right */
#define MM_HELP_I (MM_TABLE + 2 * EL_SIZE)
#define MM_HELP_T (MM_TABLE + 3 * EL_SIZE)
static void help_move(void)
{
    if (getenv("TT_NOHELPMOVE")) return;
    if (G32(MM_HELP_I + 8) == 288u && G32(MM_HELP_T + 8) == 325u) { G32(MM_HELP_I + 8) = 488u; G32(MM_HELP_T + 8) = 525u; }
}
/* (1.9.9) F5: the launcher (mods, language, settings), for those who start the game without it (the AppImage, TwoTowers.sh,
 * a Steam shortcut): "F5 Launcher" at the bottom left, in the Help prompt's own words */
static uint32_t s_ln_el, s_ln_txt;
static void launcher_prompt(void)
{
    extern int tt_launcher_avail(void); extern int tt_launcher_open(void);
    extern int tt_tr16(const char *en, uint16_t *out, int max);
    extern int xbox_InputKeyDown(int vk); extern int tt_opt_up(void);
    static int was = 1, gone;
    int down;
    uint16_t txt[40];
    uint32_t i, n;
    if (gone || !tt_launcher_avail() || getenv("TT_NOLAUNCHKEY")) return;
    if (!s_ln_el) { extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment); s_ln_el = xbox_ContiguousAlloc(0x200, 16u); s_ln_txt = s_ln_el ? s_ln_el + 0x100 : 0; if (!s_ln_el) { gone = 1; return; } }
    for (i = 0; i < EL_SIZE; i += 4) G32(s_ln_el + i) = G32(MM_HELP_T + i);
    G32(s_ln_el + 8) = 30u; G32(s_ln_el + 0x10) = 220u;
    txt[0] = 'F'; txt[1] = '5'; txt[2] = ' '; txt[3] = ' ';
    n = 4 + (uint32_t)tt_tr16("Launcher", txt + 4, 36);
    for (i = 0; i < n; i++) G16(s_ln_txt + 2 * i) = txt[i];
    G16(s_ln_txt + 2 * i) = 0;
    G32(s_ln_el + 0x34) = s_ln_txt;
    G8(s_ln_el + 0x24) = 1;
    tt_gcall(0x000C8940u, s_ln_el, 0, NULL);
    down = xbox_InputKeyDown(VK_F5);
    if (getenv("TT_F5TEST")) { static DWORD t0; if (!t0) t0 = GetTickCount() | 1u; if (GetTickCount() - t0 > 4000u) down = 1; }   /* (test: F5 after 4 s on the main menu) */
    if (down && !was && !tt_opt_up()) { tt_dbg("[MENU] F5: the launcher\n"); if (tt_launcher_open()) gone = 1; }
    was = down;
}
void tt_mm_draw(uint32_t scr)
{
    if (getenv("TT_MMLOG")) { static int n, ls = -1; int sh = mm_shown(scr); if (n++ % 60 == 0 || sh != ls) { ls = sh; tt_dbg("[MMDRAW] n %d scr %08X shown %d sub %u nx %u screen %u vs %08X cred %d,%d coop %d,%d step %d prev %d\n", n, scr, mm_shown(scr), G32(scr + 0x10), G32(scr + 4), G32(FE_SCREEN), s_vs_el, (int)G32(MM_CREDITS + 8), (int)G32(MM_CREDITS + 0x0C), (int)G32(COOP_EL + 8), (int)G32(COOP_EL + 0x0C), mm_step(), (int)G32(MM_CREDITS - EL_SIZE + 0x0C)); } }
    mm_net(scr);
    { extern void tt_credits_music_init(void); tt_credits_music_init(); }
    if (!mm_shown(scr)) return;
    help_move();
    launcher_prompt();
    exit_el_setup();
    online_draw(scr);
    { static uint32_t last; uint32_t c = G32(scr + 0x14);   /* (the Athelas edition) the game's own "up" from Exit: past the Versus and the Co-op that are not there */
      if ((c == ITEM_COOP || c == ITEM_VS) && tt_athelas() && G32(scr + 0x10) == 0) { c = last == 3 && exit_on() ? ITEM_EXIT : 3; G32(scr + 0x14) = c; swoosh_to((int)c); }
      last = c; }
    G32(COOP_EL + 0x20) = (G32(scr + 0x14) == ITEM_COOP && !s_on_sel) || (s_coop_opening && !tt_vs_menu_on) ? COL_ON : COL_OFF;
    if (getenv("TT_MMLOG")) { static int n2; if (n2++ % 120 == 0) tt_dbg("[MMDRAW] y: credits %d coop %d vs %d sv %d exit %d, h %d, step %d\n", (int)G32(MM_CREDITS + 0x0C), (int)G32(COOP_EL + 0x0C), s_vs_el ? (int)G32(s_vs_el + 0x0C) : -1, s_sv_el ? (int)G32(s_sv_el + 0x0C) : -1, (int)G32(EXIT_EL + 0x0C), (int)G32(MM_CREDITS + 0x14), (int)mm_step()); }
    G8(COOP_EL + 0x24) = 1;
    if (!tt_athelas()) tt_gcall(0x000C8940u, COOP_EL, 0, NULL);
    if (s_vs_el && !tt_athelas()) {
        G32(s_vs_el + 0x20) = (G32(scr + 0x14) == ITEM_VS && !s_on_sel) || (s_coop_opening && tt_vs_menu_on && !(tt_sv_menu_on && mm_sv_on()) && !(tt_cq_menu_on && mm_cq_on())) ? COL_ON : COL_OFF;
        G8(s_vs_el + 0x24) = 1;
        tt_gcall(0x000C8940u, s_vs_el, 0, NULL);
    }
    if (s_sv_el && mm_sv_on()) {   /* (B22) */
        G32(s_sv_el + 0x20) = G32(scr + 0x14) == ITEM_SV || (s_coop_opening && tt_vs_menu_on && tt_sv_menu_on && !tt_cq_menu_on) ? COL_ON : COL_OFF;
        G8(s_sv_el + 0x24) = 1;
        tt_gcall(0x000C8940u, s_sv_el, 0, NULL);
    }
    if (s_cq_el && mm_cq_on()) {   /* (B28) */
        G32(s_cq_el + 0x20) = G32(scr + 0x14) == ITEM_CQ || (s_coop_opening && tt_vs_menu_on && tt_cq_menu_on) ? COL_ON : COL_OFF;
        G8(s_cq_el + 0x24) = 1;
        tt_gcall(0x000C8940u, s_cq_el, 0, NULL);
    }
    if (!exit_on()) return;
    G32(EXIT_EL + 0x20) = G32(scr + 0x14) == ITEM_EXIT && !s_on_sel ? COL_ON : COL_OFF;
    G8(EXIT_EL + 0x24) = 1;
    tt_gcall(0x000C8940u, EXIT_EL, 0, NULL);
}
/* the input (any thread): A or Start pressed on Exit; 1 = take it from the game */
extern volatile int tt_coop_menu_go;
static int tt_mm_input(unsigned long port, int a_down, int start_down)
{
    static int prevs[4];
    int *prev = &prevs[port & 3];
    int now = a_down || start_down, edge = now && !*prev;
    uint32_t cur;
    *prev = now;
    if (G32(FE_SCREEN) != 4 || G32(MM_OBJ + 0x10) != 0) return 0;
    cur = G32(MM_OBJ + 0x14);
    /* (1.9.7) Co-op and Versus act on the press being down, not only on its first poll: the edge is per pad, and a
     * press that reached the game without it left the game acting on item 4 or 5, which it has no screen for (a black
     * screen, the front end calling a null screen object, 0x000D1907, in a playtest). Once acted on the item is 2 */
    if (getenv("TT_TEST_RAWCOOP") && (cur == ITEM_COOP || cur == ITEM_VS || cur == ITEM_SV || cur == ITEM_CQ)) return 0;   /* (testing: the game gets the press itself, for the safety net in tt_mm_colors_post) */
    if ((cur == ITEM_COOP || cur == ITEM_VS) && tt_athelas()) return now;   /* (one frame at most: tt_mm_draw moves it on) */
    if (cur == ITEM_COOP) {   /* co-op on, and the press goes to the game as Options: opened on the Co-op menu (options.c) */
        if (now) { extern volatile int tt_coop_screen_req; tt_coop_menu_on = 1; tt_vs_menu_on = 0; tt_sv_menu_on = 0; tt_cq_menu_on = 0; tt_coop_screen_req = 1; s_coop_opening = 1; s_open_t = GetTickCount(); s_open_item = ITEM_COOP; s_open_tries = 0; G32(MM_OBJ + 0x14) = 2; tt_dbg("[MENU] Co-op chosen: co-op on, into the Co-op menu\n"); }
        return getenv("TT_TEST_EATNET") != NULL;   /* (testing: the press lost) */
    }
    if (cur == ITEM_VS) {   /* (1.9.7) Versus: co-op's two heroes against each other; as Co-op, the Versus menu (options.c) */
        if (now) { tt_coop_menu_on = 1; tt_vs_menu_on = 1; tt_sv_menu_on = 0; tt_cq_menu_on = 0; tt_vs_screen_req = 1; s_coop_opening = 1; s_open_t = GetTickCount(); s_open_item = ITEM_VS; s_open_tries = 0; G32(MM_OBJ + 0x14) = 2; if (edge) tt_dbg("[MENU] Versus chosen: into the Versus menu\n"); }
        return 0;
    }
    if (cur == ITEM_SV && mm_sv_on()) {   /* (B22) Survival: the same menu screen, as its own mode */
        if (now) { tt_coop_menu_on = 1; tt_vs_menu_on = 1; tt_sv_menu_on = 1; tt_cq_menu_on = 0; tt_vs_screen_req = 1; s_coop_opening = 1; s_open_t = GetTickCount(); s_open_item = ITEM_SV; s_open_tries = 0; G32(MM_OBJ + 0x14) = 2; tt_dbg("[MENU] Survival chosen: into the Survival menu\n"); }
        return 0;
    }
    if (cur == ITEM_CQ && mm_cq_on()) {   /* (B28) Conquest: the same menu screen, as its own mode */
        if (now) { tt_coop_menu_on = 1; tt_vs_menu_on = 1; tt_sv_menu_on = 0; tt_cq_menu_on = 1; tt_vs_screen_req = 1; s_coop_opening = 1; s_open_t = GetTickCount(); s_open_item = ITEM_CQ; s_open_tries = 0; G32(MM_OBJ + 0x14) = 2; tt_dbg("[MENU] Conquest chosen: into the Conquest menu\n"); }
        return 0;
    }
    if (edge && cur <= 1 && s_coop_keep) { s_coop_keep = 0; tt_coop_menu_on = 1; tt_dbg("[MENU] %s from the Co-op menu: co-op on\n", cur ? "Load Game" : "New Game"); return 0; }
    if (edge && cur <= 1 && tt_coop_menu_on && !tt_coop_menu_go) { extern volatile int tt_vs_start_pending;   /* (2.0.1: not while the Co-op/Versus menu's choice waits to be pressed: a press still down from it) */ tt_coop_menu_on = 0; tt_vs_menu_on = 0; tt_sv_menu_on = 0; tt_cq_menu_on = 0; tt_vs_start_pending = 0; tt_dbg("[MENU] %s chosen: co-op off (solo)\n", cur ? "Load Game" : "New Game"); }
    if (!exit_on() || cur != ITEM_EXIT) return 0;
    if (edge) s_exit_go = 1;
    return 1;
}

/* ======================================================================
 * The mouse pointer in the menus (F10 / launcher "Mouse pointer in menus").
 *
 * Nothing in the game knows of a mouse: the pointer stands in for the
 * controller. Pointing at an item presses the d-pad until the game's own
 * selection is on it (so it lights up, swooshes and sounds just as with the
 * pad); a click presses A on it; on a setting's value or slider, left/right
 * until the value or the slider is where the click was; a right click is B.
 * What is on the screen comes from the elements the game drew in the last
 * frame (tt_menu_el): a list's chosen item is the one drawn in a colour of
 * its own. The mission select's places and their neighbours come from the
 * game's own tables; the character select steps left or right.
 * ====================================================================== */
#define GFX_MOUSE 17                       /* gfx_menu.h order */
#define GFX_MOUSE_SENS 18
#define GFX_CURSOR_SIZE 19
#define GFX_MOUSE_AIM 20
#define GFX_MOUSE_INVERT 21
#define GFX_MOUSE_STEER 23                 /* (22 Sauron's sprint) */
extern int xbox_GfxGet(int id);
extern int xbox_FramebufferMouseDelta(int *dx, int *dy, int *w, int *h);
extern void xbox_FramebufferMouseRelease(void);
static float mouse_sens(void) { static const float v[5] = { 0.5f, 0.75f, 1.0f, 1.5f, 2.0f }; int i = xbox_GfxGet(GFX_MOUSE_SENS); return i >= 0 && i < 5 ? v[i] : 1.0f; }
extern int xbox_GfxGet(int id);
extern int xbox_MoviePlaying(void);
extern int xbox_FramebufferMouse(float *fx, float *fy);
extern int xbox_InputMouseButtons(void);
extern int xbox_InputGameInFront(void);
extern void xbox_PresentMap(float m[5]);
extern volatile int xbox_fb_hide_cursor;
extern volatile int xbox_mouse_buttons_taken;
extern volatile int32_t xbox_fb_clicks[2];   /* (LONG) */
static int32_t s_seen_clicks[2];

/* the controller's bits (XINPUT) and analog buttons */
#define PAD_UP     0x0001
#define PAD_DOWN   0x0002
#define PAD_LEFT   0x0004
#define PAD_RIGHT  0x0008
#define PAD_START  0x0010
#ifndef PAD_BACK
#define PAD_BACK   0x0020
#endif
#define INJ_A      0x10000
#define INJ_B      0x20000

typedef struct { uint32_t a, ret, col, font, txt; int x, y, w, h, on, text; } Item;
static Item s_it[MAXEL];
static int s_nit;
static float icx(const Item *t) { return t->x + t->w * 0.5f; }
static float icy(const Item *t) { return t->y + t->h * 0.5f; }
/* In a wide picture (play: the pause screens) the game's 2D is narrowed
 * about the middle or kept to an edge, as the renderer grouped it
 * (xbox_HudWidePlace): the pointer's x in the game's 640 for an item there. */
extern int xbox_HudWidePlace(float cx, float cy, float *k);
static float s_px_frame = 320;   /* the pointer's x on the picture (0..640) */
static float pointer_x_for(float cx, float cy)
{
    float k, fx = s_px_frame;
    int place = xbox_HudWidePlace(cx, cy, &k);
    if (k <= 1.001f) return fx;
    return place == 1 ? fx * k : place == 2 ? 640.0f - (640.0f - fx) * k : 320.0f + (fx - 320.0f) * k;
}
static int hit(const Item *t, float x, float y)
{
    (void)x;
    x = pointer_x_for(t->x + t->w * 0.5f, t->y + t->h * 0.5f);
    if (t->w > 300 && G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0 && !getenv("TT_MM_WIDEHIT")) {   /* (2.1) the main menu's items: their words only (the middle, 95 either side),
        * not the whole row -- the row ran under Online, and a click left of its word chose Credits, a playtest */
        float cx = t->x + t->w * 0.5f;
        return x >= cx - 95.0f && x < cx + 95.0f && y >= t->y && y < t->y + t->h; }
    return x >= t->x && x < t->x + t->w && y >= t->y && y < t->y + t->h;
}
static int is_help(const Item *t) { return (t->x == 325 || t->x == 525) && t->y == 430 && t->w == 100 && t->h == 25; }   /* (525: moved to the bottom right on the main menu) */

/* the last frame's elements, each once */
static void snapshot(void)
{
    int p = s_cur ^ 1, i, k;
    s_nit = 0;
    for (i = 0; i < s_nel[p]; i++) {
        uint32_t e = s_el[p][i];
        Item *t = NULL;
        if (s_on_el && e == s_on_el) continue;   /* (2.1: Online, beside the list -- the pointer's own test, not one of its items: its box over Co-op's and Versus') */
        for (k = 0; k < s_nit; k++) if (s_it[k].a == e) { t = &s_it[k]; break; }
        if (!t) { if (s_nit >= MAXEL) break; t = &s_it[s_nit++]; }
        t->a = e; t->ret = s_ret[p][i];
        if (e == EXIT_EL || e == COOP_EL || (s_vs_el && e == s_vs_el) || (s_sv_el && e == s_sv_el) || (s_cq_el && e == s_cq_el)) t->ret = 0x00079017u;   /* (drawn by us, one of the main menu's) */
        if (s_imp_el && e == s_imp_el) t->ret = s_ret[p][0];   /* (the difficulty row's fourth: one of its list) */
        t->x = (int)G32(e + 8); t->y = (int)G32(e + 0xC); t->w = (int)G32(e + 0x10); t->h = (int)G32(e + 0x14);
        t->col = G32(e + 0x20); t->on = G8(e + 0x24) != 0; t->font = G32(e + 0x2C);
        t->text = G32(e + 0x30) == 1; t->txt = G32(e + 0x34);
    }
}

/* ---- lists: the chosen item is the one in a colour of its own ---- */
#define MAXG 16
typedef struct { uint32_t ret, font; int n, sel; int m[48]; } Group;
static Group s_g[MAXG];
static int s_ng;
/* colours seen as "chosen" against "not chosen" in a list of three or more,
 * to tell which of two is chosen (a Yes / No) */
static struct { uint32_t off, on; } s_pairs[16];
static int s_npairs;
static uint32_t s_wassel[64];   /* items seen chosen: the ones the selection can reach */
static int s_nwassel;
static int was_sel(uint32_t a) { int i; for (i = 0; i < s_nwassel; i++) if (s_wassel[i] == a) return 1; return 0; }
static void pair_add(uint32_t off, uint32_t on)
{
    int i;
    for (i = 0; i < s_npairs; i++) if (s_pairs[i].off == off && s_pairs[i].on == on) return;
    if (s_npairs < 16) { s_pairs[s_npairs].off = off; s_pairs[s_npairs].on = on; s_npairs++; }
}
static int pair_known(uint32_t off, uint32_t on)
{
    int i;
    for (i = 0; i < s_npairs; i++) if (s_pairs[i].off == off && s_pairs[i].on == on) return 1;
    return 0;
}
static void groups(void)
{
    int i, k;
    s_ng = 0;
    for (i = 0; i < s_nit; i++) {
        Item *t = &s_it[i];
        Group *g = NULL;
        if (!t->text || !t->on || is_help(t) || t->w <= 0 || t->h <= 0) continue;
        if (t->ret == 0x000CF48Cu) continue;              /* the HUD in play */
        if (((t->col >> 24) & 0xFF) < 0x80) continue;      /* fading */
        for (k = 0; k < s_ng; k++) if (s_g[k].ret == t->ret && s_g[k].font == t->font) { g = &s_g[k]; break; }
        if (!g) { if (s_ng >= MAXG) continue; g = &s_g[s_ng++]; g->ret = t->ret; g->font = t->font; g->n = 0; }
        if (g->n < 48) g->m[g->n++] = i;
    }
    for (k = 0; k < s_ng; k++) {
        Group *g = &s_g[k];
        int a, b, uniq = -1, nuniq = 0, maj = -1, majn = 0;
        g->sel = -1;
        if (g->n < 2) continue;
        for (a = 0; a < g->n; a++) {
            int c = 0;
            for (b = 0; b < g->n; b++) if (s_it[g->m[b]].col == s_it[g->m[a]].col) c++;
            if (c == 1) { uniq = a; nuniq++; }
            else if (c > majn) { majn = c; maj = a; }
        }
        if (nuniq == 1 && majn >= 2) {
            g->sel = g->m[uniq];
            pair_add(s_it[g->m[maj]].col, s_it[g->sel].col);
        } else if (g->n == 2 && nuniq == 2) {
            if (pair_known(s_it[g->m[1]].col, s_it[g->m[0]].col)) g->sel = g->m[0];
            else if (pair_known(s_it[g->m[0]].col, s_it[g->m[1]].col)) g->sel = g->m[1];
        }
        if (g->sel >= 0 && !was_sel(s_it[g->sel].a)) {
            if (s_nwassel < 64) s_wassel[s_nwassel++] = s_it[g->sel].a;
        }
    }
}
static Group *group_of(int item)
{
    int k, j;
    for (k = 0; k < s_ng; k++) for (j = 0; j < s_g[k].n; j++) if (s_g[k].m[j] == item) return &s_g[k];
    return NULL;
}

/* (2.0.3) the main menu's items (New Game .. Exit, 30 apart from y 260, x 100, 440 wide): the pointer's item chosen at once, as the
 * game's own move does (the item, the swoosh, the two cues) -- not a d-pad step at a time. TT_MOUSE_STEPS: as before */
static void swoosh_to(int idx);
static int mm_jump_to(const Item *s, const Item *t)
{
    int idx, mx = exit_on() ? ITEM_EXIT : ITEM_VS;
    int side_t = (s_sv_el && t->a == s_sv_el) || (s_cq_el && t->a == s_cq_el), side_s = (s_sv_el && s->a == s_sv_el) || (s_cq_el && s->a == s_cq_el);
    if (getenv("TT_MOUSE_STEPS") || G32(FE_SCREEN) != 4 || G32(MM_OBJ + 0x10) != 0 || (!side_t && (t->x != 100 || t->w != 440)) || (!side_s && (s->x != 100 || s->w != 440))) return 0;
    if (side_t) { idx = t->a == s_sv_el ? ITEM_SV : ITEM_CQ; if (!mm_sv_on() || (idx == ITEM_CQ && !mm_cq_on())) return 0; }   /* (2.0.4) the right-hand column */
    else {
        idx = t->a == COOP_EL ? ITEM_COOP : (s_vs_el && t->a == s_vs_el) ? ITEM_VS : t->a == EXIT_EL ? ITEM_EXIT : (t->y - 260 + 15) / 30;
        if (t->y < 245 || idx < 0 || idx > mx) return 0;
        if (!side_s) s_side_from = idx;
    }
    if ((int)G32(MM_OBJ + 0x14) != idx) { G32(MM_OBJ + 0x14) = (uint32_t)idx; swoosh_to(idx); play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f); }
    return 1;
}
/* (2.0.3) Load Game / Save Game (screen 3, object 0x4B04B8): its choice is +0x208 of +0x218 rows, moved by the game (0x00078AFA) with
 * the swoosh at y = row * 23.3 + 155 and the two cues -- the pointer's row set the same way at once, not a step at a time. The row
 * is the item's place down its list (the chosen one checked against +0x208 first) */
static int item_rank(const Group *g, const Item *t) { int j, r = 0; for (j = 0; j < g->n; j++) if (s_it[g->m[j]].y < t->y) r++; return r; }
static int load_jump_to(int si, int ti)
{
    const uint32_t o = 0x4B04B8u; Group *g = group_of(ti); int n = (int)G32(o + 0x218), rs, rt;
    if (getenv("TT_MOUSE_STEPS") || G32(FE_SCREEN) != 3 || !g || group_of(si) != g || n < 1 || n > 64) return 0;
    rs = item_rank(g, &s_it[si]); rt = item_rank(g, &s_it[ti]);
    if (rs != (int)G32(o + 0x208) || rt < 0 || rt >= n) return 0;   /* (not the list the game's choice is in) */
    G32(o + 0x208) = (uint32_t)rt;
    { uint32_t a[3] = { 0x21, 0x140, (uint32_t)(int)(rt * 23.3f + 155.0f) }; tt_gcall(0x000CB590u, MM_SWOOSH, 3, a); }
    play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f);
    return 1;
}
/* ---- the injected presses ---- */
static volatile DWORD s_cheat_t;         /* (2.0.3) both triggers last seen held in the pause (a cheat being put in) */
static volatile uint32_t s_inj;          /* what the controller also holds now (PAD_ bits, INJ_A/B) */
static volatile unsigned s_inj_serial;   /* moves when s_inj does (the packet number) */
static int s_phase, s_left;              /* 1 pressing, 2 letting go; frames left */
static volatile unsigned s_polls;   /* the game's looks at the pad (pad_filter) */
static unsigned s_polls0;
static int s_need;
static DWORD s_press_t;
static void press_n(uint32_t what, int frames)
{
    s_inj = what; s_inj_serial++;
    s_phase = 1; s_left = frames;
    s_need = frames > 1 ? 2 : 1;          /* the game must have seen it (at any frame rate) */
    s_polls0 = s_polls; s_press_t = GetTickCount();
}
static void press(uint32_t what) { press_n(what, 2); }
void tt_menu_press_a(void) { press(INJ_A); }   /* (co-op: player 1's shop answers its save question itself, twotowers_manual.c) */
/* a frame: 1 = idle (ready for the next press) */
static int press_tick(void)
{
    int seen, late;
    if (!s_phase) return 1;
    --s_left;
    seen = (int)(s_polls - s_polls0) >= s_need;
    late = GetTickCount() - s_press_t > 250;
    if (s_left > 0 && !late) return 0;
    if (!seen && !late) return 0;
    /* (1.8.1) held, and let go, at least 70 ms each: at a high frame rate a
     * press of two pad reads was a few milliseconds, and the end-of-level
     * screens' leaves and level leaves took no left / right that short --
     * only A on the one already chosen worked */
    if ((int)(GetTickCount() - s_press_t) < 70) return 0;
    if (s_phase == 1) {
        s_inj = 0; s_inj_serial++; s_phase = 2; s_left = 3;
        s_need = 2; s_polls0 = s_polls; s_press_t = GetTickCount();
        return 0;
    }
    s_phase = 0;
    return 1;
}

/* ---- a message "... Press the A button to continue." (Game Saved and the
 * like): its words name Start's key with the keyboard (Enter), so Start
 * closes it as A does (prompts_kb.inc) ---- */
static volatile int s_msg_up;
int tt_msg_up(void) { return s_msg_up; }
static int utf16_has(uint32_t t, const char *w)
{
    int i, j, n = (int)strlen(w);
    if (t < 0x10000u || t >= 0x88000000u - 512u) return 0;
    for (i = 0; i < 200 && G16(t + 2 * i); i++) {
        for (j = 0; j < n && G16(t + 2 * (i + j)) == (uint16_t)(unsigned char)w[j]; j++) ;
        if (j == n) return 1;
    }
    return 0;
}
static void msg_scan(void)
{
    int p = s_cur ^ 1, i, up = 0;
    for (i = 0; i < s_ntx[p] && !up; i++) if (utf16_has(s_tx[p][i].txt, " to continue")) up = 1;
    for (i = 0; i < s_nit && !up; i++) if (s_it[i].text && s_it[i].on && utf16_has(s_it[i].txt, " to continue")) up = 1;
    s_msg_up = up;
}

/* the right mouse button bound to an action other than B (back)? */
extern int xbox_BindKey(int action, int i);
static int rmb_bound(void)   /* 1 + the action (a pad button's, 0..15), or 0 */
{
    int a, i;
    for (a = 0; a < 16; a++)
        if (a != 1)   /* (B: back anyway) */
            for (i = 0; i < 3; i++) if (xbox_BindKey(a, i) == 0x02 /* VK_RBUTTON */) return a + 1;
    return 0;
}

#define MAP_SCREEN_ 1
static int rmb_own(void)
{
    /* (1.8.2) not while the Options pages are up over the mission select: the
     * right button there is Back -- as its own action (Options) it opened
     * the pages again as soon as they closed */
    extern int tt_opt_ours(void);
    extern int tt_rmb_charsel(void);
    if (tt_opt_ours()) return 0;
    if (tt_rmb_charsel()) return 0;   /* (1.8.2) the character select: the right button is Back (unselects the hero chosen) */
    return G32(FE_SCREEN) == MAP_SCREEN_ && G32(FE_SCREEN) != 5 ? rmb_bound() : 0;
}

/* ---- the films before the title: a left click skips them (1.9.1) ----
 * The game plays them to their end (A and Start do nothing). Bink's movie
 * (HBINK: +0 width, +4 height, +8 frames, +0xC the frame now, +0x10 the last
 * shown, +0x14 / +0x18 the rate) is found in memory while a film plays and
 * put at its last frame: the game's loop (0x000E8B70) ends at frame ==
 * frames - 1, as at its end. */
#include <stddef.h>
extern ptrdiff_t xbox_GetMemoryOffset(void);
static uint32_t bink_find(void)
{
    const uint8_t *m = (const uint8_t *)(uintptr_t)xbox_GetMemoryOffset();
    uint32_t a;
    for (a = 0x10000u; a < 0x88000000u - 0x40u; a += 4) {   /* (found low: 0x011AECE0 for the logos) */
        const uint32_t *q;
        uint32_t w, h, fr, fn, rate, div;
        if (a == 0x04000000u) a = 0x80010000u;
        q = (const uint32_t *)(m + a);
        w = q[0];
        if (w < 320 || w > 1280) continue;
        h = q[1]; if (h < 200 || h > 720) continue;
        fr = q[2]; if (fr < 2 || fr > 200000) continue;
        fn = q[3]; if (fn < 1 || fn > fr) continue;
        if (q[4] > fr) continue;
        rate = q[5]; div = q[6];
        if (!div || rate / div < 10 || rate / div > 61) continue;
        return a;
    }
    return 0;
}
static void bink_dump(void)   /* testing: TT_FILMCLICK -- where 640, 480 and a frame count sit together */
{
    const uint8_t *m = (const uint8_t *)(uintptr_t)xbox_GetMemoryOffset();
    uint32_t a; int n = 0;
    for (a = 0x10000u; a < 0x88000000u - 0x40u && n < 20; a += 4) {
        const uint32_t *q;
        if (a == 0x04000000u) a = 0x80000000u;
        q = (const uint32_t *)(m + a);
        if (q[0] == 640 && q[1] == 480 && q[2] >= 100 && q[2] < 20000) {
            tt_dbg("[BINK] %08X: %u %u %u %u %u %u %u %u %u %u\n", a, q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[8], q[9]);
            n++;
        }
    }
}
static void film_skip(void)
{
    if (getenv("TT_BINKDUMP")) bink_dump();
    uint32_t b = bink_find();
    if (b) {
        uint32_t fr = G32(b + 8);
        tt_dbg("[MOUSE] film skipped by a click (frame %u of %u)\n", G32(b + 0xC), fr);
        G32(b + 0xC) = fr - 1;   /* (the game's film loop ends at frame == frames - 1, 0x000E8D69) */
    } else tt_dbg("[MOUSE] a click on a film: its movie not found\n");
}

/* ---- the pointer ---- */
static int s_active;            /* the pointer is the mouse's (a menu is up) */
/* (Android) a menu is up and the pointer works it: the touch screen's taps are its clicks then */
int tt_menu_pointer_active(void) { return s_active; }
static int s_shown = 1;         /* drawn (not put away by the pad or keys since the mouse last moved) */
static float s_gx = 320, s_gy = 240, s_k = 1;   /* where, in the game's 640x480 (and the wide frame's narrowing) */
static float s_fx = 320, s_fy = 240;            /* where on the picture */
static volatile int s_pad_used;  /* (the input thread) the pad or keys moved */
/* aiming with the mouse: the ranged button held (the input thread sees it),
 * the stick the mouse has made (-1..1, y down) */
static volatile DWORD s_lt_tick;
volatile int tt_l3_acc, tt_push_acc, tt_in_polls;
static volatile int s_aim_on;
static volatile int s_steer_on;            /* mouse steering: the mouse is the stick while forward is held */
static volatile DWORD s_fwd_tick;          /* (1.9.1) forward (W, the stick pushed up) last held, with steering on */
static volatile float s_steer_x, s_steer_y = -1.0f;   /* the mouse's stick for steering (up: forward) */
static float s_steer_rx, s_steer_ry = -1.0f;   /* (2.0.3) where the mouse has pushed it (its direction is s_steer) */
static volatile float s_aim_x, s_aim_y;

/* what the pointer is after */
enum { GO_NONE, GO_ITEM, GO_NODE, GO_LIST, GO_LEAF, GO_TAB };
static struct {
    int kind;
    uint32_t item;        /* GO_ITEM: the element to make the chosen one (or whose row) */
    float tx, ty;         /* where it is */
    int node;             /* GO_NODE */
    int then;             /* 0, 'A' (press A when there), 'V' (a value / slider: left/right to tx) */
    int steps, fails;
    uint32_t last_sel;    /* the chosen element (or node) before the last press */
    int last_dir;
    float knob_last;
    DWORD step_t;         /* the last step's press (ticks) */
    int last_cur;         /* a value's set one before the last press */
} s_go;

static void go_clear(void) { memset(&s_go, 0, sizeof s_go); }

/* ---- the mission select (front-end screen 1): its places and neighbours ---- */
#define MAP_SCREEN   1
#define MAP_OBJ      (0x4AD050u + 8u)
#define MAP_NODES    28           /* (27: Secret Codes, the ring at the right) */
#define MAP_ELBASE   0x429B20u
#define MAP_NODETAB  0x1A4348u    /* 32 bytes a place: +0 the highlight's element count, +4 its first */
#define MAP_NEIGH    0x1A4114u    /* 20 bytes a place: left, right, up, down */
static unsigned char s_blocked[MAP_NODES][4];
static int map_here(void)
{
    int i;
    if (G32(FE_SCREEN) != MAP_SCREEN) return 0;
    for (i = 0; i < s_nit; i++) if (s_it[i].ret == 0x00076F17u) return 1;   /* the map's drawing */
    return 0;
}
static int map_cur(void) { int c = (int)G32(MAP_OBJ + 0x10); return c >= 0 && c < MAP_NODES ? c : -1; }
void tt_map_research(void)   /* (research) TT_COOP_MAPLOG: the place, and each hero's completed levels (0x000D2420's table) */
{
    static int last = -2; int c = map_cur(), h, l; char row[24];
    if (!getenv("TT_NOMAPLOG") && map_here()) {   /* (research) once: each place's highlight boxes and the map's pictures (640x480) */
        static int done; int n, j, i;
        if (++done == 120) {   /* (two seconds or so in: its pictures all drawn) */ for (n = 0; n < MAP_NODES; n++) { int cnt = (int)G32(MAP_NODETAB + n * 32), first = (int)G32(MAP_NODETAB + n * 32 + 4);
                if (cnt < 1 || cnt > 4 || first < 0 || first > 80) continue;
                for (j = 0; j < cnt; j++) { uint32_t e = MAP_ELBASE + (uint32_t)(first + j) * EL_SIZE; tt_dbg("[MAPRECT] place %d box %d: %d %d %d %d\n", n, j, (int)G32(e + 8), (int)G32(e + 0xC), (int)G32(e + 0x10), (int)G32(e + 0x14)); } }
            for (i = 0; i < s_nit; i++) { Item *t = &s_it[i]; if (t->ret == 0x00076F17u && !t->text && t->on && t->w <= 200 && t->h <= 200) tt_dbg("[MAPRECT] picture %d %d %d %d\n", t->x, t->y, t->w, t->h); } }
    }
    if (!getenv("TT_COOP_MAPLOG") || !map_here() || c == last) return;
    last = c;
    tt_dbg("[MAPLOG] place %d (type %u), level [1BB2A4] %d%c", c, c >= 0 ? G32(MAP_NODETAB - 4 + c * 32) : 0, (int)G32(0x1BB2A4u), 10);
    for (h = 0; h <= 4; h++) { for (l = 0; l < 15; l++) row[l] = (char)('0' + (G8(0x4AB68Fu + h * 15 + l) & 7)); row[15] = 0; tt_dbg("[MAPLOG]   hero %d completed: %s%c", h, row, 10); }
}
static int map_box_has(int n, float x, float y)   /* (2.0.3) is (x, y) in place n's box (the ring's as moved, below) */
{
    int cnt = (int)G32(MAP_NODETAB + n * 32), first = (int)G32(MAP_NODETAB + n * 32 + 4), j;
    if (n < 0 || n >= MAP_NODES || cnt < 1 || cnt > 4 || first < 0 || first > 80) return 0;
    for (j = 0; j < cnt; j++) {
        uint32_t e = MAP_ELBASE + (uint32_t)(first + j) * EL_SIZE;
        int ex = (int)G32(e + 8), ey = (int)G32(e + 0xC), ew = (int)G32(e + 0x10), eh = (int)G32(e + 0x14);
        if (n == 27 && ex == 571 && ey == 155 && ew == 64 && eh == 64) { ex = 553; ey = 160; ew = 56; eh = 76; }
        if (x >= ex && x < ex + ew && y >= ey && y < ey + eh) return 1;
    }
    return 0;
}
static int map_node_at(float x, float y)
{
    /* (2.0.3) of the places the pointer is on, the one whose middle is nearest it: a place's highlight box (or its picture)
     * reaches over its neighbour's -- with the smallest box taken, the left half of the Secret Codes ring chose the Tower of
     * Orthanc beside it, and moving onto the ring from there it stayed Orthanc until the pointer was on its right side
     * (a playtest). TT_MAP_SMALLEST: as before */
    int n, best = -1, i;
    float ba = 1e9f, bd = 1e9f;
    static int old = -1; if (old < 0) old = getenv("TT_MAP_SMALLEST") != NULL;
    for (n = 0; n < MAP_NODES; n++) {
        int cnt = (int)G32(MAP_NODETAB + n * 32), first = (int)G32(MAP_NODETAB + n * 32 + 4), j;
        if (cnt < 1 || cnt > 4 || first < 0 || first > 80) continue;
        for (j = 0; j < cnt; j++) {
            uint32_t e = MAP_ELBASE + (uint32_t)(first + j) * EL_SIZE;
            int ex = (int)G32(e + 8), ey = (int)G32(e + 0xC), ew = (int)G32(e + 0x10), eh = (int)G32(e + 0x14);
            float cx, cy, d;
            if (n == 27 && ex == 571 && ey == 155 && ew == 64 && eh == 64 && !old) { ex = 553; ey = 160; ew = 56; eh = 76; }   /* (2.0.3) the Secret Codes ring is drawn
                * at x 570-608, y 163-233 (640x480), but its box is 571-635, 155-219: its left edge was Orthanc's (box 518-582) and its middle
                * 14 to the right of the ring's -- moved onto the drawn ring (a player's log, [MAPRECT] / [MAPHIT]) */
            cx = ex + ew * 0.5f; cy = ey + eh * 0.5f; d = (cx - x) * (cx - x) + (cy - y) * (cy - y);
            if (!(x >= ex && x < ex + ew && y >= ey && y < ey + eh)) continue;
            if (old ? (float)(ew * eh) < ba : d < bd) { ba = (float)(ew * eh); bd = d; best = n; }
        }
    }
    {   /* the map's pictures there (a place's icon): the place whose highlight is nearest the picture's middle -- taken when that
         * picture's middle is nearer the pointer than the box's */
        float bx = -1, by = -1, pd = 1e9f, pa = 1e9f;
        for (i = 0; i < s_nit; i++) {
            Item *t = &s_it[i]; float d;
            if (t->ret != 0x00076F17u || t->text || !t->on || t->w > 200 || t->h > 200 || !hit(t, x, y)) continue;
            d = (icx(t) - x) * (icx(t) - x) + (icy(t) - y) * (icy(t) - y);
            if (old ? (float)(t->w * t->h) < pa : d < pd) { pa = (float)(t->w * t->h); pd = d; bx = icx(t); by = icy(t); }
        }
        if (bx >= 0 && best < 0) {   /* (only where no place's box is: a picture beside the ring, 553,188, took its left side for Orthanc) */
            float nd = 48.0f * 48.0f; int pick = -1;
            for (n = 0; n < MAP_NODES; n++) {
                int first = (int)G32(MAP_NODETAB + n * 32 + 4), cnt = (int)G32(MAP_NODETAB + n * 32);
                uint32_t e;
                float cx, cy, d;
                if (cnt < 1 || cnt > 4 || first < 0 || first > 80) continue;
                e = MAP_ELBASE + (uint32_t)first * EL_SIZE;
                cx = (float)(int)G32(e + 8) + (float)(int)G32(e + 0x10) * 0.5f;
                cy = (float)(int)G32(e + 0xC) + (float)(int)G32(e + 0x14) * 0.5f;
                d = (cx - bx) * (cx - bx) + (cy - by) * (cy - by);
                if (d < nd) { nd = d; pick = n; }
            }
            if (pick >= 0) best = pick;
        }
    }
    if (!getenv("TT_NOMAPLOG")) { static int lb = -2, nl; if (best != lb && nl++ < 400) { lb = best; tt_dbg("[MAPHIT] pointer %.0f %.0f: place %d\n", (double)x, (double)y, best); } }
    return best;
}
/* the place n chosen, as the game's move does (0x000776EC..): the place,
 * its highlight (0x00076440), the move's two sounds */
static void play_sound(uint32_t id, float pan);
static void map_jump(int n)
{
    int lev = (int)G32(MAP_NODETAB - 4 + n * 32) == 1 && n < 12;
    G32(MAP_OBJ + 0x10) = (uint32_t)n;
    tt_gcall(0x00076440u, MAP_OBJ, 0, NULL);
    play_sound(lev ? 0xAB4 : 0xAB8, -1.0f);
    play_sound(lev ? 0xAB5 : 0xAB9, 1.0f);
}
/* the first step from place a towards place b (0 left, 1 right, 2 up, 3 down; -1 none) */
static int map_route(int a, int b)
{
    int prev[MAP_NODES], how[MAP_NODES], q[MAP_NODES], qh = 0, qt = 0, i, d;
    for (i = 0; i < MAP_NODES; i++) prev[i] = -2;
    prev[a] = -1; q[qt++] = a;
    while (qh < qt) {
        int c = q[qh++];
        if (c == b) break;
        for (d = 0; d < 4; d++) {
            int nb = (int)G32(MAP_NEIGH + c * 20 + d * 4);
            if (s_blocked[c][d] || nb < 0 || nb >= MAP_NODES || nb == c || prev[nb] != -2) continue;
            prev[nb] = c; how[nb] = d; q[qt++] = nb;
        }
    }
    if (prev[b] == -2) return -1;
    for (i = b; prev[i] != a; i = prev[i]) if (prev[i] < 0) return -1;
    return how[i];
}

/* ---- the character select (the mission select's screen, its own drawing) ---- */
extern int tt_opt_up(void);
int tt_rmb_charsel(void);
static int charsel_here(void)
{
    int i;
    if (G32(FE_SCREEN) != MAP_SCREEN) return 0;
    for (i = 0; i < s_nit; i++) if (s_it[i].ret == 0x00076F37u) return 1;
    return 0;
}
int tt_rmb_charsel(void) { return charsel_here(); }

/* (2.0.5) the texture dumps' folder for the screen up (nv2a_sw3d.inc xbox_TexDumpSetPlace): each screen's textures
 * together, to find and replace (the pictures themselves all go in textures_custom, any folder) */
static const char *tt_texdump_place(void)
{
    static char b[96];
    uint32_t fe = G32(FE_SCREEN);
    switch (fe) {
    case 4:
        if (G32(MM_OBJ + 0x10) == 1) return "Title screen";
        if (tt_coop_menu_on || tt_vs_menu_on || tt_sv_menu_on || tt_cq_menu_on) return "Co-op and Versus menus";
        return G32(MM_OBJ + 0x10) == 0 ? "Main menu" : "Options and other menus";
    case 1: return charsel_here() ? "Character select" : "Map select";
    case 3: return "Load and save";
    case 6: {
        extern const char *tt_level_code(void);
        const char *c = tt_level_code();
        snprintf(b, sizeof b, "Levels/%s", c && *c ? c : "unknown");
        return b;
    }
    case 0: return "Start-up";
    case 5: return "Options";
    case 7: return "Saving";
    case 8: return "Movies and start-up";
    case 9: return "Results";
    case 10: return "Upgrades";
    default: snprintf(b, sizeof b, "Other screens/screen %u", fe); return b;
    }
}
/* (2.0.4) textures_custom's menu folders ("Menus/Main menu", "Menus/Map select"...): the screen up, when it is a menu and
 * "Ultra textures (custom)" is on (nv2a_sw3d.inc xbox_TexCatSetMenuFn); NULL in a level, a movie, the start-up and saving */
static const char *tt_texcat_menu_place(void)
{
    static char b[300]; extern int tt_texcat_on_pub(void);
    uint32_t fe = G32(FE_SCREEN); extern int tt_game_paused_now(void); static int off = -1;
    if (off < 0) off = getenv("TT_TEXCAT_NOMENUS") != NULL;
    if (off) return NULL;
    if (fe == 6) {
        /* (2.0.4) a level: what is drawn flat goes to the HUD's folder (the pause menu's while paused), the rest -- the ground,
         * walls, trees, sky, water, effects: everything not a character's -- to the level's own (nv2a_sw3d.inc "flat|world") */
        static char lv[200], code[64]; extern const char *tt_level_code(void); const char *c, *nm = NULL; int i;
        static const struct { const char *code, *name; } k_lv[] = {
            { "00isul1", "Mount Doom" }, { "01weat1", "Weathertop" }, { "02gate2", "The Gates of Moria" }, { "04balin1", "Balin's Tomb" },
            { "13amon1", "Amon Hen" }, { "14fang2", "Fangorn Forest" }, { "16rohan2", "The Plains of Rohan" }, { "16rohan1", "The Westfold" },
            { "16rohan3", "The Road to Helm's Deep" }, { "17top1", "The Deeping Wall" }, { "18hole1", "The Breached Wall" },
            { "20yard1", "The Hornburg Courtyard" }, { "21orth1", "Orthanc" }, { "21orth2", "Orthanc Summit" } };
        if (!tt_texcat_on_pub()) return NULL;
        c = tt_level_code();
        if (!c || !*c) return tt_game_paused_now() ? "!Menus/Pause menu" : "!Menus/HUD";
        if (strcmp(code, c)) {
            snprintf(code, sizeof code, "%s", c);
            for (i = 0; i < (int)(sizeof k_lv / sizeof k_lv[0]); i++) {
                const char *x = k_lv[i].code, *y = c;
                while (*x && *y && tolower((unsigned char)*x) == tolower((unsigned char)*y)) { x++; y++; }
                if (!*x && !*y) { nm = k_lv[i].name; break; }
            }
            if (nm) snprintf(lv, sizeof lv, "|Levels/%s (%s)", nm, c); else snprintf(lv, sizeof lv, "|Levels/%s", c);
        }
        snprintf(b, sizeof b, "%s%s", tt_game_paused_now() ? "Menus/Pause menu" : "Menus/HUD", lv);
        return b;
    }
    if (fe == 0 || fe == 7 || fe == 8 || fe > 10) return NULL;
    if (!tt_texcat_on_pub()) return NULL;
    snprintf(b, sizeof b, "Menus/%s", tt_texdump_place());
    return b;
}
void tt_texdump_place_init(void)
{
    extern void xbox_TexDumpSetPlace(const char *(*fn)(void)); extern void xbox_TexCatSetMenuFn(const char *(*fn)(void));
    xbox_TexDumpSetPlace(tt_texdump_place); xbox_TexCatSetMenuFn(tt_texcat_menu_place);
}

/* ---- co-op: player 2's turn of the character select ----
 * The select's object (heroes.c, [0x4AD058] here): +0x18 the game's cursor (min(place, 3) with the extra heroes'
 * ring), +0x20 2 turning, 3 one picked (Continue lit; B back to 2). Player 1 picks as always; then B for him,
 * player 2 turns the ring (his controller as well as player 1's) and picks: an extra hero (a heroes.c skin) or
 * player 1's own hero (a copy). Then the ring turns back to player 1's hero and his pick is made again; Start on
 * Continue goes on as before. Player 2's choice: tt_coop_p2_selected (twotowers_manual.c, tt_coop_p2_char). */
extern volatile int tt_coop_menu_on; extern char tt_coop_p2_selected[32];
extern uint32_t tt_select_obj; extern unsigned long tt_select_obj_t;
extern int tt_select_places(void); extern int tt_select_place(void);
extern const char *tt_select_place_skin(int p); extern const char *tt_select_place_title(int p);
extern int tt_select_guests_open(void); extern int tt_select_unavail;
static int s_p2t;                 /* 0 player 1 choosing, 1 his pick undone, 2 player 2 choosing, 3 his pick undone, 4 turning back, 5 player 1's pick again, 6 done */
static int s_p1place = -1, s_p2place = -1, s_p2last = -1, s_p2steps;
/* (2.1) players 3 and 4 pick after player 2, the same way (s_pk: whose turn, 2 to 4); their picks for twotowers_manual.c */
static int s_pk = 2, s_pxplace[2] = { -1, -1 };
char tt_coop_px_selected[2][32];
extern int tt_coop_nplayers(void);
static DWORD s_p2wait;
static char s_p2msg[80], s_p1msg[80];
static char s_p1tmpl[48], s_p2tmpl[48], s_p1name[40], s_p2name[40];   /* (1.9.9) a line with a hero's name: its template and the name, for the translation */   /* the two status lines: player 1's, player 2's under it */
/* (2.0.6) the picks by name: hero 4's place may hold any character of the roster, so a place says little once the next
 * player has looked at another */
extern int tt_roster_pick(const char *n);
static char s_p1skin[32], s_ptitle[4][40];
static void pick_keep(int pl, int p) { const char *sk = tt_select_place_skin(p); if (!pl) snprintf(s_p1skin, sizeof s_p1skin, "%s", sk ? sk : ""); snprintf(s_ptitle[pl], sizeof s_ptitle[pl], "%s", tt_select_place_title(p)); }
int tt_coop_p2_turn(void) { return s_p2t == 2; }
/* (2.0.4) heroes.c stamps it by its clock (tt_sim_tick, odd since REV2: up to 1 ms ahead of GetTickCount here) -- the plain
 * difference went round to 4294967295 ms, the select taken as left the moment player 1 had picked (a playtest: co-op's hero
 * select needed three clicks, players 2-4 never chose). Signed: a stamp just ahead is now */
static int sel_fresh(void) { return (int32_t)((uint32_t)GetTickCount() - (uint32_t)tt_select_obj_t) < 300; }
static uint32_t sel_obj(void) { uint32_t o = tt_select_obj; return o >= 0x10000u && sel_fresh() ? o : 0; }
static int sel_place(uint32_t o) { int p = tt_select_place(); return tt_select_places() > 0 && p >= 0 ? p : (int)G32(o + 0x18); }
extern int tt_heroes_q14_level(void);
static int tt_coop_select_level(void) { int l = tt_heroes_q14_level(); return l >= 0 && l < 15 ? l : (int)G32(0x1BB2A4u); }   /* (the level the select is for: the last the game asked "may this hero play" about) */
static void p2_turn_tick(void)
{
    uint32_t o = sel_obj(); int mode, p;
    if (!tt_coop_menu_on || !o || !charsel_here() || getenv("TT_NOP2SELECT")) { if (s_p2t && s_p2t != 6) tt_dbg("[P2SELECT] left the select (step %d: co-op %d, select object %08X %d ms ago, screen %u, name shown %d)\n", s_p2t, tt_coop_menu_on, tt_select_obj, (int)(int32_t)((uint32_t)GetTickCount() - (uint32_t)tt_select_obj_t), G32(FE_SCREEN), charsel_here()); s_p2t = 0; s_p2msg[0] = 0; s_p1msg[0] = 0; tt_select_unavail = -1; return; }
    tt_select_unavail = s_p2t >= 1 && s_p2t <= 3 && getenv("TT_COOP_UNIQUEHEROES") ? s_p1place : -1;   /* player 1's hero: "Unavailable" while player 2 chooses */
    if (s_phase) return;   /* a press of ours still going */
    mode = (int)G32(o + 0x20); p = sel_place(o);
    switch (s_p2t) {
    case 0:
        snprintf(s_p1msg, sizeof s_p1msg, "Player 1: choose your hero"); s_p1tmpl[0] = 0;
        snprintf(s_p2msg, sizeof s_p2msg, "Player 2: waiting"); s_p2tmpl[0] = 0;
        if (mode == 3) {
            s_p1place = p; pick_keep(0, p); tt_coop_p2_selected[0] = 0; tt_coop_px_selected[0][0] = tt_coop_px_selected[1][0] = 0; s_pk = 2; s_pxplace[0] = s_pxplace[1] = -1; s_p2place = -1;
            snprintf(s_p1msg, sizeof s_p1msg, "Player 1: %s", tt_select_place_title(p)); snprintf(s_p1tmpl, sizeof s_p1tmpl, "Player 1: {1}"); snprintf(s_p1name, sizeof s_p1name, "%s", tt_select_place_title(p));
            tt_dbg("[P2SELECT] player 1 picked place %d (%s): player 2's turn\n", p, tt_select_place_title(p));
            press(INJ_B); s_p2t = 1; s_p2wait = GetTickCount();
        }
        break;
    case 1: case 3:
        if (mode == 2) { s_p2t = s_p2t == 1 ? 2 : 4; s_p2steps = 0; s_p2last = -1; s_p2wait = GetTickCount(); }
        else if (GetTickCount() - s_p2wait > 1500) { press(INJ_B); s_p2wait = GetTickCount(); }   /* not taken: again */
        break;
    case 2:
        if (!strcmp(s_p2msg, "Player 2: waiting") || (p != s_p2last && s_p2last >= 0)) { snprintf(s_p2msg, sizeof s_p2msg, "Player %d: choose your hero", s_pk); s_p2tmpl[0] = 0; }   /* (a refusal's words go once the ring turns) */
        s_p2last = p;
        if (mode == 3) {
            const char *sk = tt_select_place_skin(p);
            int lvq = tt_coop_select_level(), dup_ok = getenv("TT_COOP_SAMEHEROES") || ((lvq == 0 || lvq == 1) && !getenv("TT_COOP_UNIQUEHEROES"));   /* (2.0.1) one hero to a player
                * -- the same one only on the prologue and Weathertop (their heroes are few: Isildur alone; Aragorn, Legolas and Gimli), a playtest */
            int taken = !dup_ok && sk && (!strcmp(sk, s_p1skin) || (s_pk > 2 && !strcmp(sk, tt_coop_p2_selected)) || (s_pk > 3 && !strcmp(sk, tt_coop_px_selected[0])));
            { static int n; if (n++ < 20) tt_dbg("[P2SELECT] level %d (1BB2A4 %d, map %d): %s\n", lvq, (int)G32(0x1BB2A4u), (int)G32(0x4AD050u + 8u + 0x10u), dup_ok ? "a hero may be taken twice" : "one hero to a player"); }   /* (2.1: any hero for any player, the same one
                * as another player's too -- a playtest: "every character can be selected for any player"; TT_COOP_UNIQUEHEROES: a hero is one player's) */
            if (!sk || taken) {   /* not player 1's hero */
                if (taken) { snprintf(s_p2msg, sizeof s_p2msg, "Player %d: %s is taken", s_pk, tt_select_place_title(p)); snprintf(s_p2tmpl, sizeof s_p2tmpl, "Player %d: {1} is taken", s_pk); snprintf(s_p2name, sizeof s_p2name, "%s", tt_select_place_title(p)); }
                else { snprintf(s_p2msg, sizeof s_p2msg, "Player %d: %s not available", s_pk, tt_select_place_title(p)); snprintf(s_p2tmpl, sizeof s_p2tmpl, "Player %d: {1} not available", s_pk); snprintf(s_p2name, sizeof s_p2name, "%s", tt_select_place_title(p)); }   /* (2.0.1: in the chosen language, as a template and the hero's name) */
                snprintf(s_p2name, sizeof s_p2name, "%s", tt_select_place_title(p));
                tt_dbg("[P2SELECT] player 2 picked place %d (%s): not his to have, again\n", p, tt_select_place_title(p));
                press(INJ_B); s_p2t = 1; s_p2wait = GetTickCount();
                break;
            }
            pick_keep(s_pk - 1, p);
            if (s_pk == 2) { snprintf(tt_coop_p2_selected, 32, "%s", sk); s_p2place = p; }
            else { snprintf(tt_coop_px_selected[s_pk - 3], 32, "%s", sk); s_pxplace[s_pk - 3] = p; }
            tt_dbg("[P2SELECT] player %d picked place %d (%s): \"%s\"\n", s_pk, p, tt_select_place_title(p), sk);
            if (s_pk < tt_coop_nplayers()) { s_pk++; snprintf(s_p2msg, sizeof s_p2msg, "Player %d: choose your hero", s_pk); s_p2tmpl[0] = 0; press(INJ_B); s_p2t = 1; s_p2wait = GetTickCount(); break; }   /* (2.1) the next player's turn */
            press(INJ_B); s_p2t = 3; s_p2wait = GetTickCount();
        }
        break;
    case 4:   /* the ring back to player 1's hero, a step at a time (each one seen before the next) */
        { const char *sk = tt_select_place_skin(p); if (s_p1skin[0] && (!sk || strcmp(sk, s_p1skin)) && !s_p2steps && tt_roster_pick(s_p1skin)) { s_p2steps = 1; s_p2last = p; s_p2wait = GetTickCount(); break; } }   /* (2.0.6) at once, whatever stands at hero 4's place */
        if (p == s_p1place) { press(PAD_START); s_p2t = 5; s_p2wait = GetTickCount(); break; }
        if (p != s_p2last || GetTickCount() - s_p2wait > 1200) {
            if (++s_p2steps > 24) { tt_dbg("[P2SELECT] could not turn back to place %d (at %d)\n", s_p1place, p); s_p2t = 6; break; }
            s_p2last = p; s_p2wait = GetTickCount(); press_n(PAD_RIGHT, 1);
        }
        break;
    case 5:
        if (mode == 3) {
            const char *t2 = s_p2place >= 0 ? s_ptitle[1] : "Frodo";
            snprintf(s_p2msg, sizeof s_p2msg, "Player 2: %s", t2); snprintf(s_p2tmpl, sizeof s_p2tmpl, "Player 2: {1}"); snprintf(s_p2name, sizeof s_p2name, "%s", t2);
            if (tt_coop_nplayers() > 2) { char t3[24], t4[24]; snprintf(t3, sizeof t3, "%s", s_pxplace[0] >= 0 ? s_ptitle[2] : "-"); snprintf(t4, sizeof t4, "%s", s_pxplace[1] >= 0 ? s_ptitle[3] : "");
                if (tt_coop_nplayers() > 3) snprintf(s_p2msg, sizeof s_p2msg, "P2 %s, P3 %s, P4 %s", t2, t3, t4); else snprintf(s_p2msg, sizeof s_p2msg, "P2 %s, P3 %s", t2, t3); s_p2tmpl[0] = 0; }
            tt_dbg("[P2SELECT] done: player 1 %s, player 2 %s (\"%s\")\n", s_ptitle[0], t2, tt_coop_p2_selected);
            s_p2t = 6;
        } else if (GetTickCount() - s_p2wait > 1500) { press(PAD_START); s_p2wait = GetTickCount(); }
        break;
    case 6:
        if (mode == 2) { tt_dbg("[P2SELECT] player 1 changes his mind: again from the start\n"); s_p2t = 0; }
        break;
    }
}
/* (2.0.6) may the roster be opened now: the ring up and nobody's choice made, none of our own presses under way; and whose
 * turn it is (0: one player) */
extern int tt_roster_ready(void), tt_net_joiner_waiting(void);
int tt_roster_allowed(void)
{
    static DWORD seen;   /* the select's words last seen: they can be missing from a frame of a slow machine, and a press must not be lost to that */
    uint32_t o = sel_obj(); int here = charsel_here();
    if (here) seen = GetTickCount() | 1;
    else here = seen && G32(FE_SCREEN) == MAP_SCREEN && (int32_t)((uint32_t)GetTickCount() - (uint32_t)seen) < 500;
    return o && here && tt_roster_ready() && G32(o + 0x20) == 2u && !s_phase && !tt_net_joiner_waiting() && (!tt_coop_menu_on || getenv("TT_NOP2SELECT") || s_p2t == 0 || s_p2t == 2);
}
int tt_roster_turn(void) { return !tt_coop_menu_on || getenv("TT_NOP2SELECT") ? 0 : s_p2t == 2 ? s_pk : 1; }
/* the prompt, drawn with the select's own (heroes.c: the carousel's drawing, after it) */
extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args);
/* both picked: "Ready. Press Continue to begin" in the middle, in the main menu's font, with the main menu's selector
 * flames (effect 0x1A of the particle manager at 0x4A02F8, started at a place by 0x000CB590 and stopped by
 * 0x000CB4C0; a burst that dies down, so started again each 2.5 s) and its two cues as it appears. The game draws the
 * select's 2D before its 3D heroes (they hid the line), so the line is a picture the renderer draws on the finished
 * frame (ready_image, ptr_overlay); if that can't be made, a copy of the main menu's New Game element (font 3).
 * TT_COOP_NOREADY: off */
#define READY_Y 225       /* (the middle) */
static const char s_ready_msg[] = "Ready. Press Continue to begin";
static int ready_image(const char *msg);
static volatile DWORD s_rd_show_t; static volatile int s_rd_ok;
/* the flames: behind the heroes whatever their depth (the game draws its particles before its 3D characters: spawned at
 * 0.15 of the manager's depth, +8, they still were) */
static void ready_flames(void)
{
    uint32_t a[3] = { 0x1A, 0x140, READY_Y + 15 };
    tt_gcall(0x000CB590u, MM_SWOOSH, 3, a);
}
static void ready_line(uint32_t mem, int on)
{
    static int was, tried; static DWORD t;
    if (on && was && GetTickCount() - t > 2500) { t = GetTickCount(); ready_flames(); }
    if (on != was) {
        t = GetTickCount();
        was = on;
        if (on) { ready_flames(); play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f); tt_dbg("[P2SELECT] ready: the line and the flames on\n"); }
        else { uint32_t a[1] = { 0x1A }; tt_gcall(0x000CB4C0u, MM_SWOOSH, 1, a); tt_dbg("[P2SELECT] ready: off\n"); }
    }
    if (!on) return;
    if (!tried) { extern int tt_lang_on(void); tried = 1; s_rd_ok = !getenv("TT_COOP_READYEL") && !tt_lang_on() && ready_image(s_ready_msg); }   /* (1.9.9: a language: the element, its words translated -- the picture is drawn from the menu font's own letters) */
    if (s_rd_ok) { s_rd_show_t = GetTickCount(); return; }
    if (mem) {   /* (fallback: behind the heroes) */
        uint32_t e = mem + 0x400, tx = mem + 0x4E0, i; int n;
        for (i = 0; i < 0xDC; i += 4) G32(e + i) = G32(MM_TABLE + 8 * EL_SIZE + i);
        { extern int tt_tr16(const char *en, uint16_t *out, int max); uint16_t u[80]; int k; n = tt_tr16(s_ready_msg, u, 80);
          for (k = 0; k < n; k++) G16(tx + 2 * k) = u[k]; }
        G16(tx + 2 * n) = 0;
        G32(e + 8) = 20; G32(e + 0x10) = 600; G32(e + 0xC) = READY_Y; G32(e + 0x20) = COL_ON; G32(e + 0x34) = tx; G8(e + 0x24) = 1;
        tt_gcall(0x000C8940u, e, 0, NULL);
    }
}
void tt_coop_select_draw(void)
{
    static uint32_t mem; uint32_t e, tmpl = 0; int i, n;
    int rd = tt_coop_menu_on && s_p2t == 6 && charsel_here() && !getenv("TT_NOP2SELECT") && !getenv("TT_COOP_NOREADY");
    if (rd && !mem) mem = xbox_ContiguousAlloc(0x600, 16u);
    ready_line(mem, rd);
    if (!tt_coop_menu_on || (!s_p2msg[0] && !s_p1msg[0]) || !charsel_here() || getenv("TT_NOP2SELECT")) return;
    for (i = 0; i < s_nit; i++) if (s_it[i].ret == 0x00076F37u && s_it[i].text && s_it[i].font == 0) { tmpl = s_it[i].a; break; }   /* (Back, Continue, Help: font 0) */
    if (!tmpl) return;
    if (!mem) { mem = xbox_ContiguousAlloc(0x600, 16u); if (!mem) return; }
    {   /* two lines at the left: player 1's status, player 2's under it, each in his marker colour (ABGR: player 1
         * blue, player 2 amber); the one whose turn it is full, the other dimmed */
        int w; for (w = 0; w < 2; w++) {
            const char *msg = w ? s_p2msg : s_p1msg; uint32_t t = mem + 0x200 + (uint32_t)w * 0x100; int on = w ? (s_p2t >= 1 && s_p2t <= 3) : (s_p2t == 0 || s_p2t >= 4);
            if (!msg[0]) continue;
            e = mem + (uint32_t)w * 0x100;
            for (i = 0; i < 0xDC; i += 4) G32(e + i) = G32(tmpl + i);
            {   /* (1.9.9) in the chosen language: "Player 2: <hero> not available" as its template ("Player 2: {1} not available")
                 * and the hero's name; the rest whole */
                extern int tt_tr16(const char *en, uint16_t *out, int max); extern int tt_tr16s(const char *tmpl, const char *a1, uint16_t *out, int max);
                uint16_t u[120]; const char *nm = w ? s_p2name : s_p1name; const char *tp = w ? s_p2tmpl : s_p1tmpl; int k;
                if (tp[0] && nm[0]) n = tt_tr16s(tp, nm, u, 79); else n = tt_tr16(msg, u, 79);
                for (k = 0; k < n; k++) G16(t + 2 * k) = u[k];
                G16(t + 2 * n) = 0;
            }
            G32(e + 8) = 40; G32(e + 0xC) = 84 + 26 * w; G32(e + 0x10) = 400; G32(e + 0x14) = 30;
            G32(e + 0x20) = w ? (on ? 0xFF30C0FFu : 0xA030C0FFu) : (on ? 0xFFFFA040u : 0xA0FFA040u);
            G32(e + 0x34) = t; G8(e + 0x24) = 1;
            tt_gcall(0x000C8940u, e, 0, NULL);
        }
    }
}

/* ---- the game's lists (tt_menu_list) ---- */
static int list_rowh(uint32_t o) { uint32_t f = G32(o + 0x1C4); return f == 0 ? 0x19 : f == 2 ? 0x28 : 0x1E; }
static int list_shown(uint32_t o) { int n = (int)G32(o + 0xF8), v = (int)G32(o + 0x100); return n > v && v > 0 ? v : n; }
/* (2.0.3) the upgrade screens draw an upgrade's name and its price from two lists side by side (same items, same first row):
 * a row chosen at once in one is chosen in the other too -- one alone split the name from its price, a playtest */
static void upg_sync_lists(uint32_t from, uint32_t sel)
{
    int p = s_cur ^ 1, i;
    for (i = 0; i < s_nls[p]; i++) { uint32_t o = s_ls[p][i].obj;
        if (o != from && G32(o + 0xF8) == G32(from + 0xF8) && G32(o + 0xF4) == G32(from + 0xF4)) G32(o + 0xF0) = sel; }
}
/* the item at (x, y) of a list drawn last frame, -1 none */
static int list_at(float x, float y, uint32_t *obj)
{
    int p = s_cur ^ 1, i;
    for (i = s_nls[p] - 1; i >= 0; i--) {   /* (the last drawn first: a dialog is over the page's own list) */
        ListDraw *l = &s_ls[p][i];
        int n = list_shown(l->obj), h = list_rowh(l->obj), r;
        if (n <= 0 || n > 32) continue;
        x = pointer_x_for(l->x + 120.0f, l->y + n * h * 0.5f);
        if (x < l->x - 24 || x >= l->x + 360 || y < l->y || y >= l->y + n * h) continue;
        r = (int)((y - l->y) / h);
        *obj = l->obj;
        return (int)G32(l->obj + 0xF4) + r;
    }
    return -1;
}

/* the pointer's art: an arrow, gold with a dark edge (made once) */
#define CUR_W 24
#define CUR_H 36
static uint32_t s_cur_px[CUR_W * CUR_H];
static float seg_dist(float px, float py, float ax, float ay, float bx, float by)
{
    float vx = bx - ax, vy = by - ay, wx = px - ax, wy = py - ay, t = (vx * wx + vy * wy) / (vx * vx + vy * vy);
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    wx -= t * vx; wy -= t * vy;
    return sqrtf(wx * wx + wy * wy);
}
static void cursor_art(void)
{
    /* the arrow, in pixels of the 24x36 picture */
    static const float P[][2] = { { 2, 2 }, { 2, 27 }, { 8, 21.5f }, { 12.5f, 32 }, { 17, 30 }, { 12.8f, 20.2f }, { 20.5f, 20.2f } };
    const int N = (int)(sizeof P / sizeof P[0]);
    int x, y, i;
    for (y = 0; y < CUR_H; y++)
        for (x = 0; x < CUR_W; x++) {
            float px = x + 0.5f, py = y + 0.5f, d = 1e9f, a, r, g, b, t;
            int inside = 0;
            for (i = 0; i < N; i++) {
                const float *p0 = P[i], *p1 = P[(i + 1) % N];
                float sd = seg_dist(px, py, p0[0], p0[1], p1[0], p1[1]);
                if (sd < d) d = sd;
                if (((p0[1] > py) != (p1[1] > py)) && px < (p1[0] - p0[0]) * (py - p0[1]) / (p1[1] - p0[1]) + p0[0]) inside = !inside;
            }
            if (!inside) d = -d;            /* d > 0 inside */
            /* 1.6 px of dark edge outside the fill, faded at its rim */
            a = d + 1.6f + 0.5f;
            if (a <= 0) { s_cur_px[y * CUR_W + x] = 0; continue; }
            if (a > 1) a = 1;
            t = d - 0.2f;                   /* the fill, smoothly inside the edge */
            if (t < 0) t = 0;
            if (t > 1) t = 1;
            /* gold, lighter at the top (as the menus' lettering) */
            r = 255 - py * 1.6f; g = 222 - py * 2.6f; b = 140 - py * 2.6f;
            if (b < 30) b = 30;
            r = r * t + 34 * (1 - t); g = g * t + 22 * (1 - t); b = b * t + 10 * (1 - t);
            s_cur_px[y * CUR_W + x] = ((uint32_t)(a * 255) << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
        }
}
typedef struct { const uint32_t *px; int w, h; unsigned ver; float x, y, dw, dh; } XboxOverlayQuad;
extern int (*volatile xbox_overlay_cb)(XboxOverlayQuad *q, int max);
static int (*s_prev_ovl)(XboxOverlayQuad *q, int max);
static volatile int s_draw;
static volatile float s_draw_x, s_draw_y, s_draw_k = 1;
int (*volatile tt_ovl_extra)(XboxOverlayQuad *q, int max);   /* (coop-anything) extra quads, e.g. player 2's HUD panel; called before the cursor */
/* co-op's "Ready. Press Continue to begin" as a picture in the main menu's font, drawn by the renderer on the finished
 * frame (so in front of the select's 3D heroes, which the game draws after its 2D): font 3 (entries at 0x3A7AB8, 8
 * bytes: its header, its texture object). Header: +8 the number of character ranges (16 bits), +0xC the ranges (12
 * bytes: count, first character, glyphs); a glyph is 20 bytes: x0, y0, x1, y1 in the texture, then the advance and
 * the line height (16 bits each). Texture: 256 x 512, NV2A format 0x19 (A8, swizzled), its data object at the
 * texture object's +0x10 (+4 width, +8 height, +0x30 the pixels' physical address). Fill colour as the main menu's
 * chosen item, a shadow 2 units down and right. */
#define RD_MAXW 640
#define RD_MAXH 40
static uint32_t s_rd_px[RD_MAXW * RD_MAXH];
static int s_rd_w, s_rd_h;
static uint32_t rd_swz(uint32_t x, uint32_t y, int lw, int lh)
{
    uint32_t o = 0; int b = 0, i;
    for (i = 0; i < (lw > lh ? lw : lh); i++) { if (i < lw) o |= ((x >> i) & 1u) << b++; if (i < lh) o |= ((y >> i) & 1u) << b++; }
    return o;
}
static int ready_image(const char *msg)
{
    uint32_t h = G32(0x3A7AB8u + 8 * 3), to = G32(0x3A7AB8u + 8 * 3 + 4), d, px, r, g0, c0, cn;
    int tw, th, lw = 0, lh = 0, w = 0, n, x, y, k;
    static uint8_t a[RD_MAXW * RD_MAXH];
    if (h < 0x80000000u || to < 0x80000000u || G16(h + 8) < 1) return 0;
    d = G32(to + 0x10); if (d < 0x80000000u) return 0;
    tw = (int)G32(d + 4); th = (int)G32(d + 8); px = 0x80000000u | G32(d + 0x30);
    if (((G32(d + 0x38) >> 8) & 0xFF) != 0x19 || tw <= 0 || th <= 0 || tw > 4096 || th > 4096) { tt_dbg("[P2SELECT] ready: font 3's texture not as expected (format %08X, %dx%d)\n", G32(d + 0x38), tw, th); return 0; }
    while ((1 << lw) < tw) lw++;
    while ((1 << lh) < th) lh++;
    r = G32(h + 0xC); cn = G32(r); c0 = G32(r + 4); g0 = G32(r + 8);
    memset(a, 0, sizeof a);
    for (n = 0; msg[n]; n++) {
        uint32_t ch = (uint8_t)msg[n], e; int x0, y0, x1, y1;
        if (ch < c0 || ch >= c0 + cn) continue;
        e = g0 + 20 * (ch - c0);
        x0 = (int)G32(e); y0 = (int)G32(e + 4); x1 = (int)G32(e + 8); y1 = (int)G32(e + 12);
        for (y = y0; y < y1 && y < th; y++) for (x = x0; x < x1 && x < tw; x++) {
            int ox = w + (x - x0), oy = y - y0;
            if (ox >= 0 && ox < RD_MAXW - 2 && oy >= 0 && oy < RD_MAXH - 2) { uint8_t v = G8(px + rd_swz((uint32_t)x, (uint32_t)y, lw, lh)); if (v > a[oy * RD_MAXW + ox]) a[oy * RD_MAXW + ox] = v; }
        }
        w += G16(e + 16);
    }
    if (w <= 0) return 0;
    if (w > RD_MAXW - 2) w = RD_MAXW - 2;
    s_rd_w = w + 2; s_rd_h = (int)G16(h + 10) + 2; if (s_rd_h > RD_MAXH) s_rd_h = RD_MAXH;
    for (y = 0; y < s_rd_h; y++) for (x = 0; x < s_rd_w; x++) {
        float fa = a[y * RD_MAXW + x] / 255.0f, sa = (x >= 2 && y >= 2 ? a[(y - 2) * RD_MAXW + x - 2] / 255.0f : 0.0f) * 0.75f;
        float oa = fa + sa * (1.0f - fa); uint32_t R = 0, G = 0, B = 0;
        if (oa > 0) { R = (uint32_t)(0xF0 * fa / oa); G = (uint32_t)(0xD2 * fa / oa); B = (uint32_t)(0x9F * fa / oa); }
        k = (int)(oa * 255.0f + 0.5f);
        s_rd_px[y * s_rd_w + x] = ((uint32_t)k << 24) | (R << 16) | (G << 8) | B;
    }
    tt_dbg("[P2SELECT] ready: the line as a picture, %dx%d from font 3 (%dx%d texture)\n", s_rd_w, s_rd_h, tw, th);
    return 1;
}
static int ptr_overlay(XboxOverlayQuad *q, int max)
{
    int n = s_prev_ovl ? s_prev_ovl(q, max) : 0;
    if ((tt_coop_cover || s_vs_cover) && n < max) {   /* the Co-op menu's New / Load: black while the game goes through the main menu */
        static const uint32_t black = 0xFF000000u;
        q[n].px = &black; q[n].w = 1; q[n].h = 1; q[n].ver = 7;
        q[n].x = -400.0f; q[n].y = -100.0f; q[n].dw = 1440.0f; q[n].dh = 680.0f;
        n++;
    }
    if (tt_ovl_extra && n < max) { int k = tt_ovl_extra(q + n, max - n); if (k > 0) n += k; }
    if (s_rd_ok && n < max && GetTickCount() - s_rd_show_t < 200) {   /* co-op's Ready line, over the 3D heroes */
        q[n].px = s_rd_px; q[n].w = s_rd_w; q[n].h = s_rd_h; q[n].ver = 11;
        q[n].x = 320.0f - s_rd_w * 0.5f; q[n].y = (float)READY_Y; q[n].dw = (float)s_rd_w; q[n].dh = (float)s_rd_h;
        n++;
    }
    if (s_draw && n < max) {
        float k = s_draw_k;
        q[n].px = s_cur_px; q[n].w = CUR_W; q[n].h = CUR_H; q[n].ver = 1;
        q[n].x = s_draw_x - 1.0f * k; q[n].y = s_draw_y - 1.0f;
        {
            static const float sz[4] = { 0.75f, 1.0f, 1.4f, 1.85f };
            int i = xbox_GfxGet(GFX_CURSOR_SIZE);
            float z = i >= 0 && i < 4 ? sz[i] : 1.0f;
            q[n].dw = 12.0f * k * z; q[n].dh = 18.0f * z;
        }
        n++;
    }
    return n;
}

static int mouse_log(void) { static int on = -1; if (on < 0) on = getenv("TT_MOUSELOG") != NULL; return on; }
/* ---- the controller, as the game is about to see it ---- */
typedef struct { uint16_t wButtons; uint8_t bAnalogButtons[8]; int16_t sThumbLX, sThumbLY, sThumbRX, sThumbRY; } XPad;
typedef struct { uint32_t dwPacketNumber; XPad Gamepad; } XState;
extern void (*volatile xbox_pad_filter)(unsigned long port, XState *st);
/* (test) the script's clock: TT_P1SCRIPT_SIM=1 the game's own steps (with TT_FAKE_FRAME_MS, the same frames at any speed of the machine) */
static DWORD p1s_still;   /* (the pause: the game takes no steps there, its screens still draw) */
static DWORD p1s_now(void) { extern volatile uint32_t tt_net_ms; static int sim = -1; if (sim < 0) sim = getenv("TT_P1SCRIPT_SIM") != NULL; return sim ? (DWORD)tt_net_ms + 1u + p1s_still : GetTickCount(); }
/* bot test (TT_P1SCRIPT=file): player 1's pad driven by a script, lines "<from ms> <to ms> <button>" from the launch
 * (A, B, X, Y, START, BACK, UP, DOWN, LEFT, RIGHT), for the menus (co-op's TT_COOP_PAD2SCRIPT drives player 2's) */
/* (test) the level is there to be played: its flag, or the HUD on screen (Fangorn's stays 0 after its film) */
static int p1s_level(void) { extern int tt_net_level_loaded(void); extern volatile uint64_t tt_hud_drawn_ms; extern uint64_t tt_sim_tick64(void); return tt_net_level_loaded() || (tt_hud_drawn_ms && tt_sim_tick64() - tt_hud_drawn_ms < 300); }
static DWORD p1s_rec;   /* (test) "<from> <to> REC": every frame dumped as f_<number>.bmp until this time of the script's clock */
static void p1_script(XState *st)
{
    static int loaded, n; static DWORD t0, off; static struct { DWORD a, b; char c[12]; } ev[256];   /* (off: what the loading screens took) */
    DWORD now; int i;
    if (!loaded) {
        const char *f = getenv("TT_P1SCRIPT"); FILE *fp; loaded = 1; t0 = p1s_now();
        if (f && (fp = fopen(f, "r"))) { char ln[96]; while (n < 256 && fgets(ln, sizeof ln, fp)) { unsigned long a, b; char c[12]; if (sscanf(ln, "%lu %lu %11s", &a, &b, c) == 3) { ev[n].a = a; ev[n].b = b; memcpy(ev[n].c, c, 12); n++; } } fclose(fp);
            tt_dbg("[P1SCRIPT] %d steps from %s\n", n, f); }
    }
    {   /* times count from the main menu's first appearance (state 0 on screen 4) when TT_P1SCRIPT_FROMMENU is set, else from the launch */
        static DWORD tm; static int title; if (getenv("TT_P1SCRIPT_FROMMENU")) { if (G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 1) title = 1;
            if (!tm && title && G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0) { tm = p1s_now(); tt_dbg("[P1SCRIPT] main menu up (after the title screen): steps timed from now\n"); } if (!tm) { if (G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 1 && (p1s_now() / 700) % 2) st->Gamepad.wButtons |= PAD_START; return; } t0 = tm; } }   /* (until then: Start pressed on the title screen, on and off) */
    if (getenv("TT_P1SCRIPT_SIM") && getenv("TT_P1SCRIPT_INPLAY")) {   /* (test) a level's loading screen does not run the script's clock: it ticks there as fast as the machine asks */
        static DWORD held; static int in; DWORD t = p1s_now();   /* (in: the level was seen; from then on no HUD means the pause, not a load) */
        if (!in && G32(FE_SCREEN) == 6) in = p1s_level();
        if (!in && G32(FE_SCREEN) == 6) { if (!held) held = t; off += t - held; held = t; return; }
        if (held) { off += t - held; held = 0; } }
    now = p1s_now() - t0 - off;
    if (getenv("TT_P1SCRIPT_FROMPLAY")) { static DWORD tp; if (!tp && G32(FE_SCREEN) == 6 && (!getenv("TT_P1SCRIPT_SIM") || p1s_level())) tp = p1s_now(); if (!tp) return; now = p1s_now() - tp; t0 = tp; off = 0; }   /* (test: from play) */
    if (getenv("TT_P1SCRIPT_REPEAT")) { DWORD pr = (DWORD)atoi(getenv("TT_P1SCRIPT_REPEAT")); if (pr) now %= pr; }   /* (test: the script over and over) */
    for (i = 0; i < n; i++) if (now >= ev[i].a && now < ev[i].b) {
        const char *c = ev[i].c;
        if (!strcmp(c, "REC")) { p1s_rec = t0 + off + ev[i].b; continue; }
        if (strchr(c, '@')) { static char cb[8]; const char *at = strchr(c, '@'); if ((uint32_t)atoi(at + 1) != G32(FE_SCREEN)) continue; snprintf(cb, sizeof cb, "%.*s", (int)(at - c), c); c = cb; }   /* (test: "RIGHT@10" only on that screen) */
        { static int logged[512]; if (!logged[i]) { logged[i] = 1; tt_dbg("[P1SCRIPT] step %d: %s at %lu ms (screen %u)\n", i, c, (unsigned long)now, G32(FE_SCREEN)); } }
        st->dwPacketNumber += (uint32_t)(i + 1) << 24;   /* (the packet number moves with the press, or the game may see no change) */
        if (!strcmp(c, "A")) st->Gamepad.bAnalogButtons[0] = 255; else if (!strcmp(c, "B")) st->Gamepad.bAnalogButtons[1] = 255;
        else if (!strcmp(c, "X")) st->Gamepad.bAnalogButtons[2] = 255; else if (!strcmp(c, "Y")) st->Gamepad.bAnalogButtons[3] = 255;
        else if (!strcmp(c, "BLACK")) st->Gamepad.bAnalogButtons[4] = 255; else if (!strcmp(c, "WHITE")) st->Gamepad.bAnalogButtons[5] = 255;
        else if (!strcmp(c, "LT")) st->Gamepad.bAnalogButtons[6] = 255; else if (!strcmp(c, "RT")) st->Gamepad.bAnalogButtons[7] = 255;
        else if (!strcmp(c, "START")) st->Gamepad.wButtons |= PAD_START; else if (!strcmp(c, "BACK")) st->Gamepad.wButtons |= 0x20;
        else if (!strcmp(c, "UP")) st->Gamepad.wButtons |= PAD_UP; else if (!strcmp(c, "DOWN")) st->Gamepad.wButtons |= PAD_DOWN;
        else if (!strcmp(c, "LEFT")) st->Gamepad.wButtons |= PAD_LEFT; else if (!strcmp(c, "RIGHT")) st->Gamepad.wButtons |= PAD_RIGHT;
        else if (!strcmp(c, "LUP")) st->Gamepad.sThumbLY = 32767; else if (!strncmp(c, "LY=", 3)) st->Gamepad.sThumbLY = (int16_t)atoi(c + 3);   /* (test: a part push, a walk) */ else if (!strcmp(c, "LDOWN")) st->Gamepad.sThumbLY = -32767;
        else if (!strcmp(c, "LLEFT")) st->Gamepad.sThumbLX = -32767; else if (!strcmp(c, "LRIGHT")) st->Gamepad.sThumbLX = 32767;
        else if (!strcmp(c, "RUP")) st->Gamepad.sThumbRY = 32767; else if (!strcmp(c, "RDOWN")) st->Gamepad.sThumbRY = -32767;   /* (the right stick: the aim's pitch) */
        else if (!strcmp(c, "SHOT")) {   /* a frame dump: <smoke dir from TT_P1SCRIPT_SHOTDIR>\p1s_<from>.bmp, once */
            static DWORD done[512]; if (!done[i] && getenv("TT_P1SCRIPT_SHOTDIR")) { char pth[300]; extern void xbox_PresentDumpRequest(const char *path); done[i] = 1;
                snprintf(pth, sizeof pth,
#if defined(_WIN32)
                         "%s\\p1s_%lu.bmp",
#else
                         "%s/p1s_%lu.bmp",
#endif
                         getenv("TT_P1SCRIPT_SHOTDIR"), (unsigned long)ev[i].a); xbox_PresentDumpRequest(pth);
                if (getenv("TT_MEMSNAP")) {   /* (research) the game's data area beside the frame, for a diff between steps */
                    char mp[320]; FILE *mf; snprintf(mp, sizeof mp, "%s.mem", pth); mf = fopen(mp, "wb");
                    if (mf) { uint32_t a; for (a = 0x400000u; a < 0x4D0000u; a += 4) { uint32_t v = G32(a); fwrite(&v, 4, 1, mf); } fclose(mf); } }
                tt_dbg("[P1SCRIPT] shot %s (screen %u, menu state %u item %u, co-op %d)\n", pth, G32(FE_SCREEN), G32(MM_OBJ + 0x10), G32(MM_OBJ + 0x14), tt_coop_menu_on); }
            continue; }
        st->dwPacketNumber += 0x100000u * (i + 1);   /* (the game sees a change) */
    }
}
/* the way back to the Versus menu, pressed on player 1's pad: in play the pause menu's Exit to Menu and Yes; on the map
 * (screen 1) B, to the main menu; there Versus. The screen black on the way */
static void vs_return_nav(XState *st)
{
    /* steps timed (a press held 300 ms: the filter runs for more than one read of the same pad a frame) */
    static uint32_t t0, tlast, lstep; static int ph; uint32_t now = GetTickCount(), fe = G32(FE_SCREEN), e, step;
    static int return_item = ITEM_VS;
    extern int tt_vs_conquest(void), tt_vs_survival(void);
    if (tt_vs_played && (fe == 6 || fe == 8)) {
        if (mm_cq_on() && tt_vs_conquest()) return_item = ITEM_CQ;
        else if (mm_sv_on() && tt_vs_survival()) return_item = ITEM_SV;
        else return_item = tt_athelas() ? ITEM_SV : ITEM_VS;
    }
    if (tt_vs_played && !tt_vs_return && fe == 4) { tt_vs_return = 2; t0 = now; tt_dbg("[VSMENU] a Versus game left (screen %u): back to the Versus menu\n", fe); }
    if (!tt_vs_return) { s_vs_cover = 0; return; }
    if (now - tlast > 3000u) { t0 = now; ph = 0; }
    tlast = now; e = now - t0;
    if (tt_vs_return == 1) {   /* in play: the level leaves by itself (twotowers_manual.c: 0x43C5C4) */
        if (fe != 6 && fe != 8) { tt_vs_return = 2; t0 = now; ph = 0; }
        (void)step; (void)lstep;
        return;
    }
    s_vs_cover = fe != 5 && !getenv("TT_VS_NOCOVER");
    { static uint32_t lf; if (fe != lf) { lf = fe; tt_dbg("[VSMENU] the way back: screen %u (main menu state %u)\n", fe, G32(MM_OBJ + 0x10)); } }
    if (fe == 5) { if (++ph > 30) { tt_vs_return = 0; tt_vs_played = 0; s_vs_cover = 0; tt_dbg("[VSMENU] back in the Versus menu\n"); } return; }
    if (fe == 4 && G32(MM_OBJ + 0x10) == 0) {
        /* (2.0.4) the mode chosen here, as tt_mm_input does for a press on it (the game left as for Options, item 2), and the
         * press given on item 2 itself: the menu's item was set to Versus' (5) each poll, and a press the game read before
         * tt_mm_input turned it into 2 had the game act on item 5, which it has no screen for -- the way back stuck at the
         * main menu for a minute, then a crash drawing a screen that isn't (0x000D1907 -> 0x00117AD0, a Linux playtest).
         * TT_VS_OLDRETURN: as before */
        if (getenv("TT_VS_OLDRETURN")) {
            G32(MM_OBJ + 0x14) = (uint32_t)return_item;
            if ((e % 1200u) < 300u) { st->Gamepad.bAnalogButtons[0] = 255; st->dwPacketNumber += (e / 1200u + 1) << 24; }
        } else if ((e % 1200u) < 300u) {
            static uint32_t said;
            tt_coop_menu_on = 1; tt_vs_menu_on = 1; tt_sv_menu_on = return_item == ITEM_SV; tt_cq_menu_on = return_item == ITEM_CQ;
            tt_vs_screen_req = 1; s_coop_opening = 1; s_open_t = now; s_open_item = return_item; s_open_tries = 0;
            G32(MM_OBJ + 0x14) = 2;
            st->Gamepad.bAnalogButtons[0] = 255; st->dwPacketNumber += (e / 1200u + 1) << 24;
            if (now - said > 1000u) { said = now; tt_dbg("[VSMENU] the way back: the main menu's Options pressed, for the %s menu\n", return_item == ITEM_VS ? "Versus" : "mode's"); }
        }
    }
}
/* (1.9.7) Impossible, on the New Game's difficulty screen (the main menu's state 3: +0x18 the cursor, 0 Easy, 1 Normal,
 * 2 Expert): Right past Expert chooses it, Left leaves it (the press kept from the game, Expert stays); a banner says
 * so. It is the game's Expert with ours on top (twotowers_manual.c, tt_impossible), kept in the ini's [Coop]
 * impossible (Options > Gameplay Options shows it too). The co-op's New Game goes by the co-op Difficulty instead */
static void imp_screen(XState *st)
{
    extern int tt_coop_setting(int i); extern void tt_coop_setting_set(int i, int v); extern void tt_opt_move_sound(void);
    extern void xbox_BannerSet(const char *title, const char *line);
    static int on_screen, prev_l, prev_r, hold_l; static DWORD seen;
    int here = G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 3 && G32(MM_OBJ + 4) != 6 && !tt_coop_menu_on && !tt_vs_menu_on;
    int l, r, imp;
    {   /* (General Options' Difficulty row: Right past Expert, Left back) */
        static int gl, gr, ghold;
        if (go_here() && s_go_seen && s_go_row && (getenv("TT_OLDIMPKEYS") || (GetTickCount() - s_go_t < 100u && !s_phase))) {   /* (2.0.4: the row seen this moment, and
            * not a press of ours -- the pointer's Right for another row's value, the row's cursor not yet moved, turned Impossible on: a playtest) */
            int L = (st->Gamepad.wButtons & PAD_LEFT) || st->Gamepad.sThumbLX < -16000, R = (st->Gamepad.wButtons & PAD_RIGHT) || st->Gamepad.sThumbLX > 16000, im = tt_coop_setting(6) == 1;
            if (R && !gr && !im && s_go_expert) { tt_coop_setting_set(6, 1); tt_opt_move_sound(); tt_dbg("[MENU] General Options: Impossible\n"); }
            else if (L && !gl && im) { tt_coop_setting_set(6, 0); ghold = 1; tt_opt_move_sound(); tt_dbg("[MENU] General Options: Expert (Impossible off)\n"); }
            if (ghold || (im && L)) { if (L) { st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (st->Gamepad.sThumbLX < 0) st->Gamepad.sThumbLX = 0; } else ghold = 0; }
            gl = L; gr = R;
        } else gl = gr = ghold = 0;
    }
    if (!here) { if (on_screen) { on_screen = 0; xbox_BannerSet(NULL, NULL); } prev_l = prev_r = 0; return; }
    imp = tt_coop_setting(6);
    if (!on_screen) { on_screen = 1; seen = GetTickCount(); if (imp) G32(MM_OBJ + 0x18) = 2; }
    l = (st->Gamepad.wButtons & PAD_LEFT) || st->Gamepad.sThumbLX < -16000;
    r = (st->Gamepad.wButtons & PAD_RIGHT) || st->Gamepad.sThumbLX > 16000;
    if (GetTickCount() - seen > 250) {
        if (r && !prev_r && !imp && G32(MM_OBJ + 0x18) == 2) { tt_coop_setting_set(6, 1); imp = 1; s_diff_swoosh = 3; tt_opt_move_sound(); tt_dbg("[MENU] difficulty: Impossible\n"); }
        else if (l && !prev_l && imp) { tt_coop_setting_set(6, 0); imp = 0; hold_l = 1; s_diff_swoosh = 2; tt_opt_move_sound(); tt_dbg("[MENU] difficulty: Expert (Impossible off)\n");
            st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; st->Gamepad.sThumbLX = 0; }
    }
    if (hold_l) { if (l) { st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (st->Gamepad.sThumbLX < 0) st->Gamepad.sThumbLX = 0; } else hold_l = 0; }   /* (held on: still the Left that left Impossible) */
    if (imp && (l || prev_l) && G32(MM_OBJ + 0x18) == 2) { st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (st->Gamepad.sThumbLX < 0) st->Gamepad.sThumbLX = 0; }   /* (the Left that left it: not the game's) */
    if (imp && G32(MM_OBJ + 0x18) != 2) { tt_coop_setting_set(6, 0); imp = 0; }   /* (another chosen, by the mouse) */
    prev_l = l; prev_r = r;
    if (imp && getenv("TT_IMPBANNER")) xbox_BannerSet("IMPOSSIBLE", "Harder than Expert: any enemy's second blow fells you");
    else xbox_BannerSet(NULL, NULL);
}
volatile int tt_in_hle;
static int s_pad_merging;   /* (the co-op pages' merge reads the other ports: those reads are left raw) */
/* (1.9.9) Versus' pause menu: Restart Match. The game's pause list is pictures of its words (the BFF files), so a line of our own
 * shows above it while the game is paused ([0x4AD054] +0x4DDC): BACK (Backspace or Tab) or a click on it restarts the match from
 * its first round (twotowers_manual.c, tt_vs_restart_req) and Start, pressed for the player, takes the pause away */
volatile int tt_vs_restart_req;
static int s_vs_unpause;   /* (polls of player 1's pad left with Start pressed for him: the pause list closed) */
/* (2.1) the game paused (the pause list up), any mode */
int tt_game_paused_now(void) { uint32_t pl = G32(0x4AD054u), fe = G32(0x4AD050u); return (fe == 6 || fe == 8) && pl >= 0x10000u && pl < 0x04000000u && (G32(pl + 0x4DDCu) & 0xFFu) != 0; }
/* (2.1) only player 1's controller (the port the game reads as his) drives the menus -- TT_COOP_MENUSALL: every pad, as before */
static int menus_all(void)
{
    static int v = -1; extern int xbox_InputPlayerHasDevice(int port); extern volatile int xbox_input_two_players; uint32_t prim = G32(0x1CB8B4u);
    if (v < 0) v = getenv("TT_COOP_P1MENUS") == NULL;   /* (2.0.1: every device drives the menus, as in 2.0.0 -- the player-1-only menus left a
        * controller dead on the Co-op menu once the mouse was used there, a playtest; TT_COOP_P1MENUS: player 1's only) */
    /* (2.0.1) player 1 with no device of his own (the controllers chosen for players 3 and 4, the keyboard for player 2: a playtest)
     * -- every device drives the menus, as before, or none could: the Co-op menu's Load Game never left the Options screen */
    return v || (xbox_input_two_players && !xbox_InputPlayerHasDevice(prim < 4u ? (int)prim : 0));
}
static int p1_port(unsigned long port) { uint32_t prim = G32(0x1CB8B4u); return menus_all() || port == (prim < 4u ? prim : 0u); }
static int vs_paused_now(void)
{
    extern int tt_vs_on(void), tt_net_on(void); uint32_t pl = G32(0x4AD054u);
    if (tt_net_on()) return 0;   /* (2.1, online: the pause's own shortcuts are this machine's alone -- the game's pause list only, the same on every machine) */
    return tt_vs_on() && G32(0x4AD050u) == 6 && pl >= 0x10000u && pl < 0x04000000u && (G32(pl + 0x4DDCu) & 0xFFu) != 0;
}
static void vs_restart_ask(int round, const char *how)   /* (tt_vs_restart_req: 1 the match, 2 the round) */
{
    if (tt_vs_restart_req) return;
    tt_vs_restart_req = round ? 2 : 1; s_vs_unpause = 6;
    tt_dbg("[VSMENU] Restart %s (%s)\n", round ? "Round" : "Match", how);
}
/* (The128ReBits v2, B10b) a third line on the note when the CPU plays: the bots' level, changed by X (the J key) or a click
 * on it (options.c, tt_vs_bots_cycle). TT_VS_OLD10PAUSE (or TT_VS_OLD10): as before */
extern void tt_vs_bots_cycle(const char *how);
static int s_vs_bots_shown;   /* (the level the note shows; 0 none) */
static int vs_bots_on(void) { extern int tt_vs_bots_level(void); return getenv("TT_VS_OLD10") || getenv("TT_VS_OLD10PAUSE") ? 0 : tt_vs_bots_level(); }
static void vs_pause_restart_tick(void)
{
    extern void xbox_BannerSet(const char *title, const char *line); extern void xbox_BannerSet3(const char *title, const char *line, const char *d); static int shown;
    static const char *const lv[5] = { "", "Easy", "Normal", "Hard", "Expert" };
    int p = vs_paused_now() && !getenv("TT_VS_NORESTART"), b = p ? vs_bots_on() : 0;
    if (b < 0 || b > 4) b = 0;
    if (p && (!shown || b != s_vs_bots_shown)) {
        extern const char *tt_mode_text(const char *english, const char *spanish);
        static const char *const lv_es[5] = { "", "Facil", "Normal", "Dificil", "Experto" };
        int e11 = !getenv("TT_VS_OLDCQ12E11");   /* (CQ12E11) the game's language, lines that fit */
        const char *l1 = e11 ? tt_mode_text("Restart match: BACK (Backspace / Tab)", "Reiniciar partida: BACK (Retroceso / Tab)") : "Restart Match: BACK (Backspace / Tab) or click";
        const char *l2 = e11 ? tt_mode_text("Restart round: Y (I key)", "Reiniciar ronda: Y (tecla I)") : "Restart Round: Y (the I key) or click this line";
        extern const char *tt_own8(const char *t, char *o, int max); char o1[128], o2[128], o3[128];   /* (with their accents) */
        l1 = tt_own8(l1, o1, sizeof o1); l2 = tt_own8(l2, o2, sizeof o2);
        if (b > 0) { char d[80];
            if (e11) snprintf(d, sizeof d, tt_mode_text("Bots: %s - X (J key)", "Bots: %s - X (tecla J)"), tt_mode_text(lv[b], lv_es[b]));
            else snprintf(d, sizeof d, "Bots: %s - X (the J key) or click here", lv[b]);
            xbox_BannerSet3(l1, l2, tt_own8(d, o3, sizeof o3)); }
        else xbox_BannerSet(l1, l2);
        shown = 1; s_vs_bots_shown = b; }
    else if (!p && shown) { xbox_BannerSet("", ""); shown = 0; s_vs_bots_shown = 0; }
}
/* (1.9.9) co-op's pause: P2 Teleport (the Co-op Options' catch-up) on or off from a note at the top -- Y (the I key) or a click on
 * it -- without going to the settings, for a player 2 stuck somewhere (a playtest). TT_COOP_NOTELEKEY: none */
static int coop_paused_now(void)
{
    extern int tt_vs_on(void); extern int tt_coop_active(void), tt_net_on(void); uint32_t pl = G32(0x4AD054u);
    if (tt_net_on()) return 0;   /* (2.1, online: no P2 Teleport -- each his own camera; a setting changed on one machine only parts the games) */
    return tt_coop_active() && !tt_vs_on() && G32(0x4AD050u) == 6 && pl >= 0x10000u && pl < 0x04000000u && (G32(pl + 0x4DDCu) & 0xFFu) != 0 && !getenv("TT_COOP_NOTELEKEY");
}
static int s_coop_tele_shown = -1;
static void coop_tele_toggle(const char *how)
{
    extern int tt_coop_setting(int i); extern void tt_coop_setting_set(int i, int v); extern void tt_opt_move_sound(void);
    int v = !tt_coop_setting(3);
    tt_coop_setting_set(3, v); tt_opt_move_sound(); s_coop_tele_shown = -1;
    tt_dbg("[COOPMENU] P2 Teleport %s (%s)\n", v ? "on" : "off", how);
}
static void coop_pause_tele_tick(void)
{
    extern void xbox_BannerSet(const char *title, const char *line); extern int tt_coop_setting(int i);
    int p = coop_paused_now(), v = tt_coop_setting(3);
    if (p && s_coop_tele_shown != v) { xbox_BannerSet(v ? "P2, P3, P4 Teleport: ON" : "P2, P3, P4 Teleport: OFF", v ? "Turn it off: Y (the I key) or click this note" : "Turn it on: Y (the I key) or click this note"); s_coop_tele_shown = v; }
    else if (!p && s_coop_tele_shown >= 0) { xbox_BannerSet("", ""); s_coop_tele_shown = -1; }
}
static void coop_pause_tele_pad(unsigned long port, XState *st)
{
    static int prevy[4];
    if (port >= 4) return;
    if (coop_paused_now() && st->Gamepad.bAnalogButtons[6] > 30 && st->Gamepad.bAnalogButtons[7] > 30) { prevy[port] = 1; return; }   /* (2.0.3) both triggers
        * held: a cheat being put in -- its Y is the code's, not P2 Teleport's (and not taken from the game) */
    if (coop_paused_now()) {
        int y = st->Gamepad.bAnalogButtons[3] > 30;
        if (y && !prevy[port] && p1_port(port)) coop_tele_toggle("Y");
        prevy[port] = y; st->Gamepad.bAnalogButtons[3] = 0;
    } else prevy[port] = st->Gamepad.bAnalogButtons[3] > 30;
}
/* (bot test, TT_COOP_TESTPAD=ms:S,ms:D,...) a second controller's presses for the menus' merge, 150 ms each from the launch: S Start, D down, L left, A, B.
 * With it the merge runs as with a person on player 2 (the test scripts turn that off) */
static int coop_test_pad(XState *o)
{
    static DWORD t0; DWORD now; const char *e = getenv("TT_COOP_TESTPAD"), *p; int got = 0;
    if (!e) return 0;
    if (!t0) t0 = GetTickCount();
    now = GetTickCount() - t0; memset(o, 0, sizeof *o);
    for (p = e; *p; ) { unsigned long ms = strtoul(p, (char **)&p, 10); char c = *p == ':' ? p[1] : 0; if (c) p += 2; if (*p == ',') p++;
        if (now >= ms && now < ms + 150u) { got = 1; if (c == 'S') o->Gamepad.wButtons |= PAD_START; else if (c == 'D') o->Gamepad.wButtons |= PAD_DOWN; else if (c == 'L') o->Gamepad.wButtons |= PAD_LEFT; else if (c == 'A') o->Gamepad.bAnalogButtons[0] = 255; else if (c == 'B') o->Gamepad.bAnalogButtons[1] = 255; }
        if (!c) break; }
    o->dwPacketNumber = now / 16u;
    return 1;
}
/* the pause list's Show Upgrades Player 2 (twotowers_manual.c): A on it is the game's Show Upgrades with his hero in */
static void coop_pause_p2upg_pad(unsigned long port, XState *st)
{
    extern void tt_coop_p2upg_go(void); static int prev[4]; int a;
    if (port >= 4) return;
    a = st->Gamepad.bAnalogButtons[0] > 30;
    if (a && !prev[port] && p1_port(port) && coop_paused_now() && G32(0x4B5800u) >= 3u && G32(0x4B5808u) >= 4u && G32(0x4B5800u) < G32(0x4B5808u)) { extern void tt_coop_px_upg_go(int item); tt_coop_px_upg_go((int)G32(0x4B5800u) - 3); G32(0x4B5800u) = 2u; }   /* (2.1: players 2 to 4) */
    prev[port] = a;
}
static void vs_pause_restart_pad(unsigned long port, XState *st)
{
    static WORD prevb[4];
    if (port >= 4) return;
    if (s_vs_unpause > 0 && (port == G32(0x1CB8B4u) || G32(0x1CB8B4u) > 3u)) {   /* (Start for a few polls, then let go: one press) */
        if (s_vs_unpause > 3 && vs_paused_now()) st->Gamepad.wButtons |= PAD_START; else st->Gamepad.wButtons &= (WORD)~PAD_START;
        st->dwPacketNumber += 0x10000u * (DWORD)s_vs_unpause; s_vs_unpause--;
    }
    if (vs_paused_now() && !getenv("TT_VS_NORESTART")) {
        WORD b = st->Gamepad.wButtons;
        if ((b & 0x0020u) && !(prevb[port] & 0x0020u) && p1_port(port)) vs_restart_ask(0, "BACK");
        if (st->Gamepad.bAnalogButtons[3] > 30 && !(prevb[port] & 0x8000u) && p1_port(port)) vs_restart_ask(1, "Y");
        if (st->Gamepad.bAnalogButtons[2] > 30 && !(prevb[port] & 0x4000u) && s_vs_bots_shown) tt_vs_bots_cycle("X");   /* (B10b) */
        prevb[port] = (WORD)(b | (st->Gamepad.bAnalogButtons[3] > 30 ? 0x8000u : 0u) | (st->Gamepad.bAnalogButtons[2] > 30 ? 0x4000u : 0u));
        if (s_vs_bots_shown) st->Gamepad.bAnalogButtons[2] = 0;
        st->Gamepad.wButtons &= (WORD)~0x0020u; st->Gamepad.bAnalogButtons[3] = 0;
    } else prevb[port] = st->Gamepad.wButtons;
}
/* (The128ReBits v2, B10b) the results' buttons (twotowers_manual.c, versus_end10.inc): A Rematch, X Swap sides, B Change heroes
 * from any pad; while the buttons show, A, B and X do nothing else (no blows at the end) */
static void vs_end_pad(unsigned long port, XState *st)
{
    extern int tt_vs_end_shown(void); extern int tt_vs_end_live(void); extern volatile int tt_vs_end_choice;
    static int prev[4]; int b, e;
    if (port >= 4) return;
    if (!tt_vs_end_shown() || tt_vs_return || !(G32(0x4AD050u) == 6 || G32(0x4AD050u) == 8)) { prev[port] = 7; return; }   /* (in play only: the way back presses A on the main menu) */
    b = (st->Gamepad.bAnalogButtons[0] > 30 ? 1 : 0) | (st->Gamepad.bAnalogButtons[2] > 30 ? 2 : 0) | (st->Gamepad.bAnalogButtons[1] > 30 ? 4 : 0);
    if (!tt_vs_end_live()) b = 7;   /* (the first 1.5 s: held, chosen only when pressed again) */
    e = b & ~prev[port]; prev[port] = b;
    if (e && !tt_vs_end_choice) { tt_vs_end_choice = (e & 1) ? 1 : (e & 2) ? 2 : 3; tt_dbg("[UI10B] results: button %s (port %lu)\n", (e & 1) ? "A" : (e & 2) ? "X" : "B", port); }
    st->Gamepad.bAnalogButtons[0] = st->Gamepad.bAnalogButtons[1] = st->Gamepad.bAnalogButtons[2] = 0;
}
/* the pad on the main menu (any thread, before the game sees it): right to Online, left / B back, A or Start opens it */
static void online_pad(unsigned long port, XState *st)
{
    static int prevs[4]; int *prev = &prevs[port & 3], now = 0, edge;
    if (!online_on()) return;
    if (G32(FE_SCREEN) != 4) { s_on_sel = 0; return; }
    if (s_on_auto > 0) {   /* (back from an online game: through the title, then Online) */
        static int k;
        if (G32(MM_OBJ + 0x10) == 1) { if ((++k & 7) < 3) st->Gamepad.wButtons |= PAD_START; return; }
        if (G32(MM_OBJ + 0x10) == 0) { s_on_auto = 0; s_on_sel = 1; tt_net_screen_req = 1; G32(MM_OBJ + 0x14) = 2; s_on_pass = 8; s_on_sel = 0; tt_dbg("[MENU] back from an online game: the Online menu\n"); }
    }
    if (s_on_pass > 0) { s_on_pass--; if (G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0) G32(MM_OBJ + 0x14) = 2;   /* (2.1: the choice held on Options -- the one
        * the game is handed for Online -- while the A goes through: nothing else moves it to Credits meanwhile) */
        memset(&st->Gamepad, 0, sizeof st->Gamepad); if (s_on_pass > 3) st->Gamepad.bAnalogButtons[0] = 255; return; }
    if (G32(MM_OBJ + 0x10) != 0) { s_on_sel = 0; return; }
    if ((st->Gamepad.wButtons & PAD_RIGHT) || st->Gamepad.sThumbLX > 16000) now |= 1;
    if ((st->Gamepad.wButtons & PAD_LEFT) || st->Gamepad.sThumbLX < -16000) now |= 2;
    if (st->Gamepad.bAnalogButtons[0] > 30 || (st->Gamepad.wButtons & PAD_START)) now |= 4;
    if (st->Gamepad.bAnalogButtons[1] > 30) now |= 8;
    edge = now & ~*prev; *prev = now;
    if (!s_on_sel) { if (edge & 1) { s_on_sel = 1; s_on_swoosh = 1; play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f); tt_dbg("[MENU] Online chosen\n"); } return; }
    if (edge & (2 | 8)) { s_on_sel = 0; play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f); }
    else if (edge & 4) { s_on_sel = 0; tt_net_screen_req = 1; G32(MM_OBJ + 0x14) = 2; s_on_pass = 8; tt_dbg("[MENU] Online: its menu\n"); return; }
    memset(&st->Gamepad, 0, sizeof st->Gamepad);   /* (the game's list keeps still meanwhile) */
}
/* (2.0.4) the main menu's right-hand column (Survival, Conquest), on the pad and keys before the game sees them: right from any
 * item of the list into it, up / down within it, left or B back to the list's item it came from; A / Start opens it (tt_mm_input) */
static void side_pad(unsigned long port, XState *st)
{
    static int prevs[4]; int *prev = &prevs[port & 3], now = 0, edge, cur, to;
    if (!mm_sv_on() || online_on() || G32(FE_SCREEN) != 4 || G32(MM_OBJ + 0x10) != 0 || s_coop_opening || !s_sv_el) { *prev = 0; return; }
    if ((st->Gamepad.wButtons & PAD_RIGHT) || st->Gamepad.sThumbLX > 16000) now |= 1;
    if ((st->Gamepad.wButtons & PAD_LEFT) || st->Gamepad.sThumbLX < -16000) now |= 2;
    if ((st->Gamepad.wButtons & PAD_UP) || st->Gamepad.sThumbLY > 16000) now |= 4;
    if ((st->Gamepad.wButtons & PAD_DOWN) || st->Gamepad.sThumbLY < -16000) now |= 8;
    if (st->Gamepad.bAnalogButtons[1] > 30) now |= 16;
    edge = now & ~*prev; *prev = now;
    cur = (int)G32(MM_OBJ + 0x14); to = cur;
    if (cur < ITEM_SV) {
        if (edge & 1) { s_side_from = cur; to = ITEM_SV; }
        else return;
        st->Gamepad.wButtons &= (uint16_t)~PAD_RIGHT; if (st->Gamepad.sThumbLX > 0) st->Gamepad.sThumbLX = 0;
    } else {
        if (edge & (2 | 16)) to = s_side_from >= 0 && s_side_from <= (exit_on() ? ITEM_EXIT : ITEM_VS) ? s_side_from : tt_athelas() ? 3 : ITEM_VS;
        else if ((edge & 8) && cur == ITEM_SV && mm_cq_on()) to = ITEM_CQ;
        else if ((edge & 4) && cur == ITEM_CQ) to = ITEM_SV;
        st->Gamepad.wButtons &= (uint16_t)~(PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);   /* (the game's list keeps still meanwhile) */
        st->Gamepad.sThumbLX = st->Gamepad.sThumbLY = 0; st->Gamepad.bAnalogButtons[1] = 0;
    }
    if (to != cur) {
        G32(MM_OBJ + 0x14) = (uint32_t)to; swoosh_to(to); play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f);
        if (getenv("TT_MMLOG")) tt_dbg("[MENU] item %d -> %d (the right-hand column)\n", cur, to);
    }
}
static void pad_filter(unsigned long port, XState *st)
{
    if (s_pad_merging) return;
    if (tt_vs_return && getenv("TT_VSNAVLOG")) { static uint32_t lt; if (GetTickCount() - lt > 500u) { lt = GetTickCount(); tt_dbg("[VSNAV] port %lu (primary %u) screen %u return %d\n", port, G32(0x1CB8B4u), G32(FE_SCREEN), tt_vs_return); } }
    if ((tt_coop_cover || s_vs_cover) && port < 4 && !getenv("TT_COVER_INPUT"))   /* (1.9.8) under the black cover (the Co-op menu's New / Load,
        * Versus' Start or its way back, through the main menu) the player's own presses go nowhere -- an A there chose New Game
        * for itself (co-op and Versus off: the prologue and its film, a playtest). Before our own steps (vs_return_nav below,
        * the injected presses later): zeroed after them, the way back's presses were lost and the screen stayed black */
        memset(&st->Gamepad, 0, sizeof st->Gamepad);
    if ((tt_vs_return || tt_vs_played) && port < 4) vs_return_nav(st);   /* (any pad: which one the game reads as player 1's is not known here) */
    uint32_t prim = G32(0x1CB8B4u), inj = s_inj;
    if (getenv("TT_P1SCRIPT_INPLAY") && (G32(0x4AD050u) == 6 || G32(0x4AD050u) == 8)) { static int n; if (n++ < 6) tt_dbg("[P1SCRIPT] in play: pad port %lu, primary %u\n", port, prim); }
    if (getenv("TT_P1SCRIPT") && port < 4 && (!(G32(0x4AD050u) == 6 || G32(0x4AD050u) == 8) || (getenv("TT_P1SCRIPT_INPLAY") && (port == 0 || port == G32(0x1CB8B4u))))) p1_script(st);   /* (the menus listen to any pad; in play, co-op's own pads -- TT_P1SCRIPT_INPLAY: player 1's port too) */
    if (getenv("TT_PADSEEN") && port < 4) {   /* (research) each pad as it changes, before our own changes */
        static uint8_t last[4][12]; uint8_t now[12]; static int n; memcpy(now, &st->Gamepad.wButtons, 2); memcpy(now + 2, st->Gamepad.bAnalogButtons, 8); now[10] = (uint8_t)G32(0x4AD050u); now[11] = 0;
        if (memcmp(now, last[port], 12) && n++ < 400) { memcpy(last[port], now, 12); tt_dbg("[PADSEEN] port %lu (primary %u, screen %u): buttons %04X analog %u %u %u %u %u %u lt %u rt %u\n", port, G32(0x1CB8B4u), now[10],
            st->Gamepad.wButtons, now[2], now[3], now[4], now[5], now[6], now[7], now[8], now[9]); } }
    if (port < 4 && st->Gamepad.bAnalogButtons[6] > 30 && st->Gamepad.bAnalogButtons[7] > 30 && tt_game_paused_now()) s_cheat_t = GetTickCount() | 1;
    if (port < 4 && st->Gamepad.bAnalogButtons[6] > 30 && st->Gamepad.bAnalogButtons[7] > 30 && tt_game_paused_now() && !getenv("TT_CHEAT_NOSTICK")) {
        /* (2.0.3) the pause's cheat entry (both triggers held): the left stick -- W A S D with the keys -- counts as the d-pad, so
         * a code's directions can be put in with the movement keys as well as the arrows (the game takes the d-pad only) */
        int sx = st->Gamepad.sThumbLX, sy = st->Gamepad.sThumbLY;
        if (sx * sx + sy * sy > 16000 * 16000) {
            st->Gamepad.wButtons |= abs(sy) >= abs(sx) ? (sy > 0 ? PAD_UP : PAD_DOWN) : (sx < 0 ? PAD_LEFT : PAD_RIGHT);
            st->Gamepad.sThumbLX = st->Gamepad.sThumbLY = 0;
        }
    }
    vs_pause_restart_pad(port, st);
    if (port == 0 && !s_on_drawn && G32(FE_SCREEN) == 4 && getenv("TT_NET_LOBBY")) {   /* (2.1) back from an online game: the title's "press Start" pressed
        * for the player, on to the main menu and its Online menu (net.c's lobby runs there; at the title it never heard the host) */
        static DWORD t0; DWORD now = GetTickCount(); if (!t0) t0 = now;
        if (now - t0 > 1500u && ((now - t0) / 250u) % 4u == 0u) { st->Gamepad.wButtons |= 0x0010u; st->dwPacketNumber += 0x10000u; } }
    coop_pause_tele_pad(port, st);
    vs_end_pad(port, st);   /* (B10b) */
    {   /* (test) player 1's stick from twotowers_manual.c's walk-to (TT_VS_WALKTO) */
        extern volatile int tt_p1_autostick_on; extern volatile int16_t tt_p1_autostick[2];
        if (tt_p1_autostick_on && port < 4 && (port == 0 || port == G32(0x1CB8B4u)) && (G32(0x4AD050u) == 6 || G32(0x4AD050u) == 8)) { st->Gamepad.sThumbLX = tt_p1_autostick[0]; st->Gamepad.sThumbLY = tt_p1_autostick[1]; st->dwPacketNumber += 0x10000u; }
    }
    if (port < 4 && (port == 0 || port == G32(0x1CB8B4u))) imp_screen(st);
    if (port == 0 || port == G32(0x1CB8B4u)) s_polls++;
    if (prim > 3) prim = 0;
    {
        static unsigned nc[4];
        if (mouse_log() && (nc[port & 3]++ % 600) == 0) tt_dbg("[MOUSE] filter port %lu (player 1 on %u), inj %05X\n", port, prim, inj);
    }
    /* (every pad the game reads: which one is player 1's, as the pads are
     * numbered here, is not known; the menus listen to player 1) */
    if (port < 4) {
        /* the pad or keys used: the pointer is put away until the mouse moves */
        static XPad last;
        XPad *p = &st->Gamepad;
        int used = (p->wButtons & 0x0F3F) || p->bAnalogButtons[0] > 30 || p->bAnalogButtons[1] > 30
                   || p->bAnalogButtons[2] > 30 || p->bAnalogButtons[3] > 30
                   || abs(p->sThumbLX) > 12000 || abs(p->sThumbLY) > 12000;
        if (used && memcmp(&last, p, sizeof last)) s_pad_used = 1;
        last = *p;
        if (p->bAnalogButtons[6] > 30) s_lt_tick = GetTickCount() | 1;   /* the ranged button */
        {   /* a message's "Press Enter to continue": Start as A. (2.0.0) And Start kept from the game until it is let go: the moment the
             * message closed, the Start still held was a fresh press to the screen under it -- on Load Game with no saves (screen 3) that
             * was "load" again, the same message again, over and over (a playtest: "pressing Enter and it just loops", at any frame rate).
             * There, closed by Enter, the screen is left too (B, 0.15 s): back to the main menu, as asked. TT_NOMSGLATCH: as before */
            static int latch, back; static DWORD back_t0;
            int nolatch = getenv("TT_NOMSGLATCH") != NULL;
            if (s_msg_up && (p->wButtons & 0x0010)) {
                p->wButtons &= (uint16_t)~0x0010u;
                p->bAnalogButtons[0] = 255;
                if (!latch && !nolatch) { latch = 1; if (G32(FE_SCREEN) == 3) { back = 1; back_t0 = 0; } }
            } else if (latch) { if (p->wButtons & 0x0010) p->wButtons &= (uint16_t)~0x0010u; else latch = 0; }
            if (back && (G32(FE_SCREEN) != 3 || nolatch)) back = 0;
            if (back && !s_msg_up && !latch) { DWORD now = GetTickCount();
                if (!back_t0) { back_t0 = now | 1; tt_dbg("[MENU] Load Game's message closed with Enter: back to the main menu\n"); }
                if (now - back_t0 < 150) { p->bAnalogButtons[1] = 255; st->dwPacketNumber += 0x10000u; } else if (now - back_t0 > 400) back = 0; }
        }
        {   /* for Sauron's sprint (heroes.c): the left stick's click and push,
             * over every pad read since heroes.c last took them (a controller
             * and the keys can come as two pads: the one read last would
             * otherwise say "not held" for the other) */
            extern volatile int tt_l3_acc, tt_push_acc, tt_in_polls;
            int sx = p->sThumbLX, sy = p->sThumbLY, push = (int)sqrtf((float)sx * sx + (float)sy * sy);
            if (p->wButtons & 0x0040) tt_l3_acc = 1;
            if (push > tt_push_acc) tt_push_acc = push;
            tt_in_polls++;
        }
        /* (1.9.1) mouse steering, as aiming with no bow (the prologue's
         * Isildur): while forward is held (W, or the stick pushed up), the
         * mouse is the stick -- pushed by the mouse and kept where it was
         * pushed, so the hero runs the way the mouse points (from the
         * camera's view); let go of forward and he stops */
        /* (1.9.2) scaled by forward's own push: Walk (W pushed part way)
         * walks while steering -- before, any push past 12000 took the
         * mouse's whole stick, and Walk's half push did not steer at all */
        /* (1.9.3) only when forward is the keys' (W): a controller's stick
         * pushed up was turned the mouse's way -- the stick seemed not to
         * work with mouse steering on. Likewise aiming takes the stick only
         * for a key's or mouse button's ranged button, not the controller's LT */
        extern volatile int xbox_input_kb_lstick, xbox_input_kb_lt;
        /* (1.9.6, co-op) with two players' input the keyboard and mouse are one player's (Co-op Options' devices):
         * the mouse steers, aims and clicks for that pad only, the other's controller keeps its own stick */
        extern volatile int xbox_input_two_players; extern int xbox_InputKeyboardPort(void);
        int kbm = !xbox_input_two_players || (int)port == xbox_InputKeyboardPort();
        int kb_aim = kbm && s_aim_on && p->bAnalogButtons[6] > 30 && xbox_input_kb_lt;
        if (kbm && s_steer_on && !kb_aim && xbox_input_kb_lstick && p->sThumbLY > 3000) {
            float m = p->sThumbLY / 32767.0f;
            if (m > 1.0f) m = 1.0f;
            s_fwd_tick = GetTickCount() | 1;
            p->sThumbLX = (int16_t)(s_steer_x * m * 32767.0f);
            p->sThumbLY = (int16_t)(-s_steer_y * m * 32767.0f);
        }
        if (kb_aim) {
            /* aiming: the mouse's stick for the left stick (WASD's) */
            float x = s_aim_x, y = s_aim_y;
            p->sThumbLX = (int16_t)(x * 32767.0f);
            p->sThumbLY = (int16_t)(-y * 32767.0f);
        }
        {   /* (1.9.3) the front end's menus: the stick as a d-pad -- pushed
             * past about a quarter, it is pushed all the way along its main
             * direction. The game's menus move only for a hard push (the main
             * menu's up took a full one), and a push a little to the side
             * lost more of it; the d-pad always worked */
            static int dir[4];   /* per pad: 0 none, 1 up, 2 down, 3 left, 4 right */
            uint32_t scr = G32(FE_SCREEN);
            int *d = &dir[port & 3], sx = p->sThumbLX, sy = p->sThumbLY;
            int m2 = sx * sx + sy * sy;
            if (scr == 6 || scr == 8 || getenv("TT_NO_STICKPAD")) *d = 0;
            else {
                int on = *d ? m2 > 5000 * 5000 : m2 > 7000 * 7000;
                if (!on) *d = 0;
                else if (!*d || m2 > 7000 * 7000)   /* (the direction it is mostly pushed; kept as it eases back) */
                    *d = abs(sy) >= abs(sx) ? (sy > 0 ? 1 : 2) : (sx < 0 ? 3 : 4);
                if (*d) {
                    p->sThumbLX = *d == 3 ? -32767 : *d == 4 ? 32767 : 0;
                    p->sThumbLY = *d == 1 ? 32767 : *d == 2 ? -32767 : 0;
                }
            }
        }
        if (inj && (!xbox_input_two_players || port == 0)) {   /* (our own presses -- menu steps, clicks -- are player 1's: the menus read his pad, and with two players' input the keyboard can be player 2's) */
            static unsigned nlog;
            if (mouse_log() && nlog++ < 400) tt_dbg("[MOUSE] pad port %lu: +%05X (packet %08X)\n", port, inj, st->dwPacketNumber);
            p->wButtons |= (uint16_t)(inj & 0xFFFF);
            {   /* (the analog buttons: A B X Y Black White LT RT, bits 16..23) */
                int k;
                for (k = 0; k < 8; k++) if (inj & (0x10000u << k)) p->bAnalogButtons[k] = 255;
            }
        }
        /* (the packet number moves with what is added, or the game sees no change) */
        st->dwPacketNumber += s_inj_serial << 20;
    }
    if (port == (G32(0x1CB8B4u) & 3u) && tt_coop_p2_turn()) {   /* co-op: player 2's (3's, 4's) turn of the character select -- his own controller drives it.
         * (2.0.1) the player whose turn it is (s_pk), on his own port -- players 3 and 4 had player 2's (port 1) merged in, so their
         * devices did nothing (a playtest); and his device alone, not player 1's as well (TT_COOP_SELECTMERGE: merged, as before) */
        extern DWORD xbox_InputGetState(DWORD port, void *state);
        XState s2; int k; DWORD other = s_pk == 2 ? (port ? 0 : 1) : (DWORD)(s_pk - 1);
        { static int n; static int lk; if (s_pk != lk && n++ < 12) { lk = s_pk; tt_dbg("[P2SELECT] the menus read port %lu: player %d's turn takes port %lu\n", port, s_pk, other); } }
        if (other != port && xbox_InputGetState(other, &s2) == 0) {
            if (!getenv("TT_COOP_SELECTOWN")) {   /* (2.0.1: merged, as 2.0.0 had it for player 2 -- his pad and player 1's; players 3 and 4 the same, each on his own port.
                                                   * TT_COOP_SELECTOWN: his pad alone) */
                st->Gamepad.wButtons |= s2.Gamepad.wButtons;
                for (k = 0; k < 8; k++) if (s2.Gamepad.bAnalogButtons[k] > st->Gamepad.bAnalogButtons[k]) st->Gamepad.bAnalogButtons[k] = s2.Gamepad.bAnalogButtons[k];
                if (abs(s2.Gamepad.sThumbLX) > abs(st->Gamepad.sThumbLX)) st->Gamepad.sThumbLX = s2.Gamepad.sThumbLX;
                if (abs(s2.Gamepad.sThumbLY) > abs(st->Gamepad.sThumbLY)) st->Gamepad.sThumbLY = s2.Gamepad.sThumbLY;
            } else {
                st->Gamepad = s2.Gamepad;   /* (his pad in place of player 1's; our own presses -- the steps between turns, clicks -- still added) */
                if (inj) { st->Gamepad.wButtons |= (uint16_t)(inj & 0xFFFF); for (k = 0; k < 8; k++) if (inj & (0x10000u << k)) st->Gamepad.bAnalogButtons[k] = 255; }
            }
            st->dwPacketNumber += s2.dwPacketNumber << 8;
        }
    }
    if (port == 0 && getenv("TT_COOP_MAPJUMP") && map_here()) {   /* (test) TT_COOP_MAPJUMP=n: the map's place n chosen 2 s after the map shows */
        static DWORD t0; static int done;
        if (!t0) t0 = GetTickCount();
        if (!done && GetTickCount() - t0 > 2000) { done = 1; map_jump(atoi(getenv("TT_COOP_MAPJUMP"))); tt_dbg("[COOPLOCK] test: map place %d chosen%c", map_cur(), 10); }
    }
    if (port < 4 && beaten_here() && !charsel_here() && s_nls[s_cur ^ 1] == 0) {   /* (co-op: an Already Beaten level can't be started; not while a question's list is up: leaving the map asks to save, and its answers were taken too */
        static DWORD lt;
        if ((st->Gamepad.bAnalogButtons[0] > 30 || (st->Gamepad.wButtons & PAD_START)) && GetTickCount() - lt > 1000) { lt = GetTickCount(); tt_dbg("[COOPLOCK] level %d already beaten: not started\n", (int)G32(0x4AD050u + 8u + 0x10u)); }
        st->Gamepad.bAnalogButtons[0] = 0; st->Gamepad.wButtons &= (uint16_t)~PAD_START;
    }
    {   /* (1.9.8, research) the main menu's state at each A / Start / Enter the game reads there ([MMIN]) */
        static int prev[4]; int dn = st->Gamepad.bAnalogButtons[0] > 30 || (st->Gamepad.wButtons & PAD_START);
        if (port < 4 && dn && !prev[port] && G32(FE_SCREEN) == 4 && getenv("TT_TITLELOG")) { static int n; if (n++ < 40) tt_dbg("[MMIN] thread %lu (in the game's read %d) port %lu buttons %04X A %u | menu state %u item %u next %u diff %u | primary %u covers %d %d coop %d vs %d opening %d msg %d inj %05X\n",
            (unsigned long)GetCurrentThreadId(), tt_in_hle, port, st->Gamepad.wButtons, st->Gamepad.bAnalogButtons[0], G32(MM_OBJ + 0x10), G32(MM_OBJ + 0x14), G32(MM_OBJ + 4), G32(MM_OBJ + 0x18), G32(0x1CB8B4u), tt_coop_cover, s_vs_cover, tt_coop_menu_on, tt_vs_menu_on, s_coop_opening, s_msg_up, s_inj);  { int q; tt_dbg("[MMIN]   pads:"); for (q = 0; q < 4; q++) tt_dbg(" [%d] handle %08X buttons %08X +34 %08X held %08X used %08X", q, G32(0x6B2758u + q * 0x14Cu + 0x144u), G32(0x6B2758u + q * 0x14Cu), G32(0x6B2758u + q * 0x14Cu + 0x34u), G32(0x6B278Cu + q * 0x14Cu), G32(0x6B2784u + q * 0x14Cu)); tt_dbg(" timer %.3f dt %.5f\n", mm_f(MM_OBJ + 0x1FC), mm_f(0x4B8BA0u)); } }
        if (port < 4) prev[port] = dn;
    }
    if (port < 4 && G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 1 && G32(0x1CB8B4u) > 3u && ((st->Gamepad.wButtons & PAD_START) || st->Gamepad.bAnalogButtons[0] > 30)
        && G32(0x6B2758u + (uint32_t)port * 0x14Cu + 0x144u) && !getenv("TT_TITLE_GAMEPICK")) {
        /* (1.9.8) the title ("Press Start"): the controller whose Start (or A, or Enter) came is player 1's, picked here. The game
         * picks it itself (0x000E8740, once a frame, from the pads' copies) -- on a player's PC it never did: Start and Enter
         * reached the game for a whole minute, the port stayed unpicked (0xFFFFFFFF) and the title never answered (a playtest
         * log, [MMIN]). With the port picked, the game's own check of it (0x000E8960) takes this same press */
        G32(0x1CB8B4u) = (uint32_t)port; tt_dbg("[MENU] title: player 1's controller is port %lu\n", port);
    }
    online_pad(port, st);
    side_pad(port, st);   /* (2.0.4) */
    if (tt_mm_input(port, st->Gamepad.bAnalogButtons[0] > 30, (st->Gamepad.wButtons & PAD_START) != 0)) {
        st->Gamepad.bAnalogButtons[0] = 0;
        st->Gamepad.wButtons &= (uint16_t)~PAD_START;
    }
    {   /* co-op: the upgrade shop (screen 10) without its Replay (no way back there, the two players' screens follow
         * each other): the leaf and its word aren't drawn (tt_menu_el), and left is held back only where it goes to
         * Replay: from the upgrade list (0x4AD050 + 0xA008 = 1) and from Continue (+ 0xA00C = 1; 2 is Replay). On the
         * level tabs above the list (both 0; + 0xA004 the page) left pages back (left did nothing in the shops before). Observed
         * with TT_COOP_SHOPLOG (the words at each press) and frames */
        extern int tt_coop_post_on(void);
        int left = (st->Gamepad.wButtons & PAD_LEFT) || st->Gamepad.sThumbLX < -8000;
        if (G32(FE_SCREEN) == 10 && getenv("TT_COOP_SHOPLOG") && (st->Gamepad.wButtons & (PAD_LEFT | PAD_RIGHT | PAD_UP | PAD_DOWN))) {   /* (research) the shop's focus words at each press */
            static uint32_t lt; if (GetTickCount() - lt > 400u) { uint32_t k; lt = GetTickCount(); tt_dbg("[SHOPLOG] %s:", st->Gamepad.wButtons & PAD_LEFT ? "left" : st->Gamepad.wButtons & PAD_RIGHT ? "right" : st->Gamepad.wButtons & PAD_UP ? "up" : "down");
                for (k = 0x9FF8u; k <= 0xA018u; k += 4) tt_dbg(" +%X %X", k, G32(0x4AD050u + k)); tt_dbg("\n"); } }
        if (getenv("TT_COOP_SHOPLEFTALL")) left = 0;   /* (research: every left let through) */
        if (G32(FE_SCREEN) == 10 && tt_coop_post_on() && left) {
            int to_replay = G32(0x4AD050u + 0xA008u) != 0 || G32(0x4AD050u + 0xA00Cu) == 1;
            static uint32_t lt; if (GetTickCount() - lt > 400u) { lt = GetTickCount(); tt_dbg("[SHOPLEFT] left in the shop: list focus %u, leaf focus %u, page %u: %s\n", G32(0x4AD050u + 0xA008u), G32(0x4AD050u + 0xA00Cu), G32(0x4AD050u + 0xA004u), to_replay ? "held back (it goes to Replay)" : "let through (the level tabs)"); }
            if (to_replay) { st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (st->Gamepad.sThumbLX < -8000) st->Gamepad.sThumbLX = 0; }
        }
        {   /* player 2's stats screen: only Continue and the hidden Replay, so left (to Replay) held back */
            extern int tt_coop_post_ph;
            if (G32(FE_SCREEN) == 9 && tt_coop_post_on() && tt_coop_post_ph == 1 && left) {
                static uint32_t lt; if (GetTickCount() - lt > 400u) { lt = GetTickCount(); tt_dbg("[SHOPLEFT] left on player 2's stats screen: held back (it goes to Replay)\n"); }
                st->Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (st->Gamepad.sThumbLX < -8000) st->Gamepad.sThumbLX = 0; }
        }
    }
    {   /* the co-op pages (options.c tt_opt_coop_page): every controller drives them, merged into the one the menus read (player 1's,
         * port 0 before one is chosen) as player 2's is on his character select -- with two players the keyboard is on player 2's
         * port too (a playtest: "every available input device can interact with the coop menu and coop options") */
        extern int tt_opt_coop_page(void); extern DWORD xbox_InputGetState(DWORD port, void *state);
        uint32_t prim = G32(0x1CB8B4u);
        extern volatile int xbox_input_two_players; uint32_t fe = G32(FE_SCREEN);
        /* (and every other front-end screen while co-op splits the devices: the one controller went to player 2, and the load
         * screen and the main menu then heard only player 1's keyboard -- a playtest: "p2 lose input as soon as he leaves coop
         * menu"; not in play, 6 / 8, nor on the stats and shops, 9 / 10, which are each player's in turn) */
        {   /* (who pressed B on a menu, and whether the menus heard it: a playtest, "sometimes" no way back on a menu screen) */
            static int was[4]; uint32_t pl = G32(0x4AD054u); int paused0 = (fe == 6 || fe == 8) && pl >= 0x10000u && pl < 0x04000000u && (G32(pl + 0x4DDCu) & 0xFFu) != 0; { extern int coop_is_gameover(void); if ((fe == 6 || fe == 8) && coop_is_gameover()) paused0 = 2; }
            if (xbox_input_two_players && port == (prim < 4u ? prim : 0u) && ((fe != 6 && fe != 8) || paused0)) { unsigned long q; for (q = 0; q < 4; q++) { XState s3; int down;
                s_pad_merging = 1; down = xbox_InputGetState((DWORD)q, &s3) == 0 && s3.Gamepad.bAnalogButtons[1] > 30; s_pad_merging = 0;
                if (down && !was[q]) { static int n; if (n++ < 200) tt_dbg("[MENUBACK] screen %u paused %d: B on port %lu; the menus read port %lu%s\n", fe, paused0, q, port, q == port || paused0 || (fe != 9 && fe != 10) ? "" : " (not heard: this screen hears one pad)"); }
                was[q] = down; } } }
        /* (the pause menu too, screen 6 or 8 with the pause list up: only the pad on player 1's port could leave it) */
        {   uint32_t pl2 = G32(0x4AD054u); int paused = (fe == 6 || fe == 8) && pl2 >= 0x10000u && pl2 < 0x04000000u && (G32(pl2 + 0x4DDCu) & 0xFFu) != 0 && !getenv("TT_COOP_PAUSEONEPAD");
        {   extern int coop_is_gameover(void); if ((fe == 6 || fe == 8) && coop_is_gameover() && !getenv("TT_COOP_PAUSEONEPAD")) paused = 1; }   /* (the game over menu, Replay / Exit: the screen stays 6, no pause flag; only player 1's pad could answer it: a playtest) */
        /* (the shop opened from the pause, either player's page: not a turn after a level, so every pad, as the pause; a playtest. Player 2's Start in play pauses
         * as player 1's: only that button, not in a cutscene, where it would skip the scene) */
        static uint32_t befshop; extern int tt_vs_on(void); extern int tt_in_scene(void);
        int two = xbox_input_two_players || getenv("TT_COOP_TESTPAD") != NULL, pshop, p2start;
        if (fe != 10) befshop = fe;
        { extern int tt_coop_post_ph; extern int tt_coop_post_on(void); pshop = (fe == 10 && (befshop == 6 || befshop == 8 || (tt_coop_post_on() && tt_coop_post_ph == 3))) || (fe == 9 && tt_coop_post_on() && tt_coop_post_ph == 1); }   /* (and player 2's stats and shop after a level: his turn, his pad too, a playtest) */
        p2start = two && (fe == 6 || fe == 8) && !paused && !tt_vs_on() && !tt_in_scene() && !tt_opt_coop_page();
        /* (2.1) the menus, the pause, the game over and the Co-op pages: player 1's controller only (a playtest: "only player 1 can control the menus") --
         * the others' still on their character select (its own merge, above), their stats and shop after a level (pshop: Continue), and Start to pause */
        if ((((tt_opt_coop_page() || (two && ((fe != 6 && fe != 8 && fe != 9 && fe != 10) || paused))) && menus_all()) || (two && pshop) || p2start) && port == (prim < 4u ? prim : 0u) && !getenv("TT_COOP_PAGEONEPAD")) {
            unsigned long q; int k, got;
            for (q = 0; q < 4; q++) { XState s2;
                if (q == port) continue;
                if (getenv("TT_COOP_TESTPAD")) { got = q == 1 && coop_test_pad(&s2); }
                else { s_pad_merging = 1; got = xbox_InputGetState((DWORD)q, &s2) == 0; s_pad_merging = 0; }   /* (raw: this filter would run for that port too,
                                                                                                         * and its idle read took the place of player 1's press -- a bot run) */
                if (!got) continue;
                if (pshop && befshop != 6 && befshop != 8 && (fe == 9 || G32(0x4AD050u + 0xA008u) != 0 || G32(0x4AD050u + 0xA00Cu) == 1)) { s2.Gamepad.wButtons &= (uint16_t)~PAD_LEFT; if (s2.Gamepad.sThumbLX < -8000) s2.Gamepad.sThumbLX = 0; }   /* (his left to the hidden Replay held back too: the check above came before this merge) */
                if (p2start) { if (s2.Gamepad.wButtons & PAD_START) { static uint32_t lt; st->Gamepad.wButtons |= PAD_START; st->dwPacketNumber += s2.dwPacketNumber << (8 + 4 * q); if (GetTickCount() - lt > 1000u) { lt = GetTickCount(); tt_dbg("[MENUMERGE] port %lu's Start pauses the game\n", q); } } continue; }
                if (s2.Gamepad.wButtons && !tt_opt_coop_page()) { static uint32_t lt; if (GetTickCount() - lt > 2000u) { lt = GetTickCount();
                    tt_dbg("[MENUMERGE] screen %u: port %lu's buttons %04X go to the menus (player 1 on port %lu)\n", fe, q, s2.Gamepad.wButtons, port); } }
                st->Gamepad.wButtons |= s2.Gamepad.wButtons;
                for (k = 0; k < 8; k++) if (s2.Gamepad.bAnalogButtons[k] > st->Gamepad.bAnalogButtons[k]) st->Gamepad.bAnalogButtons[k] = s2.Gamepad.bAnalogButtons[k];
                if (abs(s2.Gamepad.sThumbLX) > abs(st->Gamepad.sThumbLX)) st->Gamepad.sThumbLX = s2.Gamepad.sThumbLX;
                if (abs(s2.Gamepad.sThumbLY) > abs(st->Gamepad.sThumbLY)) st->Gamepad.sThumbLY = s2.Gamepad.sThumbLY;
                st->dwPacketNumber += s2.dwPacketNumber << (8 + 4 * q);
            }
        } }
    }
    coop_pause_p2upg_pad(port, st);   /* (after the merge: every pad's A) */
    {   /* the Options pages of ours (options.c) */
        extern void tt_opt_filter(unsigned long port, XState *st); extern void tt_roster_filter(unsigned long port, XState *st);
        tt_opt_filter(port, st);
        tt_roster_filter(port, st);   /* (the character grid) */
    }
    { extern void tt_hero_size_filter(unsigned long port,void *state);
      tt_hero_size_filter(port,st); }
}


/* a direction towards (tx, ty) from the chosen item s */
static uint32_t dir_to(const Item *s, float tx, float ty)
{
    float dy = ty - icy(s), dx = tx - icx(s);
    if (fabsf(dy) > s->h * 0.5f) return dy > 0 ? PAD_DOWN : PAD_UP;
    return dx > 0 ? PAD_RIGHT : PAD_LEFT;
}

/* the chosen item of the list that (x, y) points at, or of the busiest list */
static int find_sel(void)
{
    int k, best = -1, bn = 0;
    for (k = 0; k < s_ng; k++) if (s_g[k].sel >= 0 && s_g[k].n > bn) { bn = s_g[k].n; best = s_g[k].sel; }
    return best;
}
static int item_index(uint32_t a) { int i; for (i = 0; i < s_nit; i++) if (s_it[i].a == a) return i; return -1; }

/* a list across (all its items level: Easy / Normal / Expert) */
static int group_flat(const Group *g)
{
    int j;
    for (j = 1; j < g->n; j++) if (s_it[g->m[j]].y != s_it[g->m[0]].y) return 0;
    return 1;
}
/* what is under (x, y): a list's item (*row = 0), or a list's row whose item
 * is to the left (*row = 1: a setting's values or slider); -1 nothing */
static int target_at(float x, float y, int *row)
{
    int k, j, best = -1;
    *row = 0;
    for (k = 0; k < s_ng; k++) {
        if (s_g[k].sel < 0) continue;
        for (j = 0; j < s_g[k].n; j++) {
            Item *t = &s_it[s_g[k].m[j]];
            int side = G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0 && ((s_sv_el && t->a == s_sv_el && mm_sv_on()) || (s_cq_el && t->a == s_cq_el && mm_cq_on()));   /* (2.0.4) the right-hand column: always the pointer's, not only once the pad has chosen it (a playtest) */
            if (hit(t, x, y) && (side || was_sel(t->a) || group_flat(&s_g[k]) || t->x == s_it[s_g[k].sel].x)) return s_g[k].m[j];
        }
    }
    /* a row: the item that has been chosen, level with the pointer, left of it */
    for (k = 0; k < s_ng; k++) {
        float bd = 1e9f;
        if (s_g[k].sel < 0) continue;
        for (j = 0; j < s_g[k].n; j++) {
            Item *t = &s_it[s_g[k].m[j]];
            Item *sl = &s_it[s_g[k].sel];
            if (t->x != sl->x) continue;                      /* the column of the chosen one */
            if (fabsf(y - icy(t)) <= t->h * 0.5f + 4 && x >= t->x && x - t->x < bd) { bd = x - t->x; best = s_g[k].m[j]; }
        }
        if (best >= 0) { *row = 1; return best; }
    }
    return -1;
}

/* a setting's row: its values (text in the row, right of the name) and which is set */
static int row_values(const Item *lab, int *vals, int maxv, int *cur)
{
    int i, n = 0, k;
    *cur = -1;
    for (i = 0; i < s_nit && n < maxv; i++) {
        Item *t = &s_it[i];
        if (!t->text || !t->on || t == lab || t->x <= lab->x + 40 || fabsf(icy(t) - icy(lab)) > 6) continue;
        vals[n++] = i;
    }
    /* the set one: a marker drawn over it */
    for (k = 0; k < n; k++) {
        Item *v = &s_it[vals[k]];
        for (i = 0; i < s_nit; i++) {
            Item *m = &s_it[i];
            if (m->text || !m->on || m->w > 96 || m->w < 16 || fabsf(icy(m) - icy(v)) > 20) continue;
            if (icx(m) >= v->x && icx(m) < v->x + v->w) { *cur = k; break; }
        }
        if (*cur >= 0) break;
    }
    return n;
}
/* a slider's knob in the row: (x of its middle, or -1) */
static float row_knob(const Item *lab, float *bar0, float *bar1)
{
    int i;
    float kx = -1;
    *bar0 = *bar1 = -1;
    for (i = 0; i < s_nit; i++) {
        Item *t = &s_it[i];
        if (t->text || !t->on || fabsf(icy(t) - icy(lab)) > 24) continue;
        if (t->w >= 200 && t->w < 640) { *bar0 = (float)t->x; *bar1 = (float)(t->x + t->w); }
        else if (t->w >= 16 && t->w <= 96 && t->x > lab->x + 100 && kx < 0) kx = icx(t);
    }
    return *bar0 >= 0 ? kx : -1;
}

/* a picture's descriptor address that can be one (in the game's memory) */
static int tex_ok(uint32_t t) { return (t >= 0x80010000u && t < 0x88000000u - 0x40u) || (t >= 0x10000u && t < 0x04000000u - 0x40u); }
/* ---- the leaves at the bottom corners: Back (left) and Continue (right) ---- */
#define LEAF_DIM 0xFF678192u
#define LEAF_LIT 0xFF4DDAF4u   /* (the game's own lit colour: 0xAABBGGRR, gold) */
static Item *leaf_label(int which)
{
    int i;
    for (i = 0; i < s_nit; i++) {
        Item *t = &s_it[i];
        if (t->text && t->on && t->w == 100 && t->h == 25 && t->y == 419 && t->x == (which ? 515 : 11)
            && t->txt >= 0x10000u && G16(t->txt) != 0) return t;
    }
    return NULL;
}
static Item *leaf_icon(int which)
{
    int i;
    for (i = 0; i < s_nit; i++) {
        Item *t = &s_it[i];
        if (!t->text && t->on && t->w == 96 && t->h == 75 && t->y == 373 && t->x == (which ? 484 : 42)) return t;
    }
    return NULL;
}
/* the leaf at (x, y): the leaf picture itself (not its whole square) or its word */
static int leaf_at(float x, float y)
{
    int w;
    for (w = 0; w < 2; w++) {
        Item *lb = leaf_label(w), *ic = leaf_icon(w);
        if (!lb) continue;
        if (hit(lb, x, y)) return w;
        if (ic) {
            float ix = pointer_x_for(ic->x + ic->w * 0.5f, ic->y + ic->h * 0.5f);
            if (ix >= ic->x + 14 && ix < ic->x + ic->w - 14 && y >= ic->y + 10 && y < ic->y + ic->h - 4) return w;
        }
    }
    return -1;
}
static int leaf_focused(int w) { Item *lb = leaf_label(w); return lb && lb->col != LEAF_DIM; }

/* ---- the upgrade screens' level leaves at the top, and the mark on the chosen one ---- */
static int upg_tabs(Item **tabs, int max)
{
    int i, n = 0;
    for (i = 0; i < s_nit && n < max; i++) {
        Item *t = &s_it[i];
        if (!t->text && t->on && t->w == 128 && t->h == 64 && t->y == 90) tabs[n++] = t;
    }
    return n;
}
static Item *upg_mark(void)
{
    int i;
    for (i = 0; i < s_nit; i++) {
        Item *t = &s_it[i];
        if (!t->text && t->w == 128 && t->h == 64 && t->y == 95) return t;
    }
    return NULL;
}
static int tab_cur(Item **tabs, int n, const Item *mk)
{
    int i, best = -1, bd = 1 << 30;
    if ((!mk || !mk->on) && n >= 2) {
        /* (the upgrades after a level: no marker, and the chosen leaf's glow
         * is not one of the pictures -- the game's own index of the chosen
         * leaf, 0 the leftmost, 0x4B7054) */
        int want = (int)G32(0x4B7054u);
        if (want >= 0 && want < n) {
            for (i = 0; i < n; i++) {
                int rank = 0, j;
                for (j = 0; j < n; j++) if (tabs[j]->x < tabs[i]->x) rank++;
                if (rank == want) return i;
            }
        }
    }
    if ((!mk || !mk->on) && n >= 3) {
        /* (the upgrades after a level: no marker; the chosen leaf has a
         * picture of its own, apart from the others' run of pictures) */
        int odd = -1, nodd = 0, j;
        for (i = 0; i < n; i++) {
            uint32_t ti = G32(tabs[i]->a + 0xB8);
            int nclose = 0;
            for (j = 0; j < n; j++) if (j != i) { uint32_t tj = G32(tabs[j]->a + 0xB8); if (ti - tj + 0x100u <= 0x200u) nclose++; }
            if (!nclose) { odd = i; nodd++; }
        }
        return nodd == 1 ? odd : -1;
    }
    if (!mk || !mk->on) return -1;
    for (i = 0; i < n; i++) { int d = abs(tabs[i]->x - (mk->x + 19)); if (d < bd) { bd = d; best = i; } }
    return best;
}

/* testing: TT_MOUSE_SCRIPT=file, lines "ms x y buttons" -- the mouse at
 * (x, y) of the 640x480 picture with those buttons (1 left, 2 right; 8 / 16
 * a wheel notch down / up), ms
 * after the main menu first shows; replaces the real mouse */
static void mouse_script(int *inside, float *mx, float *my, int *btn)
{
    static int loaded, n, at;
    static struct { unsigned t; float x, y; int b; } ev[256];
    static DWORD t0;
    float m[5];
    if (!loaded) {
        const char *f = getenv("TT_MOUSE_SCRIPT");
        FILE *fp = f ? fopen(f, "r") : NULL;
        loaded = 1;
        if (fp) {
            char line[128];
            while (n < 256 && fgets(line, sizeof line, fp))
                if (sscanf(line, "%u %f %f %d", &ev[n].t, &ev[n].x, &ev[n].y, &ev[n].b) == 4) n++;
            fclose(fp);
        }
    }
    if (!n) return;
    if (!t0) { if ((G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0 && s_nel[s_cur ^ 1] >= 10)
                   || (getenv("TT_MOUSE_PLAY") && (int)G32(FE_SCREEN) == atoi(getenv("TT_MOUSE_PLAY")))) t0 = GetTickCount();   /* (or that front-end screen) */ else { *inside = 0; *btn = 0; return; } }
    while (at < n && GetTickCount() - t0 >= ev[at].t) {
        if ((ev[at].b & 1) && !(at > 0 && (ev[at - 1].b & 1))) xbox_fb_clicks[0]++;
        if ((ev[at].b & 2) && !(at > 0 && (ev[at - 1].b & 2))) xbox_fb_clicks[1]++;
        {   /* (8: a wheel notch down, 16: up) */
            extern volatile LONG xbox_fb_wheel;
            if (ev[at].b & 8) xbox_fb_wheel--;
            if (ev[at].b & 16) xbox_fb_wheel++;
        }
        tt_dbg("[MOUSE] script %u ms: %.0f,%.0f buttons %d\n", ev[at].t, ev[at].x, ev[at].y, ev[at].b);
        at++;
    }
    if (!at) { *inside = 0; *btn = 0; return; }
    xbox_PresentMap(m);
    *mx = m[0] + ev[at - 1].x / 640.0f * m[2];
    *my = m[1] + ev[at - 1].y / 480.0f * m[3];
    *btn = ev[at - 1].b & 3;
    *inside = 1;
}

/* a frame of the pointer (the game thread, at the frame's end) */
static void pointer_frame(void)
{
    static int inited, was_down, was_rdown, lclk, lrclk, rel_on;
    static float vfx = 320, vfy = 240;
    int held, clk, rclk, want_rel = 0, script = getenv("TT_MOUSE_SCRIPT") != NULL;
    static float lmx = -1, lmy = -1;
    float mx, my, m[5];
    int inside, btn, down, rdown, moved = 0, scr = (int)G32(FE_SCREEN), menu, front = xbox_InputGameInFront() || script;   /* (a test's mouse needs no window in front) */
    if (!inited) {
        inited = 1;
        cursor_art();
        s_prev_ovl = xbox_overlay_cb;
        xbox_overlay_cb = ptr_overlay;
    }
    if (xbox_overlay_cb != ptr_overlay) { s_prev_ovl = xbox_overlay_cb; xbox_overlay_cb = ptr_overlay; }
    snapshot();
    groups();
    msg_scan();
    xbox_PresentMap(m);
    {   /* the F10 settings open: the system's pointer for it (even in full screen), nothing of ours */
        extern int xbox_GfxMenuIsOpen(void);
        if (xbox_GfxMenuIsOpen()) {
            s_draw = 0; s_active = 0; xbox_mouse_buttons_taken = 0; s_aim_on = 0;
            xbox_fb_hide_cursor = -1;
            if (s_phase) { s_inj = 0; s_inj_serial++; s_phase = 0; }
            go_clear(); s_tint_el = 0; s_tint2_el = 0;
            if (rel_on) { xbox_FramebufferMouseRelease(); rel_on = 0; }
            s_seen_clicks[0] = xbox_fb_clicks[0]; s_seen_clicks[1] = xbox_fb_clicks[1];
            return;
        }
    }
    /* a menu: the front end (not play, not a film or loading), or a list in play (the pause screens) */
    menu = scr != 6 && scr != 8 && !xbox_MoviePlaying();
    /* (1.8.2) the title and the main menu play a film behind them: still a
     * menu when it shows something to choose (it was not, and a click went
     * to the game as A -- the item chosen was pressed) */
    if (!menu && scr != 6 && scr != 8 && (find_sel() >= 0 || s_nls[s_cur ^ 1] > 0 || leaf_label(0) || leaf_label(1))) menu = 1;
    if (!menu && scr == 6 && !xbox_MoviePlaying() && (find_sel() >= 0 || s_nls[s_cur ^ 1] > 0)) menu = 1;
    { extern int tt_vs_end_live(void); if (!menu && scr == 6 && !xbox_MoviePlaying() && tt_vs_end_live()) menu = 1; }   /* (B10b: the results' buttons, the pointer shown) */
    if (xbox_GfxGet(GFX_MOUSE) != 0 || !front) menu = 0;
    if (s_cheat_t && GetTickCount() - s_cheat_t < 250u && scr == 6) menu = 0;   /* (2.0.3) a cheat being put in (the pause, both triggers held): the
        * mouse buttons are the game's (their bound buttons), not the pointer's click and back -- a right button bound to Y went back */

    /* aiming with the mouse in play: while the ranged button is held the
     * mouse's movement is a stick, kept where the mouse has pushed it */
    {
        static float ax, ay;
        int lt = s_lt_tick && (int)(GetTickCount() - s_lt_tick) < 150;   /* (signed: the stamp is the tick | 1) */
        int aim = !menu && front && scr == 6 && !xbox_MoviePlaying() && lt && xbox_GfxGet(GFX_MOUSE_AIM) == 0;
        if (aim) {
            int dx, dy, w, h;
            want_rel = 1;
            int got = 0;
            if (script) {   /* (testing: the script's moves as the mouse's, in pixels of a 1280x960 window) */
                static float sx = -1, sy = -1;
                float fx, fy;
                int in = 0, b2 = 0;
                mouse_script(&in, &fx, &fy, &b2);
                dx = dy = 0;
                if (in && m[2] > 0.01f) {
                    float px = (fx - m[0]) / m[2] * 1280.0f, py = (fy - m[1]) / m[3] * 960.0f;
                    if (sx >= 0) { dx = (int)(px - sx); dy = (int)(py - sy); }
                    sx = px; sy = py;
                }
                got = 1; w = 1280; h = 960;
            } else got = xbox_FramebufferMouseDelta(&dx, &dy, &w, &h);
            if (got && (dx || dy)) {
                float k = mouse_sens() / 160.0f, l;
                int inv = xbox_GfxGet(GFX_MOUSE_INVERT);
                if (!rel_on && !script) dx = dy = 0;   /* (the first look only puts the pointer in the middle) */
                if (mouse_log()) tt_dbg("[MOUSE] aim %+d %+d -> stick %.2f %.2f\n", dx, dy, ax + dx * k, ay + dy * k);
                if (inv == 2 || inv == 3) dx = -dx;
                if (inv == 1 || inv == 3) dy = -dy;
                ax += dx * k; ay += dy * k;
                l = sqrtf(ax * ax + ay * ay);
                if (l > 1.0f) { ax /= l; ay /= l; }
                if (dx || dy) s_aim_on = 1;
            }
        } else { ax = ay = 0; s_aim_on = 0; }
        s_aim_x = ax; s_aim_y = ay;
        {   /* (1.9.1) mouse steering: the mouse pushes a stick, as aiming does
             * (a stick that stays where it was pushed), used while forward
             * is held (pad_filter); it starts pointing ahead */
            extern volatile int tt_steer_active;
            int steer = !aim && !menu && front && scr == 6 && !xbox_MoviePlaying() && xbox_GfxGet(GFX_MOUSE_STEER) == 1;
            int fwd = s_fwd_tick && (int)(GetTickCount() - s_fwd_tick) < 150;
            if (steer) {
                int dx = 0, dy = 0, w = 0, h = 0, got;
                want_rel = 1;
                got = script ? 0 : xbox_FramebufferMouseDelta(&dx, &dy, &w, &h);
                if (getenv("TT_STEERTEST")) {   /* (testing: "dx,dy" -- the mouse moved so much every frame) */
                    float a = 0, b = 0;
                    sscanf(getenv("TT_STEERTEST"), "%f,%f", &a, &b);
                    got = 1; dx = (int)a; dy = (int)b;
                }
                if (got && (dx || dy) && fwd && (rel_on || script || getenv("TT_STEERTEST"))) {
                    float k = mouse_sens() / 160.0f, x = s_steer_rx, y = s_steer_ry, l;
                    int inv = xbox_GfxGet(GFX_MOUSE_INVERT);
                    if (inv == 2 || inv == 3) dx = -dx;
                    if (inv == 1 || inv == 3) dy = -dy;
                    x += dx * k; y += dy * k;
                    l = sqrtf(x * x + y * y);
                    if (l > 1.0f) { x /= l; y /= l; }
                    s_steer_rx = x; s_steer_ry = y;
                    if (!getenv("TT_STEER_DIR")) { s_steer_x = x; s_steer_y = y; }   /* (2.0.3, later: back as it was -- the mouse's push the stick, a playtest asked for it back; TT_STEER_DIR: the direction only, the 2.0.3 take) */
                    else if (l > 0.05f) { s_steer_x = x / l; s_steer_y = y / l; }   /* (2.0.3) a direction only, always a full push (W's own
                        * push scales it): kept where the mouse pushed it, the vector could come back near the middle -- W then moved him
                        * barely or not at all, walking in place, his attacks still his (a playtest's Troll Battle, the log's stick 0 with W
                        * held). Near the middle the last direction is kept. TT_STEER_OLD: as before */
                    if (mouse_log()) tt_dbg("[MOUSE] steer %+d %+d -> stick %.2f %.2f\n", dx, dy, x, y);
                }
            }
            if (!steer) { s_steer_x = s_steer_rx = 0; s_steer_y = s_steer_ry = -1.0f; }   /* (next time: ahead) */
            tt_steer_active = 0;   /* (the 1.8.2 turning in place: heroes.c, no longer) */
            s_steer_on = steer;
        }
    }

    s_active = menu;
    if (getenv("TT_MMSEL")) {   /* (research) the menus' chosen item as it changes, with the screen object's words */
        static uint32_t la, lv; int sl = find_sel(); uint32_t a = sl >= 0 ? s_it[sl].a : 0, so = scr == 4 ? MM_OBJ : scr == 3 ? 0x4B04B8u : 0, v = so ? G32(so + 0x14) : 0;
        if (a != la || v != lv) { int k; la = a; lv = v; tt_dbg("[MMSEL] screen %u sel %08X at %d,%d (%d x %d)", scr, a, sl >= 0 ? s_it[sl].x : -1, sl >= 0 ? s_it[sl].y : -1, sl >= 0 ? s_it[sl].w : 0, sl >= 0 ? s_it[sl].h : 0);
            if (so) for (k = 0; k < 0x40; k += 4) tt_dbg(" %X", G32(so + k)); tt_dbg("\n"); }
    }
    /* the pointer's mouse buttons: the left always (a click); the right
     * (back), but on the mission select and the character select -- whose
     * prompts name the keys (Help, Options) -- a right button bound to an
     * action is that action; the others keep their bindings */
    /* (1.8.2) and in the whole front end -- films, the title, loading, a
     * menu over a film -- the buttons are the pointer's only: a click that
     * skipped a film reached the title as A (Start), and the left button
     * pressed the menu's chosen item as the game's A while a film was
     * counted as playing */
    xbox_mouse_buttons_taken = menu || (scr != 6 && xbox_GfxGet(GFX_MOUSE) == 0 && front) ? 2 | 4 : 0;
    {   /* from the start: the pointer over the films and screens before the first level too */
        static int played;
        if (scr == 6 && !xbox_MoviePlaying()) played = 1;
        if (!menu && !played && front && xbox_GfxGet(GFX_MOUSE) == 0) {
            float bx, by;
            int bin = xbox_FramebufferMouse(&bx, &by);
            s_draw = bin && s_shown && m[2] > 0.01f && m[3] > 0.01f;
            if (s_draw) {
                s_fx = (bx - m[0]) / m[2] * 640.0f; s_fy = (by - m[1]) / m[3] * 480.0f;
                s_draw_x = s_fx; s_draw_y = s_fy; s_draw_k = 1.0f;
            }
            xbox_fb_hide_cursor = front;
            xbox_mouse_buttons_taken = scr != 6 ? 2 | 4 : 0; s_active = 0;
            {   /* a left click on a film before the title has shown: skipped */
                static int title_seen;
                int clicked = xbox_fb_clicks[0] != s_seen_clicks[0] || (getenv("TT_FILMCLICK") && xbox_MoviePlaying() && GetTickCount() % 4000 < 20);
                if (scr == 4) title_seen = 1;
                if (clicked && !title_seen && scr == 8 && xbox_MoviePlaying() && (bin || getenv("TT_FILMCLICK"))) film_skip();   /* (the intro films only: not the title's) */
            }
            if (s_phase) { s_inj = 0; s_inj_serial++; s_phase = 0; }
            go_clear(); was_down = was_rdown = 0; lclk = lrclk = 0;
            s_seen_clicks[0] = xbox_fb_clicks[0]; s_seen_clicks[1] = xbox_fb_clicks[1];
            if (!want_rel && rel_on) xbox_FramebufferMouseRelease();
            rel_on = want_rel;
            return;
        }
    }
    if (!menu) {
        s_draw = 0;
        xbox_fb_hide_cursor = front;     /* (in play the system's pointer is not shown either) */
        if (s_phase) { s_inj = 0; s_inj_serial++; s_phase = 0; }
        go_clear(); was_down = was_rdown = 0; lclk = lrclk = 0;
        s_seen_clicks[0] = xbox_fb_clicks[0]; s_seen_clicks[1] = xbox_fb_clicks[1];
        s_tint_el = 0; s_tint2_el = 0;
        if (!want_rel && rel_on) xbox_FramebufferMouseRelease();
        rel_on = want_rel;
        return;
    }
    inside = xbox_FramebufferMouse(&mx, &my);
    btn = xbox_InputMouseButtons();
    mouse_script(&inside, &mx, &my, &btn);
    if (!script && xbox_GfxGet(GFX_MOUSE_SENS) != 2 && m[2] > 0.01f && m[3] > 0.01f) {
        /* a speed of its own: the pointer moves by the mouse's movement, scaled */
        int dx, dy, w, h;
        if (!rel_on) {   /* from where the mouse is */
            vfx = inside ? (mx - m[0]) / m[2] * 640.0f : 320.0f;
            vfy = inside ? (my - m[1]) / m[3] * 480.0f : 240.0f;
        }
        want_rel = 1;
        if (xbox_FramebufferMouseDelta(&dx, &dy, &w, &h) && w > 0 && h > 0 && rel_on) {
            float sc = mouse_sens();
            vfx += dx * 640.0f / (m[2] * w) * sc;
            vfy += dy * 480.0f / (m[3] * h) * sc;
        }
        /* (kept to the picture, or to the window where the picture is wider) */
        {
            float x0 = -m[0] / m[2] * 640.0f, x1 = (1.0f - m[0]) / m[2] * 640.0f;
            float y0 = -m[1] / m[3] * 480.0f, y1 = (1.0f - m[1]) / m[3] * 480.0f;
            if (x0 < 0) x0 = 0;
            if (x1 > 639) x1 = 639;
            if (y0 < 0) y0 = 0;
            if (y1 > 479) y1 = 479;
            if (vfx < x0) vfx = x0;
            if (vfx > x1) vfx = x1;
            if (vfy < y0) vfy = y0;
            if (vfy > y1) vfy = y1;
        }
        mx = m[0] + vfx / 640.0f * m[2];
        my = m[1] + vfy / 480.0f * m[3];
        inside = 1;
    }
    if (!want_rel && rel_on) xbox_FramebufferMouseRelease();
    rel_on = want_rel;
    down = (btn & 1) != 0; rdown = (btn & 2) != 0;
    if (inside && (lmx < 0 || fabsf(mx - lmx) > 0.002f || fabsf(my - lmy) > 0.002f)) moved = 1;
    { static int left_on; if (s_on_sel) left_on = 6; else if (left_on > 0) { left_on--; if (inside) moved = 1; } }   /* (2.1: off Online, a few frames of the list seeing the pointer again: the game shows its chosen item again only a frame later) */
    if (inside) { lmx = mx; lmy = my; }
    if (m[2] > 0.01f && m[3] > 0.01f) {
        s_fx = (mx - m[0]) / m[2] * 640.0f; s_fy = (my - m[1]) / m[3] * 480.0f;
        s_k = m[4] > 0.5f ? m[4] : 1.0f;
        s_gx = 320.0f + (s_fx - 320.0f) * s_k; s_gy = s_fy;
        s_px_frame = s_fx;
    }
    if (s_pad_used) { s_pad_used = 0; if (!s_phase) { s_shown = 0; if (!moved) go_clear(); } }
    if (moved || (down && !was_down) || (rdown && !was_rdown)) s_shown = 1;
    /* clicks are kept until the presses before them are done */
    {   /* (counted by the window, so a click quicker than a frame counts too) */
        int32_t *seen = s_seen_clicks, c0 = xbox_fb_clicks[0], c1 = xbox_fb_clicks[1];
        if (c0 != seen[0] && inside) lclk = 1;
        if (c1 != seen[1] && inside) lrclk = 1;
        if (c0 != seen[0] || c1 != seen[1]) s_shown = 1;
        seen[0] = c0; seen[1] = c1;
    }
    held = down && was_down;
    was_down = down; was_rdown = rdown;
    s_draw = s_shown && inside;
    s_draw_x = s_gx; s_draw_y = s_gy; s_draw_k = s_k;
    xbox_fb_hide_cursor = 1;

    /* a leaf under the pointer lights up as the game lights the chosen one:
     * its word gold, its leaf the lit picture (the game's: the dim one's
     * next, 0x20 on, unless the game has been seen lighting it) */
    {
        static uint32_t seen_dim[2], seen_lit[2], seen_scr = ~0u;
        int lf = s_shown && inside ? leaf_at(s_gx, s_gy) : -1, w;
        Item *lb = lf >= 0 ? leaf_label(lf) : NULL, *ic = lf >= 0 ? leaf_icon(lf) : NULL;
        if (seen_scr != G32(FE_SCREEN)) {   /* a new screen: its pictures are its own */
            seen_scr = G32(FE_SCREEN);
            seen_dim[0] = seen_dim[1] = seen_lit[0] = seen_lit[1] = 0;
        }
        for (w = 0; w < 2; w++) {
            Item *l2 = leaf_label(w), *i2 = leaf_icon(w);
            uint32_t tex = i2 ? G32(i2->a + 0xB8) : 0;
            if (!l2 || !tex || !tex_ok(tex)) continue;
            if (l2->col == LEAF_DIM) { if (seen_dim[w] != tex) seen_lit[w] = 0; seen_dim[w] = tex; }   /* (a new dim one: the lit one is to be seen again) */
            else seen_lit[w] = tex;
        }
        s_tint_col = LEAF_LIT;
        s_tint_el = lb && lb->col == LEAF_DIM ? lb->a : 0;
        s_tint2_el = 0;
        if (lb && ic && lb->col == LEAF_DIM && G32(ic->a + 0xB8) >= 0x10000u && G32(ic->a + 0xB8) < 0xF0000000u) {
            uint32_t dim = G32(ic->a + 0xB8);
            /* a lit picture the game has shown on this screen, or the guess
             * (the dim one's next) on the character select and the upgrades,
             * where it holds; swapped at the draw only while the leaf still
             * shows that dim one - a leaf being torn down after a level showed
             * freed memory, and its "next" crashed the game */
            s_tint2_tex = seen_lit[lf] && seen_dim[lf] == dim ? seen_lit[lf]
                        : charsel_here() || G32(FE_SCREEN) == 11 ? dim + 0x20 : 0;
            /* (and only a picture like the dim one, next to it: a stale one
             * learned on the results screen crashed the upgrades after it) */
            if (s_tint2_tex && (!tex_ok(dim) || !tex_ok(s_tint2_tex) || s_tint2_tex - dim + 0x400u > 0x800u
                                || (G32(s_tint2_tex) & 0xFFFF0000u) != (G32(dim) & 0xFFFF0000u))) s_tint2_tex = 0;
            s_tint2_dim = dim;
            if (s_tint2_tex) s_tint2_el = ic->a;
        }
    }

    if (mouse_log() && diff_here()) { static DWORD lt; if (GetTickCount() - lt > 300) { lt = GetTickCount(); tt_dbg("[MOUSE] difficulty row: pointer %.0f,%.0f shown %d inside %d\n", s_gx, s_gy, s_shown, inside); } }
    if (s_on_el && G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x10) == 0 && s_shown && inside) {   /* (2.1) Online under the pointer: lit, a click opens it -- not the game's
         * own item (its list's chosen one was pressed: New Game started). Every frame, ahead of the list's own pointer (which waits for its
         * presses to be seen: Online lit only now and then, the list taking the pointer back to Co-op or Versus, a playtest); its box the
         * whole word and a little round it */
        int cx = (int)G32(s_on_el + 8) + (int)G32(s_on_el + 0x10) / 2, y = (int)G32(s_on_el + 0xC), hh = (int)G32(s_on_el + 0x14) > 10 && (int)G32(s_on_el + 0x14) < 60 ? (int)G32(s_on_el + 0x14) : 30;
        float px = pointer_x_for((float)cx, (float)y + hh * 0.5f);   /* (the pointer where this word is drawn: in a wide window the HUD's right side is moved out, and
                                                                      * the word with it -- taken as the middle's, the box sat off the word, a playtest) */
        int over = px >= cx - 82 && px < cx + 80 && s_gy >= y - 6 && s_gy < y + hh + 4;
        if (getenv("TT_ONLINE_LOG") && moved) tt_dbg("[MENU] pointer %.0f (%.0f there),%.0f; Online's box %d..%d, %d..%d: %s\n", s_gx, px, s_gy, cx - 74, cx + 74, y - 3, y + hh + 4, over ? "over" : "off");
        if (over) { if (!s_on_sel) { s_on_sel = 1; s_on_swoosh = 1; play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f); }
            go_clear();
            if (lclk) { lclk = 0; s_on_sel = 0; if (s_phase) { s_inj = 0; s_inj_serial++; s_phase = 0; }   /* (2.1) a press of the list's still on its way (the pointer passed
                    * over Credits a moment before) dropped: it moved the list's choice back to Credits, and the A that opens Online opened the Credits, a playtest */
                tt_net_screen_req = 1; G32(MM_OBJ + 0x14) = 2; s_on_pass = 8; tt_dbg("[MENU] Online clicked: its menu\n"); }
            return; }
        if (s_on_sel && (moved || lclk)) s_on_sel = 0;
    }
    if (!press_tick()) return;
    clk = lclk; rclk = lrclk; lclk = lrclk = 0;
    {   /* (B10b) the results' buttons: Rematch, Swap sides, Change heroes (frame units: the HUD's y shrunk 0.93 about 240) */
        extern int tt_vs_end_live(void); extern volatile int tt_vs_end_choice;
        if (tt_vs_end_live() && (clk || rclk)) {
            if (clk && s_shown && inside && s_gy >= 405.0f && s_gy < 442.0f && s_gx >= 90.0f && s_gx < 550.0f && !tt_vs_end_choice) {
                tt_vs_end_choice = s_gx < 206.0f ? 1 : s_gx < 352.0f ? 2 : 3;   /* (versus_end10.inc's bx) */
                tt_dbg("[UI10B] results: click %d (%.0f,%.0f)\n", tt_vs_end_choice, s_gx, s_gy); }
            go_clear(); return; }
    }

    /* right click: back */
    if (rclk) {
        int a = rmb_own();
        go_clear();
        if (a > 0) {   /* the right button's own action here (Help, Options): its button */
            static const uint32_t inj[16] = { 0x10000u, 0x20000u, 0x40000u, 0x80000u, 0x100000u, 0x200000u, 0x400000u, 0x800000u,
                                              0x10, 0x20, 0x1, 0x2, 0x4, 0x8, 0x40, 0x80 };
            press(a - 1 < 16 ? inj[a - 1] : INJ_B);
            if (mouse_log()) tt_dbg("[MOUSE] right button: action %d\n", a - 1);
        } else press(INJ_B);
        return;
    }
    {   /* the mouse wheel in the game's own menus: up / down, a step a notch
         * (our options pages take it themselves, options.c) */
        extern volatile LONG xbox_fb_wheel;
        extern int tt_opt_ours(void);
        static LONG wseen, pend;
        LONG w = xbox_fb_wheel;
        if (tt_opt_ours() || !s_shown || !inside || map_here() || charsel_here() || (find_sel() < 0 && s_nls[s_cur ^ 1] == 0)) pend = 0;   /* (a list's menu only) */
        else pend += w - wseen;
        wseen = w;
        if (pend > 3) pend = 3;
        if (pend < -3) pend = -3;
        if (pend) { go_clear(); press(pend > 0 ? PAD_UP : PAD_DOWN); pend += pend > 0 ? -1 : 1; return; }
    }
    {   /* the picture galleries (the mission select's Concept Art, Production
         * Photos: a screen of their own, one big picture drawn by 0x0007F3D7):
         * a click on the left half is the previous picture, on the right half
         * the next */
        int i, gal = 0;
        for (i = 0; i < s_nit; i++)
            if (s_it[i].ret == 0x0007F3D7u && !s_it[i].text && s_it[i].on && s_it[i].w >= 600 && s_it[i].h >= 400) gal = 1;
        { extern int tt_opt_ours(void); if (gal && tt_opt_ours() && !getenv("TT_OLDVSGAL")) gal = 0; }   /* (2.0.4) our pages (the Versus menu: its
            * picture behind, as big as a gallery's) take the pointer themselves -- every click there went as Left or Right (a playtest:
            * "the modes can't be clicked ... it jumps to something else") */
        if (gal) {
            if (clk && s_shown && inside && !(s_gy >= 425 && s_gx >= 300 && s_gx < 450)) {
                go_clear();
                press(s_gx < 320.0f ? PAD_LEFT : PAD_RIGHT);
                if (mouse_log()) tt_dbg("[MOUSE] gallery: %s\n", s_gx < 320.0f ? "previous" : "next");
            }
            return;
        }
    }
    if (clk && s_shown && inside && vs_paused_now() && !getenv("TT_VS_NORESTART") && s_gy >= 16.0f && s_gy < (s_vs_bots_shown ? 112.0f : 100.0f) && s_gx >= 120.0f && s_gx < 520.0f) {   /* (1.9.9) the restart note at the top: its title the match, its line the round (B10b: its third line the bots' level) */
        go_clear(); if (s_vs_bots_shown && s_gy >= 79.0f) tt_vs_bots_cycle("click"); else vs_restart_ask(s_gy >= 58.0f, "click"); return; }
    if (clk && s_shown && inside && coop_paused_now() && s_gy >= 16.0f && s_gy < 100.0f && s_gx >= 120.0f && s_gx < 520.0f) {   /* (1.9.9) co-op's P2 Teleport note */
        go_clear(); coop_tele_toggle("click"); return; }
    if (s_imp_hover && !getenv("TT_OLDIMPHOVER")) {   /* (2.0.4) Impossible only shown under the pointer: off again once it goes (a click keeps it) --
        * set by passing over and kept, a game was started on Impossible by the keys or pad after (a playtest: "it selects itself") */
        extern void tt_coop_setting_set(int i, int v);
        int still = diff_here() && s_shown && inside && s_gy >= 396.0f && s_gy < 440.0f && s_gx >= 460.0f;
        if (!diff_here()) s_imp_hover = 0;
        else if (!still) { tt_coop_setting_set(6, 0); s_imp_hover = 0; s_diff_swoosh = 2; tt_dbg("[MENU] difficulty: Impossible off (the pointer left it)\n"); }
    }
    if (diff_here() && s_shown && inside && s_gy >= 396.0f && s_gy < 440.0f) {   /* (1.9.7) the difficulty row: Impossible ours */
        extern int tt_coop_setting(int i); extern void tt_coop_setting_set(int i, int v); extern void tt_opt_move_sound(void);
        int imp = tt_coop_setting(6) == 1, over = s_gx >= 460.0f && s_gx < 640.0f;
        if (over) {
            if ((moved || clk) && (!imp || G32(MM_OBJ + 0x18) != 2)) { G32(MM_OBJ + 0x18) = 2; tt_coop_setting_set(6, 1); s_imp_hover = !clk; s_diff_swoosh = 3; tt_opt_move_sound(); tt_dbg("[MENU] difficulty: Impossible (pointer)\n"); }
            if (clk) { s_imp_hover = 0; go_clear(); press(INJ_A); tt_dbg("[MENU] difficulty: Impossible clicked\n"); }
            return;
        }
        if (s_gx >= 0.0f && s_gx < 460.0f) {   /* (1.9.9) Easy, Normal, Expert by the pointer too (words centred at 85, 228, 375 -- diff_layout moved them,
            * and the game's own items no longer took the clicks there: only Impossible answered the mouse, a playtest) */
            uint32_t k = s_gx < 156.0f ? 0u : s_gx < 301.0f ? 1u : 2u;
            if (moved && (imp || G32(MM_OBJ + 0x18) != k)) { if (imp) tt_coop_setting_set(6, 0); G32(MM_OBJ + 0x18) = k; s_diff_swoosh = (int)k; tt_opt_move_sound(); if (mouse_log()) tt_dbg("[MOUSE] difficulty: %u (pointer)\n", k); }
            if (clk) { if (imp) tt_coop_setting_set(6, 0); G32(MM_OBJ + 0x18) = k; go_clear(); press(INJ_A); tt_dbg("[MENU] difficulty %u clicked\n", k); }
            return;
        }
    }
    if (go_here() && s_go_seen && clk && s_shown && inside && s_gy >= 314.0f && s_gy < 366.0f && !getenv("TT_OLDGOCLICK")) {   /* (2.0.4) General Options' Difficulty:
        * Impossible (ours, right of Expert) by a click too; a click on another difficulty turns it off (a playtest: only the keys reached it) */
        extern int tt_coop_setting(int i); extern void tt_coop_setting_set(int i, int v); extern void tt_opt_move_sound(void);
        if (s_gx >= 545.0f) {
            if (s_go_expert) { if (tt_coop_setting(6) != 1) { tt_coop_setting_set(6, 1); tt_opt_move_sound(); tt_dbg("[MENU] General Options: Impossible (click)\n"); } go_clear(); return; }
            s_go_imp_pending = 1; s_gx = 499.0f;   /* (to Expert first, as a click there; then Impossible: go_layout) */
        } else if ((s_go_imp_pending = 0), tt_coop_setting(6) == 1) { tt_coop_setting_set(6, 0); tt_dbg("[MENU] General Options: Impossible off (click)\n"); if (s_gx >= 427.0f) { tt_opt_move_sound(); go_clear(); return; } }
    }
    {   /* our options pages: their own pointer handling (options.c) */
        extern int tt_opt_mouse(float x, float y, int moved, int clk, int down);
        if (tt_opt_mouse(s_gx, s_gy, moved && s_shown && inside, clk && s_shown && inside, down && inside)) { go_clear(); return; }
        { extern int tt_roster_mouse(float x, float y, int moved, int clk, int down);
          if (tt_roster_mouse(s_gx, s_gy, moved && s_shown && inside, clk && s_shown && inside, down && inside)) { go_clear(); return; } }
    }

    {
        Item *tabs[8], *mk = upg_mark();
        int ntab = upg_tabs(tabs, 8), upg = ntab >= 2 && mk != NULL;
        int lf = (moved || clk) && s_shown ? leaf_at(s_gx, s_gy) : -1;

        /* the leaves: on the character select (where left / right turn the
         * ring) a click is B or A at once; on the upgrade screens the game's
         * own choice goes to the leaf (left / right from the list), then A;
         * elsewhere a click is B (Back) or A (Continue) */
        if (lf >= 0 && clk) {
            go_clear();
            /* (the results screen after a level: Replay is the left leaf, the
             * game's choice goes there with left, then A -- B is not Replay) */
            if (upg || (G32(FE_SCREEN) == 10 && lf == 0 && !leaf_focused(0))) { s_go.kind = GO_LEAF; s_go.node = lf; s_go.then = 'A'; }
            else if (G32(FE_SCREEN) == 10 && lf == 0) { press(INJ_A); return; }
            else { press(lf ? INJ_A : INJ_B); if (mouse_log()) tt_dbg("[MOUSE] leaf %s\n", lf ? "Continue" : "Back"); return; }
        } else if (lf >= 0 && upg && !(s_go.kind == GO_LEAF && s_go.node == lf)) {
            go_clear(); s_go.kind = GO_LEAF; s_go.node = lf;
        }
        if (s_go.kind == GO_LEAF) {
            int w = s_go.node;
            if (!leaf_label(w)) go_clear();
            else if (leaf_focused(w)) {
                if (s_go.then == 'A') { press(INJ_A); if (mouse_log()) tt_dbg("[MOUSE] A on the leaf %d\n", w); }
                go_clear();
            } else if (mk && mk->on && s_go.steps < 6) { s_go.steps++; press(PAD_DOWN); }   /* off the level leaves first */
            else if (++s_go.steps <= 4) { press(w ? PAD_RIGHT : PAD_LEFT); if (mouse_log()) tt_dbg("[MOUSE] to the leaf %d\n", w); }
            else {
                if (s_go.then == 'A') press(w ? PAD_START : INJ_B);   /* (the game would not go there) */
                go_clear();
            }
            return;
        }
        /* the upgrade screens' level leaves: up to them, then left / right */
        if (upg) {
            int at = -1, i;
            if ((moved || clk) && s_shown) {
                float bd = 1e9f;   /* (they overlap: the one whose middle is nearest) */
                for (i = 0; i < ntab; i++)
                    if (hit(tabs[i], s_gx, s_gy) && s_gy < tabs[i]->y + 48) {
                        float d = fabsf(pointer_x_for(icx(tabs[i]), icy(tabs[i])) - icx(tabs[i]));
                        if (d < bd) { bd = d; at = i; }
                    }
            }
            if (at >= 0 && !(s_go.kind == GO_TAB && s_go.node == at)) { go_clear(); s_go.kind = GO_TAB; s_go.node = at; }
            if (s_go.kind == GO_TAB) {
                int cur = tab_cur(tabs, ntab, mk), k, lfoc = 0;
                for (k = 0; k < s_nls[s_cur ^ 1]; k++) {   /* (the list or a leaf chosen: up to the level leaves first) */
                    uint32_t o = s_ls[s_cur ^ 1][k].obj;
                    if (G8(o + 0xFC) || G8(o + 0xFD)) lfoc = 1;
                }
                if (leaf_focused(0) || leaf_focused(1)) lfoc = 1;
                if (lfoc && (!mk || !mk->on)) cur = -1;
                if (s_go.node >= ntab) go_clear();
                else if (cur < 0) {
                    if (++s_go.steps > 8) go_clear(); else { press(PAD_UP); if (mouse_log()) tt_dbg("[MOUSE] level leaf %d: up to them\n", s_go.node); }
                } else if (cur == s_go.node) go_clear();
                else {
                    if (s_go.last_dir && (int)s_go.last_sel == cur && ++s_go.fails >= 3) go_clear();
                    else if (++s_go.steps > 16) go_clear();
                    else {
                        s_go.last_sel = (uint32_t)cur; s_go.last_dir = 1;
                        press(tabs[s_go.node]->x < tabs[cur]->x ? PAD_LEFT : PAD_RIGHT);
                        if (mouse_log()) tt_dbg("[MOUSE] level leaf %d -> %d\n", cur, s_go.node);
                    }
                }
                return;
            }
        }

    if (s_nls[s_cur ^ 1] > 0) {
        /* a list of the game's own (over everything else: a dialog) */
        uint32_t obj = 0;
        int at = (moved || clk) && s_shown ? list_at(s_gx, s_gy, &obj) : -1;
        if (at >= 0) {
            if (s_go.kind != GO_LIST || s_go.item != obj || s_go.node != at) { go_clear(); s_go.kind = GO_LIST; s_go.item = obj; s_go.node = at; }
            if (clk) s_go.then = 'A';
        }
        if (s_go.kind == GO_LIST) {
            int cur = (int)G32(s_go.item + 0xF0), n = (int)G32(s_go.item + 0xF8);
            int focused = G8(s_go.item + 0xFC) || G8(s_go.item + 0xFD);
            if (s_go.node < 0 || s_go.node >= n || !G8(s_go.item + 0xC0 + s_go.node)) go_clear();
            else if (!focused && upg && list_rowh(s_go.item) == 0x19 && n > 3) {
                /* (only the upgrades' own list -- not a dialog over the screen,
                 * "Are you finished purchasing upgrades?", whose Yes / No the
                 * up presses turned over and over) */
                /* the list is not the one chosen (a level leaf or a leaf is): back to it */
                uint32_t d = mk && mk->on ? PAD_DOWN : leaf_focused(0) || leaf_focused(1) ? PAD_UP : PAD_DOWN;   /* (up from a leaf) */
                if (++s_go.steps > 6) go_clear();
                else press(d);
                if (mouse_log()) tt_dbg("[MOUSE] back to the list: %s (list %08X n %d rowh %d shown %d, %d lists)\n", d == PAD_DOWN ? "down" : "up", s_go.item, n, list_rowh(s_go.item), list_shown(s_go.item), s_nls[s_cur ^ 1]);
            } else if (cur == s_go.node) {
                if (s_go.then == 'A') { press(INJ_A); if (mouse_log()) tt_dbg("[MOUSE] A on list item %d\n", cur); }
                go_clear();
            } else if (!getenv("TT_MOUSE_STEPS") && (!upg || !getenv("TT_UPG_STEPS")) && s_go.node >= (int)G32(s_go.item + 0xF4) && s_go.node < (int)G32(s_go.item + 0xF4) + list_shown(s_go.item)) {
                /* (2.0.3, later: on the upgrade screens the names' list and the prices' are set together, upg_sync_lists;
                 * TT_UPG_STEPS: a step at a time there) */
                /* (2.0.3) a row on screen (the saved games, the dialogs' answers): chosen at once, not a d-pad step at a time --
                 * the selection lagged behind the pointer (a playtest). The next frame sees it there (A then, if clicked) */
                G32(s_go.item + 0xF0) = (uint32_t)s_go.node;
                if (upg) upg_sync_lists(s_go.item, (uint32_t)s_go.node);
                play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f);
                if (mouse_log()) tt_dbg("[MOUSE] list item %d -> %d (at once)\n", cur, s_go.node);
            } else if (!getenv("TT_MOUSE_STEPS") && (!upg || !getenv("TT_UPG_STEPS")) && s_go.node >= (int)G32(s_go.item + 0xF4) && s_go.node < (int)G32(s_go.item + 0xF4) + list_shown(s_go.item)) {
                /* (2.0.3) a row on show: chosen at once (the list's choice, +F0), with the move's cues -- not a d-pad step at a time,
                 * the choice trailing the pointer down the Load Game list (a playtest). Rows off the list still scroll a step at a
                 * time. TT_MOUSE_STEPS: as before */
                G32(s_go.item + 0xF0) = (uint32_t)s_go.node;
                if (upg) upg_sync_lists(s_go.item, (uint32_t)s_go.node);
                play_sound(0xA9D, -1.0f); play_sound(0xA9E, 1.0f);
                if (mouse_log()) tt_dbg("[MOUSE] list %08X: %d at once (was %d)\n", s_go.item, s_go.node, cur);
                if (s_go.then != 'A') go_clear();   /* (a click: A on the next frame, once the game has it chosen -- cur == node above) */
            } else {
                if (s_go.steps > 0 && (int)s_go.last_sel == cur && GetTickCount() - s_go.step_t < 250) return;   /* (the last step not shown yet) */
                if (s_go.steps > 0 && (int)s_go.last_sel == cur && ++s_go.fails >= 3) go_clear();
                else if (++s_go.steps > 40) go_clear();
                else {
                    s_go.last_sel = (uint32_t)cur; s_go.step_t = GetTickCount();
                    press(s_go.node > cur ? PAD_DOWN : PAD_UP);
                    if (mouse_log()) tt_dbg("[MOUSE] list %08X: %d -> %d\n", s_go.item, cur, s_go.node);
                }
            }
        }
        return;
    }
    }
    if (map_here()) {
        /* the mission select: the place pointed at is chosen at once (as the
         * game's own move does: the place, its highlight, the move's sound),
         * any place the game's paths reach, wherever it is on the map */
        int cur = map_cur(), at = (moved || clk) && s_shown ? map_node_at(s_gx, s_gy) : -1;
        if (clk && at >= 0 && at != cur && cur >= 0 && map_box_has(cur, s_gx, s_gy) && !getenv("TT_MAP_SMALLEST")) at = cur;   /* (2.0.3) a click where
            * two places' boxes meet is on the one shown (the ring's left edge: shown as Secret Codes, the click chose Orthanc and
            * started it, a playtest) */
        if (at >= 0 && cur >= 0 && at != cur && map_route(cur, at) >= 0) {
            map_jump(at);
            if (mouse_log()) tt_dbg("[MOUSE] map %d -> %d (at %.0f,%.0f)\n", cur, at, s_gx, s_gy);
            if (clk) { s_go.kind = GO_NODE; s_go.node = at; s_go.then = 'A'; }   /* A once it is there */
        } else if (at >= 0 && at == cur && clk) {
            press(INJ_A);
            if (mouse_log()) tt_dbg("[MOUSE] map: A on %d\n", cur);
        } else if (s_go.kind == GO_NODE && s_go.then == 'A') {
            if (cur == s_go.node) press(INJ_A);
            go_clear();
        }
        return;
    }
    if (G32(FE_SCREEN) == MAP_SCREEN && !charsel_here() && s_nls[s_cur ^ 1] == 0 && find_sel() < 0 && !tt_opt_up()) {
        /* the mission select's pictures (production photos, concept art):
         * a click on the left half is the previous picture, on the right
         * half the next */
        if (clk) {
            press(s_gx < 320.0f ? PAD_LEFT : PAD_RIGHT);
            if (mouse_log()) tt_dbg("[MOUSE] pictures: %s\n", s_gx < 320.0f ? "left" : "right");
        }
        return;
    }
    if (charsel_here()) {
        /* the character select: a click left or right of the one in front
         * turns the ring that way; on him, A */
        /* clicks while the ring is still turning are kept and done in turn:
         * a step is pressed again if the name at the top has not changed */
        static int queue, tries, wait, lastdir;
        static uint32_t name_at_press;
        uint32_t name = 0;
        int i;
        for (i = 0; i < s_nit; i++) if (s_it[i].ret == 0x00076F37u && s_it[i].text && s_it[i].font == 2) name = s_it[i].txt ^ (uint32_t)G16(s_it[i].txt) ^ ((uint32_t)G16(s_it[i].txt + 2) << 16);
        {
            extern int tt_select_place(void);
            name ^= (uint32_t)(tt_select_place() + 1) << 24;
        }
        if (clk) {
            /* Back and Continue at the bottom corners; above them, the one in
             * front (a little left of the middle) and those either side */
            uint32_t what;
            /* (the leaves are seen to before: here, the characters) */
            if (s_gy >= 425 && s_gx >= 280 && s_gx < 430) what = 0;      /* "Help" */
            else what = s_gx < 225 ? PAD_LEFT : s_gx > 395 ? PAD_RIGHT : INJ_A;
            if (what == PAD_LEFT) queue = (queue > 0 ? 0 : queue) - 1;
            else if (what == PAD_RIGHT) queue = (queue < 0 ? 0 : queue) + 1;
            else if (what && !queue && !wait) press(what);
            if (mouse_log()) tt_dbg("[MOUSE] select: %s (queue %d)\n", what == PAD_LEFT ? "left" : what == PAD_RIGHT ? "right" : what == INJ_B ? "B" : what ? "A" : "-", queue);
        }
        if (wait) {
            if (name != name_at_press) { wait = 0; tries = 0; }
            else if (--wait == 0 && ++tries < 3) { queue += lastdir; if (mouse_log()) tt_dbg("[MOUSE] select: not taken, again (%08X)\n", name); }   /* not taken: again */
            else if (!wait) tries = 0;
        }
        if (!wait && queue && !s_phase) {
            press_n(queue > 0 ? PAD_RIGHT : PAD_LEFT, 1);   /* (held longer, the ring turns on) */
            lastdir = queue > 0 ? 1 : -1;
            queue -= lastdir;
            name_at_press = name; wait = 45;
            if (mouse_log()) tt_dbg("[MOUSE] select: step %d (%08X)\n", lastdir, name);
        }
        return;
    }

    /* the lists */
    {
        int sel = find_sel(), row = 0, at;
        int click = clk;
        at = (moved || click) && s_shown ? target_at(s_gx, s_gy, &row) : -1;
        if (at >= 0) {
            if (s_go.kind != GO_ITEM || s_go.item != s_it[at].a) {
                go_clear(); s_go.kind = GO_ITEM; s_go.item = s_it[at].a;
            }
            s_go.tx = row ? s_gx : icx(&s_it[at]); s_go.ty = icy(&s_it[at]);
            if (click) s_go.then = row ? 'V' : 'A';
            if (click && row) s_go.tx = s_gx;
        }
        /* dragging a slider */
        if (held && s_go.kind == GO_ITEM && s_go.then == 'V' && inside) s_go.tx = s_gx;
        if (s_go.kind == GO_ITEM && sel >= 0) {
            Item *s = &s_it[sel];
            int ti = item_index(s_go.item);
            if (ti < 0) { go_clear(); goto done; }
            {
                Item *t = &s_it[ti];
                int there = s->a == t->a || (s->x == t->x && fabsf(icy(s) - icy(t)) <= s->h * 0.5f);
                if (!there && mm_jump_to(s, t)) there = 1;   /* (2.0.3) the main menu: straight there, no steps */
                if (!there && load_jump_to(sel, ti)) there = 1;   /* (2.0.3) and Load / Save Game's list */
                if (!there && G32(FE_SCREEN) == 3) { static int nl; Group *g = group_of(ti); if (nl++ < 40) tt_dbg("[LOADJUMP] not taken: rows %u chosen %u, group %d items (sel in it %d)\n", G32(0x4B04B8u + 0x218), G32(0x4B04B8u + 0x208), g ? g->n : -1, g && group_of(sel) == g); }
                /* (a step pressed: the game shows the new choice a frame or two
                 * later -- until it does, or a quarter second, no next step;
                 * at a high frame rate the old choice was still seen and the
                 * pointer pressed again, back and forth between two items) */
                if (s_go.steps > 0 && s_go.last_sel == s->a && !there && GetTickCount() - s_go.step_t < 250) goto done;
                if (s_go.steps > 0 && s_go.last_sel == s->a && !there && s_go.then != 'V') {
                    if (++s_go.fails >= 3) { go_clear(); goto done; }   /* the selection does not move there */
                }
                if (!there) {
                    uint32_t d = dir_to(s, icx(t), icy(t));
                    if (++s_go.steps > 24) { go_clear(); goto done; }
                    s_go.last_sel = s->a; s_go.step_t = GetTickCount();
                    press(d);
                    if (mouse_log()) tt_dbg("[MOUSE] list: %08X -> %08X, %s\n", s->a, t->a,
                                            d == PAD_UP ? "up" : d == PAD_DOWN ? "down" : d == PAD_LEFT ? "left" : "right");
                } else if (s_go.then == 'A') {
                    /* (a setting's name: chosen, nothing pressed -- A could leave the page) */
                    int vals[8], cur;
                    float b0, b1;
                    if (row_values(t, vals, 8, &cur) > 0 || row_knob(t, &b0, &b1) >= 0) { go_clear(); goto done; }
                    press(INJ_A);
                    if (mouse_log()) tt_dbg("[MOUSE] A on %08X\n", t->a);
                    go_clear();
                } else if (s_go.then == 'V') {
                    /* a value: left/right until it is the set one; a slider: until the knob is there */
                    int vals[8], cur, nv = row_values(s, vals, 8, &cur), want = -1, k;
                    for (k = 0; k < nv; k++) if (s_go.tx >= s_it[vals[k]].x && s_go.tx < s_it[vals[k]].x + s_it[vals[k]].w) want = k;
                    if (want >= 0 && s_it[vals[want]].txt >= 0x10000u && G16(s_it[vals[want]].txt + 2) == 0
                        && (G16(s_it[vals[want]].txt) == '<' || G16(s_it[vals[want]].txt) == '>')) {
                        /* an arrow (a setting that goes round its choices): one step */
                        press(G16(s_it[vals[want]].txt) == '<' ? PAD_LEFT : PAD_RIGHT);
                        go_clear();
                        goto done;
                    }
                    if (nv > 0 && want >= 0 && cur >= 0) {
                        if (cur != want && s_go.steps > 0 && cur == s_go.last_cur && GetTickCount() - s_go.step_t < 250) goto done;   /* (as above) */
                        if (cur == want || ++s_go.steps > 24) go_clear();
                        else {
                            s_go.last_cur = cur; s_go.step_t = GetTickCount();
                            press(want > cur ? PAD_RIGHT : PAD_LEFT);
                            if (mouse_log()) tt_dbg("[MOUSE] value %d -> %d\n", cur, want);
                        }
                    } else {
                        float b0, b1, kx = row_knob(s, &b0, &b1);
                        if (kx < 0 || ++s_go.steps > 60) { if (!(down)) go_clear(); }
                        else {
                            float step = s_go.knob_last > 0 ? fabsf(kx - s_go.knob_last) : 0;
                            float tol = step > 2 ? step * 0.5f : 6;
                            if (s_go.steps > 2 && s_go.knob_last > 0 && fabsf(kx - s_go.knob_last) < 0.5f && s_go.last_dir) {
                                /* at an end: no further */
                                if (!down) go_clear(); else s_go.steps--;
                            } else if (fabsf(kx - s_go.tx) <= tol) { if (!down) go_clear(); else s_go.steps--; }
                            else {
                                s_go.last_dir = kx < s_go.tx ? 1 : -1;
                                press(kx < s_go.tx ? PAD_RIGHT : PAD_LEFT);
                                if (mouse_log()) tt_dbg("[MOUSE] slider %.0f -> %.0f\n", kx, s_go.tx);
                            }
                            s_go.knob_last = kx;
                        }
                    }
                } else go_clear();
            }
        }
    }
done:
    ;
}
/* (2.0.1) co-op: Start in a level's own scene (play, no HUD, not paused) goes nowhere -- it paused under the scene, the camera
 * went its way, and the scene's picture was gone with its sound still playing (a playtest: Enter at the Gates of Moria's opening).
 * Back still skips a scene, as the game has it. TT_SCENESTART: as before */
/* (jefes22 SVSHOP2) Survival's shop open: player 1's presses go to the shop, not to his hero (X bought and swung, B closed and
 * rolled, the stick moved the row and the hero). The shop reads them raw (tt_svshop_raw); the game gets Start and the camera
 * stick only, while the shop keeps asking (tt_svshop_eat, renewed each frame: it lapses on its own). TT_VS_OLDSVSHOP2: as before */
static volatile DWORD s_svshop_until; static volatile unsigned long s_svshop_port = 0xFFFFFFFFul; static XState s_svshop_raw[4]; static DWORD s_svshop_raw_t[4];
void tt_svshop_eat(uint32_t port, uint32_t ms) { s_svshop_port = port; s_svshop_until = (GetTickCount() + ms) | 1u; }
int tt_svshop_raw(uint32_t port, void *out, unsigned n)
{
    /* (SVSHOPRAW, jefes42) the stamp is `tick | 1`: on an even tick it was 1 ms ahead, the unsigned age huge and the read refused, so the shop saw the
     * held-back pad (nothing pressed) and one tick later the same press again: BACK opened and closed the shop, one A bought twice */
    static int old_ = -1; DWORD age_;
    if (old_ < 0) old_ = getenv("TT_VS_OLDSVSHOPRAW") != NULL;
    if (port >= 4 || !s_svshop_raw_t[port] || n > sizeof(XState)) return 0;
    age_ = GetTickCount() - s_svshop_raw_t[port];
    if (age_ > 200u && (old_ || (int32_t)age_ > 0)) return 0;
    memcpy(out, &s_svshop_raw[port], n); return 1;
}
static void svshop_filter(unsigned long port, XState *st)
{
    if (port >= 4) return;
    s_svshop_raw[port] = *st; s_svshop_raw_t[port] = GetTickCount() | 1u;
    if (s_svshop_until && port == s_svshop_port && (int32_t)(s_svshop_until - GetTickCount()) > 0) {
        uint16_t keep = st->Gamepad.wButtons & PAD_START; int16_t rx = st->Gamepad.sThumbRX, ry = st->Gamepad.sThumbRY;
        memset(&st->Gamepad, 0, sizeof st->Gamepad);
        st->Gamepad.wButtons = keep; st->Gamepad.sThumbRX = rx; st->Gamepad.sThumbRY = ry;
    }
}
static void pad_filter_all(unsigned long port, XState *st)
{
    pad_filter(port, st);
    if (port == 0 && getenv("TT_TESTBACKTAPS")) {   /* (test, jefes42) every 6 s BACK tapped twice, 30, 80 or 150 ms apart, then an A held 300 ms, then B: the shop opens once, buys once, closes once */
        static DWORD t1; static int lk = -1; DWORD d, k, gap, w0 = (DWORD)atoi(getenv("TT_TESTBACKTAPS")); if (!t1) t1 = GetTickCount(); d = GetTickCount() - t1;
        if (d > w0) { d -= w0; k = d / 6000u; d %= 6000u; gap = k % 3u == 0 ? 30u : k % 3u == 1 ? 80u : 150u;
            if ((int)k != lk) { lk = (int)k; tt_dbg("[SVSHOP4] test %d: BACK twice, %u ms apart\n", lk, gap); }
            st->Gamepad.wButtons &= (WORD)~PAD_BACK; st->Gamepad.bAnalogButtons[0] = st->Gamepad.bAnalogButtons[1] = 0;
            if (d < 100u || (d >= 100u + gap && d < 200u + gap)) st->Gamepad.wButtons |= PAD_BACK;
            if (d >= 1500u && d < 1800u) st->Gamepad.bAnalogButtons[0] = 255;
            if (d >= 3000u && d < 3200u) st->Gamepad.bAnalogButtons[1] = 255; } }
    if (port == 0 && getenv("TT_TESTBACKAT")) { static DWORD t0; if (!t0) t0 = GetTickCount(); { DWORD d = GetTickCount() - t0, a = (DWORD)atoi(getenv("TT_TESTBACKAT")); if ((d > a && d < a + 300u) || (d > a + 3000u && d < a + 3300u) || (d > a + 6000u && d < a + 6300u)) st->Gamepad.wButtons |= PAD_BACK; } }   /* (test) Back pressed three times */
    if (port < 4 && (st->Gamepad.wButtons & PAD_BACK) && !getenv("TT_SCENEBACKSKIP")) {   /* (2.0.1) no cutscene skipping: Back (Tab) skipped a level's cutscene, a playtest */
        extern int tt_cine_active(void);
        if (tt_cine_active()) { static DWORD lt; st->Gamepad.wButtons &= (WORD)~PAD_BACK; if (GetTickCount() - lt > 2000u) { lt = GetTickCount(); tt_dbg("[SCENE] Back in a cutscene: held back (port %lu)\n", port); } }
    }
    if (port < 4 && (st->Gamepad.wButtons & (PAD_START | (getenv("TT_SCENEBACK") ? 0 : PAD_BACK)))) {   /* (2.0.1: Back too -- its skip in co-op left the camera
        * wandering through the rest of the scene, a playtest: Tab at the Gates of Moria's opening) */
        extern int tt_in_scene(void), tt_coop_active(void), tt_game_paused_now(void); extern int tt_vs_on(void);
        if (tt_coop_active() && !tt_vs_on() && tt_in_scene() && !tt_game_paused_now() && !getenv("TT_SCENESTART")) {
            static DWORD lt; st->Gamepad.wButtons &= (WORD)~(PAD_START | (getenv("TT_SCENEBACK") ? 0 : PAD_BACK));
            if (GetTickCount() - lt > 2000u) { lt = GetTickCount(); tt_dbg("[COOP] Start in a scene: held back (port %lu)\n", port); } }
    }
    svshop_filter(port, st);   /* (jefes22 SVSHOP2) */
}

/* once a frame (twotowers_manual.c: the game's wait for the next frame) */
static void net_pause_note_tick(void)   /* (2.1, online) player 1 paused: the online menu (the votes, bringing the others) from the pause, Y */
{
    extern int tt_net_on(void), tt_net_me(void), tt_net_menu_is_open(void); extern void xbox_BannerSet(const char *title, const char *line);
    static int shown; int p = tt_net_on() && tt_net_me() == 0 && tt_game_paused_now() && !tt_net_menu_is_open();
    if (p && !shown) { xbox_BannerSet("ONLINE: the online menu (votes, bring the players)", "Y (the I key) opens it"); shown = 1; }
    else if (!p && shown) { if (!tt_net_menu_is_open()) xbox_BannerSet("", ""); shown = 0; }
}
void tt_menus_tick(void)
{
    { extern volatile uint32_t tt_net_ms; static uint32_t was; static int n; if (tt_net_ms != was) { was = tt_net_ms; n = 0; } else if (++n > 3 && G32(FE_SCREEN) != 4) p1s_still += 17u; }   /* (test) see p1s_still */
    {
        extern void tt_dlss5_notify_movie(int movie);
        tt_dlss5_notify_movie(xbox_MoviePlaying() ? 1 : (G32(FE_SCREEN) != 6 && G32(FE_SCREEN) != 8) ? 2 : 0);   /* (the options over the game: the scene behind stays lit, their letters are marked) */
    }
    net_pause_note_tick();
    vs_pause_restart_tick();
    coop_pause_tele_tick();
    if (getenv("TT_WALKCAMPAIGN") && (G32(0x4AD050u) == 6 || G32(0x4AD050u) == 8)) { extern void tt_walkto_tick(uint32_t hero, uint32_t now); static DWORD t0; if (!t0) t0 = GetTickCount(); if (GetTickCount() - t0 > (DWORD)atoi(getenv("TT_WALKCAMPAIGN"))) tt_walkto_tick(G32(0x43B15Cu), GetTickCount()); }   /* (test) */
    if (getenv("TT_P1POSLOG")) { static DWORD tl; uint32_t p1 = G32(0x43B15Cu); if (p1 >= 0x10000u && p1 < 0x88000000u && GetTickCount() - tl > 2000u) { float x, y, z; uint32_t v; tl = GetTickCount(); v = G32(p1 + 0xF0); memcpy(&x, &v, 4); v = G32(p1 + 0xF4); memcpy(&y, &v, 4); v = G32(p1 + 0xF8); memcpy(&z, &v, 4); tt_dbg("[P1POS] %.1f %.1f %.1f pm %d\n", x, y, z, (int)G32(p1 + 0x2ECu)); } }   /* (test) */
    if (getenv("TT_TPANY")) {   /* (testing) "x,y,z,ms[,dir]": player 1 put there ms after play starts, then a frame a second into dir */
        static DWORD t0, tl; static int done, k; float x = 0, y = 0, z = 0; int ms = 0; char dir[200] = "";
        uint32_t p1 = G32(0x43B15Cu);
        if (p1 >= 0x10000u && sscanf(getenv("TT_TPANY"), "%f,%f,%f,%d,%199s", &x, &y, &z, &ms, dir) >= 4) {
            if (!t0) t0 = GetTickCount();
            if (!done && GetTickCount() - t0 > (DWORD)ms) { extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args); uint32_t a3[3], i2;
                memcpy(&a3[0], &x, 4); memcpy(&a3[1], &y, 4); memcpy(&a3[2], &z, 4); tt_gcall(0x000865D0u, p1, 3, a3);
                if (!getenv("TT_TPNOPM")) for (i2 = 0; i2 < 256; i2++) { uint32_t pm = G32(0x41F428u + 0x1088u + 4u * i2);
                    if (!((pm >= 0x10000u && pm < 0x03FFFF00u) || (pm >= 0x80000000u && pm < 0x83FFFF00u))) continue;
                    { float x0, x1, y0, y1; uint32_t v; v = G32(pm + 0x48); memcpy(&x0, &v, 4); v = G32(pm + 0x58); memcpy(&x1, &v, 4); v = G32(pm + 0x4C); memcpy(&y0, &v, 4); v = G32(pm + 0x5C); memcpy(&y1, &v, 4);
                      if (x >= x0 && x <= x1 && y >= y0 && y <= y1) { G32(p1 + 0x2EC) = i2; break; } } }
                done = 1; tl = GetTickCount(); tt_dbg("[TPANY] player 1 put at %.1f %.1f %.1f\n", x, y, z); }
            if (done && dir[0] && k < 12 && GetTickCount() - tl > 1000) { extern void xbox_PresentDumpRequest(const char *path); char pth[300]; tl = GetTickCount(); snprintf(pth, sizeof pth, "%s/tp_%02d.bmp", dir, k++); xbox_PresentDumpRequest(pth); }
        }
    }
    if (getenv("TT_SCRLOG")) { static uint32_t ls = ~0u, lm = ~0u; static int lmsg = -1; if (G32(FE_SCREEN) != ls || G32(MM_OBJ + 0x10) != lm || s_msg_up != lmsg) { ls = G32(FE_SCREEN); lm = G32(MM_OBJ + 0x10); lmsg = s_msg_up;   /* (research) */
            tt_dbg("[SCR] screen %u, menu state %u, message %d at %lu\n", ls, lm, lmsg, (unsigned long)GetTickCount()); } }
    {   /* testing: TT_MMSEL -- the main menu's choice as it changes */
        static int on = -1; static uint32_t last = 0xFFFFFFFFu;
        if (on < 0) on = getenv("TT_MMSEL") != NULL;
        if (on && G32(FE_SCREEN) == 4 && G32(MM_OBJ + 0x14) != last) { last = G32(MM_OBJ + 0x14); tt_dbg("[MMSEL] %u at %lu\n", last, (unsigned long)GetTickCount()); }
    }
    if (!xbox_pad_filter) xbox_pad_filter = pad_filter_all;
    {   /* New Game without the prologue (solo and co-op): New Game sets the level (0x000D1C00 -> [0x1BB2A4])
         * to 0 (00ISUL1, Isildur's prologue) on the main menu screen; it becomes 1 (01WEAT1, Weathertop), and the prologue
         * counts as done for the four heroes (the save's per-hero mission table 0x4AB69E + hero * 15: 0 locked, 1 open,
         * 2 done), as if it had been played. TT_KEEPPROLOGUE keeps it. */
        static int was_menu_level;
        if (G32(FE_SCREEN) == 4 && G32(0x1BB2A4u) == 0 && getenv("TT_SKIPPROLOGUE")) {   /* (off: New Game keeps its prologue; the fix was for a launch with no save going into it) */
            int h; G32(0x1BB2A4u) = 1;
            for (h = 0; h < 4; h++) { if (G8(0x4AB69Eu + 15u * h) < 2) G8(0x4AB69Eu + 15u * h) = 2; if (G8(0x4AB69Eu + 15u * h + 1) < 1) G8(0x4AB69Eu + 15u * h + 1) = 1; }
            if (!was_menu_level) tt_dbg("[MENU] New Game: the prologue skipped, Weathertop next\n");
            was_menu_level = 1;
        } else if (G32(FE_SCREEN) != 4) was_menu_level = 0;
    }
    if (getenv("TT_LEVELNAMES")) {   /* (research) the level table 0x17B7A4 (8 bytes per level: name pointer, ?) and the current level [0x1BB2A4] */
        static int done; if (!done) { int i; done = 1; for (i = 0; i < 16; i++) { uint32_t p = G32(0x17B7A4u + 8u * i), q = G32(0x17B7A8u + 8u * i); char nm[24]; int k = 0;
            if (p >= 0x10000u && p < 0x4000000u) for (; k < 23 && G8(p + k) >= 32 && G8(p + k) < 127; k++) nm[k] = (char)G8(p + k); nm[k] = 0;
            tt_dbg("[LEVELS] %2d: '%s' (%08X)\n", i, nm, q); } }
        { static uint32_t last = 0xFFFFFFFFu; if (G32(0x1BB2A4u) != last) { last = G32(0x1BB2A4u); tt_dbg("[LEVELS] current level now %u (screen %u)\n", last, G32(FE_SCREEN)); } }
    }
    if (getenv("TT_SHOTS")) {   /* bot test: "ms:file,..." frame dumps timed from the launch (menus too) */
        static DWORD t0; static char done[16]; const char *v = getenv("TT_SHOTS"); int i = 0; DWORD now;
        extern void xbox_PresentDumpRequest(const char *path);
        if (!t0) t0 = GetTickCount();
        now = GetTickCount() - t0;
        while (*v && i < 16) { char *e; unsigned long ms = strtoul(v, &e, 10); const char *f = *e == ':' ? e + 1 : NULL, *end = f ? strchr(f, ',') : NULL; char path[260];
            if (!f) break;
            if (!done[i] && now >= ms) { size_t L = end ? (size_t)(end - f) : strlen(f); if (L > 250) L = 250; memcpy(path, f, L); path[L] = 0; xbox_PresentDumpRequest(path); done[i] = 1;
                tt_dbg("[SHOTS] %s at %lu ms (front-end screen %u, main menu state %u item %u, co-op %d)\n", path, now, G32(FE_SCREEN), G32(MM_OBJ + 0x10), G32(MM_OBJ + 0x14), tt_coop_menu_on); }
            if (!end) break; v = end + 1; i++; }
    }
    if (p1s_rec && getenv("TT_P1SCRIPT_SHOTDIR")) {   /* (test) the script's REC: with TT_FAKE_FRAME_MS and TT_P1SCRIPT_SIM=1 a smooth film at any speed of the machine */
        static int nf; extern void xbox_PresentDumpRequest(const char *path); char path[300];
        if (p1s_now() < p1s_rec) {
            int w;   /* the picture goes out on the renderer's thread: one frame is written before the next is asked for */
            if (nf) { snprintf(path, sizeof path, "%s/f_%05d.bmp", getenv("TT_P1SCRIPT_SHOTDIR"), nf - 1); for (w = 0; w < 1000 && GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES; w++) Sleep(1); }
            snprintf(path, sizeof path, "%s/f_%05d.bmp", getenv("TT_P1SCRIPT_SHOTDIR"), nf++); xbox_PresentDumpRequest(path);
        }
        else { tt_dbg("[P1SCRIPT] film of %d frames ended\n", nf); p1s_rec = 0; }
    }
    if (getenv("TT_SHOTBURST")) {   /* bot test: "start_ms,count,step_ms,dir" -- a run of frame dumps */
        static DWORD t0, next; static int n, cnt, step; static char dir[200];
        extern void xbox_PresentDumpRequest(const char *path);
        DWORD now;
        if (!t0) { unsigned long st = 0; t0 = GetTickCount(); if (sscanf(getenv("TT_SHOTBURST"), "%lu,%d,%d,%199s", &st, &cnt, &step, dir) != 4) cnt = 0; next = st; if (step < 30) step = 30; }
        now = GetTickCount() - t0;
        if (n < cnt && now >= next) { char path[260]; snprintf(path, sizeof path, "%s/b_%06lu.bmp", dir, (unsigned long)now); xbox_PresentDumpRequest(path); tt_dbg("[BURST] b_%06lu\n", (unsigned long)now); n++; next += (DWORD)step; if (next < now) next = now + (DWORD)step; }
    }
    el_log();
    el_flip();
    {   /* (2.0.5) the heroes' light sheets: each his own on the select wheel, and a guest's (hero 4) in a level (sheet_fix) */
        extern void xbox_SheetSetMode(int m); extern int tt_guest_in_level(void);
        xbox_SheetSetMode(charsel_here() ? 1 : G32(FE_SCREEN) == 6 && tt_guest_in_level() ? 2 : 0);
    }
    pointer_frame();
    {
        extern void tt_opt_tick(void); extern void tt_roster_tick(void);
        tt_opt_tick();
        tt_roster_tick();
    }
    p2_turn_tick();
    mm_net_tick();
    {   /* the Co-op menu's New Game / Load Game (options.c): Options leaves (B), then on the main menu, under a black
         * cover, that item is pressed with co-op kept on; for New Game the difficulty screen that follows (main menu
         * state 3, its next screen +4 not yet play) gets the co-op Difficulty (+0x18) and Start. The cover goes when
         * the saves (3) or play (6) come up. (A switch straight from Options went wrong: play entered from Options
         * loads nothing, 0x0007CB7D, and the saves reached that way crashed in the renderer at the hero select.) */
        extern volatile int tt_coop_menu_go; extern int tt_coop_setting(int i);
        static DWORD seen, t_cover, t_diff, s_go_t; static int diff_on, s_go_retry, s_go_tries;
        uint32_t fe = G32(FE_SCREEN);
        if (tt_coop_menu_go && !tt_coop_cover) { tt_coop_cover = 1; t_cover = GetTickCount(); diff_on = tt_coop_menu_go == 1; }
        if (tt_coop_menu_go && fe == 4 && G32(MM_OBJ + 0x10) == 0 && G32(MM_OBJ + 0x204) == 3 && mm_f(MM_OBJ + 0x1FC) > mm_f(0x18AC58u) && !s_phase && !getenv("TT_MM_NOFADEGO")) {
            /* (2.0.1) the main menu already leaving on a press of its own (the button that chose the item on the Co-op menu, still down
             * as the main menu came up, read as a press on New Game): the item steered to the one chosen, with its next screen, in place
             * of a second press (before, the item changed under the press taken for New Game: no next screen, a black screen) */
            G32(MM_OBJ + 0x14) = (uint32_t)(tt_coop_menu_go - 1); if (tt_coop_menu_go == 2) G32(MM_OBJ + 4) = 3;
            tt_coop_menu_on = 1; s_coop_keep = 0; s_go_retry = 0;
            tt_dbg("[MENU] the Co-op menu's %s: the main menu already leaving on a press, steered to it\n", tt_coop_menu_go == 1 ? "New Game" : "Load Game");
            tt_coop_menu_go = 0; seen = 0; t_diff = 0;
        } else if (tt_coop_menu_go && fe == 4 && G32(MM_OBJ + 0x10) == 0 && !tt_opt_up() && (G32(MM_OBJ + 0x204) == 2 || getenv("TT_MM_NOFADEGO"))) {
            if (!seen) seen = GetTickCount() | 1;
            else if (GetTickCount() - seen > 400 && !s_phase) {
                G32(MM_OBJ + 0x14) = (uint32_t)(tt_coop_menu_go - 1); s_coop_keep = 1; press(PAD_START);
                tt_dbg("[MENU] the Co-op menu's %s: pressed on the main menu\n", tt_coop_menu_go == 1 ? "New Game" : "Load Game");
                s_go_retry = tt_coop_menu_go; s_go_t = GetTickCount(); s_go_tries = 0;
                tt_coop_menu_go = 0; seen = 0; t_diff = 0;
            }
        } else seen = 0;
        if (s_go_retry && fe == 4 && G32(MM_OBJ + 0x10) == 0 && G32(MM_OBJ + 0x204) == 2 && !s_phase && GetTickCount() - s_go_t > 1500 && s_go_tries < 6) {   /* (1.9.7) the press not taken (the window busy going full screen, or the press lost): again */
            G32(MM_OBJ + 0x14) = (uint32_t)(s_go_retry - 1); s_coop_keep = 1; press(PAD_START); s_go_t = GetTickCount(); s_go_tries++;
            tt_dbg("[MENU] the Co-op menu's %s: pressed again (%d)\n", s_go_retry == 1 ? "New Game" : "Load Game", s_go_tries);
        }
        if (s_go_retry && (fe != 4 || G32(MM_OBJ + 0x10) != 0 || GetTickCount() - s_go_t > 12000)) s_go_retry = 0;
        if (diff_on && !tt_coop_menu_go && fe == 4 && G32(MM_OBJ + 0x10) == 3 && G32(MM_OBJ + 4) != 6 && !s_phase) {
            if (!t_diff) t_diff = GetTickCount() | 1;
            else if (GetTickCount() - t_diff > 700) {
                G32(MM_OBJ + 0x18) = (uint32_t)(G8(0x4AB69Cu) > 2 ? 2 : G8(0x4AB69Cu)); press(PAD_START); t_diff = GetTickCount() | 1;   /* (the solo game's difficulty, 0x4AB69C, kept: in
                * co-op the game asks the co-op Difficulty instead -- twotowers_manual.c, sub_000D2390. Before, this wrote the co-op one into the solo one) */
                tt_dbg("[MENU] the Co-op menu's New Game: difficulty %d confirmed\n", tt_coop_setting(0));
            }
        }
        if (tt_coop_cover && ((fe == 3 || fe == 6) || GetTickCount() - t_cover > 15000)) { tt_coop_cover = 0; diff_on = 0; tt_dbg("[COOPMENU] cover off (screen %u)\n", fe); }
        if (fe != 4) s_coop_opening = 0;
        /* (1.9.7) Co-op or Versus chosen but the game did not take the press (seen on Windows: the main menu stayed,
         * Options underneath with Co-op lit, and the next A opened Credits): Start pressed for it, as Options; if
         * the menu still stays, the choice is undone (the item back on Co-op / Versus) */
        {   extern volatile int tt_vs_start_pending; if (tt_coop_menu_go || tt_coop_cover || tt_vs_start_pending || s_go_retry) s_coop_opening = 0; }   /* (1.9.8: a start under way is never undone) */
        if (s_coop_opening && fe == 4 && G32(MM_OBJ + 0x10) == 0 && !s_phase && !getenv("TT_NO_OPENRETRY")) {
            DWORD el = GetTickCount() - s_open_t;
            if (el > 1200u) {   /* (1.9.8 playtest: no presses of our own -- Start pressed for it chose things on the main menu) */
                extern volatile int tt_coop_screen_req;
                s_coop_opening = 0; tt_coop_screen_req = 0; tt_vs_screen_req = 0; tt_coop_menu_on = 0; tt_vs_menu_on = 0; tt_sv_menu_on = 0; tt_cq_menu_on = 0;
                if (G32(MM_OBJ + 0x14) == 2u) G32(MM_OBJ + 0x14) = (uint32_t)s_open_item;
                tt_dbg("[MENU] %s: the menu stayed, the choice undone\n", s_open_item == ITEM_VS ? "Versus" : s_open_item == ITEM_SV ? "Survival" : s_open_item == ITEM_CQ ? "Conquest" : "Co-op");
            }
        }
    }
    if (getenv("TT_SELDIFF")) {   /* (research) the character select's object: its words that change */
        extern uint32_t tt_select_obj; extern unsigned long tt_select_obj_t;
        static uint32_t snap[0x120], obj; uint32_t o = tt_select_obj, k;
        if (o >= 0x10000u && (int32_t)((uint32_t)GetTickCount() - (uint32_t)tt_select_obj_t) < 300) {
            if (o != obj) { obj = o; for (k = 0; k < 0x120; k++) snap[k] = G32(o + 4 * k); tt_dbg("[SELDIFF] object %08X\n", o); }
            else for (k = 0; k < 0x120; k++) { uint32_t v = G32(o + 4 * k); if (v != snap[k]) { if (k != 0x8A && k != 0x8B) tt_dbg("[SELDIFF] t %lu +%03X %08X -> %08X\n", GetTickCount(), 4 * k, snap[k], v); snap[k] = v; } }
        }
    }
}
/* (2.1, online Co-op) player 1's hero from the host's character select, for every machine's start (net.c) */
const char *tt_net_p1_key(void)
{
    /* (2.0.6) the skin's own name: every one of the roster, not only those whose title was their key */
    if (s_p1skin[0]) return s_p1skin;
    return "aragorn";
}

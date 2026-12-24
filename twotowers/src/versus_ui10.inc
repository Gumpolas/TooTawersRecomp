/* B10a (the Versus interface, in the match): the sides' colours (2 vs 2: player 2's side blue, apart from player 1's reds), each
 * player's hero by his sword ("P1 ARAGORN"), a knockout feed under player 4's sword (3 and 4 players), the round's notices in big
 * letters with the score under them. Text and the HUD's own pieces only (no new art).
 * TT_VS_OLD10=1: all as before; by parts TT_VS_OLD10COL, TT_VS_OLD10NAMES, TT_VS_OLD10FEED, TT_VS_OLD10BIG (vs_say_big) */
static int vs10_off(const char *part) { return getenv("TT_VS_OLD10") != NULL || (part && getenv(part) != NULL); }
/* player 2's colour (ABGR) for his marker, numbers and name: orange; 2 vs 2 (and Heroes vs Villains) blue, his side's, and
 * player 4 light blue (vs4_tag_col) -- red and pink against orange and yellow were told apart only by looking hard */
static uint32_t vs10_p2col(void)
{
    extern int tt_vs_teams(void);
    if (!vs_oldcols()) return vs_mark_col(1);
    return tt_vs_teams() && !vs10_off("TT_VS_OLD10COL") ? 0xFFFF9830u : 0xFF1888FFu;
}
static uint32_t vs10_col(int w) { if (!vs_oldcols()) return vs_mark_col(w < 0 ? 0 : w); return w <= 0 ? 0xFF2828FFu : w == 1 ? vs10_p2col() : vs4_tag_col(w); }
/* "P3 LEGOLAS": the player and his hero's title (options.c's list; the key itself if not in it), in capitals as the HUD's text */
static void vs10_name(int w, char *t, size_t n)
{
    extern const char *tt_vs_hero_title_of(const char *key); const char *k = vs_skin_abs(w), *s = tt_vs_hero_title_of(k); size_t i;
    { extern int tt_vs_hero_yard(int pl); if (w >= 0 && w < 2 && tt_vs_hero_yard(w)) s = "Yard Troll"; }   /* (B18: to the game he is the cave troll) */
    snprintf(t, n, "P%d %s", w + 1, s ? s : k ? k : "");
    for (i = 0; t[i]; i++) if (t[i] >= 'a' && t[i] <= 'z') t[i] = (char)(t[i] - 32);
}
static int vs10_hud_ok(void)
{
    extern int tt_in_scene(void);
    return tt_vs_on() && !coop_depth && MEM32(0x4AD050u) == 6 && !tt_in_scene() && !vs_cpu_paused() && vs_state != 2 && MEM8(COOP_HUD_ON);
}
/* players 1 and 2: the name over his sword, in his colour (a shade off the marker's, ^040404: told by its colour the renderer
 * would keep it centred, away from the sword it belongs to, in widescreen; so it goes with the sword's group), grey while down */
static void vs10_names_draw(uint32_t tmpl)
{
    static uint32_t el; extern int coop_hero_down(int); int i;
    if (tt_vs_survival() && sv_solo() && !getenv("TT_VS_SVOLDHUD")) return;
    if ((cq43_solo() && !getenv("TT_VS_CQOLDHUD")) || vs10_off("TT_VS_OLD10NAMES") || tmpl < 0x10000u || !vs10_hud_ok()) return;
    if (!el && !(el = xbox_ContiguousAlloc(2 * 0xDC, 16u))) return;
    for (i = 0; i < 2; i++) {
        uint32_t e = el + (uint32_t)i * 0xDC; char t[32];
        if (vs_actor(i) < 0x10000u || (i == 1 && (cq43_solo() || (sv_solo() && !sv_old23())))) continue;
        vs10_name(i, t, sizeof t);
        coop_el_copy(e, tmpl);
        MEM32(e + 8) = i ? 395u : 45u; MEM32(e + 0xC) = getenv("TT_VS_NAMEY") ? (uint32_t)atoi(getenv("TT_VS_NAMEY")) : 22u; MEM32(e + 0x10) = 200; MEM32(e + 0x14) = 22;
        MEM32(e + 0x20) = (coop_hero_down(i) || vs_fell[i] ? 0xFF808080u : vs10_col(i)) ^ 0x00040404u;
        coop_el_text(e, t); MEM8(e + 0x24) = 1; coop_el_draw(e);
    }
}
/* players 3 and 4: their sword's label (vs4_swords_pre) with the hero's name; 0: as before ("P3") */
static int vs10_tag34(uint32_t e, int w)
{
    char t[32];
    if (vs10_off("TT_VS_OLD10NAMES")) return 0;
    vs10_name(w, t, sizeof t);
    MEM32(e + 8) = w == 3 ? 440u : 20u; MEM32(e + 16) = 180;
    coop_el_text(e, t); return 1;
}
/* the knockout feed: "P2 ISILDUR > P1 ARAGORN" (the knocker's colour), "P3 LEGOLAS FELL" (off an edge, his own), newest on
 * top, 5 s each, 4 at most; under player 4's sword (the right edge's group in widescreen). From vs4_frame's "out of the round" */
static struct { uint32_t t0; int v, k, fell; } vs10_feed[4];
static void vs10_feed_add(int v, int k, int fell)
{
    int i;
    if (vs10_off("TT_VS_OLD10FEED")) return;
    for (i = 3; i > 0; i--) vs10_feed[i] = vs10_feed[i - 1];
    vs10_feed[0].t0 = coop_now() | 1u; vs10_feed[0].v = v; vs10_feed[0].k = k; vs10_feed[0].fell = fell;
    { static int n; if (n++ < 60) tt_dbg("[UI10] feed: P%d out%s%d%s\n", v + 1, k >= 0 ? " by P" : "", k + 1, fell ? " (off the edge)" : ""); }
}
static void vs10_feed_draw(uint32_t tmpl)
{
    static uint32_t el; uint32_t now = coop_now(); int i, row = 0, ok = !vs10_off("TT_VS_OLD10FEED") && tmpl >= 0x10000u && vs_nslots() > 2 && vs10_hud_ok();
    uint32_t y0 = vs_text_big && vs_text[0] && now < vs_banner_until ? 262u : 176u;   /* (under a big round notice while it shows, not over it) */
    if (!el && !(el = xbox_ContiguousAlloc(4 * 0xDC, 16u))) return;
    for (i = 0; i < 4; i++) {
        uint32_t e = el + (uint32_t)i * 0xDC, age, col; char a[32], b[32], t[64]; int al;
        MEM8(e + 0x24) = 0;
        if (!vs10_feed[i].t0) continue;
        age = now - vs10_feed[i].t0; if ((int32_t)age < 0) age = 0;   /* (added on the game's thread after this frame's "now": it was "4 billion ms old" and dropped) */
        if (age >= 5000u) { vs10_feed[i].t0 = 0; continue; }
        if (!ok) continue;
        vs10_name(vs10_feed[i].v, b, sizeof b);
        if (vs10_feed[i].k >= 0) { vs10_name(vs10_feed[i].k, a, sizeof a); snprintf(t, sizeof t, "%s > %s", a, b);
            if (strlen(t) > 24) snprintf(t, sizeof t, "%s > P%d", a, vs10_feed[i].v + 1); }   /* (the line's room: the knocked out by his number only) */
        else snprintf(t, sizeof t, vs10_feed[i].fell ? "%s FELL" : "%s IS DOWN", b);
        col = vs10_col(vs10_feed[i].k >= 0 ? vs10_feed[i].k : vs10_feed[i].v) ^ 0x00040404u;
        al = age < 4500u ? 255 : (int)(255u * (5000u - age) / 500u);
        coop_el_copy(e, tmpl);
        MEM32(e + 8) = 396; MEM32(e + 0xC) = y0 + 22u * (uint32_t)row; MEM32(e + 0x10) = 240; MEM32(e + 0x14) = 22;
        MEM32(e + 0x20) = (col & 0x00FFFFFFu) | ((uint32_t)al << 24);
        coop_el_text(e, t); MEM8(e + 0x24) = 1; coop_el_draw(e); row++;
        if (getenv("TT_VS_UI10LOG")) { static uint32_t lt; if (now - lt > 500u) { lt = now; tt_dbg("[UI10] feed line %d \"%s\" age %u state %d colour %08X\n", row, t, age, vs_state, MEM32(e + 0x20)); } }
    }
    if (getenv("TT_VS_UI10LOG") && !ok && vs10_feed[0].t0) { static uint32_t lt; if (now - lt > 500u) { lt = now; tt_dbg("[UI10] feed hidden: state %d hud %d\n", vs_state, vs10_hud_ok()); } }
}
/* a round's notice (vs_say_big): its first part (up to two spaces) in the countdown's big letters, in the winner's colour, in
 * the middle; the rest (the score) under it in the HUD's text. 0: not one (the banner as before) */
static int vs10_banner(uint32_t e, const char *vb)
{
    static uint32_t el2; extern volatile float xbox_hud_excl[5]; char h[48]; const char *s; size_t n;
    if (!vs_text_big || !vb) return 0;
    s = strstr(vb, "  "); n = s ? (size_t)(s - vb) : strlen(vb); if (n >= sizeof h) n = sizeof h - 1;
    if (!s && n > 31 && !getenv("TT_VS_OLDREV4K")) {   /* (REV4K) too long for the big letters: the rest in the small line */
        size_t k, c = 0, sp = 0;
        for (k = 1; k < n && k <= 31; k++) { if (vb[k] == ':') c = k + 1; if (vb[k] == ' ') sp = k; }
        k = c ? c : sp;
        if (k) { s = vb + k; n = k; while (n > 1 && vb[n - 1] == ' ') n--; }
    }
    memcpy(h, vb, n); h[n] = 0;
    while (s && *s == ' ') s++;
    coop_el_copy(e, 0x4A3D80u + 14u * 0xDCu); MEM8(e + 0x24) = 1;
    {   /* (the big letters start 25 to the right of the box and do not centre: ~19.2 a letter, measured on "TEAM 2 WINS ROUND 1") */
        int x = 320 - (int)(19.2f * (float)n * 0.5f) - 25; if (x < 0) x = 0;
        MEM32(e + 8) = (uint32_t)x; MEM32(e + 0xC) = vs10_low ? 352 : 150; MEM32(e + 0x10) = 600;   /* (BANLOW) */ MEM32(e + 0x14) = 60; MEM32(e + 0x20) = vs_text_col; }
    coop_el_text(e, h);
    if (!el2) el2 = xbox_ContiguousAlloc(0xDC, 16u);
    if (el2 && s && *s) {
        /* the score with room (the HUD's spaces are narrow: "TEAM 1 1 - 0 TEAM 2" read "TEAM 11 - 0"): the scores apart from
         * the names by three spaces, two spaces between players by four */
        static char w[96]; const char *d = strstr(s, " - "), *a = d, *b = d ? d + 3 : NULL; size_t o = 0;
        if (d) { while (a > s && a[-1] >= '0' && a[-1] <= '9') a--; while (*b >= '0' && *b <= '9') b++; }
        for (; *s && o < sizeof w - 5; s++) {
            if (d && (s == a || s == b)) { w[o++] = ' '; w[o++] = ' '; }
            if (s[0] == ' ' && s[1] == ' ') { w[o++] = ' '; w[o++] = ' '; }
            w[o++] = *s;
        }
        w[o] = 0; s = w;
        coop_el_copy(el2, COOP_P1SWORD + 26u * 0xDCu);
        MEM32(el2 + 8) = 120; MEM32(el2 + 0xC) = vs10_low ? 408 : 214; MEM32(el2 + 0x10) = 400; MEM32(el2 + 0x14) = 30; MEM32(el2 + 0x20) = 0xFFF0F0F0u;
        coop_el_text(el2, s); MEM8(el2 + 0x24) = 1; coop_el_draw(el2); }
    xbox_hud_excl[0] = 10.0f; xbox_hud_excl[1] = 630.0f; xbox_hud_excl[2] = 240.0f + ((vs10_low ? 342.0f : 140.0f) - 240.0f) * 0.93f; xbox_hud_excl[3] = 240.0f + ((vs10_low ? 452.0f : 252.0f) - 240.0f) * 0.93f;
    xbox_hud_excl[4] = 1.0f;   /* (both lines kept in the middle in widescreen) */
    return 1;
}

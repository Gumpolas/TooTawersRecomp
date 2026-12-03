/* (The128ReBits v2, B10b) the end of a match: under the results' panel the MVP and three buttons -- A Rematch (the same
 * match again, tt_vs_restart_req = 1), X Swap sides (back to the Versus menu, the heroes of the two sides swapped, all ready),
 * B Change heroes (back to the Versus menu's grid, everything kept). The choice: menus.c (the pads, a click on a button) or
 * TT_VS_ENDTEST=<1-3>[:ms] (test runs) into tt_vs_end_choice; vs10e_frame acts on it. With the buttons the results stay 30 s
 * (11 s before). TT_VS_OLD10END (or TT_VS_OLD10): as before. Text and the HUD's own boxes only */
static void vs10e_draw(int *n, uint32_t tmpl)
{
    extern int tt_vs_troll_mode(void); extern VsStats tt_vs_st[2]; extern int tt_vs_res_win;
    static const char *const lab[3] = { "A REMATCH", "X SWAP SIDES", "B CHANGE HEROES" };
    static const int bx[4] = { 90, 206, 352, 550 };   /* (the buttons as wide as their labels; menus.c's clicks the same) */
    static uint32_t logged_t;
    uint32_t bt = COOP_P1SWORD + 7 * 0xDC, live = vs10e_live() ? 0xFFFFFFFFu : 0xFF808080u;
    char t[64], nm[32]; int k, b = -1, np = vs_nslots(), i;
    if (vs10e_off()) return;
    if (!tt_vs_troll_mode() && !cq43_solo() && !(sv_on() && sv_solo())) {   /* the MVP: the winner in 1 vs 1; with three or four the most knockouts, then the most damage */
        if (np > 2) {
            for (k = 0; k < np && k < VS_MAXP; k++) if (b < 0 || vs4_st[k].kos > vs4_st[b].kos || (vs4_st[k].kos == vs4_st[b].kos && vs4_st[k].dmg > vs4_st[b].dmg)) b = k;
            if (b >= 0 && (vs4_st[b].kos > 0 || vs4_st[b].dmg > 0)) { vs10_name(b, nm, sizeof nm); snprintf(t, sizeof t, "MVP: %s   %d KO   %d DAMAGE", nm, vs4_st[b].kos, vs4_st[b].dmg); }
            else b = -1;
        } else if (sv_on()) {   /* (B19) Survival: the most kills, then elites, then partner revives */
            b = sv_pk[1] > sv_pk[0] || (sv_pk[1] == sv_pk[0] && (sv_elk[1] > sv_elk[0] || (sv_elk[1] == sv_elk[0] && sv_revs[1] > sv_revs[0]))) ? 1 : 0;
            vs10_name(b, nm, sizeof nm); snprintf(t, sizeof t, "MVP: %s   %d KILLS", nm, sv_pk[b]);
        } else { b = tt_vs_res_win & 1; vs10_name(b, nm, sizeof nm); snprintf(t, sizeof t, "MVP: %s   %d DAMAGE", nm, tt_vs_st[b].dmg); }
        if (b >= 0) { vs_res_line(n, tmpl, 90, 394, 460, t, vs10_col(b)); if (logged_t != vs_t) { logged_t = vs_t; tt_dbg("[UI10B] results: %s\n", t); } }
    }
    vs_res_box(n, bt, 90, 426, 460, 28, 0xE0080A10u);
    vs_res_box(n, bt, 90, 426, 460, 2, 0xFF40A0C8u); vs_res_box(n, bt, 90, 452, 460, 2, 0xFF40A0C8u);
    vs_res_box(n, bt, bx[1], 430, 2, 20, 0x8040A0C8u); vs_res_box(n, bt, bx[2], 430, 2, 20, 0x8040A0C8u);
    for (i = 0; i < 3; i++) {
        static const char *const spanish[] = { "A REPETIR", "X CAMBIAR BANDO", "B ELEGIR HEROE" };
        vs_res_line(n, tmpl, (bx[i] + bx[i + 1]) / 2 - 95, 428, 190, tt_mode_text(lab[i], spanish[i]), live);
    }
}

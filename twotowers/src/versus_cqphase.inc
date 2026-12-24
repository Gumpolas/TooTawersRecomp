/* (CQPHASE, jefes43) the battle in five acts, by the clock (the design's 12 minutes scaled to cq_match_ms(), 15 by default):
 *   0 the clash 0-17 %: soldiers only, no champion, no captain        1 the lines -42 %: the captains come
 *   2 the champions -67 %: one hero per side, 0 kills are enough      3 what awakes -83 %: Lurtz leaves his flag; the other side's
 *   hero comes back with twice the health; the losing side first, the other 45 s later        4 the last charge: everybody
 *   attacks, nobody new rises. A match being lost fast goes ahead of the clock (the lower tickets under 45/25/10 % of the
 *   start), one act each 30 s at least. The middle flag held 60 s in a row: that side's next hero 1 minute earlier, once per act.
 *   The foe with all the flags but one for 60 s: 3 veterans (twice the health) for the losers, once in 3 minutes at most.
 * Until act 3 Lurtz holds the flag nearest his base (cq2i_pick) and cannot be brought under 60 % of his health.
 * TT_VS_OLDCQPHASE=1: as before. Log [CQPHASE] */
#define CQPH_VET 6
static uint32_t cqph_epoch, cqph_at, cqph_next, cqph_mid_t, cqph_low_t[2], cqph_low_ok[2], cqph_big_at[2];
static int cqph_idx, cqph_mid_own, cqph_mid_used, cqph_rel, cqph_early[2], cqph_k2[2], cqph_t0, cqph_flips, cqph_own[CQ_MAXPTS], cqph_seen_lz, cqph_near_said;
static struct { uint32_t e, name; int32_t mx; } cqph_vet[CQPH_VET];
static int cqph_on(void)
{
    static int v = -1;
    if (v < 0) { v = !getenv("TT_VS_OLDCQPHASE"); tt_dbg("[CQPHASE] %s\n", v ? "on: the battle in five acts" : "off (TT_VS_OLDCQPHASE)"); }
    return v && cq43_solo() && cq44_simple();
}
static int cqph_live(void) { return cqph_on() && cqph_epoch == cq44_start && !cq29_winner; }
static int cqph_act(void) { return cqph_live() ? cqph_idx : -1; }
static int cqph_held(uint32_t e)   /* Lurtz before his act */
{
    return cqph_live() && !cqph_rel && cqph_idx < 3 && e != coop_first_char && e != coop_p2 && coop_is_lurtz(e) && !cq_party_actor(e);
}
static int cqph_home(int sd)   /* the flag nearest the side's base */
{
    const float *b = cq29_bases[sd ? 0 : 1]; int j, np = cq45_npoints(), k = -1; float d, m = 1e30f;
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) { d = cq29_d2(b, cq29_points[j].p); if (d < m) { m = d; k = j; } }
    return k;
}
static int cqph_middle(void)
{
    int j, np = cq45_npoints(), k = -1; float d, m = 1e30f;
    if (np < 3) return -1;
    for (j = 0; j < np && j < CQ_MAXPTS; ++j) {
        d = fabsf(sqrtf(cq29_d2(cq29_bases[0], cq29_points[j].p)) - sqrtf(cq29_d2(cq29_bases[1], cq29_points[j].p)));
        if (d < m) { m = d; k = j; }
    }
    return k;
}
static void cqph_horn(int boss)
{
    extern int tt_vs_bank_sound(const char *bank, uint32_t id, float vol);
    switch (tt_vs_level_index()) {
    case 4: tt_vs_bank_sound("13AMON1", boss ? 2951u : 2950u, 1.0f); break;
    case 5: tt_vs_bank_sound("14FANG2", 1755u, 1.0f); break;
    case 9: tt_vs_bank_sound("17TOP1", 329u, 1.0f); break;
    case 10: tt_vs_bank_sound("18HOLE1", 2735u, 1.0f); break;
    case 11: tt_vs_bank_sound("20YARD1", 1409u, 1.0f); break;
    }
}
static uint32_t cqph_lurtz(void)
{
    int i;
    for (i = 0; i < coop_nchars; ++i) { uint32_t e = coop_chars[i];
        if (e != coop_first_char && e != coop_p2 && coop_is_lurtz(e) && cq_alive(e) && !cq_party_actor(e)) return e; }
    return 0;
}
static void cqph_enter(int k, uint32_t now, const char *why)
{
    static const char *const en[5] = { "THE CLASH: TAKE THE FLAGS", "THE LINES: THE CAPTAINS COME", "THE CHAMPIONS JOIN THE FIGHT",
        "SOMETHING AWAKES: HEAR THE HORN", "THE LAST CHARGE: ALL ATTACK!" };
    static const char *const es[5] = { "EL CHOQUE: TOMAD LAS BANDERAS", "LAS LINEAS: LLEGAN LOS CAPITANES", "LOS CAMPEONES SALEN A LA LUCHA",
        "ALGO DESPIERTA: SUENA EL CUERNO", "LA ULTIMA CARGA: TODOS AL ATAQUE!" };
    int s;
    tt_dbg("[CQPHASE] t %u act %d (%s): tickets h %d v %d; the act before: %d flag changes in %u s\n", now - cq44_start, k + 1, why,
        cq29_tickets[0], cq29_tickets[1], cqph_flips, (now - cqph_at) / 1000u);
    cqph_idx = k; cqph_at = now; cqph_flips = 0; cqph_mid_used = 0;
    vs_notice_post(tt_mode_text(en[k], es[k]), 3200u, 1, k == 4 ? 0xFF3060FFu : 0xFF40C0FFu, 1);
    cqph_horn(k == 3);
    if (k == 2) for (s = 0; s < 2; ++s) if (!cq13h_e[s]) cq13h_next[s] = now + 4000u;   /* (after the notice) */
    if (k == 3) {   /* the losing side first: fewer tickets, then fewer flags */
        int h = 0, v = 0, j, lose, np = cq45_npoints();
        for (j = 0; j < np && j < CQ_MAXPTS; ++j) { h += cq29_points[j].owner == 1; v += cq29_points[j].owner == -1; }
        lose = cq29_tickets[0] != cq29_tickets[1] ? (cq29_tickets[0] < cq29_tickets[1] ? 1 : 0) : h < v ? 1 : 0;   /* cq_soldier's side: 1 the free folk */
        cqph_big_at[lose] = now + 5000u; cqph_big_at[!lose] = now + 45000u * (cq_match_ms() / 1000u) / 900u + 5000u;
    }
}
static void cqph_big(int s, uint32_t now)   /* the great one of side s (cq_soldier's side) */
{
    int own = s == (cq_player_villain() ? 0 : 1); uint32_t e = 0;
    cqph_big_at[s] = 0;
    if (s == 0 && (e = cqph_lurtz()) != 0) {
        cqph_rel = 1; MEM32(e + 0x2FCu) = MEM32(e + 0x300u);
        vs_notice_post(own ? tt_mode_text("LURTZ CHARGES WITH YOU!", "LURTZ CARGA CONTIGO!") : tt_mode_text("LURTZ ENTERS THE BATTLE!", "LURTZ ENTRA EN BATALLA!"),
            3200u, 1, own ? 0xFF80FF80u : 0xFF3030FFu, 1);
        cqph_horn(1);
    } else if (cq13h_e[s] && cq_alive(cq13h_e[s])) {   /* he stands: his health back, whole */
        e = cq13h_e[s]; MEM32(e + 0x2FCu) = MEM32(e + 0x300u);
        vs_notice_post(own ? tt_mode_text("YOUR HERO RISES AGAIN, STRONG", "TU HEROE RECUPERA TODA SU FUERZA")
            : tt_mode_text("THE ENEMY HERO IS WHOLE AGAIN", "EL HEROE ENEMIGO SE RECUPERA"), 2600u, 0, own ? 0xFF80FF80u : 0xFF3030FFu, 1);
    } else { cqph_k2[s] = 1; cqph_early[s] = 1; cq13h_next[s] = now; }   /* (cq13h_frame raises him, health x2) */
    tt_dbg("[CQPHASE] t %u the great one of side %d: %08X %s\n", now - cq44_start, s, e, e ? coop_nm(e) : "(a hero rises, x2)");
}
static void cqph_veterans(int s, uint32_t now)   /* 3 of the losing side's soldiers with twice the health */
{
    int i, k, n = 0, own = s == (cq_player_villain() ? 0 : 1);
    for (i = 0; i < coop_nchars && n < 3; ++i) {
        uint32_t e = coop_chars[i]; int32_t mx;
        if (!cq_soldier(e, s) || !cq_alive(e) || cq_party_actor(e) || cq_hole_companion(e) || cq_hole_troll(e) || coop_is_lurtz(e) || coop_boss_kind(e)
            || cq10q_taken(e)) continue;
        mx = (int32_t)MEM32(e + 0x300u); if (mx <= 0 || mx > 3000) continue;
        for (k = 0; k < CQPH_VET && cqph_vet[k].e != e; ++k) {}
        if (k < CQPH_VET) continue;
        for (k = 0; k < CQPH_VET && cqph_vet[k].e; ++k) {}
        if (k == CQPH_VET) break;
        cqph_vet[k].e = e; cqph_vet[k].name = MEM32(e + 0x18u); cqph_vet[k].mx = mx;
        MEM32(e + 0x300u) = (uint32_t)(mx * 2); MEM32(e + 0x2FCu) = (uint32_t)(mx * 2); ++n;
    }
    if (!n) return;
    vs_notice_post(own ? tt_mode_text("VETERANS COME TO YOUR AID", "LLEGAN VETERANOS EN TU AYUDA") : tt_mode_text("ENEMY VETERANS COME", "LLEGAN VETERANOS ENEMIGOS"),
        2600u, 0, own ? 0xFF80FF80u : 0xFF3030FFu, 1);
    tt_dbg("[CQPHASE] t %u side %d down to its last flag for 60 s: %d veterans\n", now - cq44_start, s, n);
}
static void cqph_frame(uint32_t now)
{
    int j, k, np, s, low, cnt[2] = { 0, 0 }; uint32_t t, ms; const char *why = "clock";
    if (!cqph_on()) return;
    if (cqph_epoch != cq44_start) {
        cqph_epoch = cq44_start; cqph_at = now; cqph_idx = -1; cqph_mid_t = 0; cqph_mid_own = 0; cqph_mid_used = 0; cqph_rel = 0; cqph_flips = 0;
        cqph_t0 = cq29_tickets[0] > cq29_tickets[1] ? cq29_tickets[0] : cq29_tickets[1]; cqph_near_said = 0;
        for (s = 0; s < 2; ++s) { cqph_low_t[s] = cqph_low_ok[s] = cqph_big_at[s] = 0; cqph_early[s] = cqph_k2[s] = 0; }
        for (j = 0; j < CQ_MAXPTS; ++j) cqph_own[j] = cq29_points[j].owner;
        memset(cqph_vet, 0, sizeof cqph_vet);
        cqph_idx = 0; cqph_next = now + 3500u;   /* (the start's own notices first) */
    }
    if (cq29_winner || vs_state != 0) return;
    if (cqph_next) { if ((int32_t)(now - cqph_next) < 0) return; cqph_next = 0; cqph_enter(0, now, "start"); }
    np = cq45_npoints(); if (np > CQ_MAXPTS) np = CQ_MAXPTS;
    for (j = 0; j < np; ++j) {
        if (cq29_points[j].owner != cqph_own[j]) { cqph_own[j] = cq29_points[j].owner; ++cqph_flips; }
        if (cq29_points[j].owner == 1) ++cnt[1]; else if (cq29_points[j].owner == -1) ++cnt[0];
    }
    ms = cq_match_ms(); t = now - cq44_start;
    {   static const int pc[4] = { 17, 42, 67, 83 };
        for (k = 0; k < 4 && t >= ms / 100u * (uint32_t)pc[k]; ++k) {}
    }
    low = cq29_tickets[0] < cq29_tickets[1] ? cq29_tickets[0] : cq29_tickets[1];
    if (cqph_t0 > 0) { int p = low * 100 / cqph_t0, q = p < 10 ? 4 : p < 25 ? 3 : p < 45 ? 2 : 0; if (q > k) { k = q; why = "tickets"; } }
    if (k > cqph_idx && now - cqph_at >= 30000u * (ms / 1000u) / 900u) cqph_enter(cqph_idx + 1, now, why);
    for (s = 0; s < 2; ++s) if (cqph_big_at[s] && cqph_idx == 3 && (int32_t)(now - cqph_big_at[s]) >= 0) cqph_big(s, now);
    if (cqph_idx == 4 && !cqph_rel) { cqph_rel = 1; cqph_big_at[0] = cqph_big_at[1] = 0; }
    j = cqph_middle();
    if (j >= 0) {
        int o = cq29_points[j].owner;
        if (o != cqph_mid_own || !o) { cqph_mid_own = o; cqph_mid_t = now; }
        else if (!cqph_mid_used && now - cqph_mid_t >= 60000u && cqph_idx >= 1 && cqph_idx <= 3) {
            s = o == 1 ? 1 : 0;
            if (cqph_idx == 1) {   /* the champions' act is still to come: one minute before it at the soonest */
                uint32_t at = ms / 100u * 42u, lead = 60000u * (ms / 1000u) / 900u;
                if (t + lead >= at) { cqph_mid_used = 1; cqph_early[s] = 1; cq13h_next[s] = now; }
            } else { cqph_mid_used = 1; if (!cq13h_e[s] && (int32_t)(cq13h_next[s] - now) > 0) cq13h_next[s] -= 60000u; }
            if (cqph_mid_used) tt_dbg("[CQPHASE] t %u side %d held the middle flag %c 60 s: its hero a minute earlier\n", t, s, 'A' + j);
        }
    }
    for (s = 0; s < 2; ++s) {   /* the foe with all but one */
        if (np >= 4 && cnt[!s] >= np - 1) {
            if (!cqph_low_t[s]) cqph_low_t[s] = now | 1u;
            else if (now - cqph_low_t[s] >= 60000u && (!cqph_low_ok[s] || (int32_t)(now - cqph_low_ok[s]) >= 0)) {
                cqph_low_ok[s] = (now + 180000u) | 1u; cqph_low_t[s] = now | 1u; cqph_veterans(s, now); }
        } else cqph_low_t[s] = 0;
    }
    for (k = 0; k < CQPH_VET; ++k) if (cqph_vet[k].e) {   /* the dead ones: their own health for the next life */
        uint32_t e = cqph_vet[k].e;
        if (!coop_va_ok(e, 0x500u) || MEM32(e + 0x18u) != cqph_vet[k].name) { cqph_vet[k].e = 0; continue; }
        if (cq13h_e[0] == e || cq13h_e[1] == e) { cqph_vet[k].e = 0; continue; }   /* (raised: his health is cq13h's now) */
        if ((int32_t)MEM32(e + 0x2FCu) <= 0 || !cq_alive(e)) {
            if ((int32_t)MEM32(e + 0x300u) == cqph_vet[k].mx * 2) MEM32(e + 0x300u) = (uint32_t)cqph_vet[k].mx;
            cqph_vet[k].e = 0;
        }
    }
    {   uint32_t e = cqph_idx < 3 && !cqph_rel ? cqph_lurtz() : 0;
        if (e) {
            int32_t mx = (int32_t)MEM32(e + 0x300u), hp = (int32_t)MEM32(e + 0x2FCu), fl = mx / 10 * 6;
            if (hp > 0 && hp < fl) MEM32(e + 0x2FCu) = (uint32_t)fl;
            if (!cqph_near_said && !cq_player_villain() && cq_alive(coop_first_char)) {
                float a[3], b[3]; sv26_xyz26(e, a); sv26_xyz26(coop_first_char, b);
                if (cq29_d2(a, b) < 900.0f) { cqph_near_said = 1;
                    vs_notice_post(tt_mode_text("LURTZ GUARDS HIS FLAG: BEWARE", "LURTZ GUARDA SU BANDERA: CUIDADO"), 2600u, 0, 0xFF3060FFu, 1); }
            }
        }
    }
}

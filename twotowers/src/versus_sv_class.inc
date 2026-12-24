/* (SVCLASS) Survival enemy classes, after Conquest's classes (soldier / archer / hero).
 * CQ gives the PLAYER a class at respawn (soldier takes 50 %, archer arrows, hero x2.5 blows).
 * Here the ORCS get one, so a wave is not seventeen copies of the same orc:
 *   0 SOLDADO  the plain orc (most of them early on)
 *   1 BRUTO    +60 % health, +35 % blow, slower blows (x1.5 the gap)
 *   2 VELOZ    -30 % health, -20 % blow, quick blows (x0.6 the gap)
 *   3 VETERANO +25 % health, +15 % blow, from wave 6 only
 * Model variants (uruk archer, berserker, captain), elites (with their traits), the boss and the
 * special roles (carrier, banner, sapper, nemesis, horn, shaman) keep no class: they are distinct already.
 * The class is a hash of the actor and the wave: no state, nothing to reset, the same orc keeps it
 * all wave long (health set at admission and at the wave change through sv_hp_for).
 * A classed orc counts as "taken" for the roles (sv10q_taken): one role per orc.
 * Off: TT_VS_OLDSVCLASS=1.  Log [SVCLASS] with TT_VS_SVLOG. */
static int svcl_told;   /* the classes already announced this match (bits) */
static int svcl_on(void) { return !sv_old24() && sv26_on() && !getenv("TT_VS_OLDSVCLASS"); }
static int svcl_kind(uint32_t e)
{
    int i, r, brute, swift, vet; unsigned h;
    if (svvar_on()) return svvar_class(e);   /* (SVVAR) role schedule replaces the legacy class hash */
    if (!svcl_on() || e < 0x10000u || sv_wave < 2 || e == sv_boss_e) return 0;
    if (e == sv9d_car || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || e == sv10o_e) return 0;
    i = sv_find(e);
    if (i < 0 || sv_f[i].elite) return 0;
    if (sv_variant_actor25(e) != 0) return 0;
    if (sv42_boss_on() && (e == sv42_boss_actor || e == sv42_escort_actor[0] || e == sv42_escort_actor[1]
        || e == sv42_escort_actor[2] || e == sv42_escort_actor[3])) return 0;
    brute = 12 + 3 * sv_wave; if (brute > 25) brute = 25;
    swift = 12 + 3 * sv_wave; if (swift > 25) swift = 25;
    vet = sv_wave >= 6 ? (sv_wave - 5) * 3 : 0; if (vet > 15) vet = 15;
    if (!getenv("TT_VS_OLDSVTHREAT")) {   /* (jefes23 SVTHREAT) more brutes and veterans as the run goes: brute 14+4/wave
        * (at most 32), swift 12+3/wave (at most 22), veterans from the 4th wave played (+5 a wave, at most 25) */
        int p = sv_wave - sv_base; if (p < 1) p = 1;
        brute = 14 + 4 * p; if (brute > 32) brute = 32;
        swift = 12 + 3 * p; if (swift > 22) swift = 22;
        vet = p >= 4 ? 5 * (p - 3) : 0; if (vet > 25) vet = 25;
    }
    h = (((e >> 4) * 2246822519u) ^ ((unsigned)sv_wave * 3266489917u) ^ 0x5F356495u);
    h ^= h >> 15; h *= 2654435761u; h ^= h >> 13;
    r = (int)(h % 100u);
    if (r < brute) return 1;
    if (r < brute + swift) return 2;
    if (r < brute + swift + vet) return 3;
    return 0;
}
static float svcl_hp_mult(uint32_t e)
{
    if (!getenv("TT_VS_OLDSVWARG") && coop_va_ok(e, 0x500u) && (MEM32(e + 0x2F0u) == 0xBu || MEM32(e + 0x2F0u) == 0x5Eu)) return 0.35f;   /* (SVWARG) quick and frail */
    { float bm = svbm_hp(e); if (bm > 0.0f) return bm; }   /* (SVBOMB) a light soldier's health */
    if (!getenv("TT_VS_OLDSVCAPT") && sv50_row(e) == 7) return 1.9f;   /* (SVCAPT) a captain stands over the Uruks: he came in with less life than one */
    switch (svcl_kind(e)) { case 1: return 1.6f; case 2: return 0.7f; case 3: return 1.25f; default: return 1.0f; }
}
static float svcl_dmg_mult(uint32_t e)
{
    switch (svcl_kind(e)) { case 1: return 1.35f; case 2: return 0.8f; case 3: return 1.15f; default: return 1.0f; }
}
static uint32_t svcl_gap(uint32_t e, uint32_t gap)   /* the blow cadence */
{
    uint32_t g = gap;
    switch (svcl_kind(e)) {
    case 1: g = gap * 3u / 2u; if (g > 2200u) g = 2200u; break;
    case 2: g = gap * 3u / 5u; if (g < 600u) g = 600u; break;
    default: break;
    }
    return g;
}
static void svcl_label(uint32_t e, int x, int y, int slot, uint32_t tmpl)   /* the class over the bar (no trait there) */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els; static int tried;
    static const uint32_t col[4] = { 0, 0xFF4080FFu, 0xFFFFE040u, 0xFFC0C0C0u };   /* orange, cyan, silver (ABGR) */
    static const char *const en[4] = { "", "BRUTE", "SWIFT", "VETERAN" };
    static const char *const es[4] = { "", "BRUTO", "VELOZ", "VETERANO" };
    int k = svcl_kind(e); uint32_t el;
    if (k <= 0 || slot < 0 || slot >= 6 || !coop_va_ok(tmpl, 0xDCu) || sv9f_trait(e) >= 0) return;
    if (!tried) { tried = 1; els = xbox_ContiguousAlloc(6u * 0xDCu, 16u); }
    if (!els) return;
    if (!(svcl_told & (1 << k))) {
        static const char *const ten[4] = { "", "BRUTE: TOUGH, HITS HARD, SLOW", "SWIFT: FRAIL BUT QUICK", "VETERAN: TOUGHER ORC" };
        static const char *const tes[4] = { "", "BRUTO: AGUANTA Y PEGA FUERTE, LENTO", "VELOZ: DEBIL PERO RAPIDO", "VETERANO: ORCO CURTIDO" };
        svcl_told |= 1 << k;
        vs_notice_post(tt_mode_text(ten[k], tes[k]), 1800u, 0, col[k], 1);
        if (getenv("TT_VS_SVLOG")) tt_dbg("[SVCLASS] class %d seen on %08X wave %d hp %d/%d\n", k, e, sv_wave, (int)MEM32(e + 0x2FC), (int)MEM32(e + 0x300));
    }
    el = els + (uint32_t)slot * 0xDCu;
    coop_el_copy(el, tmpl);
    MEM32(el + 8) = (uint32_t)(x - 28); MEM32(el + 0xC) = (uint32_t)(y - 19);
    MEM32(el + 0x10) = 100u; MEM32(el + 0x14) = 18u; MEM32(el + 0x20) = col[k];
    coop_el_text(el, tt_mode_text(en[k], es[k]));
    MEM8(el + 0x24) = 1; coop_el_draw(el);
}
static void svcl_wave_log(void)   /* how the wave came out, once a wave */
{
    static int wave = -1; static unsigned lv = ~0u;
    int i, n[4] = { 0, 0, 0, 0 };
    if (!getenv("TT_VS_SVLOG") || !svcl_on() || (wave == sv_wave && lv == coop_level_n)) return;
    wave = sv_wave; lv = coop_level_n;
    for (i = 0; i < sv_nf; i++) n[svcl_kind(sv_f[i].e)]++;
    tt_dbg("[SVCLASS] wave %d: soldier %d brute %d swift %d veteran %d (of %d)\n", sv_wave, n[0], n[1], n[2], n[3], sv_nf);
}

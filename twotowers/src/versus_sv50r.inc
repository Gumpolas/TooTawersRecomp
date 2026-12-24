/* (SV50R) the table of the 50 rounds: who comes, who is the boss. One place for all of it. Only in Amon Hen, where versus_sv50.inc
 * brings the bodies; TT_VS_OLDSV50=1: as before. Kinds: the rows of sv50_kinds (0 orc, 1 lesser orc, 2 orc with shield, 3 berserker,
 * 4 troll, 5 scout, 6 uruk, 7 captain, 8 bomber, 9 warg, 10 wraith, 11 Moria's troll, 12 crossbow, 13 orc archer), 14 Lurtz.
 * A quota above 0 is a share of the troop; below 0, that many in the whole round and before the rest. The hardness (how many,
 * health, blows) stays with SVHARD: the number wanted is its number, weighed by how hard each kind is. After 50: the ten blocks
 * again, none repeated before all have come, and the last round each 25. */
#define SV50R_LURTZ 14
typedef struct { signed char boss; unsigned char hits; const char *bes, *ben; struct { signed char k, n; } q[5]; const char *tes, *ten; } Sv50Round;
static const Sv50Round sv50r_tab[50] = {
    {-1,0,"","",{{5,1}},"EXPLORADORES","SCOUTS"},   /* 1 */
    {-1,0,"","",{{5,1},{6,1}},"EXPLORADORES Y URUKS","SCOUTS AND URUKS"},   /* 2 */
    {-1,0,"","",{{5,4},{6,3},{12,2}},"LLEGAN LOS BALLESTEROS","THE CROSSBOWS COME"},   /* 3 */
    {6,28,"UGLUK","UGLUK",{{6,3},{5,4},{12,1}},"",""},   /* 4 */
    {3,80,"MANO BLANCA","WHITE HAND",{{5,2},{6,2}},"",""},   /* 5 */
    {-1,0,"","",{{5,1}},"EXPLORADORES POR DOS LADOS","SCOUTS FROM TWO SIDES"},   /* 6 */
    {-1,0,"","",{{6,3},{12,1}},"URUKS Y BALLESTEROS","URUKS AND CROSSBOWS"},   /* 7 */
    {-1,0,"","",{{8,-2},{6,2},{5,3}},"LLEVAN BOMBAS","THEY CARRY BOMBS"},   /* 8 */
    {0,24,"GRISHNAKH","GRISHNAKH",{{0,3},{5,2}},"",""},   /* 9 */
    {14,48,"LURTZ","LURTZ",{{6,2},{5,2},{12,1}},"",""},   /* 10 */
    {-1,0,"","",{{1,1}},"ORCOS DE MORIA","ORCS OF MORIA"},   /* 11 */
    {-1,0,"","",{{1,1},{2,1}},"ORCOS CON ESCUDO","ORCS WITH SHIELDS"},   /* 12 */
    {-1,0,"","",{{13,2},{0,3},{1,2}},"ARQUEROS Y GUERREROS","ARCHERS AND WARRIORS"},   /* 13 */
    {2,30,"EL CHAMAN","THE SHAMAN",{{1,4},{0,2},{13,1}},"",""},   /* 14 */
    {11,60,"TROLL DE MORIA","TROLL OF MORIA",{{1,3},{13,1}},"",""},   /* 15 */
    {-1,0,"","",{{2,1},{0,1}},"ORCOS DE MORDOR","ORCS OF MORDOR"},   /* 16 */
    {-1,0,"","",{{0,3},{13,1}},"GUERREROS Y ARQUEROS","WARRIORS AND ARCHERS"},   /* 17 */
    {10,32,"UN NAZGUL","A NAZGUL",{{0,3},{13,1}},"",""},   /* 18 */
    {-1,0,"","",{{2,2},{13,1}},"MURO DE ESCUDOS","SHIELD WALL"},   /* 19 */
    {10,36,"DOS NAZGUL","TWO NAZGUL",{{10,-1},{2,2},{0,1}},"",""},   /* 20 */
    {-1,0,"","",{{6,4},{12,1}},"LOS URUKS DE ISENGARD","THE URUKS OF ISENGARD"},   /* 21 */
    {-1,0,"","",{{7,-1},{6,4},{5,1}},"MANDA UN CAPITAN","A CAPTAIN LEADS"},   /* 22 */
    {-1,0,"","",{{8,-3},{12,2},{5,2}},"BOMBAS Y BALLESTAS","BOMBS AND CROSSBOWS"},   /* 23 */
    {-1,0,"","",{{3,1}},"BERSERKERS","BERSERKERS"},   /* 24 */
    {7,44,"CAPITANES DE SARUMAN","SARUMAN'S CAPTAINS",{{7,-1},{8,-1},{6,3},{3,1}},"",""},   /* 25 */
    {-1,0,"","",{{9,1}},"HUARGOS","WARGS"},   /* 26 */
    {-1,0,"","",{{9,1},{5,1}},"HUARGOS Y EXPLORADORES","WARGS AND SCOUTS"},   /* 27 */
    {-1,0,"","",{{9,2},{13,1}},"LA CAZA DE LOS HUARGOS","THE WARG HUNT"},   /* 28 */
    {-1,0,"","",{{9,2},{5,2},{12,1}},"HUARGOS Y BALLESTAS","WARGS AND CROSSBOWS"},   /* 29 */
    {3,44,"HERMANOS BERSERKER","BERSERKER BROTHERS",{{3,-1},{9,2},{5,1}},"",""},   /* 30 */
    {-1,0,"","",{{0,4},{3,1}},"ORCOS Y BERSERKERS","ORCS AND BERSERKERS"},   /* 31 */
    {6,42,"MAUHUR","MAUHUR",{{6,4},{3,1},{12,1}},"",""},   /* 32 */
    {4,48,"TROLL DE FANGORN","TROLL OF FANGORN",{{0,3},{13,1}},"",""},   /* 33 */
    {-1,0,"","",{{5,2},{12,1},{3,1}},"SOMBRAS EN EL BOSQUE","SHADOWS IN THE WOODS"},   /* 34 */
    {7,52,"CAPITAN DEL CUERNO","CAPTAIN OF THE HORN",{{7,-1},{3,1},{0,2}},"",""},   /* 35 */
    {-1,0,"","",{{1,1}},"LA MAREA DE MORIA","THE TIDE OF MORIA"},   /* 36 */
    {-1,0,"","",{{2,2},{13,1}},"ESCUDOS Y ARQUEROS","SHIELDS AND ARCHERS"},   /* 37 */
    {4,56,"TROLL DE GUERRA","WAR TROLL",{{1,3},{13,1}},"",""},   /* 38 */
    {2,42,"EL GRAN CHAMAN","THE HIGH SHAMAN",{{0,4},{2,1}},"",""},   /* 39 */
    {11,58,"LOS DOS TROLLS","THE TWO TROLLS",{{4,-1},{1,1}},"",""},   /* 40 */
    {-1,0,"","",{{0,2},{2,2},{13,1}},"EL EJERCITO DE MORDOR","THE ARMY OF MORDOR"},   /* 41 */
    {10,50,"EL NAZGUL","THE NAZGUL",{{0,2},{2,1},{13,1}},"",""},   /* 42 */
    {0,42,"SHAGRAT Y GORBAG","SHAGRAT AND GORBAG",{{7,-1},{0,3},{2,2}},"",""},   /* 43 */
    {-1,0,"","",{{1,3},{0,2},{2,2},{13,1}},"LA HORDA","THE HORDE"},   /* 44 */
    {10,42,"TRES NAZGUL","THREE NAZGUL",{{10,-2},{0,1}},"",""},   /* 45 */
    {14,62,"LURTZ HA VUELTO","LURTZ IS BACK",{{6,3},{3,1},{12,1}},"",""},   /* 46 */
    {-1,0,"","",{{0,3},{1,2},{6,2},{3,1},{2,1}},"LA ULTIMA HORDA","THE LAST HORDE"},   /* 47 */
    {11,64,"TERROR DE LAS MINAS","TERROR OF THE MINES",{{7,-1},{3,2},{2,1}},"",""},   /* 48 */
    {-1,0,"","",{{7,-2},{4,-1},{3,2},{6,1}},"LOS CAMPEONES","THE CHAMPIONS"},   /* 49 */
    {10,84,"SENOR DE LOS NAZGUL","LORD OF THE NAZGUL",{{10,-2},{11,-1},{7,-1},{3,1}},"",""},   /* 50 */
};
static const signed char sv50r_fb[15] = {6, 0, 0, 6, 11, 12, 5, 3, 12, 5, 7, 4, 5, 12, 7};   /* a body that did not come: this one instead */
static const float sv50r_hard[15] = {1.0f, 0.9f, 1.4f, 2.6f, 8.0f, 1.0f, 1.2f, 3.0f, 1.4f, 1.6f, 6.0f, 9.0f, 1.2f, 1.1f, 9.0f};
static int sv50r_wave = -1, sv50r_down[15], sv50r_act[15], sv50r_free[15], sv50r_last = -1, sv50r_any;
static uint32_t sv50r_t, sv50r_in_t;
static int32_t sv50b_partner_hp(uint32_t e); static int sv50b_quota(int i, int n), sv50b_late(uint32_t now), sv50b_row(void); static void sv50b_killed(uint32_t e);   /* (SV50BOSS) versus_sv50b.inc */
static int sv50r_on(void) { return sv50_live() && !sv_evil(); }
static const Sv50Round *sv50r_row(int w)
{
    int b;
    if (w < 1) w = 1;
    if (w <= 50) return &sv50r_tab[w - 1];
    if (w % 25 == 0) return &sv50r_tab[49];
    b = (w - 51) / 5;
    return &sv50r_tab[((3 + 7 * b) % 10) * 5 + (w - 51) % 5];
}
static int sv50r_res(int k)
{
    int n;
    for (n = 0; n < 8 && k >= 0; ++n) { if (k == SV50R_LURTZ ? svlz_on() : sv50_in_file[k]) return k; k = sv50r_fb[k]; }
    return 5;
}
static int sv50r_boss(int w) { return sv50r_on() ? sv50r_row(w)->boss >= 0 : -1; }   /* -1 the table does not apply */
static int sv50r_boss_k(void) { const Sv50Round *r = sv50r_row(sv_wave); return !sv50r_on() || r->boss < 0 ? -1 : sv50r_res(r->boss); }
static int sv50r_lurtz(void) { return !sv50r_on() || sv50r_boss_k() == SV50R_LURTZ; }
static const char *sv50r_boss_name(void) { const Sv50Round *r = sv50r_row(sv_wave); return !sv50r_on() || r->boss < 0 ? NULL : tt_mode_text(r->ben, r->bes); }
static const char *sv50r_title(void) { const Sv50Round *r = sv50r_row(sv_wave); return !sv50r_on() || !r->tes[0] ? NULL : tt_mode_text(r->ten, r->tes); }
static int sv50r_zone(int w) { return w >= 11 ? 3 : w >= 6 ? 2 : 1; }
static int sv50r_kind(uint32_t e) { return coop_is_lurtz(e) ? SV50R_LURTZ : sv50_row(e); }
/* a boss of another level: his own moves, not the boss sets made for the uruk's body */
static int sv50r_own_boss(uint32_t e) { int k = sv50r_on() ? sv50_row(e) : -1; return k >= 0 && sv50_kinds[k].level != NULL; }
/* a wraith or a troll who is not THE boss: a big one all the same */
static int sv50r_big(uint32_t e) { int k = sv50r_on() ? sv50_row(e) : -1; return k == 4 || k == 10 || k == 11; }
static int32_t sv50r_boss_hp(uint32_t e)
{
    const Sv50Round *r = sv50r_row(sv_wave); int32_t h;
    if (!sv50r_on()) return 0;
    if (e == sv_boss_e && r->boss >= 0) h = r->hits * 40;
    else if (sv50r_big(e)) h = (sv_wave >= 40 ? 34 : 24) * 40;
    else if ((h = sv50b_partner_hp(e)) <= 0) return 0;
    if (sv_wave > 50) h += h * (sv_wave - 50) * 3 / 100;
    return sv_solo() ? h : h * 8 / 5;
}
static float sv50r_late(int blows) { int p = sv50r_on() && sv_wave > 50 ? sv_wave - 50 : 0; float m = 1.0f + 0.03f * (float)p; return blows && m > 2.5f ? 2.5f : m; }
/* (SV50EYE) past round 50 the Eye weighs on the heroes too: -1.5 % of their blows a round (half at most), -2 % of the
   shield of Rohan (30 % left at least); TT_VS_OLDSV50EYE=1 as before */
static int sv50r_past(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_OLDSV50EYE") == NULL; return v && sv50r_on() && sv_wave > 50 ? sv_wave - 50 : 0; }
static float sv50r_mine(void) { float m = 1.0f - 0.015f * (float)sv50r_past(); return m < 0.5f ? 0.5f : m; }
static float sv50r_shield(void) { float m = 1.0f - 0.02f * (float)sv50r_past(); return m < 0.3f ? 0.3f : m; }
static int32_t sv50r_eye(uint32_t e, int32_t last, int32_t h)   /* the health a blow leaves him, the weight on the hero counted */
{
    static unsigned n; int32_t back = (int32_t)((float)(last - h) * (1.0f - sv50r_mine()));
    if (back <= 0) return h;
    h += back; MEM32(e + 0x2FCu) = (uint32_t)h;
    if (n++ < 12u || n % 200u == 0) tt_dbg("[SV50EYE] wave %d %08X: the blow gives back %d, hp %d (x%.2f) n %u\n", sv_wave, e, back, h, sv50r_mine(), n);
    return h;
}
static void sv50r_begin(void)   /* the wave has begun: the numbers, in sight */
{
    char t[64]; int p = sv50r_past();
    if (!p) return;
    snprintf(t, sizeof t, tt_mode_text("THE EYE WEIGHS: THEM +%d%%, YOU -%d%%", "EL OJO TE PESA: ELLOS +%d%%, TU -%d%%"), 3 * p, (int)(100.0f * (1.0f - sv50r_mine()) + 0.5f));
    vs_notice_post(t, 3500u, 0, 0xFF3060FFu, 1);
    tt_dbg("[SV50EYE] wave %d: foes' blows x%.2f, their life x%.2f, heroes' blows x%.2f, shield x%.2f\n", sv_wave, sv50r_late(1), sv50r_late(0), sv50r_mine(), sv50r_shield());
}
/* (SV50GAP) the rest after a round: 20 s, 30 after a boss, 40 before the two hard blocks' bosses, 60 before the last one */
static uint32_t sv50r_gap(void)
{
    static int v = -1; if (v < 0) v = getenv("TT_VS_OLDSV50GAP") == NULL;
    if (!v || !sv50r_on()) return 0;
    return sv_wave == 49 ? 60000u : sv_wave == 24 || sv_wave == 39 ? 40000u : sv50r_row(sv_wave)->boss >= 0 ? 30000u : 20000u;
}
/* the wave's number: SVHARD's, by the hardness of who comes (at the end of sv_pick_wave) */
static void sv50r_pick_wave(void)
{
    const Sv50Round *r = sv50r_row(sv_wave); float sum = 0, w = 0; int i, abs_n = 0, was = sv_need, top; char b[160]; int n = 0;
    if (!sv50r_on()) return;
    sv50r_wave = sv_wave; memset(sv50r_down, 0, sizeof sv50r_down); sv50r_t = 0; sv50r_any = 0; sv50r_in_t = coop_now();
    if (r->boss >= 0 && !getenv("TT_VS_SVMOD")) sv_mod = sv_lastmod = SVM_PLAIN;   /* his round is his: no other twist */
    b[0] = 0;
    for (i = 0; i < 5 && r->q[i].n; ++i) { int k = sv50r_res(r->q[i].k);
        n += snprintf(b + n, sizeof b - (size_t)n, " %s %d", sv50_kinds[k].rec, r->q[i].n);
        if (r->q[i].n < 0) abs_n -= r->q[i].n; else { sum += (float)r->q[i].n; w += (float)r->q[i].n * sv50r_hard[k]; } }
    if (!getenv("TT_VS_SVNEED")) {
        top = sv_need;
        if (sv_wave > 50) { top = (int)((float)sv_need * 288.0f / (float)(6 * sv_wave - 12)) + (sv_wave - 50) / 2; if (top > sv_need) top = sv_need; }   /* past 50 the strength climbs, not the crowd */
        if (sum > 0) top = (int)((float)top / (w / sum) + 0.5f);
        if (r->boss >= 0) top = (top + 1) / 2 + 1;
        sv_need = top + abs_n;
        if (sv_need < 6) sv_need = 6;
    }
    tt_dbg("[SV50R] wave %d: %s%s; boss %d; kinds%s; %d kills (SVHARD's %d)\n", sv_wave, r->boss >= 0 ? "boss " : "", r->boss >= 0 ? r->bes : r->tes, sv50r_boss_k(), b, sv_need, was);
}
static void sv50r_killed(uint32_t e) { int k = sv50r_on() ? sv50r_kind(e) : -1; if (k >= 0) { sv50r_down[k]++; sv50r_t = 0; } sv50b_killed(e); }
static void sv50r_admitted(uint32_t e)
{
    int k = sv50r_on() ? sv50r_kind(e) : -1;
    if (k < 0) return;
    sv50r_t = 0; sv50r_any = 0; sv50r_in_t = coop_now();
    tt_dbg("[SV50R] in: wave %d %s (%s) %08X hp %d\n", sv_wave, k == SV50R_LURTZ ? "Lurtz" : sv50_kinds[k].rec, svvar_model_name[svvar_model(e)], e, (int32_t)MEM32(e + 0x2FCu));
}
/* the kind whose turn it is, or -1 nobody's */
static int sv50r_want(uint32_t now)
{
    const Sv50Round *r = sv50r_row(sv_wave); sv26_enemy26 *s; int i, k, bk = sv50r_boss_k(), best = -1, tot = 0; float sum = 0, bd = -1e9f;
    if (sv50r_t == now) return sv50r_last;
    sv50r_t = now; sv50r_last = -1;
    {   int z = sv50r_zone(sv_wave);   /* started from a late round: its zones open from the first second */
        if (z > sv26_total26()) z = sv26_total26();
        if (z > sv26_open26 && sv30_gatefree()) { tt_dbg("[SV50R] wave %d: zones %d -> %d\n", sv_wave, sv26_open26, z); sv26_open26 = z; } }
    memset(sv50r_act, 0, sizeof sv50r_act); memset(sv50r_free, 0, sizeof sv50r_free);
    for (s = sv26_enemies26; s; s = s->next) {
        k = sv50r_kind(s->e); if (k < 0) continue;
        if (sv26_active(s->e)) sv50r_act[k]++;
        else if (s->state != SV26_ACTIVE && s->badput < 2 && (!s->dead || now - s->dead >= 2500u)) sv50r_free[k]++;
    }
    if (!getenv("TT_VS_OLDSVROLE")) {   /* (SVROLE) three with bows at once, four from round 31; 15 s without a kill: as many as come */
        static int k0 = -1, w0 = -1; static uint32_t kt; if (k0 != sv_kills || w0 != sv_wave) { k0 = sv_kills; w0 = sv_wave; kt = now; }
        if (sv50r_act[12] + sv50r_act[13] >= (sv_wave >= 31 ? 4 : 3) && now - kt < 15000u) sv50r_free[12] = sv50r_free[13] = 0; }
    if (sv26_count() < 2 && now - sv50r_in_t > 12000u) { if (!sv50r_any) tt_dbg("[SV50R] wave %d: nobody in for 12 s: anyone\n", sv_wave); sv50r_any = 1; }
    if (sv_boss_required && !sv_boss_e && bk >= 0 && !sv50b_late(now) && now - sv_boss_t0 < 15000u + (sv50b_row() == 32 ? 14000u : 0u)) {   /* he first */
        if (sv50r_act[bk]) return -1;
        if (sv50r_free[bk]) return sv50r_last = bk;
    }
    for (i = 0; i < 5 && r->q[i].n; ++i) if (r->q[i].n < 0) {
        k = sv50r_res(r->q[i].k);
        if (sv50r_free[k] && sv50r_down[k] + sv50r_act[k] < sv50b_quota(i, -r->q[i].n) + (k == bk)) return sv50r_last = k;
    }
    for (i = 0; i < 5 && r->q[i].n; ++i) if (r->q[i].n > 0) { k = sv50r_res(r->q[i].k); sum += (float)r->q[i].n; tot += sv50r_down[k] + sv50r_act[k]; }
    for (i = 0; i < 5 && r->q[i].n; ++i) if (r->q[i].n > 0) { float d;
        k = sv50r_res(r->q[i].k); if (!sv50r_free[k]) continue;
        d = (float)r->q[i].n / sum * (float)(tot + 1) - (float)(sv50r_down[k] + sv50r_act[k]);
        if (d > bd) { bd = d; best = k; } }
    return sv50r_last = best;
}
static int sv50r_allow(uint32_t e)
{
    if (!sv50r_on()) return 1;
    { int w = sv50r_want(coop_now()); return sv50r_any || (w >= 0 && sv50r_kind(e) == w); }
}
/* the boss is one of his kind; after 15 s without him, whoever there is */
static int sv50r_boss_ok(uint32_t e, uint32_t now)
{
    int bk = sv50r_on() ? sv50r_boss_k() : -1;
    if (bk >= 0 && sv50b_late(now)) return 0;
    return bk < 0 || sv50r_kind(e) == bk || now - sv_boss_t0 > 20000u;
}
/* -2 the table does not apply; else what svvar_refill answers */
static int sv50r_refill(uint32_t now)
{
    sv26_enemy26 *s; int k, r, n = 0;
    if (!sv50r_on()) return -2;
    k = sv50r_want(now);
    if (k < 0 || k == SV50R_LURTZ) return 0;
    for (s = sv26_enemies26; s && n < 4; s = s->next) {
        if (s->state == SV26_ACTIVE || s->badput >= 2 || sv50_row(s->e) != k || (s->dead && now - s->dead < 2500u)) continue;
        ++n; r = sv26_admit(s, now);
        if (r) return r;
    }
    return 0;
}

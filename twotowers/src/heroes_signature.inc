/* heroes_signature.inc -- (2.0.7) what makes each extra hero his own beyond his numbers: his bought combos carry his mark
 * (light, embers) where they land, and in the game's own Perfect mode (the skill bar past Perfect) they let loose his
 * power, one for each blow that lands. No new button and nothing new on the screen: the bar the game always had.
 *   QUAKE   every foe near thrown down            CRY     every foe near stopped by it
 *   HEAL    health for him and his partner        FIRE    a burst of fire round him
 *   VOLLEY  arrows rain on the foes near          FURY    Perfect mode lasts longer
 * The campaign and co-op only (extras2_on, by cmb_fx). Decided inside the game's step by the game's clock: the same on
 * both machines online. TT_NOSIGNATURE=1: none; TT_SIGTEST=1: as if always in Perfect mode (testing) */
enum { SIG_NONE, SIG_QUAKE, SIG_CRY, SIG_HEAL, SIG_FIRE, SIG_VOLLEY, SIG_FURY };
enum { MK_NONE, MK_LIGHT = 0x135, MK_EMBERS = 16, MK_FLAME = 4 };
static const struct { const char *who; unsigned char power; unsigned short mark; float r; unsigned char pct; signed char voice; } s_sig[] = {
    { "boromir",      SIG_CRY,    MK_NONE,   13.0f,  0, 3 },
    { "eomer",        SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "rohanwarrior", SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "rohanarcher",  SIG_VOLLEY, MK_NONE,  16.0f,  0, 3 },
    { "elrond",       SIG_HEAL,   MK_LIGHT,  0.0f,  0, 3 },
    { "elvenwarrior", SIG_FURY,   MK_LIGHT,  0.0f,  0, 3 },
    { "elfarcher",    SIG_VOLLEY, MK_LIGHT, 16.0f,  0, 3 },
    { "frodo",        SIG_CRY,    MK_LIGHT,  11.0f,  0, 3 },
    { "lurtz",        SIG_QUAKE,  MK_NONE,   11.0f, 40, 3 },
    { "sauron",       SIG_QUAKE,  MK_LIGHT, 14.0f, 60, 3 },
    { "uruk",         SIG_FIRE,   MK_EMBERS, 10.0f, 60, 3 },
    { "saruman",      SIG_QUAKE,  MK_LIGHT,  12.0f, 40, 3 },
    { "urukcap",      SIG_CRY,    MK_NONE,   12.0f,  0, 3 },
    { "urukhai",      SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "scout",        SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "urukarcher",   SIG_VOLLEY, MK_NONE,  16.0f,  0, 3 },
    { "nazgul",       SIG_CRY,    MK_LIGHT,  13.0f,  0, 3 },
    { "orc",          SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "orcmelee",     SIG_CRY,    MK_NONE,   10.0f,  0, 3 },
    { "goblin",       SIG_FURY,   MK_NONE,   0.0f,  0, 3 },
    { "goblinshield", SIG_QUAKE,  MK_NONE,    9.0f, 20, 3 },
    { "orcarcher",    SIG_VOLLEY, MK_NONE,  16.0f,  0, 3 },
    { "bomber",       SIG_FIRE,   MK_EMBERS, 10.0f, 80, 3 },
    { "gandalf",      SIG_QUAKE,  MK_LIGHT,  12.0f, 30, 3 },
    { "gandalfwhite", SIG_HEAL,   MK_LIGHT,  0.0f,  0, 3 },
    { "ent",          SIG_QUAKE,  MK_NONE,   13.0f, 40, 5 },
    { "troll",        SIG_QUAKE,  MK_NONE,   13.0f, 40, 3 },
    { "troll2",       SIG_QUAKE,  MK_NONE,   13.0f, 40, 3 },
};
#define SIG_OK(p) ((p) >= 0x80000000u && (p) < 0x83FFF000u)
static int fx_free(void);
static struct { uint32_t owner, victim, due; int i, w, dmg, power; } s_sig_due[2];
/* the power is the move's, not the blow's: in Perfect a bought combo that comes to its strike (280 ms in) gives it whether
 * or not somebody stands there; once a move, and 3.5 s of rest between one and the next */
static struct { uint32_t who, ms, rest, cry; int slot, done, perfect; } s_sig_move[2];
static int sig_of(int g)
{
    int i;
    if (g < 0 || g >= N_SKINS || getenv("TT_NOSIGNATURE")) return -1;
    for (i = 0; i < (int)(sizeof s_sig / sizeof s_sig[0]); i++) if (!strcmp(s_sig[i].who, s_skins[g].name)) return i;
    return -1;
}
/* a bought blow of guest g's landed (once a blow): noted here, inside the game's damage, and done on its next step */
static void sig_note(int w, int g, uint32_t owner, uint32_t victim, uint32_t dmg)
{
    extern int tt_sig_perfect(int w, float more);
    int i = sig_of(g);
    if (i < 0) return;
    s_sig_due[w].owner = owner; s_sig_due[w].victim = victim; s_sig_due[w].i = i; s_sig_due[w].w = w; s_sig_due[w].dmg = (int)dmg;
    s_sig_due[w].power = tt_sig_perfect(w, 0.0f) && !s_sig_move[w].done && (int32_t)(tt_sim_tick() - s_sig_move[w].rest) >= 0;
    s_sig_due[w].due = tt_sim_tick() | 1u;
    if (s_sig_due[w].power) { s_sig_move[w].done = 1; s_sig_move[w].rest = tt_sim_tick() + 3500u; }
}
static int cmb_slot(uint32_t a, uint32_t *ms);
static void sig_part(uint32_t id, float x, float y, float z);
static void sig_move(int w)
{
    extern uint32_t coop_p2_actor(void); extern const char *tt_coop_p2_char_now;
    uint32_t a = w ? coop_p2_actor() : G32(0x43B15Cu), ms = 0; int s, g;
    if (s_sig_move[w].who != a) { s_sig_move[w].who = a; s_sig_move[w].slot = -1; s_sig_move[w].rest = s_sig_move[w].cry = tt_sim_tick(); s_sig_move[w].perfect = 0; }
    if (!SIG_OK(a) || G8(0x43BABCu) || !extras2_on() || (int)G32(a + 0x2FC) <= 0) return;
    g = w ? (tt_coop_p2_char_now ? skin_by_name(tt_coop_p2_char_now) : -1) : G8(HERO_BYTE) == 4 ? s_guest : -1;
    {   /* the moment he enters Perfect: his war cry and his own light (8 s at least between two) */
        extern int tt_sig_perfect(int w, float more), tt_vs_voice(const char *who, int slot, float vol);
        int i = sig_of(g), p = i >= 0 && tt_sig_perfect(w, 0.0f);
        if (p && !s_sig_move[w].perfect && (int32_t)(tt_sim_tick() - s_sig_move[w].cry) >= 0) {
            s_sig_move[w].cry = tt_sim_tick() + 8000u;
            sig_part(s_sig[i].mark ? s_sig[i].mark : MK_LIGHT, GF(a + 0xF0), GF(a + 0xF4), GF(a + 0xF8) + 3.0f);
            tt_vs_voice(s_skins[g].name, s_sig[i].voice, 0.9f);
            { static int seen; if (seen++ < 20) tt_dbg("[SIG] P%d %s enters Perfect\n", w + 1, s_sig[i].who); }
        }
        s_sig_move[w].perfect = p;
    }
    if ((s = cmb_slot(a, &ms)) < 0) return;
    if (s != s_sig_move[w].slot || ms < s_sig_move[w].ms) s_sig_move[w].done = 0;
    s_sig_move[w].slot = s; s_sig_move[w].ms = ms;
    if ((s != 193 && s != 191 && s != 35 && s != 54 && s != 48) || ms < 280u || s_sig_move[w].done || s_sig_due[w].due) return;
    sig_note(w, g, a, 0, 240u);
    s_sig_move[w].done = 1;
}
static void sig_part(uint32_t id, float x, float y, float z)
{
    uint32_t sc = (tt_guest_esp() - 0x3000u) & ~0xFu, args[4]; int q;
    if (fx_free() <= 0) return;
    for (q = 0; q < 16; q++) GF(sc + 0x40 + 4 * q) = (q % 5) ? 0.0f : 1.0f;
    GF(sc) = x; GF(sc + 4) = y; GF(sc + 8) = z; GF(sc + 12) = 1.0f;
    args[0] = id; args[1] = sc; args[2] = sc + 0x40; args[3] = fbits(-1.0f);
    tt_gcall(0x0008E470u, 0, 4, args);
}
void tt_sig_light(uint32_t who) { if (SIG_OK(who)) sig_part(MK_LIGHT, GF(who + 0xF0), GF(who + 0xF4), GF(who + 0xF8) + 3.0f); }
/* the archers' rain: ten arrows of his own, one after another, falling on those near him (from his side of them, as if
 * he had sent them up), on each in turn; and three back in the quiver */
#define RAIN_N 10
static struct { uint32_t owner, next; int left, i; } s_rain[2];
static void sig_rain(int w)
{
    extern int tt_sig_near(uint32_t by, float r, uint32_t *out, int max), tt_sig_arrow(uint32_t by, const float *from, const float *vel);
    uint32_t o = s_rain[w].owner, e[5], now = tt_sim_tick(); int n, k = RAIN_N - s_rain[w].left; float to[3], from[3], v[3], dx, dy, d, t;
    if (!s_rain[w].left || (int32_t)(now - s_rain[w].next) < 0) return;
    if (!extras2_on() || !SIG_OK(o) || G32(o) != 0x1741C0u || (int)G32(o + 0x2FC) <= 0) { s_rain[w].left = 0; return; }
    s_rain[w].left--; s_rain[w].next = now + 110u;
    n = tt_sig_near(o, s_sig[s_rain[w].i].r, e, 5);
    if (!n) return;
    to[0] = GF(e[k % n] + 0xF0); to[1] = GF(e[k % n] + 0xF4); to[2] = GF(e[k % n] + 0xF8) + 2.5f;
    dx = to[0] - GF(o + 0xF0); dy = to[1] - GF(o + 0xF4); d = sqrtf(dx * dx + dy * dy); if (d < 0.1f) { dx = 1.0f; dy = 0.0f; d = 1.0f; }
    dx /= d; dy /= d;
    from[0] = to[0] - dx * 5.0f + dy * (float)(k % 3 - 1) * 2.0f; from[1] = to[1] - dy * 5.0f - dx * (float)(k % 3 - 1) * 2.0f; from[2] = to[2] + 11.0f;
    v[0] = to[0] - from[0]; v[1] = to[1] - from[1]; v[2] = to[2] - from[2]; t = 70.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] *= t; v[1] *= t; v[2] *= t;
    { static int said; int ok = tt_sig_arrow(o, from, v); if (said++ < 40) tt_dbg("[RAIN] P%d arrow %d on %08X (%d hp, %d near): %s\n", w + 1, k, e[k % n], (int)G32(e[k % n] + 0x2FC), n, ok ? "away" : "none free"); }
}
void tt_sig_tick(void)
{
    {   /* testing: TT_SLOTLOG, player 1's own moves as they change */
        static int lg = -1, last = -2; uint32_t ms = 0, a = G32(0x43B15Cu); int s;
        if (lg < 0) lg = getenv("TT_SLOTLOG") != NULL;
        if (lg && SIG_OK(a) && (s = cmb_slot(a, &ms)) != last) { tt_dbg("[SLOT] t %u +248:%d>%d\n", (unsigned)GetTickCount(), last, s); last = s; }
    }
    extern int tt_sig_perfect(int w, float more), tt_sig_foes(int w, uint32_t by, uint32_t skip, float r, int dmg, int down), tt_sig_near(uint32_t by, float r, uint32_t *out, int max);
    extern int tt_vs_voice(const char *who, int slot, float vol), tt_vs_bank_sound(const char *bank, uint32_t id, float vol);
    extern uint32_t coop_p2_actor(void); extern int coop_hp_upg_extra(int w);
    int w;
    for (w = 0; w < 2; w++) {
        sig_rain(w); sig_move(w);
        uint32_t o = s_sig_due[w].owner, v = s_sig_due[w].victim; int i = s_sig_due[w].i, n = 0, k, ring = 0; uint32_t mark; float r, x, y, z;
        if (!s_sig_due[w].due) continue;
        s_sig_due[w].due = 0;
        if (!extras2_on() || !SIG_OK(o) || o != (w ? coop_p2_actor() : G32(0x43B15Cu)) || (int)G32(o + 0x2FC) <= 0) continue;
        mark = s_sig[i].mark;
        if (mark && SIG_OK(v)) sig_part(mark, GF(v + 0xF0), GF(v + 0xF4), GF(v + 0xF8) + 3.0f);
        if (!s_sig_due[w].power) continue;
        x = GF(o + 0xF0); y = GF(o + 0xF4); z = GF(o + 0xF8); r = s_sig[i].r;
        switch (s_sig[i].power) {
        case SIG_QUAKE: case SIG_FIRE:
            n = tt_sig_foes(w, o, v, r, s_sig_due[w].dmg * s_sig[i].pct / 100, 1); ring = 10;
            if (s_sig[i].power == SIG_FIRE) { mark = MK_FLAME; tt_vs_bank_sound("16ROHAN1", 2477u, 0.8f); } else tt_vs_bank_sound("04BALIN1", 930u, 0.8f);
            break;
        case SIG_CRY: n = tt_sig_foes(w, o, v, r, 0, 0); ring = 10; break;
        case SIG_HEAL:
            for (k = 0; k < 2; k++) {
                uint32_t h = k ? coop_p2_actor() : G32(0x43B15Cu); int hp, top;
                if (!SIG_OK(h) || (hp = (int)G32(h + 0x2FC)) <= 0) continue;
                top = (int)G32(h + 0x300) + coop_hp_upg_extra(k); if (hp >= top) continue;
                hp += 80; G32(h + 0x2FC) = (uint32_t)(hp < top ? hp : top); n++;
                sig_part(MK_LIGHT, GF(h + 0xF0), GF(h + 0xF4), GF(h + 0xF8) + 2.0f);
            }
            ring = 6; r = 5.0f; break;
        case SIG_VOLLEY: {
            int am = (int)(short)G16(o + 0x304), cap = (int)(short)G16(o + 0x306);
            if (cap > 0 && am >= 0 && am < cap) { am += 3; if (am > cap) am = cap; G16(o + 0x304) = (uint16_t)am; } }
            if (!s_rain[w].left) { s_rain[w].owner = o; s_rain[w].left = RAIN_N; s_rain[w].i = i; s_rain[w].next = tt_sim_tick() + 150u; n = RAIN_N; }
            break;
        case SIG_FURY: n = tt_sig_perfect(w, 1.5f); break;
        }
        if (!mark) mark = MK_LIGHT;   /* (the blue of the game's own Perfect glow) */
        if (ring > fx_free()) ring = fx_free();
        for (k = 0; k < ring; k++) { float a = 6.2831853f * (float)k / (float)ring; sig_part(mark, x + cosf(a) * r * 0.55f, y + sinf(a) * r * 0.55f, z + 1.0f); }
        tt_vs_voice(s_skins[skin_by_name(s_sig[i].who)].name, s_sig[i].voice, 0.9f);
        { static int seen; if (seen++ < 60) {
            uint32_t e[1]; float d = -1.0f;
            if (tt_sig_near(o, 40.0f, e, 1)) d = sqrtf((GF(e[0] + 0xF0) - x) * (GF(e[0] + 0xF0) - x) + (GF(e[0] + 0xF4) - y) * (GF(e[0] + 0xF4) - y));
            tt_dbg("[SIG] P%d %s: power %d, %d reached (the nearest at %.1f)\n", w + 1, s_sig[i].who, s_sig[i].power, n, d); } }
    }
}
/* the words for it, after the heavy combo's and the last one's own (Latin-1) */
static const char *const s_sig_say[CMB_LANGS][7] = {
    { "", " In Perfect mode it throws down every foe near.", " In Perfect mode it stops every foe near.", " In Perfect mode it heals you and your ally.",
      " In Perfect mode it bursts into flames.", " In Perfect mode arrows rain on the foes near.", " In Perfect mode, Perfect lasts longer." },
    { "", " En modo Perfecto derriba a todos los enemigos cercanos.", " En modo Perfecto detiene a todos los enemigos cercanos.", " En modo Perfecto te cura a ti y a tu compa\361ero.",
      " En modo Perfecto estalla en llamas.", " En modo Perfecto llueven flechas sobre los enemigos cercanos.", " En modo Perfecto, el modo dura m\341s." },
    { "", " En mode Parfait, renverse tous les ennemis proches.", " En mode Parfait, fige tous les ennemis proches.", " En mode Parfait, vous soigne avec votre alli\351.",
      " En mode Parfait, explose en flammes.", " En mode Parfait, une pluie de fl\350ches s'abat sur les ennemis proches.", " En mode Parfait, prolonge ce mode." },
    { "", " Im Perfekt-Modus wirft sie alle nahen Gegner um.", " Im Perfekt-Modus stoppt sie alle nahen Gegner.", " Im Perfekt-Modus heilt sie dich und deinen Gef\344hrten.",
      " Im Perfekt-Modus geht sie in Flammen auf.", " Im Perfekt-Modus regnet es Pfeile auf nahe Gegner.", " Im Perfekt-Modus h\344lt dieser l\344nger an." },
    { "", " In modalit\340 Perfetto atterra tutti i nemici vicini.", " In modalit\340 Perfetto ferma tutti i nemici vicini.", " In modalit\340 Perfetto cura te e il tuo alleato.",
      " In modalit\340 Perfetto esplode in fiamme.", " In modalit\340 Perfetto piovono frecce sui nemici vicini.", " In modalit\340 Perfetto, questa dura di pi\371." },
};

/* ---- the roster: every playable character in one place (options.c) ----
 * The character select keeps its ring of heroes; Y opens this grid over it, a page a group, each character with his
 * picture, his figure, his level and what he plays like. Choosing one turns the ring to him; a character from outside the
 * ring takes hero 4's place there (heroes.c, tt_roster_pick), where his figure is drawn here. menus.c calls these: the
 * drawing after the select's last element, the pad, the pointer and a tick a frame. */
extern int tt_roster_ready(void), tt_roster_locked(const char *n), tt_roster_level(const char *n), tt_roster_need(const char *n), tt_roster_pick(const char *n);
extern const char *tt_roster_front(int *x, int *y, int *h, int *a);
extern int tt_figure_pixels(const char *n, uint32_t *out);
extern int tt_vs_portrait_pixels_n(const char *name, int N, uint32_t *out);
extern uint32_t tt_select_tex_template(void);
extern int tt_select_place(void), tt_select_places(void); extern const char *tt_select_place_skin(int p);
extern int tt_roster_allowed(void), tt_roster_turn(void), tt_menu_kb(void);   /* menus.c */
extern int xbox_BindKey(int action, int i); extern const char *xbox_BindKeyName(int vk);
extern const char *tt_lang_code(void);

/* the words: English, Spanish, German, Italian, French (no accents: the game's own fonts have none) */
typedef const char *RoText[5];
static const char *ro_t(const char *const *t)
{
    const char *c = tt_lang_code();
    int i = !_strnicmp(c, "es", 2) ? 1 : !_strnicmp(c, "de", 2) ? 2 : !_strnicmp(c, "it", 2) ? 3 : !_strnicmp(c, "fr", 2) ? 4 : 0;
    return t[i];
}
#define RO_NGROUP 6
static const RoText s_ro_group[RO_NGROUP] = {
    { "The Fellowship", "La Comunidad", "Die Gefaehrten", "La Compagnia", "La Communaute" },
    { "Wizards", "Magos", "Zauberer", "Stregoni", "Magiciens" },
    { "Men and Elves", "Hombres y Elfos", "Menschen und Elben", "Uomini ed Elfi", "Hommes et Elfes" },
    { "Isengard", "Isengard", "Isengart", "Isengard", "Isengard" },
    { "Mordor and Moria", "Mordor y Moria", "Mordor und Moria", "Mordor e Moria", "Mordor et Moria" },
    { "Giants", "Gigantes", "Riesen", "Giganti", "Geants" } };
/* by group; the names are the skins' (heroes.c), with the game's four */
typedef struct { signed char grp; const char *key; RoText how; } RoChar;
static const RoChar s_ro[] = {
    { 0, "aragorn", { "Balanced: sword and bow", "Equilibrado: espada y arco", "Ausgewogen: Schwert und Bogen", "Equilibrato: spada e arco", "Equilibre: epee et arc" } },
    { 0, "legolas", { "Fast knives, the best bow", "Cuchillos veloces y gran arco", "Schnelle Messer, bester Bogen", "Coltelli rapidi, ottimo arco", "Lames rapides, meilleur arc" } },
    { 0, "gimli", { "Slow, heavy axe blows", "Hachazos lentos y pesados", "Langsame, schwere Axthiebe", "Colpi d'ascia lenti e pesanti", "Coups de hache lents et lourds" } },
    { 0, "boromir", { "Tough, behind his shield", "Resistente, con su escudo", "Zaeh, hinter seinem Schild", "Resistente, con lo scudo", "Robuste, derriere son bouclier" } },
    { 0, "frodo", { "Small and quick: keep moving", "Pequeno y agil: no pares", "Klein und flink: immer weiter", "Piccolo e agile: non fermarti", "Petit et vif : bougez toujours" } },
    { 1, "gandalf", { "Glamdring first, magic second", "Mejor con espada que con magia", "Erst Schwert, dann Magie", "Prima la spada, poi la magia", "L'epee d'abord, puis la magie" } },
    { 1, "gandalfwhite", { "Mighty magic, lighter blows", "Gran magia, golpes mas flojos", "Starke Magie, leichtere Hiebe", "Magia potente, colpi leggeri", "Magie forte, coups plus legers" } },
    { 1, "saruman", { "Staff strikes and dark magic", "Baston y magia oscura", "Stabhiebe und dunkle Magie", "Bastone e magia oscura", "Baton et magie noire" } },
    { 2, "isildur", { "The last king: a broad sword", "El ultimo rey: gran espada", "Der letzte Koenig: Breitschwert", "L'ultimo re: grande spada", "Le dernier roi : grande epee" } },
    { 2, "eomer", { "A rider's sword", "La espada de un jinete", "Das Schwert eines Reiters", "La spada di un cavaliere", "L'epee d'un cavalier" } },
    { 2, "elrond", { "Elegant and hardy: elven steel", "Elegante y firme: acero elfico", "Elegant und zaeh: Elbenstahl", "Elegante e saldo: acciaio elfico", "Elegant et solide : acier elfe" } },
    { 2, "elvenwarrior", { "Swift elven blade", "Hoja elfica veloz", "Schnelle Elbenklinge", "Rapida lama elfica", "Lame elfique rapide" } },
    { 2, "elfarcher", { "Arrows first: keep away", "Flechas: guarda distancia", "Pfeile: halte Abstand", "Frecce: tieni le distanze", "Fleches : gardez vos distances" } },
    { 2, "rohanwarrior", { "A soldier of the Mark", "Un soldado de la Marca", "Ein Soldat der Mark", "Un soldato del Mark", "Un soldat de la Marche" } },
    { 2, "rohanarcher", { "Bow of the Mark: keep away", "Arco de la Marca: a distancia", "Bogen der Mark: halte Abstand", "Arco del Mark: a distanza", "Arc de la Marche : a distance" } },
    { 3, "lurtz", { "Brutal sword and great bow", "Espada brutal y gran arco", "Brutales Schwert, grosser Bogen", "Spada brutale e grande arco", "Epee brutale et grand arc" } },
    { 3, "uruk", { "Berserker: huge, wide cuts", "Berserker: tajos enormes", "Berserker: gewaltige Hiebe", "Berserker: fendenti enormi", "Berserker : coups enormes" } },
    { 3, "urukcap", { "Two-handed cuts, no hurry", "Tajos a dos manos, sin prisa", "Zweihaendige Hiebe, ohne Eile", "Colpi a due mani, senza fretta", "Coups a deux mains, sans hate" } },
    { 3, "urukhai", { "Soldier of the White Hand", "Soldado de la Mano Blanca", "Soldat der Weissen Hand", "Soldato della Mano Bianca", "Soldat de la Main Blanche" } },
    { 3, "urukarcher", { "Crossbow of Isengard", "Tirador de Isengard", "Schuetze aus Isengart", "Tiratore di Isengard", "Tireur d'Isengard" } },
    { 3, "scout", { "Light and fast", "Ligero y rapido", "Leicht und schnell", "Leggero e veloce", "Leger et rapide" } },
    { 3, "bomber", { "Saruman's fire", "El fuego de Saruman", "Sarumans Feuer", "Il fuoco di Saruman", "Le feu de Saroumane" } },
    { 4, "sauron", { "The Dark Lord: sweeping mace", "Senor Oscuro: maza demoledora", "Der Dunkle Herrscher: Streitkolben", "L'Oscuro Signore: mazza", "Le Seigneur Tenebreux : masse" } },
    { 4, "nazgul", { "A wraith's long sword", "La larga espada de un espectro", "Das lange Schwert eines Geistes", "La lunga spada di uno spettro", "La longue epee d'un spectre" } },
    { 4, "orc", { "Orc behind a shield", "Orco tras su escudo", "Ork hinter einem Schild", "Orco dietro uno scudo", "Orque derriere un bouclier" } },
    { 4, "orcmelee", { "Rough and direct", "Tosco y directo", "Roh und direkt", "Rozzo e diretto", "Brutal et direct" } },
    { 4, "goblin", { "Small and nasty", "Pequeno y malicioso", "Klein und gemein", "Piccolo e cattivo", "Petit et mauvais" } },
    { 4, "goblinshield", { "Small, but well covered", "Pequeno, pero bien cubierto", "Klein, aber gut gedeckt", "Piccolo, ma ben coperto", "Petit, mais bien couvert" } },
    { 4, "orcarcher", { "Arrows from behind", "Flechas desde atras", "Pfeile von hinten", "Frecce dalle retrovie", "Fleches depuis l'arriere" } },
    { 5, "troll", { "Slow; nothing stands before it", "Lento; nada le resiste", "Langsam; nichts haelt ihn auf", "Lento; nulla gli resiste", "Lent ; rien ne lui resiste" } },
    { 5, "troll2", { "Fangorn's troll: raw strength", "Troll de Fangorn: pura fuerza", "Fangorns Troll: rohe Kraft", "Il troll di Fangorn: forza", "Le troll de Fangorn : force" } },
    { 5, "ent", { "Shepherd of trees: long reach", "Pastor de arboles: gran alcance", "Baumhirte: grosse Reichweite", "Pastore d'alberi: lunga portata", "Berger des arbres : longue portee" } },
};
#define RO_N ((int)(sizeof s_ro / sizeof s_ro[0]))
static int ro_index(const char *k) { int i; for (i = 0; k && i < RO_N; i++) if (!strcmp(s_ro[i].key, k)) return i; return -1; }
static const char *ro_vskey(int i) { return !strcmp(s_ro[i].key, "troll2") ? "yardtroll" : s_ro[i].key; }   /* (the Versus list's name for him) */
static const char *ro_name(int i)
{
    static const RoText grey = { "Gandalf the Grey", "Gandalf el Gris", "Gandalf der Graue", "Gandalf il Grigio", "Gandalf le Gris" };
    static const RoText white = { "Gandalf the White", "Gandalf el Blanco", "Gandalf der Weisse", "Gandalf il Bianco", "Gandalf le Blanc" };
    static const struct { const char *key; RoText t; } kinds[] = {   /* (those with a name of their own are the same in every language) */
        { "elvenwarrior", { "Elven Warrior", "Guerrero elfo", "Elbenkrieger", "Guerriero elfo", "Guerrier elfe" } },
        { "elfarcher", { "Elven Archer", "Arquero elfo", "Elbenschuetze", "Arciere elfo", "Archer elfe" } },
        { "rohanwarrior", { "Rohan Warrior", "Guerrero de Rohan", "Krieger aus Rohan", "Guerriero di Rohan", "Guerrier du Rohan" } },
        { "rohanarcher", { "Rohan Archer", "Arquero de Rohan", "Schuetze aus Rohan", "Arciere di Rohan", "Archer du Rohan" } },
        { "urukcap", { "Uruk Captain", "Capitan uruk", "Uruk-Hauptmann", "Capitano uruk", "Capitaine uruk" } },
        { "urukarcher", { "Uruk Archer", "Arquero uruk", "Uruk-Schuetze", "Arciere uruk", "Archer uruk" } },
        { "bomber", { "Uruk Bomber", "Uruk dinamitero", "Uruk-Sprenger", "Uruk bombarolo", "Uruk artificier" } },
        { "scout", { "Uruk Scout", "Explorador uruk", "Uruk-Spaeher", "Esploratore uruk", "Eclaireur uruk" } },
        { "orc", { "Shield Orc", "Orco con escudo", "Ork mit Schild", "Orco con scudo", "Orque au bouclier" } },
        { "orcmelee", { "Orc Warrior", "Guerrero orco", "Orkkrieger", "Guerriero orco", "Guerrier orque" } },
        { "goblin", { "Lesser Orc", "Orco menor", "Kleiner Ork", "Orco minore", "Petit orque" } },
        { "goblinshield", { "Orc Shieldbearer", "Escudero orco", "Ork-Schildtraeger", "Scudiero orco", "Ecuyer orque" } },
        { "orcarcher", { "Orc Archer", "Arquero orco", "Orkschuetze", "Arciere orco", "Archer orque" } },
        { "troll", { "Cave Troll", "Troll de las cavernas", "Hoehlentroll", "Troll di caverna", "Troll des cavernes" } },
        { "troll2", { "Fangorn Troll", "Troll de Fangorn", "Fangorn-Troll", "Troll di Fangorn", "Troll de Fangorn" } } };
    int h;
    if (!strcmp(s_ro[i].key, "gandalf")) return ro_t(grey);
    if (!strcmp(s_ro[i].key, "gandalfwhite")) return ro_t(white);
    for (h = 0; h < (int)(sizeof kinds / sizeof kinds[0]); h++) if (!strcmp(s_ro[i].key, kinds[h].key)) return ro_t(kinds[h].t);
    for (h = 0; h < VS_NHERO; h++) if (!strcmp(s_vs_heroes[h][0], ro_vskey(i))) return s_vs_heroes[h][1];
    return s_ro[i].key;
}

static int s_ro_open, s_ro_grp, s_ro_cur;   /* cur: the place in the group */
static volatile DWORD s_ro_t;               /* the select last drawn */
static DWORD s_ro_move_t;                   /* the chosen one last changed */
static volatile uint32_t s_ro_acc, s_ro_last[4]; static volatile int s_ro_block;
static int ro_up(void) { return s_ro_t && (int32_t)((uint32_t)GetTickCount() - (uint32_t)s_ro_t) < (s_ro_open ? 3000 : 400); }   /* (open, a stall of the disc's must not shut it) */
int tt_roster_open(void) { return s_ro_open && ro_up(); }
extern int tt_not_ours(const char *n);   /* (the Athelas edition: heroes.c) */
static int ro_count(int grp) { int i, n = 0; for (i = 0; i < RO_N; i++) n += s_ro[i].grp == grp && !tt_not_ours(s_ro[i].key); return n; }
static int ro_at(int grp, int c) { int i; for (i = 0; i < RO_N; i++) if (s_ro[i].grp == grp && !tt_not_ours(s_ro[i].key) && c-- == 0) return i; return -1; }

/* the select's pictures: our pixels under a copy of a texture the menu has up. Object and data in one block */
#define RO_F64    0x06610629u   /* 64 x 64, swizzled A8R8G8B8 */
#define RO_F128   0x07710629u   /* 128 x 128 */
#define RO_F256   0x09810629u   /* 256 x 512 */
static int ro_tex_ok(uint32_t so) { uint32_t d; if (so < 0x10000u || (so >= 0x04000000u && so < 0x80000000u) || so >= 0x88000000u) return 0; d = G32(so + 0x10); return d >= 0x80000000u && d < 0x88000000u && G32(so) == 0x1709C4u; }
static uint32_t ro_tex_make(uint32_t old, int w, int h, uint32_t fmt, const uint32_t *px)
{
    uint32_t size = (uint32_t)(w * h) * 4u, so = tt_select_tex_template(), sd, blk, k;
    if (!ro_tex_ok(so)) { static int lg; if (!lg++) tt_dbg("[ROSTER] no menu texture to copy (%08X)\n", so); return 0; }
    sd = G32(so + 0x10);
    blk = old ? G32(old + 0x10) : xbox_ContiguousAlloc(0x80u + size + 0x40u, 4096u);
    if (!blk) { static int lg; if (!lg++) tt_dbg("[ROSTER] no memory for a %d x %d picture\n", w, h); return 0; }
    for (k = 0; k < 0x80u; k += 4) G32(blk + k) = G32(sd + k);
    G32(blk + 4) = (uint32_t)w; G32(blk + 8) = (uint32_t)h;
    G32(blk + 0x30) = (blk + 0x80u) & 0x03FFFFFFu; G32(blk + 0x38) = fmt; G32(blk + 0x3C) = 0;
    for (k = 0; k < size / 4; k++) G32(blk + 0x80u + 4 * k) = px[k];
    for (k = 0; k < 0x20u; k += 4) G32(blk + 0x80u + size + k) = G32(so + k);
    G32(blk + 0x80u + size + 0x10) = blk;
    return blk + 0x80u + size;
}
static uint32_t s_ro_tex[RO_N + 1]; static signed char s_ro_tex_st[RO_N + 1];   /* [RO_N]: white */
static uint32_t ro_tex_have(const char *vskey) { int i; for (i = 0; i < RO_N; i++) if (s_ro_tex_st[i] == 1 && !strcmp(ro_vskey(i), vskey)) return s_ro_tex[i]; return 0; }
static int s_ro_made;   /* a picture made this frame: the next ones wait theirs, no hitch */
static uint32_t ro_tex(int i)
{
    if (!s_ro_tex_st[i] && i < RO_N && (s_ro_tex[i] = vg_tex_have(ro_vskey(i))) != 0) s_ro_tex_st[i] = 1;   /* (the Versus menu's) */
    if (!s_ro_tex_st[i] && (i == RO_N || !s_ro_made)) {
        static uint32_t px[128 * 128]; int k;
        if (!ro_tex_ok(tt_select_tex_template())) return 0;   /* (not yet) */
        if (i == RO_N) for (k = 0; k < 64 * 64; k++) px[k] = 0xFFFFFFFFu;
        else { s_ro_made = 1; if (!tt_vs_portrait_pixels_n(ro_vskey(i), 128, px)) { s_ro_tex_st[i] = -1; tt_dbg("[ROSTER] %s: no picture (his name shown)\n", s_ro[i].key); return 0; } }
        s_ro_tex[i] = i == RO_N ? ro_tex_make(0, 64, 64, RO_F64, px) : ro_tex_make(0, 128, 128, RO_F128, px);
        s_ro_tex_st[i] = s_ro_tex[i] ? 1 : -1;
    }
    return s_ro_tex_st[i] == 1 ? s_ro_tex[i] : 0;
}
/* the whole figures, half a megabyte each: two kept, the grid's and the ring's */
static struct { int who; uint32_t obj; DWORD used; } s_ro_fig[2] = { { -1, 0, 0 }, { -1, 0, 0 } };
static signed char s_ro_nofig[RO_N];
static uint32_t ro_figure(int i, int make)
{
    static uint32_t serial; uint32_t *px, obj; int s, k;
    if (i < 0 || s_ro_nofig[i]) return 0;
    for (s = 0; s < 2; s++) if (s_ro_fig[s].who == i && s_ro_fig[s].obj) { s_ro_fig[s].used = GetTickCount(); return s_ro_fig[s].obj; }
    if (!make || s_ro_made || !ro_tex_ok(tt_select_tex_template())) return 0;
    s = !s_ro_fig[0].obj ? 0 : !s_ro_fig[1].obj ? 1 : (int32_t)((uint32_t)s_ro_fig[0].used - (uint32_t)s_ro_fig[1].used) > 0;
    if (s_ro_fig[s].obj && GetTickCount() - s_ro_fig[s].used < 100u) return 0;   /* (on the screen a moment ago) */
    if (!(px = (uint32_t *)malloc(256u * 512u * 4u))) return 0;
    s_ro_made = 1;
    if (!tt_figure_pixels(s_ro[i].key, px)) { free(px); s_ro_nofig[i] = 1; tt_dbg("[ROSTER] %s: no figure (his picture shown)\n", s_ro[i].key); return 0; }
    serial = (serial + 1) & 0x1F;   /* the renderer knows a texture by a few of its bytes: the empty ones, unseen, tell this figure from the last there */
    for (k = 0; k < 256 * 512; k++) if (!(px[k] >> 24)) px[k] = serial;
    obj = ro_tex_make(s_ro_fig[s].obj, 256, 512, RO_F256, px);
    free(px);
    if (!obj) { s_ro_nofig[i] = 1; return 0; }
    s_ro_fig[s].who = i; s_ro_fig[s].obj = obj; s_ro_fig[s].used = GetTickCount();
    return obj;
}

/* the Options page's elements as they are in the executable, until that page has been made */
static uint32_t ro_el(uint32_t live) { return G32(live + 0x10) && G32(live + 0x10) < 2000u ? live : live - T_BG + 0x1AD580u; }
static void ro_quad(uint32_t obj, int tw, int th, int x, int y, int w, int h, uint32_t col)
{
    uint32_t e;
    if (!obj || !(e = el_from(ro_el(T_BG)))) return;
    G32(e + 8) = (uint32_t)x; G32(e + 0xC) = (uint32_t)(y * 14 / 15); G32(e + 0x10) = (uint32_t)w; G32(e + 0x14) = (uint32_t)((y + h) * 14 / 15 - y * 14 / 15);   /* (as vg_quad) */
    G32(e + 0x18) = (uint32_t)tw; G32(e + 0x1C) = (uint32_t)th; G32(e + 0x20) = col; G32(e + 0xB8) = obj;
    draw(e);
}
static void ro_fill(int x, int y, int w, int h, uint32_t col) { ro_quad(ro_tex(RO_N), 64, 64, x, y, w, h, col); }
static void ro_frame(int x, int y, int w, int h, int t, uint32_t col)
{
    ro_fill(x, y, w, t, col); ro_fill(x, y + h - t, w, t, col); ro_fill(x, y + t, t, h - 2 * t, col); ro_fill(x + w - t, y + t, t, h - 2 * t, col);
}
#define ro_left(x, y, w, col, t)   text_el(ro_el(T_LABEL), x, y, w, col, t)
#define ro_mid(x, y, w, col, t)    text_el(ro_el(T_VALUE), x, y, w, col, t)

#define RO_COLS  4
#define RO_X0    28
#define RO_Y0    138
#define RO_PITCH 86
#define RO_CELL  78
#define RO_TX0   28              /* the groups: a picture each */
#define RO_TY0   52
#define RO_TP    57
#define RO_TS    44
#define RO_PX    388             /* the chosen one's panel */
#define RO_PY    48
#define RO_PW    228
#define RO_PH    378
#define RO_HINTY 434
static int ro_hint_y(void) { return tt_roster_turn() ? 136 : 84; }   /* (co-op: its two lines are at 84 and 110) */
static const char *ro_key(int a, const char *pad)   /* what is pressed for it: the pad's button or the key */
{
    const char *k = tt_menu_kb() && xbox_BindKey(a, 0) ? xbox_BindKeyName(xbox_BindKey(a, 0)) : NULL;
    return k && *k ? k : pad;
}
static void ro_draw_grid(void)
{
    static const RoText title = { "Choose your character", "Elige tu personaje", "Waehle deinen Charakter", "Scegli il personaggio", "Choisissez un personnage" };
    static const RoText player = { "Player %d", "Jugador %d", "Spieler %d", "Giocatore %d", "Joueur %d" };
    static const RoText hint = { "%s: Choose   %s: Back   %s %s: Group", "%s: Elegir   %s: Volver   %s %s: Grupo", "%s: Waehlen   %s: Zurueck   %s %s: Gruppe", "%s: Scegli   %s: Indietro   %s %s: Gruppo", "%s: Choisir   %s: Retour   %s %s: Groupe" };
    static const RoText level = { "Level %d", "Nivel %d", "Stufe %d", "Livello %d", "Niveau %d" };
    static const RoText lock = { "Locked", "Bloqueado", "Gesperrt", "Bloccato", "Verrouille" };
    static const RoText need = { "Secret mission: win it %d times", "Mision secreta: superala %d veces", "Geheimmission: %d Mal schaffen", "Missione segreta: vincila %d volte", "Mission secrete : %d victoires" };
    static const RoText need1 = { "Win the secret mission", "Supera la mision secreta", "Schaffe die Geheimmission", "Vinci la missione segreta", "Gagnez la mission secrete" };
    static const RoText story = { "Go on with the story", "Avanza en la historia", "Spiele die Geschichte weiter", "Prosegui nella storia", "Continuez l'histoire" };
    int i, k, n = ro_count(s_ro_grp), turn = tt_roster_turn(), who, lk, fw;
    uint32_t o; char t[160], a[24], b[24], l[24], r[24];
    if (s_ro_cur >= n) s_ro_cur = n - 1;
    if (s_ro_cur < 0) s_ro_cur = 0;
    ro_fill(-110, 0, 860, 480, 0xF60E1013u);
    ro_fill(-110, 40, 860, 2, 0xFF38424Au); ro_fill(-110, 430, 860, 2, 0xFF38424Au);
    if (turn) { snprintf(t, sizeof t, ro_t(player), turn); snprintf(t + strlen(t), sizeof t - strlen(t), ": %s", ro_t(title)); } else snprintf(t, sizeof t, "%s", ro_t(title));
    ro_left(RO_X0, 12, 590, COL_ON, t);
    for (i = 0; i < RO_NGROUP; i++) {   /* the groups, by their first */
        int x = RO_TX0 + i * RO_TP, on = i == s_ro_grp;
        ro_fill(x - 2, RO_TY0 - 2, RO_TS + 4, RO_TS + 4, on ? COL_ON : 0xFF38424Au);
        ro_fill(x, RO_TY0, RO_TS, RO_TS, 0xFF14181Cu);
        ro_quad(ro_tex(ro_at(i, 0)), 128, 128, x, RO_TY0, RO_TS, RO_TS, on ? 0xFFFFFFFFu : 0xFF707070u);
    }
    ro_left(RO_X0, 104, 350, 0xFFFFFFFFu, ro_t(s_ro_group[s_ro_grp]));
    for (k = 0; k < n; k++) {
        int x = RO_X0 + k % RO_COLS * RO_PITCH, y = RO_Y0 + k / RO_COLS * RO_PITCH;
        who = ro_at(s_ro_grp, k); lk = tt_roster_locked(s_ro[who].key); o = ro_tex(who);
        ro_fill(x - 2, y - 2, RO_CELL + 4, RO_CELL + 4, 0xFF38424Au);
        ro_fill(x, y, RO_CELL, RO_CELL, 0xFF14181Cu);
        if (o) ro_quad(o, 128, 128, x, y, RO_CELL, RO_CELL, lk ? 0xFF303030u : 0xFFFFFFFFu);
        else if (s_ro_tex_st[who] < 0) ro_mid(x - 4, y + 26, RO_CELL + 8, COL_OFF, ro_name(who));
        if (k == s_ro_cur) ro_frame(x - 5, y - 5, RO_CELL + 10, RO_CELL + 10, 4, COL_ON);
    }
    who = ro_at(s_ro_grp, s_ro_cur);
    lk = tt_roster_locked(s_ro[who].key);
    ro_fill(RO_PX - 2, RO_PY - 2, RO_PW + 4, RO_PH + 4, 0xFF38424Au);
    ro_fill(RO_PX, RO_PY, RO_PW, RO_PH, 0xFF14181Cu);
    o = ro_figure(who, GetTickCount() - s_ro_move_t > 200u);
    fw = !strncmp(s_ro[who].key, "troll", 5) ? RO_PW - 4 : 156;   /* (the trolls, broad: their picture's width is what holds them small) */
    if (o) ro_quad(o, 256, 512, RO_PX + (RO_PW - fw) / 2, RO_PY + 344 - 2 * fw, fw, 2 * fw, lk ? 0xFF202020u : 0xFFFFFFFFu);
    else if ((o = ro_tex(who)) != 0) ro_quad(o, 128, 128, RO_PX + (RO_PW - 160) / 2, RO_PY + 100, 160, 160, lk ? 0xFF202020u : 0xFFFFFFFFu);
    ro_mid(RO_PX, RO_PY + 6, RO_PW, COL_ON, ro_name(who));
    if (lk) snprintf(t, sizeof t, "%s", ro_t(lock)); else snprintf(t, sizeof t, ro_t(level), tt_roster_level(s_ro[who].key));
    ro_mid(RO_PX, RO_PY + RO_PH - 30, RO_PW, lk ? COL_OFF : 0xFFFFFFFFu, t);
    ro_left(RO_X0, RO_Y0 + 2 * RO_PITCH + 6, 350, 0xFFFFFFFFu, ro_t(s_ro[who].how));
    if (lk) {   /* how he is won */
        int m = tt_roster_need(s_ro[who].key);
        if (m > 1) snprintf(t, sizeof t, ro_t(need), m); else snprintf(t, sizeof t, "%s", ro_t(m == 1 ? need1 : story));
        ro_left(RO_X0, RO_Y0 + 2 * RO_PITCH + 34, 350, COL_ON, t);
    }
    snprintf(a, sizeof a, "%s", ro_key(0, "A")); snprintf(b, sizeof b, "%s", ro_key(1, "B")); snprintf(l, sizeof l, "%s", ro_key(6, "LT")); snprintf(r, sizeof r, "%s", ro_key(7, "RT"));
    snprintf(t, sizeof t, ro_t(hint), a, b, l, r);
    ro_left(RO_X0, RO_HINTY, 590, COL_OFF, t);
}
/* menus.c: after the character select's last element */
void tt_roster_draw(void)
{
    static const RoText all = { "%s: Characters", "%s: Personajes", "%s: Charaktere", "%s: Personaggi", "%s: Personnages" };
    if (getenv("TT_NOROSTER") || !tt_roster_ready()) return;
    s_ro_t = GetTickCount() | 1;
    if (!s_mem && !(s_mem = xbox_ContiguousAlloc(MEM_SIZE, 4096))) return;
    s_nel = 0; s_txt = s_mem + MAX_EL * EL_SIZE; s_ro_made = 0;   /* (the Options pages are not up here) */
    if (s_ro_open) { ro_draw_grid(); return; }
    {   /* the one from outside the ring, at hero 4's place */
        int x, y, h, a, i = ro_index(tt_roster_front(&x, &y, &h, &a));
        if (i >= 0 && a > 8) {
            uint32_t o = ro_figure(i, 1); int big = s_ro[i].grp == 5, small = !strncmp(s_ro[i].key, "goblin", 6) || !strcmp(s_ro[i].key, "frodo");
            h = !strncmp(s_ro[i].key, "troll", 5) ? 560 : big ? 340 : small ? 236 : 300;   /* (the ring's own heroes stand about 300 high) */
            if (o) ro_quad(o, 256, 512, x - h / 4, y - h, h / 2, h, (uint32_t)(a > 255 ? 255 : a) << 24 | 0xFFFFFFu);
            else if (s_ro_nofig[i] && (o = ro_tex(i)) != 0) ro_quad(o, 128, 128, x - 60, y - 200, 120, 120, (uint32_t)(a > 255 ? 255 : a) << 24 | 0xFFFFFFu);
        }
    }
    if (tt_roster_allowed()) { char t[96]; snprintf(t, sizeof t, ro_t(all), ro_key(3, "Y")); ro_left(40, ro_hint_y(), 300, COL_ON, t); }
}

/* the controller: the grid's while it is up, and Y on the select (any player's: menus.c has put them together) */
enum { RB_LT = 512, RB_RT = 1024 };
void tt_roster_filter(unsigned long port, XState *st)
{
    XPad *p = &st->Gamepad; uint32_t h = 0;
    if (!ro_up()) { s_ro_last[port & 3] = 0; if (!(port & 3)) s_ro_block = 0; return; }
    if ((p->wButtons & 1) || p->sThumbLY > 16000) h |= B_UP;
    if ((p->wButtons & 2) || p->sThumbLY < -16000) h |= B_DOWN;
    if ((p->wButtons & 4) || p->sThumbLX < -16000) h |= B_LEFT;
    if ((p->wButtons & 8) || p->sThumbLX > 16000) h |= B_RIGHT;
    if ((p->wButtons & 0x10) || p->bAnalogButtons[0] > 30) h |= B_A;
    if ((p->wButtons & 0x20) || p->bAnalogButtons[1] > 30) h |= B_B;
    if (p->bAnalogButtons[3] > 30) h |= B_Y;
    if (p->bAnalogButtons[6] > 30) h |= RB_LT;
    if (p->bAnalogButtons[7] > 30) h |= RB_RT;
    s_ro_acc |= h; s_ro_last[port & 3] = h;
    if (s_ro_open || s_ro_block) memset(p, 0, sizeof *p);   /* the select sees nothing, nor the press that closed the grid */
    else if (tt_roster_allowed()) p->bAnalogButtons[3] = 0;
}
static void ro_open_now(void)
{
    int i = ro_index(tt_select_places() > 0 ? tt_select_place_skin(tt_select_place()) : NULL), k;
    if (i >= 0 && !tt_not_ours(s_ro[i].key)) { s_ro_grp = s_ro[i].grp; for (k = s_ro_cur = 0; ro_at(s_ro_grp, k) != i; k++) s_ro_cur = k + 1; }
    s_ro_open = 1; s_ro_move_t = GetTickCount(); move_sound();
    tt_dbg("[ROSTER] opened at %s\n", i >= 0 ? s_ro[i].key : "?");
}
static void ro_close(void) { s_ro_open = 0; s_ro_block = 1; }
static void ro_choose(void)
{
    int i = ro_at(s_ro_grp, s_ro_cur);
    if (i < 0) return;
    if (tt_roster_locked(s_ro[i].key) || !tt_roster_pick(s_ro[i].key)) { tt_dbg("[ROSTER] %s: not to be had\n", s_ro[i].key); return; }
    move_sound(); ro_close();
}
static void ro_group(int d) { s_ro_grp = (s_ro_grp + d + RO_NGROUP) % RO_NGROUP; s_ro_cur = 0; s_ro_move_t = GetTickCount(); move_sound(); }
/* a frame (menus.c's tick) */
void tt_roster_tick(void)
{
    static uint32_t prev; static DWORD rep_t, bad_t; static int bad_n;
    uint32_t held = s_ro_last[0] | s_ro_last[1] | s_ro_last[2] | s_ro_last[3], now = s_ro_acc | held, edge, go; int n, c;
    extern int tt_net_chat_open(void);
    s_ro_acc = 0;
    if (!ro_up()) { if (s_ro_open) tt_dbg("[ROSTER] shut: the select not drawn for %u ms\n", (unsigned)(GetTickCount() - s_ro_t)); s_ro_open = 0; prev = ~0u; return; }
    if (s_ro_block && !now) s_ro_block = 0;
    if (tt_net_chat_open()) { prev = now; return; }
    edge = now & ~prev; prev = now;
    if (!s_ro_open) { if ((edge & B_Y) && !s_ro_block && tt_roster_allowed()) ro_open_now(); return; }
    if (!tt_roster_allowed()) { if (!bad_t) { bad_t = GetTickCount() | 1; bad_n = 0; } if (++bad_n > 20 && (int32_t)((uint32_t)GetTickCount() - (uint32_t)bad_t) > 600) { tt_dbg("[ROSTER] shut: the select gone\n"); ro_close(); } return; }
    bad_t = 0;   /* (the select's words can be missing from a frame, and a frame can take most of a second while the portraits are read: not gone yet, so frames are counted too) */
    if (edge & (B_B | B_Y)) { tt_dbg("[ROSTER] shut by the player (%X)\n", (unsigned)edge); move_sound(); ro_close(); return; }
    if (edge & B_A) { ro_choose(); return; }
    if (edge & RB_LT) { ro_group(-1); return; }
    if (edge & RB_RT) { ro_group(1); return; }
    go = edge & (B_UP | B_DOWN | B_LEFT | B_RIGHT);
    if (go) rep_t = GetTickCount() + 380u;
    else if ((now & (B_UP | B_DOWN | B_LEFT | B_RIGHT)) && (int32_t)((uint32_t)GetTickCount() - (uint32_t)rep_t) > 0) { go = now & (B_UP | B_DOWN | B_LEFT | B_RIGHT); rep_t = GetTickCount() + 130u; }
    if (!go) return;
    n = ro_count(s_ro_grp); c = s_ro_cur;
    if (go & B_LEFT) { if (--c < 0) { ro_group(-1); s_ro_cur = ro_count(s_ro_grp) - 1; return; } }
    else if (go & B_RIGHT) { if (++c >= n) { ro_group(1); return; } }
    else if (go & B_UP) { if (c >= RO_COLS) c -= RO_COLS; }
    else if (c / RO_COLS < (n - 1) / RO_COLS) { c += RO_COLS; if (c >= n) c = n - 1; }
    if (c != s_ro_cur) { s_ro_cur = c; s_ro_move_t = GetTickCount(); move_sound(); }
}
/* the pointer, in 640 x 480 (menus.c): 1 = ours */
int tt_roster_mouse(float x, float y, int moved, int clk, int down)
{
    int i, n;
    (void)down;
    if (!ro_up()) return 0;
    if (!s_ro_open) {
        if (!clk || !tt_roster_allowed() || x < 36.0f || x > 300.0f || y < (float)ro_hint_y() || y > (float)ro_hint_y() + 26.0f) return 0;
        ro_open_now(); return 1;
    }
    for (i = 0; i < RO_NGROUP; i++) if (clk && x >= RO_TX0 + i * RO_TP && x < RO_TX0 + i * RO_TP + RO_TS && y >= RO_TY0 && y < RO_TY0 + RO_TS) { if (i != s_ro_grp) ro_group(i - s_ro_grp); return 1; }
    for (i = 0, n = ro_count(s_ro_grp); i < n; i++) {
        float cx = (float)(RO_X0 + i % RO_COLS * RO_PITCH), cy = (float)(RO_Y0 + i / RO_COLS * RO_PITCH);
        if (x < cx || x >= cx + RO_CELL || y < cy || y >= cy + RO_CELL) continue;
        if ((moved || clk) && i != s_ro_cur) { s_ro_cur = i; s_ro_move_t = GetTickCount(); move_sound(); }
        if (clk) ro_choose();
        return 1;
    }
    if (clk && x >= RO_PX && x < RO_PX + RO_PW && y >= RO_PY && y < RO_PY + RO_PH) ro_choose();
    else if (clk && y >= RO_HINTY) { move_sound(); ro_close(); }
    return 1;
}

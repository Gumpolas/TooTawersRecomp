/* (The128ReBits, 2.0.6) the Versus, Survival and Conquest pages, drawn anew (options.c: vg_draw and vg_mouse call this).
 * The places are the old page's, so its pad, its keyboard and its mouse still serve: the settings' rows at vg_vy, the grid at
 * VG_X0/VG_Y0, the hints at back_y. New: the panels; each value at the right of its row, with < > on the chosen one; under
 * the grid who the character is; under the settings what the chosen row does; the cards with the picture and as wide as the
 * players allow (vm_cx, vm_cw); Conquest's two sides face to face; the class page with the soldiers; rules of each mode.
 * A text is measured with the game's own font, and drawn smaller, or cut at a word, when its place is too narrow.
 * In five languages (plain letters: lang.c gives them their accents). TT_VS_OLDMENU206=1: the page as before */
#define VM_LINE  0xFF38424Au
#define VM_BACK  0xD8100E0Cu
#define VM_CELL  0xFF1C1814u
#define VM_DIM   0xFF6C6862u
#define VM_WHITE 0xFFF0F0F0u
#define VM_GREEN 0xFF80E080u
#define VM_BAR   0xFF4A3A1Cu
#define VM_CY 351
#define VM_CH 76
static uint32_t s_vm_white;
static int vm_on(void) { static int on = -1; if (on < 0) on = !getenv("TT_VS_OLDMENU206"); return on; }

/* ---- texts: font 0 is the small one (22 high), 1 the menus' (26) ---- */
static int vm_measure(int font, uint32_t a)   /* the game's own measure; were it not there, a guess on the wide side */
{
    uint32_t arg[2]; int w, n;
    arg[0] = (uint32_t)font; arg[1] = a;
    w = (int)tt_gcall(0x0003EEA0u, 0, 2, arg);
    if (w > 0 && w < 4000) return w;
    for (n = 0; n < 256 && G16(a + 2u * (uint32_t)n); n++) ;
    return n * (font ? 12 : 10);
}
static int vm_width(int font, const char *t) { uint32_t keep = s_txt; int w = vm_measure(font, word(t)); s_txt = keep; return w; }
/* al 0: from x; 1: in the middle of x..x+w; 2: ending at x+w. w 0: no limit. The width it took */
static int vm_text(int font, int al, int x, int y, int w, uint32_t col, const char *t)
{
    uint32_t e, a; int tw;
    if (!t || !*t || !(e = el_from(T_LABEL))) return 0;
    a = word(t); tw = vm_measure(font, a);
    if (w > 0 && tw > w && font == 1) { font = 0; y++; tw = vm_measure(0, a); }
    if (w > 0 && tw > w) {   /* still too wide: whole words off its end, then letters */
        int n = 0, k;
        while (n < 255 && G16(a + 2u * (uint32_t)n)) n++;
        while (n > 1 && tw > w) {
            for (k = n - 1; k > 0 && G16(a + 2u * (uint32_t)k) != ' '; k--) ;
            n = k > 0 ? k : n - 1;
            G16(a + 2u * (uint32_t)n) = 0; tw = vm_measure(font, a);
        }
    }
    G32(e + 8) = (uint32_t)(al == 1 ? x + (w - tw) / 2 : al == 2 ? x + w - tw : x);
    G32(e + 0xC) = (uint32_t)y; G32(e + 0x10) = (uint32_t)(tw + 40);
    G32(e + 0x20) = col; G32(e + 0x2C) = (uint32_t)font; G32(e + 0x34) = a;
    draw(e);
    return tw;
}
static int vm_wrap(int font, int al, int x, int y, int w, int step, int max, uint32_t col, const char *t)   /* the lines used */
{
    char ln[128]; int lines = 0;
    while (*t && lines < max) {
        int i = 0, cut = 0;
        for (;;) {
            while (t[i] && t[i] != ' ' && i < (int)sizeof ln - 1) i++;
            memcpy(ln, t, (size_t)i); ln[i] = 0;
            if (cut && vm_width(font, ln) > w) break;
            cut = i;
            if (!t[i] || i >= (int)sizeof ln - 2) break;
            i++;
        }
        memcpy(ln, t, (size_t)cut); ln[cut] = 0;
        vm_text(font, al, x, y + lines * step, w, col, ln);
        t += cut; while (*t == ' ') t++;
        lines++;
    }
    return lines;
}
static void vm_panel(int x, int y, int w, int h) { vg_quad(s_vm_white, x, y, w, h, VM_BACK); vg_frame(x, y, w, h, 2, VM_LINE); }

/* ---- pictures ---- */
static int vm_hero(const char *key) { int h; for (h = 0; h < VS_NHERO; h++) if (!strcmp(s_vs_heroes[h][0], key)) return h; return 0; }
static void vm_pic(int h, int x, int y, int s, uint32_t edge, int dim)   /* h < 0: the unknown one's */
{
    uint32_t o = h >= 0 ? vg_tex(h) : 0;
    vg_quad(s_vm_white, x - 2, y - 2, s + 4, s + 4, edge);
    vg_quad(s_vm_white, x, y, s, s, VM_CELL);
    if (o) vg_quad(o, x, y, s, s, dim ? 0xFF484848u : 0xFFFFFFFFu);
    else if (h < 0) vm_text(1, 1, x, y + s / 2 - 16, s, COL_ON, "?");
    else vm_text(0, 1, x, y + s / 2 - 14, s, dim ? VM_DIM : COL_OFF, s_vs_heroes[h][1]);
}
static const char *vm_how(int h)
{
    int i;
    for (i = 0; i < RO_N; i++) if (!strcmp(ro_vskey(i), s_vs_heroes[h][0])) return ro_t(s_ro[i].how);
    return "";
}
static const char *vm_name(int h)   /* (the two Gandalfs told apart) */
{
    int i;
    for (i = 0; i < RO_N; i++) if (!strcmp(ro_vskey(i), s_vs_heroes[h][0])) return ro_name(i);
    return s_vs_heroes[h][1];
}
static const char *vm_side_name(int h)
{
    static const RoText hero = { "Hero", "Heroe", "Held", "Eroe", "Heros" }, vil = { "Villain", "Villano", "Schurke", "Malvagio", "Mechant" },
        big = { "Giant", "Gigante", "Riese", "Gigante", "Geant" };
    const char *s = vb_side(h);
    return ro_t(!strcmp(s, "Giant") ? big : !strcmp(s, "Villain") ? vil : hero);
}

/* ---- the players' cards' places (the mouse's too) ---- */
static int vm_cw(void) { int n = vg_n(); return (624 - 4 * (n - 1)) / n; }
static int vm_cx(int k) { return 8 + k * (vm_cw() + 4); }
static int vm_cy(void) { return VM_CY; }
static int vm_ch(void) { return VM_CH; }
/* the arenas' pictures, larger than the characters': 5 across */
static int vm_gcols(void) { return 5; }
static int vm_gpitch(void) { return 70; }
static int vm_gcell(void) { return 64; }

/* ---- the grid, and who is under the cursor ---- */
static void vm_grid(const int *lst, int n, int np)
{
    int i, k, x, y;
    for (i = 0; i < n; i++)
        vm_pic(lst[i], VG_X0 + (i % VG_COLS) * VG_PITCH, VG_Y0 + (i / VG_COLS) * VG_PITCH, VG_CELL, VM_LINE,
            s_vg_turn < np && !vs_hero_ok(s_vg_turn, lst[i]));
    if (vb_grid_on()) vm_pic(-1, VG_X0 + (n % VG_COLS) * VG_PITCH, VG_Y0 + (n / VG_COLS) * VG_PITCH, VG_CELL, VM_LINE, 0);
    for (k = 0; k < np; k++) if (s_vg_ready[k] && k != s_vg_turn) {   /* the chosen: a corner in each player's colour */
        int p = vg_pos(s_vs_hero[k]);
        x = VG_X0 + (p % VG_COLS) * VG_PITCH + ((k & 1) ? VG_CELL - 16 : 0); y = VG_Y0 + (p / VG_COLS) * VG_PITCH + ((k & 2) ? VG_CELL - 16 : 0);
        vg_quad(s_vm_white, x - 1, y - 1, 18, 18, 0xFF000000u); vg_quad(s_vm_white, x, y, 16, 16, vg_pcol(k));
    }
    if (s_vg_turn < np) {
        uint32_t c = vg_pcol(s_vg_turn);
        x = VG_X0 + (s_vg_cur % VG_COLS) * VG_PITCH; y = VG_Y0 + (s_vg_cur / VG_COLS) * VG_PITCH;
        vg_frame(x - 4, y - 4, VG_CELL + 8, VG_CELL + 8, 4, s_vg_focus == 0 ? c : (c & 0x00FFFFFFu) | 0x70000000u);
        if (s_vg_cur < n) {
            static const RoText no = { "Not for this side", "No es de este bando", "Nicht fuer diese Seite", "Non per questa fazione", "Pas pour ce camp" };
            int h = lst[s_vg_cur], ok = vs_hero_ok(s_vg_turn, h);
            vm_text(0, 2, 230, 299, 138, ok ? COL_OFF : 0xFF6080F0u, ok ? vm_side_name(h) : ro_t(no));
            vm_text(0, 0, 16, 299, 210, COL_ON, vm_name(h));
            vm_text(0, 0, 16, 315, 352, VM_WHITE, vm_how(h));
        } else {
            static const RoText rnd = { "Random", "Al azar", "Zufall", "A caso", "Au hasard" },
                what = { "The game picks for you", "El juego elige por ti", "Das Spiel waehlt fuer dich", "Il gioco sceglie per te", "Le jeu choisit pour vous" };
            vm_text(0, 0, 16, 299, 210, COL_ON, ro_t(rnd)); vm_text(0, 0, 16, 315, 352, VM_WHITE, ro_t(what));
        }
    } else {
        static const RoText all = { "Everyone is ready", "Todos listos", "Alle bereit", "Tutti pronti", "Tout le monde est pret" },
            how = { "Start, or press B to choose again", "Empieza, o pulsa B para volver a elegir", "Starten, oder B: neu waehlen", "Inizia, o premi B per scegliere di nuovo", "Commencez, ou B pour choisir encore" };
        vm_text(0, 0, 16, 299, 352, VM_GREEN, ro_t(all)); vm_text(0, 0, 16, 315, 352, COL_OFF, ro_t(how));
    }
}
static void vm_gallery(void)
{
    static const RoText rnd = { "Random arena", "Arena al azar", "Zufaellige Arena", "Arena a caso", "Arene au hasard" };
    int l[VS_NARENA + 1], cur, n = vg_gallery_list(l, &cur), i, c = vm_gcell(), x, y;
    for (i = 0; i < n; i++) {
        uint32_t o = vg_atex(l[i]);
        x = VG_X0 + 2 + (i % vm_gcols()) * vm_gpitch(); y = VG_Y0 + 2 + (i / vm_gcols()) * vm_gpitch();
        vg_quad(s_vm_white, x - 2, y - 2, c + 4, c + 4, VM_LINE);
        vg_quad(s_vm_white, x, y, c, c, VM_CELL);
        if (o) vg_quad(o, x, y, c, c, 0xFFFFFFFFu);
        else vm_text(0, 1, x, y + c / 2 - 14, c, COL_OFF, l[i] < VS_NARENA ? s_vs_arenas[l[i]].name : "?");
    }
    x = VG_X0 + 2 + (cur % vm_gcols()) * vm_gpitch(); y = VG_Y0 + 2 + (cur / vm_gcols()) * vm_gpitch();
    vg_frame(x - 4, y - 4, c + 8, c + 8, 4, COL_ON);
    if (n <= vm_gcols() && l[cur] < VS_NARENA) {   /* (one row only, Conquest's: the arena under the cursor, large, in the room left) */
        uint32_t o = vg_atex(l[cur]); if (o) { vg_quad(s_vm_white, 184 - 76, 136, 152, 152, VM_LINE); vg_quad(o, 184 - 74, 138, 148, 148, 0xFFFFFFFFu); } }
    vm_text(1, 1, 14, 294, 356, COL_ON, s_vs_arena_rand ? ro_t(rnd) : s_vs_arenas[s_vs_arena].name);
}

/* ---- Conquest: the arena between the two sides ---- */
static const char *vm_soldier_key(int villain, int c)   /* the class's soldier (the pike's of Rohan has the warrior's look) */
{
    return villain ? (c == 1 ? "urukarcher" : c == 2 ? "scout" : "urukhai") : c == 1 ? "rohanarcher" : "rohanwarrior";
}
static const char *vm_class_name(int c)
{
    static const RoText nm[3] = { { "Sword", "Espada", "Schwert", "Spada", "Epee" }, { "Archer", "Arquero", "Schuetze", "Arciere", "Archer" },
        { "Pike", "Pica", "Pike", "Picca", "Pique" } };
    return ro_t(nm[c < 0 || c > 2 ? 0 : c]);
}
static void vm_conquest(void)
{
    static const RoText what = { "Take the points and hold them: the enemy runs out of reinforcements. Fight well and you return as your side's hero.",
        "Toma los puntos y defiendelos: el enemigo se queda sin refuerzos. Lucha bien y volveras como el heroe de tu bando.",
        "Nimm die Punkte ein und halte sie: Dem Feind gehen die Verstaerkungen aus. Kaempfe gut, und du wirst zum Helden deiner Seite.",
        "Prendi i punti e difendili: il nemico resta senza rinforzi. Combatti bene e diventerai l'eroe della tua fazione.",
        "Prenez les points et tenez-les : l'ennemi manque de renforts. Battez-vous bien et devenez le heros de votre camp." };
    static const RoText yours = { "Your side", "Tu bando", "Deine Seite", "La tua parte", "Votre camp" }, foe = { "Enemy", "Enemigo", "Feind", "Nemico", "Ennemi" };
    static const RoText rnd = { "Random", "Al azar", "Zufall", "A caso", "Au hasard" };
    int v, mine = fin9_side(), c = cq3_menu_class();
    uint32_t o = vg_atex(s_vs_arena_rand ? VS_NARENA : s_vs_arena);
    vm_text(1, 1, 14, 58, 356, COL_ON, s_vs_arena_rand ? ro_t(rnd) : s_vs_arenas[s_vs_arena].name);
    vg_quad(s_vm_white, 142, 92, 100, 100, VM_LINE); vg_quad(s_vm_white, 144, 94, 96, 96, VM_CELL);
    if (o) vg_quad(o, 144, 94, 96, 96, 0xFFFFFFFFu);
    vm_text(1, 1, 138, 192, 108, VM_WHITE, tt_vs_cqx_menu_size() == 15 ? "15 vs 15" : "10 vs 10");
    for (v = 0; v < 2; v++) {
        int x = v ? 250 : 16, on = v == mine;
        vg_quad(s_vm_white, x, 88, 118, 178, on ? VM_BAR : 0xFF14120Fu);
        vg_frame(x, 88, 118, 178, on ? 3 : 1, on ? COL_ON : VM_LINE);
        vm_text(0, 1, x + 4, 87, 110, on ? VM_WHITE : VM_DIM, ro_t(on ? yours : foe));
        vm_text(1, 1, x + 4, 102, 110, on ? COL_ON : COL_OFF, c6s_menu_faction(v));
        vm_pic(vm_hero(vm_soldier_key(v, on ? c : 0)), x + 33, 131, 48, on ? COL_ON : VM_LINE, 0);
        vm_pic(vm_hero(v ? "lurtz" : "aragorn"), x + 33, 184, 48, on ? COL_ON : VM_LINE, 0);
        vm_text(0, 1, x + 4, 235, 110, on ? VM_WHITE : VM_DIM, v ? "Lurtz" : "Aragorn");
    }
    vm_wrap(0, 0, 18, 270, 348, 16, 5, COL_OFF, ro_t(what));
}
static void vm_card_conquest(void)
{
    static const RoText starts = { "You start as", "Empiezas como", "Du beginnst als", "Inizi come", "Vous commencez en" },
        ends = { "You rise to", "Asciendes a", "Du steigst auf zu", "Diventi", "Vous devenez" };
    int v = fin9_side(), c = cq3_menu_class(), y = VM_CY;
    vg_quad(s_vm_white, 8, y, 624, VM_CH, VM_BACK); vg_frame(8, y, 624, VM_CH, 2, VM_LINE); vg_quad(s_vm_white, 8, y, 624, 4, COL_ON);
    vm_pic(vm_hero(vm_soldier_key(v, c)), 18, y + 10, 58, VM_LINE, 0);
    vm_text(0, 0, 88, y + 4, 190, COL_OFF, ro_t(starts));
    vm_text(1, 0, 88, y + 19, 190, VM_WHITE, vm_class_name(c));
    vm_text(0, 0, 88, y + 43, 190, COL_OFF, c6s_menu_faction(v));
    vm_text(1, 1, 290, y + 22, 60, COL_ON, ">");
    vm_pic(vm_hero(v ? "lurtz" : "aragorn"), 370, y + 10, 58, COL_ON, 0);
    vm_text(0, 0, 440, y + 4, 186, COL_OFF, ro_t(ends));
    vm_text(1, 0, 440, y + 19, 186, COL_ON, v ? "Lurtz" : "Aragorn");
}

/* ---- the players' cards ---- */
static const char *vm_ctrl(int k, int small)   /* who plays; small: the short name, for four cards */
{
    static const RoText me = { "Human", "Humano", "Mensch", "Umano", "Humain" }, lv[4] = { { "CPU easy", "CPU facil", "CPU leicht", "CPU facile", "CPU facile" },
        { "CPU normal", "CPU normal", "CPU normal", "CPU media", "CPU moyen" }, { "CPU hard", "CPU dificil", "CPU schwer", "CPU dura", "CPU dur" },
        { "CPU expert", "CPU experta", "CPU Experte", "CPU esperta", "CPU experte" } };
    int c = vs_ctrl_now(k);
    (void)small;
    return ro_t(c <= 0 || c > 4 ? me : lv[c - 1]);
}
static void vm_card(int k, int np, const int *lst, int n)
{
    static const RoText ready = { "Ready", "Listo", "Bereit", "Pronto", "Pret" }, choosing = { "Choosing", "Eligiendo", "Waehlt", "Sceglie", "Choisit" },
        waiting = { "Waiting", "En espera", "Wartet", "In attesa", "En attente" }, team = { "Team %d", "Equipo %d", "Team %d", "Team %d", "Equipe %d" },
        heroes = { "Heroes", "Heroes", "Helden", "Eroi", "Heros" }, vils = { "Villains", "Villanos", "Schurken", "Malvagi", "Mechants" },
        rnds = { "Random", "Al azar", "Zufall", "A caso", "Au hasard" };
    int x = vm_cx(k), y = VM_CY, w = vm_cw(), act = k == s_vg_turn, on = s_vg_ready[k], big = np <= 3, pic = big ? 58 : 36, tx, tw;
    int h = act && s_vg_focus == 0 && n > 0 && s_vg_cur < n ? lst[s_vg_cur] : s_vs_hero[k], rnd = act && s_vg_focus == 0 && n > 0 && vb_random(n);
    const char *st = ro_t(on ? ready : act ? choosing : waiting), *nm = rnd ? ro_t(rnds) : vm_name(h);
    uint32_t col = vg_pcol(k), stc = on ? VM_GREEN : act ? COL_ON : VM_DIM; char tag[48], tm[24];
    int blank = !on && !act;   /* (his turn has not come: his last hero, faint) */
    vg_quad(s_vm_white, x, y, w, VM_CH, VM_BACK);
    vg_frame(x, y, w, VM_CH, 2, act ? col : VM_LINE);
    vg_quad(s_vm_white, x, y, w, 4, col);
    snprintf(tag, sizeof tag, "P%d", k + 1);
    if (s_vs_mode == 0 && np == 4) {
        if (s_vs_format == VS_HVV) snprintf(tag, sizeof tag, "P%d %s", k + 1, ro_t(vs_villain_name(s_vs_heroes[s_vs_hero[k & 1]][0]) ? vils : heroes));
        else if (s_vs_format == 1 || s_vs_format == VS_4V4) {
            snprintf(tm, sizeof tm, ro_t(team), (k & 1) + 1);
            if (s_vs_format == VS_4V4) snprintf(tag, sizeof tag, "P%d+%d %s", k + 1, k + 5, tm); else snprintf(tag, sizeof tag, "P%d %s", k + 1, tm);
        }
    }
    vm_pic(rnd ? -1 : h, x + (big ? 9 : 7), y + 10, pic, blank ? VM_LINE : col, blank);
    tx = x + (big ? 9 : 7) + pic + (big ? 10 : 5); tw = x + w - (big ? 8 : 2) - tx;
    if (big) {
        int sw = vm_width(0, st);
        vm_text(0, 2, x + w - 8 - sw, y + 3, sw + 1, stc, st);
        vm_text(0, 0, tx, y + 3, tw - sw - 8, col, tag);
        vm_text(1, 0, tx, y + 20, tw, blank ? VM_DIM : VM_WHITE, nm);
        if (np == 1 && s_vg_focus) {   /* (alone, chosen: what he is like; before, it is under the grid) */
            vm_text(0, 0, tx, y + 45, tw, COL_OFF, rnd ? "" : vm_how(h));
        } else {
            sw = rnd ? 0 : vm_width(0, vm_side_name(h));
            if (sw && np <= 2) vm_text(0, 2, x + w - 8 - sw, y + 45, sw + 1, blank ? VM_DIM : COL_OFF, vm_side_name(h)); else sw = 0;
            vm_text(0, 0, tx, y + 45, tw - sw - 8, blank ? VM_DIM : COL_OFF, vm_ctrl(k, 0));
        }
    } else {   /* four: the name across the bottom */
        vm_text(0, 0, tx, y + 2, tw, col, tag);
        vm_text(0, 0, tx, y + 17, tw, COL_OFF, vm_ctrl(k, 1));
        vm_text(0, 0, tx, y + 32, tw, stc, st);
        if (!rnd && vm_width(0, nm) > w - 6) nm = "Gandalf";   /* (the only long ones: his picture tells which) */
        vm_text(1, 1, x + 3, y + 49, w - 6, blank ? VM_DIM : VM_WHITE, nm);
    }
}

/* ---- the settings, and what the chosen one does ---- */
static const char *vm_label(int i)
{
    static const RoText start = { "START", "EMPEZAR", "STARTEN", "INIZIA", "COMMENCER" }, players = { "Players", "Jugadores", "Spieler", "Giocatori", "Joueurs" },
        army = { "Army", "Ejercito", "Armee", "Esercito", "Armee" }, side = { "Side", "Bando", "Seite", "Fazione", "Camp" },
        arena = { "Arena", "Arena", "Arena", "Arena", "Arene" }, rounds = { "Rounds", "Rondas", "Runden", "Round", "Manches" },
        wave = { "First wave", "Oleada inicial", "Erste Welle", "Prima ondata", "Vague initiale" }, mode = { "Mode", "Modo", "Modus", "Modalita", "Mode" },
        diff = { "Difficulty", "Dificultad", "Schwierigkeit", "Difficolta", "Difficulte" }, cam = { "Camera", "Camara", "Kamera", "Telecamera", "Camera" },
        cls = { "Class", "Clase", "Klasse", "Classe", "Classe" };
    static char p[4];
    if (i == 0) return ro_t(start);
    if (i >= 6) { snprintf(p, sizeof p, "P%d", i - 5); return p; }
    if (i == 1 && vs_cqxm_on()) return ro_t(army);
    if (vg_side_row(i)) return ro_t(side);
    if (vg_class_row(i)) return ro_t(cls);
    if (i == 4 && (vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode)) return ro_t(diff);
    if (i == 3 && s_vs_mode == 2) return ro_t(wave);
    return ro_t(i == 1 ? players : i == 2 ? arena : i == 3 ? rounds : i == 4 ? mode : cam);
}
/* the arenas' names for the narrow column (the whole name is at the top of the page), by the level's index */
static const char *vm_arena(int level)
{
    static const RoText nm[14] = { { "Mount Doom", "Monte del Destino", "Schicksalsberg", "Monte Fato", "Mont Destin" },
        { "Weathertop", "Los Vientos", "Wetterspitze", "Colle Vento", "Mont Venteux" }, { "Gates of Moria", "Moria", "Moria", "Moria", "Moria" },
        { "Balin's Tomb", "Tumba de Balin", "Balins Grab", "Balin", "Tombe de Balin" }, { "Amon Hen", "Amon Hen", "Amon Hen", "Amon Hen", "Amon Hen" },
        { "Fangorn", "Fangorn", "Fangorn", "Fangorn", "Fangorn" }, { "Plains of Rohan", "Rohan", "Rohan", "Rohan", "Rohan" },
        { "Westfold", "Folde Oeste", "Westfold", "Westfold", "Westfold" }, { "To Helm's Deep", "Al Abismo", "Helms Klamm", "Fosso di Helm", "Gouffre de Helm" },
        { "Deeping Wall", "Muro del Bajo", "Klammwall", "Muro del Fosso", "Mur du Gouffre" }, { "Breached Wall", "Muro abierto", "Bresche", "La breccia", "La breche" },
        { "Hornburg", "Cuernavilla", "Hornburg", "Trombatorrione", "Fort-le-Cor" }, { "Orthanc", "Orthanc", "Orthanc", "Orthanc", "Orthanc" },
        { "Orthanc Summit", "Cima de Orthanc", "Orthanc-Spitze", "Cima di Orthanc", "Haut d'Orthanc" } };
    return ro_t(nm[level >= 0 && level < 14 ? level : 0]);
}
static void vm_value(int i, char *t, int n)
{
    static const RoText fmt[VS_NFORMAT] = { { "1 vs 1", "1 vs 1", "1 vs 1", "1 vs 1", "1 vs 1" }, { "2 vs 2", "2 vs 2", "2 vs 2", "2 vs 2", "2 vs 2" },
        { "1v1v1", "1v1v1", "1v1v1", "1v1v1", "1v1v1" },
        { "1v1v1v1", "1v1v1v1", "1v1v1v1", "1v1v1v1", "1v1v1v1" },
        { "By sides", "Por bandos", "Nach Seiten", "Per fazioni", "Par camps" }, { "4 vs 4", "4 vs 4", "4 vs 4", "4 vs 4", "4 vs 4" } };
    static const RoText solo = { "1 player", "1 jugador", "1 Spieler", "1 giocatore", "1 joueur" }, duo = { "2 players", "2 jugadores", "2 Spieler", "2 giocatori", "2 joueurs" },
        rnd = { "Random", "Al azar", "Zufall", "A caso", "Au hasard" }, goal = { "Win %d", "Gana %d", "Siege: %d", "Vinci %d", "Gagner %d" },
        dm = { "Deathmatch", "A muerte", "Deathmatch", "Deathmatch", "A mort" }, trolls = { "Trolls", "Trolls", "Trolle", "Troll", "Trolls" },   /* (short: the whole name was cut) */
        whole = { "Everyone", "Todos", "Alle", "Tutti", "Tous" }, follow = { "Player", "Jugador", "Spieler", "Giocatore", "Joueur" },
        easy = { "Easy", "Facil", "Leicht", "Facile", "Facile" }, norm = { "Normal", "Normal", "Normal", "Normale", "Normale" }, hard = { "Hard", "Dificil", "Schwer", "Difficile", "Difficile" };
    if (s_vg_lock && vb_lockval(i, t, n)) { if (s_vg_lock < 3) snprintf(t, (size_t)n, "%s", ro_t(fmt[s_vg_lock == 1 ? VS_HVV : 1])); return; }
    vg_value(i, t, n);
    if (vg_class_row(i)) snprintf(t, (size_t)n, "%s", vm_class_name(cq3_menu_class()));
    else if (i == 1 && !vs_cqxm_on() && !vg_side_row(1) && s_vs_mode == 2) snprintf(t, (size_t)n, "%s", ro_t(vg_n() == 1 ? solo : duo));
    else if (i == 1 && s_vs_mode == 0) { vs_format_load(); snprintf(t, (size_t)n, "%s", ro_t(fmt[s_vs_format >= 0 && s_vs_format < VS_NFORMAT ? s_vs_format : 0])); }
    else if (i == 2 && s_vs_arena_rand && vs_b7_on()) snprintf(t, (size_t)n, "%s", ro_t(rnd));
    else if (i == 2) snprintf(t, (size_t)n, "%s", vm_arena(s_vs_arenas[s_vs_arena].level));
    else if (i == 3 && s_vs_mode == 2) snprintf(t, (size_t)n, "%d", s_vs_sv_start_i);
    else if (i == 3 && s_vs_mode < 2) snprintf(t, (size_t)n, ro_t(goal), tt_vs_goal_pick());
    else if (i == 4 && (vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode)) {
        if (!strstr(t, "(ENV)")) snprintf(t, (size_t)n, "%s", ro_t(!strncmp(t, "Easy", 4) || !strncmp(t, tt_mode_text("Easy", "Facil"), 4) ? easy : !strcmp(t, "Normal") ? norm : hard));
    }
    else if (i == 4 && s_vs_mode < 2) snprintf(t, (size_t)n, "%s", ro_t(s_vs_mode ? trolls : dm));
    else if (i == 5) snprintf(t, (size_t)n, "%s", ro_t(tt_vs_camera_mode() ? whole : follow));
    else if (i >= 6 && i - 6 < vg_n()) snprintf(t, (size_t)n, "%s", vm_ctrl(i - 6, 0));
}
static const char *vm_help(int i, int np)
{
    static const RoText grid = { "A chooses. The settings are to the right.", "A elige. Los ajustes estan a la derecha de las fotos.", "A waehlt. Die Einstellungen sind rechts der Bilder.", "A sceglie. Le impostazioni sono a destra delle foto.", "A choisit. Les reglages sont a droite des images." },
        go = { "Everything is ready: press A to begin.", "Todo listo: pulsa A para empezar.", "Alles bereit: A zum Starten.", "Tutto pronto: premi A per iniziare.", "Tout est pret : A pour commencer." },
        wait = { "Someone has yet to choose. Y fills the empty places.", "Falta alguien por elegir. Y completa los huecos.", "Es fehlt noch eine Figur. Y fuellt die Plaetze.", "Manca una scelta. Y riempie i posti vuoti.", "Il manque un choix. Y remplit les places." },
        army = { "Fighters on each side at the same time.", "Combatientes de cada bando a la vez.", "So viele kaempfen je Seite zugleich.", "Combattenti per parte allo stesso tempo.", "Combattants par camp en meme temps." },
        side = { "For the free peoples, or for the White Hand.", "Con los pueblos libres o con la Mano Blanca.", "Fuer die freien Voelker oder die Weisse Hand.", "Per i popoli liberi o per la Mano Bianca.", "Pour les peuples libres ou la Main Blanche." },
        arena = { "Where you fight. Left and right change it.", "El campo de batalla. Cambia con izquierda y derecha.", "Der Kampfplatz. Links und rechts wechseln ihn.", "Dove si combatte. Cambia con sinistra e destra.", "Le lieu du combat. Gauche et droite le changent." },
        rounds = { "Rounds to win to take the match.", "Rondas que hay que ganar para llevarse la partida.", "So viele Runden braucht der Sieg.", "Round da vincere per la partita.", "Manches a gagner pour la victoire." },
        wave = { "The wave you begin with. The further on, the harder.", "La oleada con la que empiezas. Cuanto mas alta, mas dura.", "Mit dieser Welle beginnst du. Je hoeher, desto haerter.", "L'ondata da cui inizi. Piu e alta, piu e dura.", "La vague de depart. Plus elle est haute, plus c'est dur." },
        solo = { "You alone against the horde.", "Tu solo contra la horda.", "Du allein gegen die Horde.", "Tu solo contro l'orda.", "Vous seul contre la horde." },
        duo = { "Two together against the horde.", "Dos juntos contra la horda.", "Zu zweit gegen die Horde.", "In due contro l'orda.", "A deux contre la horde." },
        one = { "A duel, one against one.", "Un duelo, uno contra uno.", "Ein Duell, einer gegen einen.", "Un duello, uno contro uno.", "Un duel, un contre un." },
        two = { "P1 and P3 against P2 and P4.", "P1 y P3 contra P2 y P4.", "P1 und P3 gegen P2 und P4.", "P1 e P3 contro P2 e P4.", "P1 et P3 contre P2 et P4." },
        ffa = { "Everyone for himself: the last one standing wins.", "Todos contra todos: gana el ultimo en pie.", "Jeder gegen jeden: Der Letzte gewinnt.", "Tutti contro tutti: vince l'ultimo in piedi.", "Chacun pour soi : le dernier debout gagne." },
        hvv = { "Two heroes against two villains.", "Dos heroes contra dos villanos.", "Zwei Helden gegen zwei Schurken.", "Due eroi contro due malvagi.", "Deux heros contre deux mechants." },
        four = { "Teams of four: each player brings a companion.", "De cuatro en cuatro: cada uno trae un companero.", "Viererteams: Jeder bringt einen Gefaehrten mit.", "Squadre da quattro: ognuno porta un compagno.", "Equipes de quatre : chacun amene un compagnon." },
        needs = { "Turn on the extra heroes in Options for this.", "Activa los heroes extra en Opciones.", "Dafuer die Extra-Helden in den Optionen einschalten.", "Attiva gli eroi extra nelle Opzioni.", "Activez les heros en plus dans les Options." },
        troll = { "Troll Battle is one against one.", "La batalla del troll es uno contra uno.", "Trollkampf: einer gegen einen.", "La lotta col troll e uno contro uno.", "Combat du troll : un contre un." },
        mode = { "Another mode: the characters are chosen again.", "Al cambiar de modo se vuelve a elegir personaje.", "Anderer Modus: Die Figuren werden neu gewaehlt.", "Cambiando modalita si sceglie di nuovo.", "Autre mode : on choisit de nouveau." },
        diff = { "How strong and daring the enemy is.", "Lo fuerte y atrevido que es el enemigo.", "Wie stark und kuehn der Feind ist.", "Quanto e forte e audace il nemico.", "La force et l'audace de l'ennemi." },
        whole = { "The camera keeps everyone in sight.", "La camara tiene a todos a la vista.", "Die Kamera zeigt alle Kaempfer.", "La telecamera inquadra tutti.", "La camera garde tout le monde en vue." },
        follow = { "The camera stays behind the player.", "La camara va detras del jugador.", "Die Kamera folgt dem Spieler.", "La telecamera segue il giocatore.", "La camera suit le joueur." },
        who = { "A person or the computer, and how well it fights.", "Una persona o la maquina, y lo bien que lucha.", "Mensch oder Computer, und wie gut er kaempft.", "Una persona o il computer, e quanto e bravo.", "Une personne ou l'ordinateur, et son niveau." },
        cls[3] = { { "Shield and strength: stops arrows and hunts archers.", "Escudo y aguante: para flechas y caza arqueros.", "Schild und Kraft: haelt Pfeile ab, jagt Schuetzen.", "Scudo e forza: ferma le frecce, caccia gli arcieri.", "Bouclier et force : arrete les fleches, chasse les archers." },
            { "The bow is best from afar; the dagger is weak.", "El arco rinde de lejos; la daga es floja.", "Der Bogen trifft von weitem; der Dolch ist schwach.", "L'arco rende da lontano; il pugnale e debole.", "L'arc est fort de loin ; la dague est faible." },
            { "Long reach, deadly to bosses, but no shield.", "Largo alcance, mortal para los jefes, sin escudo.", "Grosse Reichweite, toedlich fuer Anfuehrer, kein Schild.", "Lunga portata, letale coi capi, senza scudo.", "Longue portee, mortelle aux chefs, sans bouclier." } };
    if (s_vg_focus == 0) return ro_t(grid);
    if (i == 0) return ro_t(s_vg_turn >= np ? go : wait);
    if (i == 1 && vs_cqxm_on()) return ro_t(army);
    if (vg_side_row(i)) return ro_t(side);
    if (vg_class_row(i)) return ro_t(cls[cq3_menu_class() < 0 || cq3_menu_class() > 2 ? 0 : cq3_menu_class()]);
    if (i == 1) {
        if (s_vg_lock == 1) return ro_t(needs);
        if (s_vs_mode == 1) return ro_t(troll);
        if (s_vs_mode == 2) return ro_t(np == 1 ? solo : duo);
        if (s_vs_mode == 3) return ro_t(solo);
        return ro_t(s_vs_format == 0 ? one : s_vs_format == 1 ? two : s_vs_format == VS_HVV ? hvv : s_vs_format == VS_4V4 ? four : ffa);
    }
    if (i == 2) return ro_t(arena);
    if (i == 3) return ro_t(s_vs_mode == 2 ? wave : rounds);
    if (i == 4 && s_vg_lock == 3) return ro_t(needs);
    if (i == 4) return ro_t((vs_svm() || vs_cqm()) && vs44_menu_diff(s_vs_mode) ? diff : mode);
    if (i == 5) return ro_t(tt_vs_camera_mode() ? whole : follow);
    return ro_t(who);
}
static void vm_settings(int np)
{
    int i, y = VG_PY, last = VG_PY, max; char t[96];
    if (s_vg_lock && !(s_vg_focus == 1 && s_vg_row == (s_vg_lock == 3 ? 4 : 1))) s_vg_lock = 0;   /* (B10b) */
    for (i = 0; i < VG_NROW; i++) {
        int sel = s_vg_focus == 1 && s_vg_row == i, off = i >= 6 && i - 6 >= np, lw; uint32_t c;
        if (vg_hide(i)) continue;
        y = vg_vy(i);
        if (i == 0) {   /* the button */
            int ok = s_vg_turn >= np;
            vg_quad(s_vm_white, 392, y, 232, 27, sel ? VM_BAR : ok ? 0xFF26301Cu : 0xFF1C1A18u);
            vg_frame(392, y, 232, 27, sel ? 3 : 1, sel ? COL_ON : ok ? VM_GREEN : VM_LINE);
            vm_text(1, 1, 396, y - 2, 224, sel ? COL_ON : ok ? VM_GREEN : COL_OFF, vm_label(0));
            continue;
        }
        if (off) continue;   /* (a player who is not in: no row) */
        last = y;
        if (sel) { vg_quad(s_vm_white, 388, y + 4, 240, VG_PSTEP, VM_BAR); vg_quad(s_vm_white, 388, y + 4, 4, VG_PSTEP, COL_ON); }
        c = sel ? COL_ON : i >= 6 ? vg_pcol(i - 6) : COL_OFF;
        lw = vm_text(1, 0, 398, y, 118, c, vm_label(i));
        vm_value(i, t, sizeof t);
        max = 612 - (398 + lw + 24);
        lw = vm_text(1, 2, 612 - max, y, max, s_vg_lock && i == (s_vg_lock == 3 ? 4 : 1) ? VM_DIM : sel ? COL_ON : VM_WHITE, t);
        if (sel) { vm_text(0, 0, 612 - lw - 14, y + 1, 0, COL_ON, "<"); vm_text(0, 0, 616, y + 1, 0, COL_ON, ">"); }
    }
    y = last + VG_PSTEP + 6;
    if (vs_svm() && vs42_menu_on(2)) {   /* the arena's best */
        static const RoText rec = { "Record", "Record", "Rekord", "Record", "Record" }, none = { "none yet", "todavia no", "noch keiner", "nessuno", "aucun" },
            each = { "one per arena", "uno por arena", "je Arena einer", "uno per arena", "un par arene" };
        int arena = s_vs_arena_rand ? -1 : s_vs_arenas[s_vs_arena].level;
        if (arena != vs42_record_arena) vs42_read_record(arena);
        vg_quad(s_vm_white, 392, y + 2, 232, 24, 0xFF1C1A18u);
        vm_text(0, 0, 400, y, 90, COL_OFF, ro_t(rec));
        if (arena >= 0 && vs42_record_ok && vs42_record_best) snprintf(t, sizeof t, "%u", vs42_record_best);
        else snprintf(t, sizeof t, "%s", ro_t(arena < 0 ? each : none));
        vm_text(0, 2, 480, y, 136, COL_ON, t);
        y += 28;
    }
    vg_quad(s_vm_white, 392, y + 2, 232, 1, VM_LINE);
    max = (347 - (y + 2)) / 15;
    vm_wrap(0, 0, 396, y - 1, 228, 15, max > 5 ? 5 : max, COL_OFF, vm_help(s_vg_row, np));
}

/* ---- the class page and the rules ---- */
static void vm_class_page(void)
{
    static const RoText title = { "CHOOSE YOUR CLASS", "ELIGE TU CLASE", "WAEHLE DEINE KLASSE", "SCEGLI LA TUA CLASSE", "CHOISISSEZ VOTRE CLASSE" },
        foot = { "< > Choose    %s: Start    %s: Back", "< > Elegir    %s: Empezar    %s: Volver", "< > Waehlen    %s: Starten    %s: Zurueck", "< > Scegli    %s: Inizia    %s: Indietro", "< > Choisir    %s: Commencer    %s: Retour" };
    static const RoText ln[3][4] = {
        { { "More health", "Mas vida", "Mehr Leben", "Piu vita", "Plus de vie" }, { "Shield against arrows", "Escudo contra flechas", "Schild gegen Pfeile", "Scudo contro frecce", "Bouclier anti-fleches" },
          { "Strong on archers", "Fuerte con arqueros", "Stark bei Schuetzen", "Forte con gli arcieri", "Fort contre archers" }, { "Weak on bosses", "Floja contra jefes", "Schwach bei Bossen", "Debole contro i capi", "Faible contre chefs" } },
        { { "Bow, 60 arrows", "Arco, 60 flechas", "Bogen, 60 Pfeile", "Arco, 60 frecce", "Arc, 60 fleches" }, { "The quiver refills", "El carcaj se rellena", "Koecher fuellt sich", "La faretra si riempie", "Carquois sans fin" },
          { "Stronger from afar", "Mas fuerte de lejos", "Von weitem staerker", "Piu forte da lontano", "Plus fort de loin" }, { "Weak up close", "Flojo de cerca", "Schwach im Nahkampf", "Debole da vicino", "Faible de pres" } },
        { { "Long reach", "Largo alcance", "Grosse Reichweite", "Lunga portata", "Longue portee" }, { "Strong on bosses", "Fuerte con jefes", "Stark bei Bossen", "Forte contro i capi", "Fort contre chefs" },
          { "Tough on a point", "Firme en los puntos", "Zaeh am Punkt", "Resiste sui punti", "Solide sur un point" }, { "No shield", "Sin escudo", "Kein Schild", "Senza scudo", "Sans bouclier" } } };
    int c, i, cur = cq3_menu_class(), v = fin9_side(); char t[96];
    vm_panel(8, 58, 624, 289);
    vm_text(1, 1, 14, 58, 612, COL_ON, ro_t(title));
    for (c = 0; c < 3; c++) {
        int x = 24 + c * 200, sel = c == cur;
        vg_quad(s_vm_white, x, 92, 192, 200, sel ? VM_BAR : 0xFF1C1A18u);
        vg_frame(x, 92, 192, 200, sel ? 3 : 1, sel ? COL_ON : VM_LINE);
        vm_pic(vm_hero(vm_soldier_key(v, c)), x + 60, 102, 72, sel ? COL_ON : VM_LINE, 0);
        vm_text(1, 1, x + 6, 172, 180, sel ? COL_ON : VM_WHITE, vm_class_name(c));
        for (i = 0; i < 4; i++) vm_text(0, 1, x + 5, 197 + i * 19, 182, i == 3 ? (sel ? 0xFF90A8F0u : 0xFF687CB0u) : sel ? VM_WHITE : COL_OFF, ro_t(ln[c][i]));
    }
    snprintf(t, sizeof t, ro_t(foot), ro_key(0, "A"), ro_key(1, "B"));
    vm_text(1, 1, 14, 304, 612, VM_WHITE, t);
}
static void vm_rules(void)
{
    static const RoText tv = { "VERSUS", "VERSUS", "VERSUS", "VERSUS", "VERSUS" }, ts = { "SURVIVAL", "SUPERVIVENCIA", "UEBERLEBEN", "SOPRAVVIVENZA", "SURVIE" }, tc = { "CONQUEST", "CONQUISTA", "EROBERUNG", "CONQUISTA", "CONQUETE" };
    static const RoText rv[5] = {
        { "The last one standing, or the last team, wins the round. Win the rounds you set to win the match.", "Gana la ronda el ultimo en pie, o el ultimo equipo. Quien gane las rondas elegidas se lleva la partida.", "Wer zuletzt steht, gewinnt die Runde. Wer die gewaehlten Runden gewinnt, siegt.", "Vince il round l'ultimo in piedi, o l'ultima squadra. Chi vince i round scelti vince la partita.", "Le dernier debout, ou la derniere equipe, gagne la manche. Gagnez les manches choisies pour vaincre." },
        { "In teams, P1 and P3 fight P2 and P4. Companions cannot hurt each other.", "Por equipos, P1 y P3 luchan contra P2 y P4. Los companeros no se hacen dano.", "In Teams kaempfen P1 und P3 gegen P2 und P4. Gefaehrten verletzen sich nicht.", "A squadre, P1 e P3 contro P2 e P4. I compagni non si fanno male.", "En equipe, P1 et P3 contre P2 et P4. Les compagnons ne se blessent pas." },
        { "Heroes against villains: two and two, each with his own kind. It needs the extra heroes.", "Heroes contra villanos: dos y dos, cada uno con los suyos. Necesita los heroes extra.", "Helden gegen Schurken: zwei gegen zwei. Dafuer braucht es die Extra-Helden.", "Eroi contro malvagi: due contro due. Servono gli eroi extra.", "Heros contre mechants : deux contre deux. Il faut les heros en plus." },
        { "Troll Battle: one player is the troll, the other must bring him down.", "Batalla del troll: un jugador es el troll y el otro debe derribarlo.", "Trollkampf: Einer spielt den Troll, der andere muss ihn faellen.", "Lotta col troll: uno e il troll, l'altro deve abbatterlo.", "Combat du troll : l'un est le troll, l'autre doit l'abattre." },
        { "%s: the computer takes the empty places, or changes its level.", "%s: la maquina ocupa los huecos libres, o cambia de nivel.", "%s: Der Computer fuellt freie Plaetze oder aendert seine Staerke.", "%s: il computer riempie i posti vuoti, o cambia livello.", "%s : l'ordinateur prend les places vides, ou change de niveau." } };
    static const RoText rs[5] = {
        { "Wave after wave comes for you. Hold out as long as you can.", "Las oleadas no paran. Aguanta todo lo que puedas.", "Welle um Welle greift an. Halte durch, so lange du kannst.", "Un'ondata dopo l'altra. Resisti piu che puoi.", "Les vagues se suivent. Tenez aussi longtemps que possible." },
        { "Every few waves a chief leads the attack: watch his great blows.", "Cada pocas oleadas ataca un jefe: vigila sus golpes grandes.", "Alle paar Wellen fuehrt ein Anfuehrer: Achte auf seine grossen Hiebe.", "Ogni poche ondate attacca un capo: attento ai suoi colpi.", "Toutes les quelques vagues, un chef attaque : gare a ses grands coups." },
        { "Each kill gives points. Spend them between waves on life, arrows and upgrades.", "Cada baja da puntos. Gastalos entre oleadas en vida, flechas y mejoras.", "Jeder Sieg bringt Punkte: fuer Leben, Pfeile und Verbesserungen zwischen den Wellen.", "Ogni uccisione da punti: spendili tra le ondate in vita, frecce e migliorie.", "Chaque ennemi rapporte des points : vie, fleches et ameliorations entre les vagues." },
        { "With two, stay close: you can raise your companion when he falls.", "Si sois dos, id juntos: puedes levantar al companero que cae.", "Zu zweit: Bleibt zusammen, dann koennt ihr einander aufhelfen.", "In due restate vicini: puoi rialzare il compagno che cade.", "A deux, restez proches : vous pouvez relever votre compagnon." },
        { "Your best score is kept for each arena.", "Se guarda tu mejor marca en cada arena.", "Dein bestes Ergebnis wird je Arena gespeichert.", "Il tuo record si salva per ogni arena.", "Votre meilleur score est garde pour chaque arene." } };
    static const RoText rc[5] = {
        { "Two armies fight for the points of the map. Stand by a point to take it.", "Dos ejercitos luchan por los puntos del mapa. Quedate junto a un punto para tomarlo.", "Zwei Armeen kaempfen um die Punkte der Karte. Bleib an einem Punkt, um ihn einzunehmen.", "Due eserciti lottano per i punti della mappa. Resta vicino a un punto per prenderlo.", "Deux armees se disputent les points de la carte. Restez pres d'un point pour le prendre." },
        { "The side with more points wears down the enemy's reinforcements, and so does every kill.", "Quien tiene mas puntos desgasta los refuerzos del rival, y cada baja tambien.", "Wer mehr Punkte haelt, zehrt an den Verstaerkungen des Feindes, und jeder Sieg auch.", "Chi ha piu punti logora i rinforzi nemici, e ogni uccisione pure.", "Qui tient plus de points use les renforts ennemis, chaque mort aussi." },
        { "Fight well and earn merit: with enough of it you return as Aragorn or Lurtz.", "Lucha bien y gana merito: con el suficiente vuelves como Aragorn o Lurtz.", "Kaempfe gut und sammle Verdienste: Dann kehrst du als Aragorn oder Lurtz zurueck.", "Combatti bene e ottieni merito: tornerai come Aragorn o Lurtz.", "Battez-vous bien : avec assez de merite, vous revenez en Aragorn ou Lurtz." },
        { "When you fall you come back, and you can change your class.", "Al caer vuelves a la lucha, y puedes cambiar de clase.", "Wenn du faellst, kommst du zurueck und kannst die Klasse wechseln.", "Se cadi torni in battaglia, e puoi cambiare classe.", "Si vous tombez, vous revenez et pouvez changer de classe." },
        { "The side left without reinforcements loses.", "Pierde el bando que se queda sin refuerzos.", "Wer keine Verstaerkungen mehr hat, verliert.", "Perde chi resta senza rinforzi.", "Le camp sans renforts perd." } };
    static const RoText bye = { "%s: Back", "%s: Volver", "%s: Zurueck", "%s: Indietro", "%s: Retour" };
    const RoText *r = vs_svm() ? rs : vs_cqm() ? rc : rv; int i, y = 88; char t[160];
    vm_panel(8, 58, 624, 289);
    vm_text(1, 1, 14, 60, 612, COL_ON, ro_t(vs_svm() ? ts : vs_cqm() ? tc : tv));
    for (i = 0; i < 5 && y < 306; i++) {
        snprintf(t, sizeof t, ro_t(r[i]), ro_key(3, "Y"));
        vg_quad(s_vm_white, 24, y + 13, 6, 6, COL_ON);
        y += 19 * vm_wrap(1, 0, 40, y, 580, 19, 3, VM_WHITE, t) + 8;
    }
    snprintf(t, sizeof t, ro_t(bye), ro_key(1, "B"));
    vm_text(0, 2, 400, 322, 220, COL_OFF, t);
}
static void vm_hint(int np)   /* Y's, at the bottom left */
{
    static const RoText rest = { "%s: Pick the rest", "%s: Elegir el resto", "%s: Rest waehlen", "%s: Scegli gli altri", "%s: Choisir le reste" },
        fill = { "%s: Fill with CPU", "%s: Completar con CPU", "%s: Mit CPU fuellen", "%s: Riempi con CPU", "%s: Completer avec CPU" },
        level = { "%s: CPU level", "%s: Nivel de la CPU", "%s: CPU-Staerke", "%s: Livello CPU", "%s: Niveau CPU" };
    int k, open = 0, lv = 0; char t[64];
    if (!vb_grid_on()) return;
    for (k = 1; k < np; k++) { if (!s_vg_ready[k]) open = 1; if (!lv && vs_ctrl_now(k) > 0) lv = 1; }
    if (!open && !lv) return;
    snprintf(t, sizeof t, ro_t(open ? (vs_sv_human(0) ? rest : fill) : level), ro_key(3, "Y"));
    vm_text(1, 0, 24, back_y(), 256, COL_OFF, t);
}
static void vm_draw(void)
{
    int lst[VS_NHERO], n = vg_list(lst), np = vg_n(), k;
    s_vg_made = 0; s_vm_white = vg_tex(VS_NHERO);
    vs_ctrl_load();
    if (s_vg_turn > np) s_vg_turn = np;
    if (s_vg_cur >= vb_ncell(n)) s_vg_cur = vb_ncell(n) - 1;
    if (s_vg_cur < 0) s_vg_cur = 0;
    if (fin9_on()) { s_vg_ready[0] = 1; s_vg_turn = np; if (s_vg_focus == 0) { s_vg_focus = 1; s_vg_row = 0; } }   /* (FIN9) no grid */
    if (s_vg_help) { if (s_vg_help == 2) vm_class_page(); else vm_rules(); }
    else {
        vm_panel(8, 58, 368, 289); vm_panel(384, 58, 248, 289);
        if (vg_gallery()) { vm_gallery(); n = 0; }
        else if (fin9_on()) vm_conquest();
        else vm_grid(lst, n, np);
        vm_settings(np);
        vm_hint(np);
    }
    if (fin9_on()) vm_card_conquest();
    else for (k = 0; k < np; k++) vm_card(k, np, lst, s_vg_help ? 0 : n);
}

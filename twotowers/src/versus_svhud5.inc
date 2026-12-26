/* (SVHUD5, jefes43) Survival's own screen, alone and not split:
 *   - top right a dark panel with a bronze frame: the wave in gold, how many are left, a gold bar that fills with the
 *     kills, the points (what was just won beside them) and, on the right, where the orcs are / this wave's boon / the shop's key;
 *   - under it one box per live effect (WRATH, X2, PHIAL...), its own box emptying or filling;
 *   - the boss at the bottom centre: name in gold, a thin red bar between two bronze rhombs, no number; what he has just
 *     lost stays pale for a moment; the second one of a pair has a thinner bar below;
 *   - the shop in two parts: the list, and a card saying what the chosen thing does, its three levels and what is left after paying;
 *   - fallen: the camera rises and goes round slowly instead of staring at the ground;
 *   - each five rounds the block's name; past 50, how much stronger they are.
 * TT_VS_OLDSVHUD5=1: as before.  Log tag [SVHUD5]. */
static int svh5_on(void)
{
    static int v = -1;
    if (v < 0) { v = getenv("TT_VS_OLDSVHUD5") == NULL; tt_dbg("[SVHUD5] the new Survival screen %s\n", v ? "on" : "off"); }
    return v && sv19_hud();
}
/* TT_SVHUD5_DEMO=1 (tests): 12 s of play with invented effects and boss, 12 s with the shop open, and round again */
static int svh5_demo(void)
{
    static int v = -1; if (v < 0) v = getenv("TT_SVHUD5_DEMO") != NULL;
    return !v || sv_wave <= 0 ? 0 : 1 + (int)((coop_now() / 12000u) & 1u);
}
static int svh5_shop_open(void) { return svh5_use() && (svshop3_panel() || svh5_demo() == 2); }
static int svh5_use(void) { extern int tt_split_marks_views(void); return svh5_on() && sv_on() && sv_solo() && !tt_split_marks_views(); }
static int svh5_bar_on(void) { return svh5_use() && sv19_bar(); }
static int svh5_fallen(int w)
{
    uint32_t h = w ? coop_p2 : coop_first_char;
    if (!svh5_use() || w || !coop_va_ok(h, 0x500u)) return 0;
    return coop_down[0] || vs_fell[0] || (int32_t)MEM32(h + 0x2FCu) <= 0;
}
/* the font's own widths, measured on the captures of H43B (MANO 56, ARMADURA 100, COFRE MISTERIOSO 160): the box centres its words,
 * so left and right edges need them, and a word that does not fit is not drawn (MANO BLANCA lost its second with 11 px a letter) */
static int svh5_tw(const char *t)
{
    static const uint8_t az[26] = { 13, 10, 12, 13, 9, 9, 13, 12, 5, 6, 12, 10, 17, 14, 13, 10, 14, 12, 8, 11, 12, 12, 17, 12, 11, 10 }; int w = 0;
    for (; *t; t++) { char c = *t; if (c >= 'a' && c <= 'z') c = (char)(c - 32);
        if (c == '%') continue;
        w += c >= 'A' && c <= 'Z' ? az[c - 'A'] : c == '1' ? 6 : c >= '0' && c <= '9' ? 9 : c == ' ' ? 7 : 6; }
    return w;
}
static uint32_t svh5_tp; static int svh5_tn;   /* the words' own elements (each keeps a text slot: the bars must not use them up) */
static void svh5_t(uint32_t tmpl, int align, int x, int y, uint32_t col, const char *t)   /* align -1: from x, 0: about x, 1: up to x */
{
    int w = svh5_tw(t) + 26; if (!t[0] || !svh5_tp) return;
    cq_hud_text(svh5_tp + 0xDCu * (uint32_t)svh5_tn++, tmpl, align < 0 ? x - 13 : align ? x - w + 13 : x - w / 2, y, w, 32, col, t);
}
static int svh5_rhomb(uint32_t els, int n, int cx, int cy, int r, uint32_t col)
{
    int i;
    for (i = -r; i <= r; i++) { int k = r - (i < 0 ? -i : i); cq_hud_bar(els + 0xDCu * (uint32_t)n++, cx - k, cy + i, 2 * k + 1, 1, col); }
    return n;
}
static int svh5_frame(uint32_t els, int n, int x, int y, int w, int h)   /* the bar's picture fades at its top and bottom: three make it even */
{
    int i; const uint32_t g = 0xFF5C98C0u;
    for (i = 0; i < 3; i++) cq_hud_bar(els + 0xDCu * (uint32_t)n++, x, y, w, h, 0xD00C1018u);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x - 2, y - 2, w + 4, 2, g); cq_hud_bar(els + 0xDCu * (uint32_t)n++, x - 2, y + h, w + 4, 2, g);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x - 2, y, 2, h, g); cq_hud_bar(els + 0xDCu * (uint32_t)n++, x + w, y, 2, h, g);
    return n;
}
static void svh5_notice(int x, int y, int w, int h)   /* the frame behind a notice */
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els;
    if (!els) els = xbox_ContiguousAlloc(12u * 0xDCu, 16u);
    if (els) (void)svh5_frame(els, 0, x, y, w, h);
}
static float svh5_share(const char *chip)   /* "PHIAL 45%", "PIECES 1/3", "WRATH 7": how full its box is */
{
    static struct { char l[20]; int max, last; } seen[12]; static int next;
    const char *s = strrchr(chip, ' '); int a = 0, b = 0, i; char l[20];
    if (!s || s[1] < '0' || s[1] > '9') return 1.0f;
    a = atoi(s + 1);
    if (strchr(s, '%')) return a >= 100 ? 1.0f : (float)a / 100.0f;
    if (strchr(s, '/')) { b = atoi(strchr(s, '/') + 1); return b > 0 && a < b ? (float)a / (float)b : 1.0f; }
    snprintf(l, sizeof l, "%.*s", (int)(s - chip) > 19 ? 19 : (int)(s - chip), chip);
    for (i = 0; i < 12; i++) if (!strcmp(seen[i].l, l)) break;
    if (i == 12) { i = next; next = (next + 1) % 12; snprintf(seen[i].l, sizeof seen[i].l, "%s", l); seen[i].max = seen[i].last = a; }
    if (a > seen[i].last) seen[i].max = a;
    seen[i].last = a;
    return seen[i].max > 0 ? (float)a / (float)seen[i].max : 1.0f;
}
/* the panel; returns the y under it */
static int svh5_low;
static int svh5_panel(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els, txs, logt; static float fill; static int fwave = -1;
    const int x0 = 288, w0 = 342, y0 = 8, h0 = 84; uint32_t now = coop_now();
    int n = 0, left = sv_need > sv_kills ? sv_need - sv_kills : 0, w, lx, low = y0 + h0 + 6, chips = 0;
    float want; char t[64]; const char *r;
    if (sv_wave <= 0) return 0;
    if (svh5_demo() == 1) { snprintf(svh5_add, sizeof svh5_add, " - IRA %d - X2 15 - FRASCO 45%% - FRASCO LISTO - CAPA 5", 12 - (int)(coop_now() / 1000u % 12u));
        svh5_boss(tmpl, coop_first_char, sv19_bar() ? NULL : "HERMANOS BERSERKER", 600 - (int32_t)(coop_now() % 12000u) / 30, 700); }
    if (svh5_demo() == 2) { svh5_shop(tmpl); return 0; }
    if (!els) els = xbox_ContiguousAlloc(48u * 0xDCu, 16u);
    if (!txs) txs = xbox_ContiguousAlloc(16u * 0xDCu, 16u);
    if (!els || !txs) return 0;
    svh5_tp = txs; svh5_tn = 0;
    n = svh5_frame(els, n, x0, y0, w0, h0);
    snprintf(t, sizeof t, tt_mode_text("WAVE %d", "OLEADA %d"), sv_wave);
    svh5_t(tmpl, -1, x0 + 11, y0, 0xFF40C0FFu, t);
    if (vs_state != 0) snprintf(t, sizeof t, "%s", tt_mode_text("REST", "DESCANSO"));
    else if (!left && sv_boss_required && sv_boss_e && sv_standing(sv_boss_e)) snprintf(t, sizeof t, "%s", tt_mode_text("THE BOSS LEFT", "QUEDA EL JEFE"));
    else snprintf(t, sizeof t, left == 1 ? tt_mode_text("%d LEFT", "QUEDA %d") : tt_mode_text("%d LEFT", "QUEDAN %d"), left);
    svh5_t(tmpl, 1, x0 + w0 - 11, y0,
        vs_state == 0 && left > 0 && left <= 3 && ((now / 400u) & 1u) ? 0xFF40C0FFu : 0xFFFFFFFFu, t);   /* the last three: blinking */
    want = vs_state == 1 ? 1.0f : sv_need > 0 ? (float)sv_kills / (float)sv_need : 0.0f; if (want > 1.0f) want = 1.0f;
    if (fwave != sv_wave) { fwave = sv_wave; fill = 0.0f; }
    if (fill < want) { fill += 0.02f; if (fill > want) fill = want; } else fill = want;
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 10, y0 + 32, w0 - 20, 10, 0xFF304058u);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 11, y0 + 33, w0 - 22, 8, 0xFF181410u);
    w = (int)(fill * (float)(w0 - 22)); if (w > 0) cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 11, y0 + 33, w, 8, 0xFF38A8F0u);
    lx = x0 + 11;
    if (sv30_enabled("TT_VS_SVNOPOINTS")) {
        snprintf(t, sizeof t, tt_mode_text("%d PTS", "%d PTS"), (int)sv30_points);
        svh5_t(tmpl, -1, lx, y0 + 48, 0xFF80FFFFu, t); lx += svh5_tw(t) + 12;
    }
    r = NULL;
    if (vs_state == 0 && svh5_dir) { snprintf(t, sizeof t, "%s", svh5_dir); r = t; }
    else if (vs_state == 0 && !getenv("TT_VS_OLDSV13A") && sv_boon > SVB_NONE && sv_boon <= SVB_WEAK) r = sv10p(sv_boon_short[sv_boon], sv_boon_short_es[sv_boon]);
    else if (vs_state == 0 && svpr_k()) r = sv10p(svpr_en[svpr_k()], svpr_es[svpr_k()]);
    else if (c6e_on() && (vs_state == 1 || sv30_points >= 250.0)) r = tt_mode_text("BACK SHOP", "BACK TIENDA");
    w = r ? svh5_tw(r) : 0;
    if (r && x0 + w0 - 11 - w < lx) r = NULL;   /* no room beside the points */
    if (r) svh5_t(tmpl, 1, x0 + w0 - 11, y0 + 48, r == t ? 0xFF50E0FFu : 0xFFC8C8C8u, r);
    if (sv8h_t && now - sv8h_t < 1500u && sv8h_gain >= 1.0 && !getenv("TT_VS_OLDF8H")) {   /* what was just won */
        char g[24]; int gw; snprintf(g, sizeof g, "+%d", (int)(sv8h_gain + 0.5)); gw = svh5_tw(g);
        if (lx + gw <= x0 + w0 - 11 - (r ? w + 8 : 0)) svh5_t(tmpl, -1, lx, y0 + 48, 0xFF50E050u, g);
    }
    if (vs_state == 0 && svh5_add[0]) {   /* one box per effect, two lines at most */
        const char *p = svh5_add; int cx = x0 - 2, cy = y0 + h0 + 7;
        while (*p && chips < 8) {
            const char *q; char c[32]; int cw, fw;
            if (!strncmp(p, " - ", 3)) p += 3;
            q = strstr(p, " - "); if (!q) q = p + strlen(p);
            snprintf(c, sizeof c, "%.*s", (int)(q - p) > 31 ? 31 : (int)(q - p), p); p = q;
            if (!c[0]) break;
            cw = svh5_tw(c) + 16;
            if (cx + cw > x0 + w0 + 2) { cx = x0 - 2; cy += 27; if (cy > y0 + h0 + 40) break; }
            cq_hud_bar(els + 0xDCu * (uint32_t)n++, cx, cy, cw, 24, 0xFF305070u);
            cq_hud_bar(els + 0xDCu * (uint32_t)n++, cx + 1, cy + 1, cw - 2, 22, 0xFF0C1018u);
            fw = (int)(svh5_share(c) * (float)(cw - 2));
            if (fw > 0) cq_hud_bar(els + 0xDCu * (uint32_t)n++, cx + 1, cy + 1, fw, 22, 0xFF204878u);
            svh5_t(tmpl, 0, cx + cw / 2, cy - 4, 0xFFFFFFFFu, c);
            cx += cw + 5; low = cy + 28; ++chips;
        }
    }
    if (!logt || now - logt >= 20000u) { logt = now | 1u; tt_dbg("[SVHUD5] panel wave %d left %d points %.0f state %d effects %d under %d elements %d\n", sv_wave, left, sv30_points, vs_state, chips, low, n); }
    svh5_low = low;
    return low;
}
static int svh5_behind(int x, int y, int w) { return svh5_use() && svh5_low && x + w > 284 && y < svh5_low && y + 28 > 6; }
/* the boss, bottom centre between the corner gauges (x 170..470) */
static int32_t svh5_lag(int k, uint32_t e, int32_t hp)
{
    static struct { uint32_t e, t; int32_t v; float s; } g[2]; uint32_t now = coop_now(); uint32_t dt;
    if (g[k].e != e || hp >= (int32_t)g[k].s) { g[k].e = e; g[k].s = (float)hp; g[k].v = hp; g[k].t = now; return hp; }
    if (hp != g[k].v) { if (now - g[k].t > 900u) g[k].t = now; g[k].v = hp; }
    dt = now - g[k].t;
    if (dt > 450u) { g[k].s += ((float)hp - g[k].s) * 0.06f; if (g[k].s - (float)hp < 1.0f) g[k].s = (float)hp; }
    return (int32_t)g[k].s;
}
static int svh5_one(uint32_t els, int n, int k, uint32_t e, int32_t hp, int32_t mx, int y, int h)
{
    int w, l; int32_t lag;
    if (hp > mx) hp = mx;
    if (hp < 0) hp = 0;
    lag = svh5_lag(k, e, hp); if (lag > mx) lag = mx;
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, 194, y - 1, 252, h + 2, 0xFF305070u);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, 196, y, 248, h, 0xFF100C14u);
    w = (int)((int64_t)hp * 248 / mx); if (w < 2) w = 2;
    l = (int)((int64_t)lag * 248 / mx);
    if (l > w) cq_hud_bar(els + 0xDCu * (uint32_t)n++, 196, y, l, h, 0xFFA0C8F0u);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, 196, y, w, h, 0xFF2020D8u);
    return n;
}
static void svh5_boss(uint32_t tmpl, uint32_t e, const char *name, int32_t hp, int32_t mx)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els, txs, logt; int n = 0, w; uint32_t p2 = svb5_partner;
    if (mx <= 0 || hp <= 0 || !name) return;
    if (!els) els = xbox_ContiguousAlloc(48u * 0xDCu, 16u);
    if (!txs) txs = xbox_ContiguousAlloc(2u * 0xDCu, 16u);
    if (!els || !txs) return;
    w = svh5_tw(name) + 24;
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, 320 - w / 2, 417, w, 22, 0x900C0A08u);
    { uint32_t kp = svh5_tp; int kn = svh5_tn; svh5_tp = txs; svh5_tn = 0; svh5_t(tmpl, 0, 320, 412, 0xFF40C0FFu, name); svh5_tp = kp; svh5_tn = kn; }
    n = svh5_one(els, n, 0, e, hp, mx, 443, 8);
    n = svh5_rhomb(els, n, 192, 447, 7, 0xFF4878A0u);
    n = svh5_rhomb(els, n, 447, 447, 7, 0xFF4878A0u);
    if (p2 && p2 != e && coop_va_ok(p2, 0x530u) && sv_standing(p2))
        n = svh5_one(els, n, 1, p2, (int32_t)MEM32(p2 + 0x2FCu), (int32_t)MEM32(p2 + 0x300u) > 0 ? (int32_t)MEM32(p2 + 0x300u) : 1, 456, 4);
    if (!logt || coop_now() - logt >= 10000u) { logt = coop_now() | 1u; tt_dbg("[SVHUD5] boss bar %s %d/%d second %08X elements %d\n", name, hp, mx, p2, n); }
}
/* the shop */
struct svh5_row { char name[40]; const char *what; int price, ok, lvl; };   /* ok: 1 can be paid, 0 not enough, -1 sold out; lvl: -1 no levels */
static void svh5_item(int r, struct svh5_row *o)
{
    static const char *const en[6] = { "COMBO", "1 POTION", "ARMOUR", "LIFE LEECH", "ARROWS", "REVIVE" };
    int k = r - 2;
    memset(o, 0, sizeof *o); o->ok = 1; o->lvl = -1; o->what = "";
    if (sv9l_istrap()) { snprintf(o->name, sizeof o->name, "%s", tt_mode_text("BOILING OIL", "ACEITE HIRVIENDO")); o->price = SV9L_PRICE; if (sv9l_until) o->ok = -1;
        o->what = tt_mode_text("Burns the orcs that cross it for a while", "Quema un rato a los orcos que lo pisan"); }
    else if (sv9d_issharp()) {
        o->lvl = sv9d_sharp > 3 ? 3 : sv9d_sharp; snprintf(o->name, sizeof o->name, "%s", tt_mode_text("SHARPEN", "AFILAR"));
        o->what = tt_mode_text("Your sword does more damage for the whole match", "Tu espada pega mas fuerte toda la partida");
        if (sv9d_sharp >= 3) o->ok = -1; else o->price = sv9d_price();
    } else if (sv9c_isbox()) {
        o->price = sv9t_price(); o->what = tt_mode_text("Something at random: it can be very good or nothing much", "Algo al azar: puede salir muy bueno o poca cosa");
        snprintf(o->name, sizeof o->name, "%s", o->price < SV9C_PRICE ? tt_mode_text("BOX AT THE FAIR", "COFRE DE FERIA") : tt_mode_text("MYSTERY BOX", "COFRE MISTERIOSO"));
    } else if (r >= 0 && r < 6) {
        snprintf(o->name, sizeof o->name, "%s", tt_mode_text(en[r], sv30_names[r])); o->price = sv30_prices[r];
        switch (r) {
        case 0: o->what = tt_mode_text("You learn one more combo", "Aprendes un golpe combinado mas"); break;
        case 1: o->what = tt_mode_text("A bottle at your feet: it heals you", "Un frasco a tus pies: te cura al cogerlo"); break;
        case 2: o->what = tt_mode_text("Each level: blows hurt you a tenth less", "Cada nivel: los golpes te quitan una decima parte menos"); break;
        case 3: o->what = tt_mode_text("Each level: a little health back with every kill", "Cada nivel: recuperas un poco de vida con cada baja"); break;
        case 4: o->what = tt_mode_text("10 arrows now and 10 more each wave per level", "10 flechas ya, y 10 mas por oleada y nivel"); break;
        default: o->what = sv_solo() ? tt_mode_text("Only of use with two players", "Solo sirve con dos jugadores") : tt_mode_text("You raise your partner sooner", "Levantas antes a tu companero"); break;
        }
        if (k >= 0 && k < 4) { o->lvl = sv_up[0][k] > 3 ? 3 : sv_up[0][k]; if (o->lvl >= 3 || sv_noup() || (k == SVU_QUICK && sv_solo())) o->ok = -1; }
    } else { snprintf(o->name, sizeof o->name, "?"); o->ok = -1; }
    if (o->ok > 0 && sv30_points < (double)o->price) o->ok = 0;
}
static void svh5_wrap(uint32_t tmpl, int x, int y, int maxw, uint32_t col, const char *t)   /* words into lines of maxw px */
{
    int lines = 0;
    while (*t && lines < 5) {
        char l[64]; int c = 0, k, fit = 0;
        for (k = 1; k < 63; k++) if (!t[k] || t[k] == ' ') {
            snprintf(l, sizeof l, "%.*s", k, t);
            if (fit && svh5_tw(l) > maxw) break;
            fit = k; if (!t[k]) break;
        }
        c = fit ? fit : (int)strlen(t);
        snprintf(l, sizeof l, "%.*s", c, t);
        svh5_t(tmpl, -1, x, y + 24 * lines, col, l);
        t += c; while (*t == ' ') t++;
        ++lines;
    }
}
static void svh5_shop(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t els, txs, logt; struct svh5_row it, sel; char t[64], up[80]; const char *foot; uint32_t fcol, now = coop_now();
    int rows, r, keep = sv30_row, n = 0, x0 = 114, w0 = 250, x1 = 374, w1 = 248, y0 = 84, h, rh, i, reply, flash;
    if ((!svshop3_panel() && svh5_demo() != 2) || tt_vs_results_shown() || !coop_va_ok(tmpl, 0xDCu)) return;
    if (!els) els = xbox_ContiguousAlloc(110u * 0xDCu, 16u);
    if (!txs) txs = xbox_ContiguousAlloc(36u * 0xDCu, 16u);
    if (!els || !txs) return;
    svh5_tp = txs; svh5_tn = 0;
    if (svh5_demo() == 2) keep = (int)(coop_now() / 1500u % 7u);
    rows = sv9d_rows(); if (rows > 10) rows = 10;
    rh = rows > 8 ? 23 : 25; h = 42 + rows * rh + 8; if (h < 252) h = 252;   /* above the corner gauges, under his life */
    reply = svshop2_buy_t && now - svshop2_buy_t < 1500u && vs_text[0] && (int32_t)(now - vs_banner_until) < 0;
    flash = svshop2_buy_t && now - svshop2_buy_t < 450u && !strncmp(vs_text, tt_mode_text("BOUGHT", "COMPRADO"), 6);
    n = svh5_frame(els, n, x0, y0, w0, h);
    n = svh5_frame(els, n, x1, y0, w1, h);
    snprintf(t, sizeof t, "%s", tt_mode_text("SHOP", "TIENDA"));
    svh5_t(tmpl, -1, x0 + 14, y0 + 2, 0xFF40C0FFu, t);
    snprintf(t, sizeof t, "%d PTS", (int)sv30_points);
    svh5_t(tmpl, 1, x0 + w0 - 14, y0 + 2, 0xFF80FFFFu, t);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 8, y0 + 36, w0 - 16, 1, 0xFF70B8E0u);
    memset(&sel, 0, sizeof sel); sel.what = ""; sel.lvl = -1;
    for (r = 0; r < rows; r++) {
        int y = y0 + 42 + r * rh; uint32_t nc, pc;
        sv30_row = r; svh5_item(r, &it);
        if (r == keep) { sel = it;
            cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 4, y, w0 - 8, rh - 2, flash ? 0xFF308830u : 0xFF204878u);
            cq_hud_bar(els + 0xDCu * (uint32_t)n++, x0 + 4, y, 3, rh - 2, 0xFF40C0FFu); }
        nc = it.ok == 1 ? (r == keep ? 0xFFFFFFFFu : 0xFFC8C8C8u) : (r == keep ? 0xFFB0B0B0u : 0xFF707070u);
        pc = it.ok < 0 ? 0xFF707070u : it.ok ? 0xFF50E050u : 0xFF5050D0u;
        svh5_t(tmpl, -1, x0 + 14, y - 4, nc, it.name);
        if (it.ok < 0) snprintf(t, sizeof t, "-"); else snprintf(t, sizeof t, "%d", it.price);
        svh5_t(tmpl, 1, x0 + w0 - 14, y - 4, pc, t);
    }
    sv30_row = svh5_demo() == 2 ? 0 : keep;
    /* the card */
    svh5_t(tmpl, -1, x1 + 14, y0 + 2, 0xFF40C0FFu, sel.name);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x1 + 8, y0 + 36, w1 - 16, 1, 0xFF70B8E0u);
    for (i = 0; sel.what[i] && i < 79; i++) up[i] = (char)(sel.what[i] >= 'a' && sel.what[i] <= 'z' ? sel.what[i] - 32 : sel.what[i]);   /* (the font's capitals, as the rest) */
    up[i] = 0;
    svh5_wrap(tmpl, x1 + 14, y0 + 42, w1 - 28, 0xFFD8D8D8u, up);
    if (sel.lvl >= 0) for (i = 0; i < 3; i++) {   /* its three levels */
        n = svh5_rhomb(els, n, x1 + 24 + i * 28, y0 + h - 88, 8, i < sel.lvl ? 0xFF40C0FFu : 0xFF405060u);
    }
    if (sel.ok < 0) snprintf(t, sizeof t, "%s", sel.lvl >= 3 ? tt_mode_text("AT ITS BEST", "YA AL MAXIMO") : tt_mode_text("NOT AVAILABLE", "NO DISPONIBLE"));
    else if (!sel.ok) snprintf(t, sizeof t, tt_mode_text("%d MORE NEEDED", "TE FALTAN %d"), (int)((double)sel.price - sv30_points + 0.999));
    else snprintf(t, sizeof t, tt_mode_text("LEFT AFTER: %d", "TE QUEDARAN %d"), (int)(sv30_points - (double)sel.price));
    svh5_t(tmpl, -1, x1 + 14, y0 + h - 74, sel.ok < 0 ? 0xFF909090u : sel.ok ? 0xFF50E050u : 0xFF5050F0u, t);
    cq_hud_bar(els + 0xDCu * (uint32_t)n++, x1 + 8, y0 + h - 38, w1 - 16, 1, 0xFF70B8E0u);
    svh5_t(tmpl, 0, x1 + w1 / 2, y0 + h - 34, 0xFFC8C8C8u, tt_mode_text("A BUY - B EXIT", "A COMPRA - B SALE"));
    if (reply) {   /* the buy's answer, under both */
        int fw, cx = (x0 + x1 + w1) / 2; foot = vs_text; fcol = flash ? 0xFF50E050u : 0xFF40E0FFu; fw = svh5_tw(foot) + 28;
        if (cx - fw / 2 < 196) cx = 196 + fw / 2;   /* (clear of the arrows) */
        n = svh5_frame(els, n, cx - fw / 2, y0 + h + 10, fw, 28);
        svh5_t(tmpl, 0, cx, y0 + h + 7, fcol, foot);
    }
    if (!logt || now - logt >= 5000u) { logt = now | 1u; tt_dbg("[SVHUD5] shop rows %d row %d points %.0f box %d %d elements %d\n", rows, keep, sv30_points, y0, h, n); }
}
/* the block's name each five rounds; past 50 how much stronger they are */
static void svh5_block(void)
{
    static const char *const en[10] = { "ISENGARD'S SCOUTS", "THE HUNT FOR THE FELLOWSHIP", "WHAT CAME OUT OF MORIA", "THE RINGWRAITHS", "THE HAND OF SARUMAN",
        "THE WOLVES OF ISENGARD", "THE SHADOWS OF FANGORN", "THE SIEGE BEASTS", "THE NIGHT OF THE NINE", "THE POWER OF MORDOR" };
    static const char *const es[10] = { "LOS EXPLORADORES DE ISENGARD", "LA CAZA DE LA COMUNIDAD", "LO QUE SALIO DE MORIA", "LOS ESPECTROS DEL ANILLO", "LA MANO DE SARUMAN",
        "LOS LOBOS DE ISENGARD", "LAS SOMBRAS DE FANGORN", "LAS BESTIAS DE ASALTO", "LA NOCHE DE LOS NUEVE", "EL PODER DE MORDOR" };
    static int said = -1; char t[48]; int b;
    if (sv_wave < 1 || vs_state != 0 || sv_over) { if (sv_over) said = -1; return; }
    if (said == sv_wave || !sv50r_on() || coop_now() - vs_round_t0 < 2500u) return;
    said = sv_wave;
    if (sv_wave > 50) {
        snprintf(t, sizeof t, tt_mode_text("THE EYE HUNTS YOU: THEY ARE %d IN 100 STRONGER", "EL OJO TE BUSCA: UN %d POR 100 MAS FUERTES"), sv_wave >= 100 ? 150 : 3 * (sv_wave - 50));
        vs_notice_post(t, 2600u, 0, 0xFF3060FFu, 1);
    } else if (sv_wave % 5 == 1) {
        b = (sv_wave - 1) / 5;
        vs_notice_post(tt_mode_text(en[b], es[b]), 2600u, 0, 0xFF40C0FFu, 1);
    } else return;
    tt_dbg("[SVHUD5] wave %d: block line said\n", sv_wave);
}

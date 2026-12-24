/* (SV50) the enemies of the 50 rounds. Amon Hen's own archive only holds the scout, the uruk crossbowman and Lurtz. Each row
 * below gives ONE of Amon Hen's enemy placements another level's enemy: the archive the game reads (a content-hashed copy
 * beside the exe, never the disc's) gets that body, animation bank, texture and weapons, and his scripts and movement/brain
 * machines run in a private copy of that other level's script state. All the horde copies of a placement share its name, so
 * they are all that enemy. TT_VS_OLDSV50=1: as before. TT_SV50_KINDS=Uruk01,Uruk05: only those rows (testing).
 * TT_SV50_BRAIN=0: Amon Hen's own brain for all of them. */
typedef struct { const char *field, *obj; uint32_t mesh, tex; } Sv50Weapon;
typedef struct { const char *rec; unsigned char model, copies; const char *level, *donor; uint32_t body[3]; Sv50Weapon w[3]; } Sv50Kind;
static const Sv50Kind sv50_kinds[] = {
    {"Uruk01", SVVAR_ORC, 10, "14FANG2", "OrcMeleeObj3", {0x46CFE37Eu,0x6A37DA0Au,0xD5D707E6u},
        {{"weapon1","weaponObj28",0xB4F19C60u,0xFA5000B3u},{"weapon2","weaponObj43",0xB4F19C60u,0xFA5000B3u}}},
    {"Uruk02", SVVAR_LESSER, 10, "14FANG2", "lesserOrcMeleeObj24", {0xBDB16636u,0x9C8A1E1Eu,0xF153D75Au},
        {{"weapon","weaponObj29",0xA5E7911Cu,0x225E4F6Eu}}},
    {"Uruk03", SVVAR_SHIELD, 8, "14FANG2", "OrcShield1", {0xF4DF9268u,0x6F4F6069u,0x5B19726Au},
        {{"weapon","weaponObj30",0x075091FCu,0xEC17650Cu},{"shield","weaponObj45",0x4B82EA5Cu,0x484A7EBAu}}},
    {"Uruk04", SVVAR_BERSERK, 5, "14FANG2", "urukHaiBerserkerObj", {0x0FEDC9FAu,0x97E4B3C4u,0xDDF43A28u},
        {{"weapon","weaponObj31",0x1D32E6CCu,0x61D9F438u}}},
    {"Uruk05", SVVAR_TROLL, 2, "14FANG2", "trollObj5", {0xAC0EA11Au,0x0215F674u,0xF6036F71u},
        {{"weapon","weaponObj32",0x830B7594u,0xC941444Eu},{"projectile","weaponObj46",0x1F030B34u,0x545EE9C8u}}},
    {"Uruk06", SVVAR_SCOUT, 8, NULL, NULL, {0x22E68E48u,0xB459DA39u,0x4E31B058u}, {{0}}},
    {"Uruk07", SVVAR_URUK, 8, "18HOLE1", "UrukHaiMeleeObj3", {0x7C716634u,0xBAAA1E1Bu,0xFC022ED6u},
        {{"weapon","weaponObj34",0xF7C09988u,0xA2399431u}}},
    {"Uruk08", SVVAR_CAPTAIN, 2, "18HOLE1", "urukHaiCaptainObj", {0x99F5D594u,0xE6F0C52Bu,0xF5E0EF8Eu},
        {{"weapon","weaponObj35",0xF7C09988u,0xA2399431u}}},
    {"Uruk09", SVVAR_BOMBER, 3, "18HOLE1", "urukHaiBomberObj53", {0xE0AF67CEu,0xD1072082u,0xD978EF9Cu},
        {{"weapon","weaponObj36",0xF5C76A64u,0x0E31E472u}}},
    {"Uruk10", SVVAR_WARG, 6, "16ROHAN3", "Uter", {0xBEE9AEB6u,0x9E5E8ADEu,0x45F7796Bu},
        {{"jaws","weaponObj37",0x69DAC4B8u,0xBD9E230Bu},{"leftPaw","weaponObj49",0x69DAC4B8u,0xBD9E230Bu},{"rightPaw","weaponObj50",0x69DAC4B8u,0xBD9E230Bu}}},
    {"Uruk11", SVVAR_WRAITH, 3, "01WEAT1", "RW4", {0xAEF3DB04u,0x066DCD53u,0xAE89108Eu},
        {{"weapon","weaponObj38",0xC0F2C17Cu,0xB798D03Au}}},
    {"Uruk12", SVVAR_TROLLBOSS, 1, "04BALIN1", "TrollBossObj", {0x712933FEu,0x29BDD2CAu,0x964E271Eu},
        {{"weapon","weaponObj39",0x830B7594u,0xC941444Eu}}},
    {"UrukHaiArcherObj22", SVVAR_ARCHER, 6, NULL, NULL, {0x563DAB38u,0x015C85A1u,0x684633D0u}, {{0}}},
    {"UrukHaiArcherObj23", SVVAR_ORCARCHER, 6, "14FANG2", "orcArcherObj1", {0x498725EAu,0x6E4ABDACu,0x00313410u},
        {{"weapon","weaponObj81",0xDD0320B0u,0x7264794Fu},{"arrowInFlight","weaponObj82",0x77760CF4u,0x3B6EEB8Eu}}},
};
#define SV50_NK ((int)(sizeof sv50_kinds / sizeof sv50_kinds[0]))
static unsigned char sv50_in_file[16];      /* the rows the last archive copy holds */
static int sv50_file_ok;
static int sv50_on(void)
{
    static int v = -1;
    if (v < 0) { const char *s = getenv("TT_VS_OLDSV50"); v = !(s && atoi(s) == 1); }
    return v && svvar_on();
}
static int sv50_wanted(int k)
{
    const char *s = getenv("TT_SV50_KINDS"), *p; size_t n = strlen(sv50_kinds[k].rec);
    if (!s || !*s) return 1;
    for (p = s; (p = strstr(p, sv50_kinds[k].rec)) != NULL; p += n) if ((p == s || p[-1] == ',') && (!p[n] || p[n] == ',')) return 1;
    return 0;
}
/* the row of an object's name, or -1 */
static int sv50_row_name(const char *n)
{
    int k;
    if ((n[0] | 0x20) != 'u') return -1;
    for (k = 0; k < SV50_NK; ++k) if (sv50_in_file[k] && !_stricmp(n, sv50_kinds[k].rec)) return k;
    return -1;
}
static int sv50_live(void) { return sv50_file_ok && MEM32(0x1BB2A4u) == 4u && sv50_on() && sv_on(); }
/* (SV50WARG) the game builds the warg kinds (+2F0 = 0B or 5E) as 0x560 bytes: sub_000BC750 keeps the last two places of
 * their run at +540..+54C and counts from +550. A warg put on an orc's 0x540 wrote those over the brain that sits right
 * after him (round 26 crashed at his first blow). Every body of these matches gets the big size; TT_VS_OLDSV50WARG=1 not. */
static int sv50_big_body(void)
{
    static int v = -1;
    if (v < 0) { const char *s = getenv("TT_VS_OLDSV50WARG"); v = !(s && atoi(s) == 1); }
    return v && sv50_file_ok && sv50_on() && sv_on();
}
uint32_t tt_sv50_body(void) { return sv50_big_body() ? 0x560u : 0x540u; }
static void sv50_body_made(uint32_t e)
{
    static int said = -1;
    if (!sv50_big_body() || !coop_va_ok(e, 0x560u) || MEM32(e) != 0x1741C0u) return;
    MEM32(e + 0x540u) = MEM32(e + 0xF0u); MEM32(e + 0x544u) = MEM32(e + 0xF4u);
    MEM32(e + 0x548u) = MEM32(e + 0xF8u); MEM32(e + 0x54Cu) = 0x3F800000u; MEM32(e + 0x550u) = 3u;
    if (said != coop_level_n) { said = coop_level_n; tt_dbg("[SV50WARG] bodies of 0x560 bytes (the wargs' size)\n"); }
}
static int sv50_row(uint32_t e)
{
    if (!sv50_live() || !coop_va_ok(e, 0x500u) || MEM32(e) != 0x1741C0u || MEM32(e + 0x114u) != 3u) return -1;
    return sv50_row_name(svvar_actor_name(e));
}
/* -2 this does not apply; else what svvar_keep_placement answers */
static int sv50_keep(uint32_t rec)
{
    const char *name = (const char *)XBOX_PTR(rec + 8u); int k, type;
    if (!sv50_live()) return -2;
    k = sv50_row_name(name);
    if (k < 0) { type = svvar_kind_name(name); return type == SVVAR_CAPTAIN || type == SVVAR_BOSS || type == SVVAR_BOMBER ? -1 : 0; }
    if (MEM32(rec + 0x44u) != sv50_kinds[k].body[0]) { tt_dbg("[SV50] %s: mesh %08X, not the row's %08X: left out\n", name, MEM32(rec + 0x44u), sv50_kinds[k].body[0]); return 0; }
    if (svvar_kept_n >= 32) return 0;
    svvar_lower_name(svvar_kept[svvar_kept_n].name, name);
    svvar_kept[svvar_kept_n].model = sv50_kinds[k].model; svvar_kept[svvar_kept_n].mesh = sv50_kinds[k].body[0]; svvar_kept_n++;
    tt_dbg("[SV50] keep %s = %s (%s), copies %u, pool %u KB\n", name, svvar_model_name[sv50_kinds[k].model],
        sv50_kinds[k].level ? sv50_kinds[k].level : "its own", sv50_kinds[k].copies, MEM32(0x6B1CE4u) / 1024u);
    return 1;
}
/* sv_build_horde: how many more of this placement, or -1 when the rows are not in use */
static int sv50_copies(uint32_t rec)
{
    int k;
    if (!sv50_live()) return -1;
    k = sv50_row_name((const char *)XBOX_PTR(rec + 8u));
    return k < 0 ? 0 : sv50_kinds[k].copies;
}

/* ---- the archive ---- */
static uint32_t sv50_record(const SvvarArchive *a, uint32_t role, const char *name, uint32_t least)
{
    uint32_t k, found = 0; size_t n = strlen(name);
    for (k = 0; k < a->count; ++k) {
        const unsigned char *ent = svvar_archive_entry(a, k), *rec; uint32_t o;
        if (svvar_rd32(ent) != 500u) continue;
        o = svvar_rd32(ent + 4); if (a->dir - o < least) continue;
        rec = a->data + o;
        if (svvar_rd32(rec) != role || memcmp(rec + 8, name, n) || rec[8 + n]) continue;
        if (svvar_archive_end(a, o) - o < least) continue;
        if (found) return 0;
        found = o;
    }
    return found;
}
typedef struct { uint32_t type, key, len; unsigned char *data; uint32_t align; } Sv50Add;
typedef struct { const SvvarArchive *dst; Sv50Add add[96]; int n; } Sv50Set;
/* the resource `key` of any of the types, from `src`, into the set unless the level has it already */
static int sv50_want(Sv50Set *s, const SvvarArchive *src, const uint32_t *types, int nt, uint32_t key)
{
    int i, t; uint32_t pos = 0, len;
    for (t = 0; t < nt; ++t) if (svvar_archive_has(s->dst, types[t], key)) return 1;
    for (i = 0; i < s->n; ++i) if (s->add[i].key == key) for (t = 0; t < nt; ++t) if (s->add[i].type == types[t]) return 1;
    for (t = 0; t < nt && !pos; ++t) { pos = svvar_archive_find(src, types[t], key); if (pos) break; }
    if (!pos || s->n >= 96) return 0;
    len = svvar_archive_end(src, pos) - pos;
    if (!len || len > 4u * 1024u * 1024u) return 0;
    s->add[s->n].data = malloc(len); if (!s->add[s->n].data) return 0;
    memcpy(s->add[s->n].data, src->data + pos, len);
    s->add[s->n].type = types[t]; s->add[s->n].key = key; s->add[s->n].len = len; s->add[s->n].align = pos & 0xFFFu; s->n++;
    return 1;
}
static const char *sv50_redirect(const char *base, const char *src)
{
    extern int tt_host_path(const char *, char *, size_t);
    static char last_source[900], last_output[900];
    static const uint32_t t_mesh[2] = {100u, 200u}, t_anim[1] = {150u}, t_tex[1] = {300u};
    SvvarArchive dst = {0}, donor = {0}; Sv50Set *s = NULL; const char *cur = NULL; unsigned char *out = NULL;
    uint32_t end, newdir, off; size_t total; int k, i, j, rows = 0, ok = 0; char path[900], xb[80], result[900];
    if (last_output[0] && !strcmp(src, last_source)) { sv50_file_ok = 1; return last_output; }
    sv50_file_ok = 0; memset(sv50_in_file, 0, sizeof sv50_in_file);
    if (!svvar_archive_open(&dst, src) || !(s = calloc(1, sizeof *s))) goto done;
    s->dst = &dst;
    for (k = 0; k < SV50_NK; ++k) {
        const Sv50Kind *d = &sv50_kinds[k]; uint32_t rec = sv50_record(&dst, 3u, d->rec, 0x54u), wr[3] = {0}; int n0 = s->n, bad = 0;
        if (!sv50_wanted(k)) continue;
        if (!rec) { tt_dbg("[SV50] no placement %s\n", d->rec); continue; }
        if (!d->level) { sv50_in_file[k] = svvar_rd32(dst.data + rec + 0x44u) == d->body[0]; rows += sv50_in_file[k]; continue; }
        if (!cur || strcmp(cur, d->level)) {
            free(donor.data); memset(&donor, 0, sizeof donor); cur = d->level;
            snprintf(xb, sizeof xb, "\\Device\\CdRom0\\worlds\\%s.bfa", d->level);
            if (!tt_host_path(xb, path, sizeof path) || !svvar_archive_open(&donor, path)) { tt_dbg("[SV50] %s cannot be read\n", d->level); free(donor.data); memset(&donor, 0, sizeof donor); }
        }
        if (!donor.data) continue;
        if (!sv50_want(s, &donor, t_mesh, 2, d->body[0]) || !sv50_want(s, &donor, t_anim, 1, d->body[1]) || !sv50_want(s, &donor, t_tex, 1, d->body[2])) bad = 1;
        for (i = 0; i < 3 && !bad && d->w[i].obj; ++i) {
            wr[i] = sv50_record(&dst, 22u, d->w[i].obj, 0x54u);
            if (!wr[i]) bad = 2;
            else if (!sv50_want(s, &donor, t_mesh, 2, d->w[i].mesh) || !sv50_want(s, &donor, t_tex, 1, d->w[i].tex)) bad = 3;
        }
        if (bad) { while (s->n > n0) free(s->add[--s->n].data); tt_dbg("[SV50] %s from %s: not complete (%d), left out\n", d->rec, d->level, bad); continue; }
        for (j = 0; j < 3; ++j) svvar_wr32(dst.data + rec + 0x44u + 4u * (unsigned)j, d->body[j]);
        for (i = 0; i < 3 && d->w[i].obj; ++i) { svvar_wr32(dst.data + wr[i] + 0x40u, d->w[i].mesh); svvar_wr32(dst.data + wr[i] + 0x50u, d->w[i].tex); }
        sv50_in_file[k] = 1; rows++;
    }
    if (!s->n) goto done;
    end = dst.dir;
    for (i = 0; i < s->n; ++i) end = ((end + 0xFFFu) & ~0xFFFu) + s->add[i].align + s->add[i].len;
    newdir = (end + 15u) & ~15u; total = (size_t)newdir + 4u + (size_t)(dst.count + (uint32_t)s->n) * 12u;
    out = calloc(1, total); if (!out) goto done;
    memcpy(out, dst.data, dst.dir);
    svvar_wr32(out + 4, newdir); svvar_wr32(out + newdir, dst.count + (uint32_t)s->n);
    memcpy(out + newdir + 4, dst.data + dst.dir + 4, (size_t)dst.count * 12u);
    for (end = dst.dir, i = 0; i < s->n; ++i) {
        unsigned char *ent = out + newdir + 4 + 12u * (dst.count + (unsigned)i);
        off = ((end + 0xFFFu) & ~0xFFFu) + s->add[i].align; end = off + s->add[i].len;
        memcpy(out + off, s->add[i].data, s->add[i].len);
        svvar_wr32(ent, s->add[i].type); svvar_wr32(ent + 4, off); svvar_wr32(ent + 8, s->add[i].key);
    }
    if (!svvar_cache_file(base, out, total, result)) { tt_dbg("[SV50] the archive copy could not be written\n"); goto done; }
    snprintf(last_source, sizeof last_source, "%s", src); snprintf(last_output, sizeof last_output, "%s", result);
    tt_dbg("[SV50] archive copy: %d rows, %d resources, %u KB more, from %s to %s\n", rows, s->n, (unsigned)((total - dst.size) / 1024u), src, result);
    ok = sv50_file_ok = 1;
done:
    if (s) { for (i = 0; i < s->n; ++i) free(s->add[i].data); free(s); }
    free(out); free(dst.data); free(donor.data);
    if (!ok) memset(sv50_in_file, 0, sizeof sv50_in_file);
    return ok ? last_output : NULL;
}

/* ---- the script states and machines ---- */
#define SV50_ROOM 0x20000u          /* after each state, for the strings put into it */
#define SV50_ARENA 0x300000u        /* the machines' own memory */
static struct { const char *level; uint32_t mem, cap, size, room, l2; int bad; } sv50_lv[8];
static struct { uint32_t tab, am, bm; uint32_t anim, brain; unsigned char ready, bad, mask; } sv50_k[16];
static uint32_t sv50_native;        /* the level's own script state */
static unsigned sv50_gen = ~0u;
static uint32_t sv50_arena, sv50_leftw, sv50_mem[32];
static void sv50_reset(void)
{
    int i;
    if (sv50_gen == coop_level_n) return;
    sv50_gen = coop_level_n; memset(sv50_k, 0, sizeof sv50_k);
    for (i = 0; i < 8; ++i) { sv50_lv[i].l2 = 0; sv50_lv[i].bad = 0; }
    if (sv50_leftw && sv50_arena) { uint32_t q, u = SV50_ARENA - MEM32(sv50_leftw); for (q = 0; q < u && q < SV50_ARENA; q += 4u) MEM32(sv50_arena + q) = 0; MEM32(sv50_leftw) = SV50_ARENA; }
    sv50_native = 0;
}
static uint32_t sv50_contig(uint32_t n, uint32_t al)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    uint32_t m = xbox_ContiguousAlloc(n, al);
    if (m == 0x80000000u) m = xbox_ContiguousAlloc(n, al);
    return m;
}
/* a string of the state, made there when it has none; 0 without room */
static uint32_t sv50_str(int li, const char *t)
{
    uint32_t l2 = sv50_lv[li].l2, st = MEM32(l2 + 0x34u), hv = 0, q, k, ln = (uint32_t)strlen(t), need; const char *c;
    for (c = t; *c; c++) { int32_t d = (signed char)*c; hv += (hv << (d & 7)) + (uint32_t)d; }
    k = hv & (MEM32(l2 + 0x2Cu) - 1u);
    for (q = MEM32(st + k * 4u); q >= 0x10000u; q = MEM32(q + 0xCu)) if (MEM32(q) == hv && !strcmp((const char *)XBOX_PTR(q + 0x14u), t)) return q;
    need = (ln + 0x18u + 3u) & ~3u;
    if (sv50_lv[li].room + need > sv50_lv[li].mem + sv50_lv[li].cap) return 0;
    q = sv50_lv[li].room; sv50_lv[li].room += need;
    MEM32(q) = hv; MEM32(q + 4u) = 0; MEM32(q + 8u) = ln; MEM32(q + 0x10u) = 0;
    { uint32_t i; for (i = 0; i <= ln; ++i) MEM8(q + 0x14u + i) = (uint8_t)t[i]; }
    MEM32(q + 0xCu) = MEM32(st + k * 4u); MEM32(st + k * 4u) = q;
    return q;
}
static uint32_t sv50_find(uint32_t t, const char *key)
{
    uint32_t n = MEM32(t), sz = MEM32(t + 8u), i;
    for (i = 0; i < sz; ++i) { uint32_t e = n + i * 20u; if (MEM32(e) == 3u && !strcmp((const char *)XBOX_PTR(MEM32(e + 4u) + 0x14u), key)) return e; }
    return 0;
}
static int sv50_global(int li, const char *name, uint32_t table)
{
    uint32_t l2 = sv50_lv[li].l2, g = MEM32(l2 + 0x38u), n = MEM32(g), sz = MEM32(g + 8u), ts, e = sv50_find(g, name), i, f = 0;
    if (!e) {
        ts = sv50_str(li, name); if (!ts) return 0;
        e = n + (MEM32(ts) & (sz - 1u)) * 20u;
        if (MEM32(e) != 1u) {
            for (i = sz; i-- > 0 && !f; ) { uint32_t q = n + i * 20u; if (MEM32(q) == 1u && MEM32(q + 8u) == 1u && !MEM32(q + 0x10u)) f = q; }
            if (!f) return 0;
            MEM32(f + 0x10u) = MEM32(e + 0x10u); MEM32(e + 0x10u) = f; e = f;
        }
        MEM32(e) = 3u; MEM32(e + 4u) = ts;
    }
    MEM32(e + 8u) = 4u; MEM32(e + 0xCu) = table;
    return 1;
}
static int sv50_state(const char *level)
{
    extern int tt_host_path(const char *, char *, size_t);
    SvvarArchive a = {0}; char xb[80], path[900]; uint32_t k, o = 0, n = 0, q, l1 = sv50_native, arg[1]; int li;
    for (li = 0; li < 8 && sv50_lv[li].level && strcmp(sv50_lv[li].level, level); ++li) ;
    if (li >= 8) return -1;
    sv50_lv[li].level = level;
    if (sv50_lv[li].l2) return li;
    if (sv50_lv[li].bad || l1 < 0x10000u) return -1;
    sv50_lv[li].bad = 1;
    snprintf(xb, sizeof xb, "\\Device\\CdRom0\\worlds\\%s.bfa", level);
    if (!tt_host_path(xb, path, sizeof path) || !svvar_archive_open(&a, path)) { free(a.data); return -1; }
    for (k = 0; k < a.count && !o; ++k) if (svvar_rd32(svvar_archive_entry(&a, k)) == 400u) o = svvar_rd32(svvar_archive_entry(&a, k) + 4);
    if (o) n = svvar_archive_end(&a, o) - o;
    if (n > 64u && n < 4u * 1024u * 1024u) {
        if (sv50_lv[li].cap < n + SV50_ROOM) { uint32_t cap = (n + SV50_ROOM + 0xFFFFu) & ~0xFFFFu; sv50_lv[li].mem = sv50_contig(cap, 0x1000u); sv50_lv[li].cap = sv50_lv[li].mem ? cap : 0; }
        if (sv50_lv[li].cap) {
            for (q = 0; q < n; ++q) MEM8(sv50_lv[li].mem + q) = a.data[o + q];
            for (; q < sv50_lv[li].cap; ++q) MEM8(sv50_lv[li].mem + q) = 0;
            sv50_lv[li].room = (sv50_lv[li].mem + n + 15u) & ~15u;
            arg[0] = sv50_lv[li].mem; q = tt_gcall(0x0009E190u, 0, 1, arg);
            if (q >= 0x10000u) {
                uint32_t g1 = MEM32(l1 + 0x38u), n1 = MEM32(g1), z1 = MEM32(g1 + 8u), i; int c = 0, miss = 0;
                MEM32(q + 0x18u) = MEM32(l1 + 0x18u); MEM32(q + 0x1Cu) = MEM32(l1 + 0x1Cu); sv50_lv[li].l2 = q; sv50_lv[li].bad = 0;
                /* the names of this level's objects: a name a handler is given is looked up in the state, and one it has not is nil */
                for (i = 0; i < z1; ++i) { uint32_t e = n1 + i * 20u; if (MEM32(e) != 3u || MEM32(e + 8u) != 4u) continue; if (sv50_str(li, (const char *)XBOX_PTR(MEM32(e + 4u) + 0x14u))) c++; else miss++; }
                tt_dbg("[SV50] %s's scripts: %u KB at %08X, state %08X, %d names put in (%d without room), %u KB of room used\n", level, n / 1024u, sv50_lv[li].mem, q, c, miss, (sv50_lv[li].room - sv50_lv[li].mem - n) / 1024u);
            }
        }
    }
    free(a.data);
    if (!sv50_lv[li].l2) { tt_dbg("[SV50] %s's scripts could not be read\n", level); return -1; }
    return li;
}
/* the row's table in the other level's state, under this level's name and with this level's objects in it */
static int sv50_ready(int k)
{
    const Sv50Kind *d = &sv50_kinds[k]; int li, i, cleared = 0; uint32_t e, t, n, sz, j; char log[300]; int o = 0;
    if (!d->level || sv50_k[k].bad) return -1;
    li = sv50_state(d->level);
    if (li < 0) { sv50_k[k].bad = 1; return -1; }
    if (sv50_k[k].ready) return li;
    sv50_k[k].bad = 1;
    e = sv50_find(MEM32(sv50_lv[li].l2 + 0x38u), d->donor);
    if (!e || MEM32(e + 8u) != 4u) { tt_dbg("[SV50] %s has no %s\n", d->level, d->donor); return -1; }
    t = MEM32(e + 0xCu); n = MEM32(t); sz = MEM32(t + 8u); log[0] = 0;
    for (j = 0; j < sz; ++j) {
        uint32_t q = n + j * 20u, v = 0; const char *key;
        if (MEM32(q) != 3u || MEM32(q + 8u) != 3u) continue;
        key = (const char *)XBOX_PTR(MEM32(q + 4u) + 0x14u);
        if (!strcmp(key, "animMach")) { sv50_k[k].am = MEM32(q + 0xCu) + 0x14u; v = sv50_str(li, "animMachineObj1"); }
        else if (!strcmp(key, "brainMach")) { sv50_k[k].bm = MEM32(q + 0xCu) + 0x14u; v = sv50_str(li, "brainMachineObj1"); }
        else if (!strcmp(key, "name")) v = sv50_str(li, d->rec);
        else { for (i = 0; i < 3 && d->w[i].obj; ++i) if (!strcmp(key, d->w[i].field)) v = sv50_str(li, d->w[i].obj); }
        if (v) { MEM32(q + 0xCu) = v; continue; }
        if (!MEM8(MEM32(q + 0xCu) + 0x14u)) continue;
        if (o < 260) o += snprintf(log + o, sizeof log - (size_t)o, " %s", key);
        MEM32(q + 8u) = 1u; MEM32(q + 0xCu) = 0; cleared++;
    }
    if (!sv50_k[k].am || !sv50_k[k].bm || !sv50_global(li, d->rec, t)) { tt_dbg("[SV50] %s: %s could not be given its table\n", d->rec, d->donor); return -1; }
    sv50_k[k].tab = t; sv50_k[k].ready = 1; sv50_k[k].bad = 0;
    tt_dbg("[SV50] %s runs %s's %s (%s, %s); %d fields of that level cleared:%s\n", d->rec, d->level, d->donor,
        (const char *)XBOX_PTR(sv50_k[k].am), (const char *)XBOX_PTR(sv50_k[k].bm), cleared, log);
    return li;
}
static uint32_t sv50_mask(int li, uint32_t obj)
{
    uint32_t l1 = MEM32(0x43B438u), self = MEM32(0x43B4A4u), a[1], r;
    a[0] = obj; MEM32(0x43B438u) = sv50_lv[li].l2; r = tt_gcall(0x0009E0B0u, 0, 1, a); MEM32(0x43B438u) = l1; MEM32(0x43B4A4u) = self;
    return r;
}
static uint32_t sv50_machine(int k, int brain, uint32_t pm)
{
    uint32_t *slot = brain ? &sv50_k[k].brain : &sv50_k[k].anim, size = brain ? 0x480u : 0x4490u, m, q, a[3], sv1, sv2, l1, self, left; uint8_t sv0; int li;
    if (*slot) return *slot == 1u ? 0 : *slot;
    *slot = 1u;
    if (!coop_va_ok(pm, size) || (li = sv50_ready(k)) < 0) return 0;
    if (!sv50_arena) { sv50_arena = sv50_contig(SV50_ARENA, 16u); sv50_leftw = sv50_contig(16u, 16u); if (sv50_leftw) MEM32(sv50_leftw) = SV50_ARENA; }
    if (!sv50_arena || !sv50_leftw) return 0;
    m = sv50_mem[k * 2 + brain];
    if (!m) m = sv50_mem[k * 2 + brain] = sv50_contig(size + 0x40u, 16u);
    if (!m) return 0;
    for (q = 0; q < size + 0x40u; q += 4u) MEM32(m + q) = 0;
    tt_gcall(brain ? 0x00055760u : 0x000525F0u, m, 0, NULL);
    MEM32(m + 0x18u) = brain ? sv50_k[k].bm : sv50_k[k].am; MEM32(m + 0x14u) = MEM32(pm + 0x14u);
    l1 = MEM32(0x43B438u); self = MEM32(0x43B4A4u); sv0 = MEM8(0x6B1CECu); sv1 = MEM32(0x6B1D00u); sv2 = MEM32(0x6B1D04u); left = MEM32(sv50_leftw);
    /* (the place at 6B1D00 moves on with each piece: it must go on where the last machine ended, or this one is written over it) */
    MEM32(0x6B1D00u) = sv50_arena + (SV50_ARENA - left); MEM32(0x6B1D04u) = sv50_leftw; MEM8(0x6B1CECu) = 1u;
    MEM32(0x43B438u) = sv50_lv[li].l2;
    a[0] = m; a[1] = brain ? 8u : 7u; a[2] = m + size; { extern void sub_0009E9D0_gen(void); tt_gcall(0x0009E9D0u, 0, 3, a); }
    MEM32(0x43B438u) = l1; MEM32(0x43B4A4u) = self; MEM8(0x6B1CECu) = sv0; MEM32(0x6B1D00u) = sv1; MEM32(0x6B1D04u) = sv2;
    MEM32(m + 0x110u) = MEM32(pm + 0x110u); MEM32(m + 0x124u) = MEM32(pm + 0x124u);
    MEM32(m + 0x16Cu) = sv50_mask(li, m);
    *slot = m;
    tt_dbg("[SV50] %s: the %s machine '%s' at %08X, %u bytes (%u KB left), events %08X; Amon Hen's %08X has %08X; +170 %u/%u +174 %u/%u +178 %u/%u\n", sv50_kinds[k].rec, brain ? "brain" : "movement",
        (const char *)XBOX_PTR(MEM32(m + 0x18u)), m, left - MEM32(sv50_leftw), MEM32(sv50_leftw) / 1024u, MEM32(m + 0x16Cu), pm, MEM32(pm + 0x16Cu),
        MEM32(m + 0x170u), MEM32(pm + 0x170u), MEM32(m + 0x174u), MEM32(pm + 0x174u), MEM32(m + 0x178u), MEM32(pm + 0x178u));
    return m;
}
static int sv50_brain_own(void) { static int v = -1; if (v < 0) { const char *s = getenv("TT_SV50_BRAIN"); v = !(s && atoi(s) == 0); } return v; }
/* the queue's "this movement/brain machine to this actor": the row's own */
static void sv50_machine_swap(int brain)
{
    uint32_t e = MEM32(esp + 8u), m; int k;
    if (!sv50_file_ok || (k = sv50_row(e)) < 0 || !sv50_kinds[k].level || (brain && !sv50_brain_own())) return;
    sv50_reset();
    if (!sv50_native) return;
    m = sv50_machine(k, brain, MEM32(esp + 4u));
    if (m) MEM32(esp + 4u) = m;
}
/* a script event (sub_0009E9D0): 1 when it ran in the other level's state */
static int sv50_event(void)
{
    extern void sub_0009E9D0_gen(void);
    uint32_t obj = MEM32(esp + 4u), l1, ev = MEM16(esp + 8u); int k, li = -1;
    if (!sv50_file_ok || !sv50_live() || obj < 0x10000u) return 0;
    sv50_reset(); l1 = MEM32(0x43B438u);
    for (k = 0; k < SV50_NK; ++k) if (obj == sv50_k[k].anim || obj == sv50_k[k].brain) { if (obj > 1u) li = sv50_ready(k); break; }
    if (li < 0) {
        k = sv50_row(obj);
        if (k < 0 || !sv50_kinds[k].level) return 0;
        if (!sv50_native) { for (li = 0; li < 8; ++li) if (l1 && l1 == sv50_lv[li].l2) return 0; sv50_native = l1; }
        li = sv50_ready(k);
        if (li < 0) return 0;
        if (!sv50_k[k].mask) { int i; uint32_t m = sv50_mask(li, obj), was = MEM32(obj + 0x16Cu), o = obj; sv50_k[k].mask = 1;
            for (i = 0; i < coop_noc; ++i) if (coop_oc[i].clone == obj) o = coop_oc[i].orig;
            if (coop_va_ok(o, 0x500u)) MEM32(o + 0x16Cu) = m;
            for (i = 0; i < coop_noc; ++i) if (coop_oc[i].orig == o && coop_va_ok(coop_oc[i].clone, 0x500u)) MEM32(coop_oc[i].clone + 0x16Cu) = m;
            tt_dbg("[SV50] %s's events %08X (they were %08X), first one %u\n", sv50_kinds[k].rec, m, was, ev); }
    }
    if (l1 == sv50_lv[li].l2) return 0;
    MEM32(0x43B438u) = sv50_lv[li].l2; sub_0009E9D0_gen(); MEM32(0x43B438u) = l1;
    return 1;
}
/* testing (TT_SV50_HWATCH=<address>): the processor watches that word (a brain's first); a coordinate written
 * there is logged with who wrote it. Costs nothing when unset. */
static uint32_t *sv50_hw_ptr(uint32_t a) { return (uint32_t *)XBOX_PTR(a); }
static void sv50_hw_arm(void)
{
    static uint32_t at; static int on = -1;
    if (on < 0) { const char *e = getenv("TT_SV50_HWATCH"); at = e ? (uint32_t)strtoul(e, NULL, 16) : 0u; on = at ? 0 : 1; }
    if (on || !sv50_live() || !coop_va_ok(at, 0x40u)) return;
    on = 1; { extern void tt_hwatch(void *, uint32_t *, uint32_t *(*)(uint32_t)); tt_hwatch(XBOX_PTR(at), &g_esp, sv50_hw_ptr); }
    tt_dbg("[SV50HW] watching %08X\n", at);
}
/* the brain's frame (sub_00054450, ECX the brain): his pointers to other objects are sound, whatever machine runs him. The warg of
 * Rohan crashed the game here with a coordinate in one of them. Says which, once a second, and clears it. */
void sub_00054450(void)
{
    extern void sub_00054450_gen(void);
    static const unsigned short f[] = {0x8u, 0x98u, 0x9Cu, 0xA0u, 0xB4u, 0x10Cu}; uint32_t c = g_ecx; int i, j, n = 0; char b[1400];
    if (sv50_file_ok && coop_va_ok(c, 0x240u)) sv50_hw_arm();
    if (sv50_file_ok && coop_va_ok(c, 0x240u)) for (i = 0; i < 6; ++i) {
        uint32_t v = MEM32(c + f[i]); static uint32_t said;
        if (!v || coop_va_ok(v, 0x120u)) continue;
        if (GetTickCount() - said > 1000u) { said = GetTickCount();
            for (j = 0; j < 0x140; j += 4) n += snprintf(b + n, sizeof b - (size_t)n, "%s%08X", j % 32 ? " " : " | ", MEM32(c + (uint32_t)j));
            tt_dbg("[SV50] brain %08X of %s: +%X held %08X, cleared%s\n", c, coop_va_ok(MEM32(c + 4u), 0x500u) ? coop_nm(MEM32(c + 4u)) : "?", f[i], v, b); }
        MEM32(c + f[i]) = 0;
    }
    sub_00054450_gen();
}

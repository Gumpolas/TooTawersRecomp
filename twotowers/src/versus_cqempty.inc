/* (CQEMPTY, RESTO 2026-12-15) Conquest on the Wall (9), the Breached Wall (10) and the Hornburg's yard (11) from templates, as
 * Amon Hen's CQX: of the mission's soldiers (type 3 Isengard, type 23 Rohan/elves) only ONE record per role and side is made --
 * melee, archer, special (shield, bomber, captain, berserker) -- and the army is copies of those templates, so the size and the
 * mix no longer hang on how the mission names its men (the Yard's 6 archers of 10: orcArcher#, orcArcherObj#, orcArcher11s).
 * Size: the CQ12P table (TT_VS_CQARMY / TT_VS_CQALLIES override it); mix TT_VS_CQEMPTYMIX "melee,archer,special" (70,20,10;
 * a side with no special template or the allies: its share to melee). The copies are built right after their template, while
 * the loader's heap still gives memory (as C34H/CQX), and cql2_place spreads every soldier over its base's nodes at the start.
 * The Breached Wall's Rohan men stay G5's; the party's fellows (type 2) are untouched. TT_VS_CQEMPTYLV "9,10,11" the levels;
 * TT_VS_OLDCQEMPTY=1: as before (vs_cq_army_cut). [CQEMPTY] lines: template, role, copies, made / capacity per side. */
int tt_cqx_on(void);
static int cqe_on(void)
{
    extern int tt_vs_conquest(void);
    static int old = -1; unsigned lv = MEM32(0x1BB2A4u); const char *e = getenv("TT_VS_CQEMPTYLV"); char b[8], l[64];
    if (old < 0) old = getenv("TT_VS_OLDCQEMPTY") != NULL || getenv("TT_VS_CQOLDARMY") != NULL;
    if (old || !tt_vs_on() || !tt_vs_conquest() || tt_cqx_on()) return 0;
    if (!e) return lv == 9u || lv == 10u || lv == 11u;
    snprintf(b, sizeof b, ",%u,", lv); snprintf(l, sizeof l, ",%s,", e); return strstr(l, b) != NULL;
}
static unsigned cqe_lv = ~0u;
static int cqe_kept[2][3], cqe_cut_n[2], cqe_made[2], cqe_want_n[2] = { -1, -1 }, cqe_mix[3] = { 70, 20, 10 };
static const char *const cqe_role_name[3] = { "melee", "archer", "special" };
static void cqe_level(void)
{
    const char *m;
    if (cqe_lv == coop_level_n) return;
    cqe_lv = coop_level_n;
    memset(cqe_kept, 0, sizeof cqe_kept); cqe_cut_n[0] = cqe_cut_n[1] = cqe_made[0] = cqe_made[1] = 0; cqe_want_n[0] = cqe_want_n[1] = -1;
    cqe_mix[0] = 70; cqe_mix[1] = 20; cqe_mix[2] = 10;
    if ((m = getenv("TT_VS_CQEMPTYMIX")) != NULL) {
        int a = -1, r = -1, s = -1;
        if (sscanf(m, "%d,%d,%d", &a, &r, &s) == 3 && a >= 0 && r >= 0 && s >= 0 && a + r + s > 0) { cqe_mix[0] = a; cqe_mix[1] = r; cqe_mix[2] = s; }
    }
}
/* the side's size: Isengard (0) as CQ12P's orcs, Rohan (1) as its allies; 0 = this side is not ours (the Breached Wall's Rohan: G5) */
static int cqe_want(int side)
{
    extern int tt_cq_player_villain(void);
    unsigned lv = MEM32(0x1BB2A4u); int wall10 = getenv("TT_VS_CQ10V10WALL") && !getenv("TT_VS_OLDCQ10V10"), w;
    if (cqe_want_n[side] >= 0) return cqe_want_n[side];
    if (side == 0) {
        if (getenv("TT_VS_CQARMY")) w = atoi(getenv("TT_VS_CQARMY"));
        else { w = lv == 9u ? (wall10 ? 10 : 8) : lv == 10u ? 6 : 10; if (tt_cq_player_villain()) w += w / 2; }
        if (!getenv("TT_VS_CQARMY") && lv == 10u && w < 10 && !getenv("TT_VS_OLDCQ10P1")) {   /* (CQ10P1) the Breached Wall's
            * player party (P1 and 3 companions, no Rohan army): 6 orcs were no war at all (bots L_cq_r10: villains 6 allies 0,
            * tickets 240 -> 238 in 5 min); 10 as on the other maps. Without the party Rohan's G5 men meet the 6 as before. */
            extern int tt_vs_cq_party(void);
            if (tt_vs_cq_party()) w = 10;
        }
    } else {
        if (getenv("TT_VS_CQALLIES")) w = atoi(getenv("TT_VS_CQALLIES"));
        else w = lv == 9u ? (wall10 ? 10 : 8) : lv == 11u ? 10 : 0;
    }
    if (w < 0) w = 0; if (w > 24) w = 24;
    return cqe_want_n[side] = w;
}
static int cqe_side(uint32_t rec) { uint32_t t = MEM32(rec); return t == 3u ? 0 : t == 23u ? 1 : -1; }
/* -1 not a soldier of the army (cut as before: trolls, Lurtz, the lesser orcs), else 0 melee / 1 archer / 2 special */
static int cqe_role(uint32_t rec, char *n, int len)
{
    int i;
    for (i = 0; i < len - 1 && MEM8(rec + 8 + i); i++) n[i] = (char)(MEM8(rec + 8 + i) | 0x20);
    n[i] = 0;
    if (strstr(n, "troll") && !getenv("TT_VS_CQTROLL")) return -1;
    if (strstr(n, "lurtz") || (strstr(n, "lesser") && !getenv("TT_VS_CQARMYLESSER"))) return -1;
    if (strstr(n, "archer") || strstr(n, "bow")) return 1;
    if (strstr(n, "shield") || strstr(n, "bomb") || strstr(n, "captain") || strstr(n, "special") || strstr(n, "berserk") || strstr(n, "sapper")) return 2;
    return 0;
}
/* how many of a role, the template included */
static int cqe_count(int side, int role)
{
    int w = cqe_want(side), a, s, special_ok = side == 0;
    a = (w * cqe_mix[1] + 50) / 100;
    s = special_ok ? (w * cqe_mix[2] + 50) / 100 : 0;
    if (a + s > w) a = w - s;
    return role == 1 ? a : role == 2 ? s : w - a - s;
}
/* the loader's record: 1 = not made (cut), 0 = made (a template), -1 = not ours (the old path decides) */
static int cqe_cut(uint32_t rec)
{
    char n[48]; int side, role;
    if (!cqe_on()) return -1;
    cqe_level();
    side = cqe_side(rec);
    if (side < 0) return -1;
    if (cqe_want(side) == 0) return -1;   /* (the Breached Wall's Rohan: G5) */
    role = cqe_role(rec, n, sizeof n);
    if (role < 0) { ++cqe_cut_n[side]; return 1; }
    if (cqe_kept[side][role] || cqe_count(side, role) <= 0) {
        ++cqe_cut_n[side];
        { static int lg; if (lg++ < 60 && getenv("TT_VS_CQLOG")) tt_dbg("[CQEMPTY] side %d cut \"%.24s\" (%s)\n", side, (const char *)XBOX_PTR(rec + 8), cqe_role_name[role]); }
        return 1;
    }
    cqe_kept[side][role] = 1;
    tt_dbg("[CQEMPTY] level %u side %s role %s template \"%.24s\" (type %u): %d of this role, side %d in all (mix %d/%d/%d)\n",
        MEM32(0x1BB2A4u), side ? "Rohan" : "Isengard", cqe_role_name[role], (const char *)XBOX_PTR(rec + 8), MEM32(rec),
        cqe_count(side, role), cqe_want(side), cqe_mix[0], cqe_mix[1], cqe_mix[2]);
    return 0;
}
/* after the template is made (coop_last_char = orig): its copies */
static void cqe_build(uint32_t w, uint32_t rec, uint32_t key, uint32_t orig)
{
    char n[48]; int side, role, want, i, made = 0;
    uint32_t sp = esp, ra = eax, rc = ecx, rd = edx;
    if (!cqe_on() || cqe_lv != coop_level_n) return;
    side = cqe_side(rec);
    if (side < 0 || cqe_want(side) == 0) return;
    role = cqe_role(rec, n, sizeof n);
    if (role < 0 || cqe_kept[side][role] != 1) return;
    cqe_kept[side][role] = 2;   /* (its copies made once) */
    ++cqe_made[side];
    want = cqe_count(side, role) - 1;
    coop_oc_world = w;
    for (i = 0; i < want && coop_noc < COOP_NOC; i++) {
        uint32_t c, left = MEM32(0x6B1CE4u);
        if (left < coop_arena_reserve() + 64u * 1024u) { tt_dbg("[CQEMPTY] the level's memory is low (%u KB): %d copies of %s\n", left / 1024u, made, n); break; }
        coop_last_char = 0; s_oc_building = 1;
        PUSH32(esp, key); PUSH32(esp, rec); PUSH32(esp, 0x000F5BC0u); ecx = w; sub_000F5BC0_gen();   /* ret 8 */
        s_oc_building = 0; c = coop_last_char; esp = sp;
        if (c < 0x10000u || c == orig || MEM32(c) != 0x1741C0u) { tt_dbg("[CQEMPTY] copy of %s: none built (%08X)\n", n, c); break; }
        memset(&coop_oc[coop_noc], 0, sizeof coop_oc[coop_noc]);
        coop_oc[coop_noc].orig = orig; coop_oc[coop_noc].clone = c; coop_oc[coop_noc].army = 3; coop_noc++;
        ++made; ++cqe_made[side];
    }
    tt_dbg("[CQEMPTY] side %s role %s: template %08X + %d copies (asked %d); side made %d of %d, %d records cut, pool %u KB left\n",
        side ? "Rohan" : "Isengard", cqe_role_name[role], orig, made, want, cqe_made[side], cqe_want(side), cqe_cut_n[side], MEM32(0x6B1CE4u) / 1024u);
    esp = sp; eax = ra; ecx = rc; edx = rd; coop_last_char = orig;
}
int tt_cqempty_copy(uint32_t e) { int i; for (i = 0; i < coop_noc; i++) if (coop_oc[i].army == 3 && coop_oc[i].clone == e) return 1; return 0; }

/* (JF0) anim_jefes integration, step 0: where a boss keeps his animation set ("aniz" bank) and which of his words follow
 * the clip he plays. Logged only with TT_VS_JF0LOG=1 (testing): once per boss, the bank's place (on the actor, or one
 * pointer away) and whether another enemy of the same body shares the object holding it; the bank's header and its
 * first slots' clip headers; then, twice a second at most, the small words of that object that change. Nothing is
 * written to the game. */
#define JF_ANIZ 0x7A696E61u
static uint32_t jf0_boss, jf0_obj, jf0_prev[256], jf0_last_t; static int jf0_off, jf0_off2;
static int jf0_find(uint32_t e, int *o1, int *o2, uint32_t *obj)
{
    int o, p2;
    for (o = 0; o < 0x2000; o += 4) {
        uint32_t p;
        if (!coop_va_ok(e + (uint32_t)o, 4u)) break;
        p = MEM32(e + (uint32_t)o);
        if (coop_va_ok(p, 0x60u) && MEM32(p) == JF_ANIZ) { *o1 = o; *o2 = -1; *obj = e; return 1; }
    }
    for (o = 0; o < 0x800; o += 4) {
        uint32_t p;
        if (!coop_va_ok(e + (uint32_t)o, 4u)) break;
        p = MEM32(e + (uint32_t)o);
        if (!coop_va_ok(p, 0x400u) || p == e) continue;
        for (p2 = 0; p2 < 0x400; p2 += 4) {
            uint32_t q = MEM32(p + (uint32_t)p2);
            if (coop_va_ok(q, 0x60u) && MEM32(q) == JF_ANIZ) { *o1 = o; *o2 = p2; *obj = p; return 1; }
        }
    }
    return 0;
}
static void jf0_dump_bank(uint32_t bank)
{
    char b[900]; int n = 0, i; uint32_t ns, sz;
    for (i = 0; i < 0x60; i += 4) n += snprintf(b + n, sizeof b - n, "%08X ", MEM32(bank + (uint32_t)i));
    tt_dbg("[JF0] bank %08X head %s\n", bank, b);
    ns = MEM16(bank + 6u); sz = MEM32(bank + 0xCu);
    tt_dbg("[JF0] bank slots %u size %u\n", ns, sz);
    for (i = 0; i < 12 && i < (int)ns; i++) {
        uint32_t off = MEM32(bank + 0x10u + 4u * (uint32_t)i), c, k; n = 0;
        if (!off) continue;
        c = off >= 0x80000000u ? off : bank + off;
        if (!coop_va_ok(c, 0x40u)) { tt_dbg("[JF0] slot %d entry %08X: not readable\n", i, off); continue; }
        for (k = 0; k < 0x40; k += 4) n += snprintf(b + n, sizeof b - n, "%08X ", MEM32(c + k));
        tt_dbg("[JF0] slot %d entry %08X clip %08X: %s\n", i, off, c, b);
    }
}
static void jf1_boss(uint32_t e, uint32_t now);         /* (JF1) below */
static void jf1_force_test(uint32_t now);
static void jf2_frame(uint32_t e, uint32_t now);
static void jf_boss_frame(uint32_t e, uint32_t now)
{
    static int lg = -1; int o1, o2, k, n = 0; uint32_t obj; char b[1100];
    if (e && coop_va_ok(e, 0x600u)) { jf1_boss(e, now); jf1_force_test(now); jf2_frame(e, now); }   /* (JF1) his own set, (JF2) his fight on it */
    if (lg < 0) lg = getenv("TT_VS_JF0LOG") ? atoi(getenv("TT_VS_JF0LOG")) : 0;
    if (lg != 1 || !e || !coop_va_ok(e, 0x600u)) return;
    if (e != jf0_boss) {
        jf0_boss = e; jf0_obj = 0;
        if (!jf0_find(e, &o1, &o2, &obj)) { tt_dbg("[JF0] boss %08X (%s): no aniz pointer found\n", e, coop_nm(e)); return; }
        jf0_obj = obj; jf0_off = o1; jf0_off2 = o2;
        {   uint32_t bank = o2 < 0 ? MEM32(e + (uint32_t)o1) : MEM32(obj + (uint32_t)o2), e2; int i, same = 0, other = 0;
            tt_dbg("[JF0] boss %08X (%s): aniz %08X at actor+%X%s%X (obj %08X)\n", e, coop_nm(e), bank, o1, o2 < 0 ? "" : " -> +", o2 < 0 ? 0 : o2, obj);
            for (i = 0; i < sv_nf; i++) {
                int p1, p2; uint32_t ob2;
                e2 = sv_f[i].e;
                if (e2 == e || !coop_va_ok(e2, 0x600u) || strcmp(coop_nm(e2), coop_nm(e))) continue;
                if (!jf0_find(e2, &p1, &p2, &ob2)) continue;
                other++;
                if ((o2 < 0 ? MEM32(e2 + (uint32_t)p1) : ob2) == (o2 < 0 ? bank : obj)) same++;
                tt_dbg("[JF0]   same body %08X: aniz %08X at +%X%s%X obj %08X\n", e2, p2 < 0 ? MEM32(e2 + (uint32_t)p1) : MEM32(ob2 + (uint32_t)p2), p1, p2 < 0 ? "" : " -> +", p2 < 0 ? 0 : p2, ob2);
                if (other >= 3) break;
            }
            tt_dbg("[JF0] boss's %s shared with %d of %d of his body\n", o2 < 0 ? "bank pointer" : "holder", same, other);
            jf0_dump_bank(bank);
            for (k = 0; k < 256; k++) jf0_prev[k] = coop_va_ok(obj + 4u * (uint32_t)k, 4u) ? MEM32(obj + 4u * (uint32_t)k) : 0;
        }
        return;
    }
    if (!jf0_obj || now - jf0_last_t < 500u) return;
    jf0_last_t = now;
    for (k = 0; k < 256 && n < 1000; k++) {
        uint32_t v;
        if (!coop_va_ok(jf0_obj + 4u * (uint32_t)k, 4u)) break;
        v = MEM32(jf0_obj + 4u * (uint32_t)k);
        if (v != jf0_prev[k] && v < 4096u && jf0_prev[k] < 4096u) n += snprintf(b + n, sizeof b - n, "+%X:%u>%u ", 4 * k, jf0_prev[k], v);
        jf0_prev[k] = v;
    }
    if (n) tt_dbg("[JF0] t %u boss words %s\n", now, b);
}

/* (JF1) anim_jefes: the boss's own animations (anim_jefes/salida, 72 clips; the 7 RETENER never loaded), only for the actor while it
 * is the boss. Each enemy's model instance (actor +0x3D0) holds its own pointer to its body's shared "aniz" bank (+0x208; JF0 found
 * it the same bank for every enemy of the body, the holder never shared): the boss's instance gets a private copy of that bank, the
 * boss clips added and the slot table repointed, the shared bank never written. The attacks go in the native attack slots of their
 * reference (the native AI chooses and plays them: telegraph, impact and recovery are the clip's own timing), the death in its
 * slot, the roar and the stun in empty slots (played on demand, never on a hit). The native tails (the hit windows, +0x30 count,
 * +0x34 table, start/end pairs) are cut: none in the roar, stun and death, only the main pair (around the manifest's impact) in an
 * attack. Every clip is checked (magic, size, length, bones, tails) and the body's bones against the bank's skeleton: any doubt,
 * that clip (or the whole body) stays native. The copy is given back to native 3 s after the boss stops being the boss.
 * Files: TT_VS_JEFESDIR, or <exe folder>/jefes_anim/<body>/<clip>.anim. TT_VS_OLDJF1=1: off (all native). */
#include "versus_jefes_tab.h"
static uint32_t tt_high_take(uint32_t size);
extern int tt_c6v_file(const char *rel, char *out, size_t n);
extern unsigned char *tt_jf_read_all(const char *path, size_t *n);
#define JF_NCLIP ((int)(sizeof jf_clips / sizeof jf_clips[0]))
#define JF_NBODY ((int)(sizeof jf_bodies / sizeof jf_bodies[0]))
#define JF_BUFSZ 0x180000u
static uint32_t jf1_buf[2]; static int jf1_buf_tried, jf1_next_buf;
/* (JF3) Conquest: its boss (versus_cqboss.inc jf_cq_frame picks him: the enemy AI hero or Lurtz, near P1 or hit by him) */
static int jf_cq_mode; static uint32_t jf_cq_cur;
static int32_t jf_hp_max(uint32_t e) { return jf_cq_mode ? (int32_t)MEM32(e + 0x300u) : sv_boss_hp; }
static uint32_t jf1_e, jf1_inst, jf1_native, jf1_copy; static int jf1_body = -1, jf1_slot[10], jf1_forced, jf1_death2 = -1;
static uint32_t jf1_t0; static int jf1_w0[10], jf1_w1[10], jf1_ck[10];
static void jf2_boss_start(uint32_t now); static void jf2_boss_end(void);
static struct { uint32_t inst, native, copy, t; } jf1_back[4];
static unsigned char *jf1_file[128]; static size_t jf1_flen[128]; static char jf1_fread[128];
static int jf1_on(void) { static int on = -1; if (on < 0) on = !getenv("TT_VS_OLDJF1"); return on; }
static int jf1_log(void) { static int lg = -1; if (lg < 0) lg = getenv("TT_VS_SVLOG") || getenv("TT_VS_JF0LOG") || getenv("TT_VS_JF1LOG"); return lg; }
static const unsigned char *jf1_clip_bytes(int k, size_t *len)
{
    if (k < 0 || k >= JF_NCLIP || k >= 128) return NULL;
    if (!jf1_fread[k]) {
        char p[700]; const char *d = getenv("TT_VS_JEFESDIR"); size_t n = 0;
        jf1_fread[k] = 1;
        if (d) snprintf(p, sizeof p, "%s/%s/%s.anim", d, jf_clips[k].body, jf_clips[k].clip);
        else { char rel[200]; snprintf(rel, sizeof rel, "jefes_anim/%s/%s.anim", jf_clips[k].body, jf_clips[k].clip); if (!tt_c6v_file(rel, p, sizeof p)) return NULL; }
        if (!(jf1_file[k] = tt_jf_read_all(p, &n))) { if (jf1_log()) tt_dbg("[JF1] %s/%s: no file %s\n", jf_clips[k].body, jf_clips[k].clip, p); return NULL; }
        if (n > 64 && n < 0x100000) jf1_flen[k] = n; else { free(jf1_file[k]); jf1_file[k] = NULL; }
    }
    *len = jf1_flen[k];
    return jf1_file[k];
}
static uint32_t jf1_rd32(const unsigned char *p, size_t o) { uint32_t v; memcpy(&v, p + o, 4); return v; }
/* the clip's own checks: why it cannot be used, or NULL */
static const char *jf1_bad_clip(int k, const unsigned char *a, size_t n, uint32_t bones)
{
    uint32_t i, cnt, off;
    if (!a) return "no file";
    if (memcmp(a, "anim", 4)) return "not an anim";
    if (jf1_rd32(a, 0x14) != n) return "size";
    if (jf1_rd32(a, 8) != (uint32_t)jf_clips[k].ms) return "length";
    if ((uint32_t)jf_clips[k].bones != bones) return "bones";
    cnt = jf1_rd32(a, 0x30); off = jf1_rd32(a, 0x34);
    if (cnt > 32 || (cnt && (off < 0x40 || off + 4 * cnt > n))) return "tails";
    for (i = 0; i < cnt; i++) { uint16_t t, b; memcpy(&t, a + off + 4 * i, 2); memcpy(&b, a + off + 4 * i + 2, 2); if (t > jf_clips[k].ms || b >= bones) return "tail value"; }
    if (jf_clips[k].peak >= 0) {   /* an attack: the impact inside its first pair */
        uint16_t t0, t1;
        if (cnt < 2) return "no hit window";
        memcpy(&t0, a + off, 2); memcpy(&t1, a + off + 4, 2);
        if (t0 > jf_clips[k].peak || t1 < jf_clips[k].peak) return "impact outside its window";
    }
    return NULL;
}
static int jf1_name_match(const char *list, const char *nm)
{
    char a[80], b[84]; size_t L, i;
    if (!nm || !*nm) return 0;
    for (i = 0; nm[i] && i < sizeof a - 1; i++) a[i] = (char)(nm[i] >= 'A' && nm[i] <= 'Z' ? nm[i] + 32 : nm[i]);
    a[i] = 0; snprintf(b, sizeof b, "|%s|", a);
    if (strstr(list, b)) return 2;
    L = strlen(a); while (L && a[L - 1] >= '0' && a[L - 1] <= '9') a[--L] = 0;   /* "UrukHaiMeleeObj23": its name without the number */
    if (!L) return 0;
    snprintf(b, sizeof b, "|%s", a);
    { const char *p = list; while ((p = strstr(p, b))) { const char *q = p + strlen(b); while (*q >= '0' && *q <= '9') q++; if (*q == '|') return 1; p++; } }
    return 0;
}
static int jf1_pick_body(uint32_t e, uint32_t bones)
{
    const char *nm = coop_nm(e); int b, k, best = -1, bq = 0, nb = 0, only = -1;
    for (b = 0; b < JF_NBODY; b++) { int q = jf1_name_match(jf_bodies[b].names, nm); if (q > bq) { bq = q; best = b; } }
    if (best >= 0) return best;
    for (b = 0; b < JF_NBODY; b++) for (k = 0; k < JF_NCLIP; k++) if (!strcmp(jf_clips[k].body, jf_bodies[b].body)) { if ((uint32_t)jf_clips[k].bones == bones) { nb++; only = b; } break; }
    return nb == 1 ? only : -1;   /* no name match: its bones alone, when no other body has as many */
}
/* (JFLVL, jf4l) a new level or match: the bosses' pointers (instances, native banks, the Conquest boss) are the old
 * level's; its memory is reused, so coop_va_ok passes on junk (jefes7: crash in jf1_give_back on level 10 after Amon Hen).
 * All forgotten, nothing written back: those instances are gone. */
static int jf2_hold, jf2_swap_slot, jf2_stolen;   /* (JFLVL: tentative, defined below) */
static void jfpre_forget(void);   /* (JFPREARM) */
static int jf_lvl_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDJFLVL"); return v; }
static void jf_level_check(void)
{
    static unsigned lv = ~0u; int i;
    if (!jf_lvl_on() || lv == coop_level_n) return;
    if (lv != ~0u && (jf1_e || jf_cq_cur || jf0_boss)) tt_dbg("[JFLVL] level %u -> %u: boss %08X, Conquest boss %08X, old banks forgotten\n", lv, coop_level_n, jf1_e, jf_cq_cur);
    lv = coop_level_n;
    for (i = 0; i < 4; i++) jf1_back[i].inst = 0;
    jf1_e = 0; jf1_inst = 0; jf1_native = 0; jf1_copy = 0; jf1_body = -1; jf1_forced = 0; jf1_death2 = -1;
    jf_cq_cur = 0; jf0_boss = 0; jf0_obj = 0;
    jf2_swap_slot = -1; jf2_hold = 0; jf2_stolen = -1; jfpre_forget();
}
static int jf1_bank_ok(uint32_t b)   /* (JFLVL) a bank still a bank: header, table inside it */
{
    uint32_t sz, tb, n;
    if (!jf_lvl_on()) return 1;
    if (!coop_va_ok(b, 0x60u) || MEM32(b) != JF_ANIZ) return 0;
    sz = MEM32(b + 0xCu); tb = MEM32(b + 0x10u); n = MEM16(b + 6u);
    return sz >= 0x60u && sz <= JF_BUFSZ && tb < sz && tb + 4u * n <= sz && coop_va_ok(b, sz);
}
static void jf1_give_back(uint32_t now, int all)
{
    int i;
    jf_level_check();
    for (i = 0; i < 4; i++) if (jf1_back[i].inst && (all || now - jf1_back[i].t >= 3000u)) {
        uint32_t in = jf1_back[i].inst;
        if (!jf1_bank_ok(jf1_back[i].copy) || !jf1_bank_ok(jf1_back[i].native)) {
            if (jf1_log()) tt_dbg("[JFLVL] instance %08X: banks %08X/%08X no longer banks: forgotten\n", in, jf1_back[i].copy, jf1_back[i].native);
            jf1_back[i].inst = 0; continue; }
        if (coop_va_ok(in, 0x260u) && MEM32(in + 0x208u) == jf1_back[i].copy) {
            /* not in the middle of one of his own clips (his fall plays to its end first; 10 s at most) */
            uint32_t s = MEM32(in + 0x248u), cs = jf1_back[i].copy, ns = jf1_back[i].native, ms = MEM32(in + 0x254u);
            int own = s < 0x400u && MEM16(cs + 6u) > s && MEM32(cs + MEM32(cs + 0x10u) + s * 4u) != (s < MEM16(ns + 6u) ? MEM32(ns + MEM32(ns + 0x10u) + s * 4u) : 0u);
            if (!all && own && MEM32(in + 0x24Cu) + 60u < ms && now - jf1_back[i].t < 10000u) continue;
            MEM32(in + 0x208u) = jf1_back[i].native;
            if (jf1_log()) tt_dbg("[JF1] instance %08X: native bank %08X back (%u ms after; slot %u at %u of %u ms, own clip %d)\n", in, jf1_back[i].native, now - jf1_back[i].t, s, MEM32(in + 0x24Cu), ms, own);
        }
        jf1_back[i].inst = 0;
    }
}
static void jf1_release(uint32_t now)
{
    int i;
    if (!jf1_e) return;
    for (i = 0; i < 4 && jf1_back[i].inst; i++) ;
    if (i == 4) { jf1_give_back(now, 1); i = 0; }
    jf1_back[i].inst = jf1_inst; jf1_back[i].native = jf1_native; jf1_back[i].copy = jf1_copy; jf1_back[i].t = now;
    jf2_boss_end();
    jf1_e = 0; jf1_inst = 0; jf1_copy = 0; jf1_body = -1;
}
/* every Survival frame: the bosses no longer bosses get their native bank back (3 s on, after their fall) */
static void jf1_tick(uint32_t now)
{
    jf_level_check();
    jf_cq_mode = cq43_solo();
    if (jf1_e && (jf_cq_mode ? jf1_e != jf_cq_cur || !jf_cq_cur
                              : jf1_e != sv_boss_e || !sv_boss_required || !sv_standing(jf1_e))) jf1_release(now);
    jf1_give_back(now, 0);
}
static void jf1_boss(uint32_t e, uint32_t now)
{
    uint32_t inst, bank, size, tab, ns, bones, copy, pos, ntab, i; int b, k, kind, nadd = 0; char note[900]; int nn = 0;
    jf_level_check();
    if (!jf1_on() || e == jf1_e) return;
    jf1_release(now);
    jf1_e = e; jf1_forced = 0; jf1_t0 = now;
    for (k = 0; k < 10; k++) { jf1_slot[k] = -1; jf1_w0[k] = jf1_w1[k] = -1; jf1_ck[k] = -1; }
    inst = coop_va_ok(e + 0x3D0u, 4u) ? MEM32(e + 0x3D0u) : 0;
    bank = coop_va_ok(inst, 0x210u) ? MEM32(inst + 0x208u) : 0;
    if (bank && (bank == jf1_buf[0] || bank == jf1_buf[1])) {   /* (JF3) boss again before his native set came back: that one first */
        int i2, got = 0;
        for (i2 = 0; i2 < 4; i2++) if (jf1_back[i2].inst == inst && jf1_back[i2].copy == bank && jf1_bank_ok(jf1_back[i2].native)) { MEM32(inst + 0x208u) = bank = jf1_back[i2].native; jf1_back[i2].inst = 0; got = 1; }
        if (jf1_log()) tt_dbg("[JF1] boss %08X (%s): his instance %08X still had a boss set: native %08X %s\n", e, coop_nm(e), inst, bank, got ? "back first" : "unknown, native");
        if (!got) return;
    }
    if (!coop_va_ok(bank, 0x60u) || MEM32(bank) != JF_ANIZ) { if (jf1_log()) tt_dbg("[JF1] boss %08X (%s): no bank on his instance %08X: native\n", e, coop_nm(e), inst); jf1_e = e; return; }
    size = MEM32(bank + 0xCu); tab = MEM32(bank + 0x10u); ns = MEM16(bank + 6u); bones = MEM32(bank + 0x48u);
    if (MEM32(bank + 0x40u) != 0x72656968u || ns < 30 || ns > 400 || tab + 4 * ns > size || size > JF_BUFSZ / 2 || !coop_va_ok(bank, size)) {
        if (jf1_log()) tt_dbg("[JF1] boss %08X (%s): bank %08X not as expected (slots %u size %u): native\n", e, coop_nm(e), bank, ns, size); return; }
    b = jf1_pick_body(e, bones);
    if (b < 0) { if (jf1_log()) tt_dbg("[JF1] boss %08X (%s): no boss set for this body (%u bones): native\n", e, coop_nm(e), bones); return; }
    if (!jf1_buf_tried) {
        jf1_buf_tried = 1;
        jf1_buf[0] = tt_high_take(JF_BUFSZ); jf1_buf[1] = jf1_buf[0] ? tt_high_take(JF_BUFSZ) : 0;
        if (jf1_log()) tt_dbg("[JF1] memory for the boss sets: %08X %08X (%u KB each)\n", jf1_buf[0], jf1_buf[1], JF_BUFSZ >> 10);
    }
    if (!jf1_buf[0]) { if (jf1_log()) tt_dbg("[JF1] boss %08X: no memory for his set: native\n", e); return; }
    copy = jf1_buf[1] ? jf1_buf[jf1_next_buf] : jf1_buf[0];
    {   int i2; for (i2 = 0; i2 < 4; i2++) if (jf1_back[i2].inst && jf1_back[i2].copy == copy) jf1_give_back(now, 1); }   /* (that memory's old boss: native first) */
    memcpy((void *)XBOX_PTR(copy), (const void *)XBOX_PTR(bank), size);
    pos = (size + 15u) & ~15u;
    for (k = 0; k < JF_NCLIP; k++) {
        size_t n; const unsigned char *a; const char *why; uint32_t c, cnt;
        if (strcmp(jf_clips[k].body, jf_bodies[b].body)) continue;
        kind = jf_clips[k].kind;
        if (kind != 4 && kind != 5 && kind != 6 && !getenv("TT_VS_OLDJFNATATK")) {   /* (jefes23 JFNATATK) his own attacks, not ours:
            * the made clips (golpe_suelo, barrido, embestida, combos) looked poor next to Lurtz's native set (a playtest, jefes22);
            * roar, stun and death stay. Without them the charge swap and the holds find no slot (-1) and leave him native.
            * TT_VS_OLDJFNATATK=1: the made attacks over his slots 41/43/69 again */
            nn += snprintf(note + nn, sizeof note - nn, " %s=NATIVO", jf_clips[k].clip + 5); continue; }
        if (jf_clips[k].held) { nn += snprintf(note + nn, sizeof note - nn, " %s=RETENER", jf_clips[k].clip + 5); continue; }
        a = jf1_clip_bytes(k, &n);
        if ((why = jf1_bad_clip(k, a, n, bones)) || pos + n + 4 * ns + 64 > JF_BUFSZ) { nn += snprintf(note + nn, sizeof note - nn, " %s=native(%s)", jf_clips[k].clip + 5, why ? why : "room"); continue; }
        c = copy + pos;
        memcpy((void *)XBOX_PTR(c), a, n);
        cnt = MEM32(c + 0x30u);
        jf1_w0[kind] = jf1_w1[kind] = -1;
        if (cnt >= 2 && jf_clips[k].peak >= 0) { uint32_t so = MEM32(c + 0x34u); jf1_w0[kind] = MEM16(c + so); jf1_w1[kind] = MEM16(c + so + 4u); }
        jf1_ck[kind] = k;
        if (jf_clips[k].peak < 0) MEM32(c + 0x30u) = 0;        /* roar, stun, death: no hit window at all */
        else if (cnt > 2) MEM32(c + 0x30u) = 2;                /* an attack: its main pair only */
        jf1_slot[kind] = -2 - (int)pos;                        /* (placed; its slot below) */
        pos = (pos + (uint32_t)n + 15u) & ~15u;
        nadd++;
    }
    if (!nadd) { if (jf1_log()) tt_dbg("[JF1] boss %08X (%s, %s): no usable clip:%s: native\n", e, coop_nm(e), jf_bodies[b].body, note); return; }
    ntab = pos; jf1_death2 = -1;
    for (i = 0; i < ns; i++) MEM32(copy + ntab + 4 * i) = MEM32(bank + tab + 4 * i);
    for (kind = 1; kind <= 9; kind++) {   /* the slots: an attack in its reference's (if that one has a native clip and is not taken yet), the death in its own, the rest in empty ones */
        int s = -1, ref = -1; uint32_t off;
        if (jf1_slot[kind] > -2) continue;
        off = (uint32_t)(-2 - jf1_slot[kind]);
        for (k = 0; k < JF_NCLIP; k++) if (!strcmp(jf_clips[k].body, jf_bodies[b].body) && jf_clips[k].kind == kind) ref = jf_clips[k].ref;
        if (kind != 4 && kind != 5 && ref > 0 && ref < (int)ns && MEM32(bank + tab + 4 * (uint32_t)ref)) {
            int used = 0, k2; for (k2 = 1; k2 < kind; k2++) if (jf1_slot[k2] == ref) used = 1;
            if (!used) s = ref;
        }
        if (s < 0) { int q; for (q = (int)ns - 1; q > 60; q--) if (!MEM32(copy + ntab + 4 * (uint32_t)q)) { s = q; break; } }
        if (s < 0) { jf1_slot[kind] = -1; continue; }
        MEM32(copy + ntab + 4 * (uint32_t)s) = off;
        jf1_slot[kind] = s;
        if (kind == 6 && s == ref && ref + 1 < (int)ns && MEM32(bank + tab + 4 * (uint32_t)(ref + 1))
            && MEM32(bank + MEM32(bank + tab + 4 * (uint32_t)(ref + 1)) + 8u) >= 1500u) {   /* his other fall (the next slot, a long clip): the same one */
            int used = 0, k2; for (k2 = 1; k2 < kind; k2++) if (jf1_slot[k2] == ref + 1) used = 1;
            if (!used) { MEM32(copy + ntab + 4 * (uint32_t)(ref + 1)) = off; jf1_death2 = ref + 1; }
        }
    }
    pos = ntab + 4 * ns;
    MEM32(copy + 0x10u) = ntab; MEM32(copy + 0xCu) = pos;
    MEM32(inst + 0x208u) = copy;
    jf1_inst = inst; jf1_native = bank; jf1_copy = copy; jf1_body = b; jf1_next_buf ^= 1;
    jf2_boss_start(now);
    if (!getenv("TT_VS_OLDJFNATATK")) tt_dbg("[JFNATATK] boss %08X (%s): native attacks kept, added: roar %d stun %d death %d\n", e, coop_nm(e), jf1_slot[4], jf1_slot[5], jf1_slot[6]);
    if (jf1_log()) {
        char sl[300]; int m = 0; static const char *kn[10] = { "", "golpe_suelo", "barrido", "embestida", "rugido", "aturdido", "muerte", "combo_1", "combo_2", "combo_3" };
        for (kind = 1; kind <= 9; kind++) if (jf1_slot[kind] >= 0) m += snprintf(sl + m, sizeof sl - m, " %s->%d", kn[kind], jf1_slot[kind]);
        tt_dbg("[JF1] boss %08X (%s) body %s bones %u: own set %08X (%u bytes, %d clips) on instance %08X, shared bank %08X untouched; slots%s (his other fall %d);%s%s\n",
               e, coop_nm(e), jf_bodies[b].body, bones, copy, pos, nadd, inst, bank, sl, jf1_death2, nn ? " kept out:" : "", nn ? note : "");
    }
}
static int jf1_slot_ms(uint32_t s)
{
    uint32_t tb = MEM32(jf1_copy + 0x10u), off;
    if (!jf1_copy || s >= MEM16(jf1_copy + 6u) || !(off = MEM32(jf1_copy + tb + 4 * s))) return 0;
    return (int)MEM32(jf1_copy + off + 8u);
}
/* (testing, TT_VS_JF1FORCE) how to make him play a slot: 1 the request words (+0x2D4 slot, +0x2CC flag), 2 the playing words */
static void jf1_force_test(uint32_t now)
{
    static int f = -1; uint32_t s;
    if (f < 0) f = getenv("TT_VS_JF1FORCE") ? atoi(getenv("TT_VS_JF1FORCE")) : 0;
    if (!f || !jf1_copy || jf1_forced >= 3 || now - jf1_t0 < 5000u + 6000u * (uint32_t)jf1_forced) return;
    s = (uint32_t)(jf1_forced == 1 ? jf1_slot[5] : jf1_slot[4]);
    if ((int)s < 0) { jf1_forced = 3; return; }
    tt_dbg("[JF1] force test %d: slot %u (now playing %u at %u of %u)\n", f, s, MEM32(jf1_inst + 0x248u), MEM32(jf1_inst + 0x24Cu), MEM32(jf1_inst + 0x254u));
    {   /* which words of the instance point into his set (a clip pointer kept beside the slot number?) */
        char b[900]; int n = 0; uint32_t o, sz = MEM32(jf1_copy + 0xCu), ns = MEM16(jf1_copy + 6u), tb = MEM32(jf1_copy + 0x10u), cur = MEM32(jf1_inst + 0x248u);
        for (o = 0; o < 0x600u && n < 800; o += 4) { uint32_t v = MEM32(jf1_inst + o); if (v >= jf1_copy && v < jf1_copy + sz) n += snprintf(b + n, sizeof b - n, " +%X=set+%X", o, v - jf1_copy); }
        tt_dbg("[JF1] instance words into the set:%s (slot %u is at set+%X)\n", n ? b : " none", cur, cur < ns ? MEM32(jf1_copy + tb + 4 * cur) : 0);
    }
    if (f == 1) { MEM32(jf1_inst + 0x2D4u) = s; MEM32(jf1_inst + 0x2CCu) = 1; }
    else if (f == 3) { MEM32(jf1_inst + 0x248u) = s; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 35; MEM32(jf1_inst + 0x254u) = (uint32_t)jf1_slot_ms(s); }
    else { MEM32(jf1_inst + 0x248u) = s; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 0; }
    jf1_forced++;
}

/* (JF2) the boss's fight on his own set (anim_jefes manifest: aviso / golpe / vulnerable of each clip):
 *   approach and choose: the native AI (it walks him in and picks among his attack slots, now his own clips);
 *   telegraph, impact, recovery, vulnerable: the clip playing and its time (+0x248 slot, +0x24C ms; JF0), the windows from
 *     the manifest; in the vulnerable window (and the whole stun) a blow on him does 1.5x (TT_VS_JF2VUL percent), its cap too;
 *   no phantom damage: a blow of his while his roar, stun or death plays, or out of his attack's own hit window (+-150 ms),
 *     does nothing on the hero;
 *   roar: once when he comes in (when he stands or walks, within 8 s) and once at half his health; never on a hit;
 *   stun: 6 blows on him within 5 s (not in his roar, his stun, nor mid-swing), 18 s apart at least;
 *   death: his own muerte in the native death slot (not the RETENER ones).
 * The roar and the stun start by writing the instance's playing words (slot, time 0, length), the way JF1's force test 3
 * showed the native player then takes them to their end. TT_VS_OLDJF2=1: off (his set without this). Log [JF2]. */
static int jf2_roars, jf2_stuns, jf2_vul_hits, jf2_blocked, jf2_hits_seen, jf2_half_done, jf2_phase = -1, jf2_kind_seen[10];
static uint32_t jf2_roar_due, jf2_roar_until, jf2_stun_until, jf2_stun_ready, jf2_hit_t[6], jf2_slot_since, jf2_last_slot = ~0u;
static uint32_t jf2_rep_s = 0xFFFFFFFFu, jf2_rep_t0, jf2_rep_t1, jf2_rep_tm;   /* (JFSTOLEN) */
static int jf2_hold, jf2_holds, jf2_pick_armed, jf2_picks, jf2_charges, jf2_foe_seen, jf2_foe_native, jf2_swap_slot = -1; static uint32_t jf2_hold_t, jf2_swap_orig, jf2_swap_lastt, jf2_end_t; static int jf2_stolen = -1, jf2_unsticks; static uint32_t jf2_own_prev_t, jf2_own_prev_s = ~0u, jf2_own_still;
static void jf2_unswap(void)   /* the slot that showed his charge gets its own clip back */
{
    if (jf2_swap_slot >= 0 && jf1_copy) MEM32(jf1_copy + MEM32(jf1_copy + 0x10u) + 4u * (uint32_t)jf2_swap_slot) = jf2_swap_orig;
    jf2_swap_slot = -1;
}
/* (JFPREARM, 2026-12-21) the 12 u jumps of the boss (SVBOSSWARP) were ours: JFVARY changed the clip of the slot in play up to
 * 150 ms into the blow, and the game took the way from the old clip's root to the new one's as a step. J39B, Lurtz in wave 3:
 * 31 of 59 changed blows jumped 5-13.5 u, 1 of 48 unchanged ones. Now the clips of slots 41 and 43 are chosen while he is in
 * neither, 300 ms after the last blow, and stay until that blow is over: the game starts them itself, from their first frame.
 * TT_VS_OLDJFPREARM=1: the change in the middle of the blow as before. Log [JFPREARM] */
static uint32_t jfpre_orig[2]; static int jfpre_set[2], jfpre_shown[2] = { -1, -1 }, jfpre_armed;
static uint32_t jfpre_free_t, jfpre_lsl = ~0u, jfpre_ltm;
static int jfpre_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDJFPREARM"); tt_dbg("[JFPREARM] %s\n", v ? "on" : "off (TT_VS_OLDJFPREARM)"); } return v; }
static void jfpre_forget(void) { jfpre_set[0] = jfpre_set[1] = 0; jfpre_shown[0] = jfpre_shown[1] = -1; jfpre_armed = 0; jfpre_free_t = 0; jfpre_lsl = ~0u; }
static void jfpre_undo(void)   /* slots 41 and 43 get their own clips back */
{
    int w;
    if (jf1_copy) for (w = 0; w < 2; w++) if (jfpre_set[w]) MEM32(jf1_copy + MEM32(jf1_copy + 0x10u) + 4u * (w ? 43u : 41u)) = jfpre_orig[w];
    jfpre_forget();
}
static int jf2_on(void) { static int on = -1; if (on < 0) on = !getenv("TT_VS_OLDJF2"); return on && jf1_on(); }
static int jf2_kind_now(uint32_t *t)
{
    uint32_t s; int k;
    if (!jf1_copy || !coop_va_ok(jf1_inst, 0x300u) || MEM32(jf1_inst + 0x208u) != jf1_copy) return -1;
    s = MEM32(jf1_inst + 0x248u); if (t) *t = MEM32(jf1_inst + 0x24Cu);
    if (jf2_swap_slot >= 0 && (int)s == jf2_swap_slot) return 3;
    for (k = 1; k <= 9; k++) if (jf1_slot[k] == (int)s) return k;
    if (jf1_death2 >= 0 && (int)s == jf1_death2) return 6;
    return 0;
}
/* 0 not his own clip, 1 telegraph, 2 impact, 3 vulnerable, 4 recovery, 5 roar, 6 stun, 7 death */
static int jf2_phase_now(uint32_t *tp)
{
    uint32_t t = 0; int k = jf2_kind_now(&t); const jf_clip_t *c;
    if (tp) *tp = t;
    if (k <= 0) return 0;
    if (k == 4) return 5;
    if (k == 5) return 6;
    if (k == 6) return 7;
    if (jf1_ck[k] < 0) return 0;
    c = &jf_clips[jf1_ck[k]];
    if ((int)t < c->warn_hi) return 1;
    if ((int)t < c->vul_lo) return 2;
    if ((int)t <= c->vul_hi) return 3;
    return 4;
}
static uint32_t jf19_last,jf19_close,jf19_due,jf19_orders,jf19_report;
static void jf19_stats(void)
{
    tt_dbg("[JF2] boss %08X within4_ms %u picks %d charges %d attack_orders %u blows %d\n",
           jf1_e,jf19_close,jf2_picks,jf2_charges,jf19_orders,jf2_foe_seen);
}
static void jf2_boss_start(uint32_t now)
{
    int k;
    if (!getenv("TT_VS_OLDJFAGGR")) {
        jf19_close=jf19_orders=0; jf19_report=jf19_last=now; jf19_due=now+800u;
        tt_dbg("[JFAGGR] boss %08X range 6 cadence %u ms\n",jf1_e,getenv("TT_VS_OLDJFAGGR2")?1150u:800u);
    }
    jf2_roars = jf2_stuns = jf2_vul_hits = jf2_blocked = jf2_hits_seen = jf2_half_done = 0; jf2_phase = -1;
    for (k = 0; k < 10; k++) jf2_kind_seen[k] = 0;
    for (k = 0; k < 6; k++) jf2_hit_t[k] = 0;
    jfpre_forget();   /* (JFPREARM: a fresh copy, its table untouched) */
    jf2_swap_slot = -1; jf2_hold = 0; jf2_stolen = -1; jf2_end_t = 0; jf2_rep_s = 0xFFFFFFFFu; jf2_unsticks = 0; jf2_pick_armed = 1; jf2_picks = jf2_charges = jf2_foe_seen = jf2_foe_native = 0; jf2_roar_due = now + 1200u; jf2_roar_until = jf2_stun_until = 0; jf2_stun_ready = now; jf2_last_slot = ~0u; jf2_slot_since = now;
}
static void jf2_boss_end(void)
{
    jf2_unswap(); jfpre_undo();
    if (jf1_copy && jf2_on() && !getenv("TT_VS_OLDJFAGGR")) jf19_stats();
    if (jf1_copy && jf2_on())
        tt_dbg("[JF2] boss %08X done: roars %d stuns %d blows in his openings %d phantom blows stopped %d blows on him %d picks %d charges %d, his blows on heroes %d (%d in native clips), held at an end %d; clips seen%s%s%s%s%s%s%s%s%s\n",
               jf1_e, jf2_roars, jf2_stuns, jf2_vul_hits, jf2_blocked, jf2_hits_seen, jf2_picks, jf2_charges, jf2_foe_seen, jf2_foe_native, jf2_unsticks,
               jf2_kind_seen[1] ? " golpe_suelo" : "", jf2_kind_seen[2] ? " barrido" : "", jf2_kind_seen[3] ? " embestida" : "",
               jf2_kind_seen[4] ? " rugido" : "", jf2_kind_seen[5] ? " aturdido" : "", jf2_kind_seen[6] ? " muerte" : "",
               jf2_kind_seen[7] ? " combo_1" : "", jf2_kind_seen[8] ? " combo_2" : "", jf2_kind_seen[9] ? " combo_3" : "");
}
/* (JF3N) the instance: +0x258 set by the game at a one-shot clip's end (it moves on no more), +0x25C the clip loops.
 * A clip we start took both from the one before: the roar looped (walking's flag), standing after a clip's end stood
 * at 35 ms (the end flag) -- two minutes sliding in the long bot runs. Standing / walking / running loop */
static uint32_t jf2_loops(uint32_t s) { return s == 0u || s == 1u || s == 2u || s == 33u || s == 34u ? 1u : 0u; }
static int jf2_loco(uint32_t s) { return s == 0u || s == 1u || s == 2u || s == 9u || s == 10u || s == 33u || s == 34u; }   /* (JFRATK3) stand / walk / run / turn */
static int jf2_play(int kind, uint32_t now)
{
    int s = jf1_slot[kind], ms;
    if (s < 0 || !(ms = jf1_slot_ms((uint32_t)s))) return 0;
    jf2_stolen = (int)MEM32(jf1_inst + 0x248u);   /* (JF3) what he was doing (standing, walking): back to it after */
    MEM32(jf1_inst + 0x248u) = (uint32_t)s; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 35; MEM32(jf1_inst + 0x254u) = (uint32_t)ms; if (!getenv("TT_VS_OLDJF3N")) { MEM32(jf1_inst + 0x258u) = 0; MEM32(jf1_inst + 0x25Cu) = 0; }
    jf2_hold = kind == 4 || kind == 5 ? kind : 0; jf2_hold_t = 0; jf2_holds = 0;
    if (kind == 4) { jf2_roar_until = now + (uint32_t)ms; jf2_roars++; }
    if (kind == 5) { jf2_stun_until = now + (uint32_t)ms; jf2_stun_ready = now + (uint32_t)ms + 18000u; jf2_stuns++; }
    return 1;
}
/* free to be made to roar / be stunned: standing, walking or running (his native idle / walk slots), not knocked */
static int jf2_free(uint32_t e)
{
    uint32_t s = MEM32(jf1_inst + 0x248u);
    if (MEM8(e + 0x466u) || (int32_t)MEM32(e + 0x2FCu) <= 0 || (MEM32(e + 0x49Cu) & 0x40u)) return 0;
    if (jf2_kind_now(NULL) != 0) return 0;
    return s == 0 || s == 1 || s == 2 || s == 33 || s == 34;
}
/* (JFIDLE, jefes30, COMMON) jefes23's Survival log: of 120 one-second looks at Lurtz in his 132 s fight, 22 in slot 74 (a stance
 * transition) and 13 in slot 110 (a tired slump), most 4.5-12 u from P1 -- and both the forced blow (SVBOSSATK) and the attack
 * order (JFAGGR) wait for jf2_free (standing / walking / turning only): a third of the fight with no blow from him ("hace unas
 * animaciones super cutres"). Now those two native slots are free for his blows, and with a hero within 14 u one is cut to
 * its end after 250 ms (the game then picks his next move). TT_VS_OLDJFIDLE=1: as before. Log [JFIDLE] */
static unsigned jfidle_cuts, jfidle_frees;
static int jfidle_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDJFIDLE"); tt_dbg("[JFIDLE] %s\n", v ? "on: slots 74 / 110 free for his blows, cut with a hero within 14 u" : "off (TT_VS_OLDJFIDLE)"); } return v; }
static int jfidle_slot(uint32_t e)
{
    uint32_t s;
    if (!jfidle_on() || !jf1_copy || e != jf1_e || !coop_va_ok(jf1_inst, 0x300u) || jf2_hold) return 0;
    if (MEM8(e + 0x466u) || (int32_t)MEM32(e + 0x2FCu) <= 0 || (MEM32(e + 0x49Cu) & 0x40u)) return 0;
    if (jf2_kind_now(NULL) != 0) return 0;
    s = MEM32(jf1_inst + 0x248u);
    return s == 74u || s == 110u;
}
int jf_boss_can_swing(uint32_t e)   /* (SVBOSSATK) not in his roar, stun or one of his own clips */
{
    if (MEM8(e + 0x466u) || (int32_t)MEM32(e + 0x2FCu) <= 0 || (MEM32(e + 0x49Cu) & 0x40u)) return 0;
    if (!jf2_on() || !jf1_copy || e != jf1_e || !coop_va_ok(jf1_inst, 0x300u)) return 1;
    if (jf2_free(e)) return 1;
    if (jfidle_slot(e)) { ++jfidle_frees; return 1; }   /* (JFIDLE) */
    return 0;
}
static void jf2_frame(uint32_t e, uint32_t now)
{
    uint32_t t; int ph, k;
    if (!jf2_on() || !jf1_copy || e != jf1_e) return;
    if (!getenv("TT_VS_OLDJFCLOCK") && coop_va_ok(jf1_inst, 0x300u)) {
        /* (JFCLOCK, jf4s) the user's run at 165 fps: the boss's clip time crawled at ~12 ms a second (roar 1914 ms never ended:
         * no blow from him, none taken in it, the wave cleared only by the 75 s fallback). When his clip runs under half the
         * world's clock for 300 ms, its time is driven from the clock (a one-shot clip stops 1 ms short of its end: the game
         * ends it; a looping one wraps) */
        static uint32_t cs = 0xFFFFFFFFu, ct0, cn0, clast, cfix; static uint32_t cinst; static int cdrive;
        uint32_t s = MEM32(jf1_inst + 0x248u), ti = MEM32(jf1_inst + 0x24Cu), len = MEM32(jf1_inst + 0x254u);
        if (cinst != jf1_inst || s != cs || ti < clast || now - cn0 > 20000u) { cinst = jf1_inst; cs = s; ct0 = ti; cn0 = now; cdrive = 0; }
        else if (len > 40u && len < 20000u && now - cn0 >= 300u) {
            uint32_t want = ct0 + (now - cn0);
            if (cdrive || ti + (now - cn0) / 2u < want) {   /* once crawling, driven till the clip changes (no jerks) */
                cdrive = 1;
                int wrap = 0;
                if (want >= len) { if (MEM32(jf1_inst + 0x25Cu)) { want %= len; ct0 = want; cn0 = now; wrap = 1; } else want = len - 1u; }
                if (wrap || want > ti) {
                    MEM32(jf1_inst + 0x24Cu) = want; MEM32(jf1_inst + 0x250u) = want + 35u; ti = want;
                    if (jf1_log() && (cfix++ % 200u) == 0u) tt_dbg("[JFCLOCK] t %u boss %08X slot %u driven to %u of %u ms (fix %u)\n", now, e, s, want, len, cfix);
                }
            }
        }
        clast = ti;
    }
    {   /* his roar and his stun go to their end: a blow's reaction (or a new pick) taking him out of one before its end puts him
         * back where it was (its own time, not the clock: at a low frame rate the clip runs slower than the clock) */
        if (jf2_hold && jf1_slot[jf2_hold] >= 0) {
            uint32_t hs = (uint32_t)jf1_slot[jf2_hold], ms = (uint32_t)jf1_slot_ms(hs); int k0;
            if (MEM32(jf1_inst + 0x248u) == hs) { jf2_hold_t = MEM32(jf1_inst + 0x24Cu); if (jf2_hold_t + 80u >= ms) jf2_hold = 0; }
            else if (!getenv("TT_VS_OLDJFRATK") && (k0 = jf2_kind_now(NULL), k0 == 1 || k0 == 2 || k0 == 3 || k0 >= 7
                     || (jf2_hold == 4 && MEM32(jf1_inst + 0x248u) >= 100u && !getenv("TT_VS_OLDJFRATK2"))
                     || (jf2_hold == 4 && !jf2_loco(MEM32(jf1_inst + 0x248u)) && !getenv("TT_VS_OLDJFRATK3")))) {   /* (JFRATK3, jf4o) any
                * slot but standing / walking / running / turning taking his roar: let it play. Human run of jefes7 (CQ Amon Hen):
                * slot 74 at 70 ms, then the blow reaction 20 at 1700 ms took Lurtz's roar, both put back; at its end JF3 left him
                * standing (20 is no move) and the game's AI waited for the end of reaction 20: 40 s in slot 0 with P1 at 4.5 u
                * hitting, 0 blows either way. (JFRATK2, jf4c) a blow's
                * reaction / fall (slots 104, 106, 172) taking his roar: the same 50-160 s standing after it in the bot runs (2 of 4 at
                * 172, 104 and 106 each once), never after walk / run / turn slots (1, 2, 9, 10, 34: 0 of 31). The stun keeps them */
                /* (JFRATK, jf3z) one of his own blows (ground blow, sweep, charge, combo: the game's AI chose it) took his roar /
                 * stun: let it play. Put back, the roar ran to its end and JF3 left him standing (slot 0), while the AI waited for
                 * the end of the blow it had started: 90-396 s standing, never hit, in every bot run where slot 41/43 took the
                 * roar (L5/L6 x2, L8: the first boss of wave 3 stood 4 min, then fell through the floor, lost unhurt).
                 * TT_VS_OLDJFRATK=1: as before */
                if (jf1_log()) tt_dbg("[JFRATK] t %u boss %08X: his own blow (slot %u, kind %d) took his %s at %u ms: let it\n", now, e,
                    MEM32(jf1_inst + 0x248u), k0, jf2_hold == 4 ? "roar" : "stun", jf2_hold_t);
                jf2_hold = 0; jf2_stolen = -1;
            }
            else if (jf2_hold_t + 80u < ms && (int32_t)MEM32(e + 0x2FCu) > 0 && !(MEM32(e + 0x49Cu) & 0x40u) && jf2_holds < 40) {
                if (jf1_log()) tt_dbg("[JF2] t %u boss %08X back in his %s at %u ms (slot %u had taken it)\n", now, e, jf2_hold == 4 ? "roar" : "stun", jf2_hold_t, MEM32(jf1_inst + 0x248u));
                jf2_stolen = (int)MEM32(jf1_inst + 0x248u);
                MEM32(jf1_inst + 0x248u) = hs; MEM32(jf1_inst + 0x24Cu) = jf2_hold_t; MEM32(jf1_inst + 0x250u) = jf2_hold_t + 35u; MEM32(jf1_inst + 0x254u) = ms; if (!getenv("TT_VS_OLDJF3N")) { MEM32(jf1_inst + 0x258u) = 0; MEM32(jf1_inst + 0x25Cu) = 0; }
                jf2_holds++;
            } else jf2_hold = 0;
        }
    }
    {   /* choose: one blow in three (ground blow or sweep) becomes his charge. In the slot the game picked (the game waits
         * for that slot's end; a clip in another slot left him standing after it): that slot shows the charge until it ends */
        uint32_t sl = MEM32(jf1_inst + 0x248u), tb = MEM32(jf1_copy + 0x10u), tm = MEM32(jf1_inst + 0x24Cu);
        if (jf2_swap_slot >= 0 && (sl != (uint32_t)jf2_swap_slot || tm + 40u < jf2_swap_lastt)) jf2_unswap();
        if (jf2_swap_slot >= 0) jf2_swap_lastt = tm;
        if (jf1_slot[3] < 0 || ((jf1_slot[1] < 0 || sl != (uint32_t)jf1_slot[1]) && (jf1_slot[2] < 0 || sl != (uint32_t)jf1_slot[2]))) jf2_pick_armed = 1;
        else if (jf2_pick_armed && jf2_swap_slot < 0 && tm < 150u) {
            jf2_pick_armed = 0;
            if (++jf2_picks % (getenv("TT_VS_OLDJFAGGR")?3:2) == 0 && !getenv("TT_VS_OLDJF2PICK")) {
                uint32_t cms = (uint32_t)jf1_slot_ms((uint32_t)jf1_slot[3]);
                if (cms) {
                    jf2_swap_slot = (int)sl; jf2_swap_orig = MEM32(jf1_copy + tb + 4u * sl); jf2_swap_lastt = tm;
                    MEM32(jf1_copy + tb + 4u * sl) = MEM32(jf1_copy + tb + 4u * (uint32_t)jf1_slot[3]);
                    MEM32(jf1_inst + 0x254u) = cms;
                    jf2_charges++;
                    if (jf1_log()) tt_dbg("[JF2] t %u boss %08X: this blow (slot %u) is a charge (%u ms)\n", now, e, sl, cms);
                }
            }
        }
    }
    if (jf1_slot[3] < 0 && jf1_copy && !getenv("TT_VS_OLDJFVARY")) {
        /* (JFVARY, jefes24) his own blows, more of them: jefes23 (a playtest, Amon Hen) Lurtz swung slots 43 and 41 only (37 and
         * 14 times) -- "que se curre mas las animaciones ... y que sean mas variados". Two of three blows he starts in 41 / 43 play
         * another of his native attacks (42, 45, 69, 43, 41 in turn: their own clips, hit windows and all) in that slot until it
         * ends (the charge swap's way: put back when the slot changes). TT_VS_OLDJFVARY=1: off. Log [JFVARY] */
        /* (JFVARY2, jefes27) the pool by his clips (notes of each clip: Lurtz 41 combo of 4 cuts, 42 an instant cut connecting at 0 ms,
         * 43 fierce double blow (9/10), 45 quick double cut, 69 fierce diagonal (9/10)): 42 out (0.43 s, hit at its first frame:
         * the "animaciones de ataque super cutres" of the playtests), the two fierce ones twice. TT_VS_OLDJFVARY2=1: the old pool */
        static int armed = 1; static unsigned turn, nv; static const int pool0[5] = { 42, 45, 69, 43, 41 };
        static const int pool2[6] = { 69, 45, 43, 69, 41, 43 }; static int v2 = -1;
        if (v2 < 0) { v2 = getenv("TT_VS_OLDJFVARY2") ? 0 : 1; tt_dbg("[JFVARY2] pool %s\n", v2 ? "69 45 43 69 41 43 (no 42)" : "old 42 45 69 43 41"); }
        const int *pool = v2 ? pool2 : pool0; unsigned pn = v2 ? 6u : 5u;
        uint32_t sl = MEM32(jf1_inst + 0x248u), tb = MEM32(jf1_copy + 0x10u), tm = MEM32(jf1_inst + 0x24Cu), nsl = MEM16(jf1_copy + 6u);
        /* (JFVARYBODY, J36 2026-12-21) the pool above is Lurtz's (by his clips), but every boss body took it: the Westfold
         * captain (UrukHaiMelee_Moe, body urukhai) had 2 of 3 of his 41/43 blows turned into his slot 69 = "Bloqueo o impacto en
         * guardia" (a parry, A2 UrukHaiMeleeObj) and 45 -- bots J36 sv_ge_wf: 0 blows on the hero in waves 3 and 6 (46 s within 4 u,
         * 72 attack orders, the wave stalled 190 s), sv_ar_wf 1 blow in three boss waves; as a plain orc in wave 1 the same actor
         * hit P1 six times. Now the urukhai body plays his own attacks (A2: 113 descending blow, 91 side step and cut, 43, 41) and,
         * any body, a pool clip with no native hit window (+0x30 count < 2: a parry, a taunt) is never put in. TT_VS_OLDJFVARYBODY=1:
         * Lurtz's pool for every body as before. Log [JFVARYBODY] */
        static const int poolu[6] = { 113, 91, 43, 113, 41, 91 }; static int vb = -1; static uint32_t vb_e;
        if (vb < 0) { vb = !getenv("TT_VS_OLDJFVARYBODY"); tt_dbg("[JFVARYBODY] %s\n", vb ? "on: urukhai 113 91 43 41, clips with a hit window only" : "off (TT_VS_OLDJFVARYBODY)"); }
        if (vb && v2 && jf1_body >= 0 && !strcmp(jf_bodies[jf1_body].body, "urukhai")) { pool = poolu; pn = 6u; }
        if (vb && vb_e != e) {
            char ls[160]; int m = 0; unsigned q2;
            vb_e = e;
            for (q2 = 0; q2 < pn; q2++) { uint32_t c2 = (uint32_t)pool[q2], o2 = c2 < nsl ? MEM32(jf1_copy + tb + 4u * c2) : 0;
                m += snprintf(ls + m, sizeof ls - (size_t)m, " %u:%dms/%u", c2, jf1_slot_ms(c2), o2 ? MEM32(jf1_copy + o2 + 0x30u) : 0u); }
            tt_dbg("[JFVARYBODY] boss %08X body %s pool (slot:ms/hit-window words)%s\n", e, jf1_body >= 0 ? jf_bodies[jf1_body].body : "?", ls);
        }
        if (jfpre_on()) {   /* (JFPREARM) */
            int in = sl == 41u || sl == 43u, w;
            if (in) {
                jfpre_free_t = 0;
                if (sl != jfpre_lsl || tm + 40u < jfpre_ltm) {   /* a blow begins: what it plays (the log only) */
                    w = sl == 43u; jfpre_armed = 0; ++nv;
                    if (nv <= 40u || nv % 50u == 0 || jf1_log()) tt_dbg("[JFPREARM] t %u boss %08X: his blow in slot %u plays his slot %d (%u ms, table %d; at %u; n %u)\n", now, e, sl,
                        jfpre_set[w] ? jfpre_shown[w] : (int)sl, MEM32(jf1_inst + 0x254u), jf1_slot_ms(sl), tm, nv);
                }
            } else if (!jfpre_armed && !jf2_hold) {
                if (!jfpre_free_t) jfpre_free_t = now | 1u;
                if (now - jfpre_free_t >= 300u) {
                    jfpre_undo(); jfpre_armed = 1;
                    if (++turn % 3u != 0u) {
                        uint32_t off[2] = { 0, 0 };
                        for (w = 0; w < 2; w++) {
                            uint32_t own = w ? 43u : 41u; int q;
                            if (own >= nsl || !MEM32(jf1_copy + tb + 4u * own)) continue;
                            for (q = 0; q < (int)pn && !off[w]; q++) {
                                int c = pool[((v2 ? turn / 3u * 2u + turn % 3u - 1u : turn / 3u) + (unsigned)q) % pn]; uint32_t o;
                                if ((uint32_t)c == own || (uint32_t)c >= nsl || !(o = MEM32(jf1_copy + tb + 4u * (uint32_t)c)) || jf1_slot_ms((uint32_t)c) < 400) continue;
                                if (vb && (MEM32(jf1_copy + o + 0x30u) < 2u || MEM32(jf1_copy + o + 0x30u) >= 64u)) continue;   /* (JFVARYBODY) */
                                off[w] = o; jfpre_shown[w] = c;
                            }
                        }
                        for (w = 0; w < 2; w++) if (off[w]) {   /* (both read before either is written: 41 and 43 are in the pool) */
                            uint32_t at = jf1_copy + tb + 4u * (w ? 43u : 41u);
                            jfpre_orig[w] = MEM32(at); MEM32(at) = off[w]; jfpre_set[w] = 1;
                        }
                    }
                }
            }
            jfpre_lsl = sl; jfpre_ltm = tm;
        }
        else if (sl != 41u && sl != 43u) armed = 1;
        else if (armed && jf2_swap_slot < 0 && tm < 150u && !jf2_hold) {
            armed = 0;
            if (++turn % 3u != 0u) {
                int q, s = -1;
                for (q = 0; q < (int)pn && s < 0; q++) { int c = pool[((v2 ? turn / 3u * 2u + turn % 3u - 1u : turn / 3u) + (unsigned)q) % pn];
                    if ((uint32_t)c != sl && (uint32_t)c < nsl && MEM32(jf1_copy + tb + 4u * (uint32_t)c) && jf1_slot_ms((uint32_t)c) >= 400
                        && (!vb || (MEM32(jf1_copy + MEM32(jf1_copy + tb + 4u * (uint32_t)c) + 0x30u) >= 2u
                                    && MEM32(jf1_copy + MEM32(jf1_copy + tb + 4u * (uint32_t)c) + 0x30u) < 64u))) s = c; }   /* (JFVARYBODY) */
                if (s >= 0) {
                    jf2_swap_slot = (int)sl; jf2_swap_orig = MEM32(jf1_copy + tb + 4u * sl); jf2_swap_lastt = tm;
                    MEM32(jf1_copy + tb + 4u * sl) = MEM32(jf1_copy + tb + 4u * (uint32_t)s);
                    MEM32(jf1_inst + 0x254u) = (uint32_t)jf1_slot_ms((uint32_t)s);
                    ++nv;
                    if (nv <= 40u || nv % 50u == 0 || jf1_log()) tt_dbg("[JFVARY] t %u boss %08X: his blow in slot %u plays his slot %d (%d ms; n %u)\n", now, e, sl, s, jf1_slot_ms((uint32_t)s), nv);
                }
            }
        }
    }
    {   /* (JF3) one of his own clips held at its end: the game's AI was waiting for the move our roar / stun took the place of
         * (Lurtz stood 40 s in his roar's last pose in Conquest). 400 ms at the end: that move from its start, else standing */
        uint32_t sl = MEM32(jf1_inst + 0x248u), tm = MEM32(jf1_inst + 0x24Cu), cm = MEM32(jf1_inst + 0x254u);
        int kk = jf2_kind_now(NULL), wrap = 0, still = 0;
        /* his roar / stun looping (the game played it again: the time went back) or not moving on for 1.5 s (out of the
         * animated range): over, as at its end */
        if ((kk == 4 || kk == 5) && sl == jf2_own_prev_s) {
            wrap = tm + 300u < jf2_own_prev_t;
            if (tm == jf2_own_prev_t) { if (!jf2_own_still) jf2_own_still = now; still = now - jf2_own_still >= 1500u; } else jf2_own_still = 0;
        } else jf2_own_still = 0;
        jf2_own_prev_s = sl; jf2_own_prev_t = tm;
        if (wrap || still) jf2_end_t = now - 400u;
        if (kk > 0 && kk != 6 && cm && (tm + 40u >= cm || wrap || still) && (int32_t)MEM32(e + 0x2FCu) > 0) {
            if (!jf2_end_t) jf2_end_t = now;
            else if (now - jf2_end_t >= 400u && !getenv("TT_VS_OLDJF3STUCK")) {
                if ((wrap || still) && jf1_log()) tt_dbg("[JF2] t %u boss %08X: his %s %s\n", now, e, kk == 4 ? "roar" : "stun", wrap ? "played again" : "not moving on");
                if (wrap || still) jf2_hold = 0;
                uint32_t tb = MEM32(jf1_copy + 0x10u), to = jf2_stolen >= 0 ? (uint32_t)jf2_stolen : 0u; int tms;
                if (to == sl || to >= (uint32_t)MEM16(jf1_copy + 6u) || !MEM32(jf1_copy + tb + 4u * to) || jf2_kind_now(NULL) < 0) to = 0;
                /* (JF3K) only back to standing / walking / running: a blow's reaction that had taken his roar (slot 172 in the
                 * long bot run) played again from its start stood still at 35 ms for two minutes, sliding, never hit */
                if (to != 0u && to != 1u && to != 2u && to != 33u && to != 34u && !getenv("TT_VS_OLDJF3K")) {
                    /* (JFSTOLEN, jf4o) a blow reaction had taken it: standing left the game's AI waiting for that reaction's end
                     * (40 s, jefes7). With JF3N (end/loop flags cleared) it is played again from its start, one-shot; the
                     * frozen-at-35-ms case of JF3K came from the old end flag. Not moving on in 1.2 s: standing (below) */
                    if (getenv("TT_VS_OLDJFSTOLEN") || getenv("TT_VS_OLDJF3N")) to = 0;
                    else { jf2_rep_s = to; jf2_rep_t0 = now; jf2_rep_tm = 0xFFFFFFFFu; }
                }
                tms = jf1_slot_ms(to);
                if (tms > 0) {
                    MEM32(jf1_inst + 0x248u) = to; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 35; MEM32(jf1_inst + 0x254u) = (uint32_t)tms; if (!getenv("TT_VS_OLDJF3N")) { MEM32(jf1_inst + 0x258u) = 0; MEM32(jf1_inst + 0x25Cu) = jf2_loops(to); }
                    jf2_unsticks++;
                    if (jf1_log()) tt_dbg("[JF2] t %u boss %08X held at the end of slot %u (%u of %u ms): slot %u from its start (%d ms)\n", now, e, sl, tm, cm, to, tms);
                }
                jf2_stolen = -1; jf2_end_t = 0;
            }
        } else jf2_end_t = 0;
    }
    if (jf2_rep_s != 0xFFFFFFFFu) {   /* (JFSTOLEN) the stolen move played again: moving on, else standing */
        uint32_t sl = MEM32(jf1_inst + 0x248u), tm = MEM32(jf1_inst + 0x24Cu); int tms;
        if (sl != jf2_rep_s || now - jf2_rep_t0 >= 6000u) jf2_rep_s = 0xFFFFFFFFu;   /* over (the game moved on) */
        else if (tm != jf2_rep_tm) { jf2_rep_tm = tm; jf2_rep_t1 = now; }
        else if (now - jf2_rep_t1 >= 1200u && (tms = jf1_slot_ms(0u)) > 0) {
            if (jf1_log()) tt_dbg("[JFSTOLEN] t %u boss %08X slot %u not moving on at %u ms: standing\n", now, e, sl, tm);
            MEM32(jf1_inst + 0x248u) = 0u; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 35; MEM32(jf1_inst + 0x254u) = (uint32_t)tms; MEM32(jf1_inst + 0x258u) = 0; MEM32(jf1_inst + 0x25Cu) = 1;
            jf2_rep_s = 0xFFFFFFFFu; jf2_unsticks++;
        }
    }
    if (!getenv("TT_VS_OLDJF3K") && (int32_t)MEM32(e + 0x2FCu) > 0 && !MEM8(e + 0x466u)) {   /* (JF3K) any clip not moving on for 2 s
         * while he slides more than 1.5 u (a pause stops both): standing, from its start */
        static uint32_t fz_s = 0xFFFFFFFFu, fz_t, fz_since; static float fz_x, fz_y;
        uint32_t sl = MEM32(jf1_inst + 0x248u), tm = MEM32(jf1_inst + 0x24Cu); int tms;
        if (sl != fz_s || tm != fz_t) { fz_s = sl; fz_t = tm; fz_since = now; fz_x = MEMF(e + 0xF0); fz_y = MEMF(e + 0xF4); }
        else if (now - fz_since >= 2000u) {
            float dx = MEMF(e + 0xF0) - fz_x, dy = MEMF(e + 0xF4) - fz_y;
            if (dx * dx + dy * dy > 2.25f && (sl != 0u || (!getenv("TT_VS_OLDJF3N") && MEM32(jf1_inst + 0x258u))) && (tms = jf1_slot_ms(0u)) > 0) {
                if (jf1_log()) tt_dbg("[JF3K] t %u boss %08X slot %u stuck at %u ms for %u ms, slid %.1f u: standing\n", now, e, sl, tm, now - fz_since, sqrtf(dx * dx + dy * dy));
                MEM32(jf1_inst + 0x248u) = 0u; MEM32(jf1_inst + 0x24Cu) = 0; MEM32(jf1_inst + 0x250u) = 35; MEM32(jf1_inst + 0x254u) = (uint32_t)tms; if (!getenv("TT_VS_OLDJF3N")) { MEM32(jf1_inst + 0x258u) = 0; MEM32(jf1_inst + 0x25Cu) = 1; }
                jf2_hold = 0; jf2_stolen = -1; jf2_end_t = 0; jf2_unsticks++;
            }
            fz_s = 0xFFFFFFFFu;
        }
    }
    if (jf1_log()) {   /* (JF3) is he animated: slot, its time, how far from P1, on screen */
        static uint32_t wl; uint32_t p1 = coop_first_char;
        if (now - wl >= 1000u && coop_va_ok(p1, 0x400u)) {
            float dx = MEMF(e + 0xF0) - MEMF(p1 + 0xF0), dy = MEMF(e + 0xF4) - MEMF(p1 + 0xF4), pv[3];
            pv[0] = MEMF(e + 0xF0); pv[1] = MEMF(e + 0xF4); pv[2] = MEMF(e + 0xF8);
            wl = now;
            tt_dbg("[JF2] watch t %u boss %08X slot %u at %u of %u ms, %.1f u from P1, on screen %d, state %u\n", now, e, MEM32(jf1_inst + 0x248u),
                   MEM32(jf1_inst + 0x24Cu), MEM32(jf1_inst + 0x254u), sqrtf(dx * dx + dy * dy), sv26_seen(pv), MEM32(e + 0x3E0u));
            if (getenv("TT_VS_JF3DUMP")) {   /* (JF3K) the instance around the clip words: what stops a clip from moving on */
                char b[900]; int q = 0; uint32_t o;
                for (o = 0x200u; o < 0x2A0u; o += 4u) q += snprintf(b + q, sizeof b - q, " %X:%X", o, MEM32(jf1_inst + o));
                tt_dbg("[JF3D] inst %08X%s\n", jf1_inst, b);
            }
        }
    }
    if (!getenv("TT_VS_OLDJFAGGR") && coop_va_ok(jf1_inst,0x300u) && vs_state==0) {
        uint32_t h=0,c=MEM32(e+0x494u),dt=now-jf19_last;
        float best=36.01f; int w;
        jf19_last=now;
        for (w=0;w<2;++w) {
            uint32_t a=w?coop_p2:coop_first_char; float x,y,d;
            if ((w && (!sv_on() || sv_solo())) || !coop_va_ok(a,0x500u) || a==e ||
                coop_down[w] || (int32_t)MEM32(a+0x2FC)<=0 ||
                fabsf(MEMF(a+0xF8)-MEMF(e+0xF8))>2.8f) continue;
            x=MEMF(a+0xF0)-MEMF(e+0xF0); y=MEMF(a+0xF4)-MEMF(e+0xF4); d=x*x+y*y;
            if (d<best) { best=d; h=a; }
        }
        if (best<16 && dt<500u) jf19_close+=dt;
        if (now-jf19_report>=5000u) { jf19_stats(); jf19_report=now; }
        if (h && (int32_t)(now-jf19_due)>=0 && !jf2_hold && (jf2_free(e) || jfidle_slot(e)) &&   /* (JFIDLE) */
           
            coop_va_ok(c,0x240u) && MEM32(c+4u)==e && !(MEM32(c)&0x68000u) &&
            !MEM32(c+0x108u) && vs_ray(MEMF(e+0xF0),MEMF(e+0xF4),MEMF(e+0xF8)+1.5f,
                MEMF(h+0xF0),MEMF(h+0xF4),MEMF(h+0xF8)+1.5f)>=0.95f) {
            uint32_t in=0x14u;
            MEM32(c+0x98u)=MEM32(c+0xA0u)=h;
            tt_gcall(0x55C70u,c+0x20u,1,&in);
            ++jf19_orders; jf19_due=now+(getenv("TT_VS_OLDJFAGGR2")?1150u:800u);   /* (JFAGGR2, jefes24) every 0.8 s, was 1.15 */
        }
    }
    ph = jf2_phase_now(&t); k = jf2_kind_now(NULL);
    if (k > 0) jf2_kind_seen[k] = 1;
    if (MEM32(jf1_inst + 0x248u) != jf2_last_slot) { jf2_last_slot = MEM32(jf1_inst + 0x248u); jf2_slot_since = now; }
    if (jfidle_slot(e) && now - jf2_slot_since >= 250u) {   /* (JFIDLE) a hero near: his slump / stance change cut to its end */
        uint32_t len = MEM32(jf1_inst + 0x254u), ti = MEM32(jf1_inst + 0x24Cu); float best = 196.0f; int w;
        for (w = 0; w < 2; ++w) { uint32_t a = w ? coop_p2 : coop_first_char; float x, y;
            if ((w && (!sv_on() || sv_solo())) || !coop_va_ok(a, 0x500u) || a == e || coop_down[w] || (int32_t)MEM32(a + 0x2FCu) <= 0
                || fabsf(MEMF(a + 0xF8u) - MEMF(e + 0xF8u)) > 3.0f) continue;
            x = MEMF(a + 0xF0u) - MEMF(e + 0xF0u); y = MEMF(a + 0xF4u) - MEMF(e + 0xF4u); if (x * x + y * y < best) best = x * x + y * y; }
        if (best < 196.0f && len > 120u && len < 20000u && ti + 80u < len) {
            MEM32(jf1_inst + 0x24Cu) = len - 40u; MEM32(jf1_inst + 0x250u) = len - 5u; MEM32(jf1_inst + 0x25Cu) = 0; ++jfidle_cuts;
            if (jfidle_cuts <= 30u || jfidle_cuts % 25u == 0 || jf1_log())
                tt_dbg("[JFIDLE] t %u boss %08X slot %u cut at %u of %u ms, hero %.1f u (cuts %u, blows let %u)\n", now, e,
                    MEM32(jf1_inst + 0x248u), ti, len, sqrtf(best), jfidle_cuts, jfidle_frees);
        }
    }
    if (ph != jf2_phase && jf1_log()) {
        static const char *pn[8] = { "native", "telegraph", "impact", "vulnerable", "recovery", "roar", "stun", "death" };
        tt_dbg("[JF2] t %u boss %08X slot %u at %u ms: %s\n", now, e, MEM32(jf1_inst + 0x248u), t, pn[ph]);
    }
    if (ph != jf2_phase && !jf_cq_mode && !getenv("TT_VS_OLDJFTELL") && coop_va_ok(coop_first_char, 0x400u)) {
        /* (JFTELL, jefes25, COMMON) Survival: his big blows told on the screen (the playtests: "muchos golpes tuyos no le encajan",
         * the fight long): his telegraph (ground blow, sweep, charge: the manifest's aviso) and the opening after it (vulnerable,
         * x1.5) each a short line while P1 is within 12 u, one every 4 s at most. Conquest has its own (cq19_threat).
         * TT_VS_OLDJFTELL=1: off. Log [JFTELL] (first 30) */
        static uint32_t tl; static unsigned tn; float dx = MEMF(e + 0xF0) - MEMF(coop_first_char + 0xF0), dy = MEMF(e + 0xF4) - MEMF(coop_first_char + 0xF4);
        if ((ph == 1 || ph == 3) && dx * dx + dy * dy < 144.0f && now - tl >= 4000u) {
            const char *en, *es;
            if (ph == 3) { en = "NOW! HE IS OPEN"; es = "AHORA! ESTA ABIERTO"; vs_big_next = 0xFF40FF80u; }
            else { vs_big_next = 0xFF4040FFu;
                if (k == 3) { en = "CHARGE! DODGE"; es = "CARGA! ESQUIVA"; }
                else if (k == 2) { en = "SWEEP! STEP BACK"; es = "BARRIDO! ATRAS"; }
                else { en = "HEAVY BLOW! MOVE"; es = "GOLPE FUERTE! APARTATE"; } }
            vs_say_big(tt_mode_text(en, es), 900u); tl = now;
            if (tn++ < 30u) tt_dbg("[JFTELL] t %u boss %08X kind %d phase %d at %.1f u: %s\n", now, e, k, ph, sqrtf(dx * dx + dy * dy), es);
        }
    }
    jf2_phase = ph;
    {   /* (testing, TT_VS_JF2TESTHITS = ms) a 40-point blow on him by the game's own damage call every so often, while above 30 % */
        static int every = -1; static uint32_t last;
        if (every < 0) every = getenv("TT_VS_JF2TESTHITS") ? atoi(getenv("TT_VS_JF2TESTHITS")) : 0;
        if (every > 0 && now - last >= (uint32_t)every && ((int32_t)MEM32(e + 0x2FCu) * 10 > jf_hp_max(e) * 3 || getenv("TT_VS_JF2TESTKILL"))) {
            uint32_t args[2]; int32_t h0 = (int32_t)MEM32(e + 0x2FCu);
            last = now; args[0] = 40; args[1] = 0; tt_gcall(0x00084220u, e, 2, args);
            tt_dbg("[JF2] test blow: health %d -> %d (phase %d)\n", h0, (int32_t)MEM32(e + 0x2FCu), jf2_phase_now(NULL));
        }
    }
    if (!jf2_half_done && jf_hp_max(e) > 0 && (int32_t)MEM32(e + 0x2FCu) * 2 <= jf_hp_max(e)) { jf2_half_done = 1; jf2_roar_due = jf2_roar_until && now < jf2_roar_until + 5000u ? jf2_roar_until + 5000u : now; }   /* (JF3) 5 s at least after his last roar */
    if (jf2_roar_due && (int32_t)(now - jf2_roar_due) >= 0) {
        if (now - jf2_roar_due > 8000u) jf2_roar_due = 0;
        else if (jf2_free(e) && now - jf2_slot_since >= 200u && jf2_play(4, now)) {
            jf2_roar_due = 0;
            if (jf1_log()) tt_dbg("[JF2] t %u boss %08X roars (%s)\n", now, e, jf2_half_done ? "half his health" : "coming in");
        }
    }
}
/* a blow on the boss (the damage call, SVBO2's hook): counted for the stun; its factor (1.5 in an opening) */
static float jf2_boss_hit(uint32_t v, int32_t d, int count)
{
    uint32_t now = coop_now(); int ph, k, n = 0; const char *s;
    if (!jf2_on() || !jf1_copy || v != jf1_e || d <= 0) return 1.0f;
    ph = jf2_phase_now(NULL);
    if (count && jf2_hit_t[0] && now - jf2_hit_t[0] < 150u) count = 0;   /* (one blow's extras -- the blade, MIRUVOR -- come as more calls: one blow) */
    if (count) {
        jf2_hits_seen++;
        for (k = 5; k > 0; k--) jf2_hit_t[k] = jf2_hit_t[k - 1];
        jf2_hit_t[0] = now;
        for (k = 0; k < 6; k++) if (jf2_hit_t[k] && now - jf2_hit_t[k] <= 5000u) n++;
        {   static int need = -1; if (need < 0) { const char *q = getenv("TT_VS_JF2STUNHITS"); need = q && atoi(q) > 0 && atoi(q) <= 6 ? atoi(q) : getenv("TT_VS_OLDJFGUARDBREAK") ? 6 : 5; }   /* (JFGUARDBREAK) 5 blows, blocked ones too (svcl_apply) */
            if (jf1_log()) tt_dbg("[JF2] t %u blow %d on boss %08X in phase %d (%d of %d in 5 s)\n", now, d, v, ph, n, need);
            if (n >= need) n = 6; }
        if (n >= 6 && !jf2_hold && ph != 5 && ph != 6 && ph != 2 && ph != 7 && (int32_t)(now - jf2_stun_ready) >= 0 && !MEM8(v + 0x466u) && jf2_play(5, now)) {
            for (k = 0; k < 6; k++) jf2_hit_t[k] = 0;
            ph = 6;
            if (jf1_log()) tt_dbg("[JF2] t %u boss %08X stunned (blows in 5 s)\n", now, v);
        }
    }
    if (ph == 3 || ph == 6 || jf2_hold == 5) {
        if (count) jf2_vul_hits++;
        s = getenv("TT_VS_JF2VUL");
        return (s ? atoi(s) : 150) / 100.0f;
    }
    return 1.0f;
}
static int jf2_gb_stat(int which) { return which ? jf2_hits_seen : jf2_stuns; }   /* (JFGUARDBREAK) for versus_sv_bo2.inc */
/* (JFCOUNTER, 2026-12-21) after his guard, his blow back: the next attack order (JFAGGR, one every 0.8 s) comes 0.2 s after a
 * blocked blow. Taken from the Versus CPU (twotowers_manual.c, vs_cpu: "after either it goes straight back at him (the
 * counter)" -- a playtest there: guarding a third of the match and never hitting back was the easy CPU). J36 bots: Lurtz on
 * Amon Hen blocked 14 of 15 blows, the Westfold captain 72 attack orders in 46 s near the hero and no blow. Same clock as
 * jf2_frame (jf19_last, his last frame). TT_VS_OLDJFCOUNTER=1: as before. Log [JFCOUNTER] */
static unsigned jfcounter_n;
static void jf2_counter(void)
{
    if (getenv("TT_VS_OLDJFCOUNTER") || getenv("TT_VS_OLDJFAGGR") || !jf2_on() || !jf1_copy || jf2_hold) return;
    if ((int32_t)(jf19_due - (jf19_last + 200u)) <= 0) return;   /* (already due sooner) */
    jf19_due = jf19_last + 200u; ++jfcounter_n;
    if (jfcounter_n <= 20u || jfcounter_n % 25u == 0 || jf1_log()) tt_dbg("[JFCOUNTER] boss %08X: blow blocked, his attack order in 0.2 s (n %u)\n", jf1_e, jfcounter_n);
}
/* his blow on a hero: nothing in his roar, stun or death, nor out of his attack's hit window */
static int jf2_foe_blow(uint32_t be, int d)
{
    uint32_t t; int k;
    if (!jf2_on() || !jf1_copy || be != jf1_e || d <= 0) return d;
    jf2_foe_seen++;
    k = jf2_kind_now(&t);
    if (k <= 0) { jf2_foe_native++; return d; }
    if (k == 4 || k == 5 || k == 6 || (jf1_w0[k] >= 0 && ((int)t < jf1_w0[k] - 150 || (int)t > jf1_w1[k] + 150))) {
        jf2_blocked++;
        if (jf1_log()) tt_dbg("[JF2] boss %08X blow %d on a hero stopped: kind %d at %u ms (window %d-%d)\n", be, d, k, t, jf1_w0[k], jf1_w1[k]);
        return 0;
    }
    return d;
}

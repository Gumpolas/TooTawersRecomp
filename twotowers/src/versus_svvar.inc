/* (SVVAR) Native survival variants. All changes are opt-in. The placement
 * quotas were measured in every retail BFA/BFL/BFG/BFI for the SV arenas. */
static int svvar_switch(const char *key)
{
    const char *v = getenv(key);
    if (!v) return !strcmp(key,"TT_VS_SVMIX") || !strcmp(key,"TT_VS_SVDONOR") || !strcmp(key,"TT_VS_SVVARWAKE");   /* on unless =0 */
    return atoi(v) == 1;
}
static int svvar_on(void)
{
    return (svvar_switch("TT_VS_SVMIX") || svvar_switch("TT_VS_SVDONOR"))
        && !svvar_switch("TT_VS_OLDSVVAR") && sv_on();
}
static int svvar_dump_on(void)
{
    return svvar_switch("TT_SVVAR_DUMP") && tt_vs_on() && tt_vs_survival();
}

enum { SVVAR_NONE, SVVAR_URUK, SVVAR_SCOUT, SVVAR_ORC, SVVAR_LESSER,
       SVVAR_SHIELD, SVVAR_ARCHER, SVVAR_BERSERK, SVVAR_CAPTAIN,
       SVVAR_BOMBER, SVVAR_BOSS, SVVAR_DONOR_ORC,
       SVVAR_TROLL, SVVAR_TROLLBOSS, SVVAR_WARG, SVVAR_WRAITH, SVVAR_ORCARCHER, SVVAR_NMODEL };   /* (SV50) */
static int sv50_keep(uint32_t rec);   /* versus_sv50.inc */
static const char *const svvar_model_name[SVVAR_NMODEL] = {
    "other", "uruk-melee", "uruk-scout", "orc-melee", "lesser-orc", "shield-orc",
    "archer", "berserker", "captain", "bomber", "boss", "orc-donor-fangorn",
    "troll", "troll-boss", "warg", "wraith", "orc-archer"
};
/* Each record's +44/+48/+4C are mesh, animation set and texture keys. The caps
 * budget 8 distinct native templates per arena (Lurtz is handled separately).
 * Explosive bombers, trolls and named bosses retain the old handling. */
typedef struct { uint32_t level, mesh; unsigned char kind, max; } SvvarTemplate;
static const SvvarTemplate svvar_templates[] = {
    {3, 0xBDB16636u, SVVAR_LESSER, 5}, {3, 0x9A30ADE0u, SVVAR_SHIELD, 3},
    {4, 0x46CFE37Eu, SVVAR_DONOR_ORC, 1}, /* experimental donor archive, checked below */
    {4, 0x22E68E48u, SVVAR_SCOUT, 6}, {4, 0x563DAB38u, SVVAR_ARCHER, 2},
    {5, 0x46CFE37Eu, SVVAR_ORC, 2}, {5, 0xBDB16636u, SVVAR_LESSER, 2},
    {5, 0xF4DF9268u, SVVAR_SHIELD, 2}, {5, 0x0FEDC9FAu, SVVAR_BERSERK, 1},
    {5, 0x498725EAu, SVVAR_ARCHER, 1},
    {6, 0x46CFE37Eu, SVVAR_DONOR_ORC, 1},
    {6, 0x82CF1134u, SVVAR_URUK, 5}, {6, 0x563DAB38u, SVVAR_ARCHER, 2},
    {6, 0xE66420FAu, SVVAR_BERSERK, 1},
    {7, 0x82CF1134u, SVVAR_URUK, 2}, {7, 0x38DAF494u, SVVAR_SCOUT, 2},
    {7, 0x46CFE37Eu, SVVAR_ORC, 2}, {7, 0xF4DF9268u, SVVAR_SHIELD, 1},
    {7, 0x05C84F9Cu, SVVAR_ARCHER, 1},
    {9, 0x7C716634u, SVVAR_URUK, 3}, {9, 0x46CFE37Eu, SVVAR_ORC, 2},
    {9, 0x9A30ADE0u, SVVAR_SHIELD, 1}, {9, 0x2D965DE8u, SVVAR_SHIELD, 1},
    {9, 0xE66420FAu, SVVAR_BERSERK, 1},
    {10, 0x7C716634u, SVVAR_URUK, 2}, {10, 0x6FB6663Eu, SVVAR_ORC, 2},
    {10, 0x2D965DE8u, SVVAR_SHIELD, 1}, {10, 0x546443B6u, SVVAR_LESSER, 1},
    {10, 0xE66420FAu, SVVAR_BERSERK, 1}, {10, 0x498725EAu, SVVAR_ARCHER, 1},
    {11, 0x7C716634u, SVVAR_URUK, 2}, {11, 0x6FB6663Eu, SVVAR_ORC, 2},
    {11, 0x2D965DE8u, SVVAR_SHIELD, 1}, {11, 0x9A30ADE0u, SVVAR_SHIELD, 1},
    {11, 0x0FEDC9FAu, SVVAR_BERSERK, 1}, {11, 0x498725EAu, SVVAR_ARCHER, 1},
};
#define SVVAR_TEMPLATE_N (sizeof svvar_templates / sizeof svvar_templates[0])
static unsigned svvar_load_level = ~0u;
static unsigned char svvar_template_used[SVVAR_TEMPLATE_N];
static struct { char name[48]; unsigned char model; uint32_t mesh; } svvar_kept[32];
static int svvar_kept_n, svvar_donor_present;
static int svvar_tpl(uint32_t arena, uint32_t mesh)
{
    unsigned k;
    for (k = 0; k < SVVAR_TEMPLATE_N; k++)
        if (svvar_templates[k].level == arena && svvar_templates[k].mesh == mesh) return (int)k;
    return -1;
}
static const char *svvar_package(void)
{
    static const char *const maps[14] = {"00ISUL1", "01WEAT1", "02GATE2", "04BALIN1", "13AMON1", "14FANG2",
        "16ROHAN2", "16ROHAN1", "16ROHAN3", "17TOP1", "18HOLE1", "20YARD1", "21ORTH1", "21ORTH2"};
    unsigned l = MEM32(0x1BB2A4u);
    return l < 14u ? maps[l] : "unknown";
}
static void svvar_lower_name(char out[48], const char *in)
{
    int i;
    for (i = 0; i < 47 && in[i]; ++i) out[i] = (char)(in[i] >= 'A' && in[i] <= 'Z' ? in[i] + 'a' - 'A' : in[i]);
    out[i] = 0;
}
static int svvar_kind_name(const char *in)
{
    char n[48]; svvar_lower_name(n, in);
    if (strstr(n,"captain")) return SVVAR_CAPTAIN;
    if (strstr(n,"lurtz") || strstr(n,"sharku") || strstr(n,"ugluk") || strstr(n,"boss") || strstr(n,"troll")) return SVVAR_BOSS;
    if (strstr(n,"bomber")) return SVVAR_BOMBER;
    if (strstr(n,"archer")) return SVVAR_ARCHER;
    if (strstr(n,"berserk")) return SVVAR_BERSERK;
    if (strstr(n,"shield")) return SVVAR_SHIELD;
    if (strstr(n,"lesser") || strstr(n,"goblin")) return SVVAR_LESSER;
    if (strstr(n,"orc")) return SVVAR_ORC;
    if (strstr(n,"scout")) return SVVAR_SCOUT;
    if (strstr(n,"uruk")) return SVVAR_URUK;
    return SVVAR_NONE;
}
static void svvar_log_placement(uint32_t rec)
{
    int k, kind;
    if (!svvar_dump_on() || !coop_va_ok(rec, 0x54u) || MEM32(rec) != 3u) return;
    k = svvar_tpl(MEM32(0x1BB2A4u), MEM32(rec + 0x44u));
    kind = k >= 0 ? svvar_templates[k].kind : svvar_kind_name((const char *)XBOX_PTR(rec + 8u));
    tt_dbg("[SVVAR] placement arena %u package %s name %.32s role %u model %s mesh %08X anim %08X tex %08X\n",
        MEM32(0x1BB2A4u), svvar_package(), (const char *)XBOX_PTR(rec + 8u), MEM32(rec), svvar_model_name[kind],
        MEM32(rec + 0x44u), MEM32(rec + 0x48u), MEM32(rec + 0x4Cu));
}
static int svvar_keep_placement(uint32_t rec)
{
    uint32_t arena = MEM32(0x1BB2A4u), mesh; int k, type, limit;
    const char *name;
    if (!coop_va_ok(rec, 0x54u) || MEM32(rec) != 3u) return -1;
    name = (const char *)XBOX_PTR(rec + 8u); mesh = MEM32(rec + 0x44u);
    if (!svvar_on() || getenv("TT_VS_NENEMY") || getenv("TT_VS_SURVN") || getenv("TT_VS_ENEMYPCT")) return -1;
    if (svvar_load_level != coop_level_n) {
        svvar_load_level = coop_level_n; svvar_kept_n = 0; svvar_donor_present = 0;
        memset(svvar_template_used, 0, sizeof svvar_template_used);
    }
    k = sv50_keep(rec); if (k != -2) return k;   /* (SV50) */
    if ((arena == 4u || arena == 6u) && mesh == 0x46CFE37Eu) {
        if (!svvar_switch("TT_VS_SVDONOR") || _stricmp(name,arena == 4u ? "Uruk01" : "Moose")
            || MEM32(rec+0x48u) != 0x6A37DA0Au || MEM32(rec+0x4Cu) != 0xD5D707E6u) return 0;
        svvar_donor_present = 1;
        tt_dbg("[SVVAR] donor placement %.32s from 14FANG2 mesh 46CFE37E animation 6A37DA0A texture D5D707E6 in %s\n",name,svvar_package());
    }
    type = svvar_kind_name(name);
    /* Preserve legacy boss rules including start-on-wave captain reservation. */
    if (type == SVVAR_CAPTAIN || type == SVVAR_BOSS || type == SVVAR_BOMBER) return -1;
    k = svvar_tpl(arena, mesh);
    if (k < 0) return -1;
    /* The Amon Hen ambushers share the archer mesh but carry different story
     * orders. Use the explicitly named crossbow placements instead. */
    if (svvar_templates[k].kind == SVVAR_ARCHER && type != SVVAR_ARCHER) return 0;
    limit = svvar_templates[k].max;
    if (svvar_donor_present && ((arena == 4u && svvar_templates[k].kind == SVVAR_SCOUT)
        || (arena == 6u && svvar_templates[k].kind == SVVAR_URUK))) --limit;
    if (svvar_template_used[k] >= limit || svvar_kept_n >= 32) return 0;
    svvar_template_used[k]++;
    svvar_lower_name(svvar_kept[svvar_kept_n].name, name);
    svvar_kept[svvar_kept_n].model = svvar_templates[k].kind;
    svvar_kept[svvar_kept_n].mesh = mesh;
    svvar_kept_n++;
    tt_dbg("[SVVAR] keep arena %u package %s name %.32s mesh %08X kind %s quota %u/%u\n",
        arena, svvar_package(), name, mesh, svvar_model_name[svvar_templates[k].kind],
        svvar_template_used[k], limit);
    return 1;
}
static int svvar_is_enemy(uint32_t e)
{
    return coop_va_ok(e, 0x500u) && MEM32(e) == 0x1741C0u && MEM32(e + 0x114u) == 3u
        && e != coop_first_char && e != coop_p2 && e != coop_twin;
}
static const char *svvar_actor_name(uint32_t e)
{
    uint32_t p = coop_va_ok(e,0x1Cu) ? MEM32(e + 0x18u) : 0;
    return coop_va_ok(p,48u) ? (const char *)XBOX_PTR(p) : "?";
}
static int svvar_kept_index(uint32_t e)
{
    char name[48]; int k;
    if (svvar_load_level != coop_level_n || !svvar_is_enemy(e)) return -1;
    svvar_lower_name(name,svvar_actor_name(e));
    for (k = 0; k < svvar_kept_n; ++k) if (!strcmp(name,svvar_kept[k].name)) return k;
    return -1;
}
static int svvar_model(uint32_t e)
{
    int k = svvar_kept_index(e);
    return k >= 0 ? svvar_kept[k].model : svvar_kind_name(svvar_actor_name(e));
}
static int svvar_native_approved(uint32_t e)
{
    return svvar_on() && svvar_kept_index(e) >= 0;
}

/* Match existing SVCLASS indices so the health, damage, attack intervals and
 * colour-coded labels use its proven code. 20 admissions form an exact deck:
 * 12 normal, 4 swift, 3 brute, 1 veteran. The first 4 always contain 3 roles. */
static const unsigned char svvar_deck[20] = {0,2,0,1, 0,0,2,0,3,0, 0,1,0,2,0, 0,1,0,2,0};
static const char *const svvar_roles[4] = {"normal","hard","fast","special"};
static struct {
    uint32_t e, name, missing_since, relink_at;
    unsigned char role, logged;
} svvar_lives[SV_MAXF];
static unsigned svvar_n_lives, svvar_cursor, svvar_admissions[4], svvar_model_admissions[SVVAR_NMODEL];
static unsigned svvar_given[SVVAR_NMODEL], svvar_received[SVVAR_NMODEL];
static unsigned svvar_given_hits[SVVAR_NMODEL], svvar_received_hits[SVVAR_NMODEL];
static uint32_t svvar_foe_for[2];
static unsigned char svvar_foe_direct[2];
static struct { uint32_t victim, enemy, time; int wave; unsigned level; } svvar_contact_for[2];
static unsigned char svvar_wave_deck[20];
static uint32_t svvar_summary_t, svvar_visibility_t;
static unsigned svvar_wave_level = ~0u;
static int svvar_wave = -1;
static unsigned svvar_dump_level = ~0u;
static int svvar_dump_next;
static unsigned svvar_native_roles, svvar_shots, svvar_arrow_contacts;
static unsigned svvar_donor_reported_level = ~0u;
static int svvar_role_index(uint32_t e)
{
    uint32_t name;
    unsigned i;
    if (!svvar_on() || svvar_wave_level != coop_level_n || svvar_wave != sv_wave || !svvar_is_enemy(e)) return -1;
    name = MEM32(e + 0x18u);
    for (i = 0; i < svvar_n_lives; ++i)
        if (svvar_lives[i].e == e && svvar_lives[i].name == name) return (int)i;
    return -1;
}
static void svvar_wave_start(void)
{
    if (!svvar_on()) return;
    svvar_wave_level = coop_level_n; svvar_wave = sv_wave;
    svvar_n_lives = svvar_cursor = 0; svvar_summary_t = coop_now();
    svvar_native_roles = svvar_shots = svvar_arrow_contacts = 0;
    svvar_visibility_t = 0;
    memset(svvar_contact_for,0,sizeof svvar_contact_for);
    /* Vary which model gets each early class without spending the wave RNG. */
    memcpy(svvar_wave_deck,svvar_deck,sizeof svvar_wave_deck);
    { unsigned phase=((unsigned)sv_wave+MEM32(0x1BB2A4u))%4u, k; unsigned char tmp;
        for (k=0;k<4;++k) svvar_wave_deck[k]=svvar_deck[(k+phase)%4u];
        tmp=svvar_wave_deck[8]; svvar_wave_deck[8]=svvar_wave_deck[8+phase]; svvar_wave_deck[8+phase]=tmp; }
    memset(svvar_admissions,0,sizeof svvar_admissions);
    memset(svvar_model_admissions,0,sizeof svvar_model_admissions);
    memset(svvar_given,0,sizeof svvar_given); memset(svvar_received,0,sizeof svvar_received);
    memset(svvar_given_hits,0,sizeof svvar_given_hits); memset(svvar_received_hits,0,sizeof svvar_received_hits);
    tt_dbg("[SVVAR] wave %d arena %u target normal 60 fast 20 hard 15 special 5 (deck of 20)\n", sv_wave,MEM32(0x1BB2A4u));
    if (svvar_switch("TT_VS_SVDONOR") && svvar_donor_reported_level != coop_level_n) {
        svvar_donor_reported_level = coop_level_n;
        if (svvar_donor_present && svvar_load_level == coop_level_n)
            tt_dbg("[SVVAR] donor pilot: Fangorn orc assets prepared in %s; native placement/brain retained\n",svvar_package());
        else tt_dbg("[SVVAR] donor archive unavailable for this level; native mix fallback\n");
    }
}
static void svvar_life(uint32_t e, int new_life)
{
    int i, kind, slot, native_role;
    if (!svvar_on() || svvar_wave_level != coop_level_n || svvar_wave != sv_wave || !svvar_is_enemy(e)) return;
    kind = svvar_model(e); slot = sv_find(e);
    if (slot < 0) return;
    native_role = sv_f[slot].elite || e == sv_boss_e || kind == SVVAR_CAPTAIN || kind == SVVAR_BOSS || kind == SVVAR_BOMBER
        || e == sv9d_car || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || e == sv10o_e;
    i = svvar_role_index(e);
    if (i >= 0 && !new_life) return;
    if (i < 0) {
        if (svvar_n_lives >= SV_MAXF) return;
        i = svvar_n_lives++;
    }
    svvar_lives[i].e = e; svvar_lives[i].name = MEM32(e + 0x18u);
    svvar_lives[i].missing_since = svvar_lives[i].relink_at = 0;
    /* Elite/escort and special native roles do not consume the ordinary deck. */
    svvar_lives[i].role = native_role ? 4 : svvar_wave_deck[svvar_cursor++ % 20u]; svvar_lives[i].logged = 0;
}
static int svvar_class(uint32_t e)
{
    int i = svvar_role_index(e), slot;
    if (i < 0 || !e || e == sv_boss_e || e == sv9d_car || e == sv9m_e || e == sv9w_e || e == sv10d_e || e == sv10l_e || e == sv10o_e) return 0;
    slot = sv_find(e);
    if (slot < 0 || sv_f[slot].elite || svvar_lives[i].role >= 4) return 0;
    return svvar_lives[i].role;
}
static void svvar_admitted(uint32_t e)
{
    int i, type, role;
    if (!svvar_on() || !svvar_is_enemy(e)) return;
    i = svvar_role_index(e);
    if (i < 0 || svvar_lives[i].logged) return;
    svvar_lives[i].logged = 1; role = svvar_lives[i].role; type = svvar_model(e);
    if (role < 4) svvar_admissions[role]++; else svvar_native_roles++;
    svvar_model_admissions[type]++; sv50r_admitted(e);
    tt_dbg("[SVVAR] admit wave %d arena %u e %08X name %.47s model %s class %s hp %d counts normal=%u fast=%u hard=%u special=%u\n",
        sv_wave,MEM32(0x1BB2A4u),e,svvar_actor_name(e),svvar_model_name[type],role < 4 ? svvar_roles[role] : "native-special",(int32_t)MEM32(e+0x2FCu),
        svvar_admissions[0],svvar_admissions[2],svvar_admissions[1],svvar_admissions[3]);
    if (type == SVVAR_DONOR_ORC) {
        uint32_t instance = MEM32(e+0x3D0u);
        tt_dbg("[SVVAR] donor actor %08X model_instance %08X resource %08X brain %08X pm %u anim_state %u\n",
            e,instance,coop_va_ok(instance,8u)?MEM32(instance+4u):0u,MEM32(e+0x494u),MEM32(e+0x2ECu),MEM32(e+0x41Cu));
    }
}
/* Native launch and 0x103 message telemetry. A contact alone is not damage. */
static void svvar_note_shot(uint32_t projectile, uint32_t shooter, uint32_t id)
{
    if (shooter) svbow_note(shooter);   /* (SVBOW) */
    if (!svvar_on() || !svvar_is_enemy(shooter) || svvar_model(shooter) != SVVAR_ARCHER) return;
    ++svvar_shots;
    tt_dbg("[SVVAR] archer launch wave %d actor %08X name %.47s projectile %08X id %u ammo %u\n",
        sv_wave,shooter,svvar_actor_name(shooter),projectile,id,MEM32(shooter+0x304u)&0xffffu);
}
/* Resolve the exact owner carried by the game's hit message. */
static uint32_t svvar_source_actor(uint32_t src)
{
    if (!coop_va_ok(src,0x120u)) return 0;
    if (MEM32(src)==0x1741C0u) return src;
    return MEM32(src+0x11Cu);
}
static void svvar_note_contact(uint32_t v, uint32_t msg)
{
    uint32_t src,shooter; int w,kind,projectile,damage;
    if (!svvar_on() || (v != coop_first_char && v != coop_p2) || !coop_va_ok(msg,0x18u) || MEM32(msg) != 0x103u) return;
    w=v==coop_p2; svvar_contact_for[w].enemy=0; /* next real message invalidates an older one */
    src=MEM32(msg+4u); shooter=svvar_source_actor(src); damage=(int32_t)MEM32(msg+0x14u);
    if (!svvar_is_enemy(shooter)) return;
    kind=svvar_model(shooter); projectile=coop_va_ok(src,0x120u) && MEM32(src)==0x17BCB8u;
    if (kind==SVVAR_ARCHER && projectile) ++svvar_arrow_contacts;
    tt_dbg("[SVVAR] contact wave %d actor %08X name %.47s model %s %s %08X victim P%d input %d\n",
        sv_wave,shooter,svvar_actor_name(shooter),svvar_model_name[kind],projectile?"projectile":"object",src,w+1,damage);
    if (damage<=0) return;
    svvar_contact_for[w].victim=v; svvar_contact_for[w].enemy=shooter;
    svvar_contact_for[w].time=coop_now(); svvar_contact_for[w].wave=sv_wave; svvar_contact_for[w].level=coop_level_n;
}
static uint32_t svvar_contact_attacker(uint32_t v)
{
    int w=v==coop_p2; uint32_t owner=svvar_contact_for[w].enemy;
    if (!svvar_on() || svvar_switch("TT_VS_OLDSVVARHIT") || !svvar_is_enemy(owner)
        || svvar_contact_for[w].victim!=v || svvar_contact_for[w].wave!=sv_wave
        || svvar_contact_for[w].level!=coop_level_n || coop_now()-svvar_contact_for[w].time>3000u) return 0;
    /* +4BC must corroborate the current message. Do not infer a hit from range,
     * an idle archer, or a stale projectile. Preserve the old heuristic on ambiguity. */
    if (svvar_source_actor(MEM32(v+0x4BCu))!=owner) return 0;
    svvar_contact_for[w].enemy=0; /* consume only once, on a positive HP-guard hit */
    return owner;
}
static void svvar_foe_candidate(int victim, uint32_t e, int direct)
{
    if (svvar_on() && victim >= 0 && victim < 2) { svvar_foe_for[victim]=e; svvar_foe_direct[victim]=(unsigned char)direct; }
}
static int32_t svvar_hit_before(uint32_t v)
{
    if (!svvar_on() || vs_state != 0 || sv_over || !coop_va_ok(v,0x500u) || MEM32(v) != 0x1741C0u) return -1;
    if (v == coop_first_char || v == coop_p2) { svvar_foe_for[v == coop_p2]=0; svvar_foe_direct[v == coop_p2]=0; }
    return (int32_t)MEM32(v+0x2FCu);
}
static void svvar_hit_after(uint32_t v,uint32_t src,int32_t before)
{
    int32_t after; unsigned dmg; int type, outgoing; uint32_t e; const char *proof = "last-attacker";
    if (before <= 0 || !svvar_on() || !coop_va_ok(v,0x500u) || MEM32(v)!=0x1741C0u) return;
    after = (int32_t)MEM32(v+0x2FCu);
    if (after >= before) return;
    if (after < 0) after = 0;
    if (coop_va_ok(src,0x120u) && MEM32(src) != 0x1741C0u) src = MEM32(src + 0x11Cu);
    outgoing = v == coop_first_char || v == coop_p2;
    if (outgoing) {
        uint32_t judged = svvar_foe_for[v == coop_p2];
        if (svvar_is_enemy(judged)) { src = judged; proof = svvar_foe_direct[v == coop_p2] ? "message-owner" : "sv-judged"; }
        if (!svvar_is_enemy(src)) return;
        e = src;
    }
    else { if (!svvar_is_enemy(v) || (src != coop_first_char && src != coop_p2)) return; e = v; }
    dmg = (unsigned)(before - after); type = svvar_model(e);
    if (outgoing) { svvar_given_hits[type]++; svvar_given[type]+=dmg; }
    else { svvar_received_hits[type]++; svvar_received[type]+=dmg; }
    tt_dbg("[SVVAR] hit wave %d %s e %08X name %.47s model %s class %s hp %d -> %d damage %u source %s\n",
        sv_wave,outgoing ? "given" : "received",e,svvar_actor_name(e),svvar_model_name[type],svvar_roles[svvar_class(e)],before,after,dmg,proof);
}
/* (SVVARWAKE) The Plains use the legacy riser. Late-wave bodies that keep
 * moving but are absent from the render walk can also be stock enemies. Use
 * the native draw tree to recover only a live, normally shown actor that has
 * been near a hero and in a clear camera view without a draw for 2.5 seconds.
 * Do not change the actor's position, collision, health, pathmap or AI. */
#define SVVAR_DRAW_TABLE 0x3B1B24u
#define SVVAR_DRAW_ENTRY 0x48u
#define SVVAR_DRAW_COUNT 1000u   /* 0x42900: 0x11940-byte table, 0x3E7 links */
static int svvar_draw_entry_ok(uint32_t entry)
{
    uint32_t offset=entry-SVVAR_DRAW_TABLE;
    return offset<SVVAR_DRAW_COUNT*SVVAR_DRAW_ENTRY && offset%SVVAR_DRAW_ENTRY==0;
}
static uint32_t svvar_draw_entry(uint32_t e)
{
    uint32_t handle=MEM32(e+0x118u), index=handle&0xffffu;
    uint32_t entry=SVVAR_DRAW_TABLE+SVVAR_DRAW_ENTRY*index;
    if (!svvar_draw_entry_ok(entry) || MEM32(entry+0x30u)!=e || (MEM32(entry+0x40u)&0xffffu)!=(handle>>16)) return 0;
    return entry;
}
static int svvar_relink_draw(uint32_t e)
{
    uint32_t entry=svvar_draw_entry(e), world=MEM32(0x3C35A0u), root, node;
    if (MEM32(0x3B1B20u) || !coop_va_ok(world,0x48u)) return 0;
    root=MEM32(world+0x44u);
    if (!coop_va_ok(root,0x50u) || MEM32(root+0x44u)>8u) return 0;
    if (entry) {
        node=MEM32(entry+0x3Cu);
        if (node && (!coop_va_ok(node,0x50u) || MEM32(node+0x44u)>8u)) return 0;
        tt_gcall(0x00042D80u,entry,0,NULL);   /* native unlink/reinsert using the existing entry */
        return 1;
    }
    /* 0x42970 requires a valid free head AND its successor. 0x42ED0 may
     * also find the actor's existing entry by identity; it never duplicates it. */
    entry=MEM32(0x3B1B20u+0x1194Cu);
    if (!svvar_draw_entry_ok(entry) || !svvar_draw_entry_ok(MEM32(entry+0x34u))) return 0;
    tt_gcall(0x00042ED0u,0,1,&e);
    return svvar_draw_entry(e)!=0;
}
static int svvar_legacy_visibility(uint32_t e,uint32_t now,int repair)
{
    extern int tt_split_on_now(void);
    int i=svvar_role_index(e), age, screen; float p[3],sx,sy,d;
    uint32_t flags,entry,node,prior; const char *action;
    if (i<0) return 0;
    flags=MEM32(e+0x110u);
    if ((flags&0x29000u)!=0x21000u || tt_split_on_now() || !coop_va_ok(MEM32(e+0x3D0u),8u)) {
        svvar_lives[i].missing_since=0;
        return 0;
    }
    p[0]=MEMF(e+0xF0u); p[1]=MEMF(e+0xF4u); p[2]=MEMF(e+0xF8u);
    d=sv26_nearest26(p);
    screen=d<18.0f && coop_project(p[0],p[1],p[2]+3.0f,&sx,&sy)
        && sx>32.0f && sx<608.0f && sy>24.0f && sy<456.0f && !sv_f4e_hidden(p);
    if (!screen) { svvar_lives[i].missing_since=0; return 0; }
    if (!svvar_lives[i].missing_since) { svvar_lives[i].missing_since=now|1u; return 0; }
    if (now-svvar_lives[i].missing_since<2500u || (svvar_lives[i].relink_at && now-svvar_lives[i].relink_at<8000u)) return 0;
    svvar_lives[i].relink_at=now|1u;
    prior=MEM32(e+0x118u); entry=svvar_draw_entry(e); node=entry?MEM32(entry+0x3Cu):0;
    age=getenv("TT_VS_DRAWLOG")?tt_skin_drawn_ago(e):-1;
    action=repair?(svvar_relink_draw(e)?"relinked":"skipped"):"observed";
    tt_dbg("[SVVAR] draw wake wave %d actor %08X name %.47s model %s age %d near %.1f flags %08X handle %08X -> %08X node %08X action %s\n",
        sv_wave,e,svvar_actor_name(e),svvar_model_name[svvar_model(e)],age,d,flags,prior,MEM32(e+0x118u),node,action);
    return repair;
}
static void svvar_frame(uint32_t now)
{
    int i, kind, n[SVVAR_NMODEL] = {0};
    if (svvar_dump_on()) {
        if (svvar_dump_level != coop_level_n) { svvar_dump_level = coop_level_n; svvar_dump_next = 0; }
        while (svvar_dump_next < coop_nchars) {
            uint32_t e = coop_chars[svvar_dump_next++];
            if (!svvar_is_enemy(e)) continue;
            tt_dbg("[SVVAR] loaded arena %u package %s actor %08X +18 %.47s +114 %u model %s brain %08X pathmap %u\n",
                MEM32(0x1BB2A4u),svvar_package(),e,svvar_actor_name(e),MEM32(e+0x114u),svvar_model_name[svvar_model(e)],
                MEM32(e+0x494u),MEM32(e+0x2ECu));
        }
    }
    if (!svvar_on()) return;
    {   /* Observe at 4 Hz, with at most one draw-tree operation per sample. */
        int sample=!sv26_on() && MEM32(0x1BB2A4u)==6u && now-svvar_visibility_t>=250u
            && !tt_in_scene();
        int repair=sample && svvar_switch("TT_VS_SVVARWAKE");
        if (sample) svvar_visibility_t=now;
        for (i=0;i<sv_nf;++i) {
            uint32_t e=sv_f[i].e;
            if (!svvar_is_enemy(e) || !sv_standing(e)) continue;
            svvar_life(e,0); svvar_admitted(e); n[svvar_model(e)]++;
            if (sample && (repair || svvar_dump_on()) && svvar_native_approved(e)
                && svvar_legacy_visibility(e,now,repair)) sample=0;
        }
    }
    if (now - svvar_summary_t < 3000u) return;
    svvar_summary_t = now;
    tt_dbg("[SVVAR] wave %d roles normal %u fast %u hard %u special %u native-special %u archer-launches %u archer-contacts %u\n",
        sv_wave,svvar_admissions[0],svvar_admissions[2],svvar_admissions[1],svvar_admissions[3],svvar_native_roles,svvar_shots,svvar_arrow_contacts);
    if (svvar_dump_on()) for (i=0;i<sv_nf;++i) {
        uint32_t e=sv_f[i].e,c,ammo;
        if (!svvar_is_enemy(e) || svvar_model(e)!=SVVAR_ARCHER || !sv_standing(e)) continue;
        c=MEM32(e+0x494u); ammo=MEM32(e+0x304u);
        tt_dbg("[SVVAR] archer state wave %d actor %08X ammo %u/%u state %u anim_state %u target %08X attack %u\n",
            sv_wave,e,ammo&0xffffu,ammo>>16,MEM32(e+0x408u),MEM32(e+0x41Cu),coop_va_ok(c,0x240u)?MEM32(c+0x98u):0u,MEM8(e+0x466u));
    }
    if (svvar_donor_present && getenv("TT_VS_DRAWLOG")) for (i=0;i<sv_nf;++i) {
        uint32_t e=sv_f[i].e;
        if (!svvar_is_enemy(e) || svvar_model(e) != SVVAR_DONOR_ORC || !sv_standing(e)) continue;
        tt_dbg("[SVVAR] donor motion wave %d actor %08X drawn_ms %d state %u anim_state %u xyz %.2f %.2f %.2f hp %d\n",
            sv_wave,e,tt_skin_drawn_ago(e),MEM32(e+0x408u),MEM32(e+0x41Cu),MEMF(e+0xF0u),MEMF(e+0xF4u),MEMF(e+0xF8u),(int32_t)MEM32(e+0x2FCu));
    }
    for (kind=0;kind<SVVAR_NMODEL;++kind) if (n[kind] || svvar_model_admissions[kind] || svvar_given_hits[kind] || svvar_received_hits[kind])
        tt_dbg("[SVVAR] wave %d model %s active %d admitted %u hits given %u damage %u received %u damage %u\n",
            sv_wave,svvar_model_name[kind],n[kind],svvar_model_admissions[kind],svvar_given_hits[kind],svvar_given[kind],
            svvar_received_hits[kind],svvar_received[kind]);
}

/* Prefer a model not already fighting in this wave, filling a single existing
 * refill slot. Never bypass SV26's own maturity, site, owner, cap and boss checks. */
static int sv50r_refill(uint32_t now);   /* (SV50R) versus_sv50r.inc */
static int svvar_refill(uint32_t now)
{
    sv26_enemy26 *s, *pick;
    int active[SVVAR_NMODEL] = {0}, tried[SVVAR_NMODEL] = {0}, k, pass;
    if (!svvar_on() || !sv26_on() || sv_wave <= 0) return 0;
    if (sv26_count() < sv26_cap()) { int r = sv50r_refill(now); if (r != -2) return r; }   /* (SV50R) */
    if (sv_boss_required && !sv_boss_e) return 0;
    if (sv26_count() >= sv26_cap()) return 0;
    for (s = sv26_enemies26; s; s = s->next)
        if (sv26_active(s->e)) active[svvar_model(s->e)]++;
    for (pass = 0; pass < 4; ++pass) {
        int best = -1, r;
        pick = NULL;
        for (s = sv26_enemies26; s; s = s->next) {
            if (s->state == SV26_ACTIVE || !svvar_native_approved(s->e) || s->badput >= 2) continue;
            if (s->dead && now - s->dead < 2500u) continue;
            k = svvar_model(s->e);
            if (k == SVVAR_BOSS || k == SVVAR_CAPTAIN || k == SVVAR_BOMBER || active[k] || tried[k]) continue;
            if (best < 0 || svvar_model_admissions[k] < svvar_model_admissions[best]
                || (k == best && pick && pick->state != SV26_PARKED && s->state == SV26_PARKED)) {
                best = k; pick = s;
            }
        }
        if (!pick) return 0;
        tried[best] = 1;
        r = sv26_admit(pick,now);
        if (r > 0) {
            tt_dbg("[SVVAR] refill wave %d preferred model %s (previously zero active)\n",sv_wave,svvar_model_name[best]);
            return 1;
        }
        if (r < 0) return r;
    }
    return 0;
}

/* (SVDONOR) Prepare the final hero/language archive before the native loader
 * opens it. The source and caches already made by heroes.c/lang.c stay intact.
 * BFA directory: version 9, offset at +4, count, {type, offset, key}. */
typedef struct { unsigned char *data; size_t size; uint32_t dir, count; } SvvarArchive;
typedef struct { const char *level, *actor; uint32_t original[3]; } SvvarDonorSite;
static const SvvarDonorSite svvar_sites[] = {
    {"13AMON1", "Uruk01", {0x22E68E48u,0xB459DA39u,0x4E31B058u}},
    {"16ROHAN2", "Moose", {0x82CF1134u,0xC4369E9Bu,0xB082CDD6u}}
};
static const uint32_t svvar_donor_keys[3] = {0x46CFE37Eu,0x6A37DA0Au,0xD5D707E6u};
static const uint32_t svvar_donor_types[3] = {100u,150u,300u};
static uint32_t svvar_rd32(const unsigned char *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1]<<8 | (uint32_t)p[2]<<16 | (uint32_t)p[3]<<24;
}
static void svvar_wr32(unsigned char *p, uint32_t v)
{
    p[0]=(unsigned char)v; p[1]=(unsigned char)(v>>8); p[2]=(unsigned char)(v>>16); p[3]=(unsigned char)(v>>24);
}
static unsigned char *svvar_read_host(const char *path, size_t *len)
{
    TT_LIBC(void *fopen(const char *,const char *)) TT_LIBC(int fclose(void *)) TT_LIBC(int fseek(void *,long,int))
    TT_LIBC(long ftell(void *)) TT_LIBC(size_t fread(void *,size_t,size_t,void *))
    void *f=fopen(path,"rb"); long n; unsigned char *data=NULL;
    if (!f) return NULL;
    if (!fseek(f,0,2) && (n=ftell(f)) > 8 && n <= 256*1024*1024 && !fseek(f,0,0)) {
        data=malloc((size_t)n);
        if (data && fread(data,1,(size_t)n,f)==(size_t)n) *len=(size_t)n;
        else { free(data); data=NULL; }
    }
    fclose(f); return data;
}
static int svvar_archive_open(SvvarArchive *a,const char *path)
{
    uint32_t k;
    a->data=svvar_read_host(path,&a->size);
    if (!a->data || a->data[0]!=9) return 0;
    a->dir=svvar_rd32(a->data+4);
    if (a->dir<8 || a->dir>a->size-4) return 0;
    a->count=svvar_rd32(a->data+a->dir);
    if (a->count>(a->size-a->dir-4)/12u) return 0;
    for (k=0;k<a->count;++k) {
        uint32_t o=svvar_rd32(a->data+a->dir+4+12u*k+4);
        if (o<8 || o>=a->dir) return 0;
    }
    return 1;
}
static const unsigned char *svvar_archive_entry(const SvvarArchive *a,uint32_t k)
{
    return a->data+a->dir+4+12u*k;
}
static uint32_t svvar_archive_end(const SvvarArchive *a,uint32_t o)
{
    uint32_t k,end=a->dir;
    for (k=0;k<a->count;++k) {
        uint32_t next=svvar_rd32(svvar_archive_entry(a,k)+4);
        if (next>o && next<end) end=next;
    }
    return end;
}
static uint32_t svvar_archive_find(const SvvarArchive *a,uint32_t type,uint32_t key)
{
    uint32_t k,found=0;
    for (k=0;k<a->count;++k) {
        const unsigned char *ent=svvar_archive_entry(a,k);
        if (svvar_rd32(ent)!=type || svvar_rd32(ent+8)!=key) continue;
        if (found) return 0; /* ambiguous resource: do not patch */
        found=svvar_rd32(ent+4);
    }
    return found;
}
static int svvar_archive_has(const SvvarArchive *a,uint32_t type,uint32_t key)
{
    uint32_t k;
    for (k=0;k<a->count;++k) {
        const unsigned char *ent=svvar_archive_entry(a,k);
        if (svvar_rd32(ent)==type && svvar_rd32(ent+8)==key) return 1;
    }
    return 0;
}
static uint32_t svvar_archive_placement(const SvvarArchive *a,const char *name)
{
    uint32_t k,found=0; size_t n=strlen(name);
    for (k=0;k<a->count;++k) {
        const unsigned char *ent=svvar_archive_entry(a,k), *rec; uint32_t o;
        if (svvar_rd32(ent)!=500u) continue;
        o=svvar_rd32(ent+4);
        if (a->dir-o<0x54u) continue;
        rec=a->data+o;
        if (svvar_rd32(rec)!=3u || memcmp(rec+8,name,n) || rec[8+n]) continue;
        if (svvar_archive_end(a,o)-o<0x54u) continue;
        if (found) return 0;
        found=o;
    }
    return found;
}
static int svvar_cache_file(const char *base,const unsigned char *data,size_t len,char out[900])
{
    extern int tt_c6v_file(const char *,char *,size_t);
    TT_LIBC(void *fopen(const char *,const char *)) TT_LIBC(int fclose(void *)) TT_LIBC(int remove(const char *))
    TT_LIBC(size_t fwrite(const void *,size_t,size_t,void *))
    uint64_t hash=UINT64_C(14695981039346656037); size_t i,oldlen=0; char rel[100];
    unsigned char *old; void *f; int ok;
    for(i=0;i<len;++i) { hash^=data[i]; hash*=UINT64_C(1099511628211); }
    /* A content-addressed overlay beside this executable. Existing files are
     * verified byte for byte and never replaced. Exclusive creation on UCRT. */
    snprintf(rel,sizeof rel,"svvar_donor_%016llX_%s",(unsigned long long)hash,base);
    if (!tt_c6v_file(rel,out,900)) return 0;
    old=svvar_read_host(out,&oldlen);
    if (old) { ok=oldlen==len && !memcmp(old,data,len); free(old); return ok; }
    f=fopen(out,"wbx");
    if (!f) return 0;
    ok=fwrite(data,1,len,f)==len;
    if (fclose(f)) ok=0;
    if (!ok) remove(out); /* only the partial file exclusively created above */
    return ok;
}
#include "versus_sv50.inc"   /* (SV50) the enemies of the 50 rounds */
#include "versus_sv50r.inc"   /* (SV50R) their table */
#include "versus_sv50b.inc"   /* (SV50BOSS) each boss his own fight */
#include "versus_svrole.inc"   /* (SVROLE) what each kind is for */
#include "versus_svhud5.inc"   /* (SVHUD5) the new Survival screen */
/* Called by lang.c after its existing redirects, before the game reads bytes.
 * The retail archives, hero caches and language caches are never edited. */
const char *tt_svvar_redirect(const char *xp,const char *redirected)
{
    extern int tt_host_path(const char *,char *,size_t);
    static char last_source[900], last_output[900];
    SvvarArchive dst={0},donor={0}; unsigned char *out=NULL;
    const SvvarDonorSite *site=NULL; const char *base,*ext;
    char src[900],dpath[900],result[900];
    uint32_t rec,pos[3],bytes[3],off[3],end,newdir; size_t total;
    int i,ok=0;
    if (!svvar_switch("TT_VS_SVDONOR") || svvar_switch("TT_VS_OLDSVVAR") || !sv_on() || !xp) return NULL;
    base=strrchr(xp,'\\'); if (!base) return NULL; ++base;
    if ((strlen(base)!=11 && strlen(base)!=12) || !(strstr(xp,"orlds\\") || strstr(xp,"ORLDS\\"))) return NULL;
    ext=base+strlen(base)-4;
    if (_stricmp(ext,".bfa") && _stricmp(ext,".bfg") && _stricmp(ext,".bfl") && _stricmp(ext,".bfi")) return NULL;
    for(i=0;i<(int)(sizeof svvar_sites/sizeof svvar_sites[0]);++i)
        if ((size_t)(ext-base)==strlen(svvar_sites[i].level) && !_strnicmp(base,svvar_sites[i].level,(size_t)(ext-base))) { site=&svvar_sites[i]; break; }
    if (!site) return NULL;
    if (redirected) { if (strlen(redirected)>=sizeof src) return NULL; snprintf(src,sizeof src,"%s",redirected); }
    else if (!tt_host_path(xp,src,sizeof src)) return NULL;
    if (site == &svvar_sites[0] && sv50_on()) { const char *r50 = sv50_redirect(base,src); if (r50) return r50; }   /* (SV50) */
    if (last_output[0] && !strcmp(src,last_source)) return last_output;
    if (!svvar_archive_open(&dst,src) || !tt_host_path("\\Device\\CdRom0\\worlds\\14FANG2.bfa",dpath,sizeof dpath)
        || !svvar_archive_open(&donor,dpath)) goto done;
    rec=svvar_archive_placement(&dst,site->actor);
    if (!rec) goto done;
    /* Prebuilt donor profile already has these resources and placement. */
    if (svvar_rd32(dst.data+rec+0x44u)==svvar_donor_keys[0]
        && svvar_rd32(dst.data+rec+0x48u)==svvar_donor_keys[1]
        && svvar_rd32(dst.data+rec+0x4Cu)==svvar_donor_keys[2]) { ok=2; goto done; }
    end=dst.dir;
    for(i=0;i<3;++i) {
        if (svvar_rd32(dst.data+rec+0x44u+4u*(unsigned)i)!=site->original[i]) goto done;
        if (svvar_archive_has(&dst,svvar_donor_types[i],svvar_donor_keys[i])) goto done;
        pos[i]=svvar_archive_find(&donor,svvar_donor_types[i],svvar_donor_keys[i]);
        if (!pos[i]) goto done;
        bytes[i]=svvar_archive_end(&donor,pos[i])-pos[i];
        if (!bytes[i] || bytes[i]>4u*1024u*1024u) goto done;
        off[i]=((end+0xfffu)&~0xfffu)+(pos[i]&0xfffu); end=off[i]+bytes[i];
    }
    newdir=(end+15u)&~15u; total=(size_t)newdir+4u+(size_t)(dst.count+3u)*12u;
    out=calloc(1,total); if (!out) goto done;
    memcpy(out,dst.data,dst.dir);
    svvar_wr32(out+4,newdir);
    svvar_wr32(out+newdir,dst.count+3u);
    memcpy(out+newdir+4,dst.data+dst.dir+4,(size_t)dst.count*12u);
    for(i=0;i<3;++i) {
        unsigned char *ent=out+newdir+4+12u*(dst.count+(unsigned)i);
        svvar_wr32(out+rec+0x44u+4u*(unsigned)i,svvar_donor_keys[i]);
        svvar_wr32(ent,svvar_donor_types[i]); svvar_wr32(ent+4,off[i]); svvar_wr32(ent+8,svvar_donor_keys[i]);
        memcpy(out+off[i],donor.data+pos[i],bytes[i]);
    }
    if (!svvar_cache_file(base,out,total,result)) goto done;
    snprintf(last_source,sizeof last_source,"%s",src); snprintf(last_output,sizeof last_output,"%s",result);
    tt_dbg("[SVVAR] donor redirect level %s actor %s bytes %u+%u+%u final %u from %s to %s\n",
        site->level,site->actor,bytes[0],bytes[1],bytes[2],(unsigned)total,src,result);
    ok=1;
done:
    free(out); free(dst.data); free(donor.data);
    if (!ok) tt_dbg("[SVVAR] donor redirect unavailable for %s; native archive retained\n",site->level);
    else if (ok==2) tt_dbg("[SVVAR] donor redirect %s uses prepared archive\n",site->level);
    return ok==1 ? last_output : NULL;
}

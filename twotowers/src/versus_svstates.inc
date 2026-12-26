/* (SVSTATES, jefes43) the brain's states by kind. The hunt reads the state number (c+0x58) as the native Uruk's graph has it: 4 = charge,
 * 8 = the hub, 10 = stands, 12/14/16 = circles, 1/2 = not awake yet. The kinds brought from other levels have their own graphs
 * (the names come from each level's script): the lesser orc, the shield orc, the berserker and the bomber have CHASE at 2, so the hunt
 * "woke" a running one every 0.4 s; the lesser orc strikes in 4 and stands in 9. Kinds not listed (the big orc, the Uruks, the
 * captain: the same layout) read as before. Included by versus_survival.inc. TT_VS_OLDSVSTATES=1: as before. Log [SVSTATES] */
static int sv50_row(uint32_t e);
typedef struct { int8_t row; uint8_t charge, stand; uint32_t idle, circ, leave; } SvstRow;
#define SB(n) (1u << (n))
static const SvstRow svst_tab[] = {
    { 1,  3,  9, SB(0)|SB(1), SB(6)|SB(9)|SB(13)|SB(15)|SB(17), SB(7)|SB(9)|SB(13)|SB(15)|SB(17)|SB(19) },             /* lesser orc */
    { 2,  3, 11, SB(0)|SB(1), SB(8)|SB(11)|SB(14)|SB(16)|SB(18), SB(9)|SB(11)|SB(14)|SB(16)|SB(18)|SB(20) },           /* shield orc */
    { 3,  3,  8, SB(0)|SB(1), SB(7)|SB(8)|SB(10)|SB(12)|SB(14), SB(8)|SB(10)|SB(12)|SB(14)|SB(16) },                   /* berserker */
    { 4,  4, 12, SB(1)|SB(2), SB(9)|SB(12)|SB(15)|SB(17)|SB(19), SB(10)|SB(12)|SB(15)|SB(17)|SB(19)|SB(21) },          /* troll */
    { 8, 99, 99, SB(0)|SB(1), 0u, 0u },                                                                                 /* bomber: runs up and blows, no turns */
    { 10, 4,  9, SB(1)|SB(2), SB(7)|SB(9)|SB(11)|SB(13)|SB(15), SB(8)|SB(9)|SB(11)|SB(13)|SB(15)|SB(17) },             /* Nazgul */
    { 11, 16, 99, SB(0), SB(3)|SB(5)|SB(6)|SB(17), SB(3)|SB(4)|SB(5)|SB(6) },                                          /* the great troll */
    { 13, 99, 99, SB(0)|SB(1), 0u, 0u },                                                                                /* orc archer */
};
#undef SB
static int svst_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVSTATES"); tt_dbg("[SVSTATES] %s\n", v ? "on: each kind's own brain states" : "off (TT_VS_OLDSVSTATES)"); } return v; }
static const SvstRow *svst_row(uint32_t e)
{
    int r, i;
    if (!svst_on() || (r = sv50_row(e)) < 0) return NULL;
    for (i = 0; i < (int)(sizeof svst_tab / sizeof svst_tab[0]); ++i) if (svst_tab[i].row == r) return &svst_tab[i];
    return NULL;
}
static int svst_charge(uint32_t e, uint32_t s) { const SvstRow *r; if (s > 31u) return 0; r = svst_row(e); return s == (r ? r->charge : 4u); }
static int svst_stand(uint32_t e, uint32_t s) { const SvstRow *r; if (s > 31u) return 0; r = svst_row(e); return s == (r ? r->stand : 10u); }
static int svst_circ(uint32_t e, uint32_t s) { const SvstRow *r; if (s > 31u) return 0; r = svst_row(e); return (((r ? r->circ : 0x15500u) >> s) & 1u) != 0; }
static int svst_leave(uint32_t e, uint32_t s) { const SvstRow *r; if (s > 31u) return 0; r = svst_row(e); return (((r ? r->leave : 0x55600u) >> s) & 1u) != 0; }
static uint32_t svst_wake(uint32_t e, uint32_t s)   /* the input that wakes him; 0: he is awake */
{
    const SvstRow *r = s > 31u ? NULL : svst_row(e);
    if (r) return (r->idle >> s) & 1u ? 6u : 0u;
    return s == 1u || s == 2u ? 6u : s == 0u && !getenv("TT_VS_OLDSVW") ? 22u : 0u;
}
static int svst_kind_walks(uint32_t e) { const SvstRow *r = svst_row(e); return !r || r->circ; }   /* he circles: not a bomber nor an archer */

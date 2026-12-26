/* (AIM, 2026-12-21) "esta el enemigo detras tuyo y no se entera o ataca al aire": nobody turned a fighter toward his foe -- the
 * native turn is slow, and an orc whose hero stepped round him swung at where the hero had been. Shared by Survival and Conquest:
 * aim_turn() turns a fighter's facing (+0x60 right, +0x70 forward, as cqd25_face) toward his target by at most rate rad/s;
 * aim_behind() says whether e stands in h's back arc. The callers (svaim_frame, cqaim_frame) pick who turns.
 * TT_VS_OLDAIM=1: off. Log [AIM] every 20 s */
static int aim_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDAIM"); tt_dbg("[AIM] %s\n", v ? "on" : "off (TT_VS_OLDAIM)"); } return v; }
static unsigned aim_turns, aim_snaps, aim_backs, aim_senses;
/* (AIMYAW, 2026-12-22) our turns did not last: the game keeps a fighter's heading as a yaw (+0xE8, the wanted one +0x158: heading
 * less 90 degrees) and builds the matrix from it, so a facing written in the matrix alone was undone. jefes40, Amon Hen, 95 s: 44 of
 * 62 ordered blows lost, nearly all as they began, the orc swung back 100-175 degrees off. Tried live on 12 blows: with matrix and both
 * yaws written all 12 still faced the target at 300 ms; of 6 left as they were, 1. Every turn of ours goes through aim_face().
 * fx, fy: unit vector. TT_VS_OLDAIMYAW=1: the matrix alone, as before */
static int aimyaw_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDAIMYAW"); tt_dbg("[AIMYAW] %s\n", v ? "on" : "off (TT_VS_OLDAIMYAW)"); } return v; }
static void aim_face(uint32_t e, float fx, float fy)
{
    MEMF(e + 0x60u) = fy; MEMF(e + 0x64u) = -fx; MEMF(e + 0x70u) = fx; MEMF(e + 0x74u) = fy;
    if (aimyaw_on()) MEMF(e + 0xE8u) = MEMF(e + 0x158u) = remainderf(atan2f(fy, fx) - 1.5707963f, 6.2831853f);
}
static float aim_turn(uint32_t e, uint32_t t, uint32_t dt, float rate)
{
    float dx = MEMF(t + 0xF0u) - MEMF(e + 0xF0u), dy = MEMF(t + 0xF4u) - MEMF(e + 0xF4u), d = sqrtf(dx * dx + dy * dy);
    float fx = MEMF(e + 0x70u), fy = MEMF(e + 0x74u), a, w, df, ad, st;
    if (!(d >= 0.05f && d < 1e4f) || !(fx * fx + fy * fy > 1e-6f)) return 0.0f;
    a = atan2f(fy, fx); w = atan2f(dy, dx); df = remainderf(w - a, 6.2831853f); ad = fabsf(df);
    st = rate * (float)dt * 0.001f;
    if (ad > st) a += df > 0.0f ? st : -st; else a = w;
    aim_face(e, cosf(a), sinf(a));
    return ad > st ? ad - st : 0.0f;
}
static int aim_behind(uint32_t h, uint32_t e)   /* e in h's back arc (more than ~105 degrees off his facing) */
{
    float dx = MEMF(e + 0xF0u) - MEMF(h + 0xF0u), dy = MEMF(e + 0xF4u) - MEMF(h + 0xF4u), d = sqrtf(dx * dx + dy * dy);
    float fx = MEMF(h + 0x70u), fy = MEMF(h + 0x74u), fl = sqrtf(fx * fx + fy * fy);
    if (!(d > 0.05f) || !(fl > 1e-3f)) return 0;
    return (dx * fx + dy * fy) / (d * fl) < -0.25f;
}
static void aim_log(uint32_t now)
{
    static uint32_t lt;
    if (now - lt < 20000u) return;
    lt = now; tt_dbg("[AIM] t %u turns %u, faced at the blow %u, blows from behind %u, turned on player 1 near %u\n", now, aim_turns, aim_snaps, aim_backs, aim_senses);
}

/* (W10HUB, J36 2026-12-21) the Uruk graph (28 states) wake from state 10 never stuck: of 131 "still 8 s" CQVIA
 * samples that came after a CQXW10/CQW10ALL wake (j36 cq_r4/i4/r10f/i11), 119 were in state 10 again. The brain update
 * (0x55D20) clears inputs 5, 6 and 8 after every tick (mask 0x19CA08), so the "5,6" and the march's input 8, all sent in one
 * frame, met the brain still in 10: input 5 took it to the hub 8, the 8 was spent in 10 (no march from there), and the 6 lasted
 * one tick, so the hub dropped back to 10 (t45). The same in Survival: SVW10 sent 6 once and the B25 walk came 400 ms later.
 * Now the woken one is kept: input 6 every frame while he is on the hub (up to 1.5 s), and the march (CQ: input 8 + the move
 * order to the same point; SV: the chase of the hero) given again on the first frame he is on it; still in 10 after 150 ms,
 * the 5,6 once more with their bits cleared from the last tick (c+0x38) so they are new edges, as B25 did for 5.
 * TT_VS_OLDW10HUB=1: as before. Log [W10HUB] */
#define W10H_N 64
static struct { uint32_t e, c, hero, t0, tw; float p[3]; int walked, retry; } w10h[W10H_N];
static unsigned w10h_n[5];   /* noted, marched, retried, back in 10 after the march, ran out on the hub */
static uint32_t w10h_log_t;
static int w10h_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDW10HUB"); tt_dbg("[W10HUB] %s\n", v ? "on: the woken Uruk is held on the hub and marched from it" : "off"); } return v; }
static int w10h_uruk(uint32_t c) { uint32_t g; if (!coop_va_ok(c, 0x100u)) return 0; g = MEM32(c + 0x50u); return coop_va_ok(g, 0x180u) && MEM32(g + 0x170u) == 28u; }
static void w10h_note(uint32_t e, uint32_t c, const float *p, uint32_t hero, uint32_t now)   /* p: a march to a point (CQ); else the chase of hero (SV) */
{
    int i, k = -1;
    if (!w10h_on() || !w10h_uruk(c) || MEM32(c + 4u) != e) return;
    for (i = 0; i < W10H_N; ++i) { if (w10h[i].e == e) { k = i; break; } if (k < 0 && (!w10h[i].e || now - w10h[i].t0 > 3000u)) k = i; }
    if (k < 0) return;
    if (w10h[k].e == e && now - w10h[k].t0 < 1500u) { if (p) memcpy(w10h[k].p, p, sizeof w10h[k].p); w10h[k].hero = hero; return; }   /* already kept: the newer goal */
    memset(&w10h[k], 0, sizeof w10h[k]);
    w10h[k].e = e; w10h[k].c = c; w10h[k].hero = hero; w10h[k].t0 = now; if (p) memcpy(w10h[k].p, p, sizeof w10h[k].p);
    ++w10h_n[0];
}
static void w10h_frame(uint32_t now)
{
    int i;
    if (!w10h_on()) return;
    for (i = 0; i < W10H_N; ++i) { uint32_t e = w10h[i].e, c = w10h[i].c, s, in6 = 6u; static int lg;
        if (!e) continue;
        if (!coop_va_ok(c, 0x100u) || MEM32(e + 0x494u) != c || MEM32(c + 4u) != e || now - w10h[i].t0 > 1500u) {
            if (w10h[i].walked == 0 && coop_va_ok(c, 0x100u) && MEM32(c + 0x58u) == 8u) ++w10h_n[4];
            w10h[i].e = 0; continue; }
        s = MEM32(c + 0x58u);
        if (s == 8u) {
            tt_gcall(0x00055C70u, c + 0x20u, 1, &in6);   /* held: the hub stays while 6 is there */
            if (!w10h[i].walked && now != w10h[i].t0) {
                if (!w10h[i].hero) { uint32_t in8 = 8u, mv[9] = { 0, 0, 0, 0, 0, 0x40000000u, 0, 1u, 0 };   /* as cq33_move */
                    memcpy(mv, w10h[i].p, 3u * sizeof(float)); MEM32(c + 0x38u) &= ~0x100u;
                    tt_gcall(0x00055C70u, c + 0x20u, 1, &in8); tt_gcall(0x00053CC0u, c, 9, mv); }
                else ia1_chase(c, e, w10h[i].hero, 0, 1u);
                w10h[i].walked = 1; w10h[i].tw = now; ++w10h_n[1];
                if (lg++ < 60) tt_dbg("[W10HUB] t %u %08X on the hub %u ms after the wake: %s\n", now, e, now - w10h[i].t0, w10h[i].hero ? "chase the hero" : "march again"); }
        } else if (s == 10u || s == 9u) {
            if (w10h[i].walked) { ++w10h_n[3]; if (lg++ < 60) tt_dbg("[W10HUB] t %u %08X back in %u %u ms after the march\n", now, e, s, now - w10h[i].tw); w10h[i].e = 0; }
            else if (!w10h[i].retry && now - w10h[i].t0 >= 150u) { uint32_t in5 = 5u;
                MEM32(c + 0x38u) &= ~0x60u; tt_gcall(0x00055C70u, c + 0x20u, 1, &in5); tt_gcall(0x00055C70u, c + 0x20u, 1, &in6);
                w10h[i].retry = 1; ++w10h_n[2]; }
        } else if (w10h[i].walked && now - w10h[i].tw >= 300u) w10h[i].e = 0;   /* off the hub on his way */
    }
    if (now - w10h_log_t >= 30000u && w10h_n[0]) { w10h_log_t = now;
        tt_dbg("[W10HUB] t %u woken %u, marched from the hub %u, 5,6 again %u, back in 10 after the march %u, ran out on the hub %u\n",
            now, w10h_n[0], w10h_n[1], w10h_n[2], w10h_n[3], w10h_n[4]); }
}

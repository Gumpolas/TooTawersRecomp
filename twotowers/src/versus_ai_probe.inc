/* The128ReBits: block 5 traces, log only. (1) Each attack press of an opponent a CPU sees (vs_swing_t: any new press of
 * A, B, X or Y), classed by where the presser's blow could go: at the observer, at a third player within the presser's
 * reach (4 players), or at the air -- the old "his swing missed" decision is logged as old=1 and left untouched.
 * (2) TT_VS_B5SWEEP: player 1's CPU walks up to player 2 and presses one pad input per step, every other CPU idle; the game's
 * state machine inputs on player 1 (0x53090), his state and his displacement are logged for each, so no technique is
 * programmed from a guessed index. TT_VS_B5LOG: (1). */
static unsigned vs_b5_seen[3], vs_b5_old[3];
static void vs_b5_swing_seen(int me, int fi, float df, float reach, int old, uint32_t now)
{
    static const char *cls_nm[3] = { "air", "at_me", "at_other" };
    int n = vs_nslots(), p, near = -1, cls; uint32_t s, a; float hx, hy, hn, nd = 1e9f, ncos = 0, mcos = 0, rr;
    if (!getenv("TT_VS_B5LOG") || fi < 0 || fi >= n || me < 0 || me >= n) return;
    s = vs_actor(fi); if (s < 0x10000u) return;
    hx = MEMF(s + 0x70); hy = MEMF(s + 0x74); hn = sqrtf(hx * hx + hy * hy);
    for (p = 0; p < n; p++) { float dx, dy, d, c; a = vs_actor(p);
        if (p == fi || a < 0x10000u || vs_down_abs(p) || (int32_t)MEM32(a + 0x2FC) <= 0 || !vs4_foes(fi, p)) continue;
        dx = MEMF(a + 0xF0) - MEMF(s + 0xF0); dy = MEMF(a + 0xF4) - MEMF(s + 0xF4); d = sqrtf(dx * dx + dy * dy);
        c = hn > 1e-3f && d > 1e-3f ? (hx * dx + hy * dy) / (hn * d) : 1.0f;
        if (p == me) mcos = c;
        if (d < nd) { nd = d; near = p; ncos = c; } }
    rr = (n > 2 ? vs4_reach(fi) : reach) + (near >= 0 ? vs4_body(near) : 0.0f) + 1.0f;
    cls = near < 0 || nd >= rr ? 0 : near == me ? 1 : 2;
    vs_b5_seen[cls]++; if (old) vs_b5_old[cls]++;
    tt_dbg("[B5] SWINGSEEN t=%u P%d sees P%d d=%.2f reach=%.2f class=%s nearest=P%d nd=%.2f ncos=%.2f mycos=%.2f st=%u old=%d seen=%u/%u/%u old_by_class=%u/%u/%u\n",
           now, me + 1, fi + 1, df, reach, cls_nm[cls], near + 1, nd, ncos, mcos, MEM32(s + 0x408), old,
           vs_b5_seen[0], vs_b5_seen[1], vs_b5_seen[2], vs_b5_old[0], vs_b5_old[1], vs_b5_old[2]);
}

/* (2) the sweep: name, pad input, hold (ms), and a stick way relative to player 2 (0 none, 1 away, 2 to his left) */
enum { B5A = 1, B5B = 2, B5X = 4, B5Y = 8, B5BLK = 16, B5WHT = 32, B5LT = 64, B5RT = 128, B5L3 = 256, B5R3 = 512, B5UP = 1024, B5DN = 2048 };
static const struct { const char *nm; int in, hold, way, late, in2, at2; } vs_b5_steps[] = {
    { "A", B5A, 100, 0, 0 }, { "B", B5B, 100, 0, 0 }, { "X", B5X, 100, 0, 0 }, { "Y", B5Y, 100, 0, 0 },
    { "BLACK", B5BLK, 100, 0, 0 }, { "WHITE", B5WHT, 100, 0, 0 }, { "LT", B5LT, 100, 0, 0 }, { "RT", B5RT, 100, 0, 0 },
    { "L3", B5L3, 100, 0, 0 }, { "R3", B5R3, 100, 0, 0 }, { "DPAD_UP", B5UP, 100, 0, 0 }, { "DPAD_DOWN", B5DN, 100, 0, 0 },
    { "X_HOLD", B5X, 900, 0, 0 }, { "Y_HOLD", B5Y, 900, 0, 0 }, { "BLACK_HOLD", B5BLK, 900, 0, 0 }, { "RT_HOLD", B5RT, 900, 0, 0 },
    { "WHITE_LEFT", B5WHT, 600, 2, 0 }, { "WHITE_AWAY", B5WHT, 600, 1, 0 }, { "BLACK_AWAY", B5BLK, 300, 1, 0 }, { "X_AWAY", B5X, 300, 1, 0 },
    { "RT+A", B5RT | B5A, 600, 0, 150 }, { "RT+Y", B5RT | B5Y, 600, 0, 150 }, { "RT+B", B5RT | B5B, 600, 0, 150 },
    { "BLACK+A", B5BLK | B5A, 600, 0, 150 }, { "WHITE+A", B5WHT | B5A, 600, 0, 150 }, { "A+B", B5A | B5B, 100, 0, 0 }, { "A+Y", B5A | B5Y, 100, 0, 0 },
    { "X+Y", B5X | B5Y, 100, 0, 0 }, { "B+Y", B5B | B5Y, 100, 0, 0 }, { "LT+RT", B5LT | B5RT, 600, 0, 0 },
    /* (list 2, TT_VS_B5SWEEP=2: a second input at at2 ms, 100 ms long -- on him thrown down by the held fierce attack) */
    { "Y_HOLD>RT", B5Y, 900, 0, 0, B5RT, 1300 }, { "Y_HOLD>A", B5Y, 900, 0, 0, B5A, 1300 }, { "Y_HOLD>Y", B5Y, 900, 0, 0, B5Y, 1300 },
    { "Y_HOLD", B5Y, 900, 0, 0 }, { "Y_HOLD_400", B5Y, 400, 0, 0 }, { "Y_HOLD_1500", B5Y, 1500, 0, 0 },
    { "Y_HOLD>RT_EARLY", B5Y, 900, 0, 0, B5RT, 1000 }, { "B>RT", B5B, 100, 0, 0, B5RT, 700 }, { "Y>Y", B5Y, 100, 0, 0, B5Y, 350 },
};
#define VS_B5_NSTEP ((int)(sizeof vs_b5_steps / sizeof vs_b5_steps[0]))
#define VS_B5_LIST1 30
#define VS_B5_STEP_MS 3000u
static struct { int k, step, ninp, inp[24]; uint32_t st0, st_last, nst, sts[12]; float x0, y0; int32_t hp2; float meter0; } vs_b5_sw = { 0, -1 };
static float vs_b5_meter(void) { extern uint32_t coop_rec_addr; return coop_rec_addr ? MEMF(coop_rec_addr + 4) : -1.0f; }
static void vs_b5_inp(uint32_t a, uint32_t in)   /* from 0x53090: player 1's inputs while the sweep runs */
{
    int i; if (!getenv("TT_VS_B5SWEEP") || a < 0x10000u || vs_b5_sw.step < 0) return;
    if (in == 63u || in == 37u || in == 9u || in == 59u || in == 60u || in == 58u) return;
    if (a == vs_actor(1)) { tt_dbg("[B5SWEEP] t=%u step=%d P2 INP %u state %u hp %d\n", coop_now(), vs_b5_sw.step, in, MEM32(a + 0x408), (int32_t)MEM32(a + 0x2FC)); return; }
    if (a != coop_first_char) return;
    for (i = 0; i < vs_b5_sw.ninp; i++) if (vs_b5_sw.inp[i] == (int)in) return;
    if (vs_b5_sw.ninp < 24) vs_b5_sw.inp[vs_b5_sw.ninp++] = (int)in;
    tt_dbg("[B5SWEEP] t=%u step=%d %s INP %u state %u\n", coop_now(), vs_b5_sw.step, vs_b5_steps[vs_b5_sw.k].nm, in, MEM32(a + 0x408));
}
static int vs_b5_sweep_pad(CoopPad *o, int me, uint32_t now)
{
    static int last = -1; uint32_t a, f, elapsed, ph; int step, k, in; float dx, dy, d;
    if (!getenv("TT_VS_B5SWEEP")) return 0;
    if (me != 0) return 1;   /* (the others idle) */
    if (vs_state != 0) return 1;
    a = vs_actor(0); f = vs_actor(1); if (a < 0x10000u || f < 0x10000u) return 1;
    elapsed = now - vs_round_t0; if (elapsed < 1500u) return 1;
    step = (int)((elapsed - 1500u) / VS_B5_STEP_MS); ph = (elapsed - 1500u) % VS_B5_STEP_MS;
    k = atoi(getenv("TT_VS_B5SWEEP")) == 2 ? VS_B5_LIST1 + step % (VS_B5_NSTEP - VS_B5_LIST1) : step % VS_B5_LIST1;
    if (step != last) {
        if (last >= 0) { char b[160]; int i, l = 0; b[0] = 0;
            for (i = 0; i < vs_b5_sw.ninp && l < 150; i++) l += snprintf(b + l, sizeof b - l, "%s%d", i ? "," : "", vs_b5_sw.inp[i]);
            { char s[120]; int j, m = 0; s[0] = 0; for (j = 0; j < (int)vs_b5_sw.nst && m < 110; j++) m += snprintf(s + m, sizeof s - m, "%s%u", j ? ">" : "", vs_b5_sw.sts[j]);
              tt_dbg("[B5SWEEP] END step=%d name=%s inputs=%s states=%u>%s moved=%.2f toward=%.2f p2dmg=%d meter=%.2f->%.2f\n", last, vs_b5_steps[vs_b5_sw.k].nm, l ? b : "-",
                     vs_b5_sw.st0, m ? s : "-", hypotf(MEMF(a + 0xF0) - vs_b5_sw.x0, MEMF(a + 0xF4) - vs_b5_sw.y0),
                     ((MEMF(a + 0xF0) - vs_b5_sw.x0) * (MEMF(f + 0xF0) - vs_b5_sw.x0) + (MEMF(a + 0xF4) - vs_b5_sw.y0) * (MEMF(f + 0xF4) - vs_b5_sw.y0)) / fmaxf(.001f, hypotf(MEMF(f + 0xF0) - vs_b5_sw.x0, MEMF(f + 0xF4) - vs_b5_sw.y0)),
                     vs_b5_sw.hp2 - (int32_t)MEM32(f + 0x2FC), vs_b5_sw.meter0, vs_b5_meter()); } }
        last = step; vs_b5_sw.step = -1; vs_b5_sw.ninp = 0; vs_b5_sw.nst = 0;
    }
    dx = MEMF(f + 0xF0) - MEMF(a + 0xF0); dy = MEMF(f + 0xF4) - MEMF(a + 0xF4); d = hypotf(dx, dy);
    if (ph < 700u) {   /* (walk up to 2-3 units and face him) */
        if (d > 3.0f) vs_cpu_stick(o, dx, dy, 32767.0f); else if (d < 1.8f) vs_cpu_stick(o, -dx, -dy, 20000.0f);
        if (d > .001f && ph >= 500u) { MEMF(a + 0x60) = dy / d; MEMF(a + 0x64) = -dx / d; MEMF(a + 0x70) = dx / d; MEMF(a + 0x74) = dy / d; }
        return 1;
    }
    if (vs_b5_sw.step < 0) { vs_b5_sw.step = step; vs_b5_sw.k = k; vs_b5_sw.st0 = vs_b5_sw.st_last = MEM32(a + 0x408); vs_b5_sw.x0 = MEMF(a + 0xF0); vs_b5_sw.y0 = MEMF(a + 0xF4);
        vs_b5_sw.hp2 = (int32_t)MEM32(f + 0x2FC); vs_b5_sw.meter0 = vs_b5_meter();
        tt_dbg("[B5SWEEP] PRESS t=%u step=%d name=%s hold=%d d=%.2f state=%u p2state=%u meter=%.2f\n", now, step, vs_b5_steps[k].nm, vs_b5_steps[k].hold, d, vs_b5_sw.st0, MEM32(f + 0x408), vs_b5_sw.meter0); }
    { uint32_t st = MEM32(a + 0x408); if (st != vs_b5_sw.st_last) { vs_b5_sw.st_last = st; if (vs_b5_sw.nst < 12) vs_b5_sw.sts[vs_b5_sw.nst++] = st; } }
    if (ph - 700u < (uint32_t)vs_b5_steps[k].hold) {
        in = vs_b5_steps[k].in;
        if (vs_b5_steps[k].late && ph - 700u < (uint32_t)vs_b5_steps[k].late) in &= B5RT | B5BLK | B5WHT | B5LT;   /* (the held one first, the face button after) */
        if (in & B5A) o->analog[0] = 255; if (in & B5B) o->analog[1] = 255; if (in & B5X) o->analog[2] = 255; if (in & B5Y) o->analog[3] = 255;
        if (in & B5BLK) o->analog[4] = 255; if (in & B5WHT) o->analog[5] = 255; if (in & B5LT) o->analog[6] = 255; if (in & B5RT) o->analog[7] = 255;
        if (in & B5L3) o->buttons |= 0x40u; if (in & B5R3) o->buttons |= 0x80u; if (in & B5UP) o->buttons |= 0x01u; if (in & B5DN) o->buttons |= 0x02u;
        if (vs_b5_steps[k].way == 1) vs_cpu_stick(o, -dx, -dy, 32767.0f); else if (vs_b5_steps[k].way == 2) vs_cpu_stick(o, -dy, dx, 32767.0f);
    }
    if (vs_b5_steps[k].in2 && ph - 700u >= (uint32_t)vs_b5_steps[k].at2 && ph - 700u < (uint32_t)vs_b5_steps[k].at2 + 100u) {
        in = vs_b5_steps[k].in2;
        if (in & B5A) o->analog[0] = 255; if (in & B5Y) o->analog[3] = 255; if (in & B5RT) o->analog[7] = 255;
        if (ph - 700u < (uint32_t)vs_b5_steps[k].at2 + 17u) tt_dbg("[B5SWEEP] SECOND t=%u step=%d name=%s p2state=%u p2hp=%d\n", now, step, vs_b5_steps[k].nm, MEM32(f + 0x408), (int32_t)MEM32(f + 0x2FC));
    }
    return 1;
}

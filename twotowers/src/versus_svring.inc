/* (SVRING, 2026-12-22) the fight about a hero in Survival, measured blow by blow and orc by orc, and the ring round him.
 * The measure (always on, it changes nothing): each ordered blow (ct_blow) is followed 1.8 s: how far the hero was when it
 * began, how far when the weapon went live (+0x466) and whether it did reach him (sv_foe_dmg). Each orc within 9 u keeps the
 * time since his weapon was last live, and whether he stands still. Log [SVRING] every 10 s, one line a wave [SVRINGW], and with
 * TT_VS_BLOWTRACE=1 one line a blow [BLOW]. */
#define SVRG_N 64
static struct { uint32_t e, h, t0, live, hit; float d0, dl, dmin, ex, ey, hx, hy, el, hl; } svrg_b[SVRG_N];
static struct { unsigned blows, live, reach, hit, other, near_s, still, act, w[4]; uint32_t wmax; } svrg_m, svrg_w;   /* since the log / this wave */
static uint32_t svrg_ne[SV_MAXF], svrg_nt[SV_MAXF], svrg_st[SV_MAXF], svrg_mt[SV_MAXF]; static float svrg_px[SV_MAXF], svrg_py[SV_MAXF];
static void svrg_blow(uint32_t e, uint32_t h, uint32_t now)
{
    int i, k = -1; float dx, dy;
    for (i = 0; i < SVRG_N; ++i) { if (svrg_b[i].e == e) { if (now - svrg_b[i].t0 < 400u) return; k = i; break; } if (k < 0 && !svrg_b[i].e) k = i; }
    if (k < 0) return;
    dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u);
    memset(&svrg_b[k], 0, sizeof svrg_b[k]);
    svrg_b[k].e = e; svrg_b[k].h = h; svrg_b[k].t0 = now; svrg_b[k].d0 = svrg_b[k].dmin = sqrtf(dx * dx + dy * dy); svrg_b[k].dl = -1.0f;
    svrg_b[k].ex = MEMF(e + 0xF0u); svrg_b[k].ey = MEMF(e + 0xF4u); svrg_b[k].hx = MEMF(h + 0xF0u); svrg_b[k].hy = MEMF(h + 0xF4u);
    ++svrg_m.blows; ++svrg_w.blows;
}
static void svrg_hit(uint32_t e)   /* from sv_foe_dmg: his blow, shot or kick did reach a hero */
{
    int i;
    for (i = 0; i < SVRG_N; ++i) if (svrg_b[i].e == e) { if (!svrg_b[i].hit) { svrg_b[i].hit = 1; ++svrg_m.hit; ++svrg_w.hit; } return; }
    ++svrg_m.other; ++svrg_w.other;
}
static void svrg_near(int i, uint32_t e, float bd, uint32_t now)   /* the hunt's tick, each orc */
{
    float dx, dy;
    if (i < 0 || i >= SV_MAXF) return;
    if (svrg_ne[i] != e || bd >= 9.0f) { svrg_ne[i] = e; svrg_nt[i] = svrg_mt[i] = now; svrg_px[i] = MEMF(e + 0xF0u); svrg_py[i] = MEMF(e + 0xF4u); return; }
    dx = MEMF(e + 0xF0u) - svrg_px[i]; dy = MEMF(e + 0xF4u) - svrg_py[i];
    if (dx * dx + dy * dy > 0.25f || MEM8(e + 0x466u)) { svrg_mt[i] = now; svrg_px[i] = MEMF(e + 0xF0u); svrg_py[i] = MEMF(e + 0xF4u); }
    ++svrg_m.near_s; ++svrg_w.near_s;
    if (now - svrg_mt[i] > 1500u) { ++svrg_m.still; ++svrg_w.still; }
    if (now - svrg_nt[i] < 600000u) { if (now - svrg_nt[i] > svrg_m.wmax) svrg_m.wmax = now - svrg_nt[i]; if (now - svrg_nt[i] > svrg_w.wmax) svrg_w.wmax = now - svrg_nt[i]; }
}
static void svrg_frame(uint32_t now)
{
    static uint32_t log_t; static int wave = -1, tr = -1; static unsigned lines; int i;
    if (tr < 0) tr = getenv("TT_VS_BLOWTRACE") != NULL;
    if (sv_wave != wave) {
        if (wave > 0 && svrg_w.near_s) tt_dbg("[SVRINGW] wave %d: blows %u, live %u (%u within 3.6 u), reached him %u, other hits %u; near %u ticks, standing still %u %%; acts %u after <4 s %u, <8 s %u, <15 s %u, more %u; longest wait %u ms\n",
            wave, svrg_w.blows, svrg_w.live, svrg_w.reach, svrg_w.hit, svrg_w.other, svrg_w.near_s, 100u * svrg_w.still / svrg_w.near_s, svrg_w.act, svrg_w.w[0], svrg_w.w[1], svrg_w.w[2], svrg_w.w[3], svrg_w.wmax);
        wave = sv_wave; memset(&svrg_w, 0, sizeof svrg_w); }
    for (i = 0; i < sv_nf && i < SV_MAXF; ++i) {   /* his weapon live: his wait ends */
        uint32_t e = sv_f[i].e, w;
        if (!e || svrg_ne[i] != e || now == svrg_st[i] || !coop_va_ok(e, 0x530u) || !MEM8(e + 0x466u)) continue;
        w = now - svrg_nt[i]; svrg_st[i] = now; svrg_nt[i] = now;
        if (w < 500u) continue;   /* the same swing */
        w = w < 4000u ? 0u : w < 8000u ? 1u : w < 15000u ? 2u : 3u;
        ++svrg_m.act; ++svrg_m.w[w]; ++svrg_w.act; ++svrg_w.w[w];
    }
    for (i = 0; i < SVRG_N; ++i) {
        uint32_t e = svrg_b[i].e, h = svrg_b[i].h; float dx, dy, d;
        if (!e) continue;
        if (!coop_va_ok(e, 0x530u) || !coop_va_ok(h, 0x530u)) { svrg_b[i].e = 0; continue; }
        dx = MEMF(h + 0xF0u) - MEMF(e + 0xF0u); dy = MEMF(h + 0xF4u) - MEMF(e + 0xF4u); d = sqrtf(dx * dx + dy * dy);
        if (d < svrg_b[i].dmin) svrg_b[i].dmin = d;
        if (MEM8(e + 0x466u) && !svrg_b[i].live) {
            float a = MEMF(e + 0xF0u) - svrg_b[i].ex, b = MEMF(e + 0xF4u) - svrg_b[i].ey, p = MEMF(h + 0xF0u) - svrg_b[i].hx, q = MEMF(h + 0xF4u) - svrg_b[i].hy;
            svrg_b[i].live = now | 1u; svrg_b[i].dl = d; svrg_b[i].el = sqrtf(a * a + b * b); svrg_b[i].hl = sqrtf(p * p + q * q);
            ++svrg_m.live; ++svrg_w.live; if (d <= 3.6f) { ++svrg_m.reach; ++svrg_w.reach; } }
        if (now - svrg_b[i].t0 < 1800u) continue;
        if (tr && lines < 600u) { ++lines;
            tt_dbg("[BLOW] t %u wave %d e %08X kind %d from %.1f u: %s %u ms, %.1f u off (he went %.1f, the hero %.1f), nearest %.1f: %s\n", svrg_b[i].t0, sv_wave, e, (int)MEM32(e + 0x2F4u),
                svrg_b[i].d0, svrg_b[i].live ? "live after" : "never live", svrg_b[i].live ? svrg_b[i].live - svrg_b[i].t0 : 0u, svrg_b[i].dl, svrg_b[i].el, svrg_b[i].hl, svrg_b[i].dmin, svrg_b[i].hit ? "HIT" : "missed"); }
        svrg_b[i].e = 0;
    }
    if (now - log_t >= 10000u) { log_t = now;
        if (svrg_m.near_s) tt_dbg("[SVRING] t %u wave %d blows %u, live %u (%u within 3.6 u), reached him %u, other hits %u; near %u ticks, still %u %%; acts %u (<4 s %u <8 s %u <15 s %u more %u), longest wait %u ms\n",
            now, sv_wave, svrg_m.blows, svrg_m.live, svrg_m.reach, svrg_m.hit, svrg_m.other, svrg_m.near_s, 100u * svrg_m.still / svrg_m.near_s, svrg_m.act, svrg_m.w[0], svrg_m.w[1], svrg_m.w[2], svrg_m.w[3], svrg_m.wmax);
        memset(&svrg_m, 0, sizeof svrg_m); }
}

/* (SVROLE, 2026-12-22) what each kind is for, and an answer to how the hero plays. Included by versus_svvar.inc after versus_sv50b.inc.
 *   scout: goes round to the hero's back before he strikes; crossbow and archer: draw off when he comes within 5.5 u, three alive at
 *   most (four from round 31, versus_sv50r.inc); lesser orc: left alone by the hero he runs to the nearest of his own, then comes back;
 *   shield orc: an arrow at an orc behind him does half.
 *   The hero runs for 3 s: two orcs cut him off ahead. He shoots from afar: the orcs come in zigzag. He blocks three blows in 7 s: the
 *   next is a heavy one, with a notice, which a guard does not stop. He is under a quarter of his health: blows come closer together.
 * TT_VS_OLDSVROLE=1: as before. Log [SVROLE] */
enum { SVRL_NONE, SVRL_FLANK, SVRL_CUT, SVRL_BACK, SVRL_FLEE, SVRL_ZIG };
typedef struct { uint32_t e, st, end, walk, wait[6]; int32_t hp; int mode, side; float p[3]; } Svrl;
static Svrl svrl[SV_MAXF];
static struct { float x, y, vx, vy; uint32_t t, run, shot[2], blk[3], last_st, heavy_e, heavy_t, heavy_next; int heavy_swung; } svrl_h[2];
static unsigned svrl_n[6], svrl_cover, svrl_heavy, svrl_heavyhit;
static int svrole_on(void) { static int v = -1; if (v < 0) { v = !getenv("TT_VS_OLDSVROLE"); tt_dbg("[SVROLE] %s\n", v ? "on: flanks, cuts off, draws back, heavy blows" : "off (TT_VS_OLDSVROLE)"); } return v; }
static int svrl_hero_ok(int w) { uint32_t h = sv_hero(w); return coop_va_ok(h, 0x500u) && !(w && h == sv_hero(0)) && !coop_down[w] && !vs_fell[w] && (int32_t)MEM32(h + 0x2FCu) > 0; }
static int svrole_low(uint32_t h) { int32_t mx = (int32_t)MEM32(h + 0x300u), hp = (int32_t)MEM32(h + 0x2FCu); return svrole_on() && mx > 0 && hp > 0 && hp * 4 < mx; }
static int svrl_go(Svrl *s, uint32_t e, uint32_t c, int mode, uint32_t now, uint32_t ms, uint32_t wait)
{
    if (!svpmx_move(e, c, s->p)) return 0;
    if (s->mode != mode) {
        s->mode = mode; s->st = now; s->end = now + ms; s->wait[mode] = (now + ms + wait) | 1u; ++svrl_n[mode];
        if (svrl_n[mode] <= 12u || svrl_n[mode] % 25u == 0) { static const char *const nm[6] = { "", "goes round", "cuts him off", "draws back", "runs to his own", "zigzag" };
            tt_dbg("[SVROLE] t %u wave %d %08X (kind %d) %s to %.0f %.0f (n %u)\n", now, sv_wave, e, sv50r_kind(e), nm[mode], s->p[0], s->p[1], svrl_n[mode]); }
    }
    s->walk = now | 1u; return 1;
}
static int svrl_floor(float *p, float hz)
{
    float z; if (vs_union_walk(p[0], p[1]) != 1 || zona_reject(p[0], p[1], hz)) return 0;
    z = tt_vs_ground_below(p[0], p[1], hz + 3.0f, 9.0f); if (!(z == z) || fabsf(z - hz) > 5.0f) return 0;
    p[2] = z; return 1;
}
/* (sv_hunt, 4 a second) 1: he has something of his own to do now */
static int svrole_step(int i, uint32_t e, uint32_t c, uint32_t want, float bd, uint32_t now)
{
    Svrl *s; int k, w = want == sv_hero(1) && want != sv_hero(0) ? 1 : 0, j, m, live = 0; int32_t hp; float ex, ey, ez, hx, hy, hz;
    if (!svrole_on() || i < 0 || i >= SV_MAXF || e == sv_boss_e || sv50b_big(e) || MEM32(c + 4u) != e) return 0;
    k = sv50r_kind(e); if (k == 8 || k == 9) return 0;
    s = &svrl[i]; hp = (int32_t)MEM32(e + 0x2FCu);
    if (s->e != e) { memset(s, 0, sizeof *s); s->e = e; s->hp = hp; s->side = (e >> 4) & 1u ? 1 : -1; }
    ex = MEMF(e + 0xF0u); ey = MEMF(e + 0xF4u); ez = MEMF(e + 0xF8u); hx = MEMF(want + 0xF0u); hy = MEMF(want + 0xF4u); hz = MEMF(want + 0xF8u);
    if (hp < s->hp && s->hp - hp < 100000 && bd > 11.0f) {   /* an arrow from afar */
        int who = coop_lastdmg_who(e);
        if (who == w + 1) { svrl_h[w].shot[1] = svrl_h[w].shot[0]; svrl_h[w].shot[0] = now | 1u;
            if (k != 2 && hp > 0) for (j = 0; j < sv_nf; ++j) { uint32_t o = sv_f[j].e; float ox, oy, t, qx, qy;
                if (o == e || !sv_standing(o) || sv50r_kind(o) != 2) continue;
                ox = MEMF(o + 0xF0u) - ex; oy = MEMF(o + 0xF4u) - ey; if (ox * ox + oy * oy > 36.0f) continue;
                t = (ox * (hx - ex) + oy * (hy - ey)) / bd; if (t < 0.5f) continue;   /* between the two */
                qx = ox - (hx - ex) / bd * t; qy = oy - (hy - ey) / bd * t; if (qx * qx + qy * qy > 3.2f) continue;
                hp += (s->hp - hp) / 2; MEM32(e + 0x2FCu) = (uint32_t)hp;
                if (++svrl_cover <= 12u || svrl_cover % 25u == 0) tt_dbg("[SVROLE] t %u wave %d %08X behind the shield of %08X: half the arrow (n %u)\n", now, sv_wave, e, o, svrl_cover);
                break; } }
    }
    s->hp = hp;
    if ((MEM32(c) & 0x68000u) || MEM8(e + 0x466u) || (svrl_h[w].heavy_e == e)) { s->mode = SVRL_NONE; return svrl_h[w].heavy_e == e; }
    if (s->mode) {   /* on his way */
        float dx = s->p[0] - ex, dy = s->p[1] - ey;
        if ((int32_t)(now - s->end) >= 0 || dx * dx + dy * dy < 4.0f || (s->mode == SVRL_FLANK && bd < 3.4f) || (s->mode == SVRL_CUT && (bd < 6.0f || svrl_h[w].run < 500u))) {
            m = s->mode; s->mode = SVRL_NONE; ia1_forget(c); ia1_chase(c, e, want, 0, 0u);
            sv_chase25[i].t = now; sv_chase25[i].distance = bd;
            if (m != SVRL_BACK) return 0;   /* now at him; the archer's own step takes him over */
            return 0; }
        if (now - s->walk >= 900u) svrl_go(s, e, c, s->mode, now, 0, 0);
        sv_chase25[i].t = now; sv_chase25[i].distance = bd;
        return 1;
    }
#define SVRL_DUE(M) (!s->wait[M] || (int32_t)(now - s->wait[M]) >= 0)
    m = SVRL_NONE;
    if ((k == 12 || k == 13) && bd < 5.5f && SVRL_DUE(SVRL_BACK)) {
        if (svb5_place(e, want, 15.0f, 0, s->p) && svrl_go(s, e, c, SVRL_BACK, now, 2000u, 4500u)) m = SVRL_BACK;
    } else if (k == 1 && bd < 14.0f && SVRL_DUE(SVRL_FLEE) && sv_need - sv_kills > 5) {
        float b = 1e9f; uint32_t o = 0;
        for (j = 0; j < sv_nf; ++j) if (sv_f[j].e != e && sv_standing(sv_f[j].e)) { float dx = MEMF(sv_f[j].e + 0xF0u) - ex, dy = MEMF(sv_f[j].e + 0xF4u) - ey, d = dx * dx + dy * dy; ++live; if (d < b) { b = d; o = sv_f[j].e; } }
        if (live >= 3 && o && b > 121.0f && b < 3600.0f) { s->p[0] = MEMF(o + 0xF0u); s->p[1] = MEMF(o + 0xF4u); s->p[2] = MEMF(o + 0xF8u); if (svrl_go(s, e, c, SVRL_FLEE, now, 3500u, 12000u)) m = SVRL_FLEE; }
    } else if (svrl_h[w].run >= 3000u && bd > 8.0f && bd < 32.0f && (k == 0 || k == 3 || k == 5 || k == 6) && SVRL_DUE(SVRL_CUT)) {
        for (j = 0; j < SV_MAXF; ++j) if (svrl[j].mode == SVRL_CUT && (int32_t)(svrl[j].end - now) > 0) ++live;
        if (live < 2) { float v = sqrtf(svrl_h[w].vx * svrl_h[w].vx + svrl_h[w].vy * svrl_h[w].vy), r = v * 2.0f; if (r > 14.0f) r = 14.0f; if (r < 8.0f) r = 8.0f;
            if (v > 1.0f) { s->p[0] = hx + svrl_h[w].vx / v * r; s->p[1] = hy + svrl_h[w].vy / v * r; if (svrl_floor(s->p, hz) && svrl_go(s, e, c, SVRL_CUT, now, 2200u, 1500u)) m = SVRL_CUT; } }
    } else if (k == 5 && bd > 9.0f && bd < 30.0f && SVRL_DUE(SVRL_FLANK)) {
        float a = atan2f(MEMF(want + 0x74u), MEMF(want + 0x70u)) + 3.14159f + 0.7f * (float)s->side;
        s->p[0] = hx + 6.0f * cosf(a); s->p[1] = hy + 6.0f * sinf(a);
        if (svrl_floor(s->p, hz) && svrl_go(s, e, c, SVRL_FLANK, now, 5000u, 9000u)) m = SVRL_FLANK;
    } else if (svrl_h[w].shot[1] && now - svrl_h[w].shot[1] < 6000u && bd > 14.0f && bd < 42.0f && (k == 0 || k == 1 || k == 3 || k == 5 || k == 6) && SVRL_DUE(SVRL_ZIG)) {
        float ux = (hx - ex) / bd, uy = (hy - ey) / bd; s->side = -s->side;
        s->p[0] = ex + 6.0f * ux - 3.5f * uy * (float)s->side; s->p[1] = ey + 6.0f * uy + 3.5f * ux * (float)s->side;
        if (svrl_floor(s->p, ez) && fabsf(s->p[2] - ez) < 1.5f && vs_ray(ex, ey, ez + 1.0f, s->p[0], s->p[1], s->p[2] + 1.0f) >= 0.97f && svrl_go(s, e, c, SVRL_ZIG, now, 1300u, 0u)) m = SVRL_ZIG;
    }
#undef SVRL_DUE
    if (m) { sv_chase25[i].t = now; sv_chase25[i].distance = bd; }
    return m != SVRL_NONE;
}
/* every frame: how the heroes play, and the heavy blow */
static void svrole_frame(uint32_t now)
{
    int w, j; static uint32_t lt;
    if (!svrole_on()) return;
    if (now - lt >= 20000u) { lt = now; if (svrl_n[1] + svrl_n[2] + svrl_n[3] + svrl_n[4] + svrl_n[5] + svrl_heavy) tt_dbg("[SVROLE] t %u wave %d: flanks %u, cut off %u, drew back %u, fled %u, zigzags %u, shields %u, heavy %u hit %u\n", now, sv_wave, svrl_n[1], svrl_n[2], svrl_n[3], svrl_n[4], svrl_n[5], svrl_cover, svrl_heavy, svrl_heavyhit); }
    for (w = 0; w < 2; ++w) { uint32_t h, st, dt; float x, y;
        if (!svrl_hero_ok(w)) { memset(&svrl_h[w], 0, sizeof svrl_h[w]); continue; }
        h = sv_hero(w); st = MEM32(h + 0x408u); x = MEMF(h + 0xF0u); y = MEMF(h + 0xF4u);
        if (st == 18u && svrl_h[w].last_st != 18u) { svrl_h[w].blk[2] = svrl_h[w].blk[1]; svrl_h[w].blk[1] = svrl_h[w].blk[0]; svrl_h[w].blk[0] = now | 1u; }
        svrl_h[w].last_st = st;
        dt = now - svrl_h[w].t;
        if (!svrl_h[w].t || dt > 2000u) { svrl_h[w].t = now | 1u; svrl_h[w].x = x; svrl_h[w].y = y; svrl_h[w].run = 0; }
        else if (dt >= 400u) { float vx = (x - svrl_h[w].x) * 1000.0f / (float)dt, vy = (y - svrl_h[w].y) * 1000.0f / (float)dt, v2 = vx * vx + vy * vy;
            if (v2 > 12.0f && v2 < 900.0f) { svrl_h[w].run += dt; if (svrl_h[w].run > 6000u) svrl_h[w].run = 6000u; } else svrl_h[w].run = svrl_h[w].run > 2u * dt ? svrl_h[w].run - 2u * dt : 0;
            svrl_h[w].vx = vx; svrl_h[w].vy = vy; svrl_h[w].x = x; svrl_h[w].y = y; svrl_h[w].t = now | 1u; }
        if (svrl_h[w].heavy_e) { uint32_t e = svrl_h[w].heavy_e, c = coop_va_ok(e, 0x530u) ? MEM32(e + 0x494u) : 0, s = c ? MEM32(e + 0x408u) : 0, el = now - svrl_h[w].heavy_t; float dx, dy, d;
            if (!c || !sv_standing(e) || !coop_va_ok(c, 0x240u) || s == 2u || s == 5u || el > 2000u) { svrl_h[w].heavy_e = 0; continue; }   /* struck in time: no blow */
            dx = MEMF(e + 0xF0u) - x; dy = MEMF(e + 0xF4u) - y; d = sqrtf(dx * dx + dy * dy);
            if (!svrl_h[w].heavy_swung) { aim_turn(e, h, 16u, 9.0f);
                if (el >= 450u) { uint32_t in = 0x14u; svrl_h[w].heavy_swung = 1; MEM32(c + 0xA0u) = h; MEM32(c + 0x38u) &= ~(1u << 0x14); tt_gcall(0x00055C70u, c + 0x20u, 1, &in); } }
            if (el >= 1000u) { int hit = d < 4.0f && fabsf(MEMF(e + 0xF8u) - MEMF(h + 0xF8u)) < 2.0f;
                if (hit) { hit = svb5_strike(e, w, st == 18u || MEM32(h + 0x3D8u) == 18u ? 0.30f : 0.12f, 0, "heavy blow"); if (hit) ++svrl_heavyhit; }
                tt_dbg("[SVROLE] t %u wave %d heavy blow of %08X at P%d from %.1f u: %s (%u of %u)\n", now, sv_wave, e, w + 1, d, hit ? "hit" : "missed", svrl_heavyhit, svrl_heavy);
                svrl_h[w].heavy_e = 0; }
        } else if (svrl_h[w].blk[2] && now - svrl_h[w].blk[2] < 7000u && (!svrl_h[w].heavy_next || (int32_t)(now - svrl_h[w].heavy_next) >= 0)) {
            for (j = 0; j < sv_nf; ++j) { uint32_t e = sv_f[j].e, c; int k; float dx, dy;
                if (!sv_standing(e) || e == sv_boss_e || sv50b_big(e) || MEM8(e + 0x466u)) continue;
                k = sv50r_kind(e); if (k != 0 && k != 2 && k != 3 && k != 6 && k != 7) continue;
                c = MEM32(e + 0x494u); if (!coop_va_ok(c, 0x240u) || (MEM32(c) & 0x68000u)) continue;
                dx = MEMF(e + 0xF0u) - x; dy = MEMF(e + 0xF4u) - y; if (dx * dx + dy * dy > 12.0f) continue;
                svrl_h[w].heavy_e = e; svrl_h[w].heavy_t = now; svrl_h[w].heavy_swung = 0; svrl_h[w].heavy_next = (now + 8000u) | 1u; svrl_h[w].blk[0] = svrl_h[w].blk[1] = svrl_h[w].blk[2] = 0; ++svrl_heavy;
                svb5_say("HEAVY BLOW: DODGE IT", "GOLPE FUERTE: ESQUIVALO", 0xFF3060FFu, now);
                break; }
        }
    }
}

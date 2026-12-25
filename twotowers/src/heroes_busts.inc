/* (2.0.6) The menus' pictures of the playable characters: each one's head and shoulders, drawn from his own model in his
 * own stance -- the same light, the same framing and the same kind of backdrop for all of them, so a grid of thirty-two
 * reads as one set. Made while the game runs from the level files the player has (nothing of the game's is kept here).
 *
 * The model, both its parts where it has two (Lurtz, Saruman, Gandalf and the Nazgul: the face is in the second), skinned
 * to the first moment of the stance (slot 34, every set has it), or upright where the stance hides the face; turned so that the head, not the feet, looks at the
 * viewer at the angle asked for; no weapon, it would cross the face. The square is a share of his height, its top a
 * little above the crown. The numbers below were set by eye on a sheet of the thirty-two.
 *
 * TT_VS_OLDPORT=1: the pictures as they were (heroes.c, tt_vs_portrait_pixels_n). */
typedef struct {
    const char *name;
    unsigned char grp;       /* the backdrop's colour (s_bust_col) */
    float turn, side;        /* the head's angle (radians, - the other way), the square's side in his heights */
    float dy;                /* the square moved up (sides) */
    float expo;              /* the exposure; 0: from the picture's own brightness */
    int bone; float above;   /* the head's bone and how far above it the square's top is (sides); -1: the skeleton's highest, the crown */
    int upright;             /* 1: as the model stands, not in the stance (the ones who crouch or look over a shoulder hid their faces) */
} Bust;
static const Bust s_busts[] = {
    { "aragorn", 0, .45f, .27f, 0, 0, -1, 0 }, { "legolas", 0, .45f, .27f, 0, 0, -1, 0 }, { "gimli", 0, .45f, .27f, 0, 0, -1, 0, 1 },
    { "isildur", 0, .45f, .27f, 0, 0, -1, 0 }, { "boromir", 0, .45f, .27f, 0, 0, -1, 0 }, { "frodo", 0, .45f, .27f, 0, 1.25f, -1, 0 },
    { "gandalf", 1, .45f, .32f, 0, 1.1f, -1, 0, 1 }, { "gandalfwhite", 1, .45f, .25f, -.20f, .9f, -1, 0, 1 }, { "saruman", 1, -.45f, .25f, 0, 0, -1, 0 },
    { "eomer", 2, .45f, .27f, 0, 0, -1, 0, 1 }, { "rohanwarrior", 2, .4f, .27f, 0, 1.15f, -1, 0, 1 }, { "rohanarcher", 2, -.55f, .27f, 0, 1.15f, -1, 0, 1 },
    { "elrond", 2, .45f, .27f, 0, 0, -1, 0 }, { "elvenwarrior", 2, .45f, .27f, 0, 0, -1, 0 }, { "elfarcher", 2, -.55f, .27f, 0, 0, -1, 0 },
    { "lurtz", 3, .4f, .27f, 0, 1.9f, -1, 0 }, { "uruk", 3, .45f, .27f, 0, 0, -1, 0, 1 }, { "urukcap", 3, .4f, .27f, 0, 1.6f, -1, 0, 1 },
    { "urukhai", 3, .45f, .27f, 0, 1.5f, -1, 0, 1 }, { "urukarcher", 3, -.45f, .27f, 0, 1.8f, -1, 0, 1 }, { "scout", 3, .45f, .27f, 0, 1.0f, -1, 0, 1 },
    { "bomber", 3, .45f, .34f, 0, 1.5f, 39, .33f, 1 },
    { "sauron", 4, .4f, .32f, 0, 2.0f, -1, 0 }, { "nazgul", 4, .4f, .30f, 0, 1.0f, -1, 0 }, { "orc", 4, .45f, .27f, 0, 0, -1, 0, 1 },
    { "orcmelee", 4, .45f, .27f, 0, 0, -1, 0, 1 }, { "goblin", 4, .35f, .27f, 0, 1.2f, -1, 0, 1 }, { "goblinshield", 4, .2f, .27f, 0, 0, -1, 0, 1 },
    { "orcarcher", 4, .4f, .27f, 0, 0, -1, 0, 1 },
    { "troll", 5, .45f, .42f, 0, 1.3f, 50, .36f }, { "troll2", 5, -.45f, .42f, 0, 0, 50, .36f }, { "ent", 5, .35f, .40f, 0, 1.5f, 14, .50f },
};
static const float s_bust_col[6][3] = {   /* the Fellowship's gold, the wizards' blue, Rohan's and the elves' green, Isengard, Mordor's red, the giants' stone */
    { 150, 112, 52 }, { 96, 122, 160 }, { 74, 122, 78 }, { 120, 96, 70 }, { 150, 54, 38 }, { 92, 104, 112 } };

/* his texture as fig_tex, and the swizzled 32-bit one of Aragorn and Gimli */
static uint32_t *bust_tex(const unsigned char *T, size_t tl, int *w, int *h)
{
    uint32_t *p, x, y;
    if (tl < 0x88 || (rd32(T, 0xC) & 0xFF) != 0x09) return fig_tex(T, tl, w, h);
    *w = (int)rd32(T, 4); *h = (int)rd32(T, 8);
    if (*w < 4 || *h < 4 || *w > 1024 || *h > 1024 || 0x80 + (size_t)*w * *h * 4 > tl || !(p = (uint32_t *)malloc((size_t)*w * *h * 4))) return NULL;
    for (y = 0; y < (uint32_t)*h; y++) for (x = 0; x < (uint32_t)*w; x++) p[y * (uint32_t)*w + x] = rd32(T, 0x80 + 4 * swz_index(x, y, (uint32_t)*w, (uint32_t)*h)) & 0xFFFFFFu;
    return p;
}
static int bust_find(const unsigned char *f, size_t fl, uint32_t key, int type, uint32_t *off, uint32_t *end)
{
    uint32_t ty;   /* (the retail heroes' own files have them under the second number) */
    return (res_find(f, fl, key, type, off, end, &ty) || res_find(f, fl, key, type == 150 ? 1100 : type == 100 ? 1050 : 1150, off, end, &ty)) && *end > *off && *end <= fl;
}
typedef struct { float p[3], n[3], u, v; } BustV;
#define BUST_MAX 256   /* the picture's largest side, twice over for smooth edges */
/* one triangle, normals and texture by the pixel; img: r, g, b floats a pixel (r < 0: nothing there) */
static void bust_tri(const BustV *a, const BustV *b, const BustV *c, int W, float *img, float *zb, const uint32_t *tex, int tw, int th, const float *col, int holes)
{
    static const float key[3] = { -.5004f, -.7206f, .4804f }, rim[3] = { .7499f, .4500f, .4799f };   /* the light: before him, from his right and above; the edge's, from behind */
    const BustV *q[3]; float den, minx, maxx, miny, maxy; int x, y, x0, x1, y0, y1, k;
    q[0] = a; q[1] = b; q[2] = c;
    den = (b->p[2] - c->p[2]) * (a->p[0] - c->p[0]) + (c->p[0] - b->p[0]) * (a->p[2] - c->p[2]);
    if (!(fabsf(den) > 1e-9f)) return;
    minx = fminf(a->p[0], fminf(b->p[0], c->p[0])); maxx = fmaxf(a->p[0], fmaxf(b->p[0], c->p[0]));
    miny = fminf(a->p[2], fminf(b->p[2], c->p[2])); maxy = fmaxf(a->p[2], fmaxf(b->p[2], c->p[2]));
    if (!(maxx >= 0 && minx <= W && maxy >= 0 && miny <= W)) return;
    x0 = (int)fmaxf(0, floorf(minx)); x1 = (int)fminf((float)(W - 1), ceilf(maxx)); y0 = (int)fmaxf(0, floorf(miny)); y1 = (int)fminf((float)(W - 1), ceilf(maxy));
    for (y = y0; y <= y1; y++) for (x = x0; x <= x1; x++) {
        float gx = x + .5f, gy = y + .5f, w[3], z = 0, n[3] = { 0, 0, 0 }, u = 0, v = 0, l, r, len, *o = img + 3 * (y * W + x); uint32_t t; int tx, ty;
        w[0] = ((b->p[2] - c->p[2]) * (gx - c->p[0]) + (c->p[0] - b->p[0]) * (gy - c->p[2])) / den;
        w[1] = ((c->p[2] - a->p[2]) * (gx - c->p[0]) + (a->p[0] - c->p[0]) * (gy - c->p[2])) / den;
        w[2] = 1 - w[0] - w[1];
        if (w[0] < 0 || w[1] < 0 || w[2] < 0) continue;
        for (k = 0; k < 3; k++) z -= w[k] * q[k]->p[1];
        if (z <= zb[y * W + x]) continue;
        for (k = 0; k < 3; k++) { n[0] += w[k] * q[k]->n[0]; n[1] += w[k] * q[k]->n[1]; n[2] += w[k] * q[k]->n[2]; u += w[k] * q[k]->u; v += w[k] * q[k]->v; }
        u -= floorf(u); v -= floorf(v);
        tx = (int)(u * tw); ty = (int)(v * th); if (tx >= tw) tx = tw - 1; if (ty >= th) ty = th - 1; if (tx < 0) tx = 0; if (ty < 0) ty = 0;
        t = tex[ty * tw + tx] & 0xFFFFFFu;
        if (holes && !t) continue;   /* (the Ent's leaves: the texture's clear dots) */
        len = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]); if (len < 1e-6f) len = 1e-6f;
        l = (n[0] * key[0] + n[1] * key[1] + n[2] * key[2]) / len; r = (n[0] * rim[0] + n[1] * rim[1] + n[2] * rim[2]) / len;
        l = .42f + .78f * (l > 0 ? l : 0); r = r > 0 ? r * r * .55f : 0;
        for (k = 0; k < 3; k++) { float tc = (float)((t >> (16 - 8 * k)) & 255u); o[k] = tc * l + r * col[k] * (.35f + tc / 255.0f); }
        zb[y * W + x] = z;
    }
}
/* character g's bust, N x N (128 at most) linear, opaque, into out; 0: it could not be made */
static int bust_pixels(int g, int N, uint32_t *out)
{
    static float P[128][3], BT[128][3]; static Quat BW[128], BL[128], SK[128]; static int par[128];
    const Bust *bu = NULL; const float *col;
    unsigned char *f = NULL, *f2 = NULL; const unsigned char *M, *S, *rec; uint32_t *tex = NULL; BustV *V = NULL; float *img = NULL, *zb = NULL;
    size_t fl = 0, fl2 = 0, ml, sl; char hp[700];
    uint32_t mo, me, ao, ae, to, te, np, at, k, i, j, total = 0, base[8], cnt[8], pat[8];
    int nb, nbp, hb = 0, tw = 0, th = 0, W = N * 2, ok = 0, x, y, c2; float zlo = 1e9f, zhi = -1e9f, hgt, sd, top, x0, y0, yaw, cs, sn, h[3], fd[3], d[3] = { 0, -1, 0 }, expo;
    if (g < 0 || N < 16 || W > BUST_MAX) return 0;
    for (k = 0; k < sizeof s_busts / sizeof s_busts[0]; k++) if (!strcmp(s_busts[k].name, s_skins[g].name)) bu = &s_busts[k];
    if (!bu || !s_skins[g].src || !host_path(s_skins[g].src, hp, sizeof hp) || !(f = read_all(hp, &fl))) return 0;
    col = s_bust_col[bu->grp];
    if (!bust_find(f, fl, s_skins[g].mesh, 100, &mo, &me) || !bust_find(f, fl, s_skins[g].tex, 300, &to, &te)) goto done;
    if (bust_find(f, fl, s_skins[g].anim, 150, &ao, &ae)) { S = f + ao; sl = ae - ao; }
    else if (host_path(W("04BALIN1.bfa"), hp, sizeof hp) && (f2 = read_all(hp, &fl2)) != NULL && bust_find(f2, fl2, s_skins[g].anim, 150, &ao, &ae)) { S = f2 + ao; sl = ae - ao; }   /* (Helm's Deep's troll: the cave troll's set) */
    else goto done;
    M = f + mo; ml = me - mo;
    if (ml < 0x54 || sl < 0x54 || (nb = rt_binds(S, sl, par, BW, BL)) <= 0) goto done;
    /* the stance */
    { uint32_t ns = rd16(S, 6), atab = rd32(S, 0x10), slot = 34, ro = 0;
      if (atab + 4 * ns > sl) goto done;
      if (slot < ns) ro = rd32(S, atab + 4 * slot);
      for (slot = 0; !ro && slot < ns; slot++) ro = rd32(S, atab + 4 * slot);
      if (!ro || ro + 0x24 > sl) goto done;
      rec = S + ro;
      s_rt_pose_new = 1;   /* (the block may be where the last character's was) */
      nbp = rt_pose(S, sl, rec, sl - ro, 0.0f, P); s_rt_pose_new = 1;
      if (nbp != nb) goto done; }
    { uint32_t m3 = 0x40 + rd32(S, 0x40 + 0xC);
      for (i = 0; i < (uint32_t)nb; i++) {
          for (c2 = 0; c2 < 3; c2++) { uint32_t v = rd32(S, m3 + i * 128 + 64 + 48 + 4 * (uint32_t)c2); memcpy(&BT[i][c2], &v, 4); }
          SK[i] = qnormq(qmulq(s_pose_Q[i], qconj(BW[i])));
          if (bu->upright) { memcpy(P[i], BT[i], sizeof P[i]); SK[i] = qnormq(qmulq(BW[i], qconj(BW[i]))); }
          if (BT[i][2] > BT[hb][2]) hb = (int)i;
      } }
    if (bu->bone >= 0 && bu->bone < nb) hb = bu->bone;
    /* the parts: a table of them, each its own vertices or the first one's */
    np = rd32(M, 0x2C); if (!np || np > 8) goto done;
    for (k = 0, at = 0x30; k < np; k++) {
        uint32_t c;
        if (at + 0x24 > ml) goto done;
        c = rd32(M, at + 0x20); if (c > 256 || at + 0x24 + 2 * c > ml) goto done;
        pat[k] = at; cnt[k] = rd32(M, at); base[k] = total;
        if (k && (at + 4 + rd32(M, at + 8) != 0x34 + rd32(M, 0x38) && (uint64_t)at + 4 + rd32(M, at + 8) + (uint64_t)cnt[k] * 48 <= ml)) total += cnt[k];
        else if (k) { cnt[k] = cnt[0]; base[k] = 0; }
        else { if ((uint64_t)0x34 + rd32(M, 0x38) + (uint64_t)cnt[0] * 48 > ml) goto done; total += cnt[0]; }
        if (total > 65536u) goto done;
        at = (at + 0x24 + 2 * c + 3) & ~3u;
    }
    if (!total || !(V = (BustV *)calloc(total, sizeof *V)) || !(img = (float *)malloc((size_t)W * W * 3 * sizeof(float))) || !(zb = (float *)malloc((size_t)W * W * sizeof(float))) || !(tex = bust_tex(f + to, te - to, &tw, &th))) goto done;
    for (k = 0; k < np; k++) {
        int s2b[256]; uint32_t c = rd32(M, pat[k] + 0x20), vo = pat[k] + 4 + rd32(M, pat[k] + 8);
        if (k && base[k] == 0) continue;
        for (i = 0; i < 256; i++) s2b[i] = -1;
        for (i = 0; i < c; i++) s2b[M[pat[k] + 0x24 + 2 * i + 1]] = M[pat[k] + 0x24 + 2 * i];
        for (i = 0; i < cnt[k]; i++) {
            const unsigned char *v = M + vo + i * 48; BustV *o = &V[base[k] + i]; float p[3], n[3], sw[4], ws = 0;
            memcpy(p, v, 12); memcpy(n, v + 12, 12); memcpy(&o->u, v + 24, 4); memcpy(&o->v, v + 28, 4); memcpy(sw, v + 32, 16);
            if (p[2] < zlo) zlo = p[2];
            if (p[2] > zhi) zhi = p[2];
            for (j = 0; j < 2; j++) {
                float dd[3], r[3], rn[3], wt = sw[2 * j + 1]; int b;
                if (!(wt > 0) || !(sw[2 * j] >= 0 && sw[2 * j] < 768)) continue;
                b = s2b[(int)(sw[2 * j] + .5f) / 3]; if (b < 0 || b >= nb) continue;
                for (c2 = 0; c2 < 3; c2++) dd[c2] = p[c2] - BT[b][c2];
                qrotv(SK[b], dd, r); qrotv(SK[b], n, rn);
                for (c2 = 0; c2 < 3; c2++) { o->p[c2] += wt * (r[c2] + P[b][c2]); o->n[c2] += wt * rn[c2]; }
                ws += wt;
            }
            if (ws > 0) for (c2 = 0; c2 < 3; c2++) o->p[c2] /= ws;
            else { memcpy(o->p, p, 12); memcpy(o->n, n, 12); }
        }
    }
    if (!((hgt = zhi - zlo) > 0)) goto done;
    /* turned to the viewer by where the head looks */
    qrotv(SK[hb], d, fd); yaw = bu->turn - atan2f(fd[0], -fd[1]); cs = cosf(yaw); sn = sinf(yaw);
    for (i = 0; i < total; i++) {
        float a = V[i].p[0], b = V[i].p[1]; V[i].p[0] = cs * a - sn * b; V[i].p[1] = sn * a + cs * b;
        a = V[i].n[0]; b = V[i].n[1]; V[i].n[0] = cs * a - sn * b; V[i].n[1] = sn * a + cs * b;
        a = sqrtf(V[i].n[0] * V[i].n[0] + V[i].n[1] * V[i].n[1] + V[i].n[2] * V[i].n[2]); if (a > 1e-6f) { V[i].n[0] /= a; V[i].n[1] /= a; V[i].n[2] /= a; }
    }
    h[0] = cs * P[hb][0] - sn * P[hb][1]; h[1] = sn * P[hb][0] + cs * P[hb][1]; h[2] = P[hb][2];
    sd = bu->side * hgt; top = -1e9f;
    for (i = 0; i < total; i++) if (fabsf(V[i].p[0] - h[0]) < .10f * hgt && V[i].p[2] > h[2] - .06f * hgt && V[i].p[2] < h[2] + .16f * hgt && V[i].p[2] > top) top = V[i].p[2];
    if (top < -1e8f) top = h[2];
    x0 = h[0] - sd * .5f; y0 = (bu->bone >= 0 ? h[2] + bu->above * sd : top + .09f * sd) + bu->dy * sd;
    for (i = 0; i < total; i++) { V[i].p[0] = (V[i].p[0] - x0) / sd * W; V[i].p[2] = (y0 - V[i].p[2]) / sd * W; }   /* (x and z are the picture's now) */
    for (i = 0; i < (uint32_t)(W * W); i++) { zb[i] = -1e9f; img[3 * i] = -1; }
    for (k = 0; k < np; k++) {
        uint32_t ni = rd32(M, pat[k] + 0x18), io = pat[k] + 0x1C + rd32(M, pat[k] + 0x1C); int holes = !strcmp(bu->name, "ent");
        if ((uint64_t)io + (uint64_t)ni * 2 > ml) continue;
        for (j = 2; j < ni; j++) {
            uint32_t a = rd16(M, io + 2 * (j - 2)), b = rd16(M, io + 2 * (j - 1)), c = rd16(M, io + 2 * j);
            if (a == b || b == c || a == c || a >= cnt[k] || b >= cnt[k] || c >= cnt[k]) continue;
            bust_tri(&V[base[k] + a], &V[base[k] + b], &V[base[k] + c], W, img, zb, tex, tw, th, col, holes);
        }
    }
    /* the exposure: the figure's upper part to one brightness for all, or his own number */
    { double sum = 0; int n = 0;
      for (y = 0; y < (int)(W * .62f); y++) for (x = 0; x < W; x++) { const float *o = img + 3 * (y * W + x); if (o[0] >= 0) { sum += .3f * o[0] + .59f * o[1] + .11f * o[2]; n++; } }
      if (n < W) goto done;   /* (nobody in the picture) */
      expo = bu->expo > 0 ? bu->expo : (float)(80.0 / (sum / n > 1 ? sum / n : 1)); if (expo < .8f) expo = .8f; if (expo > 2.0f) expo = 2.0f; }
    for (y = 0; y < N; y++) for (x = 0; x < N; x++) {
        float a[3] = { 0, 0, 0 }; int q; uint32_t px = 0xFF000000u;
        for (q = 0; q < 4; q++) {
            int ix = 2 * x + (q & 1), iy = 2 * y + (q >> 1); const float *o = img + 3 * (iy * W + ix);
            float dx = ((float)ix / W - .5f) / .62f, dy = ((float)iy / W - .42f) / .72f, gl = 1 - (dx * dx + dy * dy), sh = ((float)iy / W - .72f) / .28f;
            static const float bg[3] = { 15, 14, 17 };
            gl = gl > 0 ? powf(gl, 1.4f) : 0; sh = sh > 0 ? 1 - .45f * powf(sh > 1 ? 1 : sh, 1.5f) : 1;
            for (c2 = 0; c2 < 3; c2++) {
                float v = o[0] < 0 ? bg[c2] + col[c2] * (.10f + .62f * gl) : expo > 1 ? 255 * (1 - expf(-o[c2] * expo / 255 * 1.35f)) / .74076f : o[c2] * expo;
                v *= sh; a[c2] += v > 255 ? 255 : v < 0 ? 0 : v;
            }
        }
        for (c2 = 0; c2 < 3; c2++) px |= (uint32_t)(a[c2] * .25f) << (16 - 8 * c2);
        out[y * N + x] = px;
    }
    ok = 1;
    tt_dbg("[VS] picture for %s: his bust, %d x %d (exposure %.2f)\n", s_skins[g].name, N, N, expo);
done:
    free(f); free(f2); free(V); free(img); free(zb); free(tex);
    return ok;
}

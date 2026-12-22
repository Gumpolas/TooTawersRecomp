/*
 * nv2a_sw3d.inc -- software 3D for the pushbuffer executor.
 *
 * Included by nv2a_pb_exec.c (it uses that file's state and helpers).
 *
 * The 2D path draws batches whose positions are already in pixels. Anything a
 * title runs through a vertex program (every XDK title's 3D, and many 2D
 * passes too) arrives in object space and used to be skipped. This file:
 *
 *   - captures the transform state: vertex program slots (0x0B00), constants
 *     (0x0B80), execution mode (0x1E94), the composite matrix (0x0680);
 *   - interprets NV2A vertex program microcode per vertex (MAC + ILU pairs,
 *     a0.x relative addressing, r12 = oPos);
 *   - clips against w > 0 in homogeneous screen space, culls, and rasterises
 *     with a private depth buffer and perspective-correct attributes;
 *   - shades each pixel with the NV2A register combiners (up to 8 general
 *     stages plus the final combiner) over four texture stages, then alpha
 *     test, depth write, blend equation/factors and colour write mask.
 *
 * After the XDK's own postamble, oPos.xyz is already in window coordinates
 * (divided by w) and oPos.w is the clip-space w -- the NV2A rasterises window
 * coordinates directly. So (x*w, y*w, z*w, w) is linear in clip space, which
 * is what clipping and perspective-correct interpolation need, without
 * knowing the viewport.
 *
 * ponytail: no stencil buffer (stencil-tested passes are skipped), no
 * mipmapping, dependent/dot-product texture shader modes sample as plain 2D,
 * point sprites and lines are not drawn.
 */

#include <math.h>
#if defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#else
static inline unsigned long long __rdtsc(void) { unsigned long long v; __asm__ __volatile__("mrs %0, cntvct_el0" : "=r"(v)); return v; }   /* (arm64: the timer's count) */
#endif

/* (1.9.5) Where the render thread's time goes, for the log's [PERFRT] line:
 * processor cycles (rdtsc, a few ns a reading) per phase of a draw. */
enum { PT_SETUP, PT_WALK, PT_FETCH, PT_STAGES, PT_TEX, PT_SUBMIT, PT_BATCH, PT_RAW, PT_VPC, PT_TARGETS, PT_FLUSH, PT_CONSTS, PT_INLINE, PT_INDICES, PT_N };
static unsigned long long g_pt[PT_N];
static unsigned g_pt_raw_n, g_pt_old_n;
/* (1.9.5) only when asked (RECOMP_PERFRT=1): reading the processor's clock
 * a dozen times a draw, and twice for every constant upload, was a few
 * percent of the render thread's time on its own */
static int g_pt_on = -1;
static int pt_on_init(void) { const char *e = getenv("RECOMP_PERFRT"); g_pt_on = e && *e && *e != '0'; return g_pt_on; }
#define PT_ON() (g_pt_on > 0 || (g_pt_on < 0 && pt_on_init()))
#define PT_T0(v) unsigned long long v = PT_ON() ? __rdtsc() : 0
#define PT_ADD(i, v) ((void)(g_pt_on > 0 ? (g_pt[i] += __rdtsc() - (v)) : 0))

#include "nv2a_copy.h"
/* (1.9.5) what changed since the last draw (pb_note_change, nv2a_pb_exec.c) */
#define CHG_CONST  1u
#define CHG_STATE  2u
#define CHG_ACTION 4u
static uint32_t s_chg = CHG_STATE | CHG_ACTION;
static uint32_t s_last_chg = CHG_STATE;   /* (s_chg as the current draw found it) */
static uint32_t s_mlast[0x800], s_mseen[0x800 / 32];
static uint32_t s_chg_n[3];   /* draws: nothing changed, only constants, more */
static int s_vpc_dirty = 1;   /* (1.9.5) a vertex-program constant changed since they were last sent */
static uint32_t s_vp_gen = 1; /* (1.9.5) bumped when the program, its start or the mode changes */
/* (1.9.5) which kinds of state changed since the textures and combiners were
 * last bound (gpu_bind_stages may then keep what it bound) */
#define GRP_TEX   1u
#define GRP_COMB  2u
#define GRP_OTHER 4u
#define GRP_RUN   8u   /* (1.9.5) a new pushbuffer run: only linear textures are checked again then */
static uint32_t s_grp = GRP_TEX | GRP_COMB | GRP_OTHER;
static uint32_t s_grp_su = GRP_TEX | GRP_COMB | GRP_OTHER;   /* (the same, for sw3d_batch's own set-up) */
#define GRP_SET(g) do { uint32_t g_ = (g); s_grp |= g_; s_grp_su |= g_; } while (0)
static uint32_t grp_of(uint32_t m)
{
    if (m >= 0x1B00 && m < 0x1C00) return GRP_TEX;
    if ((m >= 0x0260 && m < 0x0290) || (m >= 0x0A60 && m < 0x0AE0) || (m >= 0x1E40 && m < 0x1E80) || (m >= 0x09C0 && m < 0x09D0)
        || m == 0x029C || m == 0x02A4 || m == 0x02A8 || m == 0x0300 || m == 0x033C || m == 0x0340) return GRP_COMB;
    if ((m >= 0x1720 && m < 0x17C0) || (m >= 0x0B00 && m < 0x0C00) || (m >= 0x1E90 && m < 0x1EA8)) return 0;   /* vertex arrays, program, constants */
    if (m >= 0x0304 && m < 0x0400) return 0;   /* (1.9.5) blend, depth, stencil, cull, clip: nothing the stages read */
    return GRP_OTHER;
}

static int gpu_on(void);
static void gpu_batch(void);
static inline int ifloor(float x) { int i = (int)x; return i - (x < (float)i); }

#define NV097_SET_TRANSFORM_PROGRAM        0x0B00   /* ..0x0B7C */
#define NV097_SET_TRANSFORM_CONSTANT       0x0B80   /* ..0x0BFC */
#define NV097_SET_TRANSFORM_EXECUTION_MODE 0x1E94
#define NV097_SET_TRANSFORM_PROGRAM_LOAD   0x1E9C
#define NV097_SET_TRANSFORM_PROGRAM_START  0x1EA0
#define NV097_SET_TRANSFORM_CONSTANT_LOAD  0x1EA4
#define NV097_SET_COMPOSITE_MATRIX         0x0680   /* 16 floats */
#define NV097_SET_ALPHA_TEST_ENABLE        0x0300
#define NV097_SET_CULL_FACE_ENABLE         0x0308
#define NV097_SET_DEPTH_TEST_ENABLE        0x030C
#define NV097_SET_ALPHA_FUNC               0x033C
#define NV097_SET_ALPHA_REF                0x0340
#define NV097_SET_DEPTH_FUNC               0x0354
#define NV097_SET_DEPTH_MASK               0x035C
#define NV097_SET_CULL_FACE                0x039C
#define NV097_SET_FRONT_FACE               0x03A0
#define NV097_ARRAY_ELEMENT32              0x1808

#define VP_SLOTS  136
#define VP_CONSTS 192

static struct {
    uint32_t prog[VP_SLOTS][4];
    float    c[VP_CONSTS][4];
    uint32_t load_slot, load_word, start;
    uint32_t c_load, c_comp;
    uint32_t mode;                 /* 0 fixed, 2 program */
    float    composite[16];
    int      alpha_test, cull_enable, depth_test, depth_mask;
    uint32_t alpha_func, alpha_ref, depth_func, cull_face, front_face;
    uint32_t color_mask, blend_eq, blend_color, stencil_test;
    uint32_t st_wmask, st_func, st_ref, st_mask, st_fail, st_zfail, st_zpass;
    /* register combiners */
    uint32_t c_icw[8], c_ocw[8], a_icw[8], a_ocw[8], factor0[8], factor1[8];
    uint32_t comb_ctl, spec_fog0, spec_fog1, shader_prog, fog_color, fog_enable, fog_mode;
    float    fog_params[3];
    int      comb_seen;            /* the title has programmed the combiners */
    /* stats */
    uint32_t batches, verts, tris_in, tris_culled, tris_clipped, tris_out;
    uint64_t pixels;
} s_3d = { .depth_mask = 1, .depth_func = 0x203, .alpha_func = 0x207,
           .cull_face = 0x405, .front_face = 0x901,
           .color_mask = 0x01010101u, .blend_eq = 0x8006,
           .st_wmask = 0xFF, .st_func = 0x207, .st_mask = 0xFF,
           .st_fail = 0x1E00, .st_zfail = 0x1E00, .st_zpass = 0x1E00 };

/* Texture-shader dot-product state (kept out of s_3d: captures). */
static uint32_t s_dot_map, s_other_in;
static float *s_zbuf;
static uint8_t *s_sbuf;
static int s_zclear_forced;
static uint32_t s_zbuf_w, s_zbuf_h;
static float s_clip_min, s_clip_max;   /* SET_CLIP_MIN/MAX: window z range (not in s_3d: captures) */
static uint32_t s_zeta_offset;      /* SET_SURFACE_ZETA_OFFSET */
static uint32_t s_zbuf_zeta;        /* the zeta surface s_zbuf stands for */
static int s_zbuf_dirty;
static uint32_t s_zeta_pitch, s_zbuf_zpitch;

static void sw3d_zbuf_clear(void)
{
    uint32_t w = s_gpu.clip_x + s_gpu.clip_w, h = s_gpu.clip_y + s_gpu.clip_h, i;
    if (!w || !h) return;
    if (!s_zbuf || w > s_zbuf_w || h > s_zbuf_h) {
        free(s_zbuf);
        s_zbuf_w = w < 640 ? 640 : w;
        s_zbuf_h = h < 480 ? 480 : h;
        s_zbuf = (float *)malloc(sizeof(float) * s_zbuf_w * s_zbuf_h);
        free(s_sbuf);
        s_sbuf = (uint8_t *)calloc(s_zbuf_w * s_zbuf_h, 1);
        if (!s_zbuf || !s_sbuf) { s_zbuf_w = s_zbuf_h = 0; return; }
    }
    {
        /* The clear value the title set (SET_ZSTENCIL_CLEAR_VALUE, 0x1D8C),
         * in the units oPos.z arrives in: Z24S8 keeps depth in the top 24
         * bits. A title with an inverted depth range (GEQUAL, cleared to 0)
         * depends on this. */
        uint32_t zv = s_cb_scratch[0];
        float z = (((s_gpu.format >> 4) & 0xF) == 1) ? (float)(zv & 0xFFFF) : (float)(zv >> 8);
        if (s_zclear_forced) z = INFINITY;
        for (i = 0; i < s_zbuf_w * s_zbuf_h; i++)
            s_zbuf[i] = z;
    }
}

/* A vertex program that only copies v0/v1/v2 to oPos/oD0/oT0 is the XDK's
 * screen-space pass (UI, video). Those batches keep the fast 2D path. */
static void sw3d_sbuf_clear(void)
{
    if (!s_sbuf) sw3d_zbuf_clear();
    if (s_sbuf) memset(s_sbuf, s_cb_scratch[0] & 0xFF, (size_t)s_zbuf_w * s_zbuf_h);
}

static int stencil_pass(uint8_t v)
{
    uint32_t a = s_3d.st_ref & s_3d.st_mask, b = v & s_3d.st_mask;
    switch (s_3d.st_func & 0xF) {
    case 0: return 0;
    case 1: return a <  b;
    case 2: return a == b;
    case 3: return a <= b;
    case 4: return a >  b;
    case 5: return a != b;
    case 6: return a >= b;
    default: return 1;
    }
}

static void stencil_op(uint8_t *p, uint32_t op)
{
    uint8_t v = *p, n = v;
    switch (op) {
    case 0x0000: n = 0; break;
    case 0x1E01: n = (uint8_t)s_3d.st_ref; break;
    case 0x1E02: n = v == 0xFF ? 0xFF : v + 1; break;
    case 0x1E03: n = v == 0 ? 0 : v - 1; break;
    case 0x150A: n = (uint8_t)~v; break;
    case 0x8507: n = (uint8_t)(v + 1); break;
    case 0x8508: n = (uint8_t)(v - 1); break;
    default: return;                       /* KEEP */
    }
    *p = (uint8_t)((v & ~s_3d.st_wmask) | (n & s_3d.st_wmask));
}

static int sw3d_program_mode(void)
{
    uint32_t pc, len = 0;
    if (s_3d.mode != 2) return 0;
    /* Every programmed batch goes through the full pipeline (combiners,
     * blend equations, masks, stencil); the 2D path approximated them and
     * The Two Towers' post passes came out black. RECOMP_FAST_2D restores
     * the old split for the pass-through program. */
    { static int all3d = -1; if (all3d < 0) all3d = getenv("RECOMP_ALL_3D") != NULL; if (all3d) return 1; }
    for (pc = s_3d.start; pc < VP_SLOTS && len < 8; pc++) {
        len++;
        if ((s_3d.prog[pc][3] & 1)) break;
    }
    if (len > 3) return 1;
    /* A screen-space pass the 2D path cannot draw as asked: stencil-masked,
     * a non-additive blend equation or a partial colour mask (The Two
     * Towers' shadow pass: a full-screen quad, stencil != 0, reverse
     * subtract, colour from a combiner factor -- drawn by the 2D path it
     * painted the whole screen dark grey). */
    if (s_3d.stencil_test || s_3d.blend_eq != 0x8006 || s_3d.color_mask != 0x01010101u)
        return 1;
    /* The 2D path draws texel-or-vertex-colour with plain alpha blending.
     * Keep it only for that: one textured stage, T0 or T0*V0, and blending
     * off or SRC_ALPHA/INV_SRC_ALPHA (movies, the loading screen, most of
     * the HUD). Fills from combiner constants, depth-as-texture passes and
     * anything else take the full pipeline. */
    {
        const uint32_t *r = &s_tex_reg[0];
        int tex0 = ((r[3] >> 30) & 1) && r[0] && (s_3d.shader_prog & 0x1F) == 1;
        int simple_comb = !s_3d.comb_seen
            || ((s_3d.comb_ctl & 0xFF) == 1 && (s_3d.c_icw[0] == 0x08040000u || s_3d.c_icw[0] == 0x08200000u)
                && (s_3d.spec_fog0 == 0x0000000Cu || (!s_3d.spec_fog0 && !s_3d.spec_fog1)));
        int simple_blend = !s_gpu.blend_enable || (s_gpu.blend_sfactor == 0x302 && s_gpu.blend_dfactor == 0x303);
        /* ...and only for a big texture: a movie frame or a full-screen
         * copy. Small HUD quads are cheap in the full pipeline, and there the
         * vertex colour tints them (the health bar is green over red). */
        uint32_t cf = (r[1] >> 8) & 0xFF;
        uint32_t area = tex_size_from_format(cf) ? (1u << ((r[1] >> 20) & 0xF)) * (1u << ((r[1] >> 24) & 0xF))
                                                 : (r[7] >> 16) * (r[7] & 0xFFFF);
        return !(tex0 && simple_comb && simple_blend && area >= 512u * 256u);
    }
}

/* Returns 1 if `method` belongs to this file. */
static int sw3d_method(uint32_t method, uint32_t param)
{
    float f;
    memcpy(&f, &param, 4);

    if (method >= NV097_SET_TRANSFORM_PROGRAM && method < NV097_SET_TRANSFORM_PROGRAM + 0x80) {
        if (s_3d.load_slot < VP_SLOTS) {
            s_3d.prog[s_3d.load_slot][s_3d.load_word] = param;
            if (++s_3d.load_word == 4) { s_3d.load_word = 0; s_3d.load_slot++; }
        }
        return 1;
    }
    if (method >= NV097_SET_TRANSFORM_CONSTANT && method < NV097_SET_TRANSFORM_CONSTANT + 0x80) {
        if (s_3d.c_load < VP_CONSTS) {
            s_3d.c[s_3d.c_load][s_3d.c_comp] = f;
            s_vpc_dirty = 1;
            if (++s_3d.c_comp == 4) { s_3d.c_comp = 0; s_3d.c_load++; }
        }
        return 1;
    }
    if (method >= NV097_SET_COMPOSITE_MATRIX && method < NV097_SET_COMPOSITE_MATRIX + 0x40) {
        s_3d.composite[(method - NV097_SET_COMPOSITE_MATRIX) / 4] = f;
        return 1;
    }
    if (method >= 0x0260 && method < 0x0280) { s_3d.a_icw[(method - 0x0260) / 4] = param; s_3d.comb_seen = 1; return 1; }
    if (method >= 0x0A60 && method < 0x0A80) { s_3d.factor0[(method - 0x0A60) / 4] = param; return 1; }
    if (method >= 0x0A80 && method < 0x0AA0) { s_3d.factor1[(method - 0x0A80) / 4] = param; return 1; }
    if (method >= 0x0AA0 && method < 0x0AC0) { s_3d.a_ocw[(method - 0x0AA0) / 4] = param; return 1; }
    if (method >= 0x0AC0 && method < 0x0AE0) { s_3d.c_icw[(method - 0x0AC0) / 4] = param; s_3d.comb_seen = 1; return 1; }
    if (method >= 0x1E40 && method < 0x1E60) { s_3d.c_ocw[(method - 0x1E40) / 4] = param; return 1; }
    if (method >= 0x09C0 && method < 0x09CC) { memcpy(&s_3d.fog_params[(method - 0x09C0) / 4], &param, 4); return 1; }
    switch (method) {
    case NV097_SET_TRANSFORM_EXECUTION_MODE: s_3d.mode = param & 3; return 1;
    case NV097_SET_TRANSFORM_PROGRAM_LOAD:   s_3d.load_slot = param; s_3d.load_word = 0; return 1;
    case NV097_SET_TRANSFORM_PROGRAM_START:  s_3d.start = param; return 1;
    case NV097_SET_TRANSFORM_CONSTANT_LOAD:  s_3d.c_load = param; s_3d.c_comp = 0; return 1;
    case 0x1E98: return 1;                       /* PROGRAM_CXT_WRITE_EN */
    case NV097_SET_ALPHA_TEST_ENABLE: s_3d.alpha_test = param != 0; return 1;
    case NV097_SET_CULL_FACE_ENABLE:  s_3d.cull_enable = param != 0; return 1;
    case NV097_SET_DEPTH_TEST_ENABLE: s_3d.depth_test = param != 0; return 1;
    case NV097_SET_ALPHA_FUNC:        s_3d.alpha_func = param; return 1;
    case NV097_SET_ALPHA_REF:         s_3d.alpha_ref = param & 0xFF; return 1;
    case NV097_SET_DEPTH_FUNC:        s_3d.depth_func = param; return 1;
    case NV097_SET_DEPTH_MASK:        s_3d.depth_mask = param != 0; return 1;
    case NV097_SET_CULL_FACE:         s_3d.cull_face = param; return 1;
    case NV097_SET_FRONT_FACE:        s_3d.front_face = param; return 1;
    case 0x0358: s_3d.color_mask = param; return 1;        /* SET_COLOR_MASK */
    case 0x0394: s_clip_min = f; return 1;
    case 0x0398: s_clip_max = f; return 1;
    case 0x0214: s_zeta_offset = param; return 1;          /* SET_SURFACE_ZETA_OFFSET */
    case 0x020C: s_zeta_pitch = param >> 16; return 0;     /* SET_SURFACE_PITCH: the executor wants it too */
    case 0x0350: s_3d.blend_eq = param; return 1;          /* SET_BLEND_EQUATION */
    case 0x034C: s_3d.blend_color = param; return 1;       /* SET_BLEND_COLOR */
    case 0x032C: s_3d.stencil_test = param != 0; return 1; /* SET_STENCIL_TEST_ENABLE */
    case 0x0360: s_3d.st_wmask = param & 0xFF; return 1;
    case 0x0364: s_3d.st_func = param; return 1;
    case 0x0368: s_3d.st_ref = param & 0xFF; return 1;
    case 0x036C: s_3d.st_mask = param & 0xFF; return 1;
    case 0x0370: s_3d.st_fail = param; return 1;
    case 0x0374: s_3d.st_zfail = param; return 1;
    case 0x0378: s_3d.st_zpass = param; return 1;
    case 0x0288: s_3d.spec_fog0 = param; return 1;         /* COMBINER_SPECULAR_FOG_CW0 */
    case 0x028C: s_3d.spec_fog1 = param; return 1;         /* COMBINER_SPECULAR_FOG_CW1 */
    case 0x1E60: s_3d.comb_ctl = param; return 1;          /* COMBINER_CONTROL */
    case 0x1E70: s_3d.shader_prog = param; return 1;       /* SHADER_STAGE_PROGRAM */
    case 0x1E74: s_dot_map = param; return 1;              /* DOT_RGBMAPPING */
    case 0x1E78: s_other_in = param; return 1;             /* SHADER_OTHER_STAGE_INPUT */
    case 0x02A4: s_3d.fog_enable = param != 0; return 1;   /* FOG_ENABLE */
    case 0x029C: s_3d.fog_mode = param; return 1;          /* FOG_MODE */
    case 0x02A8: s_3d.fog_color = param; return 1;         /* FOG_COLOR (ABGR) */
    default: return 0;
    }
}

/* ---------------- vertex program interpreter ---------------- */

#define VF(t, dw, pos, len) (((t)[dw] >> (pos)) & ((1u << (len)) - 1u))

enum { MAC_NOP, MAC_MOV, MAC_MUL, MAC_ADD, MAC_MAD, MAC_DP3, MAC_DPH, MAC_DP4,
       MAC_DST, MAC_MIN, MAC_MAX, MAC_SLT, MAC_SGE, MAC_ARL };
enum { ILU_NOP, ILU_MOV, ILU_RCP, ILU_RCC, ILU_RSQ, ILU_EXP, ILU_LOG, ILU_LIT };

#define VP_OUTS 13   /* 0 pos, 3 D0, 4 D1, 5 fog, 6 pts, 7 B0, 8 B1, 9-12 T0-T3 */

static void vp_fetch(const uint32_t *t, uint32_t mux, uint32_t r, int neg,
                     uint32_t sx, uint32_t sy, uint32_t sz, uint32_t sw,
                     float R[16][4], float (*in)[4], float (*out)[4],
                     int a0, float o[4])
{
    const float *s;
    float tmp[4] = {0, 0, 0, 1};
    switch (mux) {
    case 1: s = (r == 12) ? out[0] : R[r]; break;
    case 2: s = in[VF(t, 1, 9, 4)]; break;
    case 3: {
        int ci = (int)VF(t, 1, 13, 8);
        if (VF(t, 3, 1, 1)) ci += a0;
        s = (ci >= 0 && ci < VP_CONSTS) ? s_3d.c[ci] : tmp;
        break;
    }
    default: s = tmp; break;
    }
    o[0] = s[sx]; o[1] = s[sy]; o[2] = s[sz]; o[3] = s[sw];
    if (neg) { o[0] = -o[0]; o[1] = -o[1]; o[2] = -o[2]; o[3] = -o[3]; }
}

static void vp_mask_write(float *d, const float v[4], uint32_t mask)
{
    if (mask & 8) d[0] = v[0];
    if (mask & 4) d[1] = v[1];
    if (mask & 2) d[2] = v[2];
    if (mask & 1) d[3] = v[3];
}

static int vp_run(float (*in)[4], float (*out)[4])
{
    float R[16][4];
    int a0 = 0, n = 0;
    uint32_t pc, i;

    memset(R, 0, sizeof R);
    for (i = 0; i < VP_OUTS; i++) {
        out[i][0] = out[i][1] = out[i][2] = 0.0f;
        out[i][3] = 1.0f;
    }
    out[3][0] = out[3][1] = out[3][2] = 1.0f;     /* unwritten diffuse: white */

    for (pc = s_3d.start; pc < VP_SLOTS && n < VP_SLOTS; pc++, n++) {
        const uint32_t *t = s_3d.prog[pc];
        uint32_t ilu = VF(t, 1, 25, 3), mac = VF(t, 1, 21, 4);
        float A[4], B[4], C[4], m[4] = {0, 0, 0, 0}, l[4] = {0, 0, 0, 0};
        uint32_t mac_mask = VF(t, 3, 24, 4), out_r = VF(t, 3, 20, 4);
        uint32_t ilu_mask = VF(t, 3, 16, 4), o_mask = VF(t, 3, 12, 4);
        uint32_t orb = VF(t, 3, 11, 1), oaddr = VF(t, 3, 3, 8), omux = VF(t, 3, 2, 1);

        vp_fetch(t, VF(t, 2, 26, 2), VF(t, 2, 28, 4), VF(t, 1, 8, 1),
                 VF(t, 1, 6, 2), VF(t, 1, 4, 2), VF(t, 1, 2, 2), VF(t, 1, 0, 2),
                 R, in, out, a0, A);
        vp_fetch(t, VF(t, 2, 11, 2), VF(t, 2, 13, 4), VF(t, 2, 25, 1),
                 VF(t, 2, 23, 2), VF(t, 2, 21, 2), VF(t, 2, 19, 2), VF(t, 2, 17, 2),
                 R, in, out, a0, B);
        vp_fetch(t, VF(t, 3, 28, 2), (VF(t, 2, 0, 2) << 2) | VF(t, 3, 30, 2), VF(t, 2, 10, 1),
                 VF(t, 2, 8, 2), VF(t, 2, 6, 2), VF(t, 2, 4, 2), VF(t, 2, 2, 2),
                 R, in, out, a0, C);

        switch (mac) {
        case MAC_MOV: memcpy(m, A, sizeof m); break;
        case MAC_MUL: for (i = 0; i < 4; i++) m[i] = A[i] * B[i]; break;
        case MAC_ADD: for (i = 0; i < 4; i++) m[i] = A[i] + C[i]; break;
        case MAC_MAD: for (i = 0; i < 4; i++) m[i] = A[i] * B[i] + C[i]; break;
        case MAC_DP3: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2]; break;
        case MAC_DPH: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2] + B[3]; break;
        case MAC_DP4: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2] + A[3]*B[3]; break;
        case MAC_DST: m[0] = 1.0f; m[1] = A[1] * B[1]; m[2] = A[2]; m[3] = B[3]; break;
        case MAC_MIN: for (i = 0; i < 4; i++) m[i] = A[i] < B[i] ? A[i] : B[i]; break;
        case MAC_MAX: for (i = 0; i < 4; i++) m[i] = A[i] > B[i] ? A[i] : B[i]; break;
        case MAC_SLT: for (i = 0; i < 4; i++) m[i] = A[i] <  B[i] ? 1.0f : 0.0f; break;
        case MAC_SGE: for (i = 0; i < 4; i++) m[i] = A[i] >= B[i] ? 1.0f : 0.0f; break;
        case MAC_ARL: a0 = (int)floorf(A[0] + 0.001f); break;
        default: break;
        }

        switch (ilu) {
        case ILU_MOV: memcpy(l, C, sizeof l); break;
        case ILU_RCP: l[0] = l[1] = l[2] = l[3] = 1.0f / C[0]; break;
        case ILU_RCC: {
            float r = 1.0f / C[0];
            float ar = fabsf(r);
            if (ar < 5.42101e-20f) ar = 5.42101e-20f;
            else if (ar > 1.884467e+19f) ar = 1.884467e+19f;
            r = (r < 0 || (r == 0 && signbit(r))) ? -ar : ar;
            l[0] = l[1] = l[2] = l[3] = r;
            break;
        }
        case ILU_RSQ: l[0] = l[1] = l[2] = l[3] = 1.0f / sqrtf(fabsf(C[0])); break;
        case ILU_EXP: {
            float fl = floorf(C[0]);
            l[0] = exp2f(fl); l[1] = C[0] - fl; l[2] = exp2f(C[0]); l[3] = 1.0f;
            break;
        }
        case ILU_LOG: {
            float x = fabsf(C[0]);
            if (x == 0.0f) { l[0] = l[2] = -INFINITY; l[1] = 1.0f; }
            else { float e = floorf(log2f(x)); l[0] = e; l[1] = x / exp2f(e); l[2] = log2f(x); }
            l[3] = 1.0f;
            break;
        }
        case ILU_LIT: {
            float nl = C[0] > 0 ? C[0] : 0, nh = C[1] > 0 ? C[1] : 0;
            float p = C[3]; if (p < -127.9961f) p = -127.9961f; if (p > 127.9961f) p = 127.9961f;
            l[0] = 1.0f; l[1] = nl; l[2] = (C[0] > 0) ? powf(nh, p) : 0.0f; l[3] = 1.0f;
            break;
        }
        default: break;
        }

        if (mac && mac != MAC_ARL && mac_mask && out_r < 16 && out_r != 12)
            vp_mask_write(R[out_r], m, mac_mask);
        if (ilu && ilu_mask) {
            uint32_t d = mac ? 1 : out_r;
            if (d < 16 && d != 12)
                vp_mask_write(R[d], l, ilu_mask);
        }
        if (o_mask) {
            const float *v = omux ? l : m;
            if (orb) {
                if (oaddr < VP_OUTS) vp_mask_write(out[oaddr], v, o_mask);
            } else if (oaddr < VP_CONSTS) {
                vp_mask_write(s_3d.c[oaddr], v, o_mask); s_vpc_dirty = 1;
            }
        }
        if (VF(t, 3, 0, 1))
            return 1;
    }
    return 0;
}

/* ---------------- decoded vertex program ----------------
 *
 * vp_run decodes every bit field of every instruction for every vertex.
 * The program only changes between batches, so it is decoded once into
 * VpIns and the per-vertex loop just executes (vp_run_fast). The decode is
 * re-validated per batch by comparing the program words it came from, which
 * also covers capture replays that restore s_3d wholesale.
 * RECOMP_VP_SLOW=1 uses the old interpreter. */
typedef struct {
    uint8_t mux, reg, neg, rel;
    uint8_t sw[4];
    int16_t ci;
} VpSrc;
typedef struct {
    uint8_t mac, ilu, mac_mask, out_r, ilu_mask, o_mask, orb, oaddr, omux, final;
    VpSrc s[3];
} VpIns;
static VpIns s_vpd[VP_SLOTS];
static uint32_t s_vpd_src[VP_SLOTS][4];
static uint32_t s_vpd_start = 0xFFFFFFFFu, s_vpd_len;
static int s_vpd_cwrite;          /* the program writes constants: not thread-safe */
static uint32_t s_vpd_rev = 1;

static void vp_dec_src(VpSrc *d, const uint32_t *t, uint32_t mux, uint32_t r, int neg,
                       uint32_t sx, uint32_t sy, uint32_t sz, uint32_t sw)
{
    d->mux = (uint8_t)mux; d->reg = (uint8_t)r; d->neg = (uint8_t)neg;
    d->sw[0] = (uint8_t)sx; d->sw[1] = (uint8_t)sy; d->sw[2] = (uint8_t)sz; d->sw[3] = (uint8_t)sw;
    d->ci = (int16_t)VF(t, 1, 13, 8); d->rel = (uint8_t)VF(t, 3, 1, 1);
    if (mux == 2) d->reg = (uint8_t)VF(t, 1, 9, 4);
}

/* Decode (or re-validate) the program for the current batch. */
static void vp_decode(void)
{
    uint32_t pc, n = 0;
    if (s_vpd_start == s_3d.start && s_vpd_len &&
        s_3d.start + s_vpd_len <= VP_SLOTS &&
        !memcmp(s_vpd_src, s_3d.prog[s_3d.start], s_vpd_len * 16))
        return;
    s_vpd_cwrite = 0;
    for (pc = s_3d.start; pc < VP_SLOTS; pc++, n++) {
        const uint32_t *t = s_3d.prog[pc];
        VpIns *I = &s_vpd[n];
        memcpy(s_vpd_src[n], t, 16);
        I->ilu = (uint8_t)VF(t, 1, 25, 3); I->mac = (uint8_t)VF(t, 1, 21, 4);
        I->mac_mask = (uint8_t)VF(t, 3, 24, 4); I->out_r = (uint8_t)VF(t, 3, 20, 4);
        I->ilu_mask = (uint8_t)VF(t, 3, 16, 4); I->o_mask = (uint8_t)VF(t, 3, 12, 4);
        I->orb = (uint8_t)VF(t, 3, 11, 1); I->oaddr = (uint8_t)VF(t, 3, 3, 8); I->omux = (uint8_t)VF(t, 3, 2, 1);
        I->final = (uint8_t)VF(t, 3, 0, 1);
        vp_dec_src(&I->s[0], t, VF(t, 2, 26, 2), VF(t, 2, 28, 4), VF(t, 1, 8, 1),
                   VF(t, 1, 6, 2), VF(t, 1, 4, 2), VF(t, 1, 2, 2), VF(t, 1, 0, 2));
        vp_dec_src(&I->s[1], t, VF(t, 2, 11, 2), VF(t, 2, 13, 4), VF(t, 2, 25, 1),
                   VF(t, 2, 23, 2), VF(t, 2, 21, 2), VF(t, 2, 19, 2), VF(t, 2, 17, 2));
        vp_dec_src(&I->s[2], t, VF(t, 3, 28, 2), (VF(t, 2, 0, 2) << 2) | VF(t, 3, 30, 2), VF(t, 2, 10, 1),
                   VF(t, 2, 8, 2), VF(t, 2, 6, 2), VF(t, 2, 4, 2), VF(t, 2, 2, 2));
        if (I->o_mask && !I->orb) s_vpd_cwrite = 1;
        if (I->final) { n++; break; }
    }
    s_vpd_start = s_3d.start;
    s_vpd_len = n;
    s_vpd_rev++;   /* (1.9.5) the decoded program changed (hwvp_lookup keys on this) */
}

static inline void vp_fetch_fast(const VpSrc *d, float R[16][4], float (*in)[4],
                                 float (*out)[4], int a0, float o[4])
{
    static const float zero[4] = {0, 0, 0, 1};
    const float *s;
    switch (d->mux) {
    case 1: s = (d->reg == 12) ? out[0] : R[d->reg]; break;
    case 2: s = in[d->reg]; break;
    case 3: {
        int ci = d->ci + (d->rel ? a0 : 0);
        s = (ci >= 0 && ci < VP_CONSTS) ? s_3d.c[ci] : zero;
        break;
    }
    default: s = zero; break;
    }
    if (d->neg) { o[0] = -s[d->sw[0]]; o[1] = -s[d->sw[1]]; o[2] = -s[d->sw[2]]; o[3] = -s[d->sw[3]]; }
    else        { o[0] =  s[d->sw[0]]; o[1] =  s[d->sw[1]]; o[2] =  s[d->sw[2]]; o[3] =  s[d->sw[3]]; }
}

static int vp_run_fast(float (*in)[4], float (*out)[4])
{
    float R[16][4];
    int a0 = 0;
    uint32_t k, i;

    memset(R, 0, sizeof R);
    for (i = 0; i < VP_OUTS; i++) {
        out[i][0] = out[i][1] = out[i][2] = 0.0f;
        out[i][3] = 1.0f;
    }
    out[3][0] = out[3][1] = out[3][2] = 1.0f;

    for (k = 0; k < s_vpd_len; k++) {
        const VpIns *I = &s_vpd[k];
        float A[4], B[4], C[4], m[4] = {0, 0, 0, 0}, l[4] = {0, 0, 0, 0};
        vp_fetch_fast(&I->s[0], R, in, out, a0, A);
        vp_fetch_fast(&I->s[1], R, in, out, a0, B);
        vp_fetch_fast(&I->s[2], R, in, out, a0, C);
        switch (I->mac) {
        case MAC_MOV: memcpy(m, A, sizeof m); break;
        case MAC_MUL: for (i = 0; i < 4; i++) m[i] = A[i] * B[i]; break;
        case MAC_ADD: for (i = 0; i < 4; i++) m[i] = A[i] + C[i]; break;
        case MAC_MAD: for (i = 0; i < 4; i++) m[i] = A[i] * B[i] + C[i]; break;
        case MAC_DP3: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2]; break;
        case MAC_DPH: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2] + B[3]; break;
        case MAC_DP4: m[0] = m[1] = m[2] = m[3] = A[0]*B[0] + A[1]*B[1] + A[2]*B[2] + A[3]*B[3]; break;
        case MAC_DST: m[0] = 1.0f; m[1] = A[1] * B[1]; m[2] = A[2]; m[3] = B[3]; break;
        case MAC_MIN: for (i = 0; i < 4; i++) m[i] = A[i] < B[i] ? A[i] : B[i]; break;
        case MAC_MAX: for (i = 0; i < 4; i++) m[i] = A[i] > B[i] ? A[i] : B[i]; break;
        case MAC_SLT: for (i = 0; i < 4; i++) m[i] = A[i] <  B[i] ? 1.0f : 0.0f; break;
        case MAC_SGE: for (i = 0; i < 4; i++) m[i] = A[i] >= B[i] ? 1.0f : 0.0f; break;
        case MAC_ARL: a0 = (int)floorf(A[0] + 0.001f); break;
        default: break;
        }
        switch (I->ilu) {
        case ILU_MOV: memcpy(l, C, sizeof l); break;
        case ILU_RCP: l[0] = l[1] = l[2] = l[3] = 1.0f / C[0]; break;
        case ILU_RCC: {
            float r = 1.0f / C[0];
            float ar = fabsf(r);
            if (ar < 5.42101e-20f) ar = 5.42101e-20f;
            else if (ar > 1.884467e+19f) ar = 1.884467e+19f;
            r = (r < 0 || (r == 0 && signbit(r))) ? -ar : ar;
            l[0] = l[1] = l[2] = l[3] = r;
            break;
        }
        case ILU_RSQ: l[0] = l[1] = l[2] = l[3] = 1.0f / sqrtf(fabsf(C[0])); break;
        case ILU_EXP: {
            float fl = floorf(C[0]);
            l[0] = exp2f(fl); l[1] = C[0] - fl; l[2] = exp2f(C[0]); l[3] = 1.0f;
            break;
        }
        case ILU_LOG: {
            float x = fabsf(C[0]);
            if (x == 0.0f) { l[0] = l[2] = -INFINITY; l[1] = 1.0f; }
            else { float e = floorf(log2f(x)); l[0] = e; l[1] = x / exp2f(e); l[2] = log2f(x); }
            l[3] = 1.0f;
            break;
        }
        case ILU_LIT: {
            float nl = C[0] > 0 ? C[0] : 0, nh = C[1] > 0 ? C[1] : 0;
            float p = C[3]; if (p < -127.9961f) p = -127.9961f; if (p > 127.9961f) p = 127.9961f;
            l[0] = 1.0f; l[1] = nl; l[2] = (C[0] > 0) ? powf(nh, p) : 0.0f; l[3] = 1.0f;
            break;
        }
        default: break;
        }
        if (I->mac && I->mac != MAC_ARL && I->mac_mask && I->out_r < 16 && I->out_r != 12)
            vp_mask_write(R[I->out_r], m, I->mac_mask);
        if (I->ilu && I->ilu_mask) {
            uint32_t d = I->mac ? 1 : I->out_r;
            if (d < 16 && d != 12)
                vp_mask_write(R[d], l, I->ilu_mask);
        }
        if (I->o_mask) {
            const float *v = I->omux ? l : m;
            if (I->orb) {
                if (I->oaddr < VP_OUTS) vp_mask_write(out[I->oaddr], v, I->o_mask);
            } else if (I->oaddr < VP_CONSTS) {
                vp_mask_write(s_3d.c[I->oaddr], v, I->o_mask); s_vpc_dirty = 1;
            }
        }
        if (I->final)
            return 1;
    }
    return 0;
}

static int s_vp_slow = -1;

/* ---------------- vertex fetch & transform ---------------- */

/* Interpolated attributes: diffuse, specular, fog, four texcoords. */
#define SA_D0   0
#define SA_D1   4
#define SA_FOG  8
#define SA_T0   9
#define SW_NATTR 25

typedef struct {
    float p[4];              /* x*w, y*w, z*w, w : linear in clip space */
    float a[SW_NATTR];
} SwVert;

static int fetch_attr_any(uint32_t a, uint32_t index, float out[4])
{
    const VertexAttr *at = &s_gpu.attr[a];
    if (!at->size || !at->stride) {
        out[0] = out[1] = out[2] = 0.0f; out[3] = 1.0f;
        return 0;
    }
    return fetch_attr(at, index, out);
}

static int sw3d_transform(uint32_t index, SwVert *v)
{
    float in[16][4], out[VP_OUTS][4];
    uint32_t a;
    float w, sx, sy, sz;

    for (a = 0; a < 16; a++)
        fetch_attr_any(a, index, in[a]);

    if (s_3d.mode == 2) {
        if (s_vp_slow) vp_run(in, out); else vp_run_fast(in, out);
        sx = out[0][0]; sy = out[0][1]; sz = out[0][2]; w = out[0][3];
        memcpy(&v->a[SA_D0], out[3], 4 * sizeof(float));
        memcpy(&v->a[SA_D1], out[4], 4 * sizeof(float));
        v->a[SA_FOG] = out[5][0];
        for (a = 0; a < 4; a++)
            memcpy(&v->a[SA_T0 + 4 * a], out[9 + a], 4 * sizeof(float));
    } else {
        const float *M = s_3d.composite;
        const float *P = in[0];
        float c[4];
        int i;
        for (i = 0; i < 4; i++)
            c[i] = P[0]*M[0*4+i] + P[1]*M[1*4+i] + P[2]*M[2*4+i] + P[3]*M[3*4+i];
        w = c[3];
        if (w == 0.0f) w = 1.0f;
        sx = c[0] / w; sy = c[1] / w; sz = c[2] / w;
        if (s_gpu.attr[3].size) memcpy(&v->a[SA_D0], in[3], 4 * sizeof(float));
        else v->a[SA_D0] = v->a[SA_D0 + 1] = v->a[SA_D0 + 2] = v->a[SA_D0 + 3] = 1.0f;
        memcpy(&v->a[SA_D1], in[4], 4 * sizeof(float));
        if (!s_gpu.attr[4].size) v->a[SA_D1] = v->a[SA_D1 + 1] = v->a[SA_D1 + 2] = v->a[SA_D1 + 3] = 0.0f;
        v->a[SA_FOG] = in[5][0];
        for (a = 0; a < 4; a++)
            memcpy(&v->a[SA_T0 + 4 * a], in[9 + a], 4 * sizeof(float));
    }
    for (a = 0; a < 8; a++) {
        if (v->a[a] < 0.0f) v->a[a] = 0.0f;
        if (v->a[a] > 1.0f) v->a[a] = 1.0f;
    }
    if (!isfinite(w) || !isfinite(sx) || !isfinite(sy)) return 0;
    v->p[0] = sx * w; v->p[1] = sy * w; v->p[2] = sz * w; v->p[3] = w;
    return 1;
}

/* ---------------- texture stages ---------------- */

typedef struct {
    Texture t;
    int     enabled;
    int     normalized;      /* swizzled/compressed: coordinates in [0,1] */
    int     bilinear;
    int     mip;             /* minification uses mipmaps (MIN filter >= 3) */
    uint32_t mode;           /* shader stage program */
    const uint32_t *texels;  /* decoded ARGB (texture cache), or NULL */
    int pow2;
} SwStage;

static SwStage s_stage[4];
static int s_diag_px;
static int s_tex_used[4];
static uint8_t s_attr_need[SW_NATTR];
static uint64_t s_st_bbox, s_st_inside, s_st_shaded;

/* Which of T0-T3 the programmed combiners actually read: sampling a stage is
 * most of the per-pixel cost, and most passes read one or two. */
static void sw3d_tex_usage(void)
{
    uint32_t n = s_3d.comb_ctl & 0xFF, i, b;
    int r0 = 0;
    memset(s_tex_used, 0, sizeof s_tex_used);
    if (!s_3d.comb_seen) { s_tex_used[0] = 1; return; }
    if (n > 8) n = 8;
#define MARK(byte) do { uint32_t r_ = (byte) & 0xF; if (r_ >= 8 && r_ <= 11) s_tex_used[r_ - 8] = 1; \
                        if (r_ == 12 || r_ == 14) r0 = 1; } while (0)
    for (i = 0; i < n; i++)
        for (b = 0; b < 32; b += 8) { MARK(s_3d.c_icw[i] >> b); MARK(s_3d.a_icw[i] >> b); }
    for (b = 0; b < 32; b += 8) { MARK(s_3d.spec_fog0 >> b); MARK(s_3d.spec_fog1 >> b); }
#undef MARK
    if (r0) s_tex_used[0] = 1;                /* R0.a starts as T0.a */
}

/* Decoded-texture cache. Sampling through the format decoder costs a block
 * decode per texel for DXT and a swizzle per texel otherwise; decoding a
 * texture once into ARGB and indexing that is what makes per-pixel
 * multi-texture affordable. An entry is re-decoded when a checksum of its
 * first and middle bytes changes (render targets, streamed textures). */
/* (1.9.3: 2048, was 256 -- a busy scene with an extra hero's effects
 * used over 300 textures a frame, and each frame decoded them all again,
 * the least recently used pushing out the next one needed: 20 fps) */
#define TEXC_SLOTS 2048
typedef struct {
    uint32_t off, color, w, h, pitch, sum, gen, ver, hash;
    uint32_t *argb;
    uint64_t last_use;
    uint32_t run;            /* pushbuffer run the checksum was last taken in */
    long trev;               /* xbox_tex_rev when decoded */
    int uidx;                /* its Ultra textures picture, or -1 (nv2a_ultra.inc) */
    int redec;               /* decoded again with new content (a movie's frames, streamed pictures) */
    uint32_t dec_ms;         /* (1.9.8) when it was last decoded (GetTickCount) */
    int uskip;               /* (2.0.1) its Ultra picture not looked for: it had just changed again (redec) */
} TexCacheEnt;
extern volatile uint32_t g_pb_runs;
static TexCacheEnt s_texc[TEXC_SLOTS];
static uint64_t s_texc_clock;
/* (2.0.4) a texture's ID (the hash textures_custom names it by) from its address: the cache's entry for it, decoded already, or 0 */
uint32_t xbox_TexHashAt(uint32_t off, uint32_t *w, uint32_t *h)
{
    int i;
    for (i = 0; i < TEXC_SLOTS; i++) {
        const TexCacheEnt *e = &s_texc[i];
        if (e->argb && e->hash && ((e->off ^ off) & 0x03FFFFFFu) == 0) { if (w) *w = e->w; if (h) *h = e->h; return e->hash; }
    }
    return 0;
}
/* (1.9.3) Frames presented (the D3D11 renderer counts them). Swizzled
 * textures -- loaded art the CPU does not rewrite as it goes -- have their
 * content checked once a frame rather than once a kick: re-summing a couple
 * of hundred textures at every kick was a large part of the render thread's
 * time. The tick advances with presented frames, but at most every 8 ms:
 * at hundreds of frames a second, once a frame was still most of the
 * render thread's own work. Linear ones (movie frames, the CPU's own pictures) are still checked
 * at every kick. RECOMP_TEX_CHECK_KICK=1: every texture at every kick. */
static uint32_t s_texc_frame;
/* (1.9.3) a slow frame's breakdown for the log ([SLOWFRAME], nv2a_d3d11.inc) */
static long long g_slow_dec_t, g_slow_up_t, g_slow_sync_t, g_slow_sh_t, g_slow_rt_t;
static unsigned g_slow_dec_n, g_slow_up_n, g_slow_sync_n, g_slow_sh_n, g_slow_rb_n, g_slow_new_n;
static uint32_t g_slow_big_w, g_slow_big_h, g_slow_big_fmt, g_slow_big_off, g_slow_big_why, g_slow_big_px;
/* the epoch a texture's content check is good for: a kick for linear ones,
 * a texture-check tick for swizzled ones (see above) */
static uint8_t s_tex_dyn[16384];   /* (1.9.5) 4 KB pages holding a swizzled texture the CPU changed */
static uint32_t texc_epoch(const Texture *t)
{
    static int per_kick = -1;
    if (per_kick < 0) per_kick = getenv("RECOMP_TEX_CHECK_KICK") != NULL;
    /* (swizzled or compressed by its format: the pitch register is set for
     * those too, so it does not tell a linear texture) */
    /* (1.9.5) each swizzled texture every fourth tick, the textures taking
     * turns by their address: loaded art the CPU rewrites mid-level is rare,
     * and checking all of them in the same frame made that frame slow */
    if (!(tex_size_from_format(t->color) && s_texc_frame && !per_kick)) return g_pb_runs;
    if (s_tex_dyn[(t->offset >> 12) & 16383u]) return s_texc_frame | 0x80000000u;   /* (one the CPU has rewritten: every tick) */
#if defined(__ANDROID__)
    /* (Android: every eighth tick -- a phone's memory is slow to read, and the art a level loaded stays as it is) */
    return ((s_texc_frame + ((t->offset >> 12) & 7u)) >> 3) | 0x40000000u;
#else
    return ((s_texc_frame + ((t->offset >> 12) & 3u)) >> 2) | 0x40000000u;
#endif
}

static uint32_t texc_sum(const Texture *t)
{
    const uint8_t *m = (const uint8_t *)xbox_GetMemoryOffset() + t->offset;
    uint32_t i, h = 2166136261u;
    /* The texture's whole extent in bytes (the old sum only looked at the
     * first width*height BYTES -- a quarter of a 32-bit texture -- and froze
     * the New Line Cinema logo on screen on one PC while the movie played
     * on underneath). Linear textures (movie frames, loading screens: the
     * CPU rewrites them) are hashed completely, every 4th word; swizzled
     * ones at 4096 points spread over all of it. */
    uint32_t bytes = t->pitch ? t->pitch * t->height : t->width * t->height * 4;
    if (bytes > (16u << 20)) bytes = 16u << 20;
    bytes &= ~3u;
    if (bytes < 16) return 0;
    {   /* (1.9.5) four running sums side by side: one sum's every step waited
         * for the one before (a multiply each), and this was the largest single
         * part of the render thread's own time in a busy scene */
        uint32_t step = (t->pitch && !tex_size_from_format(t->color)) ? 64   /* (1.9.3: by the format -- see texc_epoch) */
                      : bytes > 16384 ? (bytes / 4096) & ~3u : 4;
        uint32_t h1 = 0x01000193u, h2 = 0x9E3779B9u, h3 = 0x85EBCA6Bu, s4 = step * 4;
        for (i = 0; i + 3 * step + 4 <= bytes; i += s4) {
            h  = (h  ^ *(const uint32_t *)(m + i))            * 16777619u;
            h1 = (h1 ^ *(const uint32_t *)(m + i + step))     * 16777619u;
            h2 = (h2 ^ *(const uint32_t *)(m + i + 2 * step)) * 16777619u;
            h3 = (h3 ^ *(const uint32_t *)(m + i + 3 * step)) * 16777619u;
        }
        for (; i + 4 <= bytes; i += step) h = (h ^ *(const uint32_t *)(m + i)) * 16777619u;
        return h ^ (h1 * 3u) ^ (h2 * 5u) ^ (h3 * 7u);
    }
}

static uint32_t s_texc_last_ver, s_texc_last_hash;
static int s_texc_last_uidx = -1;
static const uint32_t *texc_get(const Texture *t);
/* (2.0.5) the heroes' light sheets (white, the shine in their alpha), each made for one hero's skin. On the select
 * wheel the guests (heroes.c) and the heroes beside the chosen one are drawn with another hero's sheet, and in a level a
 * guest playing as hero 4 with Isildur's: the shine on the wrong places. There a draw gets its own hero's sheet (the
 * game's own, or the picture replacing it), and a skin with none of its own (a guest's) no shine; nothing is made.
 * The hash of the texture last bound (gtex_get), the stages' of a draw, and the sheet's partner */
static uint32_t s_gtex_hash;
static const uint32_t k_sheet[4][2] = { { 0x93BF9CC5u, 0x7016C467u },   /* Aragorn's */
                                        { 0x39BF9CC5u, 0x309C0622u },   /* Legolas's */
                                        { 0x90BF9CC5u, 0xC29442F6u },   /* Gimli's */
                                        { 0x80BF9CC5u, 0x74F8E8CDu } }; /* Isildur's */
static uint32_t sheet_partner(uint32_t h)
{
    int i;
    for (i = 0; i < 4; i++) if (k_sheet[i][0] == h) return k_sheet[i][1];
    return 0;
}
/* (2.0.4) a light sheet stage: one of the heroes' four, or the shared one most others are drawn with (95BF9CC5) */
#define SHEET_SHARED 0x95BF9CC5u
static int sheet_is(uint32_t h) { return h && (sheet_partner(h) || h == SHEET_SHARED); }
/* set by the game each frame: 0 the game's draws as they are, 1 the select wheel, 2 a level with a guest as hero 4 */
static volatile int g_sheet_mode;
void xbox_SheetSetMode(int m) { g_sheet_mode = m; }
static Texture s_sheet_t[4];   /* each hero's sheet as last bound (to bind it for him where another's is) */
static int s_sheet_have[4];
static void sheet_note(const uint32_t *hk, int k)
{
    int i;
    if (k <= 0) return;
    for (i = 0; i < 4; i++) if (hk[k] == k_sheet[i][0]) { s_sheet_t[i] = s_stage[k].t; s_sheet_have[i] = 1; }   /* (the wheel binds the chosen hero's for all) */
}
/* stage k's sheet in this draw: -1 as bound, 0..3 that hero's sheet, 4 none (no shine). RECOMP_SHEET_OLD: as before */
static int sheet_fix(const uint32_t *hk, int k)
{
    static int on = -1;
    int si, i;
    if (on < 0) on = !getenv("RECOMP_SHEET_OLD");
    if (!on || !g_sheet_mode || k <= 0 || !hk[0]) return -1;
    for (si = 0; si < 4 && k_sheet[si][0] != hk[k]; si++) {}
    if (si == 4 || hk[0] == k_sheet[si][1]) return -1;
    if (g_sheet_mode == 2 && si != 3) return -1;   /* (a level: only Isildur's, the guest's hero 4) */
    for (i = 0; i < 4 && hk[0] != k_sheet[i][1]; i++) {}
    i = i < 4 && s_sheet_have[i] ? i : 4;
    if (getenv("RECOMP_SHEETLOG")) {
        static uint32_t seen[64][3]; static int ns; int q;
        for (q = 0; q < ns && !(seen[q][0] == hk[0] && seen[q][1] == hk[k] && seen[q][2] == (uint32_t)i); q++) {}
        if (q == ns && ns < 64) { seen[ns][0] = hk[0]; seen[ns][1] = hk[k]; seen[ns][2] = (uint32_t)i; ns++;
            fprintf(stderr, "  [SHEET] mode %d: skin %08X with %08X -> %s\n", g_sheet_mode, hk[0], hk[k], i < 4 ? (i == 0 ? "Aragorn's sheet" : i == 1 ? "Legolas's sheet" : i == 2 ? "Gimli's sheet" : "Isildur's sheet") : "no shine"); fflush(stderr); }
    }
    return i;
}
static void sheet_log(const uint32_t *hk, int n)
{
    static uint32_t seen[256][4]; static int ns; int i, q, any = 0;
    static int on = -1;
    if (on < 0) on = getenv("RECOMP_SHEETLOG") != NULL;
    if (!on) return;
    for (i = 1; i < n; i++) if (sheet_is(hk[i])) any = 1;
    if (!any) return;
    for (q = 0; q < ns; q++) if (!memcmp(seen[q], hk, 16)) return;
    if (ns < 256) memcpy(seen[ns++], hk, 16);
    fprintf(stderr, "  [SHEET] stages %08X %08X %08X %08X\n", hk[0], hk[1], hk[2], hk[3]); fflush(stderr);
}
/* Every decoded texture passes here once per (re)decode.
 *  - RECOMP_TEX_DUMP=<dir>: each distinct texture (by content hash) is saved
 *    once as <dir>/<hash>_<w>x<h>_f<fmt>.bmp, for finding textures to change.
 *    (2.0.5) Without it, a folder named textures_dump in the game's folder.
 *    The hash is the ID a picture of textures_custom is named by.
 *  - xbox_TexRecolorSet(hash, mode): the title's texture mods (recolour).
 * The hash is FNV-1a over the decoded ARGB pixels, so it is the same every
 * run and every load of that texture. */
#define TEXREC_MAX 64
static struct { uint32_t hash; int mode; } s_texrec[TEXREC_MAX];
static int s_texrec_n;
static volatile int s_texrec_on = 1;
void xbox_TexRecolorSet(uint32_t hash, int mode)
{
    int i;
    for (i = 0; i < s_texrec_n; i++) if (s_texrec[i].hash == hash) { s_texrec[i].mode = mode; return; }
    if (s_texrec_n < TEXREC_MAX) { s_texrec[s_texrec_n].hash = hash; s_texrec[s_texrec_n].mode = mode; s_texrec_n++; }
}
void xbox_TexRecolorEnable(int on) { s_texrec_on = on; }
volatile long xbox_tex_rev;          /* bumped to re-decode everything (mods toggled) */
/* The title's texture hook: sees (and may change) every texture as it is
 * decoded, with its content hash -- for texture mods, or to pick art out of
 * the game's own textures. Renderer thread. */
void (*volatile xbox_tex_observer)(uint32_t hash, uint32_t *argb, int w, int h);

/* mode 1: green -> E3 amber/gold, keeping brightness and detail */
static uint32_t texrec_amber(uint32_t c)
{
    float a = (float)(c >> 24), r = (float)((c >> 16) & 255) / 255.0f, g = (float)((c >> 8) & 255) / 255.0f,
          b = (float)(c & 255) / 255.0f;
    float mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
    float d = mx - mn, h, sat, v = mx, k;
    if (d < 0.02f || mx <= 0.0f) return c;                       /* grey: leave */
    if (mx == r) h = 60.0f * ((g - b) / d); else if (mx == g) h = 60.0f * ((b - r) / d) + 120.0f;
    else h = 60.0f * ((r - g) / d) + 240.0f;
    if (h < 0) h += 360.0f;
    if (h < 60.0f || h > 185.0f) return c;                        /* only the greens */
    sat = d / mx * 1.2f; if (sat > 1.0f) sat = 1.0f;
    h = 44.0f + (h - 120.0f) * 0.12f;                             /* ~44 deg: E3 yellow-amber */
    {
        float hh = h / 60.0f, f, p, q, tt, R, G, B;
        int ii = (int)hh;
        f = hh - (float)ii; p = v * (1 - sat); q = v * (1 - sat * f); tt = v * (1 - sat * (1 - f));
        switch (ii) { case 0: R = v; G = tt; B = p; break; case 1: R = q; G = v; B = p; break;
                      default: R = v; G = p; B = q; break; }
        k = 255.0f;
        return ((uint32_t)a << 24) | ((uint32_t)(R * k + 0.5f) << 16) | ((uint32_t)(G * k + 0.5f) << 8) | (uint32_t)(B * k + 0.5f);
    }
}

static int s_texc_hook_changed;
/* (2.0.5) the dumps as PNG files (transparency kept, opened by any editor), when the title gives a writer: argb as the
 * decoder has it (B G R A bytes) */
static int (*s_texdump_png)(const char *path, const uint32_t *argb, int w, int h);
static const char *s_texdump_dir;   /* (2.0.5: the dump's folder, for nv2a_ultra.inc's list of pictures) */
void xbox_TexDumpSetPngWriter(int (*fn)(const char *path, const uint32_t *argb, int w, int h)) { s_texdump_png = fn; }
/* (2.0.5) the dumps in a folder per screen ("Main menu", "Upgrades", "Levels/16ROHAN3"...), named by the title: each
 * screen's textures together, a texture in each screen's folder it is decoded on */
static const char *(*s_texdump_place)(void);
void xbox_TexDumpSetPlace(const char *(*fn)(void)) { s_texdump_place = fn; }
static void texdump_mkdirs(char *path)   /* (every folder of the path made) */
{
    char *p;
    for (p = path + 1; ; p++) {
        if (*p == '/' || *p == '\\' || !*p) {
            char c = *p;
            *p = 0;
#ifdef _WIN32
            CreateDirectoryA(path, NULL);
#else
            mkdir(path, 0755);
#endif
            *p = c;
            if (!c) break;
        }
    }
}
static uint32_t texc_hook(uint32_t *argb, const Texture *t)
{
    static const char *dump = (const char *)1;
    static int dump_big;     /* RECOMP_TEX_DUMP_ALL: the big ones too (loading screens) */
    uint32_t h = 2166136261u, i, n = t->width * t->height;
    s_texc_hook_changed = 0;
    for (i = 0; i < n; i++) h = (h ^ argb[i]) * 16777619u;
    h ^= (t->width << 16) | t->height;
    if (dump == (const char *)1) {
        dump = getenv("RECOMP_TEX_DUMP"); dump_big = getenv("RECOMP_TEX_DUMP_ALL") != NULL;
        if (!dump || !dump[0]) {   /* (2.0.5) or a folder named textures_dump in the game's folder: made, the textures are saved there */
            static char dd[600];
            struct stat st;
            const char *r = getenv("RECOMP_ULTRA_ROOT");
            snprintf(dd, sizeof dd, "%s/textures_dump", r && r[0] ? r : ".");
            dump = stat(dd, &st) == 0 && (st.st_mode & S_IFDIR) ? dd : NULL;
            if (dump) { fprintf(stderr, "  [TEXDUMP] saving the game's textures in textures_dump (by their IDs, for textures_custom)\n"); fflush(stderr); }
        }
        s_texdump_dir = dump;
    }
    if (dump && (n < 512u * 448u || dump_big)) {    /* not movie frames / full-screen surfaces */
        static uint32_t seen[32768]; static int ns;
        static char lastsub[128];
        char dir[700], sub[128];
        uint32_t key = h;
        int k;
        const char *pl = s_texdump_place && !getenv("RECOMP_TEX_DUMP_FLAT") ? s_texdump_place() : NULL;
        snprintf(sub, sizeof sub, "%s", pl ? pl : "");
        for (k = 0; sub[k]; k++) {   /* (a folder's name: no characters Windows refuses) */
            char c = sub[k];
            if (c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|' || c == '\\') sub[k] = '_';
        }
        for (k = 0; sub[k]; k++) key = (key ^ (uint8_t)sub[k]) * 16777619u;
        if (sub[0]) snprintf(dir, sizeof dir, "%s/%s", dump, sub); else snprintf(dir, sizeof dir, "%s", dump);
        for (k = 0; k < ns && seen[k] != key; k++) {}
        if (k == ns && ns < 32768) {
            char nm[800]; FILE *o = NULL;
            seen[ns++] = key;
            if (strcmp(sub, lastsub)) { snprintf(lastsub, sizeof lastsub, "%s", sub); texdump_mkdirs(dir); }
            snprintf(nm, sizeof nm, "%s/%08X_%ux%u_f%02X.png", dir, h, t->width, t->height, t->color & 0xFF);
            if (!s_texdump_png || getenv("RECOMP_TEX_DUMP_BMP") || !s_texdump_png(nm, argb, (int)t->width, (int)t->height)) {
                snprintf(nm, sizeof nm, "%s/%08X_%ux%u_f%02X.bmp", dir, h, t->width, t->height, t->color & 0xFF);
                o = fopen(nm, "wb");
            }
            if (o) {
                uint8_t hd[54] = { 'B', 'M' }; uint32_t img = n * 4, tot = img + 54; int32_t hh = -(int32_t)t->height;
                memcpy(hd + 2, &tot, 4); hd[10] = 54; hd[14] = 40; memcpy(hd + 18, &t->width, 4); memcpy(hd + 22, &hh, 4);
                hd[26] = 1; hd[28] = 32; memcpy(hd + 34, &img, 4);
                fwrite(hd, 1, 54, o); fwrite(argb, 4, n, o); fclose(o);
            }
            fprintf(stderr, "  [TEXDUMP] %08X %ux%u fmt %02X at %08X\n", h, t->width, t->height, t->color & 0xFF, t->offset);
        }
    }
    if (xbox_tex_observer) {
        /* (a texture the title changes -- a mod's recolouring or picture --
         * keeps the title's version: no Ultra textures picture for it) */
        uint32_t h2 = 2166136261u;
        xbox_tex_observer(h, argb, (int)t->width, (int)t->height);
        for (i = 0; i < n; i++) h2 = (h2 ^ argb[i]) * 16777619u;
        h2 ^= (t->width << 16) | t->height;
        s_texc_hook_changed = h2 != h;
    }
    if (s_texrec_on)
        for (i = 0; i < (uint32_t)s_texrec_n; i++)
            if (s_texrec[i].hash == h && s_texrec[i].mode == 1) {
                uint32_t j;
                for (j = 0; j < n; j++) argb[j] = texrec_amber(argb[j]);
                s_texc_hook_changed = 1;
                break;
            }
    return h;
}

#include "nv2a_ultra.inc"

/* ---- (2.0.4) textures_custom's character folders. The title marks each character's draw in the pushbuffer (a NO_OPERATION
 * with 0x7A6C0000 | its tag, 0 after it: nv2a_pb_exec.c) and names each tag's folder (xbox_TexCatSetFolder). Every texture
 * drawn under a tag goes, once, into its folder's _texture_IDs.txt (its ID and size), and its picture into the folder's
 * originals (left out by textures_custom): the IDs to name a picture by, and the game's own picture to start from ---- */
static volatile uint32_t s_tc_tag;
static char *s_tc_folder[4096];
static struct { uint32_t tag, hash; } s_tc_seen[16384];
int xbox_TexCatRootOk(void) { char p[700]; struct stat st; snprintf(p, sizeof p, "%s/textures_custom", ultra_root()); return stat(p, &st) == 0 && (st.st_mode & S_IFDIR); }
void xbox_TexCatSetFolder(int tag, const char *name)   /* (its folder made, with a note on what is in it) */
{
    char p[800], rd[860]; FILE *f; struct stat st;
    if (tag <= 0 || tag >= 4096 || !name || s_tc_folder[tag]) return;
    snprintf(p, sizeof p, "%s/textures_custom/%s", ultra_root(), name);
    texdump_mkdirs(p);
    s_tc_folder[tag] = strdup(p);
    snprintf(rd, sizeof rd, "%s/README.txt", p);
    if (stat(rd, &st) != 0 && !strncmp(name, "Menus/", 6) && (f = fopen(rd, "w"))) {   /* (2.0.4) a menu's folder */
        fprintf(f, "Textures of the %s screen\n\n"
                   "_texture_IDs.txt lists the textures the game draws on this screen, by their IDs and sizes, and the originals\n"
                   "folder has the game's own picture of each. Both fill in as the screen shows them, with the setting\n"
                   "\"Ultra textures (custom)\" on.\n\n"
                   "To change one: copy its picture from originals into this folder, keep its ID at the start of the name\n"
                   "(\"24F5177B.png\" or \"24F5177B_my_version.png\"), and paint it. Any size; PNG, BMP or DDS.\n"
                   "It replaces that texture wherever the game uses it. Saved while the game runs, it shows a moment later.\n"
                   "The pictures in originals are never used: they are there to start from.\n", name + 6);
        fclose(f);
    } else if (stat(rd, &st) != 0 && !strcmp(name, "Menus") && (f = fopen(rd, "w"))) {
        fprintf(f, "Menus: the characters drawn in the menus\n\n"
                   "_texture_IDs.txt lists the textures of the models the menus draw that belong to no one in a level (the\n"
                   "character select's heroes, the upgrade and results screens), and originals has the game's own picture of each.\n"
                   "They fill in as the menus show them, with the setting \"Ultra textures (custom)\" on.\n\n"
                   "A hero on the wheel mostly uses the same textures as in the levels: his own folder's pictures change him here too.\n"
                   "To change one listed here: copy its picture from originals into this folder (or any folder in textures_custom),\n"
                   "keep its ID at the start of the name, and paint it.\n");
        fclose(f);
    } else if (stat(rd, &st) != 0 && (f = fopen(rd, "w"))) {
        const char *bn = strrchr(name, '/'); bn = bn ? bn + 1 : name;
        fprintf(f, "Textures for %s\n\n"
                   "_texture_IDs.txt lists the textures the game draws %s with, by their IDs and sizes, and the originals\n"
                   "folder has the game's own picture of each. Both fill in as %s appears in the game, with the setting\n"
                   "\"Ultra textures (custom)\" on.\n\n"
                   "To change one: copy its picture from originals into this folder, keep its ID at the start of the name\n"
                   "(\"24F5177B.png\" or \"24F5177B_my_version.png\"), and paint it. Any size; PNG, BMP or DDS.\n"
                   "It replaces that texture wherever the game uses it: in play, on the character select's wheel, in the\n"
                   "upgrade and results screens. Saved while the game runs, it shows a moment later.\n"
                   "The pictures in originals are never used: they are there to start from.\n", bn, bn, bn);
        if (strncmp(name, "Versus menu", 11))   /* (2.0.4) a skin's own light sheet (nv2a_ultra.inc ultra_custom_sheet) */
            fprintf(f, "\nA shine of his own: a picture named after a skin's ID with \"_sheet\" on the end (\"24F5177B_sheet.png\")\n"
                       "is that skin's light sheet: black no shine, white full shine. originals has one to start from for each skin\n"
                       "(<ID>_sheet.png, made as the game draws him): copy it here, keep the name, and paint it. It shows on everyone\n"
                       "drawn with that skin, in play and on the character select's wheel, also on those the game gives no shine at all.\n");
        fclose(f);
    }
}
/* (2.0.4) pictures the title makes itself (the Versus menu's heroes and arenas): their texture's data address, and the folder
 * they go to when drawn (no pushbuffer mark for them: they are drawn with the menu's elements, later) */
static struct { uint32_t off; int tag; } s_tc_watch[160]; static volatile int s_tc_nwatch;
void xbox_TexCatWatch(uint32_t data_off, int tag)
{
    int i, n = s_tc_nwatch;
    for (i = 0; i < n; i++) if (!((s_tc_watch[i].off ^ data_off) & 0x03FFFFFFu)) { s_tc_watch[i].tag = tag; return; }
    if (n < 160) { s_tc_watch[n].off = data_off; s_tc_watch[n].tag = tag; s_tc_nwatch = n + 1; }
}
/* (2.0.4) the menus' textures: the title names the menu up ("Menus/Main menu", "Menus/Map select"...; NULL in a level or with
 * textures_custom off) and every texture drawn there, not a character's or a watched one, goes into that folder. No mark in
 * the pushbuffer: the name is asked at the draw (a playtest: textures_custom's folders had no menu textures) */
static const char *(*s_tc_menufn)(void);
void xbox_TexCatSetMenuFn(const char *(*fn)(void)) { s_tc_menufn = fn; }
static void texcat_note_t(uint32_t h, uint32_t w, uint32_t hh, const uint32_t *argb, uint32_t tag);
/* (the folder for a name, made once: tags 3000-3127) */
static int s_tc_mnames_n; static char *s_tc_mnames[128];
static uint32_t texcat_name_tag(const char *nm, size_t len)
{
    int i;
    for (i = 0; i < s_tc_mnames_n; i++) if (strlen(s_tc_mnames[i]) == len && !strncmp(s_tc_mnames[i], nm, len)) return 3000u + (uint32_t)i;
    if (s_tc_mnames_n >= 128 || !(s_tc_mnames[s_tc_mnames_n] = (char *)malloc(len + 1))) return 0;
    memcpy(s_tc_mnames[s_tc_mnames_n], nm, len); s_tc_mnames[s_tc_mnames_n][len] = 0;
    xbox_TexCatSetFolder(3000 + s_tc_mnames_n, s_tc_mnames[s_tc_mnames_n]);
    return 3000u + (uint32_t)s_tc_mnames_n++;
}
/* the title's name for what is up: "Menus/Main menu"; "!Menus/Pause menu" only what is drawn flat on the screen; and
 * "flat|world" two folders, by how the texture is drawn (a level: the HUD flat, its world -- ground, walls, sky, effects --
 * in the level's folder) */
static uint32_t texcat_menu_tag(void)
{
    const char *nm, *bar; int flat;
    if (!s_tc_menufn || !(nm = s_tc_menufn()) || !nm[0]) return 0;
    flat = s_3d.mode == 2 && s_vpd_len <= 3;
    if (nm[0] == '!') { if (!flat) return 0; nm++; }
    if ((bar = strchr(nm, '|'))) {
        if (flat) return bar > nm ? texcat_name_tag(nm, (size_t)(bar - nm)) : 0;
        nm = bar + 1;
    }
    return *nm ? texcat_name_tag(nm, strlen(nm)) : 0;
}
static void texcat_note_at(uint32_t off, uint32_t h, uint32_t w, uint32_t hh, const uint32_t *argb)
{
    uint32_t tag = s_tc_tag; int i;
    if (!tag) for (i = 0; i < s_tc_nwatch; i++) if (!((s_tc_watch[i].off ^ off) & 0x03FFFFFFu)) { tag = (uint32_t)s_tc_watch[i].tag; break; }
    if (!tag && s_tc_menufn && (tag = texcat_menu_tag())) {
        /* (a texture the game keeps rewriting -- a movie, a moving background, a reflection or shadow it draws each frame --
         * is a new ID each time: a place holding a fifth new one is left out from then on) */
        static struct { uint32_t off, last, tag; uint16_t n; } dyn[4096]; static int keep = -1;
        uint32_t k = ((off >> 6) * 2654435761u) >> 20;
        if (keep < 0) keep = getenv("RECOMP_TEXCAT_DYN") != NULL;
        if (dyn[k].off != off || dyn[k].tag != tag) { dyn[k].off = off; dyn[k].tag = tag; dyn[k].last = h; dyn[k].n = 1; }   /* (another screen or level: memory reused, counted afresh) */
        else if (dyn[k].last != h) { dyn[k].last = h; if (dyn[k].n < 0xFFFF) dyn[k].n++; }
        if (dyn[k].n > 4 && !keep) return;
    }
    if (tag) texcat_note_t(h, w, hh, argb, tag);
}
static void texcat_note(uint32_t h, uint32_t w, uint32_t hh, const uint32_t *argb) { texcat_note_t(h, w, hh, argb, s_tc_tag); }
static void texcat_note_t(uint32_t h, uint32_t w, uint32_t hh, const uint32_t *argb, uint32_t tag)
{
    uint32_t k, i; const char *fo; char p[900]; FILE *f; struct stat st;
    if (!tag || !h || tag >= 4096 || !(fo = s_tc_folder[tag])) return;
    k = ((h * 2654435761u) ^ (tag * 40503u)) & 16383u;
    for (i = 0; i < 16384; i++, k = (k + 1) & 16383u) {
        if (s_tc_seen[k].tag == tag && s_tc_seen[k].hash == h) return;
        if (!s_tc_seen[k].tag) break;
    }
    if (i == 16384) return;
    s_tc_seen[k].tag = tag; s_tc_seen[k].hash = h;
    if (w < 8 || hh < 8) return;   /* (a dot of colour, a lookup table: not a picture to paint) */
    if (!argb) { for (i = 0; i < TEXC_SLOTS; i++) if (s_texc[i].argb && s_texc[i].hash == h && s_texc[i].w == w && s_texc[i].h == hh) { argb = s_texc[i].argb; break; } }
    snprintf(p, sizeof p, "%s/_texture_IDs.txt", fo);
    {   /* (listed once: the file may hold it from an earlier game) */
        int there = 0; char ln[64], id[16];
        snprintf(id, sizeof id, "%08X", h);
        if ((f = fopen(p, "r"))) { while (fgets(ln, sizeof ln, f)) if (!strncmp(ln, id, 8)) { there = 1; break; } fclose(f); }
        if (!there && (f = fopen(p, "a"))) {
            /* (2.0.4) a light sheet (the grey picture: white, its alpha where the shine goes) said so: the heroes' own,
             * shared by everyone the game draws with it */
            static const char *const who[4] = { "Aragorn's", "Legolas's", "Gimli's", "Isildur's" }; int si;
            for (si = 0; si < 4 && k_sheet[si][0] != h; si++) {}
            if (si < 4) fprintf(f, "%08X   %ux%u   originals/%08X_%ux%u.png   light sheet (the shine): %s, shared by everyone drawn with it\n", h, w, hh, h, w, hh, who[si]);
            else fprintf(f, "%08X   %ux%u   originals/%08X_%ux%u.png\n", h, w, hh, h, w, hh);
            fclose(f);
        }
    }
    snprintf(p, sizeof p, "%s/originals", fo); texdump_mkdirs(p);
    snprintf(p, sizeof p, "%s/originals/%08X_%ux%u.png", fo, h, w, hh);
    if (argb && stat(p, &st) != 0 && s_texdump_png) s_texdump_png(p, argb, (int)w, (int)hh);
}

/* (2.0.4) dumping: each character skin's light sheet, black and white, as originals/<skin ID>_sheet.png -- to copy out and
 * paint (nv2a_ultra.inc ultra_custom_sheet). A skin drawn with its own hero's sheet: that sheet (its alpha, the shine);
 * any other (a sheet borrowed from a hero, the shared one, or none: npc = the game gives it no shine) a start made from
 * the skin: brighter where it is bright and grey (metal), as the heroes' own sheets are (fitted to the three heroes'
 * sheets: 0.055 + 0.23 L + 0.8 L^2 - 0.04 S, less over L 0.65: white cloth is not metal). Once a skin, in the folder of the one drawn with it */
static const uint32_t *texc_argb_of(uint32_t h, uint32_t *w, uint32_t *hh)
{
    int i;
    for (i = 0; i < TEXC_SLOTS; i++) if (s_texc[i].argb && s_texc[i].hash == h) { *w = s_texc[i].w; *hh = s_texc[i].h; return s_texc[i].argb; }
    return NULL;
}
static void sheet_dump(const uint32_t *hk, int npc)
{
    static struct { uint32_t tag, skin; } seen[4096]; static int ns;
    uint32_t tag = s_tc_tag, w = 0, h = 0, sw = 0, sh = 0, i; int k, sk = -1, q;
    const uint32_t *argb, *sa = NULL; const char *fo; char p[900]; struct stat st; uint32_t *out; FILE *f;
    if (!tag || tag >= 4096 || !(fo = s_tc_folder[tag]) || !hk[0] || !s_texdump_png) return;
    for (k = 1; k < 4; k++) if (sheet_is(hk[k])) { sk = k; break; }
    if (sk < 0 && !npc) return;
    for (q = 0; q < ns; q++) if (seen[q].tag == tag && seen[q].skin == hk[0]) return;
    if (!(argb = texc_argb_of(hk[0], &w, &h)) || w < 8 || h < 8) return;   /* (not decoded yet: next time) */
    if (sk >= 0 && sheet_partner(hk[sk]) == hk[0] && !(sa = texc_argb_of(hk[sk], &sw, &sh))) return;
    if (ns < 4096) { seen[ns].tag = tag; seen[ns].skin = hk[0]; ns++; }
    snprintf(p, sizeof p, "%s/originals/%08X_sheet.png", fo, hk[0]);
    if (stat(p, &st) == 0) return;
    if (sa) { w = sw; h = sh; }
    if (!(out = (uint32_t *)malloc((size_t)w * h * 4))) return;
    for (i = 0; i < w * h; i++) {
        uint32_t v;
        if (sa) v = sa[i] >> 24;
        else {
            uint32_t c = argb[i]; float r = ((c >> 16) & 255) / 255.0f, g = ((c >> 8) & 255) / 255.0f, b = (c & 255) / 255.0f;
            float mx = fmaxf(r, fmaxf(g, b)), mn = fminf(r, fminf(g, b)), L = 0.299f * r + 0.587f * g + 0.114f * b, S = mx > 0.001f ? (mx - mn) / mx : 0.0f;
            float a = 0.055f + 0.23f * L + 0.8f * L * L - 0.04f * S;
            if (L > 0.65f) a *= 1.0f - 0.6f * (L - 0.65f) / 0.35f;   /* (white cloth, hair and beards: some, not full) */
            v = (uint32_t)(fminf(fmaxf(a, 0.0f), 1.0f) * 255.0f + 0.5f);
        }
        out[i] = 0xFF000000u | (v << 16) | (v << 8) | v;
    }
    snprintf(p, sizeof p, "%s/originals", fo); texdump_mkdirs(p);
    snprintf(p, sizeof p, "%s/originals/%08X_sheet.png", fo, hk[0]);
    s_texdump_png(p, out, (int)w, (int)h);
    free(out);
    snprintf(p, sizeof p, "%s/_texture_IDs.txt", fo);
    if ((f = fopen(p, "a"))) {
        fprintf(f, "%08X   %ux%u   originals/%08X_sheet.png   the shine of %08X (black none, white full): copy it here, keep the name, paint it%s\n",
                hk[0], w, h, hk[0], hk[0], sa ? " (his own sheet)" : " (a start made from the skin)");
        fclose(f);
    }
}
/* (1.9.5) A whole texture decoded at once, giving exactly what
 * sample_texture gives texel by texel: a DXT block decoded once for its 16
 * texels (texel by texel it was decoded 16 times), a swizzled texture's
 * addresses from two small tables, and each format's conversion without the
 * per-texel checks. Returns 0 for a format it does not do (the per-texel
 * path then). RECOMP_TEX_SLOWDEC=1: always the per-texel path;
 * RECOMP_TEX_VERIFY=1: both, and any difference logged. */
static inline int texc_conv(uint32_t fmt, const uint8_t *p, uint32_t *o)
{
    uint32_t t;
    switch (fmt) {
    case 0x12: *o = *(const uint32_t *)p; return 1;
    case 0x1E: *o = *(const uint32_t *)p | 0xFF000000u; return 1;
    case 0x3F: t = *(const uint32_t *)p; *o = (t & 0xFF00FF00u) | ((t & 0xFF) << 16) | ((t >> 16) & 0xFF); return 1;
    case 0x40: t = *(const uint32_t *)p; *o = ((t & 0xFFu) << 24) | (((t >> 8) & 0xFFu) << 16) | (((t >> 16) & 0xFFu) << 8) | ((t >> 24) & 0xFFu); return 1;
    case 0x41: t = *(const uint32_t *)p; *o = ((t & 0xFFu) << 24) | (t >> 8); return 1;
    case 0x10: t = *(const uint16_t *)p; *o = ((t & 0x8000u) ? 0xFF000000u : 0u) | (expand((t >> 10) & 0x1F, 5) << 16) | (expand((t >> 5) & 0x1F, 5) << 8) | expand(t & 0x1F, 5); return 1;
    case 0x1C: t = *(const uint16_t *)p; *o = 0xFF000000u | (expand((t >> 10) & 0x1F, 5) << 16) | (expand((t >> 5) & 0x1F, 5) << 8) | expand(t & 0x1F, 5); return 1;
    case 0x11: t = *(const uint16_t *)p; *o = 0xFF000000u | (expand((t >> 11) & 0x1F, 5) << 16) | (expand((t >> 5) & 0x3F, 6) << 8) | expand(t & 0x1F, 5); return 1;
    case 0x1D: t = *(const uint16_t *)p; *o = (expand((t >> 12) & 0x0F, 4) << 24) | (expand((t >> 8) & 0x0F, 4) << 16) | (expand((t >> 4) & 0x0F, 4) << 8) | expand(t & 0x0F, 4); return 1;
    case 0x13: t = *p; *o = 0xFF000000u | (t << 16) | (t << 8) | t; return 1;
    case 0x1F: *o = ((uint32_t)*p << 24) | 0x00FFFFFFu; return 1;
    default: return 0;
    }
}
static uint32_t texc_bpp(uint32_t fmt)
{
    switch (fmt) {
    case 0x12: case 0x1E: case 0x3F: case 0x40: case 0x41: return 4;
    case 0x10: case 0x1C: case 0x11: case 0x1D: return 2;
    case 0x13: case 0x1F: return 1;
    default: return 0;
    }
}
/* One DXT1/3/5 block's 16 texels, as d3d8_dxt_decode_texel gives each */
static void texc_dxt_block(const uint8_t *b, uint32_t fmt, uint32_t bb, uint32_t out[16])
{
    uint32_t c[4] = { 0, 0, 0, 0 }, alpha[16], c0, c1, i, idxw;
    for (i = 0; i < 16; i++) alpha[i] = 255u;
    if (bb == 16) {
        if (fmt == 0x0E) {
            for (i = 0; i < 16; i++) { uint32_t nib = b[i >> 1]; alpha[i] = d3d8_expand_channel((i & 1u) ? (nib >> 4) : (nib & 0x0Fu), 4); }
        } else {
            uint32_t a0 = b[0], a1 = b[1], a[8];
            uint64_t bits = 0;
            for (i = 0; i < 6; i++) bits |= (uint64_t)b[2 + i] << (8 * i);
            a[0] = a0; a[1] = a1;
            if (a0 > a1) for (i = 1; i < 7; i++) a[i + 1] = ((7 - i) * a0 + i * a1) / 7;
            else { for (i = 1; i < 5; i++) a[i + 1] = ((5 - i) * a0 + i * a1) / 5; a[6] = 0; a[7] = 255; }
            for (i = 0; i < 16; i++) alpha[i] = a[(uint32_t)((bits >> (3 * i)) & 7u)];
        }
        b += 8;
    }
    c0 = (uint32_t)b[0] | ((uint32_t)b[1] << 8);
    c1 = (uint32_t)b[2] | ((uint32_t)b[3] << 8);
    for (i = 0; i < 2; i++) {
        uint32_t rgb = i ? c1 : c0;
        c[i] = (d3d8_expand_channel((rgb >> 11) & 0x1Fu, 5) << 16) | (d3d8_expand_channel((rgb >> 5) & 0x3Fu, 6) << 8)
             | d3d8_expand_channel(rgb & 0x1Fu, 5);
    }
    if (c0 > c1 || bb == 16) {
        for (i = 0; i < 3; i++) {
            uint32_t sh = i * 8, m0 = (c[0] >> sh) & 0xFFu, m1 = (c[1] >> sh) & 0xFFu;
            c[2] = (c[2] & ~(0xFFu << sh)) | (((2 * m0 + m1) / 3) << sh);
            c[3] = (c[3] & ~(0xFFu << sh)) | (((m0 + 2 * m1) / 3) << sh);
        }
    } else {
        for (i = 0; i < 3; i++) {
            uint32_t sh = i * 8, m0 = (c[0] >> sh) & 0xFFu, m1 = (c[1] >> sh) & 0xFFu;
            c[2] = (c[2] & ~(0xFFu << sh)) | (((m0 + m1) / 2) << sh);
        }
        c[3] = 0;
    }
    idxw = (uint32_t)b[4] | ((uint32_t)b[5] << 8) | ((uint32_t)b[6] << 16) | ((uint32_t)b[7] << 24);
    for (i = 0; i < 16; i++) {
        uint32_t idx = (idxw >> (2 * i)) & 3u, al = alpha[i];
        if (bb == 8 && c0 <= c1 && idx == 3) al = 0;
        out[i] = (al << 24) | (c[idx] & 0x00FFFFFFu);
    }
}
static int texc_decode_fast(const Texture *t, uint32_t *out)
{
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset() + t->offset;
    uint32_t w = t->width, h = t->height, fmt = t->color, x, y;
    uint32_t bb = d3d8_format_dxt_block_bytes(fmt);
    if (!w || !h) return 0;
    if (bb) {
        uint32_t bpr = (w + 3u) / 4u, bx, by;
        for (by = 0; by < (h + 3u) / 4u; by++)
            for (bx = 0; bx < bpr; bx++) {
                uint32_t blk[16], i;
                texc_dxt_block(mem + ((size_t)by * bpr + bx) * bb, fmt, bb, blk);
                for (i = 0; i < 16; i++) {
                    uint32_t xx = bx * 4 + (i & 3u), yy = by * 4 + (i >> 2);
                    if (xx < w && yy < h) out[yy * w + xx] = blk[i];
                }
            }
        return 1;
    }
    if (d3d8_format_is_swizzled(fmt)) {
        uint32_t lf = linear_twin(fmt), bpp = texc_bpp(lf), mx, my;
        static uint32_t tx[2048], ty[2048];
        if (!bpp || w > 2048 || h > 2048) return 0;
        xbox_swizzle_masks(w, h, &mx, &my);
        for (x = 0; x < w; x++) tx[x] = swizzle_deposit(x, mx);
        for (y = 0; y < h; y++) ty[y] = swizzle_deposit(y, my);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                if (!texc_conv(lf, mem + (size_t)(tx[x] | ty[y]) * bpp, &out[y * w + x])) return 0;
        return 1;
    }
    {
        uint32_t bpp = texc_bpp(fmt);
        if (!bpp || !t->pitch) return 0;
        for (y = 0; y < h; y++) {
            const uint8_t *row = mem + (size_t)y * t->pitch;
            for (x = 0; x < w; x++)
                if (!texc_conv(fmt, row + (size_t)x * bpp, &out[y * w + x])) return 0;
        }
        return 1;
    }
}

static const uint32_t *texc_get_ver(const Texture *t, uint32_t *ver)
{
    const uint32_t *r = texc_get(t);
    *ver = s_texc_last_ver;
    return r;
}
/* (2.0.1) a texture decoded again and again in a short while (a menu's files loaded one after another as a game is left) was
 * left without its Ultra picture for good once it stood still: the menus' fonts, the Co-op and Versus words and the character
 * wheel's names went back to the game's own low-resolution letters after a game (a playtest). Looked for once it has not changed
 * for 0.4 s (a movie changes every frame). RECOMP_ULTRA_NORETRY: as before */
static void texc_ultra_retry(TexCacheEnt *e, const Texture *t, uint32_t gen)
{
    if (e->gen != gen || gen || e->trev != xbox_tex_rev || GetTickCount() - e->dec_ms < 400u || g_ultra_on != 1 || !e->argb) return;
    e->uskip = 0; e->redec = 0;
    if (!ultra_on()) return;
    e->uidx = ultra_lookup(e->hash, e->argb, (int)t->width, (int)t->height);
    if (e->uidx >= 0) ultra_request(e->uidx);
    if (g_ultra_log) { fprintf(stderr, "  [ULTRA] %08X: paired again once it stood still (%d)\n", e->hash, e->uidx); fflush(stderr); }
}
static const uint32_t *texc_get(const Texture *t)
{
    TexCacheEnt *e = NULL, *victim = NULL;
    int i;
    uint32_t sum, gen, x, y, ep;
    s_texc_last_uidx = -1;
    if (!t->valid || t->width > 2048 || t->height > 2048) return NULL;
    (void)ultra_on();   /* (turned on or off: everything decoded again) */
    {
        uint32_t bytes = t->pitch ? t->pitch * t->height : t->width * t->height * 4;
        gen = gpu_written_gen(t->offset, bytes);
    }
    s_texc_clock++;
    {   /* (1.9.3) the slot this texture had last time, from a small index:
         * scanning all 256 slots on every bind (several a draw, a thousand
         * draws a frame) was a large part of the render thread's own time.
         * The full scan only on a miss. */
        static uint16_t idx[8192];
        uint32_t k = ((t->offset >> 6) ^ (t->offset >> 17) ^ (t->color * 0x9E37u) ^ (t->width << 3) ^ (t->height << 7)) & 8191u;
        int q = (int)idx[k] - 1;
        if (q >= 0) {
            TexCacheEnt *c = &s_texc[q];
            if (c->argb && c->off == t->offset && c->color == t->color && c->w == t->width
                && c->h == t->height && c->pitch == t->pitch) e = c;
        }
        if (!e) {
            for (i = 0; i < TEXC_SLOTS; i++) {
                TexCacheEnt *c = &s_texc[i];
                if (c->argb && c->off == t->offset && c->color == t->color && c->w == t->width
                    && c->h == t->height && c->pitch == t->pitch) { e = c; break; }
                if (!victim || (!c->argb && victim->argb) || (c->argb && victim->argb && c->last_use < victim->last_use))
                    victim = c;
            }
            if (!e && victim) idx[k] = (uint16_t)(victim - s_texc + 1);
        }
        if (e) idx[k] = (uint16_t)(e - s_texc + 1);
    }
    /* The CPU can only change a texture between pushbuffer runs: within a
     * run, a texture already checked is current (a texture is bound many
     * times a frame, and the checksum was most of the renderer's CPU time). */
    ep = texc_epoch(t);
    if (e && e->uskip) texc_ultra_retry(e, t, gen);
    if (e && e->run == ep && e->gen == gen && e->trev == xbox_tex_rev) { e->last_use = s_texc_clock; s_texc_last_ver = e->ver; s_texc_last_hash = e->hash; s_texc_last_uidx = e->uidx; return e->argb; }
    sum = texc_sum(t);
    if (e && e->sum == sum && e->gen == gen && e->trev == xbox_tex_rev) { e->run = ep; e->last_use = s_texc_clock; s_texc_last_ver = e->ver; s_texc_last_hash = e->hash; s_texc_last_uidx = e->uidx; return e->argb; }
    {   /* (for [SLOWFRAME]: why this decode, and the biggest of the frame) */
        uint32_t why = !e ? 0 : e->gen != gen ? 2 : e->trev != xbox_tex_rev ? 3 : 1;   /* new / changed / GPU wrote / settings */
        uint32_t px = t->width * t->height;
        g_slow_dec_n++;
        if (px > g_slow_big_px) { g_slow_big_px = px; g_slow_big_w = t->width; g_slow_big_h = t->height; g_slow_big_fmt = t->color; g_slow_big_off = t->offset; g_slow_big_why = why; }
    }
    /* (1.9.8) decoded again soon after the last time (a movie's frames, a picture the game keeps rewriting) counts; again
     * after a while (a menu's or a level's file loaded again into the same memory) starts the count over. Counted
     * forever, the menus' fonts and pictures went past 2 as the front end loaded its files again and again, and were
     * never paired with their Ultra textures again -- the upscaled text "turning off by itself" (a playtest).
     * RECOMP_TEX_REDEC_KEEP: as before */
    if (e && e->trev == xbox_tex_rev) {
        static int keep = -1; if (keep < 0) keep = getenv("RECOMP_TEX_REDEC_KEEP") != NULL;
        if (!keep && GetTickCount() - e->dec_ms > 1500u) e->redec = 0; else e->redec++;
    }
    if (e && e->gen == gen && e->trev == xbox_tex_rev && e->sum != sum && e->redec >= 2) s_tex_dyn[(t->offset >> 12) & 16383u] = 1;   /* (changed twice: not just a new level in the same memory) */
    if (!e) {
        e = victim;
        e->redec = 0;
        free(e->argb);
        e->argb = (uint32_t *)malloc((size_t)t->width * t->height * 4);
        if (!e->argb) return NULL;
        e->off = t->offset; e->color = t->color; e->w = t->width; e->h = t->height; e->pitch = t->pitch;
    }
    e->sum = sum;
    e->gen = gen;
    e->trev = xbox_tex_rev;
    e->dec_ms = GetTickCount();
    e->run = ep;
    { static uint32_t vc; e->ver = ++vc; s_texc_last_ver = e->ver; }
    e->last_use = s_texc_clock;
    s_cur_tex = t;
    LARGE_INTEGER dq0, dq1;
    QueryPerformanceCounter(&dq0);
    {
        static int slow = -1, verify = -1;
        if (slow < 0) { slow = getenv("RECOMP_TEX_SLOWDEC") != NULL; verify = getenv("RECOMP_TEX_VERIFY") != NULL; }
        if (!slow && texc_decode_fast(t, e->argb)) {
            if (verify) {
                static unsigned bad, checked;
                uint32_t n = t->width * t->height, i, nb = 0;
                for (i = 0; i < n; i++) {
                    uint32_t v = 0xFFFF00FFu;
                    sample_texture(i % t->width, i / t->width, &v);
                    if (v != e->argb[i]) nb++;
                }
                checked++;
                if (nb) bad++;
                if (nb || (checked & 255) == 1)
                    fprintf(stderr, "  [TEXVERIFY] %ux%u fmt %02X: %u texels differ (%u of %u textures so far)\n", t->width, t->height, t->color, nb, bad, checked);
            }
            goto decoded;
        }
    }
    for (y = 0; y < t->height; y++)
        for (x = 0; x < t->width; x++) {
            uint32_t v;
            if (!sample_texture(x, y, &v)) {
                static uint32_t bad[256];
                if (bad[t->color & 0xFF]++ == 0)
                    fprintf(stderr, "  [GPU3D] texture format 0x%02X not sampled (%ux%u at %08X)\n",
                            t->color, t->width, t->height, t->offset);
                v = 0xFFFF00FFu;           /* magenta: visibly "unsupported" */
            }
            e->argb[y * t->width + x] = v;
        }
decoded:
    s_cur_tex = &s_gpu.tex;
    e->hash = texc_hook(e->argb, t);
    QueryPerformanceCounter(&dq1);
    g_slow_dec_t += dq1.QuadPart - dq0.QuadPart;
    s_texc_last_hash = e->hash;
    e->uidx = -1; e->uskip = 0;
    if (!gen && !s_texc_hook_changed && e->redec >= 2 && g_ultra_on == 1 && !getenv("RECOMP_ULTRA_NORETRY")) e->uskip = 1;   /* (looked for once it has stood still: texc_ultra_retry) */
    if (!gen && !s_texc_hook_changed && e->redec < 2 && g_ultra_on == 1 && ultra_on()) {   /* (not a picture the GPU drew, nor one that keeps changing) */
        e->uidx = ultra_lookup(e->hash, e->argb, (int)t->width, (int)t->height);
        if (e->uidx >= 0) ultra_request(e->uidx);
    } else if (e->uskip && ultra_on()) {   /* (2.0.1) one that keeps changing: its picture if this one is known already */
        int k = ultra_lookup_known(e->hash);
        if (k >= 0) { e->uidx = k; e->uskip = 0; ultra_request(k); }
    }
    s_texc_last_uidx = e->uidx;
    return e->argb;
}

static void sw3d_setup_stages(void)
{
    int st;
    for (st = 0; st < 4; st++) {
        const uint32_t *r = &s_tex_reg[st * 0x10];
        SwStage *S = &s_stage[st];
        uint32_t fmt = r[1];
        memset(S, 0, sizeof *S);
        S->mode = (s_3d.shader_prog >> (5 * st)) & 0x1F;
        S->t.color = (fmt >> 8) & 0xFF;
        S->t.offset = r[0] ? dma_resolve(r[0]) : 0;
        S->normalized = tex_size_from_format(S->t.color);
        if (S->normalized) {
            S->t.width  = 1u << ((fmt >> 20) & 0xF);
            S->t.height = 1u << ((fmt >> 24) & 0xF);
        } else {
            S->t.width  = r[7] >> 16;
            S->t.height = r[7] & 0xFFFF;
        }
        S->t.pitch  = r[4] >> 16;
        S->t.addr_u = r[2] & 0xF;
        S->t.addr_v = (r[2] >> 8) & 0xF;
        S->t.valid  = S->t.offset && S->t.width && S->t.height && (S->normalized || S->t.pitch);
        S->enabled  = ((r[3] >> 30) & 1) && S->t.valid;
        S->bilinear = ((r[5] >> 24) & 0xF) >= 2;
        S->mip = ((r[5] >> 16) & 0xFF) >= 3 && ((r[5] >> 16) & 0xFF) <= 6;
        if (st == 0 && !s_3d.shader_prog && !s_3d.comb_seen)
            S->mode = 1;        /* combiners never programmed: plain 2D on stage 0 */
    }
}

static void sw3d_bind_texels(void)
{
    int st;
    for (st = 0; st < 4; st++)
        s_stage[st].texels = (s_stage[st].enabled && s_tex_used[st]) ? texc_get(&s_stage[st].t) : NULL;
        s_stage[st].pow2 = s_stage[st].t.width && !(s_stage[st].t.width & (s_stage[st].t.width - 1))
                        && s_stage[st].t.height && !(s_stage[st].t.height & (s_stage[st].t.height - 1));
}

static inline int tex_addr(int c, int n, uint32_t mode)
{
    switch (mode) {
    case 1: if (!(n & (n - 1))) return c & (n - 1);                    /* wrap */
            c %= n; if (c < 0) c += n; return c;
    case 2: { int p = 2 * n; c %= p; if (c < 0) c += p;                /* mirror */
              return c < n ? c : p - 1 - c; }
    default: return c < 0 ? 0 : (c >= n ? n - 1 : c);                  /* clamp/border */
    }
}

static uint32_t tex_fetch(const SwStage *S, int iu, int iv)
{
    if (S->texels) {
        int x = tex_addr(iu, (int)S->t.width, S->t.addr_u);
        int y = tex_addr(iv, (int)S->t.height, S->t.addr_v);
        return S->texels[(size_t)y * S->t.width + x];
    }
    uint32_t texel = 0xFFFFFFFFu;
    if (S->t.addr_u != 1) { if (iu < 0) iu = 0; }
    if (S->t.addr_v != 1) { if (iv < 0) iv = 0; }
    s_cur_tex = &S->t;
    if (!sample_texture((uint32_t)iu, (uint32_t)iv, &texel)) {
        static uint32_t bad[256];
        if (bad[S->t.color & 0xFF]++ == 0)
            fprintf(stderr, "  [GPU3D] texture format 0x%02X not sampled (%ux%u at %08X)\n",
                    S->t.color, S->t.width, S->t.height, S->t.offset);
        texel = 0;
    }
    s_cur_tex = &s_gpu.tex;
    return texel;
}

static __attribute__((noinline)) void sw3d_sample(int st, const float *tc, float out[4])
{
    const SwStage *S = &s_stage[st];
    float u, v, q = tc[3];
    uint32_t t;

    out[0] = out[1] = out[2] = 0.0f; out[3] = 1.0f;
    if (S->mode == 0) { out[3] = 0.0f; return; }            /* PROGRAM_NONE */
    if (S->mode == 4) {                                      /* PASS_THROUGH */
        int i;
        for (i = 0; i < 4; i++) out[i] = fminf(fmaxf(tc[i], 0.0f), 1.0f);
        return;
    }
    if (!S->enabled) return;
    u = tc[0]; v = tc[1];
    if (S->mode == 1 && q != 0.0f && q != 1.0f) { u /= q; v /= q; }   /* 2D projective */
    if (S->normalized) { u *= (float)S->t.width; v *= (float)S->t.height; }
    if (S->bilinear) {
        float fu = u - 0.5f, fv = v - 0.5f;
        int iu = ifloor(fu), iv = ifloor(fv);
        uint32_t wu = (uint32_t)((fu - (float)iu) * 256.0f), wv = (uint32_t)((fv - (float)iv) * 256.0f);
        uint32_t t00, t10, t01, t11, rb, ag, rb2, ag2;
        if (S->texels && S->pow2) {
            /* power-of-two wrap / clamp, straight off the decoded texels */
            int x0, x1, y0, y1, w = (int)S->t.width, h = (int)S->t.height;
            if (S->t.addr_u == 1) { x0 = iu & (w - 1); x1 = (iu + 1) & (w - 1); }
            else { x0 = tex_addr(iu, w, S->t.addr_u); x1 = tex_addr(iu + 1, w, S->t.addr_u); }
            if (S->t.addr_v == 1) { y0 = iv & (h - 1); y1 = (iv + 1) & (h - 1); }
            else { y0 = tex_addr(iv, h, S->t.addr_v); y1 = tex_addr(iv + 1, h, S->t.addr_v); }
            t00 = S->texels[y0 * w + x0]; t10 = S->texels[y0 * w + x1];
            t01 = S->texels[y1 * w + x0]; t11 = S->texels[y1 * w + x1];
        } else {
            t00 = tex_fetch(S, iu, iv); t10 = tex_fetch(S, iu + 1, iv);
            t01 = tex_fetch(S, iu, iv + 1); t11 = tex_fetch(S, iu + 1, iv + 1);
        }
        if (wu > 256) wu = 256;
        if (wv > 256) wv = 256;
        /* two channels at a time, 8.8 fixed point */
        rb  = (((t00 & 0x00FF00FFu) * (256 - wu) + (t10 & 0x00FF00FFu) * wu) >> 8) & 0x00FF00FFu;
        ag  = ((((t00 >> 8) & 0x00FF00FFu) * (256 - wu) + ((t10 >> 8) & 0x00FF00FFu) * wu) >> 8) & 0x00FF00FFu;
        rb2 = (((t01 & 0x00FF00FFu) * (256 - wu) + (t11 & 0x00FF00FFu) * wu) >> 8) & 0x00FF00FFu;
        ag2 = ((((t01 >> 8) & 0x00FF00FFu) * (256 - wu) + ((t11 >> 8) & 0x00FF00FFu) * wu) >> 8) & 0x00FF00FFu;
        rb  = ((rb * (256 - wv) + rb2 * wv) >> 8) & 0x00FF00FFu;
        ag  = ((ag * (256 - wv) + ag2 * wv) >> 8) & 0x00FF00FFu;
        out[0] = (float)((rb >> 16) & 0xFF) * (1.0f / 255.0f);
        out[1] = (float)(ag & 0xFF) * (1.0f / 255.0f);
        out[2] = (float)(rb & 0xFF) * (1.0f / 255.0f);
        out[3] = (float)((ag >> 16) & 0xFF) * (1.0f / 255.0f);
        return;
    }
    t = tex_fetch(S, ifloor(u), ifloor(v));
    out[0] = ((t >> 16) & 0xFF) * (1.0f / 255.0f);
    out[1] = ((t >>  8) & 0xFF) * (1.0f / 255.0f);
    out[2] = ( t        & 0xFF) * (1.0f / 255.0f);
    out[3] = ( t >> 24        ) * (1.0f / 255.0f);
}

/* ---------------- register combiners ---------------- */

static void argb_to_f(uint32_t c, float o[4])
{
    o[0] = ((c >> 16) & 0xFF) / 255.0f; o[1] = ((c >> 8) & 0xFF) / 255.0f;
    o[2] = (c & 0xFF) / 255.0f;         o[3] = (c >> 24) / 255.0f;
}
/* Per-batch constants of the combiners, converted once (sw3d_comb_prepare). */
static float s_cf0[8][4], s_cf1[8][4], s_ff0[4], s_ff1[4], s_fogc[4];
static void sw3d_comb_prepare(void)
{
    uint32_t i, ctl = s_3d.comb_ctl, c = s_3d.fog_color;
    for (i = 0; i < 8; i++) {
        argb_to_f(s_3d.factor0[(ctl >> 12) & 1 ? i : 0], s_cf0[i]);
        argb_to_f(s_3d.factor1[(ctl >> 16) & 1 ? i : 0], s_cf1[i]);
    }
    argb_to_f(s_3d.factor0[0], s_ff0);
    argb_to_f(s_3d.factor1[0], s_ff1);
    s_fogc[0] = (c & 0xFF) / 255.0f; s_fogc[1] = ((c >> 8) & 0xFF) / 255.0f;
    s_fogc[2] = ((c >> 16) & 0xFF) / 255.0f; s_fogc[3] = 1.0f;
}

static float comb_map(float x, uint32_t map)
{
    switch (map) {
    case 0: return fmaxf(x, 0.0f);                       /* unsigned identity */
    case 1: return 1.0f - fminf(fmaxf(x, 0.0f), 1.0f);   /* unsigned invert   */
    case 2: return 2.0f * fmaxf(x, 0.0f) - 1.0f;         /* expand normal     */
    case 3: return -2.0f * fmaxf(x, 0.0f) + 1.0f;        /* expand negate     */
    case 4: return fmaxf(x, 0.0f) - 0.5f;                /* half-bias normal  */
    case 5: return -fmaxf(x, 0.0f) + 0.5f;               /* half-bias negate  */
    case 6: return x;                                    /* signed identity   */
    default: return -x;                                  /* signed negate     */
    }
}

/* One input byte: [3:0] register, [4] alpha channel, [7:5] mapping. */
static void comb_input(uint32_t in, float R[16][4], int for_alpha, float o[4])
{
    uint32_t reg = in & 0xF, map = (in >> 5) & 7;
    int alpha = (in >> 4) & 1;
    const float *r = R[reg];
    if (for_alpha) {
        float v = comb_map(alpha ? r[3] : r[2], map);
        o[0] = o[1] = o[2] = o[3] = v;
    } else if (alpha) {
        float v = comb_map(r[3], map);
        o[0] = o[1] = o[2] = v; o[3] = v;
    } else {
        o[0] = comb_map(r[0], map); o[1] = comb_map(r[1], map); o[2] = comb_map(r[2], map); o[3] = 0;
    }
}

static float comb_op(float x, uint32_t op)
{
    switch (op) {
    case 1: x -= 0.5f; break;                 /* bias */
    case 2: x *= 2.0f; break;                 /* shift left 1 */
    case 3: x = (x - 0.5f) * 2.0f; break;     /* shift left 1, bias */
    case 4: x *= 4.0f; break;                 /* shift left 2 */
    case 6: x *= 0.5f; break;                 /* shift right 1 */
    default: break;
    }
    return fminf(fmaxf(x, -1.0f), 1.0f);
}

/* The combiner program decoded once per batch (sw3d_comb_compile), so the
 * per-pixel loop does no bit-field work. */
typedef struct { uint8_t reg, alpha, map; } CIn;
typedef struct {
    CIn c[4], a[4];
    uint8_t abdot, cddot, mux, op, amux, aop;
    uint8_t dab, dcd, dsum, aab, acd, asum, ab_b2a, cd_b2a;
} CStage;
static struct {
    int n, muxmsb, has_final, need_ef, clamp_sum, fast;
    CStage st[8];
    CIn fA, fB, fC, fD, fE, fF, fG;
} s_cp;
static CIn cin_decode(uint32_t b) { CIn c; c.reg = b & 0xF; c.alpha = (b >> 4) & 1; c.map = (b >> 5) & 7; return c; }
/* (2.0.4, testing) RECOMP_COMBLOG=1: each skin's (stage 0's texture) draw program once: the stages' textures and modes,
 * the combiner's inputs (register, .a for alpha) and the final combiner's, to see where a character's shine comes from */
static void comb_log(const uint32_t *hk)
{
    static int on = -1; static uint32_t seen[512]; static int ns; int i, q; uint32_t key;
    static const char *const rn[16] = { "0", "c0", "c1", "fog", "v0", "v1", "?6", "?7", "t0", "t1", "t2", "t3", "r0", "r1", "v1+r0", "EF" };
    if (on < 0) on = getenv("RECOMP_COMBLOG") != NULL;
    if (!on || !hk[0]) return;
    key = hk[0] ^ (s_3d.comb_ctl * 2654435761u) ^ (s_3d.c_icw[0] * 40503u) ^ hk[1] ^ (hk[2] << 1) ^ (hk[3] << 2);
    for (q = 0; q < ns && seen[q] != key; q++) {}
    if (q < ns || ns >= 512) return;
    seen[ns++] = key;
    fprintf(stderr, "  [COMB] t0 %08X t1 %08X t2 %08X t3 %08X modes %u %u %u %u | stages %d:", hk[0], hk[1], hk[2], hk[3],
            s_stage[0].mode, s_stage[1].mode, s_stage[2].mode, s_stage[3].mode, s_cp.n);
    for (i = 0; i < s_cp.n && i < 8; i++) { const CStage *S = &s_cp.st[i]; int j;
        fprintf(stderr, " [rgb"); for (j = 0; j < 4; j++) fprintf(stderr, " %s%s/m%d", rn[S->c[j].reg], S->c[j].alpha ? ".a" : "", S->c[j].map);
        fprintf(stderr, " op%d mux%d dot%d%d", S->op, S->mux, S->abdot, S->cddot);
        fprintf(stderr, " ->%s,%s,%s a", rn[S->dab], rn[S->dcd], rn[S->dsum]); for (j = 0; j < 4; j++) fprintf(stderr, " %s%s", rn[S->a[j].reg], S->a[j].alpha ? ".a" : "");
        fprintf(stderr, " ->%s,%s,%s]", rn[S->aab], rn[S->acd], rn[S->asum]); }
    fprintf(stderr, " muxmsb %d", s_cp.muxmsb);
    if (s_cp.has_final) fprintf(stderr, " fmaps %d %d %d %d %d %d %d", s_cp.fA.map, s_cp.fB.map, s_cp.fC.map, s_cp.fD.map, s_cp.fE.map, s_cp.fF.map, s_cp.fG.map);
    if (s_cp.has_final) fprintf(stderr, " final A %s%s B %s%s C %s%s D %s%s E %s%s F %s%s G %s%s", rn[s_cp.fA.reg], s_cp.fA.alpha ? ".a" : "",
        rn[s_cp.fB.reg], s_cp.fB.alpha ? ".a" : "", rn[s_cp.fC.reg], s_cp.fC.alpha ? ".a" : "", rn[s_cp.fD.reg], s_cp.fD.alpha ? ".a" : "",
        rn[s_cp.fE.reg], s_cp.fE.alpha ? ".a" : "", rn[s_cp.fF.reg], s_cp.fF.alpha ? ".a" : "", rn[s_cp.fG.reg], s_cp.fG.alpha ? ".a" : "");
    fprintf(stderr, " | atest %d blend %d %X %X\n", (int)s_3d.alpha_test, (int)s_gpu.blend_enable, (unsigned)s_gpu.blend_sfactor, (unsigned)s_gpu.blend_dfactor);
    fflush(stderr);
}
static void sw3d_comb_compile(void)
{
    uint32_t i, ctl = s_3d.comb_ctl, n = ctl & 0xFF;
    if (n > 8) n = 8;
    s_cp.n = (int)n;
    s_cp.muxmsb = (ctl >> 8) & 1;
    for (i = 0; i < n; i++) {
        CStage *S = &s_cp.st[i];
        uint32_t icw = s_3d.c_icw[i], ocw = s_3d.c_ocw[i], aicw = s_3d.a_icw[i], aocw = s_3d.a_ocw[i];
        S->c[0] = cin_decode(icw >> 24); S->c[1] = cin_decode(icw >> 16);
        S->c[2] = cin_decode(icw >> 8);  S->c[3] = cin_decode(icw);
        S->a[0] = cin_decode(aicw >> 24); S->a[1] = cin_decode(aicw >> 16);
        S->a[2] = cin_decode(aicw >> 8);  S->a[3] = cin_decode(aicw);
        S->abdot = (ocw >> 13) & 1; S->cddot = (ocw >> 12) & 1; S->mux = (ocw >> 14) & 1; S->op = (ocw >> 15) & 7;
        S->amux = (aocw >> 14) & 1; S->aop = (aocw >> 15) & 7;
        S->dab = (ocw >> 4) & 0xF; S->dcd = ocw & 0xF; S->dsum = (ocw >> 8) & 0xF;
        S->aab = (aocw >> 4) & 0xF; S->acd = aocw & 0xF; S->asum = (aocw >> 8) & 0xF;
        S->ab_b2a = (ocw >> 19) & 1; S->cd_b2a = (ocw >> 18) & 1;
    }
    {
        uint32_t cw0 = s_3d.spec_fog0, cw1 = s_3d.spec_fog1;
        s_cp.has_final = cw0 || cw1;
        s_cp.fA = cin_decode(cw0 >> 24); s_cp.fB = cin_decode(cw0 >> 16);
        s_cp.fC = cin_decode(cw0 >> 8);  s_cp.fD = cin_decode(cw0);
        s_cp.fE = cin_decode(cw1 >> 24); s_cp.fF = cin_decode(cw1 >> 16);
        s_cp.fG = cin_decode(cw1 >> 8);
        s_cp.clamp_sum = (cw1 & 0x80) != 0;
        s_cp.need_ef = s_cp.fA.reg == 15 || s_cp.fB.reg == 15 || s_cp.fC.reg == 15 || s_cp.fD.reg == 15 || s_cp.fG.reg == 15;
    }
    /* Fast path: one stage R0 = A*B (colour and alpha), and a final
     * combiner that is either "R0" or the fog blend. Most of a frame. */
    s_cp.fast = 0;
    if (n == 1) {
        const CStage *S = &s_cp.st[0];
#define ZERO_IN(c) ((c).reg == 0 && ((c).map == 0 || (c).map == 6))
        int stage_ok = ZERO_IN(S->c[2]) && ZERO_IN(S->c[3]) && ZERO_IN(S->a[2]) && ZERO_IN(S->a[3])
            && !S->abdot && !S->cddot && !S->mux && !S->amux && (S->op == 0 || S->op == 2 || S->op == 4)
            && (S->aop == 0 || S->aop == 2 || S->aop == 4)
            && S->dab == 12 && !S->dcd && !S->dsum && S->aab == 12 && !S->acd && !S->asum && !S->ab_b2a;
        if (stage_ok) {
            int g_r0a = s_cp.fG.reg == 12 && s_cp.fG.alpha && s_cp.fG.map == 0;
            if (!s_cp.has_final)
                s_cp.fast = 1;
            else if (ZERO_IN(s_cp.fA) && ZERO_IN(s_cp.fB) && ZERO_IN(s_cp.fC) && s_cp.fD.reg == 12 && !s_cp.fD.alpha
                     && s_cp.fD.map == 0 && g_r0a)
                s_cp.fast = 1;
            else if (s_cp.fA.reg == 3 && s_cp.fA.alpha && s_cp.fA.map == 0 && s_cp.fB.reg == 12 && !s_cp.fB.alpha
                     && s_cp.fB.map == 0 && s_cp.fC.reg == 3 && !s_cp.fC.alpha && s_cp.fC.map == 0 && ZERO_IN(s_cp.fD) && g_r0a)
                s_cp.fast = 2;
        }
#undef ZERO_IN
    }
}
/* (2.0.4) a skin's own light sheet where the game draws no shine at all: most of the people in the levels (orcs, Uruk-hai,
 * Rohirrim, Saruman...) are drawn texture x light and nothing more. With "<skin ID>_sheet.png" in textures_custom such a
 * draw gets the heroes' kind of program for that draw: its light again on top where the sheet is white (half of it, the
 * light the game gives the hero's shine being the specular one it gives these none of), the sheet read on stage 2 by the
 * skin's own coordinates (sflags 32). The game's program back after the binding. RECOMP_NPCSHEET_OFF: none */
static int npc_sheet_shape(void)
{
    const CStage *S = &s_cp.st[0];
    static int off = -1;
    if (off < 0) off = getenv("RECOMP_NPCSHEET_OFF") != NULL;
    if (off || s_cp.n != 1 || !s_stage[0].enabled || s_stage[0].mode != 1 || s_stage[2].mode != 0) return 0;
    return S->c[0].reg == 8 && !S->c[0].alpha && S->c[1].reg == 4 && !S->c[1].alpha && S->c[2].reg == 0 && S->c[3].reg == 0
        && S->c[2].map == 0 && S->c[3].map == 0 && S->dab == 12 && !S->dcd && !S->dsum && !S->abdot && !S->mux && S->op == 0;
}
static CStage s_npcsh_save[2]; static int s_npcsh_n;
static void npc_sheet_patch(void)
{
    CStage *A = &s_cp.st[0], *B = &s_cp.st[1];
    s_npcsh_save[0] = *A; s_npcsh_save[1] = *B; s_npcsh_n = s_cp.n;
    *B = *A;                                    /* (the game's: R0 = t0 x v0, its alpha as it was) */
    B->c[2].reg = 0; B->c[2].alpha = 0; B->c[2].map = 1;   /* + 1 x R0 */
    B->c[3].reg = 12; B->c[3].alpha = 0; B->c[3].map = 0;
    B->dab = 0; B->dcd = 0; B->dsum = 12;
    memset(A, 0, sizeof *A);                    /* R0 = v0 x t2.a, halved; its alpha untouched */
    A->c[0].reg = 4; A->c[1].reg = 10; A->c[1].alpha = 1;
    A->dab = 12; A->op = 6;
    s_cp.n = 2;
}
static void npc_sheet_restore(void) { s_cp.st[0] = s_npcsh_save[0]; s_cp.st[1] = s_npcsh_save[1]; s_cp.n = s_npcsh_n; }
static inline float cmap(float x, int map)
{
    switch (map) {
    case 0: return x > 0.0f ? x : 0.0f;
    case 1: return 1.0f - fminf(fmaxf(x, 0.0f), 1.0f);
    case 2: return 2.0f * fmaxf(x, 0.0f) - 1.0f;
    case 3: return -2.0f * fmaxf(x, 0.0f) + 1.0f;
    case 4: return fmaxf(x, 0.0f) - 0.5f;
    case 5: return -fmaxf(x, 0.0f) + 0.5f;
    case 6: return x;
    default: return -x;
    }
}
static inline void cin_rgb(const CIn *c, float R[16][4], float o[4])
{
    const float *r = R[c->reg];
    if (c->alpha) { float v = cmap(r[3], c->map); o[0] = o[1] = o[2] = v; }
    else if (c->map == 0) { o[0] = r[0] > 0.0f ? r[0] : 0.0f; o[1] = r[1] > 0.0f ? r[1] : 0.0f; o[2] = r[2] > 0.0f ? r[2] : 0.0f; }
    else { o[0] = cmap(r[0], c->map); o[1] = cmap(r[1], c->map); o[2] = cmap(r[2], c->map); }
}
static inline float cin_a(const CIn *c, float R[16][4])
{
    return cmap(c->alpha ? R[c->reg][3] : R[c->reg][2], c->map);
}

static __attribute__((noinline)) void sw3d_combine(const float *att, float out[4])
{
    float R[16][4];
    uint32_t n, i, k, ctl = s_3d.comb_ctl;
    int st;

    memset(R[0], 0, sizeof R[0]);
    memset(R[6], 0, 2 * sizeof R[0]);
    memset(R[12], 0, 4 * sizeof R[0]);
    for (st = 0; st < 4; st++)
        if (s_tex_used[st])
            sw3d_sample(st, &att[SA_T0 + 4 * st], R[8 + st]);
        else
            memset(R[8 + st], 0, sizeof R[0]);
    memcpy(R[4], &att[SA_D0], 4 * sizeof(float));
    memcpy(R[5], &att[SA_D1], 4 * sizeof(float));
    {
        float fc[4];
        memcpy(fc, s_fogc, sizeof fc);           /* ABGR, converted per batch */
        if (s_3d.fog_enable) {
            /* NV2A fog factor from the fog coordinate (oFog.x), as xemu
             * derives it: linear p0 + d*p1 - 1, exp p0 + 2^(16*d*p1) - 1.5,
             * exp2 p0 + 2^(-32*(d*p1)^2) - 1.5. The XDK sets p0=p1=1 for a
             * shader that writes the factor itself, which comes out as d. */
            float dd = att[SA_FOG], f;
            switch (s_3d.fog_mode) {
            case 0x800: case 0x802:
                if (s_3d.fog_mode == 0x802) dd = fabsf(dd);
                f = s_3d.fog_params[0] + exp2f(dd * s_3d.fog_params[1] * 16.0f) - 1.5f; break;
            case 0x801: case 0x803:
                if (s_3d.fog_mode == 0x803) dd = fabsf(dd);
                f = s_3d.fog_params[0] + exp2f(-dd * dd * s_3d.fog_params[1] * s_3d.fog_params[1] * 32.0f) - 1.5f; break;
            case 0x804:
                dd = fabsf(dd); /* fall through */
            default:
                f = s_3d.fog_params[0] + dd * s_3d.fog_params[1] - 1.0f; break;
            }
            fc[3] = fminf(fmaxf(f, 0.0f), 1.0f);
        }
        memcpy(R[3], fc, sizeof fc);
    }
    R[12][3] = R[8][3];                          /* R0.a starts as T0.a */

    if (!s_3d.comb_seen) {                       /* never programmed: modulate */
        for (k = 0; k < 4; k++)
            out[k] = (s_stage[0].enabled ? R[8][k] : 1.0f) * R[4][k];
        return;
    }

    (void)n; (void)i; (void)ctl;
    if (s_cp.fast) {
        const CStage *S = &s_cp.st[0];
        float A[4], B[4], a, sc = S->op == 2 ? 2.0f : S->op == 4 ? 4.0f : 1.0f;
        float asc = S->aop == 2 ? 2.0f : S->aop == 4 ? 4.0f : 1.0f;
        memcpy(R[1], s_cf0[0], sizeof R[1]);
        memcpy(R[2], s_cf1[0], sizeof R[2]);
        cin_rgb(&S->c[0], R, A); cin_rgb(&S->c[1], R, B);
        a = cin_a(&S->a[0], R) * cin_a(&S->a[1], R) * asc;
        a = fminf(fmaxf(a, 0.0f), 1.0f);       /* [-1,1] clamp, then the final clamp */
        for (k = 0; k < 3; k++) {
            float v = fminf(fmaxf(A[k] * B[k] * sc, 0.0f), 1.0f);
            if (s_cp.fast == 2) {
                float f = fminf(fmaxf(R[3][3], 0.0f), 1.0f);
                v = fminf(fmaxf(f * v + (1.0f - f) * fmaxf(R[3][k], 0.0f), 0.0f), 1.0f);
            }
            out[k] = v;
        }
        out[3] = a;
        return;
    }
    for (i = 0; i < (uint32_t)s_cp.n; i++) {
        const CStage *S = &s_cp.st[i];
        float A[4], B[4], C[4], D[4], ab[3], cd[3], sum[3];
        float res_rgb[3][3], res_a[3];
        memcpy(R[1], s_cf0[i], sizeof R[1]);
        memcpy(R[2], s_cf1[i], sizeof R[2]);
        cin_rgb(&S->c[0], R, A); cin_rgb(&S->c[1], R, B);
        cin_rgb(&S->c[2], R, C); cin_rgb(&S->c[3], R, D);
        if (S->abdot) { float d = A[0]*B[0] + A[1]*B[1] + A[2]*B[2]; ab[0] = ab[1] = ab[2] = d; }
        else { ab[0] = A[0]*B[0]; ab[1] = A[1]*B[1]; ab[2] = A[2]*B[2]; }
        if (S->cddot) { float d = C[0]*D[0] + C[1]*D[1] + C[2]*D[2]; cd[0] = cd[1] = cd[2] = d; }
        else { cd[0] = C[0]*D[0]; cd[1] = C[1]*D[1]; cd[2] = C[2]*D[2]; }
        if (S->mux) {
            int sel = s_cp.muxmsb ? (R[12][3] >= 0.5f) : (((int)(R[12][3] * 255.0f + 0.5f)) & 1);
            for (k = 0; k < 3; k++) sum[k] = sel ? cd[k] : ab[k];
        } else for (k = 0; k < 3; k++) sum[k] = ab[k] + cd[k];
        for (k = 0; k < 3; k++) {
            res_rgb[0][k] = comb_op(ab[k], S->op);
            res_rgb[1][k] = comb_op(cd[k], S->op);
            res_rgb[2][k] = comb_op(sum[k], S->op);
        }
        {
            float a0 = cin_a(&S->a[0], R), a1 = cin_a(&S->a[1], R), a2 = cin_a(&S->a[2], R), a3 = cin_a(&S->a[3], R);
            float abs_ = a0 * a1, cds = a2 * a3, sm;
            if (S->amux) {
                int sel = s_cp.muxmsb ? (R[12][3] >= 0.5f) : (((int)(R[12][3] * 255.0f + 0.5f)) & 1);
                sm = sel ? cds : abs_;
            } else sm = abs_ + cds;
            res_a[0] = comb_op(abs_, S->aop); res_a[1] = comb_op(cds, S->aop); res_a[2] = comb_op(sm, S->aop);
        }
        if (S->dab) { memcpy(R[S->dab], res_rgb[0], 3 * sizeof(float)); if (S->ab_b2a) R[S->dab][3] = res_rgb[0][2]; }
        if (S->dcd) { memcpy(R[S->dcd], res_rgb[1], 3 * sizeof(float)); if (S->cd_b2a) R[S->dcd][3] = res_rgb[1][2]; }
        if (S->dsum) memcpy(R[S->dsum], res_rgb[2], 3 * sizeof(float));
        if (S->aab)  R[S->aab][3]  = res_a[0];
        if (S->acd)  R[S->acd][3]  = res_a[1];
        if (S->asum) R[S->asum][3] = res_a[2];
    }

    if (s_diag_px > 0) {
        s_diag_px--;
        fprintf(stderr, "  [PXDIAG] V0 %.3f %.3f %.3f %.3f V1 %.3f %.3f %.3f %.3f T0 %.3f %.3f %.3f %.3f T1 %.3f %.3f %.3f %.3f R0 %.3f %.3f %.3f %.3f R1 %.3f %.3f %.3f %.3f uv0 %.3f %.3f\n",
                R[4][0],R[4][1],R[4][2],R[4][3], R[5][0],R[5][1],R[5][2],R[5][3], R[8][0],R[8][1],R[8][2],R[8][3],
                R[9][0],R[9][1],R[9][2],R[9][3], R[12][0],R[12][1],R[12][2],R[12][3], R[13][0],R[13][1],R[13][2],R[13][3],
                att[SA_T0], att[SA_T0+1]);
    }
    /* final combiner: rgb = A*B + (1-A)*C + D, alpha = G */
    if (!s_cp.has_final) {
        for (k = 0; k < 4; k++) out[k] = fminf(fmaxf(R[12][k], 0.0f), 1.0f);
        return;
    }
    {
        float A[4], B[4], C[4], D[4], E[4], F[4];
        memcpy(R[1], s_ff0, sizeof R[1]);
        memcpy(R[2], s_ff1, sizeof R[2]);
        if (s_cp.need_ef) {
            cin_rgb(&s_cp.fE, R, E); cin_rgb(&s_cp.fF, R, F);
            for (k = 0; k < 3; k++) R[15][k] = E[k] * F[k];                         /* E*F */
        }
        for (k = 0; k < 3; k++) {
            R[14][k] = R[5][k] + R[12][k];                  /* V1 + R0 */
            if (s_cp.clamp_sum) R[14][k] = fminf(R[14][k], 1.0f);
        }
        cin_rgb(&s_cp.fA, R, A); cin_rgb(&s_cp.fB, R, B);
        cin_rgb(&s_cp.fC, R, C); cin_rgb(&s_cp.fD, R, D);
        for (k = 0; k < 3; k++) {
            float a = fminf(fmaxf(A[k], 0.0f), 1.0f);
            out[k] = a * B[k] + (1.0f - a) * C[k] + D[k];
            out[k] = fminf(fmaxf(out[k], 0.0f), 1.0f);
        }
        out[3] = fminf(fmaxf(cin_a(&s_cp.fG, R), 0.0f), 1.0f);
    }
}

/* ---------------- rasteriser ---------------- */

static int depth_pass(float z, float d)
{
    switch (s_3d.depth_func & 0xF) {
    case 0: return 0;
    case 1: return z <  d;
    case 2: return z == d;
    case 3: return z <= d;
    case 4: return z >  d;
    case 5: return z != d;
    case 6: return z >= d;
    default: return 1;
    }
}

static int alpha_pass(uint32_t a)
{
    uint32_t r = s_3d.alpha_ref;
    switch (s_3d.alpha_func & 0xF) {
    case 0: return 0;
    case 1: return a <  r;
    case 2: return a == r;
    case 3: return a <= r;
    case 4: return a >  r;
    case 5: return a != r;
    case 6: return a >= r;
    default: return 1;
    }
}

/* Blend factor per channel, all in [0,1]. */
static float blend_factor(uint32_t f, int ch, const float s[4], const float d[4], const float k[4])
{
    switch (f) {
    case 0x0000: return 0.0f;
    case 0x0001: return 1.0f;
    case 0x0300: return s[ch];
    case 0x0301: return 1.0f - s[ch];
    case 0x0302: return s[3];
    case 0x0303: return 1.0f - s[3];
    case 0x0304: return d[3];
    case 0x0305: return 1.0f - d[3];
    case 0x0306: return d[ch];
    case 0x0307: return 1.0f - d[ch];
    case 0x0308: return ch == 3 ? 1.0f : fminf(s[3], 1.0f - d[3]);
    case 0x8001: return k[ch];
    case 0x8002: return 1.0f - k[ch];
    case 0x8003: return k[3];
    case 0x8004: return 1.0f - k[3];
    default:     return 1.0f;
    }
}

/* Colour write with the title's blend, equation and write mask. */
static uint64_t s_bl_px; static double s_bl_sum[4];
static __attribute__((noinline)) void put_pixel3d(uint32_t bpp, int x, int y, const float src[4], int s_rt_stats)
{
    if (s_rt_stats) { s_bl_px++; s_bl_sum[0] += src[0]; s_bl_sum[1] += src[1]; s_bl_sum[2] += src[2]; s_bl_sum[3] += src[3]; }
    uint8_t *row = s_surface + (size_t)y * s_gpu.pitch;
    float d[4] = {0, 0, 0, 1}, o[4], k[4];
    uint32_t dst = 0, out, m = s_3d.color_mask;
    int i;

    {
        static int wx = -2, wy, cnt;
        if (wx == -2) {
            const char *e = getenv("RECOMP_PIXWATCH");
            wx = -1;
            if (e) sscanf(e, "%d,%d", &wx, &wy);
        }
        if (x == wx && y == wy && ((cnt++ % 3000) < 60)) {
            fprintf(stderr, "  [PIX] batch %u src %.3f %.3f %.3f %.3f blend %u %X/%X cmask %08X st %u comb %08X t0 %08X/%02X t1 %08X/%02X prim %u n %u\n",
                    s_3d.batches, src[0], src[1], src[2], src[3], s_gpu.blend_enable, s_gpu.blend_sfactor,
                    s_gpu.blend_dfactor, s_3d.color_mask, s_3d.stencil_test, s_3d.comb_ctl,
                    s_stage[0].t.offset, s_stage[0].t.color, s_stage[1].t.offset, s_stage[1].t.color,
                    s_gpu.prim, s_gpu.idx_count);
        }
    }
    if (bpp == 4 && m == 0x01010101u && !s_gpu.blend_enable) {
        /* Opaque full write: the common case, no destination read. */
        float r = fminf(fmaxf(src[0], 0.0f), 1.0f), g = fminf(fmaxf(src[1], 0.0f), 1.0f);
        float b = fminf(fmaxf(src[2], 0.0f), 1.0f), a = fminf(fmaxf(src[3], 0.0f), 1.0f);
        ((uint32_t *)row)[x] = ((uint32_t)(a * 255.0f + 0.5f) << 24) | ((uint32_t)(r * 255.0f + 0.5f) << 16)
                             | ((uint32_t)(g * 255.0f + 0.5f) << 8) | (uint32_t)(b * 255.0f + 0.5f);
        if (s_rt_stats) s_gpu.pixels++;
        return;
    }
    if (bpp == 4) dst = ((const uint32_t *)row)[x];
    else {
        uint32_t t = ((const uint16_t *)row)[x];
        dst = 0xFF000000u | ((t & 0xF800u) << 8) | ((t & 0x07E0u) << 5) | ((t & 0x001Fu) << 3);
    }
    d[0] = ((dst >> 16) & 0xFF) / 255.0f; d[1] = ((dst >> 8) & 0xFF) / 255.0f;
    d[2] = (dst & 0xFF) / 255.0f;         d[3] = (dst >> 24) / 255.0f;

    if (s_gpu.blend_enable) {
        k[0] = ((s_3d.blend_color >> 16) & 0xFF) / 255.0f; k[1] = ((s_3d.blend_color >> 8) & 0xFF) / 255.0f;
        k[2] = (s_3d.blend_color & 0xFF) / 255.0f;         k[3] = (s_3d.blend_color >> 24) / 255.0f;
        for (i = 0; i < 4; i++) {
            float fs = blend_factor(s_gpu.blend_sfactor, i, src, d, k);
            float fd = blend_factor(s_gpu.blend_dfactor, i, src, d, k);
            float a = src[i] * fs, b = d[i] * fd;
            switch (s_3d.blend_eq) {
            case 0x800A: o[i] = a - b; break;               /* subtract */
            case 0x800B: o[i] = b - a; break;               /* reverse subtract */
            case 0x8007: o[i] = fminf(src[i], d[i]); break;
            case 0x8008: o[i] = fmaxf(src[i], d[i]); break;
            default:     o[i] = a + b; break;
            }
            if (o[i] < 0.0f) o[i] = 0.0f;
            if (o[i] > 1.0f) o[i] = 1.0f;
        }
    } else {
        memcpy(o, src, sizeof o);
    }
    if (!(m & 0x00010000u)) o[0] = d[0];
    if (!(m & 0x00000100u)) o[1] = d[1];
    if (!(m & 0x00000001u)) o[2] = d[2];
    if (!(m & 0x01000000u)) o[3] = d[3];
    out = ((uint32_t)(o[3] * 255.0f + 0.5f) << 24) | ((uint32_t)(o[0] * 255.0f + 0.5f) << 16)
        | ((uint32_t)(o[1] * 255.0f + 0.5f) << 8) | (uint32_t)(o[2] * 255.0f + 0.5f);
    if (s_rt_stats) s_gpu.pixels++;
    if (bpp == 4) ((uint32_t *)row)[x] = out;
    else ((uint16_t *)row)[x] = (uint16_t)(((out >> 8) & 0xF800) | ((out >> 5) & 0x07E0) | ((out >> 3) & 0x001F));
}

static int s_surface_ok;
static void sw3d_tri_raster(const SwVert *A, const SwVert *B, const SwVert *C, int nth, int idx)
{
    const int s_rt_stats = nth == 1;   /* shared counters: never while threads share the batch */
    uint32_t bpp = surface_bpp();
    float ax, ay, bx, by, cx, cy, area, iwa, iwb, iwc, za, zb, zc;
    int minx, maxx, miny, maxy, x, y;

    if (bpp != 4 && bpp != 2) return;
    /* No stencil buffer: a stencil-tested pass (shadow-volume darkening,
     * masked decals) would cover everything, so it is not drawn. */

    iwa = 1.0f / A->p[3]; iwb = 1.0f / B->p[3]; iwc = 1.0f / C->p[3];
    ax = A->p[0] * iwa; ay = A->p[1] * iwa; za = A->p[2] * iwa;
    bx = B->p[0] * iwb; by = B->p[1] * iwb; zb = B->p[2] * iwb;
    cx = C->p[0] * iwc; cy = C->p[1] * iwc; zc = C->p[2] * iwc;

    area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
    if (area == 0.0f || !isfinite(area)) return;
    if (s_3d.cull_enable) {
        /* Window y grows downward, so area > 0 is clockwise on screen. */
        int cw = area > 0.0f;
        int front = (s_3d.front_face == 0x900) ? cw : !cw;
        static int flip = -1;
        if (flip < 0) flip = getenv("RECOMP_CULL_FLIP") != NULL;
        if (flip) front = !front;
        if ((s_3d.cull_face == 0x405 && !front) || (s_3d.cull_face == 0x404 && front)
            || s_3d.cull_face == 0x408) {
            if (s_rt_stats) s_3d.tris_culled++;
            return;
        }
    }
    if (!s_surface_ok) return;

    minx = (int)floorf(fminf(ax, fminf(bx, cx)));
    maxx = (int)ceilf (fmaxf(ax, fmaxf(bx, cx)));
    miny = (int)floorf(fminf(ay, fminf(by, cy)));
    maxy = (int)ceilf (fmaxf(ay, fmaxf(by, cy)));
    if (minx < (int)s_gpu.clip_x) minx = (int)s_gpu.clip_x;
    if (miny < (int)s_gpu.clip_y) miny = (int)s_gpu.clip_y;
    if (maxx > (int)(s_gpu.clip_x + s_gpu.clip_w)) maxx = (int)(s_gpu.clip_x + s_gpu.clip_w);
    if (maxy > (int)(s_gpu.clip_y + s_gpu.clip_h)) maxy = (int)(s_gpu.clip_y + s_gpu.clip_h);
    if (minx >= maxx || miny >= maxy) { if (s_rt_stats) s_gpu.tris_skipped_offscreen++; return; }
    if (getenv("RECOMP_BIGTRI") && (maxx - minx) * (maxy - miny) > 120000 && s_3d.batches > 20000) {
        static int nbig;
        if ((nbig++ % 4000) < 12)
            fprintf(stderr, "  [BIGTRI] batch %u prim %u n %u (%.0f,%.0f z%.0f w%.3f)(%.0f,%.0f z%.0f w%.3f)(%.0f,%.0f z%.0f w%.3f) blend %u %X/%X eq %X cmask %08X z %u/%X/%u st %u comb %08X cw0 %08X t0 %08X fmt %02X en %d D0 %.2f %.2f %.2f %.2f stf %X ref %X m %X wm %X ops %X/%X/%X at %u %X/%u\n",
                    s_3d.batches, s_gpu.prim, s_gpu.idx_count, ax, ay, za, A->p[3], bx, by, zb, B->p[3], cx, cy, zc, C->p[3],
                    s_gpu.blend_enable, s_gpu.blend_sfactor, s_gpu.blend_dfactor, s_3d.blend_eq, s_3d.color_mask,
                    s_3d.depth_test, s_3d.depth_func, s_3d.depth_mask, s_3d.stencil_test, s_3d.comb_ctl, s_3d.spec_fog0,
                    s_stage[0].t.offset, s_stage[0].t.color, s_stage[0].enabled,
                    A->a[0], A->a[1], A->a[2], A->a[3], s_3d.st_func, s_3d.st_ref, s_3d.st_mask, s_3d.st_wmask,
                    s_3d.st_fail, s_3d.st_zfail, s_3d.st_zpass, s_3d.alpha_test, s_3d.alpha_func, s_3d.alpha_ref);
    }
    if ((s_3d.depth_test || s_3d.stencil_test) && (!s_zbuf || (uint32_t)maxx > s_zbuf_w || (uint32_t)maxy > s_zbuf_h))
        return;              /* sw3d_batch sized the buffer for the surface */

    {
        float inv_area = 1.0f / area;
        float aw[SW_NATTR], bw[SW_NATTR], cw_[SW_NATTR];
        float att[SW_NATTR], col[4];
        int k, j, nlist = 0, list[SW_NATTR];
        /* Only the attributes this batch's combiners read (sw3d_batch fills
         * s_attr_need): most passes use diffuse and one or two texcoords. */
        for (k = 0; k < SW_NATTR; k++) {
            att[k] = 0.0f;
            if (s_attr_need[k]) list[nlist++] = k;
        }
        /* attributes pre-divided by w, for perspective-correct interpolation */
        for (j = 0; j < nlist; j++) {
            k = list[j];
            aw[k] = A->a[k] * iwa; bw[k] = B->a[k] * iwb; cw_[k] = C->a[k] * iwc;
        }
        {
        /* Edge functions as e = ex*px + ey*py + e0, stepped per pixel. */
        const float e0x = -(cy - by) * inv_area, e0y = (cx - bx) * inv_area;
        const float e0c = ((cx - bx) * (-by) - (cy - by) * (-bx)) * inv_area;
        const float e1x = -(ay - cy) * inv_area, e1y = (ax - cx) * inv_area;
        const float e1c = ((ax - cx) * (-cy) - (ay - cy) * (-cx)) * inv_area;
        const int need_z = s_3d.depth_test || s_3d.stencil_test;
        for (y = miny; y < maxy; y++) {
            float py = (float)y + 0.5f;
            float px0;
            if (nth > 1 && ((y >> 3) % nth) != idx) continue;   /* another thread's band */
            float w0, w1;
            size_t zrow = (size_t)y * s_zbuf_w;
            int xs = minx, xe = maxx;
            {
                /* The span of this row inside all three edges, solved rather
                 * than searched: a long thin or guard-band triangle has a
                 * bounding box many times its area. */
                const float ex[3] = { e0x, e1x, -e0x - e1x };
                const float ec[3] = { e0y * py + e0c, e1y * py + e1c, 1.0f - (e0y * py + e0c) - (e1y * py + e1c) };
                float lo = (float)minx, hi = (float)maxx;
                int i3;
                for (i3 = 0; i3 < 3; i3++) {
                    /* ex*(x+0.5) + ec >= -eps */
                    if (ex[i3] > 1e-12f) { float b = (-1e-6f - ec[i3]) / ex[i3] - 0.5f; if (b > lo) lo = b; }
                    else if (ex[i3] < -1e-12f) { float b = (-1e-6f - ec[i3]) / ex[i3] - 0.5f; if (b < hi) hi = b; }
                    else if (ec[i3] < -1e-6f) { lo = 1.0f; hi = 0.0f; }
                }
                if (lo > hi) continue;
                xs = (int)ceilf(lo) - 1; if (xs < minx) xs = minx;
                xe = (int)floorf(hi) + 2; if (xe > maxx) xe = maxx;
                if (xs >= xe) continue;
            }
            px0 = (float)xs + 0.5f;
            w0 = e0x * px0 + e0y * py + e0c;
            w1 = e1x * px0 + e1y * py + e1c;
            if (s_rt_stats) s_st_bbox += (uint64_t)(xe - xs);
            for (x = xs; x < xe; x++, w0 += e0x, w1 += e1x) {
                float w2 = 1.0f - w0 - w1;                                            /* weight of C */
                float z = 0.0f, q;
                uint32_t a8;
                if (w0 < -1e-6f || w1 < -1e-6f || w2 < -1e-6f) continue;
                if (s_rt_stats) s_st_inside++;
                if (need_z) z = w0 * za + w1 * zb + w2 * zc;
                if (s_3d.stencil_test && s_sbuf) {
                    uint8_t *sp = &s_sbuf[zrow + x];
                    if (!stencil_pass(*sp)) { stencil_op(sp, s_3d.st_fail); continue; }
                    if (s_3d.depth_test && s_zbuf && !depth_pass(z, s_zbuf[zrow + x])) {
                        stencil_op(sp, s_3d.st_zfail); continue;
                    }
                    stencil_op(sp, s_3d.st_zpass);
                } else if (s_3d.depth_test && s_zbuf) {
                    if (!depth_pass(z, s_zbuf[zrow + x])) continue;
                }
                q = w0 * iwa + w1 * iwb + w2 * iwc;
                if (q == 0.0f) continue;
                q = 1.0f / q;
                for (j = 0; j < nlist; j++) {
                    k = list[j];
                    att[k] = (w0 * aw[k] + w1 * bw[k] + w2 * cw_[k]) * q;
                }
                sw3d_combine(att, col);
                if (s_rt_stats) s_st_shaded++;
                a8 = (uint32_t)(col[3] * 255.0f + 0.5f);
                if (s_3d.alpha_test && !alpha_pass(a8)) continue;
                if (s_3d.depth_test && s_3d.depth_mask && s_zbuf)
                    s_zbuf[zrow + x] = z;
                if (s_3d.color_mask)
                    put_pixel3d(bpp, x, y, col, s_rt_stats);
                if (s_rt_stats) s_3d.pixels++;
            }
        }
        }
    }
    if (s_rt_stats) {
        s_3d.tris_out++;
        s_gpu.tris_drawn++;
        s_gpu.drawn_offset = s_gpu.color_offset;
    }
}

/* Triangles of the current batch, collected for the raster threads. */
typedef struct { SwVert v[3]; } SwTriJob;
static SwTriJob *s_jobs;
static uint32_t s_jobs_n, s_jobs_cap;
static int s_rt_collect;
static double s_jobs_area;
static void sw3d_tri(const SwVert *A, const SwVert *B, const SwVert *C)
{
    if (!s_rt_collect) { sw3d_tri_raster(A, B, C, 1, 0); return; }
    if (s_jobs_n == s_jobs_cap) {
        uint32_t nc = s_jobs_cap ? s_jobs_cap * 2 : 1024;
        SwTriJob *nj = (SwTriJob *)realloc(s_jobs, sizeof(SwTriJob) * nc);
        if (!nj) { sw3d_tri_raster(A, B, C, 1, 0); return; }
        s_jobs = nj; s_jobs_cap = nc;
    }
    s_jobs[s_jobs_n].v[0] = *A; s_jobs[s_jobs_n].v[1] = *B; s_jobs[s_jobs_n].v[2] = *C;
    s_jobs_n++;
    {
        float ax = A->p[0] / A->p[3], ay = A->p[1] / A->p[3], bx = B->p[0] / B->p[3], by = B->p[1] / B->p[3];
        float cx = C->p[0] / C->p[3], cy = C->p[1] / C->p[3];
        float ar = fabsf((bx - ax) * (cy - ay) - (by - ay) * (cx - ax)) * 0.5f;
        if (isfinite(ar)) s_jobs_area += ar < 400000.0f ? ar : 400000.0f;
    }
}

/* Raster threads: each takes every eighth-row band modulo the thread count,
 * so a pixel belongs to exactly one thread and sees the batch's triangles in
 * order. The game's own threads stay on CPU 0 (see twotowers_host.h). */
#define SW3D_MAX_RT 8
static unsigned s_rt_stat_batches, s_rt_stat_dispatch;
static long long s_rt_t_own, s_rt_t_wait;
static double s_rt_min_area = 500.0;
static int s_rt_n = -1;                 /* worker threads (not counting the caller) */
static volatile LONG s_rt_gen, s_rt_done;
static volatile LONG s_rt_sleeping[SW3D_MAX_RT];
static HANDLE s_rt_wake[SW3D_MAX_RT];
static DWORD_PTR s_rt_mask;
static void sw3d_run_jobs(int nth, int idx)
{
    uint32_t i;
    for (i = 0; i < s_jobs_n; i++)
        sw3d_tri_raster(&s_jobs[i].v[0], &s_jobs[i].v[1], &s_jobs[i].v[2], nth, idx);
}
static DWORD WINAPI sw3d_rt_thread(LPVOID arg)
{
    int idx = (int)(intptr_t)arg;
    LONG seen = 0;
    if (s_rt_mask) SetThreadAffinityMask(GetCurrentThread(), s_rt_mask);
    for (;;) {
        int spins = 0;
        while (s_rt_gen == seen) {
            if (++spins < 50000) { YieldProcessor(); continue; }
            InterlockedExchange(&s_rt_sleeping[idx], 1);
            if (s_rt_gen == seen) WaitForSingleObject(s_rt_wake[idx], 50);
            InterlockedExchange(&s_rt_sleeping[idx], 0);
            spins = 0;
        }
        seen = s_rt_gen;
        sw3d_run_jobs(s_rt_n + 1, idx + 1);
        InterlockedIncrement(&s_rt_done);
    }
    return 0;
}
static void sw3d_rt_init(void)
{
    DWORD_PTR pm = 0, sm = 0, others;
    int i, cpus = 0;
    const char *e = getenv("RECOMP_RASTER_THREADS");
    s_rt_n = 0;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm)) return;
    others = pm & ~(DWORD_PTR)1;
    s_rt_mask = others;
    for (i = 0; i < (int)(8 * sizeof(DWORD_PTR)); i++) if (others & ((DWORD_PTR)1 << i)) cpus++;
    s_rt_n = cpus < SW3D_MAX_RT ? cpus : SW3D_MAX_RT;
    if (s_rt_n > 3) s_rt_n = 3;
    if (e) { s_rt_n = atoi(e); if (s_rt_n < 0) s_rt_n = 0; if (s_rt_n > SW3D_MAX_RT) s_rt_n = SW3D_MAX_RT; }
    for (i = 0; i < s_rt_n; i++) {
        HANDLE h;
        s_rt_wake[i] = CreateEventA(NULL, FALSE, FALSE, NULL);
        h = CreateThread(NULL, 0, sw3d_rt_thread, (LPVOID)(intptr_t)i, 0, NULL);
        if (!h) { s_rt_n = i; break; }
        (void)h;
        SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL);
        CloseHandle(h);
    }
    if (getenv("RECOMP_RASTER_MIN")) s_rt_min_area = atof(getenv("RECOMP_RASTER_MIN"));
    fprintf(stderr, "  [GPU3D] %d raster thread(s) besides the caller\n", s_rt_n);
}
static void sw3d_flush_jobs(void)
{
    int i;
    if (!s_jobs_n) return;
    s_rt_stat_batches++;
    if (s_rt_n <= 0 || s_jobs_area < s_rt_min_area) {
        sw3d_run_jobs(1, 0);
    } else {
        s_rt_stat_dispatch++;
        s_rt_done = 0;
        MemoryBarrier();
        InterlockedIncrement(&s_rt_gen);
        for (i = 0; i < s_rt_n; i++)
            if (s_rt_sleeping[i]) SetEvent(s_rt_wake[i]);
        {
        LARGE_INTEGER t0, t1, t2;
        QueryPerformanceCounter(&t0);
        sw3d_run_jobs(s_rt_n + 1, 0);
        QueryPerformanceCounter(&t1);
        while (s_rt_done < s_rt_n) YieldProcessor();
        QueryPerformanceCounter(&t2);
        s_rt_t_own += t1.QuadPart - t0.QuadPart; s_rt_t_wait += t2.QuadPart - t1.QuadPart;
        }
        MemoryBarrier();
        s_3d.tris_out += s_jobs_n;
        s_gpu.tris_drawn += s_jobs_n;
        s_gpu.drawn_offset = s_gpu.color_offset;
    }
    s_jobs_n = 0;
    s_jobs_area = 0;
}

static void sw3d_lerp(SwVert *o, const SwVert *a, const SwVert *b, float t)
{
    int i;
    for (i = 0; i < 4; i++) o->p[i] = a->p[i] + (b->p[i] - a->p[i]) * t;
    for (i = 0; i < SW_NATTR; i++) o->a[i] = a->a[i] + (b->a[i] - a->a[i]) * t;
}

#define SW3D_NEAR_W 1e-5f

/* Clip against w > 0 (everything in front of the eye) and draw the fan. */
static void sw3d_clip_tri(const SwVert *a, const SwVert *b, const SwVert *c)
{
    SwVert in[3], out[8];
    int n = 0, i;

    s_3d.tris_in++;
    if (a->p[3] > SW3D_NEAR_W && b->p[3] > SW3D_NEAR_W && c->p[3] > SW3D_NEAR_W) {
        sw3d_tri(a, b, c);
        return;
    }
    if (a->p[3] <= SW3D_NEAR_W && b->p[3] <= SW3D_NEAR_W && c->p[3] <= SW3D_NEAR_W)
        return;
    s_3d.tris_clipped++;
    in[0] = *a; in[1] = *b; in[2] = *c;
    for (i = 0; i < 3; i++) {
        const SwVert *p = &in[i], *q = &in[(i + 1) % 3];
        int pin = p->p[3] > SW3D_NEAR_W, qin = q->p[3] > SW3D_NEAR_W;
        if (pin) out[n++] = *p;
        if (pin != qin) {
            float t = (SW3D_NEAR_W - p->p[3]) / (q->p[3] - p->p[3]);
            sw3d_lerp(&out[n++], p, q, t);
        }
    }
    for (i = 1; i + 1 < n; i++)
        sw3d_tri(&out[0], &out[i], &out[i + 1]);
}

/* Per-batch vertex cache: an index is transformed once. */
#define SW3D_CACHE 65536
static SwVert   *s_vcache;
static uint32_t *s_vtag;
static uint8_t  *s_vok;
static uint32_t  s_vgen = 1;

static const SwVert *sw3d_vertex(uint32_t index)
{
    uint32_t slot = index & (SW3D_CACHE - 1);
    if (!s_vcache) {
        s_vcache = (SwVert *)calloc(SW3D_CACHE, sizeof(SwVert));
        s_vtag = (uint32_t *)calloc(SW3D_CACHE, sizeof(uint32_t) * 2);
        s_vok = (uint8_t *)calloc(SW3D_CACHE, 1);
        if (!s_vcache || !s_vtag || !s_vok) return NULL;
    }
    if (s_vtag[slot * 2] != s_vgen || s_vtag[slot * 2 + 1] != index) {
        s_vtag[slot * 2] = s_vgen;
        s_vtag[slot * 2 + 1] = index;
        s_3d.verts++;
        s_vok[slot] = (uint8_t)sw3d_transform(index, &s_vcache[slot]);
        if (s_vok[slot] && s_vcache[slot].p[3] == 0.0f) s_vcache[slot].p[3] = 1e-30f;
    }
    return s_vok[slot] ? &s_vcache[slot] : NULL;
}

static void sw3d_emit(uint32_t i0, uint32_t i1, uint32_t i2)
{
    const SwVert *a, *b, *c;
    SwVert va, vb;
    if (!(a = sw3d_vertex(i0))) return;
    va = *a;
    if (!(b = sw3d_vertex(i1))) return;
    vb = *b;
    if (!(c = sw3d_vertex(i2))) return;
    sw3d_clip_tri(&va, &vb, c);
}

static void sw3d_diag(void)
{
    static int shown;
    int st;
    uint32_t pc, len = 0;
    const char *db = getenv("RECOMP_DIAG_BATCH");
    static int vpd = -1;
    if (vpd < 0) vpd = getenv("RECOMP_VP_DUMP") != NULL;
    if (!db && !vpd) return;
    for (pc = s_3d.start; pc < VP_SLOTS; pc++) { len++; if (VF(s_3d.prog[pc], 3, 0, 1)) break; }
    if (db) {
        char *e = (char *)db; int hit = 0;
        while (*e) { uint32_t v = (uint32_t)strtoul(e, &e, 0); if (v == s_3d.batches + 1) hit = 1; if (*e == ',') e++; else break; }
        if (!hit) return;
        shown = 1;
    } else {
    if (!getenv("RECOMP_VP_DUMP") || shown >= 60) return;
    if (s_3d.mode == 2 && len <= 3) return;   /* the 2D pass-through */
    if (shown >= 6 && (s_3d.batches % 3001) != 0) return;   /* then a sample now and then */
    }
    shown++;
    s_diag_px = 3;
    if (s_3d.mode == 2 && (shown < 4 || shown % 8 == 0)) {
        fprintf(stderr, "  [3DDIAG] program (%u instr):\n", len);
        for (pc = s_3d.start; pc < s_3d.start + len; pc++) {
            const uint32_t *t = s_3d.prog[pc];
            fprintf(stderr, "  [3DDIAG]  %3u mac%u ilu%u v%u c%u a(%u,%u%s) b(%u,%u) c(%u,%u) R%u m%X im%X -> %s%u om%X %s\n",
                    pc, VF(t,1,21,4), VF(t,1,25,3), VF(t,1,9,4), VF(t,1,13,8),
                    VF(t,2,26,2), VF(t,2,28,4), VF(t,1,8,1) ? "-" : "",
                    VF(t,2,11,2), VF(t,2,13,4), VF(t,3,28,2), (VF(t,2,0,2) << 2) | VF(t,3,30,2),
                    VF(t,3,20,4), VF(t,3,24,4), VF(t,3,16,4), VF(t,3,11,1) ? "o" : "c", VF(t,3,3,8),
                    VF(t,3,12,4), VF(t,3,2,1) ? "ilu" : "mac");
        }
    }
    fprintf(stderr, "  [3DDIAG] mode %u prim %u n %u blend %u %X/%X eq %X cmask %08X ztest %u zfunc %X zmask %u atest %u %X/%u cull %u %X/%X stencil %u\n",
            s_3d.mode, s_gpu.prim, s_gpu.idx_count, s_gpu.blend_enable, s_gpu.blend_sfactor, s_gpu.blend_dfactor,
            s_3d.blend_eq, s_3d.color_mask, s_3d.depth_test, s_3d.depth_func, s_3d.depth_mask,
            s_3d.alpha_test, s_3d.alpha_func, s_3d.alpha_ref, s_3d.cull_enable, s_3d.cull_face,
            s_3d.front_face, s_3d.stencil_test);
    fprintf(stderr, "  [3DDIAG]   comb ctl %08X shprog %08X fog %u/%X col %08X par %g %g  cw0 %08X cw1 %08X\n",
            s_3d.comb_ctl, s_3d.shader_prog, s_3d.fog_enable, s_3d.fog_mode, s_3d.fog_color, s_3d.fog_params[0], s_3d.fog_params[1],
            s_3d.spec_fog0, s_3d.spec_fog1);
    for (st = 0; st < (int)(s_3d.comb_ctl & 0xFF) && st < 8; st++)
        fprintf(stderr, "  [3DDIAG]   stage%d cICW %08X cOCW %08X aICW %08X aOCW %08X f0 %08X f1 %08X\n", st,
                s_3d.c_icw[st], s_3d.c_ocw[st], s_3d.a_icw[st], s_3d.a_ocw[st], s_3d.factor0[st], s_3d.factor1[st]);
    sw3d_setup_stages();
    for (st = 0; st < 4; st++)
        fprintf(stderr, "  [3DDIAG]   stage%d mode %u en %d norm %d %ux%u off %08X fmt %02X valid %d\n", st, s_stage[st].mode,
                s_stage[st].enabled, s_stage[st].normalized, s_stage[st].t.width, s_stage[st].t.height,
                s_stage[st].t.offset, s_stage[st].t.color, s_stage[st].t.valid);
    {
        uint32_t k;
        fprintf(stderr, "  [3DDIAG]   last tex writes:");
        for (k = 0; k < 32 && k < s_texlog_n; k++) {
            uint32_t i = (s_texlog_n - 1 - k) & 31;
            fprintf(stderr, " %04X=%08X", s_texlog[i][0], s_texlog[i][1]);
        }
        fprintf(stderr, "\n");
    }
    for (st = 0; st < 4; st++) {
        const uint32_t *r = &s_tex_reg[st * 0x10];
        fprintf(stderr, "  [3DDIAG]   tex%d off %08X fmt %08X addr %08X ctl0 %08X ctl1 %08X filt %08X rect %08X\n",
                st, r[0], r[1], r[2], r[3], r[4], r[5], r[7]);
    }
    {
        uint32_t a;
        for (a = 0; a < 16; a++)
            if (s_gpu.attr[a].size)
                fprintf(stderr, "  [3DDIAG]   v%u type %u size %u stride %u off %08X\n", a,
                        s_gpu.attr[a].type, s_gpu.attr[a].size, s_gpu.attr[a].stride, s_gpu.attr[a].offset);
    }
    {
        float in[16][4], out[VP_OUTS][4];
        uint32_t a, k;
        {
            uint32_t q;
            for (q = 0; q < s_gpu.idx_count && q < 8; q++) {
                SwVert vv;
                if (sw3d_transform(s_gpu.idx[q], &vv))
                    fprintf(stderr, "  [3DDIAG]   vtx %u: idx %u win %.1f %.1f z %.0f w %.3f\n", q, s_gpu.idx[q],
                            vv.p[0] / vv.p[3], vv.p[1] / vv.p[3], vv.p[2] / vv.p[3], vv.p[3]);
            }
        }
        for (a = 0; a < 16; a++) fetch_attr_any(a, s_gpu.idx[0], in[a]);
        for (a = 0; a < 16; a++)
            if (s_gpu.attr[a].size)
                fprintf(stderr, "  [3DDIAG]   in v%u = %g %g %g %g\n", a, in[a][0], in[a][1], in[a][2], in[a][3]);
        if (s_3d.mode == 2) {
            vp_run(in, out);
            for (k = 0; k < VP_OUTS; k++)
                if (k == 0 || k == 3 || k == 4 || k == 5 || (k >= 9))
                    fprintf(stderr, "  [3DDIAG]   o%u = %g %g %g %g\n", k, out[k][0], out[k][1], out[k][2], out[k][3]);
        }
    }
}

static void sw3d_blend_stats(void)
{
    static struct { uint32_t key, n; } t[64];
    static uint32_t total;
    uint32_t key, i;
    static int on = -1;
    if (on < 0) on = getenv("RECOMP_BLEND_STATS") != NULL;
    if (!on) return;
    key = (s_gpu.blend_enable ? 0x80000000u : 0) | ((s_gpu.blend_sfactor & 0xFFF) << 16)
        | ((s_gpu.blend_dfactor & 0xFFF) << 4) | ((s_3d.color_mask >> 24) & 1) << 3
        | (s_3d.stencil_test << 2) | (s_3d.alpha_test << 1) | (s_3d.color_mask & 1);
    for (i = 0; i < 64; i++)
        if (!t[i].n || t[i].key == key) { t[i].key = key; t[i].n++; break; }
    if (++total % 20000 == 0) {
        fprintf(stderr, "  [BLEND] blend sf/df amask st at rmask:");
        for (i = 0; i < 64 && t[i].n; i++)
            fprintf(stderr, " %u:%03X/%03X:%u%u%u%u x%u", t[i].key >> 31, (t[i].key >> 16) & 0xFFF, (t[i].key >> 4) & 0xFFF,
                    (t[i].key >> 3) & 1, (t[i].key >> 2) & 1, (t[i].key >> 1) & 1, t[i].key & 1, t[i].n);
        fprintf(stderr, "\n");
    }
}

static int s_su_always = -1;
static void sw3d_batch(void)
{
    uint32_t i, n = s_gpu.idx_count;
    PT_T0(pt_setup0);
    {
        extern volatile uint32_t g_pb_runs;
        static uint32_t runs;
        if (runs != g_pb_runs) { runs = g_pb_runs; s_chg |= CHG_STATE; s_grp |= GRP_RUN; }   /* (the CPU may have changed textures) */
        s_chg_n[!s_chg ? 0 : s_chg == CHG_CONST ? 1 : 2]++;
        s_last_chg = s_chg;
        s_chg = 0;
    }

    sw3d_blend_stats();

    sw3d_diag();
    s_3d.batches++;
    s_vgen++;
    if (!s_vgen) s_vgen = 1;
    if (s_vp_slow < 0) s_vp_slow = getenv("RECOMP_VP_SLOW") != NULL;
    if (s_su_always < 0) s_su_always = getenv("RECOMP_STAGES_ALWAYS") != NULL;
    if (s_3d.mode == 2 && !s_vp_slow) vp_decode();
    /* (1.9.5) the stages and combiners as decoded for the last draw, when no
     * texture, combiner or other register has changed since (the GPU path) */
    if (!gpu_on() || (s_grp_su & (GRP_TEX | GRP_COMB | GRP_OTHER)) || s_su_always) {
        s_grp_su = 0;
        sw3d_setup_stages();
        sw3d_tex_usage();
        if (!gpu_on()) sw3d_bind_texels();
        sw3d_comb_prepare();
        sw3d_comb_compile();
    }
    {
        int st, k;
        memset(s_attr_need, 0, sizeof s_attr_need);
        for (k = 0; k < 8; k++) s_attr_need[SA_D0 + k] = 1;    /* D0, D1 */
        if (s_3d.fog_enable) s_attr_need[SA_FOG] = 1;
        for (st = 0; st < 4; st++)
            if (s_tex_used[st] || (s_stage[st].mode && s_stage[st].mode != 1 && s_stage[st].mode != 2))
                for (k = 0; k < 4; k++) s_attr_need[SA_T0 + 4 * st + k] = 1;
    }
    if (s_stage[0].enabled) note_texture_use();

    if (gpu_on()) { PT_ADD(PT_SETUP, pt_setup0); PT_T0(pt_b0); gpu_batch(); PT_ADD(PT_BATCH, pt_b0); return; }
    s_surface_ok = surface_begin_batch((uint8_t *)xbox_GetMemoryOffset());
    if (!s_surface_ok) return;
    if ((s_3d.depth_test || s_3d.stencil_test)
        && (!s_zbuf || s_gpu.clip_x + s_gpu.clip_w > s_zbuf_w || s_gpu.clip_y + s_gpu.clip_h > s_zbuf_h))
        sw3d_zbuf_clear();   /* never cleared yet: use the title's clear value too */
    if ((s_3d.depth_test && s_3d.depth_mask) || (s_3d.stencil_test && s_3d.st_wmask)) {
        s_zbuf_zeta = s_zeta_offset; s_zbuf_zpitch = s_zeta_pitch; s_zbuf_dirty = 1;
    }
    if (s_rt_n < 0) sw3d_rt_init();
    s_rt_collect = s_rt_n > 0;
    s_jobs_n = 0; s_jobs_area = 0;

    switch (s_gpu.prim) {
    case NV_PRIM_TRIANGLES:
        for (i = 0; i + 2 < n; i += 3) sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2]);
        break;
    case NV_PRIM_TRIANGLE_STRIP:
        for (i = 0; i + 2 < n; i++) {
            if (i & 1) sw3d_emit(s_gpu.idx[i+1], s_gpu.idx[i], s_gpu.idx[i+2]);
            else       sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2]);
        }
        break;
    case NV_PRIM_TRIANGLE_FAN:
    case NV_PRIM_POLYGON:
        for (i = 1; i + 1 < n; i++) sw3d_emit(s_gpu.idx[0], s_gpu.idx[i], s_gpu.idx[i+1]);
        break;
    case NV_PRIM_QUADS:
        for (i = 0; i + 3 < n; i += 4) {
            sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2]);
            sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+2], s_gpu.idx[i+3]);
        }
        break;
    case NV_PRIM_QUAD_STRIP:
        for (i = 0; i + 3 < n; i += 2) {
            sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+3]);
            sw3d_emit(s_gpu.idx[i], s_gpu.idx[i+3], s_gpu.idx[i+2]);
        }
        break;
    default:
        break;
    }
    s_rt_collect = 0;
    sw3d_flush_jobs();
    {
        static int bl = -1;
        if (bl < 0) bl = getenv("RECOMP_BATCHLOG") != NULL;
        if (bl) {
            int k, plen = 0;
            for (k = 0; k < VP_SLOTS; k++) { plen++; if (s_3d.prog[s_3d.start + k < VP_SLOTS ? s_3d.start + k : 0][3] & 1) break; }
            fprintf(stderr, "B %u prim %u n %u px %llu avg %.3f %.3f %.3f %.3f | md %u prog@%u len %d bl %u %X/%X eq %X cm %08X z %u/%X/%u st %u at %u %X/%X | sp %08X ctl %08X fc %08X %08X",
                    s_3d.batches, s_gpu.prim, n, (unsigned long long)s_bl_px,
                    s_bl_px ? s_bl_sum[0] / s_bl_px : 0, s_bl_px ? s_bl_sum[1] / s_bl_px : 0,
                    s_bl_px ? s_bl_sum[2] / s_bl_px : 0, s_bl_px ? s_bl_sum[3] / s_bl_px : 0,
                    s_3d.mode, s_3d.start, plen, s_gpu.blend_enable, s_gpu.blend_sfactor, s_gpu.blend_dfactor,
                    s_3d.blend_eq, s_3d.color_mask, s_3d.depth_test, s_3d.depth_func, s_3d.depth_mask,
                    s_3d.stencil_test, s_3d.alpha_test, s_3d.alpha_func, s_3d.alpha_ref,
                    s_3d.shader_prog, s_3d.comb_ctl, s_3d.spec_fog0, s_3d.spec_fog1);
            for (k = 0; k < 4; k++)
                if (s_stage[k].enabled) fprintf(stderr, " t%d %08X %ux%u f%02X", k, s_stage[k].t.offset, s_stage[k].t.width, s_stage[k].t.height, s_stage[k].t.color);
            fprintf(stderr, "\n");
        }
        s_bl_px = 0; s_bl_sum[0] = s_bl_sum[1] = s_bl_sum[2] = s_bl_sum[3] = 0;
    }
    if ((s_3d.batches % 2000) == 0)
        fprintf(stderr, "  [GPU3D] %u batches, %u verts, tris in %u out %u culled %u clipped %u, %llu px\n",
                s_3d.batches, s_3d.verts, s_3d.tris_in, s_3d.tris_out, s_3d.tris_culled,
                s_3d.tris_clipped, (unsigned long long)s_3d.pixels);
}

static void sw3d_dump_program(void) { }


/* The title samples its depth buffer as a texture (The Two Towers: a
 * 640x480 A8R8G8B8 "image" at the zeta offset, for a depth-based post pass).
 * Depth lives in s_zbuf here, not in guest memory, so write it out as Z24S8
 * when a stage is about to read the zeta surface. */
static void sw3d_zeta_write(void);
static void sw3d_zeta_sync(void)
{
    uint32_t zbase, st;
    int hit = 0;
    if (!s_zbuf || !s_zbuf_dirty || !s_zbuf_zeta) return;
    zbase = dma_resolve(s_zbuf_zeta);
    for (st = 0; st < 4; st++) {
        const uint32_t *r = &s_tex_reg[st * 0x10];
        if (((r[3] >> 30) & 1) && r[0] && dma_resolve(r[0]) == zbase) hit = 1;
    }
    if (hit) sw3d_zeta_write();
}
static void sw3d_zeta_sync_base(uint32_t base)
{
    if (s_zbuf && s_zbuf_dirty && s_zbuf_zeta && dma_resolve(s_zbuf_zeta) == base) sw3d_zeta_write();
}
static void sw3d_zeta_write(void)
{
    uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
    uint32_t zbase = dma_resolve(s_zbuf_zeta), zpitch, x, y;
    zpitch = s_zbuf_zpitch ? s_zbuf_zpitch : s_zbuf_w * 4;
    if (surface_write_refused(zbase, zpitch * s_zbuf_h, "zeta sync")) return;
    for (y = 0; y < s_zbuf_h; y++) {
        uint32_t *row = (uint32_t *)(mem + zbase + (size_t)y * zpitch);
        for (x = 0; x < s_zbuf_w && x * 4 < zpitch; x++) {
            float z = s_zbuf[(size_t)y * s_zbuf_w + x];
            uint32_t zi = z <= 0.0f ? 0u : (z >= 16777215.0f ? 0xFFFFFFu : (uint32_t)z);
            row[x] = (zi << 8) | s_sbuf[(size_t)y * s_zbuf_w + x];
        }
    }
    gpu_note_write(zbase, zpitch * s_zbuf_h);
    s_zbuf_dirty = 0;
}

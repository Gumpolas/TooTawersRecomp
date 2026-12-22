/**
 * Execute the parts of the title's pushbuffer that produce visible pixels.
 *
 * The title builds NV2A commands in guest RAM and advances DMA_PUT; without
 * something consuming them the framebuffer stays whatever it was, which is how
 * a fully booted title renders a black screen. This walks the same command
 * stream nv2a_pb_scan.c surveys and carries out the subset that decides what is
 * on screen: which surface is being drawn into, and clearing it.
 *
 * It also rasterises geometry, but only the part that can be drawn honestly:
 * batches whose attribute 0 is already in screen space, flat-shaded, straight
 * into the same guest framebuffer the clear writes. Titles draw their UI, HUD
 * and 2D overlays that way, so it is the first geometry to appear. Batches that
 * need a vertex program executed are counted and skipped rather than drawn
 * somewhere wrong -- see raster_batch(). Texturing, depth and vertex programs
 * are still a renderer, not a command decoder; the upgrade path is the D3D11
 * translator in src/nv2a/nv2a_pgraph_d3d11.c.
 *
 * Everything this does not handle is counted and ranked by
 * nv2a_pb_exec_report(), so what remains is a list rather than a guess.
 *
 * Enabled with RECOMP_PB_EXEC. RECOMP_RASTER_TEST draws one known triangle
 * after every clear, which separates "the pixel path is broken" from "the title
 * has not given us any vertices". RECOMP_FB_DUMP=<prefix> writes the surface to
 * <prefix>NNN.bmp, so the result can be looked at without a display.
 */
#include <math.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "kernel.h"   /* XBOX_CONTIG_BASE / XBOX_CONTIG_SIZE */
#include "xbox_memory_layout.h"   /* xbox_Nv2aFrameCounterFlip */
/* The swizzle decoder the D3D8 layer already uses -- one implementation of
 * Morton order, not a second one that can disagree with it. */
#include "../d3d/d3d8_swizzle.h"
extern const char *recomp_cgetenv(const char *name);
#define getenv(n) recomp_cgetenv(n)
extern int xbox_bridge_handles_used(void); extern uint32_t xbox_ContiguousAllocatedBytes(void); extern uint32_t xbox_ContiguousFreeBytes(void);
static int gpu_on(void);

extern ptrdiff_t xbox_GetMemoryOffset(void);
extern void xbox_FramebufferWindowSet(uint32_t fb_va, uint32_t pitch);
extern void xbox_FramebufferWindowStart(void);
extern uint32_t g_xbox_image_lo, g_xbox_image_hi;

/* Would writing this surface land on the title's own image?
 *
 * NV097_SET_SURFACE_COLOR_OFFSET is an offset within the colour DMA object,
 * not a guest virtual address, and this executor has always used it as one.
 * That is harmless while the two happen to agree and catastrophic when they do
 * not: the Xbox Dashboard names surface 0x00088000 at 1280x960x4, so clearing
 * it wrote 4.9 MB of opaque black from 0x00088000 to 0x00538000 -- straight
 * over its own code, its D3D context at 0x000BBFC0 and the register-block
 * pointer at 0x000BE2C4. The symptom was a title that submitted one perfect
 * frame and then spun forever in a pushbuffer-full loop, three layers away,
 * with every D3D global reading 0xFF000000: the clear colour.
 *
 * So refuse, and say so. Getting the address right needs the DMA object base
 * this ignores (NV097_SET_CONTEXT_DMA_COLOR); until that exists, writing
 * nothing is strictly better than writing over the guest, and a title that
 * cannot draw is easier to debug than one that has been overwritten.
 */
static int surface_hits_image(uint32_t base, uint32_t bytes)
{
    if (!g_xbox_image_hi || !bytes)
        return 0;
    return base < g_xbox_image_hi && base + bytes > g_xbox_image_lo;
}

/* Where a DMA-object offset actually lives.
 *
 * NV097_SET_SURFACE_COLOR_OFFSET is an offset inside the colour DMA object,
 * and for a framebuffer that object covers physical memory -- so the offset
 * is a physical address, not a guest VA. Those are the same number in this
 * runtime, which is why treating it as a VA works until it does not: on
 * hardware the image is mapped at VA 0x00010000 from arbitrary physical
 * pages, so a framebuffer at physical 0x84000 does not overlap it. Here it
 * would.
 *
 * The title tells us which it is by where it allocated. Half-Life 2's
 * framebuffer comes from MmAllocateContiguousMemory, which this runtime
 * serves from the window at XBOX_CONTIG_BASE, so physical P is visible at
 * XBOX_CONTIG_BASE + P -- clear of the image, and the same bytes the title's
 * own writes and the framebuffer window reach.
 *
 * So: use the offset as a VA when that is credible, and fall back to the
 * physical mirror exactly when it is not. Titles whose surfaces already sit
 * in ordinary RAM (Wreckless renders to the tiled alias of physical
 * 0x01954000) keep the first path and are unaffected.
 */
static uint32_t dma_resolve(uint32_t offset)
{
    extern uint32_t xbox_ContiguousAllocatedBytes(void);

    /* Did this runtime hand the offset out as contiguous memory? Then the
     * bytes live in the window, and that is not a guess: the arena is a bump
     * allocator from XBOX_CONTIG_BASE, so everything below its high-water
     * mark is memory some MmAllocateContiguousMemory call returned. The
     * title's own writes go through the window, so the executor's must too.
     *
     * Checking this BEFORE the image test is the whole point. The image test
     * only catches an offset that would land on the title's code, and whether
     * it does is an accident of where the image happens to end: Half-Life 2's
     * colour surface is physical 0x00A6C000, which clears the image by 700 KB.
     * So it looked like an ordinary VA, and the executor cleared 1.2 MB of
     * black straight through the guest heap -- which faulted the title three
     * frames later on a pointer that had been overwritten, while the real
     * framebuffer at 0x80A6C000 stayed untouched and the screen stayed black. */
    if (offset < xbox_ContiguousAllocatedBytes())
        return XBOX_CONTIG_BASE + offset;
    {   extern uint32_t xbox_ContiguousHighInUse(void);   /* (2.0.3) the memory above the window, as far as
         * it is in use: physical 64 MB and up lives at 0x80000000 + P, not in the RAM mirror the same number names */
        uint32_t hu = xbox_ContiguousHighInUse();
        if (hu && offset >= XBOX_CONTIG_SIZE && offset - XBOX_CONTIG_SIZE < hu)
            return XBOX_CONTIG_BASE + offset; }
    if (!surface_hits_image(offset, 1))
        return offset;
    if ((uint64_t)offset < XBOX_CONTIG_SIZE)
        return XBOX_CONTIG_BASE + offset;
    return offset;                         /* nothing better to offer */
}

static int surface_write_refused(uint32_t base, uint32_t bytes, const char *what)
{
    static int said;

    if (!surface_hits_image(base, bytes))
        return 0;
    if (!said) {
        said = 1;
        fprintf(stderr,
                "  [GPU] REFUSING to %s surface 0x%08X..0x%08X: that overlaps "
                "the loaded image (0x%08X..0x%08X).\n"
                "  [GPU]   SET_SURFACE_COLOR_OFFSET is a DMA-object offset, not "
                "a guest VA, and this executor treats it as one. Writing here "
                "would destroy the title's own code and globals.\n",
                what, base, base + bytes, g_xbox_image_lo, g_xbox_image_hi);
        fflush(stderr);
    }
    return 1;
}

/* NV097 methods this executor acts on. */
/* Blending. The pair this title programs, read from its own pushbuffer
 * rather than guessed: BLEND_ENABLE written 1168 times and left on,
 * SFACTOR 0x0302 (SRC_ALPHA) and DFACTOR 0x0303 (ONE_MINUS_SRC_ALPHA).
 * ALPHA_TEST_ENABLE is written 390 times and left at zero, so this is
 * blending and not an alpha test. */
#define NV097_SET_BLEND_ENABLE            0x0304
#define NV097_SET_BLEND_FUNC_SFACTOR      0x0344
#define NV097_SET_BLEND_FUNC_DFACTOR      0x0348
#define NV_BLEND_SRC_ALPHA                0x0302
#define NV_BLEND_ONE_MINUS_SRC_ALPHA      0x0303

#define NV097_SET_SURFACE_CLIP_HORIZONTAL 0x0200
#define NV097_SET_SURFACE_CLIP_VERTICAL   0x0204
#define NV097_SET_SURFACE_FORMAT          0x0208
#define NV097_SET_SURFACE_PITCH           0x020C
#define NV097_SET_SURFACE_COLOR_OFFSET    0x0210
#define NV097_SET_COLOR_CLEAR_VALUE       0x1D90
#define NV097_CLEAR_SURFACE               0x1D94
#define NV097_SET_VERTEX_DATA_ARRAY_OFFSET 0x1720   /* +i*4, 16 attributes */
#define NV097_SET_VERTEX_DATA_ARRAY_FORMAT 0x1760   /* +i*4 */
#define NV097_SET_BEGIN_END               0x17FC
#define NV097_SET_TEXTURE_OFFSET          0x1B00   /* +i*0x40 */
#define NV097_SET_TEXTURE_FORMAT          0x1B04
#define NV097_SET_TEXTURE_ADDRESS         0x1B08
#define NV097_SET_TEXTURE_CONTROL1        0x1B10
#define NV097_SET_TEXTURE_IMAGE_RECT      0x1B1C
/* The buffer flip. A title double-buffers by telling the GPU which buffer
 * the CRTC reads and which it draws into, advancing the write index and
 * then stalling until the flip has happened. Ignoring these means the
 * stall never clears: Half-Life 2's loader submits its initialisation,
 * asks for a flip, and waits for it in a loop that makes no kernel calls
 * and burns no dispatch, which reads as a hang with no cause.
 *
 * ponytail: the flip completes the moment it is asked for, because there is
 * no scanout to be in the middle of. That makes every frame land instantly
 * and a title that paces itself on the flip runs as fast as it can draw.
 * Pacing wants the vblank clock in the kernel, not a sleep in here. */
#define NV097_SET_FLIP_READ               0x0120
#define NV097_SET_FLIP_WRITE              0x0124
#define NV097_SET_FLIP_MODULO             0x0128
#define NV097_FLIP_INCREMENT_WRITE        0x012C
#define NV097_FLIP_STALL                  0x0130
#define NV097_ARRAY_ELEMENT16             0x1800
/* Draw a run of vertices straight out of the arrays, with no index list:
 * bits 0..23 are the first vertex, bits 24..31 the count minus one. It may
 * appear several times inside one BEGIN_END to draw a longer run. */
#define NV097_DRAW_ARRAYS                 0x1810
#define NV097_INLINE_ARRAY                0x1818
static void frame_limit(void);   /* (1.9.4: the frame-rate limit at present, below) */
/* Immediate-mode vertices. SET_VERTEX3F/4F carry the position, and writing
 * its last component completes a vertex using whatever the SET_VERTEX_DATA*
 * registers currently hold for the other attributes. This is how Half-Life
 * 2's Xbox loader and the game's own 2D drawing submit every quad -- neither
 * uses INLINE_ARRAY -- so without these the executor saw SET_BEGIN_END pairs
 * with nothing attached and reported `draws 0` while a million and a half
 * textured quads a minute went past it. */
#define NV097_SET_VERTEX3F                0x1500   /* +0..0x08, 3 floats */
#define NV097_SET_VERTEX4F                0x1518   /* +0..0x0C, 4 floats */
#define NV097_SET_VERTEX_DATA2F_M         0x1880   /* + attr*8,  2 floats */
#define NV097_SET_VERTEX_DATA4F_M         0x1A00   /* + attr*16, 4 floats */
#define NV097_SET_VERTEX_DATA4UB          0x1940   /* + attr*4,  D3DCOLOR */

/* One immediate vertex, as this file packs it for the shared draw path:
 * position float4, diffuse D3DCOLOR, texcoord0 float2. */
#define IMM_VERTEX_DWORDS 7

#define NV097_CLEAR_COLOR_MASK            0xF0   /* R,G,B,A bits */

/* One vertex attribute stream, as the title describes it. Attribute 0 is
 * position; the rest are colours, texture coordinates and so on. */
typedef struct {
    uint32_t offset;      /* guest address of element 0 */
    uint32_t type;        /* NV097 data type nibble */
    uint32_t size;        /* components per element */
    uint32_t stride;      /* bytes between elements */
} VertexAttr;

#define NV_VERTEX_ATTRS 16
#define NV_MAX_INDICES  262144
#define NV_MAX_INLINE   262144          /* dwords of INLINE_ARRAY per batch. (2.0.2) Was 4096: the character shadow volumes (the game's DrawVerticesUP of each side quad and cap, up to 17000 dwords for a troll) lost what came past it -- triangles missing from the volume, the holes and shards in the shadows that flickered as they moved (a playtest) */

/* Texture stage 0, decoded from what the title programmed.
 *
 * Only stage 0: it is the only one the dashboard configures, and a stage
 * nothing writes to is a stage nothing can be sampled from. The rest arrive
 * as unhandled methods and are counted as such, which is how the next title
 * that needs them will say so. */
typedef struct {
    uint32_t offset;                    /* guest address of texel (0,0)  */
    uint32_t width, height;             /* from IMAGE_RECT               */
    uint32_t pitch;                     /* bytes per row, from CONTROL1  */
    uint32_t color;                     /* NV097 colour-format code      */
    uint32_t addr_u, addr_v;            /* wrap mode per axis            */
    int      valid;
} Texture;

static struct {
    VertexAttr attr[NV_VERTEX_ATTRS];
    uint32_t   prim;                    /* SET_BEGIN_END parameter, 0 = ended */
    uint32_t   idx[NV_MAX_INDICES];
    uint32_t   idx_count;
    /* INLINE_ARRAY payload: vertices written straight into the pushbuffer
     * instead of into a buffer the title points at. Same vertex format, a
     * different place to read them from. */
    uint32_t   inline_buf[NV_MAX_INLINE];
    uint32_t   inline_count;
    /* Current values of the immediate-mode attributes, and how many complete
     * vertices they have produced in this batch. */
    float      imm_pos[4];
    uint32_t   imm_diffuse;
    float      imm_tex[2];
    uint32_t   imm_count;
    int        inline_active;
    uint32_t   draws, verts, nonzero_draws;
    float      min_x, max_x, min_y, max_y;
    uint32_t color_offset, color_base, pitch, format;
    /* The surface the last batch actually drew into. A double-buffered title
     * has already pointed color_offset at the next buffer and cleared it by
     * the time the flip arrives, so dumping the current one dumps the frame
     * that has not been drawn yet -- which is how a correctly rendered
     * sequence came out as 12 black BMPs. */
    uint32_t drawn_offset;
    uint64_t pixels;
    uint32_t pixel_max;   /* brightest value any pixel write carried */
    uint32_t clip_x, clip_w, clip_y, clip_h;
    uint32_t clear_color;
    uint32_t clears, unhandled_total;
    uint32_t flip_read, flip_write, flip_modulo, flips;
    uint32_t tris_drawn, tris_skipped_offscreen, batches_untransformed;
    /* Why a batch came out flat. "Untextured" has two causes that look
     * identical on screen and want opposite fixes: the batch carried no
     * texture coordinates, or it did and the stage was not usable. */
    uint32_t batches_textured, batches_no_uv, batches_no_tex;
    uint32_t blend_enable, blend_sfactor, blend_dfactor;
    Texture  tex;
} s_gpu;

/* (split screen, The128ReBits) one view's rectangle on the 640x480-sized frame. The title (split_probe.inc) writes
 * it into its own pushbuffer as SET_WINDOW_CLIP_HORIZONTAL[7] (x | w << 16) then SET_WINDOW_CLIP_VERTICAL[7]
 * (y | h << 16), slots its D3D never uses, so it arrives in order with the draws; w or h 0 = the whole frame again.
 * While it is on, the 3D draws go to that rectangle (the D3D11 viewport) and nowhere else (the scissor): each view
 * is drawn as a whole frame of its own shape and lands in its part of the screen. RECOMP_NOSPLITVP=1: ignored. */
static uint32_t s_split_vp[4], s_split_hx;
static int s_split_vp_on;

/* Unhandled methods, ranked. The interesting output is not that something was
 * skipped but which things dominate, because that is the order to implement
 * them in. */
#define PB_EXEC_MAX_UNHANDLED 2048
typedef struct { uint32_t method, count, last_param; } PbUnhandled;
static PbUnhandled s_unhandled[PB_EXEC_MAX_UNHANDLED];
static int s_unhandled_count;

/* Every texture-stage register, as the title last set it.
 * Texturing is not implemented yet; knowing which formats and sizes a title
 * actually programs is what decides which ones are worth implementing. */
#define NV_TEX_FIRST 0x1B00
#define NV_TEX_LAST  0x1BFC
static uint32_t s_tex_reg[(NV_TEX_LAST - NV_TEX_FIRST) / 4 + 1];
static uint8_t  s_tex_set[(NV_TEX_LAST - NV_TEX_FIRST) / 4 + 1];

/* Formats whose dimensions come from the format word and whose coordinates
 * arrive normalised, rather than from a pitch and SET_TEXTURE_IMAGE_RECT with
 * coordinates in texels. Swizzled and block-compressed are both in this group,
 * and every place that used to test only for swizzled needs the pair. */
static int tex_size_from_format(uint32_t fmt)
{
    return d3d8_format_is_swizzled(fmt) || d3d8_format_dxt_block_bytes(fmt);
}

static uint32_t s_texlog[32][2];
static uint32_t s_texlog_n;

static void record_tex_reg(uint32_t method, uint32_t param)
{
    s_texlog[s_texlog_n & 31][0] = method;
    s_texlog[s_texlog_n & 31][1] = param;
    s_texlog_n++;
    s_tex_reg[(method - NV_TEX_FIRST) / 4] = param;
    s_tex_set[(method - NV_TEX_FIRST) / 4] = 1;
    /* A pitch is a linear texture's property. A swizzled one has no rows and
     * so no pitch, and requiring one here refused every swizzled texture --
     * which is nearly all of them, since swizzled is the Xbox default. That
     * left the title's own textures unsampled and every textured quad drawn in
     * flat vertex colour. */
    s_gpu.tex.valid = s_gpu.tex.offset && s_gpu.tex.width && s_gpu.tex.height
                   && (tex_size_from_format(s_gpu.tex.color)
                       || s_gpu.tex.pitch);
}

/* Every distinct texture a batch was drawn with, and how many batches used it.
 *
 * The per-draw verbose print shows the first few draws of the first frame,
 * which is enough to see that texturing works at all and not enough to answer
 * "is a font page ever bound". This is the same shape as the unhandled-method
 * table below it: a small set, ranked, printed with the rest of the report. */
#define PB_EXEC_MAX_TEXTURES 64
typedef struct {
    uint32_t offset, color, width, height, batches;
} PbTexUse;
static PbTexUse s_tex_use[PB_EXEC_MAX_TEXTURES];
static int s_tex_use_count;

/* Defined below, next to the sampler it goes through. */
static void dump_texture_bmp(uint32_t seq);

/* Repeat dumps are numbered from well past the first-use sequence, so a
 * listing sorts them after the textures they came from and no first-use file
 * is ever overwritten by one. */
#define TEX_DUMP_SEQ_BASE 1000u
#define TEX_DUMP_SEQ_MAX  40u

static void note_texture_use(void)
{
    int i;

    if (!s_gpu.tex.valid)
        return;
    for (i = 0; i < s_tex_use_count; i++) {
        if (s_tex_use[i].offset == s_gpu.tex.offset
         && s_tex_use[i].color  == s_gpu.tex.color) {
            s_tex_use[i].batches++;
            /* Dump a surface that is redrawn, every Nth time it is bound.
             *
             * First use alone cannot tell a decode error that is wrong in
             * every frame from one that accumulates across them. A block
             * transform that is wrong is wrong on its own, in the keyframe
             * as much as anywhere; motion compensation that is wrong starts
             * from a clean keyframe and smears further with each predicted
             * frame after it. In a single frame the two look identical, and
             * in a sequence they look nothing alike -- so the sequence is
             * what has to be captured.
             *
             * It belongs on this side of the return: a video surface keeps
             * one address for the whole film, so after the first frame it is
             * only ever found here, and the first-use dump below never fires
             * for it again. RECOMP_TEX_DUMP_EVERY=<n> sets the interval, and
             * RECOMP_TEX_DUMP still names the files. */
            {
                static int every = -1;
                static unsigned binds, seq;
                if (every < 0) {
                    const char *e = getenv("RECOMP_TEX_DUMP_EVERY");
                    every = e ? atoi(e) : 0;
                }
                if (every > 0 && ++binds % (unsigned)every == 0
                    && seq < TEX_DUMP_SEQ_MAX)
                    dump_texture_bmp(TEX_DUMP_SEQ_BASE + seq++);
            }
            return;
        }
    }
    if (s_tex_use_count < PB_EXEC_MAX_TEXTURES) {
        s_tex_use[s_tex_use_count].offset  = s_gpu.tex.offset;
        s_tex_use[s_tex_use_count].color   = s_gpu.tex.color;
        s_tex_use[s_tex_use_count].width   = s_gpu.tex.width;
        s_tex_use[s_tex_use_count].height  = s_gpu.tex.height;
        s_tex_use[s_tex_use_count].batches = 1;
        s_tex_use_count++;
        dump_texture_bmp((uint32_t)s_tex_use_count - 1);
    }
}

static void note_unhandled(uint32_t method, uint32_t param)
{
    /* (1.9.3) Found through a hash of the method (a linear scan of up to
     * 2048 entries ran for every unhandled method, every draw). */
    static uint16_t idx[4096];   /* entry + 1; 0 = empty */
    uint32_t h = (method * 2654435761u) >> 20, n;

    s_gpu.unhandled_total++;
    for (n = 0; n < 4096; n++, h = (h + 1) & 4095u) {
        uint16_t e = idx[h];
        if (!e) break;
        if (e <= s_unhandled_count && s_unhandled[e - 1].method == method) {
            s_unhandled[e - 1].count++;
            s_unhandled[e - 1].last_param = param;
            return;
        }
    }
    if (s_unhandled_count < PB_EXEC_MAX_UNHANDLED) {
        s_unhandled[s_unhandled_count].method = method;
        s_unhandled[s_unhandled_count].count = 1;
        s_unhandled[s_unhandled_count].last_param = param;
        s_unhandled_count++;
        if (n < 4096) idx[h] = (uint16_t)s_unhandled_count;
    }
}

/* (split screen PD0, The128ReBits) RECOMP_VTX_DIAG: where the vertex arrays point (1 MB regions), how far the
 * render thread is behind the game's GET, and any vertex read outside guest RAM -- logged and refused instead of
 * crashing. Diagnosis only. */
static int s_vtx_diag = -1;
static uint32_t s_vd_reg[64][2]; static unsigned s_vd_bad;
static void vtx_diag_note(uint32_t off)
{
    static DWORD t; int i;
    extern uint32_t nv2a_pb_get(void); extern long xbox_pb_ring_fill(void);
    for (i = 0; i < 64 && s_vd_reg[i][1] && s_vd_reg[i][0] != (off >> 20); i++) ;
    if (i < 64) { s_vd_reg[i][0] = off >> 20; s_vd_reg[i][1]++; }
    if (GetTickCount() - t >= 2000) {
        char b[700]; int k = 0;
        t = GetTickCount();
        for (i = 0; i < 64 && s_vd_reg[i][1]; i++) {
            if (k < 640) k += snprintf(b + k, sizeof b - k, " %03XMB:%u", s_vd_reg[i][0], s_vd_reg[i][1]);
            s_vd_reg[i][0] = s_vd_reg[i][1] = 0;
        }
        fprintf(stderr, "  [VTXDIAG] game GET %08X, ring %ld entries behind, bad reads %u; array offsets by 1 MB:%s\n",
                nv2a_pb_get(), xbox_pb_ring_fill(), s_vd_bad, b);
    }
}
static int vtx_diag_bad(const VertexAttr *a, uint32_t index)
{
    uint64_t at = (uint64_t)a->offset + (uint64_t)index * a->stride;
    int ok = (at >= 0x10000u && at + 16 <= XBOX_CONTIG_SIZE) || (at >= XBOX_CONTIG_BASE && at + 16 <= (uint64_t)XBOX_CONTIG_BASE + XBOX_CONTIG_SIZE);
    if (ok) return 0;
    if (s_vd_bad++ < 40)
        fprintf(stderr, "  [VTXDIAG] bad vertex read: attr %d offset %08X index %u stride %u type %u size %u -> %08llX; prim %u, %u indices\n",
                (int)(a - s_gpu.attr), a->offset, index, a->stride, a->type, a->size, (unsigned long long)at, s_gpu.prim, s_gpu.idx_count);
    return 1;
}

/* Read attribute `a` of vertex `index` as floats. Only the float and the
 * normalised-byte types appear in practice; anything else returns 0 so a
 * caller sees a degenerate vertex rather than reading past the array. */
static int fetch_attr(const VertexAttr *a, uint32_t index, float out[4])
{
    static const uint8_t *s_mem_base;
    const uint8_t *mem = s_mem_base ? s_mem_base : (s_mem_base = (const uint8_t *)xbox_GetMemoryOffset());
    const uint8_t *p;
    uint32_t i;

    out[0] = out[1] = out[2] = 0.0f;
    out[3] = 1.0f;
    if (!a->size || !a->stride)
        return 0;
    if (s_gpu.inline_active) {
        /* The batch arrived as INLINE_ARRAY, so `offset` is a byte offset into
         * the buffered payload rather than a guest address -- and 0 is a legal
         * one there, which is why the offset test is on the other side of this
         * branch. */
        size_t at = (size_t)a->offset + (size_t)index * a->stride;
        if (at + 4 > (size_t)s_gpu.inline_count * 4)
            return 0;
        p = (const uint8_t *)s_gpu.inline_buf + at;
    } else {
        if (!a->offset)
            return 0;
        if (s_vtx_diag > 0 && vtx_diag_bad(a, index))
            return 0;
        p = mem + a->offset + (size_t)index * a->stride;
    }

    switch (a->type) {
    case 0:                                  /* D3DCOLOR */
        /* A DWORD 0xAARRGGBB, so little-endian bytes are B,G,R,A -- not the
         * component order of every other format here. Returned as R,G,B,A so
         * callers need not know which format the title chose. */
        out[0] = (float)p[2] / 255.0f;
        out[1] = (float)p[1] / 255.0f;
        out[2] = (float)p[0] / 255.0f;
        out[3] = (float)p[3] / 255.0f;
        return 1;
    case 2:                                  /* float */
        for (i = 0; i < a->size && i < 4; i++)
            out[i] = ((const float *)p)[i];
        return 1;
    case 4:                                  /* unsigned byte, normalised */
        for (i = 0; i < a->size && i < 4; i++)
            out[i] = (float)p[i] / 255.0f;
        return 1;
    case 1:                                  /* signed short, normalised */
        for (i = 0; i < a->size && i < 4; i++)
            out[i] = (float)((const int16_t *)p)[i] / 32767.0f;
        return 1;
    case 5:                                  /* signed short (S32K) */
        for (i = 0; i < a->size && i < 4; i++)
            out[i] = (float)((const int16_t *)p)[i];
        return 1;
    case 6: {                                /* CMP: packed 11:11:10 signed normalised */
        uint32_t v = *(const uint32_t *)p;
        int32_t x = (int32_t)(v << 21) >> 21, y = (int32_t)(v << 10) >> 21, z = (int32_t)v >> 22;
        out[0] = (float)x / 1023.0f; out[1] = (float)y / 1023.0f; out[2] = (float)z / 511.0f;
        return 1;
    }
    default:
        return 0;
    }
}

static uint32_t surface_bpp(void)
{
    /* The pitch and the clip width together give the pixel size, which is more
     * reliable than decoding the format field: the format's colour code is
     * only meaningful alongside a type the title also sets, while the pitch is
     * always exactly how many bytes a row occupies. */
    if (!s_gpu.clip_w)
        return 0;
    return s_gpu.pitch / s_gpu.clip_w;
}


/* Write the current surface out as a 24-bit BMP.
 *
 * A framebuffer window needs someone watching it. A file does not, which makes
 * this the only way to check what a title actually rendered on a machine you
 * are not sitting at -- and the only way to put a picture in a bug report.
 *
 * ponytail: bottom-up 24bpp BMP, no palette, no compression. That is the one
 * format every viewer reads and it is 30 lines; PNG would need a dependency.
 */
static void dump_surface_bmp(void)
{
    const char *prefix = getenv("RECOMP_FB_DUMP");
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    uint32_t bpp = surface_bpp();
    static int seq;
    char path[512];
    uint32_t w = s_gpu.clip_w, h = s_gpu.clip_h, y, x;
    uint32_t row_bytes, pad, filesz;
    uint8_t hdr[54];
    FILE *f;

    if (!prefix || !w || !h || (bpp != 2 && bpp != 4) || !s_gpu.color_offset)
        return;

    row_bytes = w * 3;
    pad = (4 - (row_bytes & 3)) & 3;
    filesz = 54 + (row_bytes + pad) * h;

    snprintf(path, sizeof path, "%s%03d.bmp", prefix, seq++);
    f = fopen(path, "wb");
    if (!f)
        return;

    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &filesz, 4);
    hdr[10] = 54;
    hdr[14] = 40;
    memcpy(hdr + 18, &w, 4);
    memcpy(hdr + 22, &h, 4);
    hdr[26] = 1;
    hdr[28] = 24;
    fwrite(hdr, 1, sizeof hdr, f);

    /* BMP rows run bottom-up. */
    for (y = h; y-- > 0; ) {
        const uint8_t *row = mem + dma_resolve(s_gpu.drawn_offset
                                                ? s_gpu.drawn_offset
                                                : s_gpu.color_offset)
                           + (size_t)(s_gpu.clip_y + y) * s_gpu.pitch;
        for (x = 0; x < w; x++) {
            uint8_t bgr[3];
            if (bpp == 4) {
                uint32_t v = ((const uint32_t *)row)[s_gpu.clip_x + x];
                bgr[0] = (uint8_t)(v);
                bgr[1] = (uint8_t)(v >> 8);
                bgr[2] = (uint8_t)(v >> 16);
            } else {
                uint16_t v = ((const uint16_t *)row)[s_gpu.clip_x + x];
                bgr[0] = (uint8_t)(( v        & 0x1F) << 3);
                bgr[1] = (uint8_t)(((v >>  5) & 0x3F) << 2);
                bgr[2] = (uint8_t)(((v >> 11) & 0x1F) << 3);
            }
            fwrite(bgr, 1, 3, f);
        }
        if (pad) {
            static const uint8_t zero[3] = {0, 0, 0};
            fwrite(zero, 1, pad, f);
        }
    }
    fclose(f);
    if (seq == 1)
        fprintf(stderr, "  [GPU] framebuffer dump: %s (%ux%u from 0x%08X %ubpp)\n",
                path, w, h, s_gpu.color_offset, bpp);
}

/* Defined below, next to the rest of the rasteriser; the clear path uses it
 * for RECOMP_RASTER_TEST. */
static void raster_triangle(const float a[2], const float b[2],
                            const float c[2], uint32_t argb,
                            const float uv[3][2]);

static void gpu_note_write(uint32_t base, uint32_t bytes);
static void clear_surface(uint32_t param)
{
    if (getenv("RECOMP_PIXWATCH")) {
        static int n;
        if (n++ % 1 == 0 && n > 1500 && n < 1600)
            fprintf(stderr, "  [PIX] ---- clear %08X color %08X\n", param, s_gpu.clear_color);
    }
    uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
    uint32_t bpp = surface_bpp();
    uint32_t y, x;

    if (!(param & NV097_CLEAR_COLOR_MASK))
        return;                            /* depth/stencil only */
    if (!s_gpu.color_offset || !s_gpu.pitch || !s_gpu.clip_h || bpp == 0)
        return;
    {
        uint32_t base = dma_resolve(s_gpu.color_offset);
        if (surface_write_refused(base,
                                  (s_gpu.clip_y + s_gpu.clip_h) * s_gpu.pitch,
                                  "clear"))
            return;
        s_gpu.color_base = base;
        gpu_note_write(base, (s_gpu.clip_y + s_gpu.clip_h) * s_gpu.pitch);
    }

    for (y = 0; y < s_gpu.clip_h; y++) {
        uint8_t *row = mem + s_gpu.color_base
                     + (size_t)(s_gpu.clip_y + y) * s_gpu.pitch;
        if (bpp == 4) {
            /* Only the channels the title asked for: bits 4..7 are R, G, B,
             * A. The Two Towers clears just alpha (0x80) mid-frame to start a
             * light mask; clearing all four wiped the rendered scene. */
            uint32_t m = ((param & 0x10) ? 0x00FF0000u : 0) | ((param & 0x20) ? 0x0000FF00u : 0)
                       | ((param & 0x40) ? 0x000000FFu : 0) | ((param & 0x80) ? 0xFF000000u : 0);
            uint32_t *p = (uint32_t *)row + s_gpu.clip_x;
            if (m == 0xFFFFFFFFu)
                for (x = 0; x < s_gpu.clip_w; x++)
                    p[x] = s_gpu.clear_color;
            else
                for (x = 0; x < s_gpu.clip_w; x++)
                    p[x] = (p[x] & ~m) | (s_gpu.clear_color & m);
        } else if (bpp == 2) {
            if (!(param & 0x70)) continue;     /* alpha only: a 5:6:5 surface has none */
            /* The clear value is always given as A8R8G8B8; a 16-bit surface
             * takes the same colour reduced to 5:6:5. */
            uint16_t v = (uint16_t)(((s_gpu.clear_color >> 8) & 0xF800)
                                  | ((s_gpu.clear_color >> 5) & 0x07E0)
                                  | ((s_gpu.clear_color >> 3) & 0x001F));
            uint16_t *p = (uint16_t *)row + s_gpu.clip_x;
            for (x = 0; x < s_gpu.clip_w; x++)
                p[x] = v;
        }
    }
    s_gpu.clears++;
    /* Progress markers, interleaved with everything else in the log. The
     * summary says drawing stopped; only a marker next to the surrounding
     * activity says what the title was doing when it stopped. */
    if ((s_gpu.clears % 100) == 0)
        fprintf(stderr, "  [GPU] clear #%u\n", s_gpu.clears);
    /* Distinct clear colours actually used. "Cleared to black" and "the clear
     * never ran" look identical in the framebuffer, and only one of them is a
     * bug -- so record what was asked for, not just how often. */
    {
        static uint32_t seen[8];
        static int n;
        int i;
        for (i = 0; i < n; i++)
            if (seen[i] == s_gpu.clear_color) break;
        if (i == n && n < 8) {
            seen[n++] = s_gpu.clear_color;
            fprintf(stderr, "  [GPU] clear colour 0x%08X -> surface 0x%08X"
                            " (%ubpp)\n",
                    s_gpu.clear_color, s_gpu.color_offset, surface_bpp());
        }
    }

    /* Prove the pixel path end to end, independent of whether the title has
     * given us any geometry yet.
     *
     * "Nothing on screen" has three very different causes -- the surface
     * address or pitch is wrong, the rasteriser is broken, or the title's
     * vertex buffers are empty -- and they are indistinguishable from a black
     * window. RECOMP_RASTER_TEST draws one known triangle into the surface
     * just cleared, so a visible triangle rules out the first two and leaves
     * only the third. On Wreckless it is the third: attribute 0 decodes
     * correctly (float, size 2, stride 16) and the buffer it points at stays
     * zero.
     *
     * ponytail: bring-up aid, not a feature. It costs one branch per clear. */
    if (getenv("RECOMP_RASTER_TEST")) {
        static int announced;
        /* Every clear, not once: the title clears each frame and double-buffers,
         * so a triangle drawn a single time is erased before anyone sees it. */
        if (s_gpu.clip_w && s_gpu.clip_h) {
            float a[2], b[2], c[2];
            a[0] = s_gpu.clip_w * 0.5f; a[1] = s_gpu.clip_h * 0.15f;
            b[0] = s_gpu.clip_w * 0.85f; b[1] = s_gpu.clip_h * 0.85f;
            c[0] = s_gpu.clip_w * 0.15f; c[1] = s_gpu.clip_h * 0.85f;
            raster_triangle(a, b, c, 0xFFFF00FFu, NULL);  /* magenta: never a clear colour */
            if (announced++ == 0)
            fprintf(stderr, "  [GPU] raster self-test: triangle (%.0f,%.0f)"
                            " (%.0f,%.0f) (%.0f,%.0f) into 0x%08X %ubpp\n",
                    a[0], a[1], b[0], b[1], c[0], c[1],
                    s_gpu.color_offset, surface_bpp());
        }
    }

    /* Show the surface actually being drawn into. A title that double-buffers
     * renders into the back buffer, so following AvSetDisplayMode's address
     * would show the one nothing is writing. */
    /* The window has to read where the pixels actually are, which is the
     * resolved address rather than the DMA-object offset. */
    /* Only until the title flips. Following the draw surface on every scan
     * shows the buffer being written right now, half a frame at a time; past
     * the first flip the window is repointed at the finished one instead. */
    if (s_gpu.flips == 0)
        xbox_FramebufferWindowSet(dma_resolve(s_gpu.color_offset), s_gpu.pitch);

    /* And open the window, rather than waiting for AvSetDisplayMode to do it.
     *
     * That was the only caller, so a title which draws before setting a display
     * mode -- or never sets one at all -- got no window however much it
     * rendered. The Xbox Dashboard clears a 1280x960 surface at 0x00088000 on
     * its first frame and had not called AvSetDisplayMode by then, so
     * RECOMP_FB_WINDOW=1 was set, the executor knew the address and the pitch,
     * and nothing appeared.
     *
     * Here is the better trigger anyway: this runs when a surface address is
     * known to be real, because a clear just used it. Idempotent and gated on
     * RECOMP_FB_WINDOW, so the cost is one interlocked compare per clear. */
    xbox_FramebufferWindowStart();
}


/* ── Rasteriser ──────────────────────────────────────────────────────────
 *
 * Fills triangles straight into the guest framebuffer, the same memory
 * clear_surface() writes and the framebuffer window already shows. That is the
 * whole reason it is done on the CPU rather than through D3D: nothing new has
 * to be plumbed for the result to be visible.
 *
 * ponytail: flat-shaded, no depth buffer, no texturing, no perspective
 * correction, and only batches whose attribute 0 is already in screen space.
 * A title running a vertex program hands over object-space positions that mean
 * nothing without executing the program, so those batches are counted and
 * skipped rather than drawn somewhere wrong. Upgrade path is the D3D11
 * translator in src/nv2a/nv2a_pgraph_d3d11.c once vertex programs are
 * translated; this exists to get the first geometry on screen for every title,
 * which in practice is UI, HUD and 2D overlays -- all pre-transformed.
 */

/* One texel, in the title's own format.
 *
 * The codes are the NV097 colour field, which is the Xbox D3DFMT_ enum --
 * src/d3d/d3d8_xbox.h is the table, and it is the table to check against
 * rather than recollection: 0x1E is LIN_X8R8G8B8 and not, as this first read
 * it, a byte-reversed BGRA. Getting that one wrong turned an opaque black
 * render target into a screen of pure blue, which is the kind of wrong that
 * looks like content.
 *
 * Only the linear (LIN_) formats are read. A swizzled texture stores its
 * texels in Morton order rather than in rows, so reading one as if it had a
 * pitch does not give a slightly wrong colour, it gives a different image --
 * and inventing that image is exactly what this is not for. An unsupported
 * format samples nothing and the caller keeps the vertex colour, which is
 * visibly wrong rather than quietly wrong.
 *
 * ponytail: nearest texel, no filtering, whatever SET_TEXTURE_FILTER asked
 * for. Bilinear when a title's output actually depends on it.
 */
/* Off the edge of the texture, the way the title asked for.
 *
 * Refusing to sample instead is not neutral: it hands the caller back the
 * vertex colour, so a pass whose coordinates reach the last texel by half a
 * texel gets a bright line down the edge of the screen. The dashboard's
 * resolve does exactly that -- its last column and last row, 1119 pixels of
 * white on a black frame, from a rounding step at the boundary.
 */
static uint32_t wrap_coord(uint32_t c, uint32_t size, uint32_t mode)
{
    if (!size)
        return 0;
    if (mode == 1)                         /* wrap */
        return c % size;
    return c >= size ? size - 1 : c;       /* clamp, and everything else */
}

static uint32_t expand(uint32_t v, uint32_t bits)
{
    return d3d8_expand_channel(v, bits);
}

/* The linear format that decodes the same texels as a swizzled one.
 *
 * Swizzling changes where a texel lives, not what it says: A8R8G8B8 (0x06) and
 * LIN_A8R8G8B8 (0x12) are the same four bytes in the same order. So the whole
 * difference is the address calculation, and one of those lets every format
 * below serve both. Pairs read off the table in d3d8_xbox.h rather than
 * recalled -- the comment above this one is about getting exactly that wrong. */
static uint32_t linear_twin(uint32_t fmt)
{
    switch (fmt) {
    case 0x00: return 0x13;                /* L8        -> LIN_L8        */
    case 0x02: return 0x10;                /* A1R5G5B5  -> LIN_A1R5G5B5  */
    case 0x03: return 0x1C;                /* X1R5G5B5  -> LIN_X1R5G5B5  */
    case 0x04: return 0x1D;                /* A4R4G4B4  -> LIN_A4R4G4B4  */
    case 0x05: return 0x11;                /* R5G6B5    -> LIN_R5G6B5    */
    case 0x06: return 0x12;                /* A8R8G8B8  -> LIN_A8R8G8B8  */
    case 0x07: return 0x1E;                /* X8R8G8B8  -> LIN_X8R8G8B8  */
    case 0x19: return 0x1F;                /* A8        -> LIN_A8        */
    default:   return fmt;                 /* already linear, or unhandled */
    }
}

/* The texture the sampler reads: stage 0 unless the 3D path points it at
 * another stage for one lookup. */
static const Texture *s_cur_tex = &s_gpu.tex;

static int sample_texture(uint32_t u, uint32_t v, uint32_t *argb)
{
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    const uint8_t *p;
    uint32_t fmt;

    if (!s_cur_tex->valid)
        return 0;
    u = wrap_coord(u, s_cur_tex->width,  s_cur_tex->addr_u);
    v = wrap_coord(v, s_cur_tex->height, s_cur_tex->addr_v);

    fmt = s_cur_tex->color;
    if (d3d8_format_dxt_block_bytes(fmt))
        return d3d8_dxt_decode_texel(mem + s_cur_tex->offset, fmt, u, v,
                                     s_cur_tex->width, argb);
    if (d3d8_format_is_swizzled(fmt)) {
        /* Morton order: a texel's index is interleaved from x and y instead of
         * v*pitch + u, so index from the base of the image. The switch below
         * casts to each format's own width, which makes that index a texel
         * index for every one of them. */
        fmt = linear_twin(fmt);
        p = mem + s_cur_tex->offset;
        u = swizzle_offset(u, v, s_cur_tex->width, s_cur_tex->height);
    } else {
        p = mem + s_cur_tex->offset + (size_t)v * s_cur_tex->pitch;
    }

    switch (fmt) {

    /* 32-bit, alpha-red-green-blue in the dword. */
    case 0x12:                                      /* LIN_A8R8G8B8 */
        *argb = ((const uint32_t *)p)[u];
        return 1;
    case 0x1E:                                      /* LIN_X8R8G8B8 */
        *argb = ((const uint32_t *)p)[u] | 0xFF000000u;
        return 1;

    /* 32-bit, other channel orders. The name gives the byte order from the
     * top of the dword down, so each is a permutation of the same four. */
    case 0x3F: {                                    /* LIN_A8B8G8R8 */
        uint32_t t = ((const uint32_t *)p)[u];
        *argb = (t & 0xFF00FF00u) | ((t & 0xFF) << 16) | ((t >> 16) & 0xFF);
        return 1;
    }
    case 0x40: {                                    /* LIN_B8G8R8A8 */
        uint32_t t = ((const uint32_t *)p)[u];
        *argb = ((t & 0xFFu) << 24)                 /* A, from the bottom */
              | (((t >>  8) & 0xFFu) << 16)         /* R */
              | (((t >> 16) & 0xFFu) <<  8)         /* G */
              |  ((t >> 24) & 0xFFu);               /* B, from the top */
        return 1;
    }
    case 0x41: {                                    /* LIN_R8G8B8A8 */
        uint32_t t = ((const uint32_t *)p)[u];
        *argb = ((t & 0xFFu) << 24) | (t >> 8);
        return 1;
    }

    /* 16-bit. */
    case 0x10: {                                    /* LIN_A1R5G5B5 */
        uint32_t t = ((const uint16_t *)p)[u];
        *argb = ((t & 0x8000u) ? 0xFF000000u : 0u)
              | (expand((t >> 10) & 0x1F, 5) << 16)
              | (expand((t >>  5) & 0x1F, 5) <<  8)
              |  expand( t        & 0x1F, 5);
        return 1;
    }
    case 0x1C: {                                    /* LIN_X1R5G5B5 */
        uint32_t t = ((const uint16_t *)p)[u];
        *argb = 0xFF000000u
              | (expand((t >> 10) & 0x1F, 5) << 16)
              | (expand((t >>  5) & 0x1F, 5) <<  8)
              |  expand( t        & 0x1F, 5);
        return 1;
    }
    case 0x11: {                                    /* LIN_R5G6B5 */
        uint32_t t = ((const uint16_t *)p)[u];
        *argb = 0xFF000000u
              | (expand((t >> 11) & 0x1F, 5) << 16)
              | (expand((t >>  5) & 0x3F, 6) <<  8)
              |  expand( t        & 0x1F, 5);
        return 1;
    }
    case 0x1D: {                                    /* LIN_A4R4G4B4 */
        uint32_t t = ((const uint16_t *)p)[u];
        *argb = (expand((t >> 12) & 0x0F, 4) << 24)
              | (expand((t >>  8) & 0x0F, 4) << 16)
              | (expand((t >>  4) & 0x0F, 4) <<  8)
              |  expand( t        & 0x0F, 4);
        return 1;
    }

    /* 8-bit. */
    case 0x13: {                                    /* LIN_L8 */
        uint32_t t = p[u];
        *argb = 0xFF000000u | (t << 16) | (t << 8) | t;
        return 1;
    }
    case 0x1F:                                      /* LIN_A8 */
        *argb = ((uint32_t)p[u] << 24) | 0x00FFFFFFu;
        return 1;

    /* 4:2:2 packed YUV, two texels per four bytes.
     *
     * This is how a title hands over a decoded video frame, and without it
     * the frame falls through to `default` -- which returns 0, so the caller
     * paints the quad's vertex colour and the movie is a flat rectangle.
     *
     * The chroma pair is shared between an even texel and the one after it,
     * so the group is found by masking the bottom bit of the index. BT.601,
     * the same coefficients the D3D8 upload path converts with, so the two
     * paths agree rather than each having its own idea of the colour. */
    case 0x24:                                      /* LC_CR8YB8CB8YA8, YUY2 */
    case 0x25: {                                    /* LC_YB8CR8YA8CB8, UYVY */
        uint32_t yoff = (fmt == 0x24) ? 0u : 1u;
        const uint8_t *g = p + (size_t)(u & ~1u) * 2;
        int c  = (int)g[(u & 1u) ? 2 + yoff : yoff] - 16;
        int cu = (int)g[1 - yoff] - 128;
        int cv = (int)g[3 - yoff] - 128;
        int r = (298 * c + 409 * cv + 128) >> 8;
        int gg = (298 * c - 100 * cu - 208 * cv + 128) >> 8;
        int b = (298 * c + 516 * cu + 128) >> 8;
        if (r < 0) r = 0;
        if (r > 255) r = 255;
        if (gg < 0) gg = 0;
        if (gg > 255) gg = 255;
        if (b < 0) b = 0;
        if (b > 255) b = 255;
        *argb = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)gg << 8)
              | (uint32_t)b;
        return 1;
    }

    default:
        return 0;
    }
}

/* Write a bound texture out as a BMP, through the sampler rather than around it.
 *
 * "Which texture is this" is not answerable from an address and a format, and
 * it is the question behind most of the ones that matter -- is that a font
 * page or an icon atlas, did the swizzle decode, is the alpha inverted. Going
 * through sample_texture means the file shows exactly what the rasteriser
 * sees, so a decode bug appears here rather than only as a wrong-looking
 * triangle.
 *
 * ponytail: RGB only, alpha dropped. A glyph page is alpha and would come out
 * black, so alpha is composited onto mid-grey to stay legible; that is a
 * viewing choice, not a decode. One file per distinct texture, first use only.
 */
static void dump_texture_bmp(uint32_t seq)
{
    const char *prefix = getenv("RECOMP_TEX_DUMP");
    uint32_t w = s_gpu.tex.width, h = s_gpu.tex.height, x, y;
    uint32_t row_bytes, pad, filesz;
    uint8_t hdr[54];
    char path[512];
    FILE *f;

    if (!prefix || !w || !h || w > 4096 || h > 4096)
        return;
    row_bytes = w * 3;
    pad = (4 - (row_bytes & 3)) & 3;
    filesz = 54 + (row_bytes + pad) * h;

    {
        /* RECOMP_TEX_DUMP is a folder (the hash-named dumps go there too):
         * these go inside it, not beside it */
        struct stat st;
        size_t pl = strlen(prefix);
        int dir = pl && (prefix[pl - 1] == '\\' || prefix[pl - 1] == '/'
                         || (stat(prefix, &st) == 0 && (st.st_mode & S_IFDIR)));
        snprintf(path, sizeof path, dir && prefix[pl - 1] != '\\' && prefix[pl - 1] != '/'
                 ? "%s/raw_%02u_%08X_fmt%02X.bmp" : "%sraw_%02u_%08X_fmt%02X.bmp",
                 prefix, seq, s_gpu.tex.offset, s_gpu.tex.color);
        if (!dir) snprintf(path, sizeof path, "%s%02u_%08X_fmt%02X.bmp",
                           prefix, seq, s_gpu.tex.offset, s_gpu.tex.color);
    }
    f = fopen(path, "wb");
    if (!f)
        return;
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &filesz, 4);
    hdr[10] = 54; hdr[14] = 40;
    memcpy(hdr + 18, &w, 4);
    memcpy(hdr + 22, &h, 4);
    hdr[26] = 1; hdr[28] = 24;
    fwrite(hdr, 1, sizeof hdr, f);

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            uint32_t argb = 0, a;
            uint8_t px[3];
            if (!sample_texture(x, h - 1 - y, &argb))
                argb = 0;
            a = (argb >> 24) & 0xFFu;
            /* over mid-grey, so an alpha-only page is visible either way */
            px[0] = (uint8_t)(((argb & 0xFFu) * a + 128u * (255u - a)) / 255u);
            px[1] = (uint8_t)((((argb >> 8) & 0xFFu) * a + 128u * (255u - a)) / 255u);
            px[2] = (uint8_t)((((argb >> 16) & 0xFFu) * a + 128u * (255u - a)) / 255u);
            fwrite(px, 1, 3, f);
        }
        if (pad) {
            static const uint8_t zero[3] = {0, 0, 0};
            fwrite(zero, 1, pad, f);
        }
    }
    fclose(f);
    fprintf(stderr, "  [TEXDUMP] %s (%ux%u fmt 0x%02X)\n",
            path, w, h, s_gpu.tex.color);
    fflush(stderr);
}

/* The surface, resolved once per batch.
 *
 * dma_resolve consults the contiguous arena's high-water mark and
 * surface_hits_image walks the image range; both were being done per pixel
 * -- dma_resolve twice -- which cost more than the rasterisation they
 * guarded. Neither answer can change inside a batch, because the colour
 * offset arrives as a method and a method cannot arrive mid-triangle.
 *
 * This is not a micro-optimisation for its own sake: the loader's video
 * paces on frames actually presented, so the rasteriser's throughput is the
 * playback rate. */
static uint8_t *s_surface;          /* host address of surface row 0 */

/* Surfaces the GPU has written, with a generation per write, so a texture
 * decoded from one (render-to-texture, a copy of the back buffer) is decoded
 * again after the GPU draws into it -- the texture cache's checksum only
 * looks at a few hundred bytes. */
#define GPU_WRITTEN_SLOTS 16
static struct { uint32_t base, end, gen; } s_written[GPU_WRITTEN_SLOTS];
static uint32_t s_wgen;
static void gpu_note_write(uint32_t base, uint32_t bytes)
{
    int i, free_i = -1, old_i = 0;
    s_wgen++;
    for (i = 0; i < GPU_WRITTEN_SLOTS; i++) {
        if (s_written[i].base == base && s_written[i].end) {
            if (base + bytes > s_written[i].end) s_written[i].end = base + bytes;
            s_written[i].gen = s_wgen;
            return;
        }
        if (!s_written[i].end && free_i < 0) free_i = i;
        if (s_written[i].gen < s_written[old_i].gen) old_i = i;
    }
    i = free_i >= 0 ? free_i : old_i;
    s_written[i].base = base; s_written[i].end = base + bytes; s_written[i].gen = s_wgen;
}
static uint32_t gpu_written_gen(uint32_t base, uint32_t bytes)
{
    uint32_t g = 0; int i;
    for (i = 0; i < GPU_WRITTEN_SLOTS; i++)
        if (s_written[i].end && base < s_written[i].end && base + bytes > s_written[i].base && s_written[i].gen > g)
            g = s_written[i].gen;
    return g;
}

static int surface_begin_batch(const uint8_t *mem)
{
    uint32_t base = dma_resolve(s_gpu.color_offset);
    static uint32_t last_base, last_gen = ~0u;

    if (surface_hits_image(base, (s_gpu.clip_y + s_gpu.clip_h) * s_gpu.pitch))
        return 0;
    s_surface = (uint8_t *)mem + base;
    if (base != last_base || last_gen != s_wgen) {
        gpu_note_write(base, (s_gpu.clip_y + s_gpu.clip_h) * s_gpu.pitch);
        last_base = base; last_gen = s_wgen;
    }
    return 1;
}

static void put_pixel(uint8_t *mem, uint32_t bpp, int x, int y, uint32_t argb)
{
    uint8_t *row;

    (void)mem;
    if (x < (int)s_gpu.clip_x || x >= (int)(s_gpu.clip_x + s_gpu.clip_w))
        return;
    if (y < (int)s_gpu.clip_y || y >= (int)(s_gpu.clip_y + s_gpu.clip_h))
        return;
    s_gpu.pixels++;
    if ((argb & 0x00FFFFFFu) > (s_gpu.pixel_max & 0x00FFFFFFu))
        s_gpu.pixel_max = argb;
    row = s_surface + (size_t)y * s_gpu.pitch;

    /* src*srcAlpha + dst*(1-srcAlpha), and only that pair.
     *
     * Any other factor combination falls through to an opaque write rather
     * than being approximated: a wrong blend is harder to recognise on
     * screen than no blend, and this is the only pair this title sets.
     *
     * Fully opaque is left alone deliberately. It is the same arithmetic,
     * but skipping it keeps the full-screen quads -- which are drawn with
     * blending enabled and alpha 255 -- on exactly the path they were on
     * before, so this cannot change what they produce. */
    if (s_gpu.blend_enable
        && s_gpu.blend_sfactor == NV_BLEND_SRC_ALPHA
        && s_gpu.blend_dfactor == NV_BLEND_ONE_MINUS_SRC_ALPHA
        && (argb >> 24) != 0xFF) {
        uint32_t sa = argb >> 24;
        uint32_t dst = 0;
        if (sa == 0)
            return;                        /* nothing of the source survives */
        if (bpp == 4) {
            dst = ((const uint32_t *)row)[x];
        } else if (bpp == 2) {
            uint32_t t = ((const uint16_t *)row)[x];
            dst = (((t & 0xF800u) << 8) | ((t & 0x07E0u) << 5)
                 | ((t & 0x001Fu) << 3));
        }
        {
            uint32_t r = (((argb >> 16) & 0xFF) * sa
                        + ((dst >> 16) & 0xFF) * (255u - sa) + 127u) / 255u;
            uint32_t g = (((argb >>  8) & 0xFF) * sa
                        + ((dst >>  8) & 0xFF) * (255u - sa) + 127u) / 255u;
            uint32_t b = (((argb      ) & 0xFF) * sa
                        + ((dst      ) & 0xFF) * (255u - sa) + 127u) / 255u;
            argb = 0xFF000000u | (r << 16) | (g << 8) | b;
        }
    }

    if (bpp == 4) {
        ((uint32_t *)row)[x] = argb;
    } else if (bpp == 2) {
        ((uint16_t *)row)[x] = (uint16_t)(((argb >> 8) & 0xF800)
                                        | ((argb >> 5) & 0x07E0)
                                        | ((argb >> 3) & 0x001F));
    }
}

/* Half-space fill. Barycentric edge functions rather than scanline slopes:
 * the same test decides both windings, so a title that emits clockwise
 * triangles does not silently render nothing. */
static void raster_triangle(const float a[2], const float b[2],
                            const float c[2], uint32_t argb,
                            const float uv[3][2])
{
    uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
    uint32_t bpp = surface_bpp();
    float area;
    int minx, maxx, miny, maxy, x, y;
    int textured = uv && s_gpu.tex.valid;

    if (bpp != 4 && bpp != 2)
        return;

    area = (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    if (area == 0.0f)
        return;                            /* degenerate */

    /* Where this batch writes. The same check the per-pixel path made, made
     * once: a surface address landing on the title's own image is no safer
     * one pixel at a time than 4.9 MB at once. */
    if (!surface_begin_batch(mem))
        return;

    minx = (int)floorf(fminf(a[0], fminf(b[0], c[0])));
    maxx = (int)ceilf (fmaxf(a[0], fmaxf(b[0], c[0])));
    miny = (int)floorf(fminf(a[1], fminf(b[1], c[1])));
    maxy = (int)ceilf (fmaxf(a[1], fmaxf(b[1], c[1])));

    if (minx < (int)s_gpu.clip_x) minx = (int)s_gpu.clip_x;
    if (miny < (int)s_gpu.clip_y) miny = (int)s_gpu.clip_y;
    if (maxx > (int)(s_gpu.clip_x + s_gpu.clip_w)) maxx = (int)(s_gpu.clip_x + s_gpu.clip_w);
    if (maxy > (int)(s_gpu.clip_y + s_gpu.clip_h)) maxy = (int)(s_gpu.clip_y + s_gpu.clip_h);
    if (minx >= maxx || miny >= maxy) {
        s_gpu.tris_skipped_offscreen++;
        return;
    }

    for (y = miny; y < maxy; y++) {
        for (x = minx; x < maxx; x++) {
            float px = (float)x + 0.5f, py = (float)y + 0.5f;
            float w0 = (b[0] - a[0]) * (py - a[1]) - (b[1] - a[1]) * (px - a[0]);
            float w1 = (c[0] - b[0]) * (py - b[1]) - (c[1] - b[1]) * (px - b[0]);
            float w2 = (a[0] - c[0]) * (py - c[1]) - (a[1] - c[1]) * (px - c[0]);
            if (!((w0 >= 0 && w1 >= 0 && w2 >= 0)
               || (w0 <= 0 && w1 <= 0 && w2 <= 0)))
                continue;
            if (textured) {
                /* Barycentric, straight from the edge functions already
                 * computed: w1 is the area opposite a, w2 opposite b, w0
                 * opposite c, and the three sum to the whole triangle.
                 *
                 * No perspective divide. These are screen-space vertices with
                 * no w to divide by -- which is exactly the case a full-screen
                 * pass is, and the only case that reaches here. */
                uint32_t texel;
                float su = (w1 * uv[0][0] + w2 * uv[1][0] + w0 * uv[2][0]) / area;
                float sv = (w1 * uv[0][1] + w2 * uv[1][1] + w0 * uv[2][1]) / area;
                if (su < 0.0f) su = 0.0f;
                if (sv < 0.0f) sv = 0.0f;
                if (sample_texture((uint32_t)su, (uint32_t)sv, &texel)) {
                    put_pixel(mem, bpp, x, y, texel);
                    continue;
                }
            }
            put_pixel(mem, bpp, x, y, argb);
        }
    }
    s_gpu.tris_drawn++;
    s_gpu.drawn_offset = s_gpu.color_offset;
}

/* Attribute 3 is diffuse colour in every NV2A layout that sets one. Absent it,
 * white -- a visible wrong colour beats an invisible correct one during
 * bring-up. */
/* Which attribute carries the colour.
 *
 * Slot 3 is diffuse by convention and titles that follow it are read straight
 * from there. Half-Life 2 does not: its vertex is position, colour, texcoord
 * at stride 24, and the colour arrives in slot 5. So fall back to the format
 * rather than the slot number -- D3DCOLOR is the one attribute type that is
 * only ever a colour, which makes it a stronger signal than the convention. */
static const VertexAttr *color_attr(void)
{
    uint32_t a;

    if (s_gpu.attr[3].offset && s_gpu.attr[3].stride)
        return &s_gpu.attr[3];
    for (a = 0; a < NV_VERTEX_ATTRS; a++)
        if (s_gpu.attr[a].type == 0 && s_gpu.attr[a].size == 4
                && s_gpu.attr[a].offset && s_gpu.attr[a].stride)
            return &s_gpu.attr[a];
    return &s_gpu.attr[3];
}

/* Attribute 9 is texture coordinate 0 in the NV2A vertex layout, the same way
 * 0 is position and 3 is diffuse -- for a title that follows the convention.
 *
 * Half-Life 2 does not, in either place. Its menu and HUD vertex is position,
 * colour, texcoord at stride 24, with the colour in slot 5 and the texcoords
 * in slot 7, so reading slot 9 found nothing and every batch drew untextured.
 * That is invisible rather than wrong-looking: the menu paints a full-screen
 * quad and then draws its text over it, and with no sampling both come out
 * white, so the screen is blank white and nothing suggests the text was ever
 * drawn.
 *
 * Falling back to the format works because the three attributes of such a
 * vertex are distinguishable: position is float3, colour is D3DCOLOR, and a
 * float2 is a texture coordinate and nothing else.
 *
 * ponytail: takes the first float2 it finds, so a title with two texcoord sets
 * gets stage 0's -- which is what this single-texture rasteriser samples
 * anyway. Multi-texture wants the D3D11 translator, not another heuristic. */
static const VertexAttr *texcoord_attr(void)
{
    uint32_t a;

    if (s_gpu.attr[9].offset && s_gpu.attr[9].stride)
        return &s_gpu.attr[9];
    for (a = 0; a < NV_VERTEX_ATTRS; a++)
        if (s_gpu.attr[a].type == 2 && s_gpu.attr[a].size == 2
                && s_gpu.attr[a].offset && s_gpu.attr[a].stride)
            return &s_gpu.attr[a];
    return &s_gpu.attr[9];
}

/* Texel coordinates, whichever convention the title used.
 *
 * The two are not interchangeable and the format decides which is in force: a
 * swizzled texture is addressed in [0,1], a linear one in texels. Both are
 * scaled to texels here so that everything downstream -- the barycentric
 * interpolation and the sampler -- works in one unit.
 *
 * This mattered the moment swizzled formats became samplable. Normalised
 * coordinates truncated to a texel index land on texel 0 for any coordinate
 * below 1.0, so a whole quad sampled a single texel and came out flat: the
 * background painted one near-black colour, which looks like a texture that
 * decoded wrong rather than one that was never indexed. */
static int fetch_texcoord(uint32_t index, float out[2])
{
    float t[4];

    if (!fetch_attr(texcoord_attr(), index, t))
        return 0;
    out[0] = t[0];
    out[1] = t[1];
    if (tex_size_from_format(s_gpu.tex.color)) {
        out[0] *= (float)s_gpu.tex.width;
        out[1] *= (float)s_gpu.tex.height;
    }
    return 1;
}

static uint32_t vertex_color(uint32_t index)
{
    float c[4];

    if (!fetch_attr(color_attr(), index, c))
        return 0xFFFFFFFFu;
    return ((uint32_t)(c[3] * 255.0f) << 24)
         | ((uint32_t)(c[0] * 255.0f) << 16)
         | ((uint32_t)(c[1] * 255.0f) <<  8)
         |  (uint32_t)(c[2] * 255.0f);
}

/* An untransformed batch drawn as if it were screen space smears a few pixels
 * into the corner, so the batch has to be classified before it is rasterised.
 *
 * This used to demand that every vertex land inside the surface, which is a
 * different question and the wrong one: geometry that extends past the
 * viewport is ordinary, and clipping it is raster_triangle's job (it clamps
 * its span to the clip rect). The dashboard is exactly the case that exposed
 * it -- a full-screen pass drawn as one oversized triangle, vertices at
 * (-0.5,-0.5), (2*w,-0.5), (-0.5,2*h), all correct and all rejected.
 *
 * What actually separates the two is scale. Object-space positions are model
 * units, a handful either side of the origin; screen-space ones are measured
 * in pixels of a surface hundreds of pixels wide. So: the batch has to be able
 * to touch the surface at all, and it has to be bigger than object space.
 *
 * ponytail: a genuinely tiny screen-space sprite reads as object space and is
 * skipped. It is counted as skipped rather than silently dropped, and the
 * unambiguous answer needs the vertex-program state, which is not tracked yet.
 */
#define OBJECT_SPACE_SPAN 8.0f

static int batch_is_screen_space(void)
{
    float p[4], lo_x, hi_x, lo_y, hi_y;
    uint32_t i;

    if (!s_gpu.clip_w || !s_gpu.clip_h || !s_gpu.idx_count)
        return 0;
    if (!fetch_attr(&s_gpu.attr[0], s_gpu.idx[0], p))
        return 0;
    lo_x = hi_x = p[0];
    lo_y = hi_y = p[1];
    for (i = 1; i < s_gpu.idx_count; i++) {
        if (!fetch_attr(&s_gpu.attr[0], s_gpu.idx[i], p))
            return 0;
        if (p[0] < lo_x) lo_x = p[0];
        if (p[0] > hi_x) hi_x = p[0];
        if (p[1] < lo_y) lo_y = p[1];
        if (p[1] > hi_y) hi_y = p[1];
    }

    /* Entirely off the surface: nothing to draw under either reading. */
    if (hi_x < (float)s_gpu.clip_x
     || lo_x > (float)(s_gpu.clip_x + s_gpu.clip_w)
     || hi_y < (float)s_gpu.clip_y
     || lo_y > (float)(s_gpu.clip_y + s_gpu.clip_h))
        return 0;

    /* Small enough to be model units rather than pixels. */
    if (hi_x - lo_x < OBJECT_SPACE_SPAN && hi_y - lo_y < OBJECT_SPACE_SPAN)
        return 0;

    return 1;
}

/* NV097 primitive types.
 *
 * These are the operand of SET_BEGIN_END, where 0 is END and the list starts
 * at 1. They were each one too low, so every title's geometry was decomposed
 * as the primitive below the one it asked for -- a strip as a fan, a fan as
 * quads, and TRIANGLES, the one case whose vertex count must be a multiple
 * of three, as a strip.
 *
 * The vertex order says which numbering is right without taking a table on
 * trust: a strip arrives in Z order and a fan in cyclic order, and they only
 * line up with the primitive under this one. */
#define NV_PRIM_POINTS         1
#define NV_PRIM_LINES          2
#define NV_PRIM_LINE_LOOP      3
#define NV_PRIM_LINE_STRIP     4
#define NV_PRIM_TRIANGLES      5
#define NV_PRIM_TRIANGLE_STRIP 6
#define NV_PRIM_TRIANGLE_FAN   7
#define NV_PRIM_QUADS          8
#define NV_PRIM_QUAD_STRIP     9
#define NV_PRIM_POLYGON        10

/* How many post-draw captures to keep: enough to see whether the geometry
 * is stable from frame to frame, few enough not to fill a directory. */
#define FB_DUMP_AFTER_DRAW 8
static int s_drawn_dumps;

static void dump_surface_bmp(void);

/* One triangle by vertex index: gather position and, if the batch has one,
 * texture coordinate 0. A vertex whose position cannot be read is not drawn;
 * a batch whose texcoords cannot be read is drawn untextured rather than not
 * at all, so a missing coordinate stream costs the colour and not the shape.
 */
static void raster_indexed(uint32_t i0, uint32_t i1, uint32_t i2, uint32_t argb)
{
    float p[3][4], uv[3][2];
    int textured;

    if (!fetch_attr(&s_gpu.attr[0], i0, p[0])
     || !fetch_attr(&s_gpu.attr[0], i1, p[1])
     || !fetch_attr(&s_gpu.attr[0], i2, p[2]))
        return;

    textured = fetch_texcoord(i0, uv[0])
            && fetch_texcoord(i1, uv[1])
            && fetch_texcoord(i2, uv[2]);

    raster_triangle(p[0], p[1], p[2], argb,
                    textured ? (const float (*)[2])uv : NULL);
}

static void sw3d_batch(void);
static void sw3d_dump_program(void);
static int sw3d_program_mode(void);

static void raster_batch(void)
{
    uint32_t i;
    uint32_t before = s_gpu.tris_drawn;

    if (s_gpu.idx_count < 3)
        return;
    /* A batch the title runs through a vertex program, or object-space
     * geometry under the fixed-function transform: the 3D path. Screen-space
     * batches under fixed function keep the original 2D path. */
    if (!getenv("RECOMP_NO_3D") && (gpu_on() || sw3d_program_mode() || !batch_is_screen_space())) {
        sw3d_dump_program();
        sw3d_batch();
        if (s_gpu.tris_drawn != before && s_drawn_dumps < FB_DUMP_AFTER_DRAW) {
            s_drawn_dumps++;
            dump_surface_bmp();
        }
        return;
    }
    if (!batch_is_screen_space()) {
        s_gpu.batches_untransformed++;
        return;
    }

    /* Count why, once per batch: the texture stage cannot change inside one. */
    {
        const VertexAttr *tc = texcoord_attr();

        if (!(tc->offset && tc->stride))
            s_gpu.batches_no_uv++;
        else if (!s_gpu.tex.valid)
            s_gpu.batches_no_tex++;
        else {
            s_gpu.batches_textured++;
            note_texture_use();
        }
    }

    switch (s_gpu.prim) {
    case NV_PRIM_TRIANGLES:
        for (i = 0; i + 2 < s_gpu.idx_count; i += 3)
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2],
                           vertex_color(s_gpu.idx[i]));
        break;
    case NV_PRIM_TRIANGLE_STRIP:
        for (i = 0; i + 2 < s_gpu.idx_count; i++)
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2],
                           vertex_color(s_gpu.idx[i]));
        break;
    case NV_PRIM_TRIANGLE_FAN:
    case NV_PRIM_POLYGON:
        for (i = 1; i + 1 < s_gpu.idx_count; i++)
            raster_indexed(s_gpu.idx[0], s_gpu.idx[i], s_gpu.idx[i+1],
                           vertex_color(s_gpu.idx[0]));
        break;
    case NV_PRIM_QUADS:
        /* Independent quads, four vertices each. A batch of eight is two
         * quads, not one six-triangle fan around the first vertex; with
         * exactly four the two agreed, which is why sharing the fan arm
         * looked right. */
        for (i = 0; i + 3 < s_gpu.idx_count; i += 4) {
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+2],
                           vertex_color(s_gpu.idx[i]));
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+2], s_gpu.idx[i+3],
                           vertex_color(s_gpu.idx[i]));
        }
        break;
    case NV_PRIM_QUAD_STRIP:
        /* Each vertex pair past the first closes another quad against the
         * pair before it. */
        for (i = 0; i + 3 < s_gpu.idx_count; i += 2) {
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+1], s_gpu.idx[i+3],
                           vertex_color(s_gpu.idx[i]));
            raster_indexed(s_gpu.idx[i], s_gpu.idx[i+3], s_gpu.idx[i+2],
                           vertex_color(s_gpu.idx[i]));
        }
        break;
    default:
        break;                             /* points and lines: not yet */
    }

    if (s_gpu.tris_drawn && (s_gpu.tris_drawn % 500) == 0)
        fprintf(stderr, "  [GPU] %u triangles rasterised\n", s_gpu.tris_drawn);

    /* Capture the surface while the geometry is still on it.
     *
     * The periodic report dumps too, but a title clears every frame and draws
     * in only some of them, so a report almost always lands on a surface that
     * was wiped a moment ago -- which reads as "nothing was drawn" when the
     * triangles went down correctly just before it. A few frames that actually
     * contain geometry are worth more than any number of clears. */
    if (s_gpu.tris_drawn != before && s_drawn_dumps < FB_DUMP_AFTER_DRAW) {
        s_drawn_dumps++;
        dump_surface_bmp();
    }
}

/* What a batch actually contains. Before anything can be rasterised, the
 * question is what space attribute 0 arrives in: a title running a vertex
 * program hands over object-space positions that mean nothing without running
 * it, while pre-transformed screen-space coordinates can be drawn directly. */
static void draw_primitive(void)
{
    float v[4];
    uint32_t i;

    if (!s_gpu.prim || !s_gpu.idx_count)
        return;
    s_gpu.draws++;
    /* A heartbeat, not a trace: at ~12k draws a frame, every 200th draw was
     * thousands of log lines a second. */
    if ((s_gpu.draws % 100000) == 0)
        fprintf(stderr, "  [GPU] draw #%u\n", s_gpu.draws);
    s_gpu.verts += s_gpu.idx_count;

    /* How many batches carry coordinates at all, and what range they span.
     * A pipeline that decodes perfectly and draws nothing is indistinguishable
     * from one that never ran, unless the vertices themselves are measured. */
    {
        float p[4];
        if (fetch_attr(&s_gpu.attr[0], s_gpu.idx[0], p)) {
            if (p[0] != 0.0f || p[1] != 0.0f || p[2] != 0.0f) {
                s_gpu.nonzero_draws++;
                if (p[0] < s_gpu.min_x) s_gpu.min_x = p[0];
                if (p[0] > s_gpu.max_x) s_gpu.max_x = p[0];
                if (p[1] < s_gpu.min_y) s_gpu.min_y = p[1];
                if (p[1] > s_gpu.max_y) s_gpu.max_y = p[1];
            }
        }
    }

    raster_batch();

    if (getenv("RECOMP_PB_EXEC_VERBOSE")) {
        static int shown;
        if (shown++ < 6) {
            fprintf(stderr, "  [GPU] prim %u, %u indices, pos attr:"
                            " off 0x%08X type %u size %u stride %u\n",
                    s_gpu.prim, s_gpu.idx_count, s_gpu.attr[0].offset,
                    s_gpu.attr[0].type, s_gpu.attr[0].size, s_gpu.attr[0].stride);
            /* The texture stage, for either kind of batch. This used to print
             * only for inline batches, which meant a title drawing through
             * vertex arrays -- Half-Life 2's menu, for one -- showed no
             * texture state at all, and the reason a quad sampled flat was
             * invisible. */
            fprintf(stderr, "  [GPU]   tex: off 0x%08X %ux%u pitch %u"
                            " colour 0x%02X swizzled %d valid %d\n",
                    s_gpu.tex.offset, s_gpu.tex.width, s_gpu.tex.height,
                    s_gpu.tex.pitch, s_gpu.tex.color,
                    d3d8_format_is_swizzled(s_gpu.tex.color), s_gpu.tex.valid);
            {
                uint32_t k;
                for (k = 0; k < s_gpu.idx_count && k < 3; k++) {
                    float t[2];
                    if (fetch_texcoord(s_gpu.idx[k], t))
                        fprintf(stderr, "  [GPU]   uv[%u] = %.3f %.3f\n",
                                k, t[0], t[1]);
                }
            }
            /* An inline batch has no guest buffer to go and look at -- the
             * vertices are the payload -- so print the payload too. */
            if (s_gpu.inline_active) {
                uint32_t k;
                fprintf(stderr, "  [GPU]   inline %u dwords:", s_gpu.inline_count);
                for (k = 0; k < s_gpu.inline_count && k < 16; k++)
                    fprintf(stderr, " %08X", s_gpu.inline_buf[k]);
                fprintf(stderr, "\n");
                for (k = 0; k < s_gpu.idx_count && k < 4; k++) {
                    float t[2];
                    if (fetch_texcoord(s_gpu.idx[k], t))
                        fprintf(stderr, "  [GPU]   uv[%u] = %.3f %.3f\n",
                                k, t[0], t[1]);
                }
                fprintf(stderr, "  [GPU]   tex: off 0x%08X %ux%u pitch %u"
                                " colour 0x%02X valid %d\n",
                        s_gpu.tex.offset, s_gpu.tex.width, s_gpu.tex.height,
                        s_gpu.tex.pitch, s_gpu.tex.color, s_gpu.tex.valid);
            }
            {
                /* Every attribute the batch has, not just position. If the
                 * other streams carry data and position does not, the problem
                 * is one buffer rather than the whole vertex path. */
                const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
                uint32_t a, k;
                for (a = 0; a < NV_VERTEX_ATTRS; a++) {
                    const VertexAttr *at = &s_gpu.attr[a];
                    uint32_t nz = 0;
                    if (!at->offset || !at->size)
                        continue;
                    for (k = 0; k < 64; k++)
                        if (mem[at->offset + k]) nz++;
                    fprintf(stderr, "  [GPU]   attr%-2u off 0x%08X type %u"
                                    " size %u stride %-3u  %u/64 bytes set\n",
                            a, at->offset, at->type, at->size, at->stride, nz);
                }
            }
            {
                /* Raw bytes at the array, in case the values read as zero:
                 * that looks the same whether the offset is wrong or the
                 * buffer genuinely has not been filled yet. */
                const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
                uint32_t k;
                fprintf(stderr, "  [GPU]   bytes @0x%08X:", s_gpu.attr[0].offset);
                for (k = 0; k < 32; k++)
                    fprintf(stderr, " %02X", mem[s_gpu.attr[0].offset + k]);
                fprintf(stderr, "\n");
                fprintf(stderr, "  [GPU]   indices:");
                for (k = 0; k < s_gpu.idx_count && k < 8; k++)
                    fprintf(stderr, " %u", s_gpu.idx[k]);
                fprintf(stderr, "\n");
            }
            for (i = 0; i < s_gpu.idx_count && i < 3; i++) {
                if (fetch_attr(&s_gpu.attr[0], s_gpu.idx[i], v))
                    fprintf(stderr, "  [GPU]   v[%u] = %.3f %.3f %.3f %.3f\n",
                            s_gpu.idx[i], v[0], v[1], v[2], v[3]);
            }
        }
    }
}

/* Draw the vertices the title wrote straight into the pushbuffer.
 *
 * INLINE_ARRAY carries no offsets and no indices: the dwords between BEGIN and
 * END *are* the vertex buffer, packed in attribute order using the same
 * SET_VERTEX_DATA_ARRAY_FORMAT registers an ordinary array would use. So the
 * whole batch is describable as a vertex array whose base happens to be that
 * payload, which means synthesising the layout and handing it to the existing
 * path -- rather than a second copy of the topology and rasterisation code.
 *
 * The title's own attribute table is saved and put back: these offsets and
 * strides are ours, and it has not stopped using its.
 *
 * ponytail: each attribute is padded to a whole dword. That is exact for the
 * float and D3DCOLOR formats every inline batch actually uses; a packed
 * sub-dword attribute would need the unpadded layout.
 */
static void draw_inline_array(void)
{
    VertexAttr saved[NV_VERTEX_ATTRS];
    uint32_t off = 0, a, i, vsize, count;

    memcpy(saved, s_gpu.attr, sizeof saved);

    for (a = 0; a < NV_VERTEX_ATTRS; a++) {
        uint32_t bytes;
        if (!s_gpu.attr[a].size)
            continue;
        switch (s_gpu.attr[a].type) {
        case 0:  bytes = 4;                        break;  /* D3DCOLOR   */
        case 2:  bytes = 4 * s_gpu.attr[a].size;   break;  /* float      */
        case 4:  bytes = s_gpu.attr[a].size;       break;  /* ubyte norm */
        default: bytes = 4 * s_gpu.attr[a].size;   break;
        }
        s_gpu.attr[a].offset = off;
        off += (bytes + 3u) & ~3u;
    }
    vsize = off;
    if (!vsize)
        goto out;

    count = (s_gpu.inline_count * 4) / vsize;
    if (count < 3 || count > NV_MAX_INDICES)
        goto out;
    for (a = 0; a < NV_VERTEX_ATTRS; a++)
        if (s_gpu.attr[a].size)
            s_gpu.attr[a].stride = vsize;

    for (i = 0; i < count; i++)
        s_gpu.idx[i] = i;   /* (2.0.2: past 65535 vertices since the inline batch grew) */
    s_gpu.idx_count = count;

    s_gpu.inline_active = 1;
    draw_primitive();
    s_gpu.inline_active = 0;

out:
    memcpy(s_gpu.attr, saved, sizeof saved);
    s_gpu.idx_count = 0;
}

/* Draw the vertices SET_VERTEX3F/4F completed.
 *
 * Same trick as draw_inline_array: rather than a second copy of the topology
 * and rasterisation code, describe what was accumulated as an ordinary vertex
 * array and hand it to the existing path. The layout is ours and fixed, so
 * the attribute table is written out here rather than derived from the
 * title's format registers.
 *
 * The title's own table is saved and put back -- it has not stopped using it.
 *
 * ponytail: position, diffuse and texcoord0 only. That is what a 2D quad
 * carries and what this rasteriser samples; a second texcoord set or a normal
 * would need the D3D11 translator, not more slots here.
 */
static void draw_immediate(void)
{
    VertexAttr saved[NV_VERTEX_ATTRS];
    uint32_t i;

    if (s_gpu.imm_count < 3)
        return;

    memcpy(saved, s_gpu.attr, sizeof saved);
    memset(s_gpu.attr, 0, sizeof s_gpu.attr);
    /* Offsets are byte offsets into inline_buf here, not guest addresses --
     * fetch_attr reads them that way while inline_active is set, which is
     * also why 0 is a legal offset for position. */
    s_gpu.attr[0].type = 2; s_gpu.attr[0].size = 4;   /* position float4  */
    s_gpu.attr[0].offset = 0;
    s_gpu.attr[3].type = 0; s_gpu.attr[3].size = 4;   /* diffuse D3DCOLOR */
    s_gpu.attr[3].offset = 16;
    s_gpu.attr[9].type = 2; s_gpu.attr[9].size = 2;   /* texcoord0 float2 */
    s_gpu.attr[9].offset = 20;
    s_gpu.attr[0].stride = s_gpu.attr[3].stride = s_gpu.attr[9].stride =
        IMM_VERTEX_DWORDS * 4;

    for (i = 0; i < s_gpu.imm_count && i < NV_MAX_INDICES; i++)
        s_gpu.idx[i] = i;   /* (2.0.2: past 65535 vertices since the inline batch grew) */
    s_gpu.idx_count = i;

    /* fetch_attr bounds-checks against inline_count dwords. */
    s_gpu.inline_count = s_gpu.imm_count * IMM_VERTEX_DWORDS;
    s_gpu.inline_active = 1;
    draw_primitive();
    s_gpu.inline_active = 0;

    memcpy(s_gpu.attr, saved, sizeof saved);
    s_gpu.idx_count = 0;
    s_gpu.inline_count = 0;
}

/* A vertex is complete: append it in the layout draw_immediate describes. */
static void imm_emit_vertex(void)
{
    uint32_t at = s_gpu.imm_count * IMM_VERTEX_DWORDS;

    if (!s_gpu.prim || at + IMM_VERTEX_DWORDS > NV_MAX_INLINE)
        return;
    memcpy(&s_gpu.inline_buf[at],     s_gpu.imm_pos, 4 * sizeof(float));
    memcpy(&s_gpu.inline_buf[at + 4], &s_gpu.imm_diffuse, sizeof(uint32_t));
    memcpy(&s_gpu.inline_buf[at + 5], s_gpu.imm_tex, 2 * sizeof(float));
    s_gpu.imm_count++;
}

/* The immediate-mode writes. Returns 1 if `method` was one of them.
 *
 * Split out because it is a range test against five separate bases, and that
 * reads better than five more cases in an already long switch.
 */
static int imm_vertex_method(uint32_t method, uint32_t param)
{
    union { uint32_t u; float f; } v;
    v.u = param;

    if (method >= NV097_SET_VERTEX4F && method < NV097_SET_VERTEX4F + 16) {
        uint32_t c = (method - NV097_SET_VERTEX4F) / 4;
        s_gpu.imm_pos[c] = v.f;
        if (c == 3)                      /* w completes the vertex */
            imm_emit_vertex();
        return 1;
    }
    if (method >= NV097_SET_VERTEX3F && method < NV097_SET_VERTEX3F + 12) {
        uint32_t c = (method - NV097_SET_VERTEX3F) / 4;
        s_gpu.imm_pos[c] = v.f;
        if (c == 2) {                    /* z completes it, w is implicitly 1 */
            s_gpu.imm_pos[3] = 1.0f;
            imm_emit_vertex();
        }
        return 1;
    }
    if (method >= NV097_SET_VERTEX_DATA2F_M
            && method < NV097_SET_VERTEX_DATA2F_M + NV_VERTEX_ATTRS * 8) {
        uint32_t off = method - NV097_SET_VERTEX_DATA2F_M;
        if (off / 8 == 9)                /* attribute 9 is texture coord 0 */
            s_gpu.imm_tex[(off % 8) / 4] = v.f;
        return 1;
    }
    if (method >= NV097_SET_VERTEX_DATA4F_M
            && method < NV097_SET_VERTEX_DATA4F_M + NV_VERTEX_ATTRS * 16) {
        uint32_t off = method - NV097_SET_VERTEX_DATA4F_M;
        uint32_t attr = off / 16, c = (off % 16) / 4;
        if (attr == 0) {
            s_gpu.imm_pos[c] = v.f;
            if (c == 3)
                imm_emit_vertex();
        } else if (attr == 9 && c < 2) {
            s_gpu.imm_tex[c] = v.f;
        }
        return 1;
    }
    if (method >= NV097_SET_VERTEX_DATA4UB
            && method < NV097_SET_VERTEX_DATA4UB + NV_VERTEX_ATTRS * 4) {
        if ((method - NV097_SET_VERTEX_DATA4UB) / 4 == 3)   /* diffuse */
            s_gpu.imm_diffuse = param;
        return 1;
    }
    return 0;
}
volatile long long xbox_perf_wait_ticks;   /* (1.9.3) the title's time waiting on the GPU or the frame clock (QPC), for [PERF] */
/* the title's delay hook, at each sleep: 1 while it is one of its waits;
 * calls 5 ms apart or less make one wait */
/* (1.9.5) The game's frame thread -- the one that waits for its frames:
 * the time it spends in the kernel's sleeps and waits (xbox_PerfWaitBegin /
 * End, kernel_thread.c and kernel_sync.c) is what [PERF] calls waiting. The
 * old estimate (sleeps close together counted as one wait) took the game's
 * whole frame for a wait at high frame rates. */
volatile DWORD xbox_perf_game_tid;
void xbox_PerfWaitNote(int inwait)
{
    if (inwait) {   /* (the thread that waits for frames now: the loading screen's is another) */
        DWORD t = GetCurrentThreadId();
        if (t != xbox_perf_game_tid) {
            static int n;
            xbox_perf_game_tid = t;
            if (n++ < 8) fprintf(stderr, "  [PERF] the game's frame thread: %lu\n", (unsigned long)t);
        }
    }
}
volatile unsigned g_nv2a_flips;   /* frames presented, for the hang watchdog */
static uint32_t s_semaphore_offset;

/* D3D8 InsertCallback markers. The XDK writes the callback and its context as
 * the two parameters of method 0x1D8C (it borrows the clear-value registers as
 * scratch), then NO_OPERATION with parameter 6 (read callback) or 7 (write
 * callback, after WAIT_FOR_IDLE). On hardware that NOP traps into the D3D ISR,
 * which runs the callback. The executor runs on a host thread with no guest
 * stack, so it queues them and the kernel's timer thread -- the one that
 * already delivers the vblank ISR -- calls them (xbox_PbTakeCallback).
 * The Two Towers waits for exactly such a callback (0x000DFFA0) to set its
 * "GPU ready" flag before drawing anything. */
static uint32_t s_cb_scratch[2];
#define PB_CB_QUEUE 64
static volatile uint32_t s_cb_fn[PB_CB_QUEUE], s_cb_ctx[PB_CB_QUEUE];
static volatile LONG s_cb_head, s_cb_tail;
/* Signalled when a callback is queued; the timer thread waits on it. */
HANDLE g_pb_cb_wake;

int xbox_PbTakeCallback(uint32_t *fn, uint32_t *ctx)
{
    LONG head = s_cb_head;
    if (head == s_cb_tail)
        return 0;
    *fn = s_cb_fn[head];
    *ctx = s_cb_ctx[head];
    InterlockedExchange(&s_cb_head, (head + 1) % PB_CB_QUEUE);
    return 1;
}

/* (1.9.3) callbacks queued, not yet run (the GPU-wait watchdogs, twotowers_manual.c) */
int xbox_PbCallbacksPending(void) { return s_cb_head != s_cb_tail; }
static void pb_queue_callback(uint32_t fn, uint32_t ctx)
{
    LONG tail = s_cb_tail, next = (tail + 1) % PB_CB_QUEUE;
    if (!fn || next == s_cb_head)
        return;
    s_cb_fn[tail] = fn;
    s_cb_ctx[tail] = ctx;
    InterlockedExchange(&s_cb_tail, next);
}

/* A guest thread is about to sleep: if the GPU has reached a callback, run
 * it now (wake the timer thread) rather than up to a tick later. Only from a
 * wait -- running one the instant it is queued raced the D3D code still
 * finishing the kick on the queuing thread (it froze The Two Towers' load). */
volatile LONG g_pb_cb_poke;
void xbox_PbWakeIfPending(void)
{
    if (g_pb_cb_wake && s_cb_head != s_cb_tail) {
        if (!g_pb_cb_poke) { g_pb_cb_poke = 1; SetEvent(g_pb_cb_wake); }
    }
}
static uint32_t s_semaphore_dma;      /* NV097_SET_CONTEXT_DMA_SEMAPHORE (0x01A4) handle */

/* Resolve a context-DMA object handle to the physical address its object
 * starts at, the way the hardware does: hash table (RAMHT) entry -> instance
 * in RAMIN -> DMA object. NV2A register space is ordinary guest memory in this
 * runtime, so RAMIN (0xFD700000) holds exactly what the title's D3D wrote
 * there. Returns 0 when the handle is not found.
 *
 * The RAMHT is scanned rather than hashed: it is small, lookups happen only
 * when a context DMA is bound, and a scan cannot get the hash wrong. Layout
 * (xemu nv2a): NV_PFIFO_RAMHT (PFIFO + 0x210) bits 4-8 base in 4 KB units,
 * bits 16-17 size as 4 KB << n; 8-byte entries {handle, context}, instance
 * address = (context & 0xFFFF) << 4; DMA object {flags, limit, frame},
 * base = (frame & ~0xFFF) | ((flags >> 20) & 0xFFF). */
static uint32_t dma_object_base(uint32_t handle)
{
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    const uint32_t ramin = 0xFD700000u;
    uint32_t reg = *(const volatile uint32_t *)(mem + 0xFD002210u);
    uint32_t base = ((reg >> 4) & 0x1Fu) << 12;
    uint32_t size = 0x1000u << ((reg >> 16) & 3u);
    uint32_t i;

    if (!reg) {                       /* not programmed: scan the low 64 KB */
        base = 0;
        size = 0x10000u;
    }
    for (i = 0; i + 8 <= size; i += 8) {
        uint32_t h = *(const volatile uint32_t *)(mem + ramin + base + i);
        uint32_t ctx = *(const volatile uint32_t *)(mem + ramin + base + i + 4);
        if (h == handle && ctx) {
            uint32_t inst = (ctx & 0xFFFFu) << 4;
            uint32_t flags = *(const volatile uint32_t *)(mem + ramin + inst);
            uint32_t frame = *(const volatile uint32_t *)(mem + ramin + inst + 8);
            return (frame & 0xFFFFF000u) | ((flags >> 20) & 0xFFFu);
        }
    }
    return 0;
}

/* The HUD in a frame wider than 4:3 keeps its shape (1.7: [Display] hud,
 * the F10 menu). "edges": each group of HUD pieces against the screen edge
 * it was drawn at -- a group entirely in the left half that reaches the
 * left third goes to the left edge, the same on the right, anything else
 * (a menu box across the middle, the centre's prompts) stays centred.
 * Groups are the 2D pieces of the frame before that touch or overlap
 * (a pause menu's frame, its text and its arrow are one group, so it is
 * never pulled apart). "centre": all of it in the 4:3 middle, as before.
 * x and the boxes in 640-wide units. */
#include "../video/gfx_menu.h"
#define HUD_MAXB 256
static float s_hud_box[HUD_MAXB][4];      /* this frame's 2D pieces: x0 x1 y0 y1 */
static int s_hud_nb;
static float s_hud_grp[HUD_MAXB][4];      /* the last frame's groups */
static int s_hud_ng;
/* a box (640x480 frame units, x0 x1 y0 y1) whose pieces stay out of the groups: centred, and never pulling other
 * pieces to the middle (a title's text drawn between its corner groups; set every frame, [4] = on) */
volatile float xbox_hud_excl[5];
volatile float xbox_hud_excl_more[4][5];   /* more such boxes (the co-op heroes' head markers) */
volatile float xbox_hud_right[5];   /* (1.9.8) a box whose pieces all go against the right edge together (co-op: the allies' and
                                     * bosses' icons moved under player 2's sword -- grouped piece by piece, a big icon was cut in half
                                     * or came and went as it slid) */
/* the co-op HUD's own pieces (head markers, aim dots, the respawn counter) told by their colour, not by an area: set every
 * frame (ARGB, 0 = unused), alpha ignored. They stay centred and out of the groups, and a game piece under one keeps its
 * place (with boxes, the enemy counter, Frodo's bar and the boss bar under a marker or a dot lost their edge, a playtest) */
volatile uint32_t xbox_hud_own_col[8];
/* Compact player swords: explicit left/right bands. World-space markers
 * (s_hud_own) retain their projected position even when crossing these bands. */
volatile float xbox_hud_edge_box[2][5];
/* (The128ReBits, split screen PD2) each player's HUD into his own view: the title sets, every frame, boxes of the
 * 640x480 frame (x0 x1 y0 y1) and how a 2D piece whose centre falls in one is moved (x' = [4]x + [5], y' = [4]y + [6];
 * [7] on), and black bars between the views (x0 x1 y0 y1, [4] on), with the time it set them (GetTickCount): older
 * than 250 ms means off (a menu, the results, a frame the title no longer draws in views). */
volatile float xbox_hud_split[8][8];
volatile float xbox_split_bars[4][5];
volatile unsigned xbox_hud_split_t;
static int hud_split_on(void) { unsigned t = xbox_hud_split_t; return t && (unsigned)GetTickCount() - t < 250u; }
static int hud_split_find(float cx, float cy)
{
    int i;
    for (i = 0; i < 8; i++) if (xbox_hud_split[i][7] != 0.0f && cx >= xbox_hud_split[i][0] && cx <= xbox_hud_split[i][1]
                                && cy >= xbox_hud_split[i][2] && cy <= xbox_hud_split[i][3]) return i;
    return -1;
}
static int s_hud_own;   /* this piece is one of them (hud_note, hud_wide_x) */
static unsigned s_hud_own_n, s_hud_own_fr;   /* (RECOMP_HUDOWNLOG: how many were seen) */
static int hud_is_own(uint32_t c)
{
    int i, s;
    for (i = 0; i < 8; i++) { uint32_t o = xbox_hud_own_col[i];
        if (!o) continue;
        for (s = 0; s < 2; s++) {   /* (either byte order: ARGB or ABGR) */
            uint32_t q = s ? ((o & 0xFF00FF00u) | ((o >> 16) & 0xFFu) | ((o & 0xFFu) << 16)) : o; int k, ok = 1;
            for (k = 0; k < 24 && ok; k += 8) { int d = (int)((c >> k) & 0xFFu) - (int)((q >> k) & 0xFFu); if (d < -1 || d > 1) ok = 0; }
            if (ok) return 1; } }
    return 0;
}
/* one of them, or a black piece on one (a text's drop shadow, drawn in black: told by its colour alone it was moved
 * as the game's pieces, a dark "P2" off its marker, observed); the shadow may come before its text: last frame's too */
static float s_own_box[2][16][4]; static int s_own_nb[2], s_own_cur;
static int hud_own_piece(uint32_t c, float x0, float x1, float y0, float y1)
{
    int f, i;
    if (hud_is_own(c)) {
        if (s_own_nb[s_own_cur] < 16) { float *b = s_own_box[s_own_cur][s_own_nb[s_own_cur]++]; b[0] = x0; b[1] = x1; b[2] = y0; b[3] = y1; }
        return 1; }
    if ((c & 0xFFu) > 0x20u || ((c >> 8) & 0xFFu) > 0x20u || ((c >> 16) & 0xFFu) > 0x20u) return 0;
    for (f = 0; f < 2; f++) for (i = 0; i < s_own_nb[f]; i++) { const float *b = s_own_box[f][i];
        if (fabsf(x0 - b[0]) <= 6.0f && fabsf(x1 - b[1]) <= 6.0f && fabsf(y0 - b[2]) <= 6.0f && fabsf(y1 - b[3]) <= 6.0f) return 1; }
    return 0;
}
static void hud_note(float x0, float x1, float y0, float y1)
{
    if (s_hud_own) { s_hud_own_n++; return; }
    { int i; float cx = (x0 + x1) * 0.5f, cy = (y0 + y1) * 0.5f;
      for (i = 0; i < 2; i++) if (xbox_hud_edge_box[i][4] && cx >= xbox_hud_edge_box[i][0] && cx <= xbox_hud_edge_box[i][1] && cy >= xbox_hud_edge_box[i][2] && cy <= xbox_hud_edge_box[i][3]) return; }
    if (xbox_hud_excl[4] != 0.0f) { float cx = 0.5f * (x0 + x1), cy = 0.5f * (y0 + y1);
        if (cx >= xbox_hud_excl[0] && cx <= xbox_hud_excl[1] && cy >= xbox_hud_excl[2] && cy <= xbox_hud_excl[3]) return; }
    {   float cx = 0.5f * (x0 + x1), cy = 0.5f * (y0 + y1); int i;
        for (i = 0; i < 4; i++) if (xbox_hud_excl_more[i][4] != 0.0f && cx >= xbox_hud_excl_more[i][0] && cx <= xbox_hud_excl_more[i][1]
                                    && cy >= xbox_hud_excl_more[i][2] && cy <= xbox_hud_excl_more[i][3]) return; }
    if (s_hud_nb < HUD_MAXB) { s_hud_box[s_hud_nb][0] = x0; s_hud_box[s_hud_nb][1] = x1; s_hud_box[s_hud_nb][2] = y0; s_hud_box[s_hud_nb][3] = y1; s_hud_nb++; }
}
static void hud_frame_end(void)
{
    s_own_cur ^= 1; s_own_nb[s_own_cur] = 0;   /* (hud_own_piece: this frame's become the last frame's) */
    {   static int lg = -1; if (lg < 0) lg = getenv("RECOMP_HUDOWNLOG") != NULL;
        if (lg && ++s_hud_own_fr >= 60) { fprintf(stderr, "[HUDOWN] %u co-op pieces in 60 frames (colours %08X %08X %08X %08X %08X)\n", s_hud_own_n,
            xbox_hud_own_col[0], xbox_hud_own_col[1], xbox_hud_own_col[2], xbox_hud_own_col[3], xbox_hud_own_col[4]); s_hud_own_fr = 0; s_hud_own_n = 0; } }
    const float gap = 10.0f;
    int i, j, n = s_hud_nb, merged = 1;
    float g[HUD_MAXB][4];
    memcpy(g, s_hud_box, sizeof(float) * 4 * (size_t)n);
    while (merged) {
        merged = 0;
        for (i = 0; i < n; i++)
            for (j = i + 1; j < n; j++)
                if (g[j][0] <= g[i][1] + gap && g[i][0] <= g[j][1] + gap && g[j][2] <= g[i][3] + gap && g[i][2] <= g[j][3] + gap) {
                    if (g[j][0] < g[i][0]) g[i][0] = g[j][0];
                    if (g[j][1] > g[i][1]) g[i][1] = g[j][1];
                    if (g[j][2] < g[i][2]) g[i][2] = g[j][2];
                    if (g[j][3] > g[i][3]) g[i][3] = g[j][3];
                    memcpy(g[j], g[n - 1], sizeof g[j]);
                    n--; j--; merged = 1;
                }
    }
    memcpy(s_hud_grp, g, sizeof(float) * 4 * (size_t)n);
    s_hud_ng = n;
    s_hud_nb = 0;
}
/* Where the last frame went in the window (fractions of the window: left,
 * top, width, height of the 640x480 picture) and its widening (1, or the
 * wide picture's width over 4:3 when the 2D was drawn narrowed to the
 * middle, hud_wide_x): for a title's mouse pointer (xbox_PresentMap). */
static volatile float s_present_map[5] = { 0, 0, 1, 1, 1 };
static void present_map_set(float x, float y, float w, float h, float k)
{
    s_present_map[0] = x; s_present_map[1] = y; s_present_map[2] = w; s_present_map[3] = h; s_present_map[4] = k;
}
void xbox_PresentMap(float m[5]) { int i; for (i = 0; i < 5; i++) m[i] = s_present_map[i]; }
static float hud_wide_x(float x, float cx, float cy, float kk)
{
    int centre = xbox_GfxGet(GFX_HUDPOS) == 1 || s_hud_own, i;
    if (!centre) for (i = 0; i < 2; i++) if (xbox_hud_edge_box[i][4] && cx >= xbox_hud_edge_box[i][0] && cx <= xbox_hud_edge_box[i][1] && cy >= xbox_hud_edge_box[i][2] && cy <= xbox_hud_edge_box[i][3])
        return i ? 640.0f - (640.0f - x) / kk : x / kk;
    /* a piece in one of the excluded boxes stays centred, also inside an edge group's box (a co-op head marker
     * beside player 2's ammo counter had its "2" pulled to the edge, observed) */
    if (xbox_hud_excl[4] != 0.0f && cx >= xbox_hud_excl[0] && cx <= xbox_hud_excl[1] && cy >= xbox_hud_excl[2] && cy <= xbox_hud_excl[3]) centre = 1;
    for (i = 0; i < 4 && !centre; i++)
        if (xbox_hud_excl_more[i][4] != 0.0f && cx >= xbox_hud_excl_more[i][0] && cx <= xbox_hud_excl_more[i][1] && cy >= xbox_hud_excl_more[i][2] && cy <= xbox_hud_excl_more[i][3]) centre = 1;
    if (!centre && xbox_hud_right[4] != 0.0f && cx >= xbox_hud_right[0] && cx <= xbox_hud_right[1] && cy >= xbox_hud_right[2] && cy <= xbox_hud_right[3])
        return 640.0f - (640.0f - x) / kk;
    if (!centre)
        for (i = 0; i < s_hud_ng; i++) {
            const float *b = s_hud_grp[i];
            if (cx < b[0] - 1 || cx > b[1] + 1 || cy < b[2] - 1 || cy > b[3] + 1) continue;
            if (b[1] <= 320.0f && b[0] < 640.0f / 3.0f) return x / kk;
            if (b[0] >= 320.0f && b[1] > 640.0f * 2.0f / 3.0f) return 640.0f - (640.0f - x) / kk;
            break;
        }
    return 320.0f + (x - 320.0f) / kk;
}

/* an overlay quad's x: its version's bit 31 keeps it to the left edge, bit 30 to the right (the co-op rings: their
 * centres fall in no group of the 2D, and centred they stood away from their gauges); otherwise as the 2D (hud_wide_x) */
static float ovl_wide_x(float x, float cx, float cy, float kk, unsigned ver)
{
    if (xbox_GfxGet(GFX_HUDPOS) != 1) {
        if (ver & 0x80000000u) return x / kk;
        if (ver & 0x40000000u) return 640.0f - (640.0f - x) / kk;
    }
    return hud_wide_x(x, cx, cy, kk);
}

/* For a title's pointer: how the 2D at (cx, cy) was placed in the last wide
 * frame -- 0 narrowed about the middle, 1 kept to the left edge, 2 to the
 * right edge (hud_wide_x) -- and the narrowing (1 when not wide). */
int xbox_HudWidePlace(float cx, float cy, float *k)
{
    int centre = xbox_GfxGet(GFX_HUDPOS) == 1, i;
    *k = s_present_map[4];
    if (*k <= 1.001f || centre) return 0;
    for (i = 0; i < s_hud_ng; i++) {
        const float *b = s_hud_grp[i];
        if (cx < b[0] - 1 || cx > b[1] + 1 || cy < b[2] - 1 || cy > b[3] + 1) continue;
        if (b[1] <= 320.0f && b[0] < 640.0f / 3.0f) return 1;
        if (b[0] >= 320.0f && b[1] > 640.0f * 2.0f / 3.0f) return 2;
        break;
    }
    return 0;
}

#include "nv2a_sw3d.inc"
#if defined(_WIN32)
#include "nv2a_d3d11.inc"
#else
#include "nv2a_gl.inc"
static void gpu_mb_flush(void) { }
/* (co-op) the head markers' depth probe is answered by the Direct3D 11
 * renderer only (nv2a_d3d11.inc): here no results come (xbox_zprobe_seq
 * stays 0) and the markers are drawn undimmed */
volatile float xbox_zprobe_req[4][2];
volatile int xbox_zprobe_n;
volatile float xbox_zprobe_res[4];
volatile unsigned xbox_zprobe_seq;
#endif

static FILE *s_cap_fp;
static void cap_on_flip(void);

/* NV062 (context surfaces 2D, subchannel 3) and NV09F (image blit,
 * subchannel 2), as the XDK's D3D binds them: CopyRects. The Two Towers
 * copies part of the back buffer into a texture for its heat-haze pass;
 * without the copy the pass drew black boxes. */
static struct { uint32_t fmt, pitch, src, dst, in, out; } s_blit;
static int blit_method(uint32_t subch, uint32_t method, uint32_t param)
{
    if (subch == 3) {
        switch (method) {
        case 0x0300: s_blit.fmt = param; return 1;
        case 0x0304: s_blit.pitch = param; return 1;
        case 0x0308: s_blit.src = param; return 1;
        case 0x030C: s_blit.dst = param; return 1;
        default: return 0;
        }
    }
    switch (method) {
    case 0x0300: s_blit.in = param; return 1;
    case 0x0304: s_blit.out = param; return 1;
    case 0x0308: {
        uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
        uint32_t w = param & 0xFFFF, h = param >> 16;
        uint32_t ix = s_blit.in & 0xFFFF, iy = s_blit.in >> 16;
        uint32_t ox = s_blit.out & 0xFFFF, oy = s_blit.out >> 16;
        uint32_t sp = s_blit.pitch & 0xFFFF, dp = s_blit.pitch >> 16;
        uint32_t bpp = (s_blit.fmt == 0x1 || s_blit.fmt == 0x2 || s_blit.fmt == 0x4) ? 2 : (s_blit.fmt == 0x0 ? 1 : 4);
        uint32_t sb = dma_resolve(s_blit.src), db = dma_resolve(s_blit.dst), r;
        {
            static int shown;
            if (shown++ < 20)
                fprintf(stderr, "  [BLIT] fmt %X pitch %08X src %08X dst %08X in %08X out %08X size %08X\n",
                        s_blit.fmt, s_blit.pitch, s_blit.src, s_blit.dst, s_blit.in, s_blit.out, param);
        }
        if (!w || !h || !sp || !dp || !s_blit.fmt) return 1;
        if (gpu_on() && gpu_blit(sb, db, ix, iy, ox, oy, w, h, dp, bpp)) return 1;
        sw3d_zeta_sync_base(sb);
        if (surface_write_refused(db + oy * dp, h * dp, "blit")) return 1;
        for (r = 0; r < h; r++)
            memmove(mem + db + (size_t)(oy + r) * dp + ox * bpp,
                    mem + sb + (size_t)(iy + r) * sp + ix * bpp, (size_t)w * bpp);
        gpu_note_write(db + oy * dp, h * dp);
        return 1;
    }
    default: return 0;
    }
}
/* (1.9.4) The frame-rate limit at the picture's going out: the title's
 * frame wait (twotowers_manual.c) paces play, but its menus draw without
 * waiting for anything -- over a thousand frames a second unlocked. Here
 * no frame goes out sooner than the limit's period after the last, in
 * menus and play alike; the title sets the rate (0: no limit). */
volatile int xbox_frame_cap_hz;
static void frame_limit(void)
{
    extern void xbox_precise_wait_until(LONGLONG deadline);
    static LARGE_INTEGER f; static LONGLONG next;
    LARGE_INTEGER n;
    LONGLONG period;
    int hz = xbox_frame_cap_hz;
    static int force = -1;   /* testing: RECOMP_FRAME_CAP=<n> */
    if (force < 0) { const char *e = getenv("RECOMP_FRAME_CAP"); force = e ? atoi(e) : 0; }
    if (force > 0) hz = force;
    if (hz <= 0) { next = 0; return; }
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    period = f.QuadPart / hz;
    QueryPerformanceCounter(&n);
    if (!next || n.QuadPart - next > period * 4 || next - n.QuadPart > period * 4) next = n.QuadPart;   /* (a pause, or the rate changed) */
    if (n.QuadPart < next) xbox_precise_wait_until(next);
    next += period;
}
void nv2a_pb_exec_method(uint32_t subch, uint32_t method, uint32_t param);
/* (1.9.5) What changed since the last draw (sw3d_batch reads and clears it):
 * nothing -- only the next draw's vertices arrived --, only vertex-program
 * constants, or other state / an action (a clear, a flip, a fence, a blit).
 * A register written with the value it already has changes nothing. */
/* (1.9.5) returns whether a register or action changed (the gathered draws
 * must go out first): read back from s_chg, the byte just written there
 * stalled every method */
static int pb_note_change1(uint32_t subch, uint32_t method, uint32_t param)
{
    uint32_t mi;
    int chg = 0;
    if (subch != 0) { s_chg |= CHG_STATE | CHG_ACTION; GRP_SET(GRP_OTHER); return 1; }
    switch (method) {
    case 0x17FC: case 0x1800: case 0x1808: case 0x1810: case 0x1818:   /* BEGIN_END, the draw's indices / vertices */
    case 0x1EA4: case 0x1E9C:                                            /* constant / program load positions */
        return 0;
    case 0x0100: case 0x0110: case 0x0120: case 0x0124: case 0x0128: case 0x012C: case 0x0130:   /* NOP (callbacks), flips */
    case 0x01A4: case 0x1D6C: case 0x1D70: case 0x1D94:                 /* semaphore, clear */
    case 0x1710: case 0x1714:                                            /* vertex cache invalidation */
        s_chg |= CHG_STATE | CHG_ACTION; GRP_SET(GRP_OTHER);
        return 1;
    default: break;
    }
    if (method >= 0x0B80 && method < 0x0C00) {                          /* a constant's component */
        if (s_3d.c_load >= VP_CONSTS || memcmp(&s_3d.c[s_3d.c_load][s_3d.c_comp], &param, 4)) { s_chg |= CHG_CONST; s_vpc_dirty = 1; }
        return 0;
    }
    if (method >= 0x0B00 && method < 0x0B80) {                          /* a program word */
        if (s_3d.load_slot >= VP_SLOTS || s_3d.prog[s_3d.load_slot][s_3d.load_word] != param) { s_chg |= CHG_STATE; s_vp_gen++; return 1; }
        return 0;
    }
    if ((method == 0x1EA0 || method == 0x1E94) && s_mlast[method >> 2] != param) s_vp_gen++;   /* program start, mode */
    if ((method >= 0x1500 && method < 0x1540) || (method >= 0x1880 && method < 0x1B00)) { s_chg |= CHG_STATE; GRP_SET(GRP_OTHER); return 1; }   /* immediate vertices */
    mi = (method >> 2) & 0x7FF;
    if (s_mlast[mi] != param || !(s_mseen[mi >> 5] & (1u << (mi & 31)))) {
        s_mlast[mi] = param; s_mseen[mi >> 5] |= 1u << (mi & 31); s_chg |= CHG_STATE; GRP_SET(grp_of(method));
        chg = 1;
        {   /* testing: RECOMP_CHG_HIST=1 -- which registers change between draws, every 5 s */
            static int on = -1; static unsigned cnt[0x800]; static DWORD t;
            if (on < 0) on = getenv("RECOMP_CHG_HIST") != NULL;
            if (on) {
                cnt[mi]++;
                if (GetTickCount() - t > 5000) {
                    int k, j;
                    t = GetTickCount();
                    for (k = 0; k < 24; k++) {
                        int b = -1;
                        for (j = 0; j < 0x800; j++) if (cnt[j] && (b < 0 || cnt[j] > cnt[b])) b = j;
                        if (b < 0) break;
                        fprintf(stderr, "  [CHGHIST] %04X %u\n", b * 4, cnt[b]);
                        cnt[b] = 0;
                    }
                    memset(cnt, 0, sizeof cnt);
                }
            }
        }
    }
    return chg;
}
/* (1.9.3) A run of INLINE_ARRAY words from the render thread's ring, in one
 * piece: what nv2a_pb_exec_method does with each, without going through
 * every other method's checks first. Capturing, or verbose: one at a time. */
static void nv2a_pb_exec_inline_(const uint32_t *w, uint32_t n)
{
    uint32_t room;
    static int hist = -1;
    if (hist < 0) hist = getenv("RECOMP_METHOD_HIST") != NULL;
    if (s_cap_fp || hist) {
        uint32_t i;
        for (i = 0; i < n; i++) nv2a_pb_exec_method(0, NV097_INLINE_ARRAY, w[i]);
        return;
    }
#if defined(_WIN32)
    g_cnt_rt += n;
#endif
    if (!s_gpu.prim) return;
    room = NV_MAX_INLINE - s_gpu.inline_count;
    if (n > room) {
        static int lg = -1; static unsigned lost, nb; static DWORD t0;
        if (lg < 0) lg = getenv("RECOMP_INLINE_LOG") != NULL;
        if (lg) { lost += n - room; nb++; if (GetTickCount() - t0 > 1000u) { fprintf(stderr, "  [INLINE] %u batches past %u dwords: %u dwords lost\n", nb, (unsigned)NV_MAX_INLINE, lost); fflush(stderr); t0 = GetTickCount(); lost = nb = 0; } }
        n = room;
    }
    rt_copy(&s_gpu.inline_buf[s_gpu.inline_count], w, (size_t)n * 4);
    s_gpu.inline_count += n;
}
static int s_mhist_on = -1;
/* (1.9.5) A recorded method run (nv2a_pb_scan.c): word i of it is the
 * method's i-th (the same method each time when it does not increment); at
 * is where this piece starts in the run (a run can wrap the ring). */
#define PB_METH_HDR_ 0xFFF00000u
void nv2a_pb_exec_block(uint32_t hdr, const uint32_t *w, uint32_t n, uint32_t at)
{
    uint32_t subch = (hdr >> 16) & 7u, method = hdr & 0xFFFFu, i;
    if ((hdr & 0x00080000u) && subch == 0 && method == NV097_ARRAY_ELEMENT16 && !s_cap_fp && s_mhist_on == 0) {
        /* (1.9.5) a draw's 16-bit indices, two to a word -- most of the
         * commands in a busy scene: added in one go instead of each word
         * going through every method's checks (nothing else to do for them:
         * pb_note_change ignores them, sw3d_method does not take them) */
        PT_T0(t0);
#if defined(_WIN32)
        g_cnt_rt += n;
#endif
        if (s_gpu.prim) {
            uint32_t k = s_gpu.idx_count, room = k <= NV_MAX_INDICES ? (NV_MAX_INDICES - k) / 2 : 0, m = n < room ? n : room;
            uint32_t *d = &s_gpu.idx[k];
            for (i = 0; i < m; i++) { d[2 * i] = w[i] & 0xFFFFu; d[2 * i + 1] = w[i] >> 16; }
            s_gpu.idx_count = k + 2 * m;
        }
        PT_ADD(PT_INDICES, t0);
        return;
    }
    if (hdr & 0x00080000u) { for (i = 0; i < n; i++) nv2a_pb_exec_method(subch, method, w[i]); }
    else { for (i = 0; i < n; i++) nv2a_pb_exec_method(subch, method + (at + i) * 4, w[i]); }
}
/* (1.9.5) A run of vertex-program constant words from the render thread's
 * ring, in one piece (nv2a_pb_scan.c records SetVertexShaderConstant's
 * words so). */
static void nv2a_pb_exec_consts_(const uint32_t *w, uint32_t n)
{
    uint32_t i;
    if (s_cap_fp || s_mhist_on != 0) {
        for (i = 0; i < n; i++) nv2a_pb_exec_method(0, 0x0B80, w[i]);
        return;
    }
#if defined(_WIN32)
    g_cnt_rt += n;
#endif
    if (s_3d.c_load < VP_CONSTS) {   /* (the words fill the constants in order: compared and stored as one) */
        uint32_t at = (uint32_t)s_3d.c_load * 4 + (uint32_t)s_3d.c_comp, m = VP_CONSTS * 4 - at;
        float *c = &s_3d.c[0][0] + at;
        if (m > n) m = n;
        if (memcmp(c, w, (size_t)m * 4)) { rt_copy(c, w, (size_t)m * 4); s_chg |= CHG_CONST; s_vpc_dirty = 1; }
        at += m;
        s_3d.c_load = at / 4; s_3d.c_comp = at % 4;
    }
    (void)i;
}
/* (1.9.5) A stretch of the pushbuffer as recorded (PB_RAW_HDR in
 * nv2a_pb_scan.c): taken apart here the way the recorder used to before
 * copying -- inline vertices, constants and other runs in one piece each */
void nv2a_pb_exec_inline(const uint32_t *w, uint32_t n);
void nv2a_pb_exec_consts(const uint32_t *w, uint32_t n);
void nv2a_pb_exec_raw(const uint32_t *w, uint32_t n)
{
    uint32_t i = 0;
    while (i < n) {
        uint32_t h = w[i++], count = (h >> 18) & 0x7FFu, subch = (h >> 13) & 7u, method = h & 0x1FFCu, k;
        int noninc = (h & 0xE0000000u) == 0x40000000u;
        const uint32_t *p = &w[i];
        if (count > n - i) count = n - i;   /* (cannot happen: whole methods are recorded) */
        i += count;
        if (!count) continue;
        if (count > 1) {
            if (noninc && subch == 0 && method == 0x1818u) { nv2a_pb_exec_inline(p, count); continue; }
            if (subch == 0 && (method & ~0x7Fu) == 0x0B80u && (noninc || method + count * 4 <= 0x0C00u)) { nv2a_pb_exec_consts(p, count); continue; }
            nv2a_pb_exec_block(PB_METH_HDR_ | ((uint32_t)noninc << 19) | (subch << 16) | method, p, count, 0);
            continue;
        }
        for (k = 0; k < count; k++) nv2a_pb_exec_method(subch, noninc ? method : method + k * 4, p[k]);
    }
}
/* (1.9.5) timed for the log's [PERFRT] line */
void nv2a_pb_exec_inline(const uint32_t *w, uint32_t n) { PT_T0(t0); nv2a_pb_exec_inline_(w, n); PT_ADD(PT_INLINE, t0); }
void nv2a_pb_exec_consts(const uint32_t *w, uint32_t n) { PT_T0(t0); nv2a_pb_exec_consts_(w, n); PT_ADD(PT_CONSTS, t0); }
void nv2a_pb_exec_method(uint32_t subch, uint32_t method, uint32_t param)
{
#if defined(_WIN32)
    g_cnt_rt++;
#endif
    /* (1.9.5) The vertex-program constants -- most of the commands in a busy
     * scene (every character's bone matrices, a few hundred thousand words a
     * frame) -- stored at once, without every other method's checks first. */
    if (subch == 0 && (method & ~0x7Fu) == 0x0B80 && !s_cap_fp && s_mhist_on == 0) {
        if (s_3d.c_load < VP_CONSTS) {
            float *c = &s_3d.c[s_3d.c_load][s_3d.c_comp];
            if (memcmp(c, &param, 4)) { memcpy(c, &param, 4); s_chg |= CHG_CONST; s_vpc_dirty = 1; }
            if (++s_3d.c_comp == 4) { s_3d.c_comp = 0; s_3d.c_load++; }
        } else s_chg |= CHG_CONST;
        return;
    }
    {   /* testing: RECOMP_METHOD_HIST=1 -- the most common methods, every 5 s */
        static unsigned cnt[8][2048]; static DWORD t;
        int on;
        if (s_mhist_on < 0) s_mhist_on = getenv("RECOMP_METHOD_HIST") != NULL;
        on = s_mhist_on;
        if (on) {
            cnt[subch & 7][(method >> 2) & 2047]++;
            if (GetTickCount() - t > 5000) {
                int k, best[16] = {0}, bs[16] = {0}, b; unsigned i, j;
                t = GetTickCount();
                for (k = 0; k < 16; k++) {
                    unsigned bv = 0; best[k] = -1;
                    for (i = 0; i < 8; i++) for (j = 0; j < 2048; j++) {
                        int taken = 0;
                        for (b = 0; b < k; b++) if (best[b] == (int)j && bs[b] == (int)i) taken = 1;
                        if (!taken && cnt[i][j] > bv) { bv = cnt[i][j]; best[k] = (int)j; bs[k] = (int)i; }
                    }
                    if (best[k] < 0) break;
                    fprintf(stderr, "  [MHIST] %u:%04X %u\n", bs[k], best[k] * 4, bv);
                }
                memset(cnt, 0, sizeof cnt);
            }
        }
    }
    static int inited;
    if (s_cap_fp) {
        uint32_t r[3] = { subch, method, param };
        fwrite(r, sizeof r, 1, s_cap_fp);
    }
    if (!inited) {
        inited = 1;
        s_gpu.min_x = s_gpu.min_y = 1e30f;
        s_gpu.max_x = s_gpu.max_y = -1e30f;
    }
    /* Bring-up: the first parameters each surface method carries. A wrong
     * pitch or clip is indistinguishable from a method never arriving unless
     * the values are visible. */
    static int verbose = -1;
    if (verbose < 0) verbose = getenv("RECOMP_PB_EXEC_VERBOSE") != NULL;
    if (verbose) {
        static int shown[8];
        int slot = -1;
        switch (method) {
        case NV097_SET_SURFACE_CLIP_HORIZONTAL: slot = 0; break;
        case NV097_SET_SURFACE_CLIP_VERTICAL:   slot = 1; break;
        case NV097_SET_SURFACE_FORMAT:          slot = 2; break;
        case NV097_SET_SURFACE_PITCH:           slot = 3; break;
        case NV097_SET_SURFACE_COLOR_OFFSET:    slot = 4; break;
        case NV097_SET_COLOR_CLEAR_VALUE:       slot = 5; break;
        case NV097_CLEAR_SURFACE:               slot = 6; break;
        default: break;
        }
        if (slot >= 0 && shown[slot]++ < 4)
            fprintf(stderr, "  [GPU] subch %u method 0x%04X param 0x%08X\n",
                    subch, method, param);
    }

    if (pb_note_change1(subch, method, param)) gpu_mb_flush();   /* (the gathered draws go out before anything else changes) */
    if (subch == 2 || subch == 3) {        /* D3D's CopyRects: image blit + 2D surfaces */
        if (blit_method(subch, method, param))
            return;
    }
    if (subch != 0) {                      /* 3D class lives on subchannel 0 */
        note_unhandled(method, param);
        return;
    }
    if (sw3d_method(method, param))
        return;
    if (method == NV097_ARRAY_ELEMENT32) {
        if (s_gpu.prim && s_gpu.idx_count < NV_MAX_INDICES)
            s_gpu.idx[s_gpu.idx_count++] = param;
        return;
    }
    switch (method) {
    case NV097_SET_SURFACE_CLIP_HORIZONTAL:
        s_gpu.clip_x = param & 0xFFFF;
        s_gpu.clip_w = (param >> 16) & 0xFFFF;
        break;
    case NV097_SET_SURFACE_CLIP_VERTICAL:
        s_gpu.clip_y = param & 0xFFFF;
        s_gpu.clip_h = (param >> 16) & 0xFFFF;
        break;
    case NV097_SET_SURFACE_FORMAT:
        s_gpu.format = param;
        break;
    case NV097_SET_SURFACE_PITCH:
        s_gpu.pitch = param & 0xFFFF;      /* colour pitch; zeta is the top half */
        break;
    case NV097_SET_SURFACE_COLOR_OFFSET:
        s_gpu.color_offset = param;
        break;
    case NV097_SET_COLOR_CLEAR_VALUE:
        s_gpu.clear_color = param;
        s_cb_scratch[1] = param;           /* also the D3D callback context */
        break;
    case NV097_SET_BLEND_ENABLE:
        s_gpu.blend_enable = param;
        break;
    case NV097_SET_BLEND_FUNC_SFACTOR:
        s_gpu.blend_sfactor = param;
        break;
    case NV097_SET_BLEND_FUNC_DFACTOR:
        s_gpu.blend_dfactor = param;
        break;
    case NV097_CLEAR_SURFACE:
        if (gpu_on()) { gpu_clear(param); break; }
        if (param & 1)
            sw3d_zbuf_clear();
        if (param & 2)
            sw3d_sbuf_clear();
        clear_surface(param);
        break;

    case NV097_SET_BEGIN_END:
        if (param) {
            sw3d_zeta_sync();
            s_gpu.prim = param;
            s_gpu.idx_count = 0;
            s_gpu.inline_count = 0;
            s_gpu.imm_count = 0;
        } else {
            /* Three ways a batch can have arrived, and only one is in use at
             * a time: vertices completed by SET_VERTEX4F, a payload written
             * with INLINE_ARRAY, or indices into the title's own arrays. */
            if (s_gpu.imm_count)
                draw_immediate();
            else if (s_gpu.inline_count)
                draw_inline_array();
            else
                draw_primitive();
            s_gpu.prim = 0;
            s_gpu.inline_count = 0;
            s_gpu.imm_count = 0;
        }
        break;

    case NV097_INLINE_ARRAY:
        /* Vertex data, not a pointer to it. Buffered rather than decoded here
         * because the format is only fully known at END. */
        if (s_gpu.prim && s_gpu.inline_count < NV_MAX_INLINE)
            s_gpu.inline_buf[s_gpu.inline_count++] = param;
        break;

    case NV097_DRAW_ARRAYS: {
        /* The method this title actually draws with, and the reason the
         * executor reported zero draws while geometry was being submitted the
         * whole time: BEGIN_END arrived, END arrived, and in between came a
         * run description rather than the index list the draw path wanted, so
         * every batch ended with idx_count == 0 and was dropped in silence.
         *
         * Expanded into indices because that is what the rasteriser consumes,
         * and an implicit run is just the indices start..start+count-1. */
        uint32_t start = param & 0x00FFFFFFu;
        uint32_t count = ((param >> 24) & 0xFFu) + 1u;
        uint32_t i;

        if (!s_gpu.prim)
            break;
        for (i = 0; i < count && s_gpu.idx_count < NV_MAX_INDICES; i++)
            s_gpu.idx[s_gpu.idx_count++] = start + i;
        break;
    }

    case NV097_ARRAY_ELEMENT16:
        /* Two 16-bit indices per parameter word. */
        if (s_gpu.prim && s_gpu.idx_count + 2 <= NV_MAX_INDICES) {
            s_gpu.idx[s_gpu.idx_count++] = param & 0xFFFF;
            s_gpu.idx[s_gpu.idx_count++] = param >> 16;
        }
        break;
    case NV097_SET_TEXTURE_OFFSET:
        /* A texture offset is a DMA-object offset, exactly like a surface or a
         * vertex array offset -- physical, and reachable only through the
         * contiguous window when it names contiguous memory. */
        s_gpu.tex.offset = dma_resolve(param);
        record_tex_reg(method, param);
        break;

    /* Back-end semaphore: the GPU's "I have consumed the pushbuffer up to
     * here" report. The XDK D3D8 kickoff writes SET_SEMAPHORE_OFFSET once
     * and BACK_END_WRITE_SEMAPHORE_RELEASE with a rising time stamp at every
     * kickoff, then waits for space in the pushbuffer by spinning on that
     * dword (The Two Towers: D3D 0x0011A9E0 polling 0x80388000). Without the
     * write the time never advances and the title spins forever right after
     * device creation, with PUT == GET. The semaphore DMA object covers
     * physical memory, so the offset resolves like any other DMA offset. */
    case 0x02DC: /* (split screen) SET_WINDOW_CLIP_HORIZONTAL[7]: x | w << 16, kept until the vertical half */
        s_split_hx = param;
        break;
    case 0x02FC: { /* (split screen) SET_WINDOW_CLIP_VERTICAL[7]: y | h << 16, the view's rectangle complete */
        static int off = -1;
        int on;
        if (off < 0) off = getenv("RECOMP_NOSPLITVP") != NULL;
        on = !off && (s_split_hx >> 16) && (param >> 16);
        gpu_mb_flush();
        s_split_vp[0] = s_split_hx & 0xFFFF; s_split_vp[2] = s_split_hx >> 16;
        s_split_vp[1] = param & 0xFFFF;      s_split_vp[3] = param >> 16;
        s_split_vp_on = on;
        { static int lg = -1, k; if (lg < 0) lg = getenv("RECOMP_SPLITVP_LOG") != NULL;
          if (lg && k++ < 40) fprintf(stderr, "  [SPLITVP] rect %u %u %u %u on %d (surface clip %u %u %u %u)\n", s_split_vp[0], s_split_vp[1],
                                       s_split_vp[2], s_split_vp[3], on, s_gpu.clip_x, s_gpu.clip_y, s_gpu.clip_w, s_gpu.clip_h); }
        break;
    }
    case 0x1D8C: /* scratch: D3D callback address (ZSTENCIL_CLEAR_VALUE) */
        s_cb_scratch[0] = param;
        break;
    case 0x0100: /* NV097_NO_OPERATION: 6/7 = D3D read/write callback trap */
        if ((param & 0xFFFF0000u) == 0x7A6C0000u) { s_tc_tag = param & 0xFFFFu; break; }   /* (2.0.4) the title's mark: whose draw this is (textures_custom's folders) */
        if (param == 5) {
            /* D3D's "wait for the GPU" trap (BlockOnTime falls back to it
             * when the pushbuffer is nearly full or a resource is busy):
             * the D3D ISR answers it by setting an event in the device and
             * the CPU sleeps on that event. Queued like a callback; the
             * kernel side knows where the event is. */
            pb_queue_callback(0xFFFFFFFFu, 5);
            if (getenv("RECOMP_PB_EXEC_VERBOSE"))
                fprintf(stderr, "  [GPU] NOP 5 (D3D idle trap) queued\n");
        }
        if (param == 6 || param == 7) {
            pb_queue_callback(s_cb_scratch[0], s_cb_scratch[1]);
            if (getenv("RECOMP_PB_EXEC_VERBOSE"))
                fprintf(stderr, "  [GPU] D3D callback 0x%08X(0x%08X) queued\n",
                        s_cb_scratch[0], s_cb_scratch[1]);
        }
        break;
    case 0x01A4: /* NV097_SET_CONTEXT_DMA_SEMAPHORE (0x01A8 is REPORT) */
        s_semaphore_dma = param;
        break;
    case 0x1D6C: /* NV097_SET_SEMAPHORE_OFFSET */
        if (getenv("RECOMP_SEM_TRACE") && param != s_semaphore_offset)
            fprintf(stderr, "  [GPU] semaphore offset 0x%08X\n", param);
        s_semaphore_offset = param;
        break;
    case 0x1D70: { /* NV097_BACK_END_WRITE_SEMAPHORE_RELEASE */
        uint32_t va = dma_resolve(dma_object_base(s_semaphore_dma) + s_semaphore_offset);
        uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
        if (va && !surface_hits_image(va, 4))
            *(volatile uint32_t *)(mem + va) = param;
        if (getenv("RECOMP_PB_EXEC_VERBOSE") || getenv("RECOMP_SEM_TRACE"))
            fprintf(stderr, "  [GPU] semaphore release 0x%08X -> 0x%08X (dma 0x%X base 0x%08X + 0x%08X)\n",
                    param, va, s_semaphore_dma, dma_object_base(s_semaphore_dma), s_semaphore_offset);
        break;
    }

    case NV097_SET_FLIP_READ:
        s_gpu.flip_read = param;
        return;

    case NV097_SET_FLIP_WRITE:
        s_gpu.flip_write = param;
        return;

    case NV097_SET_FLIP_MODULO:
        s_gpu.flip_modulo = param;
        return;

    case NV097_FLIP_INCREMENT_WRITE:
        s_gpu.flip_write = s_gpu.flip_modulo
                         ? (s_gpu.flip_write + 1) % s_gpu.flip_modulo
                         : s_gpu.flip_write + 1;
        s_gpu.flips++;
        return;

    case NV097_FLIP_STALL:
        cap_on_flip();
        /* The stall ends when the buffer being read is the one just finished.
         * There is no scanout here to wait for, so that is now. */
        s_gpu.flip_read = s_gpu.flip_write;
        /* And this is a completed swap, which is what a title's own swap
         * counter counts -- see xbox_Nv2aFrameCounterFlip. */
        xbox_Nv2aFrameCounterFlip();
        g_nv2a_flips++;
        if (!getenv("RECOMP_NO_FPS_LOG")) {
            /* Once a second: frames presented, and how much sound the APU
             * produced in the same time (187 periods = real time). If the
             * second falls behind, the title's timing (Bink) slows with it. */
            extern volatile unsigned g_apu_periods;
            static DWORD t0; static unsigned nf, ap0;
            DWORD now = GetTickCount();
            static LARGE_INTEGER qf, ql; static unsigned hist[4];   /* frame times: <=20, <=37, <=54, more ms */
            LARGE_INTEGER qn;
            if (!qf.QuadPart) QueryPerformanceFrequency(&qf);
            QueryPerformanceCounter(&qn);
            if (ql.QuadPart) {
                double ms = (double)(qn.QuadPart - ql.QuadPart) * 1000.0 / (double)qf.QuadPart;
                hist[ms <= 20.0 ? 0 : ms <= 37.0 ? 1 : ms <= 54.0 ? 2 : 3]++;
            }
            ql = qn;
            if (!t0) { t0 = now; ap0 = g_apu_periods; }
            nf++;
            if (now - t0 >= 1000) {
                {
                    extern volatile unsigned g_apu_short, g_apu_feheld;
                    static unsigned sh0, fh0;
                    fprintf(stderr, "  [FPS] %u flips, apu %u periods in %lu ms (frames 1/2/3/4+ vblanks: %u %u %u %u); sound voices short of data %u; sound frames held %u\n",
                            nf, g_apu_periods - ap0, (unsigned long)(now - t0), hist[0], hist[1], hist[2], hist[3], g_apu_short - sh0, g_apu_feheld - fh0);
                    sh0 = g_apu_short; fh0 = g_apu_feheld;
                    { extern volatile int g_apu_list_n[3], g_apu_list_active[3]; static unsigned k;
                      if ((k++ % 60) == 0 && getenv("RECOMP_APUVOICELOG")) fprintf(stderr, "  [APUVOICES] contig %u KB (%u KB free again) handles %d lists 2D %d (%d active) 3D %d (%d active) MP %d (%d active)\n", xbox_ContiguousAllocatedBytes() >> 10, xbox_ContiguousFreeBytes() >> 10, xbox_bridge_handles_used(), g_apu_list_n[0], g_apu_list_active[0], g_apu_list_n[1], g_apu_list_active[1], g_apu_list_n[2], g_apu_list_active[2]); }
                }
                {   /* (1.9.3) where a frame's time goes on the CPU: the GPU commands
                     * turned into Direct3D 11 calls (the pushbuffer runs, on the
                     * game's thread as it kicks them), of which waiting in Present;
                     * the rest of the frame is the game's own code and its waits */
                    extern volatile long long g_perf_pb_ticks, g_perf_rt_ticks;
                    static long long pb0, pr0, wt0, rt0; static unsigned b0;
#if defined(_WIN32)
                    long long pr = g_perf_present_ticks;
#else
                    long long pr = 0;
#endif
                    double k = nf ? 1000.0 / (double)qf.QuadPart / nf : 0;
                    double all = nf ? (double)(now - t0) / nf : 0.0, pbm = (g_perf_pb_ticks - pb0) * k, wtm = (xbox_perf_wait_ticks - wt0) * k;
                    double rtm = (g_perf_rt_ticks - rt0) * k;
                    if (g_perf_rt_ticks)   /* (recorded, executed on the render thread) */
                        fprintf(stderr, "  [PERF] per frame: %.2f ms in all; game thread: %.2f ms reading GPU commands, %.2f ms waiting on the GPU or the frame clock, %.2f ms the game's code; render thread: %.2f ms turning them into Direct3D (%.2f of it in Present); %u draws\n",
                                all, pbm, wtm, all - pbm - wtm, rtm, (pr - pr0) * k, nf ? (s_3d.batches - b0) / nf : 0);
                    else
                        fprintf(stderr, "  [PERF] per frame: %.2f ms in all, %.2f ms turning GPU commands into Direct3D (%.2f of it in Present), %.2f ms waiting on the GPU or the frame clock, %.2f ms the game's code; %u draws\n",
                                all, pbm, (pr - pr0) * k, wtm, all - pbm - wtm, nf ? (s_3d.batches - b0) / nf : 0);
#if defined(_WIN32)
                    if (nf && g_perf_rt_ticks) {
                        fprintf(stderr, "  [PERFD3D] per frame: %u vertex-constant updates, %u pixel-constant updates, %u texture rebinds, %u pixel shader / %u vertex shader / %u layout changes, %u blend-depth changes, %u commands; %u draws joined across a constant change\n",
                                g_cnt_vpc / nf, g_cnt_cbps / nf, g_cnt_srv / nf, g_cnt_ps / nf, g_cnt_vs / nf, g_cnt_il / nf, g_cnt_om / nf, g_cnt_rt / nf, g_cp_joined / nf);
                        g_cp_joined = 0;
                        g_cnt_vpc = g_cnt_cbps = g_cnt_srv = g_cnt_ps = g_cnt_vs = g_cnt_il = g_cnt_om = g_cnt_rt = 0;
                    }
#endif
#if defined(__ANDROID__)
                    if (g_pt_on > 0 && nf) {   /* (Android) the drawing thread's time by phase: the timer's count (cntvct) */
                        uint64_t fq; double k; int q;
                        static const char *nm[PT_N] = { "setup", "walk", "fetch", "stages", "textures", "submit", "batch", "raw", "vp consts", "targets", "flush", "consts", "inline", "indices" };
                        __asm__ __volatile__("mrs %0, cntfrq_el0" : "=r"(fq));
                        k = fq ? 1000.0 / (double)fq / nf : 0;
                        fprintf(stderr, "  [PERFRT] per frame (ms):");
                        for (q = 0; q < PT_N; q++) fprintf(stderr, " %s %.2f", nm[q], g_pt[q] * k);
                        fprintf(stderr, "\n");
                        memset((void *)g_pt, 0, sizeof g_pt);
                    }
#endif
#if defined(_WIN32)
                    {   /* (1.9.5) the render thread's draws by phase (rdtsc, calibrated
                         * against the performance counter over the same second) */
                        static unsigned long long tsc0; static long long q0;
                        unsigned long long tsc = __rdtsc();
                        if (tsc0 && nf && qn.QuadPart > q0) {
                            double cpms = (double)(tsc - tsc0) / ((double)(qn.QuadPart - q0) * 1000.0 / (double)qf.QuadPart);
                            double f = cpms > 0 ? 1.0 / cpms / nf : 0;
                            if (g_pt_on > 0) fprintf(stderr, "  [PERFRT] per frame (ms): draws %.2f = setup %.2f + targets %.2f + vertices: indices %.2f, fetch %.2f, raw %.2f + program constants %.2f + combiners %.2f (textures %.2f) + Direct3D calls %.2f + other %.2f; raw draws %u, old draws %u; since the draw before: no change %u, constants only %u, more %u; textures and combiners kept %u, bound %u; gathered draws: sent %.2f ms, joined %u, Direct3D draws %u; outside draws: constants %.2f ms, inline vertices %.2f ms (with any draws they end), indices %.2f ms\n",
                                    g_pt[PT_SETUP] * f + g_pt[PT_BATCH] * f, g_pt[PT_SETUP] * f, g_pt[PT_TARGETS] * f, g_pt[PT_WALK] * f, g_pt[PT_FETCH] * f, g_pt[PT_RAW] * f,
                                    g_pt[PT_VPC] * f, g_pt[PT_STAGES] * f, g_pt[PT_TEX] * f, g_pt[PT_SUBMIT] * f,
                                    (g_pt[PT_BATCH] - g_pt[PT_TARGETS] - g_pt[PT_WALK] - g_pt[PT_FETCH] - g_pt[PT_RAW] - g_pt[PT_VPC] - g_pt[PT_STAGES] - g_pt[PT_SUBMIT]) * f,
                                    g_pt_raw_n / nf, g_pt_old_n / nf, s_chg_n[0] / nf, s_chg_n[1] / nf, s_chg_n[2] / nf, g_stg_kept / nf, g_stg_made / nf, g_pt[PT_FLUSH] * f, g_mb_joined / nf, g_mb_sent / nf, g_pt[PT_CONSTS] * f, g_pt[PT_INLINE] * f, g_pt[PT_INDICES] * f);
                        }
                        memset(g_pt, 0, sizeof g_pt); g_pt_raw_n = g_pt_old_n = 0; memset(s_chg_n, 0, sizeof s_chg_n); g_stg_kept = g_stg_made = 0; g_mb_joined = g_mb_sent = 0;
                        tsc0 = tsc; q0 = qn.QuadPart;
                    }
#endif
                    pb0 = g_perf_pb_ticks; pr0 = pr; wt0 = xbox_perf_wait_ticks; rt0 = g_perf_rt_ticks; b0 = s_3d.batches;
                }
                nf = 0; t0 = now; ap0 = g_apu_periods;
                memset(hist, 0, sizeof hist);
                {
                    static int k;
#if defined(_WIN32)
                    if (k % 10 == 9 && g_badtri_stat) { fprintf(stderr, "  [BADTRI] %u triangles dropped (non-finite vertex)\n", g_badtri_stat); g_badtri_stat = 0; }
#endif
                    if (++k % 10 == 0 && g_hwvp_on > 0) {
                        fprintf(stderr, "  [HWVP] batches on GPU %u, on CPU %u; programs compiled %u, failed %u, known %d\n",
                                g_hwvp_stat_hw, g_hwvp_stat_cpu, g_hwvp_compiled, g_hwvp_failed, g_hwvp_n);
                        g_hwvp_stat_hw = g_hwvp_stat_cpu = 0;
                        fprintf(stderr, "  [HWPS] batches with a specialized shader %u, general %u; compiled %u, failed %u, known %ld\n",
                                g_hwps_stat_hw, g_hwps_stat_sw, g_hwps_compiled, g_hwps_failed, (long)g_hwps_n);
                        g_hwps_stat_hw = g_hwps_stat_sw = 0;
                    }
                }
            }
        }
        /* Hand the window a copy of the frame just finished.
         *
         * The buffer the title has finished is the one the last batch drew
         * into, which is what drawn_offset holds and why it exists: by the
         * flip, color_offset has already moved to the next buffer. Copying
         * here, rather than letting the window read guest memory on its own
         * clock, is what stops it showing a surface the rasteriser is still
         * writing. */
        if (s_gpu.pitch) {
            extern void xbox_FramebufferWindowPresent(uint32_t, uint32_t);
            uint32_t done = s_gpu.drawn_offset ? s_gpu.drawn_offset
                                               : s_gpu.color_offset;
            if (done) {
                if (gpu_on()) gpu_present(dma_resolve(done), s_gpu.pitch & 0xFFFF);
                xbox_FramebufferWindowSet(dma_resolve(done), s_gpu.pitch);
                xbox_FramebufferWindowPresent(dma_resolve(done), s_gpu.pitch);
            }
        }
        if (getenv("RECOMP_PB_EXEC_VERBOSE")) {
            static unsigned n;
            if (n++ < 8) {
                fprintf(stderr, "  [GPU] flip %u: read=%u write=%u\n",
                        s_gpu.flips, s_gpu.flip_read, s_gpu.flip_write);
                fflush(stderr);
            }
        }
        return;

    case NV097_SET_TEXTURE_FORMAT:
        s_gpu.tex.color = (param >> 8) & 0xFF;
        /* A swizzled texture carries its own dimensions here, as log2 in
         * BASE_SIZE_U/V (nv2a_regs.h: 0x00F00000 / 0x0F000000). It has to:
         * SET_TEXTURE_IMAGE_RECT describes a linear image, and a title that
         * only uses swizzled textures never sends one -- this title sends it
         * once and sets a format 3,176 times. Without this the width and
         * height stayed zero and nothing was ever sampled. */
        if (tex_size_from_format((param >> 8) & 0xFF)) {
            s_gpu.tex.width  = 1u << ((param >> 20) & 0xF);
            s_gpu.tex.height = 1u << ((param >> 24) & 0xF);
        }
        record_tex_reg(method, param);
        break;

    case NV097_SET_TEXTURE_ADDRESS:
        /* Four bits per axis. 1 is wrap, 3 is clamp-to-edge; the rest (mirror,
         * border) fall back to clamp, which is wrong at an edge rather than
         * wrong everywhere. */
        s_gpu.tex.addr_u =  param        & 0xF;
        s_gpu.tex.addr_v = (param >>  8) & 0xF;
        record_tex_reg(method, param);
        break;

    case NV097_SET_TEXTURE_CONTROL1:
        /* Pitch lives in the top half. Only meaningful for a linear format; a
         * swizzled texture has no pitch because it has no rows. */
        s_gpu.tex.pitch = param >> 16;
        record_tex_reg(method, param);
        break;

    case NV097_SET_TEXTURE_IMAGE_RECT:
        s_gpu.tex.width  = param >> 16;
        s_gpu.tex.height = param & 0xFFFF;
        record_tex_reg(method, param);
        break;

    default:
        if (method >= NV_TEX_FIRST && method <= NV_TEX_LAST)
            record_tex_reg(method, param);
        if (method >= NV097_SET_VERTEX_DATA_ARRAY_OFFSET
                && method < NV097_SET_VERTEX_DATA_ARRAY_OFFSET + NV_VERTEX_ATTRS * 4) {
            /* Resolved here, once, so every consumer -- the rasteriser's
             * attribute reads and the diagnostics alike -- sees the same
             * address. A vertex array offset is a DMA-object offset exactly
             * like a surface offset: physical, and addressable only through
             * the window when it names contiguous memory. */
            s_gpu.attr[(method - NV097_SET_VERTEX_DATA_ARRAY_OFFSET) / 4].offset =
                dma_resolve(param);
            if (s_vtx_diag < 0) s_vtx_diag = getenv("RECOMP_VTX_DIAG") != NULL;
            if (s_vtx_diag > 0) vtx_diag_note(s_gpu.attr[(method - NV097_SET_VERTEX_DATA_ARRAY_OFFSET) / 4].offset);
        } else if (method >= NV097_SET_VERTEX_DATA_ARRAY_FORMAT
                && method < NV097_SET_VERTEX_DATA_ARRAY_FORMAT + NV_VERTEX_ATTRS * 4) {
            VertexAttr *a = &s_gpu.attr[(method - NV097_SET_VERTEX_DATA_ARRAY_FORMAT) / 4];
            a->type   =  param        & 0x0F;
            a->size   = (param >> 4)  & 0x0F;
            a->stride = (param >> 8)  & 0xFF;
        } else if (!imm_vertex_method(method, param)) {
            note_unhandled(method, param);
        }
        break;
    }
}

/* Find where the title actually wrote its quad.
 *
 * The GPU is pointed at a buffer that stays zero, which says the data went
 * somewhere else -- and the only way to find somewhere else is to look for the
 * data. A screen-space quad for a 640x480 target contains 640.0f and 480.0f as
 * floats, which is a distinctive enough pair to search guest RAM for. Whatever
 * address that turns up is where the title's writes are landing, and the
 * difference from the programmed offset is the bug. */
static void find_quad_vertices(void)
{
    const uint32_t W = 0x44200000u;   /* 640.0f */
    const uint32_t H = 0x43F00000u;   /* 480.0f */
    const uint32_t *ram = (const uint32_t *)xbox_GetMemoryOffset();
    uint32_t i, hits = 0;

    fprintf(stderr, "[GPU] searching guest RAM for 640.0f/480.0f pairs...\n");
    for (i = 0x1000 / 4; i < (0x04000000u / 4) - 8 && hits < 12; i++) {
        if (ram[i] != W && ram[i] != H)
            continue;
        /* Both values within a few words of each other: a lone 640.0f is
         * common, the pair much less so. */
        {
            int has_w = 0, has_h = 0;
            uint32_t k;
            for (k = 0; k < 8; k++) {
                if (ram[i + k] == W) has_w = 1;
                if (ram[i + k] == H) has_h = 1;
            }
            if (!has_w || !has_h)
                continue;
        }
        hits++;
        fprintf(stderr, "  [GPU]   0x%08X:", i * 4);
        {
            uint32_t k;
            for (k = 0; k < 8; k++)
                fprintf(stderr, " %08X", ram[i + k]);
        }
        fprintf(stderr, "\n");
        i += 8;
    }
    if (!hits)
        fprintf(stderr, "  [GPU]   none found -- the quad is not in RAM in"
                        " that form\n");
    fflush(stderr);
}

/* Locate NaN-filled transform matrices in guest RAM.
 *
 * A matrix arriving as NaN says the maths went wrong somewhere upstream, and
 * the only way to find where is to find the matrix and watch who writes it.
 * Three consecutive real-indefinite values is a distinctive enough signature:
 * ordinary data does not contain runs of 0xFFC00000. */
static void find_nan_matrices(void)
{
    const uint32_t NAN_NEG = 0xFFC00000u;
    const uint32_t *ram = (const uint32_t *)xbox_GetMemoryOffset();
    uint32_t i, hits = 0;

    fprintf(stderr, "[GPU] searching guest RAM for NaN matrices...\n");
    for (i = 0x1000 / 4; i < (0x04000000u / 4) - 20 && hits < 10; i++) {
        if (ram[i] != NAN_NEG || ram[i + 1] != NAN_NEG || ram[i + 2] != NAN_NEG)
            continue;
        hits++;
        fprintf(stderr, "  [GPU]   0x%08X:", i * 4);
        {
            uint32_t k;
            for (k = 0; k < 16; k++)
                fprintf(stderr, " %08X", ram[i + k]);
        }
        fprintf(stderr, "\n");
        i += 16;
    }
    if (!hits)
        fprintf(stderr, "  [GPU]   none in RAM -- the NaNs are computed into"
                        " registers, not stored\n");
    fflush(stderr);
}

/* Print guest dwords named by RECOMP_PEEK, as hex and as float.
 *
 * Chasing a value backwards means reading it, and a value that is only wrong
 * for one frame in a thousand cannot be caught by stopping. Both
 * interpretations are printed because the question is usually "is this a
 * pointer or a number", and guessing wrong costs a run. */
static void peek_addresses(void)
{
    const char *spec = getenv("RECOMP_PEEK");
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    char buf[256];
    char *tok, *ctx = NULL;

    if (!spec)
        return;
    strncpy(buf, spec, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;
    for (tok = strtok_s(buf, ",", &ctx); tok; tok = strtok_s(NULL, ",", &ctx)) {
        uint32_t va = (uint32_t)strtoul(tok, NULL, 0);
        uint32_t v;
        float f;
        if (va < 0x1000u || va >= 0x04000000u)
            continue;
        v = *(const uint32_t *)(mem + va);
        memcpy(&f, &v, 4);
        fprintf(stderr, "  [PEEK] 0x%08X = %08X  (%g)\n", va, v, f);
    }
    fflush(stderr);
}

/* Walk a pointer chain and print every step.
 *
 * RECOMP_PEEK_CHAIN="0x1315A8,8,0x10,0" starts at that address, and for each
 * offset dereferences the current pointer and adds it. Following a chain by
 * hand costs one run per level; this costs one run for the whole chain, and
 * prints where it goes wrong when a level is null.
 */
static void peek_chain(void)
{
    const char *spec = getenv("RECOMP_PEEK_CHAIN");
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    char buf[256], *tok, *ctx = NULL;
    uint32_t cur = 0;
    int step = 0;

    if (!spec)
        return;
    strncpy(buf, spec, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;

    for (tok = strtok_s(buf, ",", &ctx); tok; tok = strtok_s(NULL, ",", &ctx)) {
        uint32_t off = (uint32_t)strtoul(tok, NULL, 0);
        if (step == 0) {
            cur = off;
            fprintf(stderr, "  [CHAIN] start 0x%08X\n", cur);
        } else {
            if (cur < 0x1000u || cur + 4 >= 0x04000000u) {
                fprintf(stderr, "  [CHAIN] step %d: 0x%08X is not a guest"
                                " pointer -- chain ends\n", step, cur);
                return;
            }
            cur = *(const uint32_t *)(mem + cur) + off;
            fprintf(stderr, "  [CHAIN] step %d: deref +0x%X -> 0x%08X\n",
                    step, off, cur);
        }
        step++;
    }
    if (cur >= 0x1000u && cur + 4 < 0x04000000u)
        fprintf(stderr, "  [CHAIN] final value at 0x%08X = 0x%08X\n",
                cur, *(const uint32_t *)(mem + cur));
    fflush(stderr);
}

void nv2a_pb_exec_report(void)
{
    peek_addresses();
    peek_chain();
    if (getenv("RECOMP_FIND_NAN")) {
        /* Every report, not once: the matrix is fine early on and only turns
         * to NaN later, so a single scan at startup finds nothing and says
         * nothing. */
        find_nan_matrices();
    }
    if (getenv("RECOMP_FIND_QUAD")) {
        static int done;
        if (!done) { done = 1; find_quad_vertices(); }
    }
    int i, j;

    fprintf(stderr, "[GPU] surface 0x%08X pitch %u clip %ux%u+%u+%u"
                    " clears %u | %u unhandled methods (%d distinct)\n",
            s_gpu.color_offset, s_gpu.pitch, s_gpu.clip_w, s_gpu.clip_h,
            s_gpu.clip_x, s_gpu.clip_y, s_gpu.clears,
            s_gpu.unhandled_total, s_unhandled_count);
    fprintf(stderr, "[GPU] draws %u (%u with coordinates), %u indices;"
                    " x %.1f..%.1f  y %.1f..%.1f\n",
            s_gpu.draws, s_gpu.nonzero_draws, s_gpu.verts,
            s_gpu.min_x, s_gpu.max_x, s_gpu.min_y, s_gpu.max_y);
    /* One picture per report rather than per clear: a title clears hundreds of
     * times a second and nobody wants that many files. */
    dump_surface_bmp();

    /* Drawn and skipped separately: "nothing appeared" and "every batch needed
     * a vertex program we do not run" look identical on screen, and only one
     * of them means the rasteriser is broken. */
    fprintf(stderr, "[GPU] brightest pixel written 0x%08X\n", s_gpu.pixel_max);
    fprintf(stderr, "[GPU] %llu pixels written; draw surface 0x%08X"
                    " -> 0x%08X, clear surface 0x%08X -> 0x%08X\n",
            (unsigned long long)s_gpu.pixels, s_gpu.drawn_offset,
            dma_resolve(s_gpu.drawn_offset), s_gpu.color_offset,
            dma_resolve(s_gpu.color_offset));
    fprintf(stderr, "[GPU] rasterised %u triangles; %u batches skipped as not"
                    " screen-space, %u triangles fully off-surface\n",
            s_gpu.tris_drawn, s_gpu.batches_untransformed,
            s_gpu.tris_skipped_offscreen);

    /* And of the batches that did rasterise, how many sampled anything. A menu
     * that draws its background from one texture and its text from another
     * shows both as flat colour if either half is missing, so the split is
     * what says which half. */
    fprintf(stderr, "[GPU] batches: %u textured, %u with no texcoords,"
                    " %u with texcoords but no usable stage\n",
            s_gpu.batches_textured, s_gpu.batches_no_uv, s_gpu.batches_no_tex);
    for (i = 0; i < s_tex_use_count; i++)
        fprintf(stderr, "  [TEXUSE] 0x%08X %ux%u fmt 0x%02X%s: %u batches\n",
                s_tex_use[i].offset, s_tex_use[i].width, s_tex_use[i].height,
                s_tex_use[i].color,
                d3d8_format_dxt_block_bytes(s_tex_use[i].color) ? " dxt"
                    : d3d8_format_is_swizzled(s_tex_use[i].color) ? " swz" : " lin",
                s_tex_use[i].batches);

    if (getenv("RECOMP_TEX_STATE")) {
        uint32_t k;
        for (k = 0; k < sizeof s_tex_set / sizeof s_tex_set[0]; k++)
            if (s_tex_set[k])
                fprintf(stderr, "  [TEX] 0x%04X = 0x%08X\n",
                        (unsigned)(NV_TEX_FIRST + k * 4), s_tex_reg[k]);
    }

    /* Top ten by frequency: selection sort over a small table, once every few
     * seconds, is not worth a better algorithm.
     *
     * RECOMP_PB_UNHANDLED_ALL lists every one instead. Ten is the right
     * default -- the tail is a long list of state registers nobody needs to
     * read -- but when a title stops and the question is which method it
     * stopped on, the answer is as likely to be the one seen twice as the
     * one seen a thousand times, and ten hides it. */
    {
        int shown = getenv("RECOMP_PB_UNHANDLED_ALL") ? s_unhandled_count : 10;
    for (i = 0; i < shown && i < s_unhandled_count; i++) {
        int best = i;
        for (j = i + 1; j < s_unhandled_count; j++)
            if (s_unhandled[j].count > s_unhandled[best].count)
                best = j;
        if (best != i) {
            PbUnhandled t = s_unhandled[i];
            s_unhandled[i] = s_unhandled[best];
            s_unhandled[best] = t;
        }
        {
            /* The value as well as the count. A method nobody decoded is
             * a guess until you see what it carried: screen coordinates,
             * a 0..1 texcoord and a packed colour are told apart at a
             * glance, and that is what says which vertex encoding a title
             * is using. */
            union { uint32_t u; float f; } v;
            v.u = s_unhandled[i].last_param;
            fprintf(stderr, "  [GPU]   0x%04X x%-8u last=0x%08X (%.4f)\n",
                    s_unhandled[i].method, s_unhandled[i].count,
                    v.u, v.f);
        }
    }
    }    fflush(stderr);
}


/* ---- Frame capture and offline replay ------------------------------------
 * RECOMP_CAPTURE=<n>: at the n-th FLIP_STALL, write the executor's state, the
 * depth/stencil buffers and guest memory (RAM, the contiguous window and the
 * NV2A aperture) to RECOMP_CAPTURE_FILE (default capture.bin), then every
 * method up to the next FLIP_STALL. RECOMP_REPLAY=<file> (main.c) loads that
 * and runs the same methods without the game: one frame in seconds instead
 * of a nine-minute run to reach it. RECOMP_REPLAY_STOP=<k> stops after the
 * k-th batch; the surface is written with RECOMP_FB_DUMP. */
extern size_t xbox_GetMemorySize(void);
extern void xbox_ContiguousSetAllocatedBytes(uint32_t n);
#define CAP_MAGIC 0x31504354u   /* "TCP1" */
static const struct { uint32_t va, size; } *cap_regions(int *n)
{
    static struct { uint32_t va, size; } r[3];
    r[0].va = 0;          r[0].size = (uint32_t)xbox_GetMemorySize();
    r[1].va = XBOX_CONTIG_BASE; r[1].size = XBOX_CONTIG_SIZE;
    r[2].va = 0xFD000000u; r[2].size = 0x01000000u;
    *n = 3;
    return (const void *)r;
}
#define CAP_BLOB(fp, op, x) op(&(x), sizeof(x), 1, fp)
static void cap_state(FILE *f, int save)
{
    uint32_t zw = s_zbuf_w, zh = s_zbuf_h, contig = xbox_ContiguousAllocatedBytes();
    if (save) {
        CAP_BLOB(f, fwrite, s_gpu); CAP_BLOB(f, fwrite, s_3d);
        CAP_BLOB(f, fwrite, s_tex_reg); CAP_BLOB(f, fwrite, s_tex_set);
        CAP_BLOB(f, fwrite, s_cb_scratch); CAP_BLOB(f, fwrite, s_semaphore_offset);
        CAP_BLOB(f, fwrite, s_semaphore_dma); CAP_BLOB(f, fwrite, contig);
        CAP_BLOB(f, fwrite, zw); CAP_BLOB(f, fwrite, zh);
        if (zw && zh && s_zbuf) { fwrite(s_zbuf, sizeof(float), (size_t)zw * zh, f); fwrite(s_sbuf, 1, (size_t)zw * zh, f); }
    } else {
        size_t rd = 0;
        rd += CAP_BLOB(f, fread, s_gpu); rd += CAP_BLOB(f, fread, s_3d);
        rd += CAP_BLOB(f, fread, s_tex_reg); rd += CAP_BLOB(f, fread, s_tex_set);
        rd += CAP_BLOB(f, fread, s_cb_scratch); rd += CAP_BLOB(f, fread, s_semaphore_offset);
        rd += CAP_BLOB(f, fread, s_semaphore_dma); rd += CAP_BLOB(f, fread, contig);
        rd += CAP_BLOB(f, fread, zw); rd += CAP_BLOB(f, fread, zh);
        (void)rd;
        xbox_ContiguousSetAllocatedBytes(contig);
        s_cur_tex = &s_gpu.tex;
        if (zw && zh) {
            s_zbuf_w = zw; s_zbuf_h = zh;
            s_zbuf = (float *)malloc(sizeof(float) * zw * zh);
            s_sbuf = (uint8_t *)malloc((size_t)zw * zh);
            if (fread(s_zbuf, sizeof(float), (size_t)zw * zh, f) != (size_t)zw * zh) {}
            if (fread(s_sbuf, 1, (size_t)zw * zh, f) != (size_t)zw * zh) {}
        }
    }
}
static void cap_on_flip(void)
{
    static int target = -1, n, every, taken;
    uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
    if (s_cap_fp) {                         /* end of the captured frame */
        uint32_t end[3] = { 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu };
        fwrite(end, sizeof end, 1, s_cap_fp);
        fclose(s_cap_fp);
        s_cap_fp = NULL;
        fprintf(stderr, "  [CAPTURE] frame written\n");
        dump_surface_bmp();
        fflush(stderr);
        return;
    }
    if (target == -1) {
        const char *e = getenv("RECOMP_CAPTURE");
        target = e ? atoi(e) : 0;
        every = (e && strchr(e, ',')) ? atoi(strchr(e, ',') + 1) : 0;
    }
    ++n;
    if (!target || n < target) return;
    if (n != target && !(every && (n - target) % every == 0 && taken < 6)) return;
    {
        const char *path = getenv("RECOMP_CAPTURE_FILE");
        char name[256];
        int i, nr;
        uint32_t magic = CAP_MAGIC;
        const struct { uint32_t va, size; } *r = (const void *)cap_regions(&nr);
        snprintf(name, sizeof name, "%s_%d.bin", path ? path : "capture", taken++);
        s_cap_fp = fopen(name, "wb");
        if (!s_cap_fp) return;
        fwrite(&magic, 4, 1, s_cap_fp);
        cap_state(s_cap_fp, 1);
        fwrite(&nr, 4, 1, s_cap_fp);
        for (i = 0; i < nr; i++) {
            fwrite(&r[i], 8, 1, s_cap_fp);
            fwrite(mem + r[i].va, 1, r[i].size, s_cap_fp);
        }
        fprintf(stderr, "  [CAPTURE] started at flip %d\n", n);
        fflush(stderr);
    }
}

int nv2a_replay(const char *path)
{
    FILE *f = fopen(path, "rb");
    uint8_t *mem = (uint8_t *)xbox_GetMemoryOffset();
    uint32_t magic = 0, rec[3];
    int i, nr = 0;
    unsigned long long count = 0;
    const char *st = getenv("RECOMP_REPLAY_STOP");
    uint32_t stop = st ? (uint32_t)strtoul(st, NULL, 0) : 0, b0;
    if (!f) { fprintf(stderr, "replay: cannot open %s\n", path); return 1; }
    if (fread(&magic, 4, 1, f) != 1 || magic != CAP_MAGIC) { fprintf(stderr, "replay: bad file\n"); return 1; }
    cap_state(f, 0);
    if (fread(&nr, 4, 1, f) != 1) return 1;
    for (i = 0; i < nr; i++) {
        struct { uint32_t va, size; } r;
        if (fread(&r, 8, 1, f) != 1) return 1;
        if (fread(mem + r.va, 1, r.size, f) != r.size) { fprintf(stderr, "replay: short region\n"); return 1; }
    }
    b0 = s_3d.batches;
    if (getenv("RECOMP_REPLAY_ZETA")) s_zeta_offset = (uint32_t)strtoul(getenv("RECOMP_REPLAY_ZETA"), NULL, 0);
    if (getenv("RECOMP_REPLAY_CLEARZ") && s_zbuf) {
        size_t k; float z = (float)(s_cb_scratch[0] >> 8);
        for (k = 0; k < (size_t)s_zbuf_w * s_zbuf_h; k++) s_zbuf[k] = z;
    }
    fprintf(stderr, "replay: state loaded, %u batches before\n", b0);
    {
        const char *rp = getenv("RECOMP_REPLAY_REPEAT");
        int reps = rp ? atoi(rp) : 0, r;
        long pos = ftell(f);
        LARGE_INTEGER q0, q1, fq;
        QueryPerformanceFrequency(&fq); QueryPerformanceCounter(&q0);
        for (r = 0; r < reps; r++) {
            fseek(f, pos, SEEK_SET);
            while (fread(rec, sizeof rec, 1, f) == 1 && rec[0] != 0xFFFFFFFFu)
                if (rec[1] != NV097_FLIP_STALL) nv2a_pb_exec_method(rec[0], rec[1], rec[2]);
        }
        QueryPerformanceCounter(&q1);
        if (reps) fprintf(stderr, "replay: batches %u dispatched %u own %.1f ms wait %.1f ms\n", s_rt_stat_batches / reps, s_rt_stat_dispatch / reps,
                          s_rt_t_own * 1000.0 / fq.QuadPart / reps, s_rt_t_wait * 1000.0 / fq.QuadPart / reps);
        if (reps) fprintf(stderr, "replay: bbox %llu inside %llu shaded %llu tris %u\n", (unsigned long long)s_st_bbox / reps, (unsigned long long)s_st_inside / reps, (unsigned long long)s_st_shaded / reps, s_3d.tris_out / reps);
        fprintf(stderr, "replay: hwvp gpu %u cpu %u compiled %u failed %u\n", g_hwvp_stat_hw, g_hwvp_stat_cpu, g_hwvp_compiled, g_hwvp_failed);
        fprintf(stderr, "replay: hwps spec %u general %u compiled %u failed %u\n", g_hwps_stat_hw, g_hwps_stat_sw, g_hwps_compiled, g_hwps_failed);
        if (reps) fprintf(stderr, "replay: %d repeats, %.1f ms per frame\n", reps, (double)(q1.QuadPart - q0.QuadPart) * 1000.0 / fq.QuadPart / reps);
        fseek(f, pos, SEEK_SET);
    }
    while (fread(rec, sizeof rec, 1, f) == 1) {
        if (rec[0] == 0xFFFFFFFFu) break;
        if (rec[1] == NV097_FLIP_STALL) continue;
        {
            static int tl = -2; static uint32_t lo, hi;
            if (tl == -2) { const char *e = getenv("RECOMP_REPLAY_TRACE"); tl = e ? 1 : 0; if (e) sscanf(e, "%x,%x", &lo, &hi); }
            if (tl && rec[1] >= lo && rec[1] <= hi)
                fprintf(stderr, "M %u %u %04X %08X\n", s_3d.batches, rec[0], rec[1], rec[2]);
        }
        nv2a_pb_exec_method(rec[0], rec[1], rec[2]);
        count++;
        if (stop && s_3d.batches - b0 >= stop) break;
    }
    if (gpu_on()) {
        uint32_t done = s_gpu.drawn_offset ? s_gpu.drawn_offset : s_gpu.color_offset;
        gpu_readback(dma_resolve(done), s_gpu.pitch & 0xFFFF);
#if defined(_WIN32)
        if (getenv("RECOMP_REPLAY_ZBMP")) {
            int i;
            for (i = 0; i < GSURF_MAX; i++) if (g_surf[i].tex && g_surf[i].is_depth && g_surf[i].w == 640) {
                D3D11_TEXTURE2D_DESC td; ID3D11Texture2D *st = NULL; D3D11_MAPPED_SUBRESOURCE ms;
                ID3D11Texture2D_GetDesc(g_surf[i].tex, &td);
                td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                if (SUCCEEDED(ID3D11Device_CreateTexture2D(g_dev, &td, NULL, &st))) {
                    ID3D11DeviceContext_CopyResource(g_ctx, (ID3D11Resource *)st, (ID3D11Resource *)g_surf[i].tex);
                    split_sync();
                    if (SUCCEEDED(ID3D11DeviceContext_Map(RB_CTX, (ID3D11Resource *)st, 0, D3D11_MAP_READ, 0, &ms))) {
                        FILE *o = fopen(getenv("RECOMP_REPLAY_ZBMP"), "wb"); uint32_t x, y;
                        if (o) { fprintf(o, "P5 %u %u 255\n", td.Width, td.Height);
                            for (y = 0; y < td.Height; y++) for (x = 0; x < td.Width; x++)
                                fputc((((uint32_t *)((uint8_t *)ms.pData + y * ms.RowPitch))[x] >> 16) & 0xFF, o);
                            fclose(o); }
                        fprintf(stderr, "replay: depth surface base %08X dumped\n", g_surf[i].base);
                        ID3D11DeviceContext_Unmap(RB_CTX, (ID3D11Resource *)st, 0);
                    }
                    ID3D11Texture2D_Release(st);
                }
                break;
            }
        }
        if (g_split) split_sync(); else ID3D11DeviceContext_Flush(g_ctx);
#else
        gpu_flush();
#endif
    }
    fprintf(stderr, "replay: %llu methods, %u batches; surface 0x%08X drawn 0x%08X clip %ux%u pitch %u\n", count, s_3d.batches - b0,
            s_gpu.color_offset, s_gpu.drawn_offset, s_gpu.clip_w, s_gpu.clip_h, s_gpu.pitch);
    fprintf(stderr, "replay: after -- hwvp gpu %u cpu %u; hwps spec %u general %u compiled %u failed %u\n",
            g_hwvp_stat_hw, g_hwvp_stat_cpu, g_hwps_stat_hw, g_hwps_stat_sw, g_hwps_compiled, g_hwps_failed);
    if (s_sbuf) {
        unsigned hist[256] = {0}; size_t k, nz = 0;
        for (k = 0; k < (size_t)s_zbuf_w * s_zbuf_h; k++) hist[s_sbuf[k]]++;
        fprintf(stderr, "replay: stencil %ux%u:", s_zbuf_w, s_zbuf_h);
        for (k = 0; k < 256; k++) if (hist[k]) { fprintf(stderr, " %u:%u", (unsigned)k, hist[k]); if (k) nz += hist[k]; }
        fprintf(stderr, "  nonzero %zu\n", nz);
        if (getenv("RECOMP_REPLAY_ZBMP") && !gpu_on() && s_zbuf) {
            FILE *o = fopen(getenv("RECOMP_REPLAY_ZBMP"), "wb");
            if (o) { fprintf(o, "P5 %u %u 255\n", s_zbuf_w, s_zbuf_h);
                for (k = 0; k < (size_t)s_zbuf_w * s_zbuf_h; k++) { float z = s_zbuf[k]; uint32_t zi = z <= 0 ? 0 : z >= 16777215.0f ? 0xFFFFFF : (uint32_t)z; fputc((zi >> 16) & 0xFF, o); }
                fclose(o); }
        }
        if (getenv("RECOMP_REPLAY_SBMP")) {
            FILE *o = fopen(getenv("RECOMP_REPLAY_SBMP"), "wb");
            if (o) { fprintf(o, "P5 %u %u 255\n", s_zbuf_w, s_zbuf_h);
                     for (k = 0; k < (size_t)s_zbuf_w * s_zbuf_h; k++) { uint8_t v = s_sbuf[k] ? (uint8_t)(128 + s_sbuf[k] * 16) : 0; fputc(v, o); }
                     fclose(o); }
        }
    }
    dump_surface_bmp();
    fflush(stderr);
    fclose(f);
    return 0;
}

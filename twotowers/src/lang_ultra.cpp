// lang_ultra.cpp -- for lang.c (1.9.2): the Ultra textures' upscaled fonts
// with a language's letters. The DDS (BC7) reading and writing and the
// inflating are the launcher's (tools/ultra_textures/ultra_build.h).
#include "../tools/ultra_textures/ultra_build.h"
#include <cstdlib>

extern "C" {

// zlib data -> malloc'd bytes
int tt_ul_inflate(const unsigned char *in, size_t n, unsigned char **out, size_t *outn)
{
    unsigned char *o = nullptr;
    size_t on = 0;
    if (lodepng_zlib_decompress(&o, &on, in, n, &lodepng_default_decompress_settings) != 0) { free(o); return 0; }
    *out = o; *outn = on;
    return 1;
}

// a DDS's top level, RGBA (malloc'd)
int tt_ul_read_dds(const char *path, unsigned char **rgba, int *w, int *h)
{
    std::vector<uint8_t> b;
    ultra_build::Dds d;
    ultra_build::Img im;
    if (!ultra_build::read_file(ultra_build::fs::u8path(path), b) || !ultra_build::dds_parse(b, d) || !ultra_build::dds_level(b, d, 0, im))
        return 0;
    *rgba = (unsigned char *)malloc(im.px.size());
    if (!*rgba) return 0;
    memcpy(*rgba, im.px.data(), im.px.size());
    *w = (int)im.w; *h = (int)im.h;
    return 1;
}

// RGBA -> a BC7 DDS with its mip levels
int tt_ul_write_dds(const char *path, const unsigned char *rgba, int w, int h)
{
    ultra_build::Img im;
    im.w = (unsigned)w; im.h = (unsigned)h;
    im.px.assign(rgba, rgba + (size_t)w * h * 4);
    unsigned hc = std::thread::hardware_concurrency();
    std::error_code ec;
    ultra_build::fs::create_directories(ultra_build::fs::u8path(path).parent_path(), ec);
    return ultra_build::bc7_write(ultra_build::fs::u8path(path), std::move(im), hc > 1 ? (int)hc - 1 : 1) ? 1 : 0;
}

}

// (2.0.5) textures_custom: a player's picture (PNG, BMP, or a DDS the
// launcher's reader takes) -> a BC7 DDS with its mip levels (nv2a_ultra.inc)
static bool tt_bmp_load(const ultra_build::fs::path &p, ultra_build::Img &out)
{   // uncompressed 24- or 32-bit BMP (the texture dumps, an editor's)
    std::vector<uint8_t> b;
    if (!ultra_build::read_file(p, b) || b.size() < 54 || b[0] != 'B' || b[1] != 'M') return false;
    uint32_t off, hsz, comp; int32_t w, h; uint16_t bpp;
    memcpy(&off, &b[10], 4); memcpy(&hsz, &b[14], 4); memcpy(&w, &b[18], 4); memcpy(&h, &b[22], 4); memcpy(&bpp, &b[28], 2); memcpy(&comp, &b[30], 4);
    if (hsz < 40 || w <= 0 || h == 0 || w > 16384 || (bpp != 24 && bpp != 32) || (comp != 0 && comp != 3)) return false;
    bool top = h < 0;
    unsigned W = (unsigned)w, H = (unsigned)(h < 0 ? -h : h);
    if (H > 16384) return false;
    size_t stride = ((size_t)W * bpp / 8 + 3) & ~(size_t)3;
    if (off + stride * H > b.size()) return false;
    out.w = W; out.h = H; out.px.assign((size_t)W * H * 4, 255);
    bool any_alpha = false;
    for (unsigned y = 0; y < H; y++) {
        const uint8_t *row = &b[off + stride * (top ? y : H - 1 - y)];
        for (unsigned x = 0; x < W; x++) {
            const uint8_t *s = row + (size_t)x * (bpp / 8);
            uint8_t *d = &out.px[((size_t)y * W + x) * 4];
            d[0] = s[2]; d[1] = s[1]; d[2] = s[0];
            if (bpp == 32) { d[3] = s[3]; if (s[3]) any_alpha = true; }
        }
    }
    if (bpp == 32 && !any_alpha)   // (an alpha channel of zeros: an editor's unused byte, not a see-through picture)
        for (size_t i = 3; i < out.px.size(); i += 4) out.px[i] = 255;
    return true;
}

static bool tt_load_any(const char *src, ultra_build::Img &im)
{
    ultra_build::fs::path sp = ultra_build::fs::u8path(src);
    std::vector<uint8_t> head;
    bool ok = false;
    {
        std::ifstream f(sp, std::ios::binary);
        head.resize(8);
        if (!f.read((char *)head.data(), 8)) return 0;
    }
    if (!memcmp(head.data(), "\x89PNG", 4)) ok = ultra_build::png_load(sp, im);
    else if (head[0] == 'B' && head[1] == 'M') ok = tt_bmp_load(sp, im);
    else if (!memcmp(head.data(), "DDS ", 4)) {
        std::vector<uint8_t> b;
        ultra_build::Dds d;
        ok = ultra_build::read_file(sp, b) && ultra_build::dds_parse(b, d) && ultra_build::dds_level(b, d, 0, im);
    }
    return ok && im.w && im.h;
}

extern "C" int tt_ul_convert(const char *src, const char *dds)
{
    ultra_build::Img im;
    if (!tt_load_any(src, im)) return 0;
    return tt_ul_write_dds(dds, im.px.data(), (int)im.w, (int)im.h);
}

// (2.0.5) a picture's transparency made the game texture's (nv2a_ultra.inc ultra_alpha_set): mode 1 opaque, 2 the
// game texture's alpha (scaled up), 3 the game texture's alpha only if the picture has none of its own.
// 1 written, 2 nothing to change (the picture is right as it is), 0 failed.
extern "C" int tt_ul_alphafix(const char *src, const char *dds, int mode, const unsigned char *alpha, int aw, int ah)
{
    ultra_build::Img im;
    if (!tt_load_any(src, im)) return 0;
    size_t n = (size_t)im.w * im.h, i;
    bool own = false;
    for (i = 0; i < n; i++) if (im.px[i * 4 + 3] < 250) { own = true; break; }
    if (mode == 1) {
        if (!own) return 2;
        for (i = 0; i < n; i++) im.px[i * 4 + 3] = 255;
    } else if (mode == 2 || mode == 3) {
        if (!alpha || aw <= 0 || ah <= 0) return 0;
        if (mode == 3 && own) return 2;
        std::vector<uint8_t> a(alpha, alpha + (size_t)aw * ah);
        std::vector<uint8_t> big = ultra_build::bicubic_resize(a, (unsigned)aw, (unsigned)ah, im.w, im.h);
        for (i = 0; i < n; i++) im.px[i * 4 + 3] = big[i];
        ultra_build::bleed(im);
    } else if (mode == 4) {   // a light sheet: white, its own alpha
        bool white = true;
        for (i = 0; i < n && white; i++) if (im.px[i * 4] < 250 || im.px[i * 4 + 1] < 250 || im.px[i * 4 + 2] < 250) white = false;
        if (white) return 2;
        for (i = 0; i < n; i++) im.px[i * 4] = im.px[i * 4 + 1] = im.px[i * 4 + 2] = 255;
    } else if (mode == 5) {   // (2.0.5) a light sheet of one's own (<skin ID>_sheet.png): white, the shine in its transparency;
                              // a picture with no transparency: its brightness is the shine (black none, white full)
        bool white = true;
        for (i = 0; i < n && white; i++) if (im.px[i * 4] < 250 || im.px[i * 4 + 1] < 250 || im.px[i * 4 + 2] < 250) white = false;
        if (own && white) return 2;
        for (i = 0; i < n; i++) {
            uint8_t *q = &im.px[i * 4];
            if (!own) q[3] = (uint8_t)((q[0] * 54u + q[1] * 183u + q[2] * 19u) >> 8);
            q[0] = q[1] = q[2] = 255;
        }
    } else return 0;
    return tt_ul_write_dds(dds, im.px.data(), (int)im.w, (int)im.h) ? 1 : 0;
}

// (2.0.5) the texture dumps as PNG files: argb as the decoder keeps it (B G R A bytes)
extern "C" int tt_ul_write_png(const char *path, const uint32_t *argb, int w, int h)
{
    std::vector<uint8_t> px((size_t)w * h * 4), out;
    for (size_t i = 0; i < (size_t)w * h; i++) {
        uint32_t c = argb[i];
        px[i * 4 + 0] = (uint8_t)(c >> 16); px[i * 4 + 1] = (uint8_t)(c >> 8); px[i * 4 + 2] = (uint8_t)c; px[i * 4 + 3] = (uint8_t)(c >> 24);
    }
    if (lodepng::encode(out, px, (unsigned)w, (unsigned)h) != 0) return 0;
    std::ofstream f(ultra_build::fs::u8path(path), std::ios::binary | std::ios::trunc);
    return f.write((const char *)out.data(), (std::streamsize)out.size()) ? 1 : 0;
}

#if !defined(__ANDROID__)
// (2.0.5) macOS: its OpenGL (4.1) has no BC7, so the Ultra textures are decoded to RGBA as they load (nv2a_ultra.inc), as on
// a phone (android_tools.cpp has Android's own)
#include "../tools/ultra_textures/bc7decomp.h"
extern "C" int tt_bc7_unpack(const void *block, void *rgba64)
{
    return bc7decomp::unpack_bc7(block, (bc7decomp::color_rgba *)rgba64) ? 1 : 0;
}
#endif

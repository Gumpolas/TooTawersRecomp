// android_tools.cpp -- (Android) C++ helpers for the app: BC7 blocks decoded (the Ultra textures, on a chip with no
// BC7), and the GLOS69 pack made ready (tools/ultra_textures/ultra_build.h, as twotowers-setup ultra on a PC).
#include "../tools/ultra_textures/ultra_build.h"
#include <string>

extern "C" int tt_bc7_unpack(const void *block, void *rgba64)
{
    return bc7decomp::unpack_bc7(block, (bc7decomp::color_rgba *)rgba64) ? 1 : 0;
}

/* 1 when the GLOS69 pack is in the game's folder and not made ready yet */
extern "C" int tt_android_ultra_needed(const char *game)
{
    return ultra_build::needed(std::filesystem::u8path(game)) ? 1 : 0;
}
/* 1 when the GLOS69 pack folder is there at all */
extern "C" int tt_android_ultra_pack_there(const char *game)
{
    return !ultra_build::find_pack(std::filesystem::u8path(game)).empty();
}
/* makes it ready: progress(fraction, what) as it goes; 0 when done, else err gets the reason */
extern "C" int tt_android_ultra_build(const char *game, void (*progress)(double, const char *), char *err, int errn)
{
    std::string e;
    int r = ultra_build::build(std::filesystem::u8path(game), [&](double f, const std::string &what) { if (progress) progress(f, what.c_str()); }, e);
    if (r && err && errn > 0) snprintf(err, (size_t)errn, "%s", e.c_str());
    return r;
}

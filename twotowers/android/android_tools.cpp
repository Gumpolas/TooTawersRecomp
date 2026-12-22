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

/* ---- (1.0) the game's files from the disc image: an .iso put in the app's folder, extracted into game_files ---- */
#include "../src/xiso_read.h"
#include <algorithm>
#include <cstdio>

static std::string tta_lower(std::string s) { for (auto &c : s) c = (char)tolower((unsigned char)c); return s; }

/* the first .iso in the app's folder (or in its game_files); 1 when found, its path in out */
extern "C" int tt_android_iso_find(const char *game, char *out, int n)
{
    std::error_code ec;
    for (const char *sub : {"", "game_files"}) {
        fs::path d = fs::u8path(game) / sub;
        for (auto &e : fs::directory_iterator(d, ec)) {
            if (!e.is_regular_file(ec)) continue;
            std::string ext = tta_lower(e.path().extension().string());
            if (ext == ".iso" || ext == ".xiso") { snprintf(out, (size_t)n, "%s", e.path().u8string().c_str()); return 1; }
        }
    }
    return 0;
}

/* extracts it into <game>/game_files (the USA retail disc only, as twotowers-setup install). progress(fraction, file).
 * 0 when done, else err gets the reason */
extern "C" int tt_android_iso_install(const char *game, const char *iso, void (*progress)(double, const char *), char *err, int errn)
{
    std::vector<IsoFile> files;
    std::string e;
    auto fail = [&](const std::string &why) { if (err && errn > 0) snprintf(err, (size_t)errn, "%s", why.c_str()); return 1; };
    if (!scanIso(fs::u8path(iso), files, e)) return fail(e);
    auto xbe = std::find_if(files.begin(), files.end(), [](const IsoFile &f) { return tta_lower(f.path) == "default.xbe"; });
    if (xbe == files.end()) return fail("The disc image has no default.xbe.");
    std::ifstream in(fs::u8path(iso), std::ios::binary);
    {
        std::vector<uint8_t> xd(xbe->size);
        if (!readAt(in, xbe->offset, xd.data(), xd.size())) return fail("The disc image could not be read.");
        Sha256 s;
        s.add(xd.data(), xd.size());
        if (s.hex() != kXbeSha256) return fail("This disc image is not the USA retail The Two Towers disc this port supports.");
    }
    uint64_t total = 0, done = 0;
    for (auto &f : files) total += f.size;
    fs::path out = fs::u8path(game) / "game_files";
    std::vector<char> buf(4 << 20);
    std::error_code ec;
    fs::create_directories(out, ec);
    for (auto &f : files) {
        fs::path dst = out / fs::u8path(f.path);
        if (f.dir) { fs::create_directories(dst, ec); continue; }
        fs::create_directories(dst.parent_path(), ec);
        std::ofstream o(dst, std::ios::binary | std::ios::trunc);
        if (!o) return fail("Cannot write " + dst.u8string());
        uint64_t left = f.size, pos = f.offset;
        while (left) {
            size_t n = (size_t)std::min<uint64_t>(left, buf.size());
            if (!readAt(in, pos, buf.data(), n)) return fail("The disc image could not be read: " + f.path);
            o.write(buf.data(), (std::streamsize)n);
            if (!o) return fail("Writing failed (is the phone's storage full?): " + f.path);
            left -= n; pos += n; done += n;
            if (progress) progress(total ? (double)done / (double)total : 1.0, f.path.c_str());
        }
    }
    if (progress) progress(1.0, "");
    return 0;
}

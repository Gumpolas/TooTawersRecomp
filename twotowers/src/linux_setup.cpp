// The Two Towers Recompiled - Linux setup tool (twotowers-setup).
//
// The Linux counterpart of the Windows launcher's setup half: it checks and
// extracts the user's retail disc and edits twotowers_recomp.ini. The
// TwoTowers.sh script beside it runs it (with zenity dialogs when zenity is
// installed) and then starts the game. Settings that the game's own F10 menu
// covers (resolution, renderer, full screen, ...) are not repeated here.
//
//   twotowers-setup status              is the game installed? (exit 0 = yes)
//   twotowers-setup install <file.iso>  extract the disc into game_files/
//   twotowers-setup folder <dir>        use an extracted disc folder instead
//   twotowers-setup set <section> <key> <value>
//   twotowers-setup get <section> <key>
//   twotowers-setup desktop             add the game to the applications menu
//   twotowers-setup tr <English>        the launcher's words in the chosen language
//   twotowers-setup                     a small menu in the terminal
//
// "install" prints "PROGRESS <0-100>" lines while it extracts (for zenity).

#include <sys/stat.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>   /* _NSGetExecutablePath */
#endif

namespace fs = std::filesystem;
#include "../tools/ultra_textures/ultra_build.h"

#include "xiso_read.h"   /* (the disc image reader and kXbeSha256) */


static std::string lower(std::string s)
{
    for (auto &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// ───────────────────────────── ini ─────────────────────────────

static fs::path exeDir()
{
    std::error_code ec;
#if defined(__APPLE__)
    char buf[4096];
    uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) == 0) return fs::weakly_canonical(fs::path(buf), ec).parent_path();
    return fs::current_path();
#else
    fs::path p = fs::read_symlink("/proc/self/exe", ec);
    return ec ? fs::current_path() : p.parent_path();
#endif
}
static fs::path iniPath() { return exeDir() / "twotowers_recomp.ini"; }

static std::vector<std::string> iniLines()
{
    std::vector<std::string> v;
    std::ifstream in(iniPath());
    std::string l;
    while (std::getline(in, l)) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        v.push_back(l);
    }
    return v;
}

static std::string trim(std::string s)
{
    while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
    size_t i = 0;
    while (i < s.size() && isspace((unsigned char)s[i])) i++;
    return s.substr(i);
}

static std::string iniGet(const std::string &sec, const std::string &key, const std::string &def)
{
    std::string cur;
    for (auto &l : iniLines()) {
        std::string t = trim(l);
        if (t.empty() || t[0] == ';' || t[0] == '#') continue;
        if (t[0] == '[') { cur = lower(t.substr(1, t.find(']') - 1)); continue; }
        size_t eq = t.find('=');
        if (eq != std::string::npos && cur == lower(sec) && lower(trim(t.substr(0, eq))) == lower(key))
            return trim(t.substr(eq + 1));
    }
    return def;
}

// Keeps comments and order; changes the key in place, or adds it (and the
// section) if it is not there.
static bool iniSet(const std::string &sec, const std::string &key, const std::string &val)
{
    auto v = iniLines();
    std::string cur;
    int secEnd = -1, secAt = -1;
    for (int i = 0; i < (int)v.size(); i++) {
        std::string t = trim(v[i]);
        if (!t.empty() && t[0] == '[') {
            cur = lower(t.substr(1, t.find(']') - 1));
            if (cur == lower(sec)) secAt = i, secEnd = i + 1;
            continue;
        }
        if (cur != lower(sec)) continue;
        if (!t.empty()) secEnd = i + 1;
        if (t.empty() || t[0] == ';' || t[0] == '#') continue;
        size_t eq = t.find('=');
        if (eq != std::string::npos && lower(trim(t.substr(0, eq))) == lower(key)) {
            v[i] = key + "=" + val;
            goto write;
        }
    }
    if (secAt < 0) {
        if (!v.empty() && !trim(v.back()).empty()) v.push_back("");
        v.push_back("[" + sec + "]");
        v.push_back(key + "=" + val);
    } else {
        v.insert(v.begin() + secEnd, key + "=" + val);
    }
write:
    std::ofstream o(iniPath(), std::ios::trunc);
    for (auto &l : v) o << l << "\n";
    return (bool)o;
}

// ───────────────────────────── disc ─────────────────────────────

static fs::path findXbe(const fs::path &dir)
{
    std::error_code ec;
    for (auto &e : fs::directory_iterator(dir, ec))
        if (lower(e.path().filename().string()) == "default.xbe") return e.path();
    return {};
}

static bool xbeOk(const fs::path &dir, std::string *why)
{
    fs::path x = findXbe(dir);
    if (x.empty()) { if (why) *why = "default.xbe was not found in that folder."; return false; }
    std::ifstream in(x, std::ios::binary);
    std::vector<char> b(1 << 20);
    Sha256 s;
    while (in) {
        in.read(b.data(), (std::streamsize)b.size());
        s.add((const uint8_t *)b.data(), (size_t)in.gcount());
    }
    if (s.hex() != kXbeSha256) {
        if (why) *why = "That default.xbe is not the USA retail release this port was built from.";
        return false;
    }
    return true;
}

static fs::path currentGameDir()
{
    std::string g = iniGet("Paths", "game_dir", "");
    return g.empty() ? exeDir() / "game_files" : fs::path(g);
}

static int cmdStatus(bool quiet)
{
    std::string why;
    fs::path g = currentGameDir();
    if (fs::exists(g) && xbeOk(g, &why)) {
        if (!quiet) std::cout << "Game files ready: " << g.string() << "\n";
        return 0;
    }
    if (!quiet) std::cout << "Game files not installed yet (" << g.string() << ").\n";
    return 1;
}

static int cmdInstall(const fs::path &iso)
{
    std::vector<IsoFile> files;
    std::string err;
    fs::path out = exeDir() / "game_files";
    if (!scanIso(iso, files, err)) { std::cerr << "Error: " << err << "\n"; return 2; }
    auto xbe = std::find_if(files.begin(), files.end(), [](auto &f) { return lower(f.path) == "default.xbe"; });
    if (xbe == files.end()) { std::cerr << "Error: the disc has no default.xbe.\n"; return 2; }
    std::ifstream in(iso, std::ios::binary);
    {
        std::vector<uint8_t> xd(xbe->size);
        readAt(in, xbe->offset, xd.data(), xd.size());
        Sha256 s;
        s.add(xd.data(), xd.size());
        if (s.hex() != kXbeSha256) {
            std::cerr << "Error: this ISO is not the USA retail The Two Towers disc this port supports.\n";
            return 2;
        }
    }
    uint64_t total = 0, done = 0;
    for (auto &f : files) total += f.size;
    std::vector<char> buf(4 << 20);
    int lastPct = -1;
    try {
        fs::create_directories(out);
        for (auto &f : files) {
            fs::path dst = out / fs::u8path(f.path);
            if (f.dir) { fs::create_directories(dst); continue; }
            fs::create_directories(dst.parent_path());
            std::ofstream o(dst, std::ios::binary | std::ios::trunc);
            if (!o) throw std::runtime_error("cannot write " + dst.string());
            uint64_t left = f.size, pos = f.offset;
            while (left) {
                size_t n = (size_t)std::min<uint64_t>(left, buf.size());
                if (!readAt(in, pos, buf.data(), n)) throw std::runtime_error("read failed: " + f.path);
                o.write(buf.data(), (std::streamsize)n);
                if (!o) throw std::runtime_error("write failed (disk full?): " + dst.string());
                left -= n; pos += n; done += n;
                int pct = total ? (int)(done * 100 / total) : 100;
                if (pct != lastPct) {
                    lastPct = pct;
                    std::cout << "PROGRESS " << pct << "\n# Extracting " << f.path << "\n" << std::flush;
                }
            }
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 3;
    }
    iniSet("Paths", "game_dir", "");
    std::cout << "PROGRESS 100\nInstalled into " << out.string() << "\n";
    return 0;
}

static int cmdFolder(const fs::path &dir)
{
    std::string why;
    if (!xbeOk(dir, &why)) { std::cerr << "Error: " << why << "\n"; return 2; }
    iniSet("Paths", "game_dir", fs::absolute(dir).string());
    std::cout << "Using " << fs::absolute(dir).string() << "\n";
    return 0;
}

// A menu entry (and its icon) for this folder, in the user's applications.
static int cmdDesktop()
{
    const char *home = getenv("HOME");
    const char *xdg = getenv("XDG_DATA_HOME");
    if (!home && !xdg) { std::cerr << "Error: no home folder.\n"; return 2; }
    fs::path apps = (xdg && *xdg ? fs::path(xdg) : fs::path(home) / ".local" / "share") / "applications";
    std::error_code ec;
    fs::create_directories(apps, ec);
    fs::path dir = exeDir();
    std::ofstream o(apps / "twotowers-recompiled.desktop", std::ios::trunc);
    o << "[Desktop Entry]\nType=Application\nName=The Two Towers Recompiled\n"
         "Comment=The Lord of the Rings: The Two Towers (Xbox), recompiled for PC\n"
         "Exec=\"" << (dir / "TwoTowers.sh").string() << "\"\n"
         "Path=" << dir.string() << "\n"
         "Icon=" << (dir / "twotowers.png").string() << "\n"
         "Terminal=false\nCategories=Game;ActionGame;\n"
         "Actions=Launcher;\n\n"   // (1.9.9) right-click the entry: the launcher (mods, language, settings) before the game
         "[Desktop Action Launcher]\nName=Launcher (mods and settings)\n"
         "Exec=\"" << (dir / "TwoTowers.sh").string() << "\" --launcher\n";
    if (!o) { std::cerr << "Error: cannot write " << (apps / "twotowers-recompiled.desktop").string() << "\n"; return 2; }
    std::cout << "Added to your applications menu: " << (apps / "twotowers-recompiled.desktop").string() << "\n";
    return 0;
}

static std::string ask(const std::string &q)
{
    std::cout << q << std::flush;
    std::string a;
    std::getline(std::cin, a);
    return trim(a);
}

static int cmdUltra();
static int menu()
{
    for (;;) {
        std::cout << "\nThe Two Towers Recompiled -- setup\n";
        cmdStatus(false);
        std::cout << "  1) Install from an ISO (The Two Towers, USA)\n"
                     "  2) Use an extracted disc folder\n"
                     "  3) Full screen at start: " << iniGet("Display", "fullscreen", "0") << "\n"
                     "  4) Frame rate: " << iniGet("Display", "fps", "30") << "  (30 / 60 / 75 / 90 / 100 / 120 / 144 / 165 / 200 / 240 / 300 / unlocked; above 30 is experimental)\n"
                     "  5) ECTS 2002 HUD mod: " << iniGet("Mods", "e3_hud", "0") << "\n"
                     "  6) Button prompts: " << iniGet("Input", "prompts", "auto") << "  (auto / xbox / xboxone / playstation / keyboard)\n"
                     "  7) Extra heroes mod: Boromir, Gandalf, Frodo, Lurtz, Elrond, Uruk-hai, Sauron\n     (0 off / 1 on, unlock with Isildur and Orthanc / 2 on, unlocked for testing / 3 on, unlocked from the start): " << iniGet("Mods", "extra_heroes", "0") << "\n"
                     "  o) Orange health pickups (ECTS 2002): " << iniGet("Mods", "e3_pickups", "0") << "\n"
                     "  l) Language: " << iniGet("Language", "language", "en") << "  (en, or a folder in lang/)\n"
                     "  8) Add to the applications menu\n"
                     "  9) Play\n"
                     "  q) Quit\n"
                     "Press F10 in game for more settings.\n";
        std::string c = ask("> ");
        if (c == "1") { std::string p = ask("Path to the .iso: "); if (!p.empty()) cmdInstall(p); }
        else if (c == "2") { std::string p = ask("Folder with default.xbe: "); if (!p.empty()) cmdFolder(p); }
        else if (c == "3") iniSet("Display", "fullscreen", iniGet("Display", "fullscreen", "0") == "1" ? "0" : "1");
        else if (c == "4") {
            std::string f = iniGet("Display", "fps", "30");
            {
                static const char *seq[] = { "30", "60", "75", "90", "100", "120", "144", "165", "200", "240", "300", "unlocked" };
                size_t k = 0;
                while (k < 12 && f != seq[k]) k++;
                iniSet("Display", "fps", seq[k >= 11 ? 0 : k + 1]);
            }
        }
        else if (c == "5") iniSet("Mods", "e3_hud", iniGet("Mods", "e3_hud", "0") == "1" ? "0" : "1");
        else if (c == "6") {
            std::string p = lower(iniGet("Input", "prompts", "auto"));
            iniSet("Input", "prompts", p == "auto" ? "xbox" : p == "xbox" ? "xboxone" : p == "xboxone" ? "playstation" : p == "playstation" ? "keyboard" : "auto");
        }
        else if (c == "7") {
            std::string v = iniGet("Mods", "extra_heroes", "0");
            iniSet("Mods", "extra_heroes", v == "0" ? "1" : v == "1" ? "2" : v == "2" ? "3" : "0");   // 2: unlocked for testing; 3: from the start (progress counts)
        }
        else if (c == "o" || c == "O") iniSet("Mods", "e3_pickups", iniGet("Mods", "e3_pickups", "0") == "1" ? "0" : "1");
        else if (c == "l" || c == "L") {
            std::vector<std::string> codes{"en"};
            std::error_code ec;
            for (auto &e : fs::directory_iterator(exeDir() / "lang", ec))
                if (fs::exists(e.path() / "info.txt")) codes.push_back(e.path().filename().string());
            std::sort(codes.begin() + 1, codes.end());
            for (size_t i = 0; i < codes.size(); i++) {
                std::string name = codes[i] == "en" ? "English" : "";
                std::ifstream in(exeDir() / "lang" / codes[i] / "info.txt");
                std::string ln;
                while (std::getline(in, ln)) if (ln.compare(0, 5, "name=") == 0) name = ln.substr(5);
                std::cout << "   " << codes[i] << "  " << name << "\n";
            }
            std::string v = ask("Language code: ");
            if (std::find(codes.begin(), codes.end(), v) != codes.end()) iniSet("Language", "language", v);
            else if (!v.empty()) std::cout << "No such language.\n";
        }
        else if (c == "8") cmdDesktop();
        else if (c == "9") {
            if (cmdStatus(true) != 0) { std::cout << "Install the game files first.\n"; continue; }
            if (iniGet("Display", "ultra_textures", "0") == "1" && ultra_build::needed(exeDir())) cmdUltra();
            fs::path exe = exeDir() / "twotowers_recomp";
            if (const char *ge = getenv("TT_GAME_EXE")) { if (access(ge, F_OK) == 0 && access(ge, X_OK) != 0) { struct stat st_; if (stat(ge, &st_) == 0) chmod(ge, st_.st_mode | S_IXUSR); } if (access(ge, X_OK) == 0) exe = ge; unsetenv("TT_GAME_EXE"); }   // (2.0.1) the game that opened the launcher
            if (chdir(exeDir().c_str()) == 0) execl(exe.c_str(), exe.c_str(), (char *)nullptr);
            std::cerr << "Could not start " << exe.string() << "\n";
            return 1;
        }
        else if (c == "q" || c == "Q" || std::cin.eof()) return 0;
    }
}

// Ultra textures: the GLOS69 pack (downloaded separately) made into the
// files the game reads, once (tools/ultra_textures/ultra_build.h).
// "PROGRESS n" and "# text" lines, as install's, for a progress window.
static int cmdUltra()
{
    std::string err;
    int last = -1;
    int r = ultra_build::build(exeDir(), [&](double f, const std::string &what) {
        int p = (int)(f * 100);
        if (p != last) { last = p; std::cout << "PROGRESS " << p << "\n# Ultra textures (once): " << what << std::endl; }
    }, err);
    if (r) std::cerr << "Ultra textures: " << err << "\n";
    return r;
}

// (1.9.9) the launcher's words in the chosen language: lang/<code>/text.txt's "L:<English>\t<translation>" (the Windows
// launcher's own), else the English
static int cmdTr(const std::string &en)
{
    std::string code = iniGet("Language", "language", "en"), ln, out = en;
    if (!code.empty() && code != "en") {
        std::ifstream in(exeDir() / "lang" / code / "text.txt", std::ios::binary);
        std::string key = "L:" + en + "\t";
        while (std::getline(in, ln)) {
            if (!ln.empty() && ln.back() == '\r') ln.pop_back();
            if (ln.compare(0, key.size(), key) != 0) continue;
            std::string v = ln.substr(key.size());
            out.clear();
            for (size_t i = 0; i < v.size(); i++) {
                if (v[i] == '\\' && i + 1 < v.size()) { char c = v[++i]; out += c == 'n' ? '\n' : c == 't' ? '\t' : c; }
                else out += v[i];
            }
            break;
        }
    }
    std::cout << out << "\n";
    return 0;
}

int main(int argc, char **argv)
{
    std::string c = argc > 1 ? argv[1] : "";
    if (c == "status") return cmdStatus(argc > 2 && std::string(argv[2]) == "-q");
    if (c == "install" && argc > 2) return cmdInstall(argv[2]);
    if (c == "folder" && argc > 2) return cmdFolder(argv[2]);
    if (c == "desktop") return cmdDesktop();
    if (c == "tr" && argc > 2) return cmdTr(argv[2]);
    if (c == "ultra") return cmdUltra();
    if (c == "ultra-needed") return ultra_build::needed(exeDir()) ? 0 : 1;   // 0: the pack is there and not built yet
    if (c == "set" && argc > 4) return iniSet(argv[2], argv[3], argv[4]) ? 0 : 1;
    if (c == "get" && argc > 3) { std::cout << iniGet(argv[2], argv[3], "") << "\n"; return 0; }
    if (c.empty()) return menu();
    std::cerr << "usage: twotowers-setup [status | install <iso> | folder <dir> | desktop | ultra | ultra-needed | set <sec> <key> <val> | get <sec> <key>]\n";
    return 2;
}

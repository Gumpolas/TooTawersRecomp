// xiso_read.h -- the retail disc image (XISO / XDVDFS) read, and the USA release's default.xbe known by its SHA-256.
// Shared by twotowers-setup (linux_setup.cpp) and the Android app (android/android_tools.cpp: install from an ISO).
#ifndef TT_XISO_READ_H
#define TT_XISO_READ_H
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <set>
#include <string>
#include <vector>

namespace fs = std::filesystem;

static const char *kXbeSha256 = "ae2d1b5304b3e9572339b693a6a45ad0869bdaeec89aae374b5c14feebbb8d30";

// ───────────────────────────── SHA-256 ─────────────────────────────

struct Sha256 {
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t buf[64];
    uint64_t len = 0;
    size_t n = 0;
    static uint32_t ror(uint32_t x, int r) { return (x >> r) | (x << (32 - r)); }
    void block(const uint8_t *p)
    {
        static const uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        uint32_t w[64], a[8];
        for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | p[i * 4 + 3];
        for (int i = 16; i < 64; i++) {
            uint32_t s0 = ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        memcpy(a, h, sizeof a);
        for (int i = 0; i < 64; i++) {
            uint32_t S1 = ror(a[4], 6) ^ ror(a[4], 11) ^ ror(a[4], 25);
            uint32_t ch = (a[4] & a[5]) ^ (~a[4] & a[6]);
            uint32_t t1 = a[7] + S1 + ch + k[i] + w[i];
            uint32_t S0 = ror(a[0], 2) ^ ror(a[0], 13) ^ ror(a[0], 22);
            uint32_t mj = (a[0] & a[1]) ^ (a[0] & a[2]) ^ (a[1] & a[2]);
            uint32_t t2 = S0 + mj;
            a[7] = a[6]; a[6] = a[5]; a[5] = a[4]; a[4] = a[3] + t1;
            a[3] = a[2]; a[2] = a[1]; a[1] = a[0]; a[0] = t1 + t2;
        }
        for (int i = 0; i < 8; i++) h[i] += a[i];
    }
    void add(const uint8_t *p, size_t len_)
    {
        len += len_;
        while (len_) {
            size_t c = std::min(len_, 64 - n);
            memcpy(buf + n, p, c);
            n += c; p += c; len_ -= c;
            if (n == 64) { block(buf); n = 0; }
        }
    }
    std::string hex()
    {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80, z = 0;
        add(&pad, 1);
        while (n != 56) add(&z, 1);
        uint8_t L[8];
        for (int i = 0; i < 8; i++) L[i] = (uint8_t)(bits >> (56 - 8 * i));
        add(L, 8);
        std::string s;
        char b[9];
        for (uint32_t v : h) { snprintf(b, sizeof b, "%08x", v); s += b; }
        return s;
    }
};

// ───────────────────────────── XISO (XDVDFS) reader ─────────────────────────────

struct IsoFile {
    std::string path;
    uint64_t size = 0, offset = 0;
    bool dir = false;
};

static bool readAt(std::ifstream &in, uint64_t off, void *buf, size_t n)
{
    in.clear();
    in.seekg((std::streamoff)off);
    if (!in) return false;
    in.read((char *)buf, (std::streamsize)n);
    return (size_t)in.gcount() == n;
}

static bool scanIso(const fs::path &iso, std::vector<IsoFile> &files, std::string &err)
{
    std::ifstream in(iso, std::ios::binary);
    if (!in) { err = "Cannot open the ISO."; return false; }
    const uint64_t kSector = 2048, parts[] = {0, 0x18300000ULL, 0x0FD90000ULL, 0x02080000ULL};
    uint64_t part = 0;
    char magic[20];
    bool found = false;
    for (auto p : parts)
        if (readAt(in, p + 32 * kSector, magic, 20) && !memcmp(magic, "MICROSOFT*XBOX*MEDIA", 20)) { part = p; found = true; break; }
    if (!found) { err = "This is not an original Xbox disc image."; return false; }
    uint32_t rootSector = 0, rootSize = 0;
    readAt(in, part + 32 * kSector + 20, &rootSector, 4);
    readAt(in, part + 32 * kSector + 24, &rootSize, 4);
    std::function<void(uint32_t, uint32_t, const std::string &, int)> walkDir = [&](uint32_t sector, uint32_t size, const std::string &prefix, int depth) {
        if (!size || depth > 32 || size > 64u * 1024 * 1024) return;
        std::vector<uint8_t> t(size);
        if (!readAt(in, part + sector * kSector, t.data(), size)) return;
        std::set<uint32_t> seen;
        std::function<void(uint32_t)> node = [&](uint32_t off) {
            if (off + 14 > t.size() || !seen.insert(off).second) return;
            uint16_t l, r;
            uint32_t start, fsize;
            memcpy(&l, &t[off], 2);
            memcpy(&r, &t[off + 2], 2);
            memcpy(&start, &t[off + 4], 4);
            memcpy(&fsize, &t[off + 8], 4);
            uint8_t attr = t[off + 12], nlen = t[off + 13];
            if (l == 0xFFFF && r == 0xFFFF) return;
            if (off + 14 + nlen > t.size()) return;
            if (l) node(l * 4u);
            std::string name((const char *)&t[off + 14], nlen);
            if (!name.empty() && name != "." && name != ".." && name.find_first_of("/\\:") == std::string::npos) {
                IsoFile f;
                f.path = prefix.empty() ? name : prefix + "/" + name;
                f.dir = (attr & 0x10) != 0;
                f.size = f.dir ? 0 : fsize;
                f.offset = part + (uint64_t)start * kSector;
                files.push_back(f);
                if (f.dir) walkDir(start, fsize, f.path, depth + 1);
            }
            if (r) node(r * 4u);
        };
        node(0);
    };
    walkDir(rootSector, rootSize, "", 0);
    if (files.empty()) { err = "The disc image has no files."; return false; }
    return true;
}

#endif

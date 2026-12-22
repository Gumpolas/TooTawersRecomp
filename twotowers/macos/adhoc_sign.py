#!/usr/bin/env python3
"""adhoc_sign.py <thin arm64 or x86-64 Mach-O> [identifier]: (re)sign a Mach-O file ad hoc, as `codesign -s -` and
lld do -- for a cross build, where macOS's codesign is not at hand.

(2.0.5) Apple silicon runs only signed code. SDL's own framework binary, taken out of its framework and its seal
(Info.plist, CodeResources) left behind, was refused by Gatekeeper as "damaged"; signed again here ad hoc, as a plain
library (no resources to seal), it loads like the game's own. Any existing signature is replaced. The signature is the
one lld writes: a SuperBlob holding one CodeDirectory (SHA-256, 4 KB pages, version 0x20400, ad hoc).
"""
import hashlib
import struct
import sys

LC_SEGMENT_64, LC_CODE_SIGNATURE = 0x19, 0x1D
MH_EXECUTE = 2


def align(x, a):
    return (x + a - 1) // a * a


def sign(path, ident=None):
    d = bytearray(open(path, 'rb').read())
    magic, cputype, _, filetype, ncmds, _, _, _ = struct.unpack_from('<IiiIIIII', d, 0)
    assert magic == 0xFEEDFACF, 'not a thin 64-bit Mach-O'
    off, linkedit, text, cs = 32, None, None, None
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', d, off)
        if cmd == LC_SEGMENT_64:
            name = d[off + 8:off + 24].rstrip(b'\0')
            if name == b'__LINKEDIT':
                linkedit = off
            elif name == b'__TEXT':
                text = off
        elif cmd == LC_CODE_SIGNATURE:
            cs = off
        off += size
    assert linkedit is not None and text is not None
    if cs is None:
        raise SystemExit('no LC_CODE_SIGNATURE to fill (link with -headerpad or let the linker add one)')
    dataoff = struct.unpack_from('<I', d, cs + 8)[0]
    dataoff = align(dataoff, 16)
    page_align = 0x4000 if cputype == 0x0100000C else 0x1000

    if not ident:
        ident = path.rsplit('/', 1)[-1]
    identb = ident.encode() + b'\0'
    nslots = (dataoff + 4095) // 4096
    hdr = 88                                   # CodeDirectory version 0x20400
    ident_off = hdr
    hash_off = ident_off + len(identb)
    cd_len = hash_off + nslots * 32
    sb_len = 24 + cd_len                       # (SuperBlob, one index, padded to 8, as lld)
    total = align(sb_len, 16)

    # the load commands as they will be: the signature's size, __LINKEDIT reaching to its end
    struct.pack_into('<II', d, cs + 8, dataoff, total)
    le_fileoff = struct.unpack_from('<Q', d, linkedit + 40)[0]
    le_filesize = dataoff + total - le_fileoff
    struct.pack_into('<Q', d, linkedit + 48, le_filesize)                       # filesize
    struct.pack_into('<Q', d, linkedit + 32, le_filesize)                       # vmsize (as lld: the file size)
    del d[dataoff:]
    d += bytes(dataoff - len(d)) if len(d) < dataoff else b''

    text_fileoff, text_filesize = struct.unpack_from('<QQ', d, text + 40)
    hashes = b''.join(hashlib.sha256(bytes(d[i:min(i + 4096, dataoff)])).digest() for i in range(0, dataoff, 4096))
    cd = struct.pack('>IIIIIIIIIBBBBIIIIQQQQ',
                     0xFADE0C02, cd_len, 0x20400, 0x2 | (0x20000 if cputype == 0x0100000C else 0),
                     hash_off, ident_off, 0, nslots, dataoff,
                     32, 2, 0, 12, 0, 0, 0, 0, 0,
                     text_fileoff, text_filesize, 1 if filetype == MH_EXECUTE else 0)
    assert len(cd) == hdr
    cd += identb + hashes
    blob = struct.pack('>IIIIII', 0xFADE0CC0, sb_len, 1, 0, 24, 0) + cd
    d += blob + bytes(total - len(blob))
    open(path, 'wb').write(d)


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    sign(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None)

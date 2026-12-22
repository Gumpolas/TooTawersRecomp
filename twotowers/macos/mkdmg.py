#!/usr/bin/env python3
"""mkdmg.py <folder> <out.dmg> [volume name]: a macOS disk image of a folder, made on any system.

(2.0.5) The Mac package as a disk image: macOS mounts it instead of unpacking it, so the programs keep their run permission
however the download is opened (a .tar.gz or .zip saved and unpacked one way or another lost it: "you do not have appropriate
access privileges" for TwoTowers.command). The image is ISO 9660 with Rock Ridge (each file's Unix mode, long names), which
macOS's disk images open as they are; dragging the folder out of it (Finder) keeps the modes.

Needs pycdlib (pip install pycdlib).
"""
import os
import stat
import sys

import pycdlib


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    src, out = sys.argv[1], sys.argv[2]
    vol = (sys.argv[3] if len(sys.argv) > 3 else os.path.basename(os.path.normpath(src)))[:32]
    top = os.path.basename(os.path.normpath(src))
    iso = pycdlib.PyCdlib()
    iso.new(interchange_level=3, rock_ridge="1.09", joliet=None, vol_ident=vol.upper().replace(" ", "_")[:32])
    n = [0]

    def nm(prefix):
        n[0] += 1
        return "%s%06d" % (prefix, n[0])

    def walk(host, isodir):
        for e in sorted(os.listdir(host)):
            p = os.path.join(host, e)
            st = os.lstat(p)
            if stat.S_ISDIR(st.st_mode):
                d = isodir.rstrip("/") + "/" + nm("D")
                iso.add_directory(d, rr_name=e, file_mode=0o040755)
                walk(p, d)
            elif stat.S_ISREG(st.st_mode):
                mode = 0o100755 if st.st_mode & 0o111 else 0o100644
                iso.add_file(p, isodir.rstrip("/") + "/" + nm("F") + ".;1", rr_name=e, file_mode=mode)

    root = "/" + nm("D")
    iso.add_directory(root, rr_name=top, file_mode=0o040755)
    walk(src, root)
    iso.write(out)
    iso.close()
    print("Disk image: %s" % out)


if __name__ == "__main__":
    main()

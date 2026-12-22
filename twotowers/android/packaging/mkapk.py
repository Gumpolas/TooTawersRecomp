#!/usr/bin/env python3
"""Build and sign an APK for a NativeActivity app, without Google's SDK tools.

  mkapk.py out.apk --lib arm64-v8a/libtwotowers.so=path [--asset name=path ...] [--key key.pem --cert cert.der]

Writes the binary AndroidManifest.xml itself (AXML), zips, and signs with APK Signature Scheme v2 (RSA 2048, SHA-256).
"""
import argparse, hashlib, io, os, struct, zipfile, datetime

# ---------------- binary XML (AXML) ----------------
ANDROID_NS = "http://schemas.android.com/apk/res/android"
ATTR_IDS = {  # android.R.attr
    "theme": 0x01010000, "label": 0x01010001, "icon": 0x01010002, "name": 0x01010003,
    "hasCode": 0x0101000c, "debuggable": 0x0101000f, "exported": 0x01010010, "launchMode": 0x0101001d,
    "screenOrientation": 0x0101001e, "configChanges": 0x0101001f, "value": 0x01010024,
    "versionCode": 0x0101021b, "versionName": 0x0101021c, "minSdkVersion": 0x0101020c,
    "targetSdkVersion": 0x01010270, "hardwareAccelerated": 0x010102d3, "isGame": 0x010103f4,
    "extractNativeLibs": 0x010104ea, "glEsVersion": 0x01010281, "required": 0x0101028e,
    "resizeableActivity": 0x010104f6, "appCategory": 0x01010545,
    "drawable": 0x01010199, "roundIcon": 0x0101052c,
}
T_REF, T_STR, T_DEC, T_HEX, T_BOOL = 0x01, 0x03, 0x10, 0x11, 0x12

def axml(tree):
    """tree: (tag, [(ns_android?, name, type, value)], [children])"""
    res_names, other = [], []
    def collect(node):
        tag, attrs, kids = node
        for a in attrs:
            ns, name, ty, val = a
            if ns and name in ATTR_IDS:
                if name not in res_names: res_names.append(name)
            elif name not in other: other.append(name)
            if ty == T_STR and val not in other: other.append(val)
        if tag not in other: other.append(tag)
        for k in kids: collect(k)
    collect(tree)
    res_names.sort(key=lambda n: ATTR_IDS[n])
    for s in ("android", ANDROID_NS):
        if s not in other: other.append(s)
    strings = res_names + [s for s in other if s not in res_names]
    idx = {s: i for i, s in enumerate(strings)}

    def pool():
        offs, data = [], b""
        for s in strings:
            offs.append(len(data)); u = s.encode("utf-16-le")
            data += struct.pack("<H", len(s)) + u + b"\0\0"
        while len(data) % 4: data += b"\0"
        hdr = 28; start = hdr + 4 * len(strings)
        body = b"".join(struct.pack("<I", o) for o in offs) + data
        return struct.pack("<HHIIIIII", 0x0001, hdr, hdr + len(body), len(strings), 0, 0, start, 0) + body
    def resmap():
        body = b"".join(struct.pack("<I", ATTR_IDS[n]) for n in res_names)
        return struct.pack("<HHI", 0x0180, 8, 8 + len(body)) + body
    out = []
    ns_pre, ns_uri = idx["android"], idx[ANDROID_NS]
    out.append(struct.pack("<HHIIiII", 0x0100, 16, 24, 1, -1, ns_pre, ns_uri))
    def elem(node, line=[1]):
        tag, attrs, kids = node
        line[0] += 1
        recs = []
        for ns, name, ty, val in attrs:
            nsi = ns_uri if ns else 0xFFFFFFFF
            if ty == T_STR: raw, data = idx[val], idx[val]
            elif ty == T_BOOL: raw, data = 0xFFFFFFFF, 0xFFFFFFFF if val else 0
            else: raw, data = 0xFFFFFFFF, val & 0xFFFFFFFF
            recs.append((ATTR_IDS.get(name, 0x7FFFFFFF) if ns else 0x7FFFFFFF, struct.pack("<IIIHBBI", nsi, idx[name], raw, 8, 0, ty, data)))
        recs.sort(key=lambda r: r[0])
        ab = b"".join(r[1] for r in recs)
        body = struct.pack("<IIHHHHHH", 0xFFFFFFFF, idx[tag], 0x14, 0x14, len(recs), 0, 0, 0) + ab
        out.append(struct.pack("<HHIIi", 0x0102, 16, 16 + len(body), line[0], -1) + body)
        for k in kids: elem(k, line)
        out.append(struct.pack("<HHIIiII", 0x0103, 16, 24, line[0], -1, 0xFFFFFFFF, idx[tag]))
    elem(tree)
    out.append(struct.pack("<HHIIiII", 0x0101, 16, 24, 1, -1, ns_pre, ns_uri))
    body = pool() + resmap() + b"".join(out)
    return struct.pack("<HHI", 0x0003, 8, 8 + len(body)) + body

def manifest(pkg, label, vcode, vname, lib, min_sdk=26, target_sdk=35, icon=False):
    A = True
    act = ("activity", [
        (A, "name", T_STR, "android.app.NativeActivity"), (A, "label", T_STR, label), (A, "exported", T_BOOL, True),
        (A, "screenOrientation", T_DEC, 6),          # sensorLandscape
        (A, "configChanges", T_HEX, 0x0FF0),   # orientation|keyboard|keyboardHidden|navigation|screenLayout|uiMode|screenSize|smallestScreenSize: not restarted
        (A, "launchMode", T_DEC, 1),                 # singleTop
        (A, "theme", T_REF, 0x01030007),             # @android:style/Theme.NoTitleBar.Fullscreen
        (A, "resizeableActivity", T_BOOL, False),
    ], [
        ("meta-data", [(A, "name", T_STR, "android.app.lib_name"), (A, "value", T_STR, lib)], []),
        ("intent-filter", [], [
            ("action", [(A, "name", T_STR, "android.intent.action.MAIN")], []),
            ("category", [(A, "name", T_STR, "android.intent.category.LAUNCHER")], []),
        ]),
    ])
    app_attrs = [(A, "label", T_STR, label), (A, "hasCode", T_BOOL, False), (A, "extractNativeLibs", T_BOOL, True),
                 (A, "isGame", T_BOOL, True), (A, "appCategory", T_DEC, 0), (A, "hardwareAccelerated", T_BOOL, True)]
    if icon: app_attrs += [(A, "icon", T_REF, 0x7f010000), (A, "roundIcon", T_REF, 0x7f010001)]
    app = ("application", app_attrs, [act])
    root = ("manifest", [(False, "package", T_STR, pkg), (A, "versionCode", T_DEC, vcode), (A, "versionName", T_STR, vname)], [
        ("uses-sdk", [(A, "minSdkVersion", T_DEC, min_sdk), (A, "targetSdkVersion", T_DEC, target_sdk)], []),
        ("uses-feature", [(A, "glEsVersion", T_HEX, 0x00030000), (A, "required", T_BOOL, True)], []),
        ("uses-permission", [(A, "name", T_STR, "android.permission.VIBRATE")], []),   # (2.0.5: game pads' rumble)
        app,
    ])
    return axml(root)

# ---------------- resources.arsc (the app's icon) ----------------
def strpool(strings):
    offs, data = [], b""
    for t in strings:
        offs.append(len(data)); u = t.encode("utf-16-le")
        data += struct.pack("<H", len(t)) + u + b"\0\0"
    while len(data) % 4: data += b"\0"
    hdr = 28; start = hdr + 4 * len(strings)
    body = b"".join(struct.pack("<I", o) for o in offs) + data
    return struct.pack("<HHIIIIII", 0x0001, hdr, hdr + len(body), len(strings), 0, 0, start, 0) + body

def res_config(density=0, sdk=0):
    c = bytearray(64)
    struct.pack_into("<I", c, 0, 64)
    struct.pack_into("<H", c, 14, density)
    struct.pack_into("<H", c, 24, sdk)
    return bytes(c)

def arsc(entries):
    """entries: [(name, {config_bytes: file_path})] -- type mipmap, ids 0x7f010000 + index, every value a file"""
    values = []
    for _, cfgs in entries:
        for path in cfgs.values():
            if path not in values: values.append(path)
    vidx = {v: i for i, v in enumerate(values)}
    keys = [n for n, _ in entries]
    configs = []
    for _, cfgs in entries:
        for c in cfgs:
            if c not in configs: configs.append(c)
    chunks = b""
    # type spec: which configs each entry varies by (density 0x0100, version 0x0400)
    spec = struct.pack("<BBHI", 1, 0, 0, len(entries)) + b"".join(struct.pack("<I", 0x0500) for _ in entries)
    chunks += struct.pack("<HHI", 0x0202, 16, 8 + len(spec)) + spec
    for c in configs:
        offs, data = [], b""
        for i, (_, cfgs) in enumerate(entries):
            if c not in cfgs: offs.append(0xFFFFFFFF); continue
            offs.append(len(data))
            data += struct.pack("<HHI", 8, 0, i) + struct.pack("<HBBI", 8, 0, 0x03, vidx[cfgs[c]])
        hsize = 20 + 64
        start = hsize + 4 * len(entries)
        body = struct.pack("<BBHII", 1, 0, 0, len(entries), start) + c + b"".join(struct.pack("<I", o) for o in offs) + data
        chunks += struct.pack("<HHI", 0x0201, hsize, 8 + len(body)) + body
    tpool, kpool = strpool(["mipmap"]), strpool(keys)
    name = "com.twotowers.recomp".encode("utf-16-le").ljust(256, b"\0")
    phdr = 288
    pbody_head = struct.pack("<I", 0x7f) + name + struct.pack("<IIIII", phdr, 1, phdr + len(tpool), len(keys), 0)
    pkg = struct.pack("<HHI", 0x0200, phdr, phdr + len(tpool) + len(kpool) + len(chunks)) + pbody_head + tpool + kpool + chunks
    gpool = strpool(values)
    return struct.pack("<HHII", 0x0002, 12, 12 + len(gpool) + len(pkg), 1) + gpool + pkg

def adaptive_icon_xml():
    A = True
    return axml(("adaptive-icon", [], [
        ("background", [(A, "drawable", T_REF, 0x7f010003)], []),
        ("foreground", [(A, "drawable", T_REF, 0x7f010002)], []),
    ]))

# ---------------- APK Signature Scheme v2 ----------------
def lp(b): return struct.pack("<I", len(b)) + b

def sign_v2(apk, key_pem, cert_der):
    from cryptography.hazmat.primitives import serialization, hashes
    from cryptography.hazmat.primitives.asymmetric import padding
    key = serialization.load_pem_private_key(open(key_pem, "rb").read(), None)
    cert = open(cert_der, "rb").read()
    data = open(apk, "rb").read()
    eocd = data.rfind(b"PK\x05\x06")
    cd_size, cd_off = struct.unpack("<II", data[eocd + 12:eocd + 20])
    entries, cd, eo = data[:cd_off], data[cd_off:cd_off + cd_size], bytearray(data[eocd:])
    def chunks(b):
        return [b[i:i + 1048576] for i in range(0, len(b), 1048576)] or []
    parts = []
    for sec in (entries, cd, bytes(eo)):   # (EOCD's CD offset: the signing block's start, which is cd_off: unchanged here)
        for c in chunks(sec): parts.append(hashlib.sha256(b"\xa5" + struct.pack("<I", len(c)) + c).digest())
    top = hashlib.sha256(b"\x5a" + struct.pack("<I", len(parts)) + b"".join(parts)).digest()
    ALG = 0x0103
    digests = lp(lp(struct.pack("<I", ALG) + lp(top)))
    certs = lp(lp(cert))
    signed = digests + certs + lp(b"")
    sig = key.sign(signed, padding.PKCS1v15(), hashes.SHA256())
    pub = key.public_key().public_bytes(serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo)
    signer = lp(signed) + lp(lp(struct.pack("<I", ALG) + lp(sig))) + lp(pub)
    v2 = lp(lp(signer))
    pair = struct.pack("<Q", 4 + len(v2)) + struct.pack("<I", 0x7109871a) + v2
    blen = len(pair) + 8 + 16
    block = struct.pack("<Q", blen) + pair + struct.pack("<Q", blen) + b"APK Sig Block 42"
    struct.pack_into("<I", eo, 16, cd_off + len(block))
    open(apk, "wb").write(entries + block + cd + bytes(eo))

def make_key(key_pem, cert_der):
    from cryptography import x509
    from cryptography.x509.oid import NameOID
    from cryptography.hazmat.primitives import serialization, hashes
    from cryptography.hazmat.primitives.asymmetric import rsa
    k = rsa.generate_private_key(public_exponent=65537, key_size=2048)
    nm = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "TwoTowers Recompiled")])
    now = datetime.datetime(2026, 1, 1)
    c = (x509.CertificateBuilder().subject_name(nm).issuer_name(nm).public_key(k.public_key()).serial_number(1)
         .not_valid_before(now).not_valid_after(now + datetime.timedelta(days=365 * 30)).sign(k, hashes.SHA256()))
    open(key_pem, "wb").write(k.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.PKCS8, serialization.NoEncryption()))
    open(cert_der, "wb").write(c.public_bytes(serialization.Encoding.DER))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out"); ap.add_argument("--lib", action="append", default=[]); ap.add_argument("--asset", action="append", default=[]); ap.add_argument("--assetdir", action="append", default=[])
    ap.add_argument("--key", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "apk-key.pem"))
    ap.add_argument("--cert", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "apk-cert.der"))
    ap.add_argument("--package", default="com.twotowers.recomp"); ap.add_argument("--label", default="Two Towers")
    ap.add_argument("--vcode", type=int, default=1); ap.add_argument("--vname", default="0.1")
    ap.add_argument("--libname", default="twotowers")
    ap.add_argument("--icondir", default="")
    a = ap.parse_args()
    if not os.path.exists(a.key): make_key(a.key, a.cert)
    tmp = a.out + ".tmp"
    with zipfile.ZipFile(tmp, "w") as z:
        def add(name, data, comp=zipfile.ZIP_DEFLATED):
            zi = zipfile.ZipInfo(name, (2026, 1, 1, 0, 0, 0)); zi.compress_type = comp; zi.external_attr = 0o644 << 16
            if comp == zipfile.ZIP_STORED:   # (stored data 4-byte aligned, as zipalign: resources.arsc must be)
                off = z.fp.tell() + 30 + len(name.encode())
                pad = (-(off + 4)) % 4
                zi.extra = struct.pack("<HH", 0xD935, pad) + b"\0" * pad
            z.writestr(zi, data)
        add("AndroidManifest.xml", manifest(a.package, a.label, a.vcode, a.vname, a.libname, icon=bool(a.icondir)))
        if a.icondir:
            dens = [("mdpi", 160), ("hdpi", 240), ("xhdpi", 320), ("xxhdpi", 480), ("xxxhdpi", 640)]
            ent = {"ic_launcher": {}, "ic_launcher_round": {}, "ic_launcher_foreground": {}, "ic_launcher_background": {}}
            for dn, dv in dens:
                c = res_config(dv, 4)
                for key, src in (("ic_launcher", "ic_launcher_%s.png"), ("ic_launcher_round", "ic_launcher_round_%s.png"),
                                 ("ic_launcher_foreground", "ic_fg_%s.png"), ("ic_launcher_background", "ic_bg_%s.png")):
                    path = "res/mipmap-%s-v4/%s.png" % (dn, key)
                    add(path, open(os.path.join(a.icondir, src % dn), "rb").read(), zipfile.ZIP_STORED)
                    ent[key][c] = path
            c26 = res_config(0xFFFE, 26)
            add("res/mipmap-anydpi-v26/ic_launcher.xml", adaptive_icon_xml())
            ent["ic_launcher"][c26] = "res/mipmap-anydpi-v26/ic_launcher.xml"
            ent["ic_launcher_round"][c26] = "res/mipmap-anydpi-v26/ic_launcher.xml"
            add("resources.arsc", arsc([(k, ent[k]) for k in ("ic_launcher", "ic_launcher_round", "ic_launcher_foreground", "ic_launcher_background")]), zipfile.ZIP_STORED)
        for l in a.lib:
            n, p = l.split("=", 1); add("lib/" + n, open(p, "rb").read())
        for s in a.asset:
            n, p = s.split("=", 1); add("assets/" + n, open(p, "rb").read())
        for s in a.assetdir:   # prefix=dir: every file below dir, as assets/prefix/<path>
            n, d = s.split("=", 1)
            for root, dirs, files in os.walk(d):
                dirs.sort()
                for f in sorted(files):
                    full = os.path.join(root, f); rel = os.path.relpath(full, d).replace(os.sep, "/")
                    ext = f.rsplit(".", 1)[-1].lower()
                    add("assets/" + n + "/" + rel, open(full, "rb").read(), zipfile.ZIP_STORED if ext in ("png", "jpg", "ogg", "mp3", "wma", "xma", "zip", "gz") else zipfile.ZIP_DEFLATED)
    sign_v2(tmp, a.key, a.cert)
    os.replace(tmp, a.out)
    print("wrote", a.out, os.path.getsize(a.out), "bytes")

if __name__ == "__main__":
    main()

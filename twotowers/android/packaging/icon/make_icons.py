# make_icons.py -- the app's Android icons (legacy, round, adaptive layers) from twotowers/resources/app_icon.ico
from PIL import Image, ImageDraw, ImageFilter
import os
_ico=Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'resources', 'app_icon.ico')); _ico.size=max(_ico.info['sizes'])
E_=_ico.convert('RGBA')   # the .exe's own icon, 256 x 256 (the Android icons are made from it: run in this folder)
BG=(28,22,14,255); EDGE=(150,118,52,255)
def legacy(n): return E_.resize((n,n),Image.LANCZOS)
def round_(n):
    S=256*4; big=E_.resize((S,S),Image.LANCZOS)
    inner=big.crop((S*20//256,S*20//256,S*236//256,S*236//256)).resize((S*232//256,S*232//256),Image.LANCZOS)
    im=Image.new('RGBA',(S,S),(0,0,0,0)); d=ImageDraw.Draw(im)
    o=S*8/256; d.ellipse([o,o,S-o,S-o],fill=EDGE)
    m=Image.new('L',(S,S),0); w=S*14/256; ImageDraw.Draw(m).ellipse([w,w,S-w,S-w],fill=255)
    pad=Image.new('RGBA',(S,S),BG); pad.paste(inner,(S*12//256,S*12//256))
    im.paste(pad,(0,0),m)
    return im.resize((n,n),Image.LANCZOS)
def adaptive(n):
    # the ring (and its glow) of the .exe's icon, as big as on the .exe's tile inside the visible 72 of 108
    S=n*4; bg=Image.new('RGBA',(S,S),BG)
    tile=S*72/108.0*0.93; sc=tile/240.0
    src=E_.crop((28,28,228,228)); sz=int(200*sc)
    src=src.resize((sz,sz),Image.LANCZOS)
    m=Image.new('L',(sz,sz),0); r=sz/2; ImageDraw.Draw(m).ellipse([r-r*0.98,r-r*0.98,r+r*0.98,r+r*0.98],fill=255)
    m=m.filter(ImageFilter.GaussianBlur(sz*0.01))
    fg=Image.new('RGBA',(S,S),(28,22,14,0)); src.putalpha(m); fg.paste(src,((S-sz)//2,(S-sz)//2))
    return bg.resize((n,n),Image.LANCZOS), fg.resize((n,n),Image.LANCZOS)
for name,n in [('mdpi',48),('hdpi',72),('xhdpi',96),('xxhdpi',144),('xxxhdpi',192)]:
    legacy(n).save(f'ic_launcher_{name}.png'); round_(n).save(f'ic_launcher_round_{name}.png')
for name,n in [('mdpi',108),('hdpi',162),('xhdpi',216),('xxhdpi',324),('xxxhdpi',432)]:
    b,f=adaptive(n); b.save(f'ic_bg_{name}.png'); f.save(f'ic_fg_{name}.png')
legacy(512).save('icon_512.png')
b,f=adaptive(432); ad=Image.alpha_composite(b,f).crop((72,72,360,360)).resize((240,240),Image.LANCZOS)
prev=Image.new('RGBA',(1010,260),(235,235,235,255))
cm=Image.new('L',(240,240),0); ImageDraw.Draw(cm).ellipse([0,0,240,240],fill=255); prev.paste(ad,(10,10),cm)
sm=Image.new('L',(240,240),0); ImageDraw.Draw(sm).rounded_rectangle([0,0,240,240],radius=56,fill=255); prev.paste(ad,(260,10),sm)
l=round_(240); prev.paste(l,(510,10),l)
e=legacy(240); prev.paste(e,(760,10),e)
prev.save('preview.png')

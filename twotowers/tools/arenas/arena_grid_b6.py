"""B6: an arena file from a TT_VS_ARENAGRID survey (versus_arena_grid.inc). Usage: arena_grid_b6.py RUN [OUTDIR] [K=V...]
Cells of 2 units: good = on a pathmap at that height (walk=1), the level's start test (spot=1) and 4 units of room over it.
Two cells joined: both good, height step <= STEP (0.8) and no wall between (wx/wy ray clear).
The zone: the axis-aligned rectangle of joined cells (no missing join inside, height span <= SPAN 6), sides MIN..MAX cells
(8..18 = 16..36 units), the best of size x nearness to the survey's middle (where the 1v1 already starts). Spawns at a square
round its middle snapped to cells 2 cells in from the edge with every neighbour joined; respawns the spawns and 4 mid-edges.
Camera: 16-DMAX (36) away, HMIN-HMAX (6-14) up (no high Diablo view); its volume the zone VM (16) out. Writes OUTDIR/LL_name.ini and a .json."""
import json,math,re,sys
from pathlib import Path
NAMES=["mount_doom","weathertop","gates_of_moria","balins_tomb","amon_hen","fangorn","plains_of_rohan","westfold",
       "road_to_helms_deep","deeping_wall","breached_wall","hornburg_courtyard","orthanc","orthanc_summit"]
TITLES={0:"Mount Doom",1:"Weathertop",2:"Gates of Moria",3:"Balin's Tomb",4:"Amon Hen",5:"Fangorn Forest",6:"Plains of Rohan",
        8:"Road to Helm's Deep",9:"Deeping Wall",10:"Breached Wall",11:"Hornburg Courtyard",12:"Orthanc",13:"Orthanc Summit"}
run=Path(sys.argv[1]);out=Path(sys.argv[2]) if len(sys.argv)>2 and '=' not in sys.argv[2] else Path(__file__).parent/'arenas_b6'
opt=dict(GROUND=0,STEP=0.8,SPAN=6.0,MIN=8,MAX=18,NEAR=0.004,CX=None,CY=None,S=8.0,DMAX=36,HMIN=6,HMAX=14,VM=16)
for a in sys.argv[2:]:
    if '=' in a:k,v=a.split('=',1);opt[k]=float(v)
txt=(run/'log.txt').read_text(encoding='latin-1')
b=re.search(r'\[ARENAGRID\] BEGIN level=(\d+) code=\d+ center=([-\d.]+),([-\d.]+),([-\d.]+) step=2 n=(\d+)',txt)
assert b and '[ARENAGRID] END' in txt,'no complete survey'
lv=int(b[1]);cx,cy,cz=float(b[2]),float(b[3]),float(b[4]);n=int(b[5]);h=n//2
if opt['CX'] is not None:cx0,cy0=opt['CX'],opt['CY']
else:cx0,cy0=cx,cy
C={}
for m in re.finditer(r'\[ARENAGRID\] ([-\d.]+) ([-\d.]+) ([-\d.]+) walk=(-?\d) spot=(\d) head=([\d.]+) wx=([\d.]+) wy=([\d.]+)',txt):
    x,y,z=float(m[1]),float(m[2]),float(m[3]);i=round((x-cx)/2)+h;j=round((y-cy)/2)+h
    C[i,j]=dict(x=x,y=y,z=z,good=(opt['GROUND'] or m[4]=='1' and m[5]=='1') and float(m[6])>=0.99,wx=float(m[7]),wy=float(m[8]))
def good(i,j):return (i,j) in C and C[i,j]['good']
def jx(i,j):return good(i,j) and good(i+1,j) and C[i,j]['wx']>=0.99 and abs(C[i,j]['z']-C[i+1,j]['z'])<=opt['STEP']
def jy(i,j):return good(i,j) and good(i,j+1) and C[i,j]['wy']>=0.99 and abs(C[i,j]['z']-C[i,j+1]['z'])<=opt['STEP']
# prefix sums: bad cells, bad x-joins, bad y-joins
def pref(f):
    P=[[0]*(n+1) for _ in range(n+1)]
    for i in range(n):
        for j in range(n):P[i+1][j+1]=P[i][j+1]+P[i+1][j]-P[i][j]+(0 if f(i,j) else 1)
    return P
def rs(P,i0,j0,i1,j1):return 0 if i1<i0 or j1<j0 else P[i1+1][j1+1]-P[i0][j1+1]-P[i1+1][j0]+P[i0][j0]
BC=pref(good);BX=pref(jx);BY=pref(jy)
cands=[]
lo,hi=int(opt['MIN']),int(opt['MAX'])
for w in range(lo,hi+1):
    for t in range(lo,hi+1):
        if max(w,t)>1.6*min(w,t):continue
        for i0 in range(0,n-w+1):
            for j0 in range(0,n-t+1):
                i1,j1=i0+w-1,j0+t-1
                if rs(BC,i0,j0,i1,j1) or rs(BX,i0,j0,i1-1,j1) or rs(BY,i0,j0,i1,j1-1):continue
                mx=cx+2*((i0+i1)/2-h);my=cy+2*((j0+j1)/2-h);d=math.hypot(mx-cx0,my-cy0)
                cands.append((w*t*(1-opt['NEAR']*d),i0,j0,i1,j1,d))
cands.sort(reverse=True)
best=None
for c in cands[:5000]:
    _,i0,j0,i1,j1,d=c;zs=[C[i,j]['z'] for i in range(i0,i1+1) for j in range(j0,j1+1)]
    if max(zs)-min(zs)<=opt['SPAN']:best=c;break
assert best,'no zone'
_,i0,j0,i1,j1,d=best;zs=[C[i,j]['z'] for i in range(i0,i1+1) for j in range(j0,j1+1)]
X0,Y0=C[i0,j0]['x']-0.5,C[i0,j0]['y']-0.5;X1,Y1=C[i1,j1]['x']+0.5,C[i1,j1]['y']+0.5;MX,MY=(X0+X1)/2,(Y0+Y1)/2
inner=[(i,j) for i in range(i0+2,i1-1) for j in range(j0+2,j1-1)]
def snap(px,py,used):
    bestc=None;bd=1e9
    for i,j in inner:
        c=C[i,j]
        if any(math.hypot(c['x']-u[0],c['y']-u[1])<6 for u in used):continue
        dd=math.hypot(c['x']-px,c['y']-py)
        if dd<bd:bd=dd;bestc=(c['x'],c['y'],c['z'])
    return bestc
s=min(opt['S'],(min(X1-X0,Y1-Y0))/2-5)
def ring(k):
    if k==2:return [(MX-s*0.6,MY-s*0.6),(MX+s*0.6,MY+s*0.6)]
    if k==3:return [(MX+s*math.cos(math.radians(a)),MY+s*math.sin(math.radians(a))) for a in (90,210,330)]
    return [(MX-s,MY-s),(MX+s,MY-s),(MX+s,MY+s),(MX-s,MY+s)]
def head(p,q):return math.degrees(math.atan2(q[1]-p[1],q[0]-p[0]))
spawns={}
for k in (2,3,4):
    used=[];pts=[]
    for px,py in ring(k):
        q=snap(px,py,used);assert q,('no spawn',k);used.append(q);pts.append(q)
    gx=sum(p[0] for p in pts)/k;gy=sum(p[1] for p in pts)/k
    spawns[k]=[(p[0],p[1],p[2],(head(p,pts[1]) if k==2 and i==0 else head(p,pts[0]) if k==2 else head(p,(gx,gy)))) for i,p in enumerate(pts)]
resp=list(spawns[4]);used=[p[:2] for p in resp]
for px,py in ((MX,Y0+4),(X1-4,MY),(MX,Y1-4),(X0+4,MY)):
    q=snap(px,py,used)
    if q:used.append(q[:2]);resp.append(q+(0,))
L=['; The128ReBits mod v2, block 6. Generated by arena_grid_b6.py from the test run %s (a grid of camera rays and the level\'s pathmaps).'%run.name,
   '; Fixed zone: a rectangle of walkable cells with no walls inside. Checked with bots only; not yet tested in a human match.',
   '[arena]','level = %d'%lv,'name = %s'%TITLES.get(lv,NAMES[lv]),'kill_z = %.3f'%(min(zs)-8),'ceiling_z = %.3f'%(max(zs)+30),'',
   '[bounds]']+['p = %.3f,%.3f'%q for q in ((X0,Y0),(X0,Y1),(X1,Y1),(X1,Y0))]
for k in (2,3,4):L+=['','[spawns%d]'%k]+['s = %.3f,%.3f,%.3f,%.3f'%p for p in spawns[k]]
L+=['','[respawn]']+['r = %.3f,%.3f,%.3f'%p[:3] for p in resp]
L+=['','[camera]','min_dist = 16','max_dist = %g'%opt['DMAX'],'min_height = %g'%opt['HMIN'],'max_height = %g'%opt['HMAX'],'',
    '[camera_volume]','box = %.3f,%.3f,%.3f,%.3f,%.3f,%.3f'%(X0-opt['VM'],Y0-opt['VM'],min(zs)+3,X1+opt['VM'],Y1+opt['VM'],max(zs)+20),'',
    '; occluder: none measured; the camera uses its collision rays.']
out.mkdir(exist_ok=True);f=out/('%02d_%s.ini'%(lv,NAMES[lv]))
f.write_text('\n'.join(L)+'\n',encoding='ascii',newline='\r\n')
info=dict(run=str(run),level=lv,zone=[X0,Y0,X1,Y1],size=[X1-X0,Y1-Y0],z=[min(zs),max(zs)],from_center=d,
          good_cells=sum(c['good'] for c in C.values()),cells=len(C),candidates=len(cands))
f.with_suffix('.json').write_text(json.dumps(info,indent=1));print(f,json.dumps(info))

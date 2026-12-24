"""Official texts and dubbed movies from the player's own PS2 PAL disc (Spain, Italy, France, Germany).

The PS2 disc carries the same text tables as the Xbox one (BFF v9, OBSS 900 / OBST 905) and the same
movies with their own dub. Nothing from the disc is distributed: this runs on the player's computer.

Texts. Subtitles are paired by their own key (hash + start + end). Menu texts are numbered, so a table is
only accepted when the proper names line up. Texts that speak about buttons, memory cards or the console
itself keep the community wording, because the PS2 ones would name the wrong buttons.
Movies. ttfmv.exe keeps the original picture byte for byte and puts the dub in its place.
"""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import json,os,re,struct,subprocess,sys
sys.path.insert(0,str(Path(__file__).parent))
import pal_lang_pack as pl
import voces_ps2_extra as pv

LANGUAGES=pv.LANGUAGES
BOOT={'sles_512.52':'en','sles_512.53':'fr','sles_512.54':'de','sles_512.55':'it','sles_512.56':'es'}
NAMES={'es':'Español','de':'Deutsch','fr':'Français','it':'Italiano'}
CHUNK=4*1024*1024
PLATFORM=re.compile(r'x-?box|play ?station|ps2|memory ?card|hard dis[ck]|\bbuttons?\b|trigger|thumb ?stick|analog|directional pad|d-pad|controller|joystick|(?-i:\b[Pp]ress (?:the )?[ABXY]\b)|\(8 ?mb\)',re.I)
CONSOLE=re.compile(r'x-?box|play ?station|ps2|memory ?cards?|dual ?shock|tarjeta de memoria|carte m[ée]moire|speicherkarte|scheda di memoria|\(8 ?mb\)|△|○|□|✕|tri[áa]ngulo|triangolo|dreieck-?taste',re.I)
ANCHORS=re.compile(r'Aragorn|Legolas|Gimli|Isildur|Gandalf|Frodo|Boromir|Saruman|Sauron|Balrog|Isengard|Moria|Fangorn|Rohan|Orthanc|Uruk',re.I)
FORMAT=re.compile(r'%[-+0-9.]*[a-zA-Z]')

def iso_rows(path):
 """{lower-case path: (offset, size)} of an ISO 9660 image, or None when it is something else."""
 d=pv.Disc.__new__(pv.Disc);d.path=Path(path);d.initial=d.path.stat();d.rows={}
 try:d._walk_iso()
 except (ValueError,UnicodeDecodeError,struct.error,IndexError):return None
 return d.rows

class Disc:
 """Texts and movies need the disc to be this game and this language; the exact pressing is only required for the extra voices."""
 def __init__(self,path,language):
  if language not in LANGUAGES:raise ValueError('PS2_LANGUAGE')
  self.path=Path(path);self.language=language
  if not self.path.is_file():raise ValueError('PS2_ISO_FILE_REQUIRED')
  self.initial=self.path.stat();self.rows=iso_rows(self.path)
  if self.rows is None:raise ValueError('PS2_ISO9660_REQUIRED')
  found=language_of(self.rows)
  if found is None:raise ValueError('PS2_DISC_REQUIRED')
  if found!=language:raise ValueError('PS2_WRONG_LANGUAGE: '+language)
 def copy(self,name,target):
  offset,left=self.rows[name];target=Path(target);target.parent.mkdir(parents=True,exist_ok=True)
  with self.path.open('rb') as f,target.open('wb') as o:
   f.seek(offset)
   while left:
    b=f.read(min(left,CHUNK))
    if not b:raise ValueError('PS2_ISO_TRUNCATED')
    o.write(b);left-=len(b)
  return target
 def unchanged(self):
  now=self.path.stat()
  if (now.st_size,now.st_mtime_ns)!=(self.initial.st_size,self.initial.st_mtime_ns):raise ValueError('PS2_ISO_CHANGED')

def language_of(rows):
 """Language of a The Two Towers PS2 PAL disc; None when it is another game."""
 if not rows or 'system.cnf' not in rows or not any(p.startswith('worlds/13amon1.') for p in rows):return None
 for boot,language in BOOT.items():
  if boot in rows:return language
 for c in LANGUAGES:
  if any(p.startswith('fmv/'+c+'/') for p in rows):return c
 return None

def text(units):return ''.join(map(chr,units))
def usable(english,translation):
 a,b=text(english),text(translation)
 if PLATFORM.search(a) or CONSOLE.search(b):return False
 if set(re.findall(r'\d+',b))-set(re.findall(r'\d+',a)):return False   # e.g. the fixed save slots of the PS2 menu
 if sorted(FORMAT.findall(a))!=sorted(FORMAT.findall(b)):return False
 return not any((ord(c)<32 and c not in '\n\r\t') or 0xe000<=ord(c)<0xf900 for c in b)

def pairs(usa_path,ps2_path,variant,stats):
 usa,ps2=pl.load(usa_path),pl.load(ps2_path);tu=[s for t,s in pl.tables_of(usa,0) if t in (900,905)];tp=[s for t,s in pl.tables_of(ps2,0) if t in (900,905)]
 subtitles={}
 for kind,entries in tp:
  if kind=='OBST':
   for key,units in entries:
    if key[0] and units:subtitles.setdefault(key,set()).add(units)
 menus=[e for k,e in tp if k=='OBSS'];english_menus=[e for k,e in tu if k=='OBSS'];out=[]
 for kind,entries in tu:
  if kind!='OBST':continue
  for key,units in entries:
   other=subtitles.get(key)
   if not key[0] or not units or set(units)=={0x20}:continue
   if other is None or len(other)!=1:stats['entradas_distintas']+=1;continue
   out.append((units,next(iter(other))))
 if len(menus)!=len(english_menus):stats['tablas_distintas'].append((os.path.basename(usa_path),len(english_menus),len(menus)))
 else:
  for english,other in zip(english_menus,menus):
   other=dict(other);rows=[(s,other[i]) for i,s in english if s and set(s)!={0x20} and other.get(i)]
   anchors=[(set(x.lower() for x in ANCHORS.findall(text(a))),text(b).lower()) for a,b in rows if ANCHORS.search(text(a))]
   good=sum(all(n in b for n in names) for names,b in anchors)
   if len(anchors)<10 or good<0.8*len(anchors):stats['tablas_distintas'].append((os.path.basename(usa_path),len(english),len(other),good,len(anchors)));continue
   out+=rows
 kept=[p for p in out if usable(*p)];stats['textos_de_consola']=stats.get('textos_de_consola',0)+len(out)-len(kept)
 return kept

def build_text(game,disc,community,outdir,work,report,log=print):
 """lang/pal-<code>/ from the PS2 disc, through the same writer that the Xbox PAL edition uses."""
 code=disc.language;work=Path(work);game=Path(game);missing=[]
 for name in ('startup.BFF','credits.BFF','mainmenu.BFF'):
  if 'ui/'+name.lower() in disc.rows:disc.copy('ui/'+name.lower(),work/code/'UI'/name)
 (work/code/'Worlds').mkdir(parents=True,exist_ok=True)
 for p in sorted((game/'Worlds').iterdir()):
  if len(p.suffix)==4 and p.suffix[:3].lower()=='.bf':
   name='worlds/'+p.name.lower()
   if name in disc.rows:disc.copy(name,work/code/'Worlds'/(p.stem+'.sf'+p.suffix[3]))
 for p in sorted(work.rglob('*')):
  if not p.is_file():continue
  try:pl.tables_of(pl.load(p),0)
  except Exception:missing.append(p.name);p.unlink()   # not the expected format: community text stays
 pl.build(str(game),str(work),str(community),str(outdir),'pal-'+code,code,0,code,NAMES[code]+' (PS2 PAL original)',report,pairs=pairs)
 row=report['pal-'+code];row['fuente']='PS2 PAL';row['archivos_no_leidos']=missing;disc.unchanged()
 return row

def build_movies(game,disc,out,tool,skip=(),log=print):
 """lang/fmv/<code>/<movie>.bik for each movie whose dub on the disc matches the original."""
 out=Path(out);out.mkdir(parents=True,exist_ok=True);jobs=[];rows={}
 for p in sorted((Path(game)/'FMV').iterdir()):
  base=p.stem.lower();name='fmv/'+disc.language+'/'+base+'.fmv'
  if p.suffix.lower()!='.bik' or base in skip:continue
  if name not in disc.rows:rows[base]={'status':'not_on_disc'};continue
  jobs.append((base,p,*disc.rows[name]))
 def one(job):
  base,original,offset,size=job;target=out/(base+'.bik');temporary=out/(base+'.tmp')
  r=subprocess.run([str(tool),str(original),str(disc.path),str(offset),str(size),str(temporary)],capture_output=True,timeout=600,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
  try:info=json.loads(r.stdout.decode('utf-8','replace').strip().splitlines()[-1])
  except (ValueError,IndexError):info={'status':'error','error':'exit '+str(r.returncode)}
  if 'BINK_AUDIO_TRACKS' in str(info.get('error')):info={'status':'no_audio'}   # silent original, nothing to dub
  if r.returncode==0 and info.get('status')=='ok' and temporary.is_file():os.replace(temporary,target)
  else:
   temporary.unlink(missing_ok=True)
   if r.returncode==0:info['status']='error'
  return base,info
 with ThreadPoolExecutor(max(1,min(4,(os.cpu_count() or 2)//2))) as pool:
  for i,(base,info) in enumerate(pool.map(one,jobs),1):
   rows[base]=info;log('MOVIE %s %d/%d'%(disc.language,i,len(jobs)))
 disc.unchanged()
 if not any(out.glob('*.bik')):out.rmdir()
 return rows

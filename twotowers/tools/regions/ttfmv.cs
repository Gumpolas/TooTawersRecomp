// Puts the soundtrack of a PS2 movie (from the player's own disc) into the matching Xbox .bik movie.
// The picture is kept byte for byte; only the Bink Audio (DCT) packets are written again.
// Build: csc /platform:x64 /optimize+ ttfmv.cs   (the csc.exe of the .NET Framework that Windows has; Mono's mcs too)
// Usage: ttfmv <original.bik> <file with the PS2 movie> <offset> <size> <output.bik>
// Prints one JSON line. Exit code: 0 written, 3 not the same movie, or the disc carries the same English track (nothing written), 4 no audio, 1 error.
// Bitstream layout as documented by FFmpeg's decoder (binkaudio.c, bink.c). No RAD software is used.
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;

namespace TTModSetup {
static class PS2Movie {
 static readonly int[] Freqs={100,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,24500};
 static readonly int[] Rle={2,3,4,5,6,8,9,10,11,12,13,14,15,16,32,64};
 const double QStep=0.15289164787221953823;
 class Frame {public uint Key;public byte[] Audio;public int Video,VideoLength,Blocks;public uint Announced;}

 // ---- transform: exact inverse pair, DCT-II / DCT-III through one complex FFT of N points
 sealed class Dct {
  readonly int n;readonly int[] rev;readonly double[] wr,wi,cr,ci,re,im;
  public Dct(int size){n=size;rev=new int[n];wr=new double[n/2];wi=new double[n/2];cr=new double[n];ci=new double[n];re=new double[n];im=new double[n];
   int bits=0;while(1<<bits<n)bits++;for(int i=0;i<n;i++){int r=0;for(int b=0;b<bits;b++)if((i>>b&1)!=0)r|=1<<(bits-1-b);rev[i]=r;cr[i]=Math.Cos(Math.PI*i/(2.0*n));ci[i]=Math.Sin(Math.PI*i/(2.0*n));}
   for(int i=0;i<n/2;i++){wr[i]=Math.Cos(2*Math.PI*i/n);wi[i]=-Math.Sin(2*Math.PI*i/n);}}
  void Fft(){for(int i=0;i<n;i++){int j=rev[i];if(j>i){double t=re[i];re[i]=re[j];re[j]=t;t=im[i];im[i]=im[j];im[j]=t;}}
   for(int len=2;len<=n;len<<=1){int half=len/2,step=n/len;for(int s=0;s<n;s+=len)for(int k=0;k<half;k++){double a=wr[k*step],b=wi[k*step];int p=s+k,q=p+half;double x=re[q]*a-im[q]*b,y=re[q]*b+im[q]*a;re[q]=re[p]-x;im[q]=im[p]-y;re[p]+=x;im[p]+=y;}}}
  public void Forward(float[] x,int at,double gain,double[] c){for(int i=0;i<n/2;i++){re[i]=Get(x,at+2*i)*gain;re[n-1-i]=Get(x,at+2*i+1)*gain;}Array.Clear(im,0,n);Fft();for(int k=0;k<n;k++)c[k]=re[k]*cr[k]+im[k]*ci[k];}
  static double Get(float[] x,int i){return i>=0&&i<x.Length?x[i]:0;}
  public void Inverse(double[] c,double[] y){ // conjugate trick: IFFT(V)=conj(FFT(conj V))/n and the result is real
   for(int k=0;k<n;k++){double a=c[k],b=k==0?0:-c[n-k];re[k]=a*cr[k]-b*ci[k];im[k]=-(a*ci[k]+b*cr[k]);}
   Fft();for(int i=0;i<n/2;i++){y[2*i]=re[i]/n;y[2*i+1]=re[n-1-i]/n;}}
 }

 sealed class Codec {
  public readonly int Ch,N,Ov,Step,Nb;public readonly double Root;public readonly int[] Bands;public readonly Dct T;
  public Codec(int rate,int ch){Ch=ch;N=1<<(rate<22050?9:rate<44100?10:11);Ov=N/16;Step=N-Ov;Root=Math.Sqrt(N)/32768.0;
   int half=(rate+1)/2;Nb=1;while(Nb<25&&half>Freqs[Nb-1])Nb++;Bands=new int[Nb+1];Bands[0]=2;for(int i=1;i<Nb;i++)Bands[i]=(int)((long)Freqs[i-1]*N/half)&~1;Bands[Nb]=N;T=new Dct(N);}
 }

 sealed class BitReader {readonly byte[] d;public int P;public readonly int Length;public BitReader(byte[] data){d=data;Length=data.Length*8;}
  public uint Get(int n){uint v=0;if(P+n>Length)throw new InvalidDataException("BINK_AUDIO_TRUNCATED");for(int i=0;i<n;){int bit=P&7,take=Math.Min(8-bit,n-i);v|=(uint)((d[P>>3]>>bit)&((1<<take)-1))<<i;i+=take;P+=take;}return v;}
  public void Align(){P+=-P&31;}}
 sealed class BitWriter {readonly List<byte> d=new List<byte>(4096);ulong v;int n;
  public void Put(uint value,int bits){if(bits==0)return;v|=((ulong)value&((1UL<<bits)-1))<<n;n+=bits;while(n>=8){d.Add((byte)v);v>>=8;n-=8;}}
  public void Align(){int total=d.Count*8+n;Put(0,-total&31);}
  public byte[] ToArray(){return d.ToArray();}}

 // Decodes one packet and appends its PCM to the reference track (only used to line up both sound tracks).
 static int Decode(Codec cd,byte[] packet,List<float>[] output,double[][] previous){
  var br=new BitReader(packet);br.Get(32);int blocks=0,N=cd.N,count=cd.Ov*cd.Ch;var c=new double[N];var y=new double[N];var q=new double[cd.Nb];
  while(br.Length-br.P>=32){br.Get(2);
   for(int channel=0;channel<cd.Ch;channel++){
    Array.Clear(c,0,N);for(int k=0;k<2;k++){int power=(int)br.Get(5);uint m=br.Get(23);bool s=br.Get(1)!=0;c[k]=(s?-1:1)*m*Math.Pow(2,power-23);}
    for(int k=0;k<cd.Nb;k++)q[k]=Math.Exp(Math.Min(br.Get(8),95u)*QStep);
    int band=0,i=2;double scale=q[0];
    while(i<N){int end=Math.Min(N,br.Get(1)!=0?i+Rle[br.Get(4)]*8:i+8);int width=(int)br.Get(4);
     if(width==0){i=end;while(cd.Bands[band]<i)scale=q[band++];}
     else while(i<end){if(cd.Bands[band]==i)scale=q[band++];int v=(int)br.Get(width);if(v!=0&&br.Get(1)!=0)v=-v;c[i++]=scale*v;}}
    c[0]*=2;for(int k=0;k<N;k++)c[k]*=cd.Root;cd.T.Inverse(c,y);
    var p=previous[channel];if(p!=null)for(int k=0;k<cd.Ov;k++){int j=channel+cd.Ch*k;y[k]=(p[k]*(count-j)+y[k]*j)/count;}
    else p=previous[channel]=new double[cd.Ov];
    Array.Copy(y,cd.Step,p,0,cd.Ov);for(int k=0;k<cd.Step;k++)output[channel].Add((float)y[k]);}
   br.Align();blocks++;}
  return blocks;
 }
 static void PutFloat(BitWriter w,double v){bool negative=v<0;v=Math.Abs(v);if(v<Math.Pow(2,-23)){w.Put(0,29);return;}
  int p=0;while(p<31&&v>=Math.Pow(2,p))p++;double m=Math.Round(v*Math.Pow(2,23-p));w.Put((uint)p,5);w.Put((uint)Math.Min(m,(1<<23)-1),23);w.Put(negative?1u:0u,1);}
 static void Encode(Codec cd,BitWriter w,double[] X,int bits){
  int N=cd.N;for(int k=0;k<N;k++)X[k]/=cd.Root;PutFloat(w,X[0]*0.5);PutFloat(w,X[1]);double limit=(1<<bits)-1;var v=new int[N];
  for(int b=0;b<cd.Nb;b++){double peak=0;for(int k=cd.Bands[b];k<cd.Bands[b+1];k++)peak=Math.Max(peak,Math.Abs(X[k]));int qi=peak>limit?Math.Min(95,(int)Math.Ceiling(Math.Log(peak/limit)/QStep)):0;w.Put((uint)qi,8);double q=Math.Exp(qi*QStep);
   for(int k=cd.Bands[b];k<cd.Bands[b+1];k++)v[k]=(int)Math.Max(-32767,Math.Min(32767,Math.Round(X[k]/q)));}
  int i=2;while(i<N){int zeros=i;while(zeros<N&&v[zeros]==0)zeros++;int best=-1;
   if(zeros>=Math.Min(i+8,N)){for(int r=15;r>=0;r--)if(Math.Min(i+Rle[r]*8,N)<=zeros){best=r;break;}
    if(best>=0){w.Put(1,1);w.Put((uint)best,4);w.Put(0,4);i=Math.Min(i+Rle[best]*8,N);}else{w.Put(0,1);w.Put(0,4);i=Math.Min(i+8,N);}continue;}
   int end=Math.Min(i+8,N),max=0,width=0;for(int k=i;k<end;k++)max=Math.Max(max,Math.Abs(v[k]));while(max>>width!=0)width++;w.Put(0,1);w.Put((uint)width,4);
   for(;i<end;i++){w.Put((uint)Math.Abs(v[i]),width);if(v[i]!=0)w.Put(v[i]<0?1u:0u,1);}}
 }

 // ---- PS2 side: chunks "tag + length"; VBLK holds PS-ADPCM, 48 kHz stereo, 0x2000 bytes of each channel in turn
 static float[][] ReadPS2(string path,long offset,int size){
  var sound=new List<byte>(size/4);using(var f=new FileStream(path,FileMode.Open,FileAccess.Read,FileShare.Read)){var h=new byte[8];long pos=0;
   while(pos+8<=size){f.Position=offset+pos;if(f.Read(h,0,8)!=8)break;int n=BitConverter.ToInt32(h,4);if(n<8||pos+n>size)break;
    if(h[0]=='V'&&h[1]=='B'&&h[2]=='L'&&h[3]=='K'){var b=new byte[n-8];int got=0;while(got<b.Length){int r=f.Read(b,got,b.Length-got);if(r<=0)throw new EndOfStreamException("PS2_ISO_TRUNCATED");got+=r;}sound.AddRange(b);}pos+=n;}}
  int half=sound.Count/0x4000*0x2000+Math.Min(0x2000,sound.Count%0x4000/2);if(half<16)return null;half&=~15;
  var a=sound.ToArray();var result=new float[2][];
  for(int ch=0;ch<2;ch++){var o=result[ch]=new float[half/16*28];double h1=0,h2=0;int at=0;
   for(int block=0;block<half;block+=16){int chunk=block/0x2000,left=Math.Min(0x2000,(a.Length-chunk*0x4000)/2);int src=chunk*0x4000+(ch==1?left:0)+block%0x2000;
    int coef=a[src]>>4,shift=a[src]&15,flag=a[src+1];if(coef>4)coef=0;if(shift>12)shift=9;int c1=C1[coef],c2=C2[coef];
    for(int i=0;i<28;i++){int nibble=(a[src+2+(i>>1)]>>((i&1)*4))&15;if(nibble>7)nibble-=16;double s=flag==7?0:(nibble<<12>>shift)+Math.Truncate((h1*c1+h2*c2)/64);s=Math.Max(-32768,Math.Min(32767,s));h2=h1;h1=s;o[at++]=(float)(s/32768);}}}
  return result;
 }
 static readonly int[] C1={0,60,115,98,122},C2={0,0,-52,-55,-60};
 static float[] Resample(float[] x,int from,int to){if(from==to)return x;double ratio=(double)from/to,cut=Math.Min(1,1/ratio)*0.97;const int half=24;var y=new float[(int)((long)x.Length*to/from)];
  for(int i=0;i<y.Length;i++){double center=i*ratio,sum=0,weight=0;int first=(int)Math.Ceiling(center-half/cut),last=(int)Math.Floor(center+half/cut);
   for(int k=Math.Max(0,first);k<=last&&k<x.Length;k++){double d=(k-center)*cut,w=(d==0?1:Math.Sin(Math.PI*d)/(Math.PI*d))*(0.5+0.5*Math.Cos(Math.PI*d/half));sum+=x[k]*w;weight+=w;}y[i]=weight==0?0:(float)(sum/weight);}
  return y;}

 // ---- lining up: 10 ms loudness envelopes, +-3 s
 static double[] Envelope(float[][] x,int hop){int n=x[0].Length/hop;var e=new double[n];for(int i=0;i<n;i++){double s=0;for(int k=0;k<hop;k++){double m=0;foreach(var c in x)m+=c[i*hop+k];s+=Math.Abs(m/x.Length);}e[i]=s/hop;}return e;}
 static double Correlation(double[] a,int ia,double[] b,int ib,int n){double sa=0,sb=0,saa=0,sbb=0,sab=0;for(int i=0;i<n;i++){double x=a[ia+i],y=b[ib+i];sa+=x;sb+=y;saa+=x*x;sbb+=y*y;sab+=x*y;}double d=(saa-sa*sa/n)*(sbb-sb*sb/n);return d<=0?-2:(sab-sa*sb/n)/Math.Sqrt(d);}
 static uint U32(byte[] d,int at){if(at+4>d.Length)throw new InvalidDataException("BINK_TRUNCATED");return BitConverter.ToUInt32(d,at);}

 public static int Convert(string original,string source,long offset,int size,string output,out string report){
  report="";byte[] d=File.ReadAllBytes(original);if(d.Length<0x3c||d[0]!='B'||d[1]!='I'||d[2]!='K'||d[3]!='i')throw new InvalidDataException("BINK_FORMAT");
  int count=(int)U32(d,8);if(U32(d,0x28)!=1||count<1||count>1000000)throw new InvalidDataException("BINK_AUDIO_TRACKS");
  int rate=BitConverter.ToUInt16(d,0x30),flags=BitConverter.ToUInt16(d,0x32),ch=(flags&0x2000)!=0?2:1;if((flags&0x1000)==0)throw new InvalidDataException("BINK_AUDIO_NOT_DCT");
  const int table=0x38;var frames=new Frame[count];int end=(int)U32(d,4)+8;if(end>d.Length)throw new InvalidDataException("BINK_TRUNCATED");
  for(int i=0;i<count;i++){uint index=U32(d,table+4*i);int a=(int)(index&~1u),b=i+1<count?(int)(U32(d,table+4*i+4)&~1u):end,n=(int)U32(d,a);if(n<0||a+4+n>b||b>end)throw new InvalidDataException("BINK_FRAME");
   var audio=new byte[n];Array.Copy(d,a+4,audio,0,n);frames[i]=new Frame{Key=index&1,Audio=audio,Video=a+4+n,VideoLength=b-a-4-n};}
  var cd=new Codec(rate,ch);var pcm=new List<float>[ch];var previous=new double[ch][];for(int c=0;c<ch;c++)pcm[c]=new List<float>();int blocks=0;
  foreach(var f in frames){if(f.Audio.Length<4)continue;f.Announced=U32(f.Audio,0);f.Blocks=Decode(cd,f.Audio,pcm,previous);blocks+=f.Blocks;}
  var ps2=ReadPS2(source,offset,size);if(ps2==null||blocks==0){report="{\"status\":\"no_audio\"}";return 4;}
  var reference=new float[ch][];for(int c=0;c<ch;c++)reference[c]=pcm[c].ToArray();
  float[][] dub;if(ch==2)dub=new[]{Resample(ps2[0],48000,rate),Resample(ps2[1],48000,rate)};else{var m=new float[ps2[0].Length];for(int i=0;i<m.Length;i++)m[i]=(ps2[0][i]+ps2[1][i])/2;dub=new[]{Resample(m,48000,rate)};}
  int hop=rate/100;double[] ea=Envelope(dub,hop),eb=Envelope(reference,hop);double best=-2;int lag=0;
  for(int L=-300;L<=300;L++){int ia=Math.Max(0,L),ib=Math.Max(0,-L),n=Math.Min(ea.Length-ia,eb.Length-ib);if(n<50)continue;double r=Correlation(ea,ia,eb,ib,n);if(r>best){best=r;lag=L;}}
  int shift=lag*hop;double pr=0,pd=0;int overlap=Math.Min(reference[0].Length,dub[0].Length-shift);
  for(int c=0;c<ch;c++)for(int i=0;i<overlap;i++){pr+=(double)reference[c][i]*reference[c][i];int j=i+shift;if(j>=0&&j<dub[c].Length)pd+=(double)dub[c][j]*dub[c][j];}
  double gain=Math.Max(0.25,Math.Min(4,Math.Sqrt(pr/Math.Max(pd,1e-9))));
  report=String.Format(CultureInfo.InvariantCulture,"{{\"status\":\"{0}\",\"correlation\":{1:F3},\"shift_ms\":{2},\"gain\":{3:F3},\"seconds_original\":{4:F2},\"seconds_ps2\":{5:F2},\"rate\":{6},\"channels\":{7}}}",best<0.3?"different_movie":best>0.96?"same_audio":"ok",best,-lag*10,gain,(double)reference[0].Length/rate,(double)dub[0].Length/rate,rate,ch);
  if(best<0.3||best>0.96)return 3;
  foreach(var track in dub)for(int i=0;i<track.Length;i++)track[i]=(float)Math.Max(-1,Math.Min(1,track[i]*gain));
  var X=new double[cd.N];int block=0;foreach(var f in frames){if(f.Blocks==0){f.Audio=new byte[0];continue;}var w=new BitWriter();w.Put(f.Announced,32);
   for(int k=0;k<f.Blocks;k++,block++){w.Put(0,2);for(int c=0;c<ch;c++){cd.T.Forward(dub[c],shift+block*cd.Step,1,X);Encode(cd,w,X,8);}w.Align();}f.Audio=w.ToArray();}
  long pos=table+4L*(count+1);int largest=0;var header=new byte[table];Array.Copy(d,header,table);using(var m=new MemoryStream())using(var o=new BinaryWriter(m)){
   o.Write(header);foreach(var f in frames){o.Write((uint)pos|f.Key);int n=4+f.Audio.Length+f.VideoLength;pos+=n;largest=Math.Max(largest,n);}if(pos>int.MaxValue)throw new InvalidDataException("BINK_TOO_LARGE");o.Write((uint)pos);
   foreach(var f in frames){o.Write((uint)f.Audio.Length);o.Write(f.Audio);o.Write(d,f.Video,f.VideoLength);}
   o.Flush();m.Position=4;o.Write((uint)(pos-8));m.Position=12;o.Write((uint)largest);o.Flush();File.WriteAllBytes(output,m.ToArray());}
  return 0;
 }
 static int Main(string[] a){try{if(a.Length!=5)throw new ArgumentException("USAGE: ttfmv <original.bik> <file> <offset> <size> <output.bik>");string report;int code=Convert(a[0],a[1],long.Parse(a[2],CultureInfo.InvariantCulture),int.Parse(a[3],CultureInfo.InvariantCulture),a[4],out report);Console.WriteLine(report);return code;}
  catch(Exception e){Console.WriteLine("{\"status\":\"error\",\"error\":\""+e.Message.Replace("\\","/").Replace("\"","'")+"\"}");return 1;}}
}}

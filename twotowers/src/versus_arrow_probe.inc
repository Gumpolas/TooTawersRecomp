/* The128ReBits: block 4 traces the visible projectile before choosing its judge. */
static unsigned vs_b4_probe_count[VS_MAXP];
static struct {uint32_t p,sh,born,last;int who,pid,steps;} vs_b4_trace[128];
static void vs_b4_trace_launch(uint32_t p,uint32_t sh,uint32_t pid)
{
    int me=vs4_slot_of(sh),i;if(!tt_vs_on() || !getenv("TT_VS_ARROWLOG4") || me<0 || p<0x10000u)return;
    if(getenv("TT_VS_ARROWPROBE4"))vs_b4_probe_count[me]++;
    i=(p>>4)&127;vs_b4_trace[i].p=p;vs_b4_trace[i].sh=sh;vs_b4_trace[i].who=me;vs_b4_trace[i].born=coop_now();vs_b4_trace[i].last=0;vs_b4_trace[i].steps=0;vs_b4_trace[i].pid=(int)pid;
    tt_dbg("[ARROW4] LAUNCH t=%u P%d pr=%08X pid=%u start=%.3f,%.3f,%.3f aim=%.3f,%.3f,%.3f vel=%.3f,%.3f,%.3f owner=%08X\n",coop_now(),me+1,p,pid,MEMF(p+0x3E8),MEMF(p+0x3EC),MEMF(p+0x3F0),MEMF(p+0x3F8),MEMF(p+0x3FC),MEMF(p+0x400),MEMF(p+0x448),MEMF(p+0x44C),MEMF(p+0x450),MEM32(p+0x11C));
}
static void vs_b4_trace_step(uint32_t p)
{
    int i=(p>>4)&127;uint32_t now=coop_now();
    if(!getenv("TT_VS_ARROWLOG4") || vs_b4_trace[i].p!=p || now-vs_b4_trace[i].born>2000u)return;
    if(vs_b4_trace[i].steps++<5 || now-vs_b4_trace[i].last>=100u){vs_b4_trace[i].last=now;
        tt_dbg("[ARROW4] STEP t=%u P%d pr=%08X age=%u pos=%.3f,%.3f,%.3f last=%.3f,%.3f,%.3f next=%.3f,%.3f,%.3f active=%08X\n",now,vs_b4_trace[i].who+1,p,now-vs_b4_trace[i].born,MEMF(p+0xF0),MEMF(p+0xF4),MEMF(p+0xF8),MEMF(p+0x418),MEMF(p+0x41C),MEMF(p+0x420),MEMF(p+0x408),MEMF(p+0x40C),MEMF(p+0x410),MEM32(p+0x110));}
}
static void vs_b4_trace_hit(uint32_t p,uint32_t q)
{
    uint32_t sh;int me,v;uint32_t hit;if(!tt_vs_on() || !getenv("TT_VS_ARROWLOG4") || p<0x10000u || q<0x10000u)return;
    sh=MEM32(p+0x11C);me=vs4_slot_of(sh);if(me<0)return;hit=MEM32(q+0x68);v=vs4_slot_of(hit);
    tt_dbg("[ARROW4] CONTACT t=%u P%d pr=%08X object=%08X victim=P%d role=%u hp=%d pos=%.3f,%.3f,%.3f\n",coop_now(),me+1,p,hit,v+1,hit>=0x10000u?MEM32(hit+0x114):0,hit>=0x10000u?(int32_t)MEM32(hit+0x2FC):0,MEMF(p+0xF0),MEMF(p+0xF4),MEMF(p+0xF8));
}
static int vs_b4_probe_pad(CoopPad *o,int me,uint32_t now)
{
    static int placed=-1;int p,n=vs_nslots(),sh,v;uint32_t a,elapsed,start=getenv("TT_VS_ARROWCYCLE4")?1500u:5000u;if(!getenv("TT_VS_ARROWPROBE4"))return 0;
    sh=atoi(getenv("TT_VS_ARROWPROBE4"))-1;if(sh<0 || sh>=n)return 0;v=(sh+1)%n;
    if(vs_state!=0)return 1;elapsed=now-vs_round_t0;
    if(placed!=vs_round && me==0 && elapsed>=500u){float d=getenv("TT_VS_ARROWDIST4")?(float)atof(getenv("TT_VS_ARROWDIST4")):18.0f;int side=0;
        for(p=0;p<n;p++){float x=-99,y=-259,z[3];VsArenaPoint c={{0,0,0},0};a=vs_actor(p);if(a<0x10000u)return 1;
            if(p==v){x+=d*.70710678f;y+=d*.70710678f;}else if(p!=sh){if(side++){x=-77;y=-259;}else{x=-100;y=-238;}}
            if(getenv("TT_VS_ARROWCYCLE4")){float heading=.785398163f,range=10;if(p!=sh && p!=v){heading+=(side==1?.20943951f:-.20943951f);range=side==1?12:14;}if(p!=sh){x=-99+range*cosf(heading);y=-259+range*sinf(heading);}}
            c.p[0]=x;c.p[1]=y;{float f=vs_ray(x,y,20,x,y,-10);c.p[2]=20-30*f;}if(!vs_arena_ground(&c,z)){tt_dbg("[ARROW4] PROBE invalid ground P%d at %.2f %.2f\n",p+1,x,y);return 1;}
            vs_set_position(a,z);MEMF(a+0x2B0)=MEMF(a+0x2B4)=0;
            MEMF(a+0xF0)=MEMF(a+0x90)=z[0];MEMF(a+0xF4)=MEMF(a+0x94)=z[1];MEMF(a+0xF8)=MEMF(a+0x98)=z[2];
            MEMF(a+0x60)=.70710678f;MEMF(a+0x64)=-.70710678f;MEMF(a+0x70)=MEMF(a+0x74)=.70710678f;
            tt_dbg("[ARROW4] PROBE PLACE P%d %.3f %.3f %.3f shooter=%d victim=%d\n",p+1,z[0],z[1],z[2],sh+1,v+1);}
        placed=vs_round;}
    if(placed!=vs_round || elapsed<start)return 1;
    if(me==0 && !getenv("TT_VS_ARROWMOVE4")){float dist=getenv("TT_VS_ARROWDIST4")?(float)atof(getenv("TT_VS_ARROWDIST4")):18.0f;float g[3];VsArenaPoint c={{0,0,0},0};
        if(getenv("TT_VS_ARROWSPAN4")){static unsigned volley=~0u,index;unsigned tick=(elapsed-start)/1400u;if(tick!=volley){volley=tick;index=vs_b4_probe_count[sh]/20u;}dist=10.0f+10.0f*fminf(2,(float)index);}
        c.p[0]=-99+dist*.70710678f;c.p[1]=-259+dist*.70710678f;{float f=vs_ray(c.p[0],c.p[1],20,c.p[0],c.p[1],-10);c.p[2]=20-30*f;}if(vs_arena_ground(&c,g)){uint32_t target=vs_actor(v);vs_set_position(target,g);MEMF(target+0x2B0)=MEMF(target+0x2B4)=0;MEMF(target+0xF0)=MEMF(target+0x90)=g[0];MEMF(target+0xF4)=MEMF(target+0x94)=g[1];MEMF(target+0xF8)=MEMF(target+0x98)=g[2];}else {tt_dbg("[ARROW4] PROBE invalid range ground dist=%.3f proposed=%.3f\n",dist,c.p[2]);}}
    if(me==sh){uint32_t phase=(elapsed-start)%1400u,target=vs_actor(v);float dx,dy,d;unsigned limit=getenv("TT_VS_ARROWCOUNT4")?(unsigned)atoi(getenv("TT_VS_ARROWCOUNT4")):60u;
        a=vs_actor(me);dx=MEMF(target+0xF0)-MEMF(a+0xF0);dy=MEMF(target+0xF4)-MEMF(a+0xF4);d=hypotf(dx,dy);if(d>.001f){dx/=d;dy/=d;MEMF(a+0x60)=dy;MEMF(a+0x64)=-dx;MEMF(a+0x70)=dx;MEMF(a+0x74)=dy;}o->analog[6]=255;
        if(getenv("TT_VS_ARROWCYCLE4")){if((elapsed>=3500u && elapsed<3620u) || (elapsed>=5500u && elapsed<5620u))o->buttons|=0x80u;
            {static uint32_t log;if(now-log>=500u){log=now;tt_dbg("[ARROW4] CYCLE_INPUT t=%u P%d LT=%u R3=%u elapsed=%u\n",now,me+1,o->analog[6],(o->buttons>>7)&1u,elapsed);}}
        }else if(phase>=700u && phase<880u && vs_b4_probe_count[sh]<limit)o->analog[0]=255;
    }else if(me==v && getenv("TT_VS_ARROWMOVE4")){uint32_t target=vs_actor(v),shooter=vs_actor(sh);float dx=MEMF(target+0xF0)-MEMF(shooter+0xF0),dy=MEMF(target+0xF4)-MEMF(shooter+0xF4),d=hypotf(dx,dy),direction=((elapsed/500u)&1u)?1.0f:-1.0f;
        {static float side=1;float along=(dx+dy)*.70710678f,lateral=(-dx+dy)*.70710678f,correction=fmaxf(-1.5f,fminf(1.5f,(15-along)*.7f));(void)d;(void)direction;
            if(lateral>3)side=-1;else if(lateral< -3)side=1;vs_cpu_stick(o,(-side+correction)*.70710678f,(side+correction)*.70710678f,20000.0f);}

    }
    {static uint32_t tick; if(me==0 && now-tick>=100u){uint32_t target=vs_actor(v);tick=now;tt_dbg("[ARROW4] TARGET t=%u P%d pos=%.3f,%.3f,%.3f moving=%d fired=%u state=%u observer_input=%d,%d dummy_no_stagger=%d\n",now,v+1,MEMF(target+0xF0),MEMF(target+0xF4),MEMF(target+0xF8),getenv("TT_VS_ARROWMOVE4")!=NULL,vs_b4_probe_count[sh],MEM32(target+0x408),o->lx,o->ly,getenv("TT_VS_ARROWMOVE4")!=NULL);}}
    return 1;
}

static void vs_b4_trace_pre(uint32_t sp)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size,uint32_t alignment);static uint32_t buf;static unsigned ring;
    uint32_t a=MEM32(sp+0x18),f=0,b;int me=vs4_slot_of(a),v,p;float fx,fy,fn,best=1e9f,dx,dy,d,cosine,sx,sy,sz,tx,ty,tz,n;
    if(!tt_vs_on() || !getenv("TT_VS_ARROWPREP4") || me<0)return;
    fx=MEMF(a+0x70);fy=MEMF(a+0x74);fn=hypotf(fx,fy);if(fn<.001f)return;fx/=fn;fy/=fn;v=-1;
    for(p=0;p<vs_nslots();p++){uint32_t o=vs_actor(p);float cost;if(p==me || !vs4_alive(p) || o<0x10000u)continue;
        dx=MEMF(o+0xF0)-MEMF(a+0xF0);dy=MEMF(o+0xF4)-MEMF(a+0xF4);d=hypotf(dx,dy);cosine=d>.001f?(dx*fx+dy*fy)/d:-1;
        if(d<1 || d>40 || cosine<.887f)continue;cost=acosf(fmaxf(-1,fminf(1,cosine)))*57.29578f+d*.15f;
        if(cost<best){best=cost;f=o;v=p;}}
    sx=MEMF(a+0xF0)+fx*.6f;sy=MEMF(a+0xF4)+fy*.6f;sz=MEMF(a+0xF8)+3.2f;
    tx=f?MEMF(f+0xF0):sx+fx*35;ty=f?MEMF(f+0xF4):sy+fy*35;tz=f?MEMF(f+0xF8)+3.0f:sz;
    dx=tx-sx;dy=ty-sy;n=sqrtf(dx*dx+dy*dy+(tz-sz)*(tz-sz));if(n<.001f)return;
    if(!buf)buf=xbox_ContiguousAlloc(8u*48u,16u);if(!buf)return;b=buf+(ring++&7u)*48u;
    MEMF(b)=sx;MEMF(b+4)=sy;MEMF(b+8)=sz;MEMF(b+12)=1;
    MEMF(b+16)=tx;MEMF(b+20)=ty;MEMF(b+24)=tz;MEMF(b+28)=1;
    MEMF(b+32)=dx/n*125;MEMF(b+36)=dy/n*125;MEMF(b+40)=(tz-sz)/n*125;MEMF(b+44)=125;
    MEM32(sp+4)=b;MEM32(sp+8)=b+16;MEM32(sp+12)=b+32;
    tt_dbg("[ARROW4] PREP P%d->P%d start=%.3f,%.3f,%.3f aim=%.3f,%.3f,%.3f native_pid=%u\n",me+1,v+1,sx,sy,sz,tx,ty,tz,MEM32(sp+16));
}

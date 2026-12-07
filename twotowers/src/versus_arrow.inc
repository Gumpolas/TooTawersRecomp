/* The128ReBits: four-slot aim assistance and damage on native projectile contact. */
typedef struct {uint32_t p,sh,born,round,level;int who,pid,target,done;float start[3],goal[3];} VsArrow4;
static VsArrow4 vs_b4_arrows[128];
static int vs_b4_last_lock[VS_MAXP]={-1,-1,-1,-1,-1,-1,-1,-1};
static struct {uint32_t actor,t;float x,y,vx,vy;} vs_b4_motion[VS_MAXP];
static struct {int target;float x,y;int active;} vs_b4_manual[VS_MAXP];
static struct {uint16_t buttons;int16_t lx,ly,rx,ry;uint8_t lt,cycle;} vs_b4_pads[VS_MAXP];
static int vs_b4_on(void) {extern int tt_vs_troll_mode(void);const char *old=getenv("TT_VS_OLD4");return tt_vs_on() && !tt_vs_troll_mode() && !tt_vs_survival() && !getenv("TT_VS_NOVSHOTS") && !(old && atoi(old)==1);}
static float vs_b4_height(int p) {const char *s=vs_skin_abs(p);return !strcmp(s,"gimli")?3.6f:!strcmp(s,"frodo")?3.4f:vs4_body(p)>0?9.0f:5.6f;}
static void vs_b4_capture(int who,uint32_t st)
{
    int p=who?vs_cur_slot:0;uint16_t b;if(p<0 || p>=VS_MAXP || !vs_b4_on())return;b=MEM16(st+4);
    if(MEM8(st+12)>30 && (b&0x80u) && !(vs_b4_pads[p].buttons&0x80u))vs_b4_pads[p].cycle=1;
    vs_b4_pads[p].buttons=b;vs_b4_pads[p].lt=MEM8(st+12);vs_b4_pads[p].lx=(int16_t)MEM16(st+14);vs_b4_pads[p].ly=(int16_t)MEM16(st+16);vs_b4_pads[p].rx=(int16_t)MEM16(st+18);vs_b4_pads[p].ry=(int16_t)MEM16(st+20);
}
static void vs_b4_direction(int p,uint32_t a,float *x,float *y)
{
    uint32_t cm=MEM32(0x43B164u);float lx=vs_b4_pads[p].rx/32767.0f,ly=vs_b4_pads[p].ry/32767.0f,n;
    *x=MEMF(a+0x70);*y=MEMF(a+0x74);
    if(lx*lx+ly*ly<.0625f){lx=vs_b4_pads[p].lx/32767.0f;ly=vs_b4_pads[p].ly/32767.0f;}
    if(lx*lx+ly*ly>=.0625f && cm>=0x10000u){float fx=MEMF(cm+0x40)-MEMF(cm+0x50),fy=MEMF(cm+0x44)-MEMF(cm+0x54);n=hypotf(fx,fy);if(n>.001f){fx/=n;fy/=n;*x=ly*fx+lx*fy;*y=ly*fy-lx*fx;}}
    n=hypotf(*x,*y);if(n>.001f){*x/=n;*y/=n;}else{*x=0;*y=1;}
}
static int vs_b4_pick(int me,uint32_t a,int cycle)
{
    int p,n=0,ids[VS_MAXP],i,j,current=-1;float costs[VS_MAXP],fx,fy;uint32_t lock=vs_b4_last_lock[me]>=0?vs_actor(vs_b4_last_lock[me]):0;
    vs_b4_direction(me,a,&fx,&fy);
    for(p=0;p<vs_nall();p++){uint32_t f=vs_actor(p);float dx,dy,d,cosine,cost,z0,z1;
        if(!vs4_foes(me,p) || !vs4_alive(p) || f<0x10000u || vs_fell[p] || vs_on_ground(f))continue;
        dx=MEMF(f+0xF0)-MEMF(a+0xF0);dy=MEMF(f+0xF4)-MEMF(a+0xF4);d=hypotf(dx,dy);cosine=d>.001f?(dx*fx+dy*fy)/d:-1;
        if(d<.5f || d>40 || cosine<cosf(27.5f*.0174532925f))continue;
        z0=MEMF(a+0xF8)+vs_b4_height(me)*.58f;z1=MEMF(f+0xF8)+vs_b4_height(p)*.55f;
        if(vs_ray(MEMF(a+0xF0),MEMF(a+0xF4),z0,MEMF(f+0xF0),MEMF(f+0xF4),z1)<.98f)continue;
        cost=acosf(fmaxf(-1,fminf(1,cosine)))*57.29578f+d*.15f;
        i=n++;while(i>0 && costs[i-1]>cost){costs[i]=costs[i-1];ids[i]=ids[i-1];i--;}costs[i]=cost;ids[i]=p;
    }
    if(!n){vs_b4_manual[me].active=0;return -1;}
    if(cycle){int selected;for(j=0;j<n;j++)if(vs_actor(ids[j])==lock)current=j;selected=ids[(current+1)%n];vs_b4_manual[me].target=selected;vs_b4_manual[me].x=fx;vs_b4_manual[me].y=fy;vs_b4_manual[me].active=1;return selected;}
    if(vs_b4_manual[me].active){if(fx*vs_b4_manual[me].x+fy*vs_b4_manual[me].y<.9961947f)vs_b4_manual[me].active=0;
        else for(j=0;j<n;j++)if(ids[j]==vs_b4_manual[me].target)return ids[j];}
    /* Hold a manually cycled target while it stays in the aim cone; moving
       the stick changes to the best candidate when its angle is clearer. */
    for(j=0;j<n;j++)if(vs_actor(ids[j])==lock && costs[j]<=costs[0]+3.0f)return ids[j];
    return ids[0];
}
static int vs_b4_target(uint32_t a)
{
    int me=vs_b4_slot_of(a),v;uint32_t c,old,lock;
    if(!vs_b4_on() || me<0)return 0;if(vs_b4_pads[me].lt<=30){vs_b4_manual[me].active=0;vs_b4_pads[me].cycle=0;vs_b4_last_lock[me]=-1;return 0;}c=MEM32(a+0x494);if(c<0x10000u)return 1;
    if(getenv("TT_VS_NOTGT")){MEM32(c+0x98)=0;MEM32(c+0x9C)=0;return 1;}
    old=vs_b4_last_lock[me]>=0?vs_actor(vs_b4_last_lock[me]):0;v=vs_b4_pick(me,a,vs_b4_pads[me].cycle);vs_b4_pads[me].cycle=0;lock=v>=0?vs_actor(v):0;
    if(vs_down_abs(me) || vs_fell[me] || vs_state!=0)lock=0;
    if(v<0 && getenv("TT_VS_ARROWLOG4")){static uint32_t nt[VS_MAXP];uint32_t t=coop_now();if(t-nt[me&7]>=500u){int q;float fx,fy;nt[me&7]=t;vs_b4_direction(me,a,&fx,&fy);
        tt_dbg("[ARROW4] NOPICK t=%u P%d slot=%d cam=%08X dir=%.2f,%.2f face=%.2f,%.2f pad lx=%d ly=%d rx=%d ry=%d lt=%d\n",t,me+1,coop_slot_cur,MEM32(0x43B164u),fx,fy,MEMF(a+0x70),MEMF(a+0x74),vs_b4_pads[me].lx,vs_b4_pads[me].ly,vs_b4_pads[me].rx,vs_b4_pads[me].ry,vs_b4_pads[me].lt);
        for(q=0;q<vs_nall();q++){uint32_t f=vs_actor(q);float dx,dy,d;if(q==me || f<0x10000u)continue;dx=MEMF(f+0xF0)-MEMF(a+0xF0);dy=MEMF(f+0xF4)-MEMF(a+0xF4);d=hypotf(dx,dy);
            tt_dbg("[ARROW4]   foe P%d foes=%d alive=%d d=%.1f cos=%.2f\n",q+1,vs4_foes(me,q),vs4_alive(q),d,d>.001f?(dx*fx+dy*fy)/d:-1);}}}
    vs_b4_last_lock[me]=lock?v:-1;MEM32(c+0x98)=lock;if(!lock)MEM32(c+0x9C)=0;
    if(lock!=old)tt_dbg("[ARROW4] LOCK t=%u P%d->P%d cone=27.5 los=clear old=%08X\n",coop_now(),me+1,lock?v+1:0,old);
    return 1;
}
static void vs_b4_launch_pre(uint32_t sp)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size,uint32_t alignment);static uint32_t buf;static unsigned ring;
    uint32_t a=MEM32(sp+24),f=0,b,c;int me=vs_b4_slot_of(a),v=-1;float fx,fy,sx,sy,sz,tx,ty,tz,dx,dy,dz,n;
    if(!vs_b4_on() || me<0)return;
    vs_b4_target(a);c=MEM32(a+0x494);if(c>=0x10000u){f=MEM32(c+0x98);v=vs_b4_slot_of(f);if(v<0 || !vs4_foes(me,v) || !vs4_alive(v) || vs_fell[v]){v=-1;f=0;}}
    vs_b4_direction(me,a,&fx,&fy);sx=MEMF(a+0xF0)+fx*.6f;sy=MEMF(a+0xF4)+fy*.6f;sz=MEMF(a+0xF8)+vs_b4_height(me)*.58f;
    tx=f?MEMF(f+0xF0):sx+fx*35;ty=f?MEMF(f+0xF4):sy+fy*35;tz=f?MEMF(f+0xF8)+vs_b4_height(v)*.55f:sz;
    if(v>=0){float flight=hypotf(tx-sx,ty-sy)/100.0f,lx=vs_b4_motion[v].vx*flight,ly=vs_b4_motion[v].vy*flight,length=hypotf(lx,ly);if(length>4){lx*=4/length;ly*=4/length;}tx+=lx;ty+=ly;}
    dx=tx-sx;dy=ty-sy;dz=tz-sz;n=sqrtf(dx*dx+dy*dy+dz*dz);if(n<.001f)return;
    if(!buf)buf=xbox_ContiguousAlloc(8u*48u,16u);if(!buf)return;b=buf+(ring++&7u)*48u;
    MEMF(b)=sx;MEMF(b+4)=sy;MEMF(b+8)=sz;MEMF(b+12)=1;
    MEMF(b+16)=tx;MEMF(b+20)=ty;MEMF(b+24)=tz;MEMF(b+28)=1;
    MEMF(b+32)=dx/n*125;MEMF(b+36)=dy/n*125;MEMF(b+40)=dz/n*125;MEMF(b+44)=125;
    MEM32(sp+4)=b;MEM32(sp+8)=b+16;MEM32(sp+12)=b+32;
    if(getenv("TT_VS_ARROWLOG4"))tt_dbg("[ARROW4] NATIVE_PREP P%d->P%d start=%.3f,%.3f,%.3f aim=%.3f,%.3f,%.3f pid=%u\n",me+1,v+1,sx,sy,sz,tx,ty,tz,MEM32(sp+16));
}
static void vs_b4_finish(VsArrow4 *s,int v,const char *reason)
{
    if(s->done)return;s->done=1;
    tt_dbg("ARROW P%d->P%d miss (%s) pr=%08X age_ms=%u\n",s->who+1,v+1,reason,s->p,coop_now()-s->born);
}
static void vs_b4_launched(uint32_t p,uint32_t sh)
{
    int me=vs_b4_slot_of(sh),i=(p>>4)&127;VsArrow4 *s=&vs_b4_arrows[i];uint32_t c;float probe_distance=-1;
    if(!vs_b4_on() || me<0 || p<0x10000u || vs_state!=0)return;
    if(s->p && !s->done)vs_b4_finish(s,s->target,"projectile_slot_reused");memset(s,0,sizeof *s);
    s->p=p;s->sh=sh;s->who=me;s->pid=(int)MEM32(p+0x3D0);s->born=coop_now();s->round=(uint32_t)vs_round;s->level=coop_level_n;
    c=MEM32(sh+0x494);s->target=c>=0x10000u?vs_b4_slot_of(MEM32(c+0x98)):-1;
    s->start[0]=MEMF(p+0x3E8);s->start[1]=MEMF(p+0x3EC);s->start[2]=MEMF(p+0x3F0);s->goal[0]=MEMF(p+0x3F8);s->goal[1]=MEMF(p+0x3FC);s->goal[2]=MEMF(p+0x400);
    if(me==0)tt_vs_shot_t[0]=s->born|1u;else *(uint32_t *)vs_slot_var(me,&tt_vs_shot_t[1])=s->born|1u;
    if(vs_nslots()>2)vs4_st[me].shots++;else if(me<2)tt_vs_st[me].shots++;
    if(getenv("TT_VS_ARROWPROBE4")){int expected=atoi(getenv("TT_VS_ARROWPROBE4"))%vs_nslots();uint32_t target=vs_actor(expected);if(target>=0x10000u)probe_distance=hypotf(MEMF(target+0xF0)-MEMF(sh+0xF0),MEMF(target+0xF4)-MEMF(sh+0xF4));}
    tt_dbg("[ARROW4] FIRED t=%u round=%d P%d->P%d pr=%08X pid=%d start=%.3f,%.3f,%.3f goal=%.3f,%.3f,%.3f judge=native_contact target_d=%.3f target_v=%.3f,%.3f probe_d=%.3f\n",s->born,vs_round,me+1,s->target+1,p,s->pid,s->start[0],s->start[1],s->start[2],s->goal[0],s->goal[1],s->goal[2],s->target>=0?hypotf(MEMF(vs_actor(s->target)+0xF0)-MEMF(sh+0xF0),MEMF(vs_actor(s->target)+0xF4)-MEMF(sh+0xF4)):-1,s->target>=0?vs_b4_motion[s->target].vx:0,s->target>=0?vs_b4_motion[s->target].vy:0,probe_distance);
}
static int vs_b4_contact(uint32_t p,uint32_t q)
{
    VsArrow4 *s=&vs_b4_arrows[(p>>4)&127];uint32_t hit,now=coop_now();int v,dmg,h0,h1;
    if(!vs_b4_on() || p<0x10000u || q<0x10000u || s->p!=p)return 0;
    if(s->done)return 1;hit=MEM32(q+0x68);v=vs_b4_slot_of(hit);
    if(vs_state!=0 || s->round!=(uint32_t)vs_round || s->level!=coop_level_n){vs_b4_finish(s,v,"round_changed");return 1;}
    if(v<0){vs_b4_finish(s,v,"world_collision");return 0;} /* preserve scenery response and native projectile cleanup */
    if(!vs4_foes(s->who,v)){vs_b4_finish(s,v,"same_team_or_self");return 1;}
    if(!vs4_alive(v) || vs_fell[v] || !vs4_alive(s->who) || vs_fell[s->who]){vs_b4_finish(s,v,"eliminated_participant");return 1;}
    if(vs_on_ground(hit)){vs_b4_finish(s,v,"lying_target");return 1;}
    if(tt_vs_no_blows()){vs_b4_finish(s,v,"damage_disabled");return 1;}
    dmg=vs_shot_dmg(vs_b5_pid(s->who,(uint32_t)s->pid));h0=(int32_t)MEM32(hit+0x2FC);s->done=1;MEM8(p+0x3E4)=1; /* native DA52A stops arrows on hero contact */
    if(vs_nslots()>2){uint32_t inputs[2]={MEM32(hit+0x3E0),MEM32(hit+0x3E4)};vs4_st[s->who].shots_hit++;v8_hurt(v,dmg,now,s->who);
        if(getenv("TT_VS_ARROWPROBE4") && getenv("TT_VS_ARROWMOVE4")){MEM32(hit+0x3E0)=inputs[0];MEM32(hit+0x3E4)=inputs[1];} /* training dummy keeps walking, only in the explicit test */
    }
    else if(v>=2 && !getenv("TT_VS_OLDP34")){vs4_hurt(v,dmg,now,s->who,"shot");}   /* (2.0.4: player 3 or 4 hit by an arrow, as by a blow) */
    else {if(s->who>=0)vs_note_hurt_by(v,s->who);dmg=tt_vs_shield_take(v,dmg*tt_vs_dmg_scale_pct(v)/100);tt_vs_note_hit(v,dmg,1);vs_impact(hit);h1=h0-dmg;
        if(h1<=0){MEM32(hit+0x2FC)=1;coop_down[v]=1;coop_down_t[v]=now;}else{MEM32(hit+0x2FC)=(uint32_t)h1;if(!(getenv("TT_VS_ARROWPROBE4") && getenv("TT_VS_ARROWMOVE4")))coop_hero_state(hit,5u);}}
    if(vs_nslots()<=2 && s->who<2){extern void tt_ach_vs_event(int kind,int who,int a,int b,const char *skin);tt_ach_vs_event(3,s->who,0,0,NULL);}
    h1=(int32_t)MEM32(hit+0x2FC);
    tt_dbg("ARROW P%d->P%d hit %d dmg pr=%08X age_ms=%u hp=%d->%d impact=native_collision\n",s->who+1,v+1,h0-h1,p,now-s->born,h0,h1);
    return 1; /* own normalized damage; never double with native hero damage */
}
static void vs_b4_frame(uint32_t now)
{
    int i;if(!vs_b4_on())return;
    for(i=0;i<vs_nall();i++){uint32_t a=vs_actor(i);float x,y,dt,dx,dy;if(a<0x10000u)continue;x=MEMF(a+0xF0);y=MEMF(a+0xF4);dt=(now-vs_b4_motion[i].t)/1000.0f;dx=x-vs_b4_motion[i].x;dy=y-vs_b4_motion[i].y;
        if(vs_b4_motion[i].actor==a && dt>=.01f && dt<=.2f && hypotf(dx,dy)<=35*dt+.1f){vs_b4_motion[i].vx=.5f*(vs_b4_motion[i].vx+dx/dt);vs_b4_motion[i].vy=.5f*(vs_b4_motion[i].vy+dy/dt);}else vs_b4_motion[i].vx=vs_b4_motion[i].vy=0;
        vs_b4_motion[i].actor=a;vs_b4_motion[i].t=now;vs_b4_motion[i].x=x;vs_b4_motion[i].y=y;}
    /* vs_targets walks only the two actors swapped into coop_first_char/coop_p2; slots 3 and 4 get their lock here */
    for(i=0;i<vs_nall();i++){uint32_t a=vs_actor(i);if(a>=0x10000u && a!=coop_first_char && a!=coop_p2)vs_b4_target(a);}
    for(i=0;i<128;i++){VsArrow4 *s=&vs_b4_arrows[i];if(!s->p || s->done)continue;
        if(s->round!=(uint32_t)vs_round || s->level!=coop_level_n)vs_b4_finish(s,s->target,"round_changed");
        else if(now-s->born>=2000u)vs_b4_finish(s,s->target,"no_native_contact");}
}

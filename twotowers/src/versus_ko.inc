/* The128ReBits mod: settled KO actors stop updating until the next round. */
static struct { uint32_t actor,twin,flags[2],state[2],began,settled; float alpha[2];int stage,hidden; } vs_b3_ko[VS_MAXP];
static uint32_t vs_b3_draw(uint32_t actor) {uint32_t c=actor>=0x10000u?MEM32(actor+0x3D0):0;return c>=0x10000u?MEM32(c+4):0;}
static float vs_b3_read_alpha(uint32_t actor) {uint32_t d=vs_b3_draw(actor);return d>=0x10000u?MEMF(d+0x570):1.0f;}
static void vs_b3_alpha(uint32_t actor,float value)
{
    uint32_t arg,sp=esp,r0=eax,r1=ecx,r2=edx;if(actor<0x10000u)return;
    memcpy(&arg,&value,4);tt_gcall(MEM32(MEM32(actor)+0x14),actor,1,&arg);esp=sp;eax=r0;ecx=r1;edx=r2;
}
static void vs_b3_ko_step(int p,uint32_t now)
{
    uint32_t a=vs_actor(p),t=vs_twin_of(p),st,c;int j,q;const char *option=getenv("TT_VS_KOHIDE");int hide=!option || atoi(option)!=0;
    if(vs_nslots()<=2 || vs_b3_old() || a<0x10000u || !vs_down_abs(p))return;
    if(vs_b3_ko[p].actor!=a)memset(&vs_b3_ko[p],0,sizeof vs_b3_ko[p]);
    if(!vs_b3_ko[p].stage){
        vs_b3_ko[p].actor=a;vs_b3_ko[p].twin=t;vs_b3_ko[p].began=now;vs_b3_ko[p].stage=1;
        vs_b3_ko[p].alpha[0]=vs_b3_read_alpha(a);vs_b3_ko[p].alpha[1]=vs_b3_read_alpha(t);
        for(j=0;j<2;j++)if(!isfinite(vs_b3_ko[p].alpha[j]) || vs_b3_ko[p].alpha[j]<0 || vs_b3_ko[p].alpha[j]>1)vs_b3_ko[p].alpha[j]=1;
        vs_b3_ko[p].flags[0]=MEM32(a+0x110);vs_b3_ko[p].flags[1]=t>=0x10000u?MEM32(t+0x110):0;
        if(MEM32(a+0x408)!=50u)coop_hero_state(a,1u);
        if(t>=0x10000u && t!=a && MEM32(t+0x408)!=50u)coop_hero_state(t,1u);
        tt_dbg("[KO3] DEATH t=%u round=%d P%d actor=%08X twin=%08X input=1 once=1 hide=%d alpha_before=%.3f/%.3f flags_before=%08X/%08X\n",now,vs_round,p+1,a,t,hide,vs_b3_ko[p].alpha[0],vs_b3_ko[p].alpha[1],vs_b3_ko[p].flags[0],vs_b3_ko[p].flags[1]);
    }
    for(j=0;j<2;j++){uint32_t h=j?t:a;if(h<0x10000u || (j && h==a))continue;
        MEM32(h+0x49C)|=0x40u;MEM32(h+0x110)&=~0x20u;MEM32(h+0x3F0)=0;
        c=MEM32(h+0x494);if(c>=0x10000u)MEM32(c+0x98)=0;}
    for(q=0;q<vs_nslots();q++){uint32_t other=vs_actor(q),target;if(other<0x10000u)continue;c=MEM32(other+0x494);if(c<0x10000u)continue;
        target=MEM32(c+0x98);if(target==a || target==t){MEM32(c+0x98)=0;if(getenv("TT_VS_COMBATLOG"))tt_dbg("[KO3] UNTARGET t=%u P%d cleared P%d\n",now,q+1,p+1);}}
    st=MEM32(a+0x408);
    if(hide && !vs_b3_ko[p].hidden){
        if(!vs_b3_ko[p].settled && (st==50u || now-vs_b3_ko[p].began>=1200u)){
            vs_b3_ko[p].settled=now;tt_dbg("[KO3] FADE t=%u round=%d P%d death_visible_ms=%u duration_ms=600\n",now,vs_round,p+1,now-vs_b3_ko[p].began);}
        if(vs_b3_ko[p].settled){float k=fmaxf(0,1-(now-vs_b3_ko[p].settled)/600.0f);
            vs_b3_alpha(a,vs_b3_ko[p].alpha[0]*k);if(t!=a)vs_b3_alpha(t,vs_b3_ko[p].alpha[1]*k);
            if(k<=0){vs_b3_ko[p].hidden=1;tt_dbg("[KO3] HIDE t=%u round=%d P%d render=0 fade_ms=600 alpha=%.3f\n",now,vs_round,p+1,vs_b3_read_alpha(a));}}
    }
    if(vs_b3_ko[p].hidden){vs_show(a,0);if(t!=a)vs_show(t,0);}
    if(vs_b3_ko[p].stage==1 && (st==50u || (hide && vs_b3_ko[p].hidden && now-vs_b3_ko[p].began>=6500u))){
        vs_b3_ko[p].state[0]=st;vs_b3_ko[p].state[1]=t>=0x10000u?MEM32(t+0x408):0;vs_b3_ko[p].stage=2;
        tt_dbg("[KO3] LOCK t=%u round=%d P%d state=%u twin_state=%u after_ms=%u hitbox=0 hidden=%d\n",now,vs_round,p+1,st,vs_b3_ko[p].state[1],now-vs_b3_ko[p].began,vs_b3_ko[p].hidden);
    }
    if(vs_b3_ko[p].stage==2){
        for(j=0;j<2;j++){uint32_t h=j?t:a;if(h<0x10000u || (j && h==a))continue;MEM32(h+0x110)&=~0x100u;
            if(MEM32(h+0x408)!=vs_b3_ko[p].state[j])tt_dbg("[KO3] VIOLATION t=%u round=%d P%d object=%08X state=%u expected=%u\n",now,vs_round,p+1,h,MEM32(h+0x408),vs_b3_ko[p].state[j]);}
        {static uint32_t log[VS_MAXP];if(now-log[p]>=1000u){log[p]=now;tt_dbg("[KO3] HOLD t=%u round=%d P%d state=%u anim_time=%.4f hitbox=%u movement_collision=%u render=%u\n",now,vs_round,p+1,st,MEMF(a+0x420),(MEM32(a+0x110)>>5)&1u,(MEM32(a+0x110)>>8)&1u,(MEM32(a+0x110)>>17)&1u);}}
    }
    if(getenv("TT_VS_KODEATHSHOTS")){static unsigned next[VS_MAXP],round[VS_MAXP];uint32_t elapsed=now-vs_b3_ko[p].began;
        if(round[p]!=(unsigned)vs_round){round[p]=(unsigned)vs_round;next[p]=0;}
        if(elapsed>=next[p] && next[p]<=2400u){extern void xbox_PresentDumpRequest(const char *path);char name[512];
            snprintf(name,sizeof name,"%s/death_r%d_p%d_%04u_st%u.bmp",getenv("TT_VS_KODEATHSHOTS"),vs_round,p+1,next[p],st);xbox_PresentDumpRequest(name);next[p]+=300u;}}
}
static int vs_b3_ko_hidden(int p) {return tt_vs_on() && vs_nslots()>2 && !vs_b3_old() && p>=0 && p<VS_MAXP && vs_b3_ko[p].stage>0 && vs_b3_ko[p].hidden;}
static int vs_b3_ko_frozen(uint32_t actor)
{
    int p;if(!tt_vs_on() || vs_nslots()<=2 || vs_b3_old())return 0;
    for(p=0;p<vs_nslots();p++)if(vs_b3_ko[p].stage==2 && vs_down_abs(p) && (actor==vs_b3_ko[p].actor || actor==vs_b3_ko[p].twin))return 1;
    return 0;
}
static void vs_b3_unko_all(void)
{
    int p,j;if(vs_nslots()<=2 || vs_b3_old())return;
    for(p=0;p<vs_nslots();p++)if(vs_b3_ko[p].stage){
        for(j=0;j<2;j++){uint32_t h=j?vs_b3_ko[p].twin:vs_b3_ko[p].actor;if(h<0x10000u || (j && h==vs_b3_ko[p].actor))continue;
            if(h!=(j?vs_twin_of(p):vs_actor(p)))continue;
            MEM32(h+0x110)=(MEM32(h+0x110)&~(0x20u|0x100u|0x20000u))|(vs_b3_ko[p].flags[j]&(0x20u|0x100u|0x20000u));
            if(!getenv("TT_VS_KOHIDE") || atoi(getenv("TT_VS_KOHIDE"))!=0)vs_b3_alpha(h,vs_b3_ko[p].alpha[j]);
            if(vs_b3_ko[p].hidden)vs_show(h,(vs_b3_ko[p].flags[j]&0x20000u)!=0);
            tt_dbg("[KO3] RESTORED t=%u P%d object=%08X alpha=%.3f saved=%.3f render=%u flags=%08X\n",coop_now(),p+1,h,vs_b3_read_alpha(h),vs_b3_ko[p].alpha[j],(MEM32(h+0x110)>>17)&1u,MEM32(h+0x110));
            MEM32(h+0x408)=50u;MEMF(h+0x420)=0; /* existing respawn explicitly reconstructs the get-up from 50 */
        }
        tt_dbg("[KO3] RESET t=%u P%d collision/restoration before round revival\n",coop_now(),p+1);
        memset(&vs_b3_ko[p],0,sizeof vs_b3_ko[p]);
    }
}

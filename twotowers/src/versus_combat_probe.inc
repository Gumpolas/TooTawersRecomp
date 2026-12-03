/* The128ReBits mod: block 3, native-contact/active-frame investigation. */
typedef struct { uint32_t box, actor, born, state, weapon; unsigned hits; uint32_t tested,first_active,last_active; int who,dmg,k2,k4,active,round,phase,done,samples,rejects,assisted; unsigned nearm; float closest,cosine,range; const char *reason; } VsCombatProbe;
static VsCombatProbe vs_b3_probe[128];
static void vs_hit_assist_end(VsCombatProbe *p); static int vs_hit_flag_begin(uint32_t box, uint32_t a); static void vs_hit_flag_end(uint32_t a, int on);   /* (hits block 1, versus_hit_assist.inc) */
static int vs_b3_old(void) { const char *s=getenv("TT_VS_OLD3");return s && atoi(s)==1; }
static void vs_b3_probe_finish(VsCombatProbe *p)
{
    const char *reason;
    if(!getenv("TT_VS_COMBATLOG") || !p->box || p->done || p->phase!=0)return;p->done=1;
    reason=p->rejects?p->reason:!p->samples?"no_active_frame":p->closest>1e8f?"no_live_enemy":p->closest>p->range?"outside_range_in_active_frames":"native_no_contact";
    tt_dbg("[COMBAT3] WINDOW t=%u round=%d P%d box=%08X kind=%d/%d first_ms=%u last_ms=%u active_samples=%d hits_mask=%X\n",coop_now(),p->round,p->who+1,p->box,p->k2,p->k4,p->first_active?p->first_active-p->born:0,p->last_active?p->last_active-p->born:0,p->samples,p->hits);
    if(!p->hits)tt_dbg("[COMBAT3] MISS t=%u round=%d P%d box=%08X reason=%s closest=%.3f cosine=%.3f kind=%d/%d\n",coop_now(),p->round,p->who+1,p->box,reason,p->closest,p->cosine,p->k2,p->k4);
}
static void vs_b3_probe_box(uint32_t box, const uint32_t *args)
{
    int who;VsCombatProbe *p;
    if(!tt_vs_on() || vs_nslots()<=2 || box<0x10000u || (who=vs4_slot_of(args[0]))<0)return;
    p=&vs_b3_probe[(box>>4)&127];vs_hit_assist_end(p);vs_b3_probe_finish(p);memset(p,0,sizeof *p);p->closest=1e9f;p->round=vs_round;p->phase=vs_state;
    p->box=box;p->actor=args[0];p->weapon=args[1];p->who=who;p->born=coop_now();p->state=MEM32(args[0]+0x408);p->dmg=(int)args[2];p->k2=(int)args[3];p->k4=(int)args[5];
    if(getenv("TT_VS_COMBATLOG"))tt_dbg("[COMBAT3] BOX t=%u P%d box=%08X state=%u anim_time=%.4f dmg=%d kind=%d/%d mask=%08X\n",p->born,who+1,box,p->state,MEMF(args[0]+0x420),p->dmg,p->k2,p->k4,MEM32(box+0x4C));
    if(vs_b3_native()){
        MEM32(box+0x4C)=(vs_state==0 && !vs_down_abs(who) ? 0x0080008Eu : 0u)|(MEM32(box+0x4C)&0x01000000u);
        tt_dbg("[COMBAT3] NATIVE_MASK P%d box=%08X mask=%08X\n",who+1,box,MEM32(box+0x4C));
    }
}
static void vs_b3_probe_active(uint32_t box)
{
    VsCombatProbe *p=&vs_b3_probe[(box>>4)&127];int active;
    if(p->box!=box || !p->actor)return;   /* (hits block 1: tracked without the log too) */
    p->tested=coop_now();active=MEM8(p->actor+0x466)!=0;
    if(active){extern int tt_vs_teams(void);int q;p->samples++;if(!p->first_active)p->first_active=p->tested;p->last_active=p->tested;
        for(q=0;q<vs_nslots();q++){uint32_t v=vs_actor(q);float dx,dy,d,fx,fy,fn;if(q==p->who || v<0x10000u || vs_down_abs(q) || vs_fell[q] || (tt_vs_teams() && (q&1)==(p->who&1)))continue;
            dx=MEMF(v+0xF0)-MEMF(p->actor+0xF0);dy=MEMF(v+0xF4)-MEMF(p->actor+0xF4);d=hypotf(dx,dy);
            {float ax=MEMF(p->actor+0x70),ay=MEMF(p->actor+0x74),an=hypotf(ax,ay),cc=an>1e-4f && d>1e-4f?(ax*dx+ay*dy)/(an*d):1;   /* (hits block 1: a foe passed in reach, in front) */
             if(d<=(p->k4==3?4.4f:vs4_reach(p->who))+vs4_body(q) && cc>=(p->k2==6?.85f:.6f) && fabsf(MEMF(v+0xF8)-MEMF(p->actor+0xF8))<3.0f)p->nearm|=1u<<q;}
            if(d<p->closest){p->closest=d;p->range=(p->k4==3?4.4f:vs4_reach(p->who))+vs4_body(q)+1;fx=MEMF(p->actor+0x70);fy=MEMF(p->actor+0x74);fn=hypotf(fx,fy);p->cosine=fn>1e-4f && d>1e-4f?(fx*dx+fy*dy)/(fn*d):1;}}}
    if(active!=p->active){if(getenv("TT_VS_COMBATLOG"))tt_dbg("[COMBAT3] ACTIVE t=%u P%d box=%08X age_ms=%u active=%d state=%u anim_time=%.4f kind=%d/%d\n",coop_now(),p->who+1,box,coop_now()-p->born,active,MEM32(p->actor+0x408),MEMF(p->actor+0x420),p->k2,p->k4);p->active=active;if(!active)vs_hit_assist_end(p);}
}
static void vs_b3_probe_frame(void)
{
    static uint32_t st[VS_MAXP],actors[VS_MAXP];static int down[VS_MAXP];int p;
    for(p=0;p<128;p++){VsCombatProbe *b=&vs_b3_probe[p];if(b->box && !b->assisted && b->tested && coop_now()-b->tested>40u)vs_hit_assist_end(b);}   /* (hits block 1: its box gone) */
    if(!getenv("TT_VS_COMBATLOG"))return;
    for(p=0;p<128;p++){VsCombatProbe *b=&vs_b3_probe[p];if(b->box && !b->done && ((b->tested && coop_now()-b->tested>100u) || (!b->tested && coop_now()-b->born>1500u)))vs_b3_probe_finish(b);}
    {static uint32_t audit;uint32_t now=coop_now();if(now-audit>=1000u){audit=now;for(p=0;p<vs_nslots();p++){uint32_t a=vs_actor(p),d=vs_b3_draw(a);if(a>=0x10000u)tt_dbg("[KO3] VIS t=%u round=%d P%d down=%d alpha=%.3f render=%u state=%u hp=%d flags=%08X actor=%08X draw=%08X drawalpha=%.3f\n",now,vs_round,p+1,vs_down_abs(p),vs_b3_read_alpha(a),(MEM32(a+0x110)>>17)&1u,MEM32(a+0x408),(int32_t)MEM32(a+0x2FC),MEM32(a+0x110),a,d,d>=0x10000u?MEMF(d+0x570):-1);}}}
    for(p=0;p<vs_nslots();p++){uint32_t a=vs_actor(p),s;int d;if(a<0x10000u)continue;s=MEM32(a+0x408);d=vs_down_abs(p);
        if(st[p]!=s || down[p]!=d || actors[p]!=a){tt_dbg("[COMBAT3] STATE t=%u round=%d P%d actor=%08X state=%u->%u down=%d hp=%d anim_time=%.4f pos=%.3f,%.3f,%.3f\n",coop_now(),vs_round,p+1,a,st[p],s,d,(int32_t)MEM32(a+0x2FC),MEMF(a+0x420),MEMF(a+0xF0),MEMF(a+0xF4),MEMF(a+0xF8));st[p]=s;down[p]=d;actors[p]=a;}
    }
}
static void vs_b3_probe_hit(uint32_t victim, uint32_t msg, uint32_t before)
{
    uint32_t src,own=0;int v,by;float age=-1,anim=-1;int i;
    if(!getenv("TT_VS_COMBATLOG") || !tt_vs_on() || vs_nslots()<=2 || (v=vs4_slot_of(victim))<0 || msg<0x10000u || MEM32(msg)!=0x103u)return;
    src=MEM32(msg+4);by=vs4_slot_of(src);
    if(src>=0x10000u && src<0x88000000u){own=MEM32(src+0x11C);if(by<0)by=vs4_slot_of(own);}
    for(i=0;i<128;i++)if(vs_b3_probe[i].box && vs_b3_probe[i].who==by && (age<0 || coop_now()-vs_b3_probe[i].born<(uint32_t)age)){age=(float)(coop_now()-vs_b3_probe[i].born);anim=MEMF(vs_b3_probe[i].actor+0x420);}
    tt_dbg("[COMBAT3] NATIVE_HIT t=%u P%d->P%d hp=%d->%d down=%d state=%u box_age_ms=%.0f attacker_anim=%.4f source=%08X owner=%08X\n",coop_now(),by+1,v+1,(int32_t)before,(int32_t)MEM32(victim+0x2FC),vs_down_abs(v),MEM32(victim+0x408),age,anim,src,own);
}

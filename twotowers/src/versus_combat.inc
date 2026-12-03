/* The128ReBits mod: the engine's weapon contact is the FFA impact clock. */
static int vs_b3_last_by[VS_MAXP]={-1,-1,-1,-1,-1,-1,-1,-1},vs_b3_last_k2[VS_MAXP],vs_b3_last_k4[VS_MAXP];
static uint32_t vs_b3_last_t[VS_MAXP];
static int vs_b3_native(void) { return tt_vs_on() && vs_nslots()>2 && !vs_b3_old(); }
static int vs_b3_contact(uint32_t victim,uint32_t msg)
{
    extern int tt_vs_teams(void);int v,by=-1,i,k2=0,k4=0;uint32_t src,a,now=coop_now();VsCombatProbe *box=NULL;
    float dx,dy,dz,d,fx,fy,fn,cosine=1,reach;const char *reason=NULL;
    if(!vs_b3_native() || victim<0x10000u || (v=vs4_slot_of(victim))<0 || msg<0x10000u || MEM32(msg)!=0x103u)return 0;
    src=MEM32(msg+4);by=vs4_slot_of(MEM32(msg+0x1C));
    for(i=0;i<128;i++)if(vs_b3_probe[i].box && (vs_b3_probe[i].weapon==src || (by>=0 && vs_b3_probe[i].who==by && (src==vs_actor(by) || src==vs_twin_of(by)))) && vs_b3_probe[i].k2==(int)MEM32(msg+0x18) && now-vs_b3_probe[i].born<6000u && (!box || vs_b3_probe[i].born>box->born))box=&vs_b3_probe[i];
    if(by<0 && box)by=box->who;
    if(by<0)by=vs4_slot_of(src);
    if(by<0 && src>=0x10000u && src<0x88000000u)by=vs4_slot_of(MEM32(src+0x11C));
    if((vs_down_abs(v) || vs_fell[v]))reason="eliminated_target";
    else if(vs_state!=0)reason="round_inactive";
    else if(by==v)reason="self_contact";
    else if(by>=0 && (vs_down_abs(by) || vs_fell[by]))reason="eliminated_attacker";
    else if(by>=0 && tt_vs_teams() && (by&1)==(v&1))reason="same_team";
    if(reason){tt_dbg("[COMBAT3] REJECT t=%u P%d->P%d reason=%s\n",now,by+1,v+1,reason);return 1;}
    if(by<0)return 0;
    if(!box){if(src==vs_actor(by) || src==vs_twin_of(by) || (src>=0x10000u && src<0x88000000u && MEM32(src)==0x174980u)){
        tt_dbg("[COMBAT3] REJECT t=%u P%d->P%d reason=untracked_melee native_kind=%u\n",now,by+1,v+1,MEM32(msg+0x18));return 1;}return 0;} /* projectiles keep their path until block 4 */
    a=vs_actor(by);if(a<0x10000u)return 1;k2=box->k2;k4=box->k4;
    dx=MEMF(victim+0xF0)-MEMF(a+0xF0);dy=MEMF(victim+0xF4)-MEMF(a+0xF4);dz=MEMF(victim+0xF8)-MEMF(a+0xF8);d=hypotf(dx,dy);
    fx=MEMF(a+0x70);fy=MEMF(a+0x74);fn=hypotf(fx,fy);if(fn>1e-4f && d>1e-4f)cosine=(fx*dx+fy*dy)/(fn*d);
    reach=(k4==3?4.4f:vs4_reach(by))+vs4_body(v)+1;
    if(box->hits>>v&1u)reason="duplicate_box_contact";
    else if(d>reach)reason="out_of_reach";
    /* Native contact tests the animated weapon/target geometry. Torso facing
       is not the weapon arc during a spin. Keep a torso cone for aimed stabs;
       BODYCONE3 re-enables the extra restriction for controlled comparisons. */
    else if(d>1.8f && cosine<-.2f && (k2==6 || (getenv("TT_VS_BODYCONE3") && atoi(getenv("TT_VS_BODYCONE3"))==1)))reason="behind_at_impact";
    else if(fabsf(dz)>6+vs4_body(v)+vs4_body(by))reason="height_at_impact";
    else if(vs_on_ground(victim))reason="lying_target";
    if(reason){box->rejects++;box->reason=reason;tt_dbg("[COMBAT3] REJECT t=%u P%d->P%d reason=%s d=%.3f cosine=%.3f kind=%d/%d\n",now,by+1,v+1,reason,d,cosine,k2,k4);return 1;}
    box->hits|=1u<<v;
    if(k2==6){int cap=(int32_t)MEM32(victim+0x300)*(getenv("TT_VS_STABPCT")?atoi(getenv("TT_VS_STABPCT")):40)/100;if((int32_t)MEM32(msg+0x14)>cap)MEM32(msg+0x14)=(uint32_t)cap;}
    vs_b3_last_by[v]=by;vs_b3_last_k2[v]=k2;vs_b3_last_k4[v]=k4;vs_b3_last_t[v]=now;
    tt_dbg("[COMBAT3] IMPACT t=%u round=%d P%d->P%d state=%u anim_time=%.4f box_age_ms=%u d=%.3f cosine=%.3f kind=%d/%d native_kind=%u damage=%d reaction=native angle_source=weapon_contact\n",now,vs_round,by+1,v+1,MEM32(a+0x408),MEMF(a+0x420),now-box->born,d,cosine,k2,k4,MEM32(msg+0x18),(int32_t)MEM32(msg+0x14));
    return 0;
}

/* The128ReBits mod v2: bounded arena camera. OLD2 retains the pre-block camera. */
typedef struct { float h, pitch, len, eye[3], cost; unsigned mask; int blocked, clipped; } VsArenaView;
static int vs_b2_old(void) { const char *s = getenv("TT_VS_OLD2"); return s && atoi(s) == 1; }
static float vs_b2_min(void) { return vs_arena.camera_ok ? vs_arena.min_dist : 16; }
static float vs_b2_max(void) { return fminf(vs_arena.camera_ok ? vs_arena.max_dist : 45, 45); }
static float vs_b2_head(int p)
{
    const char *s = vs_skin_abs(p);
    if (vs_cpu_big(s)) return 12;
    if (s && (!strcmp(s,"gimli") || !strcmp(s,"frodo") || !strcmp(s,"sam") || !strcmp(s,"merry") || !strcmp(s,"pippin"))) return 3.6f;
    return 5.6f;
}
static int vs_b2_box_hit(const float *a, const float *b, const float *box)
{
    float lo = 0, hi = 1; int j;
    for (j=0;j<3;j++) { float d=b[j]-a[j];
        if (fabsf(d)<1e-6f) { if (a[j]<box[j] || a[j]>box[j+3]) return 0; }
        else { float u=(box[j]-a[j])/d, v=(box[j+3]-a[j])/d, t; if(u>v){t=u;u=v;v=t;} lo=fmaxf(lo,u);hi=fminf(hi,v);if(lo>hi)return 0; }
    }
    return hi>0.02f && lo<0.98f;
}
static int vs_b2_occ(const float *a, const float *b)
{
    int i;
    for(i=0;i<vs_arena.no;i++) { const VsArenaOccluder *o=&vs_arena.occluder[i];
        if(!o->cylinder) { if(vs_b2_box_hit(a,b,o->v))return 1; }
        else { float dx=b[0]-a[0],dy=b[1]-a[1],x=a[0]-o->v[0],y=a[1]-o->v[1];
            float A=dx*dx+dy*dy,B=2*(x*dx+y*dy),C=x*x+y*y-o->v[3]*o->v[3],lo=0,hi=1,dz=b[2]-a[2];
            if(A<1e-6f) { if(C>0)continue; } else { float d=B*B-4*A*C;if(d<0)continue;d=sqrtf(d);lo=fmaxf(lo,(-B-d)/(2*A));hi=fminf(hi,(-B+d)/(2*A)); }
            if(fabsf(dz)<1e-6f){if(a[2]<o->v[2] || a[2]>o->v[2]+o->v[4])continue;}
            else {float u=(o->v[2]-a[2])/dz,v=(o->v[2]+o->v[4]-a[2])/dz,t;if(u>v){t=u;u=v;v=t;}lo=fmaxf(lo,u);hi=fminf(hi,v);}
            if(lo<=hi && hi>0.02f && lo<0.98f)return 1;
        }
    }
    return 0;
}
static void vs_b2_bound_eye(float *eye, const float *look)
{
    float cap=vs_b2_max(),d2=0;int j;
    if(vs_arena.volume_ok)for(j=0;j<3;j++)eye[j]=fmaxf(vs_arena.volume[j],fminf(vs_arena.volume[j+3],eye[j]));
    if(vs_arena.ceiling_ok)eye[2]=fminf(eye[2],vs_arena.ceiling_z-0.5f);
    for(j=0;j<3;j++)d2+=(eye[j]-look[j])*(eye[j]-look[j]);
    if(d2>cap*cap){
        if(vs_arena.volume_ok){float near[3],v[3],A=0,B=0,C=-cap*cap,t,disc;
            for(j=0;j<3;j++)near[j]=fmaxf(vs_arena.volume[j],fminf(vs_arena.volume[j+3],look[j]));
            if(vs_arena.ceiling_ok)near[2]=fminf(near[2],vs_arena.ceiling_z-0.5f);
            for(j=0;j<3;j++){float o=near[j]-look[j];v[j]=eye[j]-near[j];A+=v[j]*v[j];B+=2*o*v[j];C+=o*o;}
            if(C>0 || A<1e-8f){memcpy(eye,near,sizeof near);return;}
            disc=fmaxf(0,B*B-4*A*C);t=fmaxf(0,fminf(1,(-B+sqrtf(disc))/(2*A)));
            for(j=0;j<3;j++)eye[j]=near[j]+t*v[j];
        }else{float k=cap/sqrtf(d2);for(j=0;j<3;j++)eye[j]=look[j]+(eye[j]-look[j])*k;}
    }
}
static int vs_b2_balin_walk(float x, float y)
{
    static int xs[4096],ys[4096],values[4096];static unsigned levels[4096];
    int ix=(int)floorf(x),iy=(int)floorf(y),key=(ix&63)*64+(iy&63);
    if(levels[key]!=coop_level_n+1u || xs[key]!=ix || ys[key]!=iy){
        levels[key]=coop_level_n+1u;xs[key]=ix;ys[key]=iy;
        values[key]=vs_union_walk(ix+0.5f,iy+0.5f);
    }
    return values[key];
}
static void vs_b2_eval(VsArenaView *v, const float *look, float heading, float rise, float length, unsigned mask, float previous, float bound)
{
    float cp,sp,dx,dy,dz,d; int p;
    memset(v,0,sizeof *v);v->h=heading;v->len=fmaxf(vs_b2_min(),fminf(length,vs_b2_max()));
    v->len=fmaxf(v->len,fminf(vs_b2_max(),rise/0.96f));
    rise=fminf(rise,v->len*0.96f);v->pitch=asinf(rise/v->len);cp=cosf(v->pitch);sp=sinf(v->pitch);
    v->eye[0]=look[0]-cosf(heading)*cp*v->len;v->eye[1]=look[1]-sinf(heading)*cp*v->len;v->eye[2]=look[2]+sp*v->len;
    vs_b2_bound_eye(v->eye,look);
    dx=look[0]-v->eye[0];dy=look[1]-v->eye[1];dz=v->eye[2]-look[2];d=sqrtf(dx*dx+dy*dy+dz*dz);
    v->len=d;v->h=atan2f(dy,dx);v->pitch=atan2f(dz,hypotf(dx,dy));v->mask=mask;
    v->cost=fabsf(remainderf(v->h-previous,6.2831853f))*7 + fabsf(rise-(vs_arena.camera_ok?vs_arena.max_height:22))*0.12f + (vs_b2_max()-d)*0.3f;
    if(d<vs_b2_min()-0.01f || d>vs_b2_max()+0.01f || (vs_arena.volume_ok && (v->eye[0]<vs_arena.volume[0] || v->eye[0]>vs_arena.volume[3] || v->eye[1]<vs_arena.volume[1] || v->eye[1]>vs_arena.volume[4] || v->eye[2]<vs_arena.volume[2] || v->eye[2]>vs_arena.volume[5]))) {v->cost+=10000;return;}
    cp=cosf(v->pitch);sp=sinf(v->pitch);
    if(MEM32(0x1BB2A4u)==3u){int walk=vs_b2_balin_walk(v->eye[0],v->eye[1]);
        v->cost+=fabsf(d-24)*3; /* distant views cross extra pillars despite a clear target ray */
        if(walk<=0)v->cost+=walk==0?1800:700;
    }
    if(vs_b2_occ(look,v->eye) || vs_ray(look[0],look[1],look[2],v->eye[0],v->eye[1],v->eye[2])<0.97f)v->cost+=900;
    for(p=0;p<vs_arena_n() && v->cost<bound;p++)if((mask>>p&1u) && vs_cam_live(p)) {
        uint32_t a=vs_actor(p);float point[3]={MEMF(a+0xF0),MEMF(a+0xF4),MEMF(a+0xF8)+vs_b2_head(p)*0.75f};
        float x=point[0]-look[0],y=point[1]-look[1],z=point[2]-look[2],fw=(x*cosf(v->h)+y*sinf(v->h))*cp-z*sp;
        float vt=(x*cosf(v->h)+y*sinf(v->h))*sp+z*cp,side=-x*sinf(v->h)+y*cosf(v->h);
        if(fabsf(vt)>0.30f*(d+fw) || fabsf(side)>0.39f*(d+fw)){v->clipped++;v->cost+=160;}
        { int q; float rx=v->eye[0]-point[0],ry=v->eye[1]-point[1],rr=rx*rx+ry*ry;
            for(q=0;q<vs_arena_n() && rr>0.01f;q++)if(q!=p && vs_actor(q)>=0x10000u) { /* downed actors can still be visibly standing until block 3 */
                uint32_t b=vs_actor(q);float ox=MEMF(b+0xF0)-point[0],oy=MEMF(b+0xF4)-point[1],t=(ox*rx+oy*ry)/rr;
                float radius=vs_cpu_big(vs_skin_abs(q))?4.0f:2.1f,z=point[2]+t*(v->eye[2]-point[2]);
                float body_height=vs_b2_head(q)+1.5f;uint32_t state=MEM32(b+0x408);
                if(vs_down_abs(q) && (state==48u || state==50u))body_height=1.5f;
                if(t>0.02f && t<0.98f && hypotf(ox-rx*t,oy-ry*t)<radius && z>MEMF(b+0xF8)+0.5f && z<MEMF(b+0xF8)+body_height) {v->blocked++;v->cost+=900;break;}
            }
        }
        if(vs_b2_occ(point,v->eye) || vs_ray(point[0],point[1],point[2],v->eye[0],v->eye[1],v->eye[2])<0.975f){v->blocked++;v->cost+=1200;}
        {float torso[3]={point[0],point[1],MEMF(a+0xF8)+2.5f};
            if(vs_b2_occ(torso,v->eye) || vs_ray(torso[0],torso[1],torso[2],v->eye[0],v->eye[1],v->eye[2])<0.975f){v->blocked++;v->cost+=1200;}
            if(MEM32(0x1BB2A4u)==3u){float dxy=hypotf(v->eye[0]-point[0],v->eye[1]-point[1]),t;
                for(t=2;t<dxy;t+=1)if(vs_b2_balin_walk(point[0]+(v->eye[0]-point[0])*t/dxy,point[1]+(v->eye[1]-point[1])*t/dxy)==0){v->blocked++;v->cost+=1500;break;}
            }
        }
    }
}
static unsigned vs_b2_selection(void)
{
    unsigned live=0,human=0,selected;int p,q,follow;float lo[2]={1e9f,1e9f},hi[2]={-1e9f,-1e9f};
    extern int tt_vs_cpu(int),tt_vs_camera_mode(void),tt_vs_teams(void);
    for(p=0;p<vs_arena_n();p++)if(vs_cam_live(p)){uint32_t a=vs_actor(p);live|=1u<<p;if(!tt_vs_cpu(p))human|=1u<<p;for(q=0;q<2;q++){float v=MEMF(a+0xF0+4*q);lo[q]=fminf(lo[q],v);hi[q]=fmaxf(hi[q],v);}}
    follow=!tt_vs_camera_mode() && human && !(human&(human-1));
    if(!follow) {
        float cx=0,cy=0,z=-1e9f,best=1e9f,maxh=vs_arena.camera_ok?vs_arena.max_height:22;int num=0,k;
        if(hypotf(hi[0]-lo[0],hi[1]-lo[1])<=30)return live;
        if(MEM32(0x1BB2A4u)==3u && !vs_arena.camera_ok)maxh=8.5f;
        for(p=0;p<vs_arena_n();p++)if(live>>p&1u){uint32_t a=vs_actor(p);cx+=MEMF(a+0xF0);cy+=MEMF(a+0xF4);z=fmaxf(z,MEMF(a+0xF8));num++;}
        cx/=num;cy/=num;z+=2;
        for(k=0;k<12;k++){float h=k*0.5235988f,pt=asinf(fminf(0.95f,maxh/vs_b2_max()));best=fminf(best,vs_cam_fit(cx,cy,z,cosf(h),sinf(h),pt,-1));}
        if(best<=vs_b2_max())return live;
    }
    selected=human;
    if(!selected){for(p=0;p<vs_arena_n();p++)if(live>>p&1u){selected=1u<<p;break;}}
    for(p=0;p<vs_arena_n();p++)if(selected>>p&1u){uint32_t a=vs_actor(p);float best=1e30f;int foe=-1;
        if(human && !(human>>p&1u))continue;
        for(q=0;q<vs_arena_n();q++)if(q!=p && (live>>q&1u) && (!tt_vs_teams() || (p&1)!=(q&1))){uint32_t b=vs_actor(q);float d=hypotf(MEMF(a+0xF0)-MEMF(b+0xF0),MEMF(a+0xF4)-MEMF(b+0xF4));if(d<best){best=d;foe=q;}}
        if(foe>=0)selected|=1u<<foe;
        if(!human)break;
    }
    return selected?selected:live;
}
static void vs_camera_arena(void)
{
    extern int tt_in_scene(void);static unsigned level=~0u;static uint32_t tick,search,transition,last_change;
    static int solved;static float look[3],h,pt,len,from_h,from_pt,from_len,to_h,to_pt,to_len;
    static float veto_h[8];static uint32_t veto_t[8];static int veto_i;
    uint32_t cm=MEM32(0x43B164u),now=coop_now();unsigned mask;int p,j,count=0;float center[3]={0,0,-1e9f},dt,minh,maxh;
    if(cm<0x10000u || !vs_have || getenv("TT_VS_NOCAM") || tt_in_scene())return;
    if(vs_arena_spawns() && vs_arena_placed_round!=vs_round)return;
    if(level!=coop_level_n){level=coop_level_n;tick=search=transition=last_change=0;solved=0;memset(veto_t,0,sizeof veto_t);}
    mask=vs_b2_selection();if(!mask)return;
    for(p=0;p<vs_arena_n();p++)if(mask>>p&1u){uint32_t a=vs_actor(p);center[0]+=MEMF(a+0xF0);center[1]+=MEMF(a+0xF4);center[2]=fmaxf(center[2],MEMF(a+0xF8));count++;}
    center[0]/=count;center[1]/=count;center[2]+=2;
    /* A target beyond the eye box creates a vertical pole and unstable yaw.
       Keep the aim inside; framing/occlusion still use real actor positions. */
    if(vs_arena.volume_ok)for(j=0;j<2;j++){float margin=fminf(4,(vs_arena.volume[j+3]-vs_arena.volume[j])*0.25f);
        center[j]=fmaxf(vs_arena.volume[j]+margin,fminf(vs_arena.volume[j+3]-margin,center[j]));}
    dt=tick?fminf((now-tick)/1000.0f,0.05f):0;tick=now;
    if(!solved)memcpy(look,center,sizeof look);else for(j=0;j<3;j++)look[j]+=(center[j]-look[j])*fminf(1,dt*7);
    minh=vs_arena.camera_ok?vs_arena.min_height:8;maxh=vs_arena.camera_ok?vs_arena.max_height:22;
    if(MEM32(0x1BB2A4u)==3u && !vs_arena.camera_ok)maxh=8.5f;
    if(maxh<minh)minh=maxh;
    if(!solved || now-search>=150u){VsArenaView best,c,current;int k,r,i;float previous=solved?h:(vs_arena.nh?vs_arena.heading[0]*0.01745329252f:1.5707963f);
        float lengths[3]={fmaxf(vs_b2_min(),fminf(24,vs_b2_max())),fminf(36,vs_b2_max()),vs_b2_max()};
        search=now;best.cost=1e30f;
        vs_b2_eval(&current,look,previous,solved?sinf(pt)*len:maxh,solved?len:lengths[0],mask,previous,1e30f);
        if(solved && now-transition>=1250u){int hidden=0; /* async depth must belong to this settled view */for(p=0;p<vs_arena_n();p++)if((mask>>p&1u) && vs_cam_live(p) && coop_tag_hidden[p])hidden++;
            if(hidden && now-last_change>=800u){int v=veto_i++&7;veto_h[v]=h;veto_t[v]=now+8000u;current.cost+=1300*hidden;last_change=now;}
        }
        best=current;
        {int angles=MEM32(0x1BB2A4u)==3u?48:24;
        for(k=0;k<angles+vs_arena.nh;k++)for(r=0;r<3;r++)for(i=0;i<3;i++){
            float a=k<angles?previous+(float)((k+1)/2)*(k&1?1:-1)*(6.2831853f/angles):vs_arena.heading[k-angles]*0.01745329252f;
            float rise=minh+(maxh-minh)*(float)r*0.5f,bias=0;int v;
            for(v=0;v<8;v++)if(veto_t[v]>now && fabsf(remainderf(a-veto_h[v],6.2831853f))<0.35f)bias+=1600;
            if(bias>best.cost)continue;
            vs_b2_eval(&c,look,a,rise,lengths[i],mask,previous,best.cost-bias);c.cost+=bias;
            if(c.cost<best.cost)best=c;
        }}
        if(!solved || (now-transition>=750u && best.cost+60<current.cost)){
            from_h=solved?h:best.h;from_pt=solved?pt:best.pitch;from_len=solved?len:best.len;
            to_h=best.h;to_pt=best.pitch;to_len=best.len;transition=now;
            tt_dbg("[CAMERA] DECISION t=%u heading=%.3f distance=%.3f blocked=%d clipped=%d mask=%X cost=%.1f transition_ms=750\n",now,to_h,to_len,best.blocked,best.clipped,mask,best.cost);
        }
        if(!solved){h=to_h;pt=to_pt;len=to_len;solved=1;}
    }
    {float t=fminf(1,(now-transition)/750.0f),s=t*t*(3-2*t),eye[3],cp;
        h=from_h+remainderf(to_h-from_h,6.2831853f)*s;pt=from_pt+(to_pt-from_pt)*s;len=fmaxf(vs_b2_min(),fminf(vs_b2_max(),from_len+(to_len-from_len)*s));cp=cosf(pt);
        eye[0]=look[0]-cosf(h)*cp*len;eye[1]=look[1]-sinf(h)*cp*len;eye[2]=look[2]+fmaxf(minh,fminf(maxh,sinf(pt)*len));vs_b2_bound_eye(eye,look);
        for(j=0;j<3;j++){MEMF(cm+0x40+4*j)=MEMF(cm+0x64+4*j)=look[j];MEMF(cm+0x50+4*j)=MEMF(cm+0x74+4*j)=eye[j];}
        MEMF(cm+0x60)=MEMF(cm+0x84)=atan2f(look[1]-eye[1],look[0]-eye[0])-1.5707963f;
    }
    vs_cam_ours=1;vs_b2_audit(cm);
}

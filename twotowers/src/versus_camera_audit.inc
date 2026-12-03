/* The128ReBits mod v2, block 2: measure the rendered view, including OLD2. */
static int coop_project(float wx, float wy, float wz, float *fx, float *fy);
static void vs_b2_decor_survey(void);
static float coop_depth_dist(float d);
static void vs_b2_depth_point(int p)
{
    extern uint32_t coop_persp_obj_get(void);extern volatile float xbox_zprobe_req[4][2],xbox_zprobe_res[4];
    uint32_t c=coop_persp_obj_get();float n,f,E[3],P[3],z=coop_depth_dist(xbox_zprobe_res[p]);int j;
    float u=xbox_zprobe_req[p][0]/640.0f,v=xbox_zprobe_req[p][1]/480.0f;
    if(c<0x10000u || !isfinite(z) || z<=0 || z>200 || u<0 || u>1 || v<0 || v>1)return;
    n=MEMF(c);f=MEMF(c+4);if(n<=0.01f || f<=n)return;
    for(j=0;j<3;j++) {float q=MEMF(c+0xC8+4*j),far=MEMF(c+0x108+4*j);
        E[j]=q-n*(far-q)/(f-n);
        P[j]=q+(MEMF(c+0xD8+4*j)-q)*u+(MEMF(c+0xF8+4*j)-q)*v;
        P[j]=E[j]+(P[j]-E[j])*(z/n);
    }
    tt_dbg("[CAMOCC] P%d blocker=%.3f,%.3f,%.3f eye=%.3f,%.3f,%.3f depth=%.3f\n",p+1,P[0],P[1],P[2],E[0],E[1],E[2],z);
}
static void vs_b2_view_audit(uint32_t cm, uint32_t now)
{
    extern uint32_t coop_persp_obj_get(void);uint32_t c=coop_persp_obj_get();float n,f,E[3],N[3],D[3],R[3],U[3],dot=0,nc=0,nv=0,r=0,u=0;int j;
    if(c<0x10000u)return;n=MEMF(c);f=MEMF(c+4);if(n<=0 || f<=n)return;
    for(j=0;j<3;j++){float q=MEMF(c+0xC8+4*j);E[j]=q-n*(MEMF(c+0x108+4*j)-q)/(f-n);
        N[j]=(q+MEMF(c+0xE8+4*j))*0.5f-E[j];D[j]=MEMF(cm+0x40+4*j)-E[j];
        R[j]=MEMF(c+0xD8+4*j)-q;U[j]=MEMF(c+0xF8+4*j)-q;
        dot+=D[j]*N[j];nc+=D[j]*D[j];nv+=N[j]*N[j];r+=R[j]*R[j];u+=U[j]*U[j];}
    tt_dbg("[CAMVIEW] t=%u forward_dot=%.5f fov_tan=%.4f,%.4f eye=%.3f,%.3f,%.3f native=%.3f,%.3f\n",now,dot/sqrtf(fmaxf(1e-8f,nc*nv)),sqrtf(r)/(2*sqrtf(nv)),sqrtf(u)/(2*sqrtf(nv)),E[0],E[1],E[2],MEMF(cm),MEMF(cm+4));
}
static void vs_b2_audit(uint32_t cm)
{
    static uint32_t last; uint32_t now = coop_now(); int p, live = 0, hidden = 0, screen = 0, outside = 0; unsigned mask = 0, hm = 0;
    float dx, dy, dz;
    if (cm < 0x10000u || now - last < 1000u) return;
    last = now;
    for (p = 0; p < vs_nslots(); p++) if (vs_cam_live(p)) { uint32_t a = vs_actor(p); float x, y; int on;
        live++; mask |= 1u << p;
        on = coop_project(MEMF(a + 0xF0), MEMF(a + 0xF4), MEMF(a + 0xF8) + 4, &x, &y) && x >= 0 && x <= 640 && y >= 0 && y <= 480;
        if (!on) outside++;
        if (coop_tag_hidden[p]) { hidden++; hm |= 1u << p; if (on) screen++; if(getenv("TT_VS_CAMERASURVEY"))vs_b2_depth_point(p); }
    }
    dx = MEMF(cm + 0x50) - MEMF(cm + 0x40); dy = MEMF(cm + 0x54) - MEMF(cm + 0x44); dz = MEMF(cm + 0x58) - MEMF(cm + 0x48);
    tt_dbg("[CAMERA] t=%u round=%d state=%d distance=%.3f live=%d hidden=%d hidden_screen=%d offscreen=%d live_mask=%X hidden_mask=%X eye=%.3f,%.3f,%.3f look=%.3f,%.3f,%.3f\n", now, vs_round, vs_state, sqrtf(dx*dx+dy*dy+dz*dz), live, hidden, screen, outside, mask, hm, MEMF(cm + 0x50), MEMF(cm + 0x54), MEMF(cm + 0x58), MEMF(cm + 0x40), MEMF(cm + 0x44), MEMF(cm + 0x48));
    if(getenv("TT_VS_CAMERASURVEY"))vs_b2_view_audit(cm,now);
    if (getenv("TT_VS_CAMERASURVEY") && vs_state == 0 && now - vs_round_t0 > 3000u) vs_b2_decor_survey();
}

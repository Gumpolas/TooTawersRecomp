/* (CQBOSS + CQCLASS, RESTO 2026-12-17) Conquest: a boss you can see and kill, and two classes that play differently.
 *
 * CQBOSS (TT_VS_OLDCQBOSS=1: off; log [CQBOSS]).  A playtest: "Lurtz never dies, his health is almost endless".
 *   The AI hero (CQ13H) rose with x5 health (Lurtz 250 -> 1250) and P1, before the promotion, dealt every blow
 *   at half (archer's own blows at a third): ten times a soldier's worth of hits, and nothing showed it.
 *   - P1's blows on a boss (the enemy AI hero, Lurtz) are whole, not halved (promoted: x2.5 as before);
 *   - the AI hero's health x3 (TT_VS_OLDCQBOSSHP=1: x5);
 *   - his name and health bar at the top while he is near (45 u) or for 8 s after P1 hit him.
 * CQCLASS (TT_VS_OLDCQCLASS=1: off; log [CQCLASS]).  The respawn menu's SOLDIER and ARCHER were the same body:
 *   SOLDIER  health x1.25, his blows 2/3 (were 1/2), takes 50 % from enemy soldiers (was 60 %);
 *   ARCHER   health x0.85, arrows 3/4 (were 1/2), 60 arrows at the respawn (were 40), takes 70 %;
 *   HERO     unchanged (x2.5).  The menu says it in one line. */
static int cqb_on(void) { return !getenv("TT_VS_OLDCQBOSS") && cq43_solo(); }
/* (CQ3) the menu's class (options.c tt_vs_cq_class: 0 sword, 1 archer, 2 pike; -1 none) -- the stats then on either side,
 * the respawn menu or not; PIKE: blows x0.85 at reach (the victim 2.5 u or more away: the lunge's tip), x0.55 close in,
 * takes 60 %, health as it is */
static int cq3_cls(void) { extern int tt_vs_cq_class(void); return cq43_solo() ? tt_vs_cq_class() : -1; }
static int cq3_pike(void) { return cq3_cls() == 2 && !cq_archer && !cq_promoted; }
static int cqb_class_on(void) { return !getenv("TT_VS_OLDCQCLASS") && (cq_spawn_menu_on() || cq3_cls() >= 0); }
static uint32_t cqb_last, cqb_last_t, cqb_life_e, cqb_set_mx; static int cqb_life_done;

/* (CQ3T) the three classes as a triangle (LOTR Conquest's warrior/archer/scout, Chivalry's footman/vanguard/archer, Mount & Blade's
 * spears against the big ones): the sword's shield takes the arrows and he cuts archers down, the pike outreaches and fells
 * bosses and heroes but has no shield, the archer's quiver refills and he strikes hardest from afar but is weak up close;
 * TT_VS_OLDCQ3T the CQ3 classes as they were */
static int cq3t_on(void) { return cq3_cls() >= 0 && !getenv("TT_VS_OLDCQ3T"); }
/* (CQ3F, 2026-12-20) the class you can feel: a playtest (jefes7) "no he visto una diferencia entre uno y otro" -- the CQ3T
 * edges are numbers in the damage only. Now each one says so when it works, a short line (one kind each 12 s, any 5 s):
 * the sword's shield on an arrow, the sword on an archer, the pike at reach / on a boss / on a flag, the archer's long
 * shot; and at each life the class and its edge. TT_VS_OLDCQ3F=1: silent, as before */
static void cq3f_say(int kind, const char *en, const char *es)
{
    static uint32_t last[8], any; uint32_t now = coop_now();
    if (getenv("TT_VS_OLDCQ3F") || kind < 0 || kind >= 8 || cq29_winner || vs_state != 0) return;
    if ((last[kind] && now - last[kind] < 12000u) || (any && now - any < 5000u)) return;
    last[kind] = now | 1u; any = now | 1u;
    vs_notice_post(tt_mode_text(en, es), 1800u, 0, 0xFF80FFFFu, 1);   /* (light yellow, ABGR) */
    { static int n; if (n++ < 40) tt_dbg("[CQ3F] t %u kind %d: %s\n", now, kind, en); }
}
static int cq3t_archer_foe(uint32_t e) { const char *n = coop_nm(e); return n && (strstr(n, "rcher") || strstr(n, "RCHER")); }
static int cqb_boss(uint32_t e)
{
    int foe;
    if (!e || !cq_alive(e)) return 0;
    /* (CQBFOE, 2026-12-20) Lurtz is the boss only when he is P1's enemy: with P1 on Isengard the level's Lurtz is his ally,
     * and the boss bar and the Survival boss's clips would go on a friend whose blows are friendly fire both ways (jefes7 was
     * NOT this case: P1 played Rohan there -- a guard for the other side).  TT_VS_OLDCQBFOE=1: any Lurtz, as before */
    if (coop_is_lurtz(e)) {
        uint32_t r = MEM32(e + 0x114u);
        if (getenv("TT_VS_OLDCQBFOE")) return 1;
        return cq_player_villain() ? (r == 2u || r == 23u) : r == 3u;
    }
    foe = cq9k_foe();
    return foe >= 0 && foe < 2 && e == cq13h_e[foe];
}
static const char *cqb_name(uint32_t e)
{
    int s;
    for (s = 0; s < 2; ++s) if (e == cq13h_e[s]) return cq13h_name(s);
    if (coop_is_lurtz(e)) return "LURTZ";
    return tt_mode_text("BOSS", "JEFE");
}
/* (CQBREACH, 2026-12-20) the boss's blows that go through: a playtest (jefes7, Amon Hen) -- "I hit him for a minute with
 * full combos and nothing", "he does nothing".  The log: after his roar was taken by slots 20/74 he stood ~40 s in slot 0
 * (idle) 4.5 u from P1, P1 facing and swinging, and not one blow either way ("blows on him 0, his blows on heroes 0"); the
 * bots' summaries are 0/0 too: the game's boxes miss Lurtz in his own clip set.  So, for the Conquest boss (jf_cq_cur) only:
 *  - P1 on him: a swing (+0x466) 250 ms old, him 5.5 u or nearer body to body, |dz| 3 or less, P1 facing him (cos 0.6),
 *    and no blow of P1's landed on him for 700 ms: the game's own damage call (0x84220, 60, attacker P1 at +0x4BC), so
 *    every Conquest rule (class, openings, the cap, merit, the kill) runs as for a native blow; one each 450 ms; a native
 *    blow that lands within 350 ms after ours is dropped (one blow, not two).  Not for the archer's bow;
 *  - he on P1: once in each impact phase of his own blow (jf2_phase_now 2), P1 within 5 u and in front of him (cos 0.6),
 *    no blow of his landed in that blow: 0x84220 on P1, 100 (his native blow's input), attacker him.  Known limit: a
 *    block does not stop it (no block flag known for P1).
 * TT_VS_OLDCQBREACH=1: off; TT_VS_OLDCQBREACH2=1: only his blows on P1 off.  Log [CQBREACH] */
static uint32_t cqbr_win_t, cqbr_nat_t, cqbr_gave_t, cqbr_gave_e, cqbr_hurt_t, cqbr_blow_t; static int cqbr_in, cqbr_was, cqbr_ph, cqbr_done;
static int cqbr_on(void) { static int v = -1; if (v < 0) v = !getenv("TT_VS_OLDCQBREACH"); return v && cqb_on(); }
static void cqbr_note(uint32_t victim, uint32_t attacker, int damage)   /* (from cqb_damage) */
{
    uint32_t now = coop_now();
    if (cqbr_in || damage <= 0 || !jf_cq_cur) return;
    if (attacker == coop_first_char && victim == jf_cq_cur) cqbr_nat_t = now | 1u;   /* the game's own blow landed: no help now */
    if (victim == coop_first_char && attacker == jf_cq_cur) cqbr_hurt_t = now | 1u;
}
static void cqbr_hit(uint32_t victim, uint32_t attacker, int dmg)
{
    uint32_t args[2];
    args[0] = (uint32_t)dmg; args[1] = 0;
    MEM32(victim + 0x4BCu) = attacker;
    if (attacker == coop_first_char && MEM32(victim + 0x114u) == 3u) { MEM8(victim + 0x526u) = 1; coop_lastdmg_note(victim, 1); }   /* (the kill award's flag) */
    cqbr_in = 1; tt_gcall(0x00084220u, victim, 2, args); cqbr_in = 0;
}
static int cqbr_facing(uint32_t a, float dx, float dy, float d, float lim)   /* a's forward on (dx,dy) */
{
    float fx = MEMF(a + 0x70u), fy = MEMF(a + 0x74u), fn = sqrtf(fx * fx + fy * fy);
    if (fn < 0.5f || fn > 2.0f || d < 0.01f) return 0;
    return (fx * dx + fy * dy) / (fn * d) >= lim;
}
static void cqbr_frame(uint32_t now, uint32_t b)
{
    static int nl, nh; uint32_t p = coop_first_char, t = 0; int sw, ph, end2; float dx, dy, dz, d;
    if (!cqbr_on() || !b || !cq_alive(b) || !cq_alive(p) || !coop_va_ok(b, 0x530u) || !coop_va_ok(p, 0x530u) || coop_down[0]) { cqbr_was = 0; cqbr_ph = 0; return; }
    dx = MEMF(b + 0xF0u) - MEMF(p + 0xF0u); dy = MEMF(b + 0xF4u) - MEMF(p + 0xF4u); dz = MEMF(b + 0xF8u) - MEMF(p + 0xF8u);
    d = sqrtf(dx * dx + dy * dy);
    if (!(d == d)) return;
    /* P1 on him */
    sw = MEM8(p + 0x466u) != 0 && (!cq_archer || cq_promoted);
    if (sw && !cqbr_was) cqbr_win_t = now | 1u;   /* a swing starts */
    cqbr_was = sw;
    if (sw && now - cqbr_win_t >= 250u && (!cqbr_nat_t || now - cqbr_nat_t >= 700u) && (!cqbr_gave_t || now - cqbr_gave_t >= 450u)
        && d <= 5.5f && fabsf(dz) <= 3.0f && cqbr_facing(p, dx, dy, d, 0.6f)) {
        int32_t h0 = (int32_t)MEM32(b + 0x2FCu);
        cqbr_gave_t = now | 1u; cqbr_gave_e = b; cqbr_win_t = now | 1u;
        cqbr_hit(b, p, 60);
        if (nl++ < 40) tt_dbg("[CQBREACH] P1 %08X swing through boss %08X '%s' at %.1f u dz %+.1f: health %d -> %d (slot %d)\n", p, b, cqb_name(b), d, dz,
                              h0, (int32_t)MEM32(b + 0x2FCu), b == jf1_e && coop_va_ok(jf1_inst, 0x300u) ? (int)MEM32(jf1_inst + 0x248u) : -1);
    }
    /* he on P1 */
    ph = 0;
    if (b == jf1_e && !getenv("TT_VS_OLDCQBREACH2")) {   /* his blow's hit window (as jf2_foe_blow lets it through), else the impact phase */
        int k = jf2_kind_now(&t);
        if (k >= 1 && k <= 9 && k != 4 && k != 5 && k != 6)
            ph = jf1_w0[k] >= 0 ? ((int)t >= jf1_w0[k] && (int)t <= jf1_w1[k] ? 2 : 0) : jf2_phase_now(NULL) == 2 ? 2 : 0;
    }
    if (ph == 2 && cqbr_ph != 2) { cqbr_blow_t = now | 1u; cqbr_done = 0; }   /* his blow's impact begins */
    end2 = cqbr_ph == 2 && ph != 2;   /* (a short window: at its end) */
    cqbr_ph = ph;
    if (((ph == 2 && now - cqbr_blow_t >= 60u) || end2) && !cqbr_done && !(cqbr_hurt_t && (int32_t)(cqbr_hurt_t - cqbr_blow_t) >= 0)
        && d <= (getenv("TT_VS_OLDJFAGGR")?5.0f:6.0f) && fabsf(dz) <= 3.0f && cqbr_facing(b, -dx, -dy, d, 0.6f)) {
        int32_t h0 = (int32_t)MEM32(p + 0x2FCu);
        cqbr_done = 1;
        cqbr_hit(p, b, 100);
        if (!getenv("TT_VS_OLDCQ19J") && h0>(int32_t)MEM32(p+0x2FCu))
            tt_dbg("[CQBOSS] blow landed %08X damage %d\n",b,h0-(int32_t)MEM32(p+0x2FCu));
        if (nh++ < 40) tt_dbg("[CQBREACH] boss %08X '%s' blow through P1 %08X at %.1f u (%u ms): health %d -> %d\n", b, cqb_name(b), p, d, t, h0, (int32_t)MEM32(p + 0x2FCu));
    }
}
/* from cq_class_damage0, after its own early returns: -1 = not ours */
static uint32_t jf_cq_lurtz;   /* (JF3) the Lurtz seen in a blow */
/* Menu IDs 0 sword / 3 pike / 1 bow / 2 hero. The option and
 * the animation selector use 0 sword / 2 pike / 1 bow. */
static uint32_t cq19_released;
static int cq19_released_bow;
static uint32_t cq19_body(int role,const float *p)
{
    extern int tt_vs_no_ranged(void);
    int i,sd=!cq_player_villain(),bow=role==1; uint32_t best=0; float dist=1e30f;
    if (role==2 || bow==(cq19_cls==1)) return coop_first_char;
    if (bow && tt_vs_no_ranged()) return 0;
    for (i=0;i<coop_nchars;++i) {
        uint32_t t=coop_chars[i],c; float q[3],d; const char *nm;
        if (!cq_soldier(t,sd) || t==coop_twin || cq_party_actor(t) || coop_boss_kind(t) ||
            coop_is_lurtz(t) || t==cq13h_e[sd] || t==cq9b_cap || !cq29_up(t,-1)) continue;
        c=MEM32(t+0x494u); nm=coop_nm(t);
        if (!coop_va_ok(c,0x240u) || MEM32(c+4u)!=t || (MEM32(c)&0x68000u)) continue;
        if (t==cq19_released) { if (bow!=cq19_released_bow) continue; }
        else {
            if (sd && !tt_cqx_soldier(t) && _strnicmp(nm,"rohan",5) && _strnicmp(nm,"rWarrior",8)) continue;
            if (!sd && _strnicmp(nm,"uruk",4)) continue;
            if (!!ia4_archer(t)!=bow) continue;
        }
        sv26_xyz26(t,q); d=p?cq29_d2(q,p):0;
        if (d<dist) { best=t; dist=d; }
    }
    return best;
}
static int cq19_change(int role,const float *p)
{
    uint32_t h=coop_first_char,t=cq19_body(role,p);
    int cls=role==3?2:role;
    if (!t || coop_depth || coop_slot_cur!=0) return 0;
    if (t!=h) {
        uint32_t c=MEM32(t+0x494u),old=MEM32(h+0x494u),mask=MEM32(t+0x3A4u);
        uint32_t kind=MEM32(t+0x114u),hp=MEM32(t+0x300u),pc=MEM32(h+0x3A4u);
        const char *skin=cls==1?(cq_player_villain()?"urukarcher":"rohanarcher"):
            (cq_player_villain()?"urukhai":"rohanwarrior");
        int j,k; float from[3];
        if (!coop_va_ok(old,0x240u) || MEM32(old+4u)!=h || !hp || hp>50000u ||
            !coop_va_ok(c,0x240u) || MEM32(c+4u)!=t) return 0;
        sv26_xyz26(t,from);
        /* Keep the hero twin and its saved block independent. Transfer
         * controller ownership like coop_take, retaining each body's gear. */
        tt_gcall(0x53B30u,c,0,NULL); tt_gcall(0x53C20u,c,0,NULL);
        MEM32(c)|=0x8000u; MEM32(c+0x114u)=0; MEM32(c+0x98u)=MEM32(c+0xA0u)=0;
        MEM32(t+0x114u)=1; MEM32(t+0x3A4u)=pc;
        MEM32(t+0x300u)=MEM32(t+0x2FCu)=2000u;
        coop_first_char=t; MEM32(0x43B15Cu)=t; MEM32(0x43B160u)=c; MEM32(0x1CB8B4u)=0;
        snprintf(vs_p1_pick,sizeof vs_p1_pick,"%s",skin);
        MEM32(h+0x114u)=kind; MEM32(h+0x3A4u)=mask; MEM32(old)&=~0x8000u;
        MEM32(h+0x300u)=hp; tt_foe_revive(h,(int)hp);
        cqgnd_put(h,from); vs_show(h,1); vs_show(t,1);
        cq19_released=h; cq19_released_bow=cq19_cls==1;
        for (j=0;j<coop_nchars && coop_chars[j]!=h;++j) {}
        if (j==coop_nchars && j<COOP_MAXCHARS) coop_chars[coop_nchars++]=h;
        for (j=0;j<COOP_MAXCHARS+2;++j) if (cq29_deaths[j].actor==h || cq29_deaths[j].actor==t)
            memset(&cq29_deaths[j],0,sizeof cq29_deaths[j]);
        for (j=0;j<coop_nwpn && j<4;++j) {
            extern uint32_t coop_wobjs[]; extern int coop_nwobjs;
            uint32_t prev=coop_wpn_orig[j];
            if (!coop_va_ok(prev,0x120u) || MEM32(prev+0x11cu)!=h) continue;
            for (k=0;k<coop_nwobjs;++k) {
                uint32_t w=coop_wobjs[k];
                if (coop_va_ok(w,0x120u) && MEM32(w)==0x174980u && MEM32(w+0x11cu)==t &&
                    MEM32(w+0x114u)==MEM32(prev+0x114u)) {coop_wpn_orig[j]=w;break;}
            }
        }
        coop_save(coop_s1); cqb_set_mx=0;
        tt_dbg("[CQCLASS] swap body %08X -> %08X %s AI %08X side %u\n",h,t,skin,h,kind);
    }
    cq19_cls=cls; cq_archer=cls==1; cqb_life_done=0; cq19_reload=0;
    tt_dbg("[CQCLASS] pick deployed %d actor %08X\n",cls,t);
    return 1;
}
static void cq19_run(uint32_t now)
{
    static uint32_t last,actor,ammo; static float x,y;
    uint32_t h=coop_first_char;
    if (!cq_archer || cq_promoted || cq19_menu || coop_down[0] || !cq_alive(h) || vs_state!=0) {actor=0;return;}
    if (actor==h && now!=last && now-last<100u) {
        float dx=MEMF(h+0xF0)-x,dy=MEMF(h+0xF4)-y,d=dx*dx+dy*dy;
        float sx=(float)tt_vs_stick[0][0],sy=(float)tt_vs_stick[0][1];
        if (d>0.000001f && d<1.0f && sx*sx+sy*sy>400000000.0f && !MEM8(h+0x466u) &&
            vs_union_walk(x+1.1f*dx,y+1.1f*dy)==1) {
            MEMF(h+0xF0)+=dx*0.1f; MEMF(h+0xF4)+=dy*0.1f;
            MEMF(h+0x90)+=dx*0.1f; MEMF(h+0x94)+=dy*0.1f;
        }
    }
    if (actor==h && (MEM32(h+0x304u)&65535u)<ammo && !cq19_reload) cq19_reload=now+800u;
    if (cq19_reload && (int32_t)(now-cq19_reload)>=0) { sv_ammo(0,60); cq19_reload=0; }
    ammo=MEM32(h+0x304u)&65535u; actor=h; last=now; x=MEMF(h+0xF0); y=MEMF(h+0xF4);
}
static int cq19_bonus(int d,int pct)
{
    static int log; int64_t v=(int64_t)d*pct/100;
    if (pct!=100 && (log++<48 || getenv("TT_VS_CQLOG")))
        tt_dbg("[CQCLASS] bonus class %d pct %d base %d\n",cq19_cls,pct,d);
    return v>2147483647?2147483647:v>0?(int)v:d>0;
}
static int cqb_damage(uint32_t victim, uint32_t attacker, uint32_t source, int damage, int enemy)
{
    int cls = cqb_class_on(), foe_role;
    if (attacker >= 0x10000u && attacker != victim && coop_is_lurtz(attacker)) jf_cq_lurtz = attacker;   /* (JF3) Lurtz is in this battle */
    if (victim >= 0x10000u && coop_is_lurtz(victim)) jf_cq_lurtz = victim;
    if (cqbr_on() && !cqbr_in && attacker == coop_first_char && victim == cqbr_gave_e && cqbr_gave_t && coop_now() - cqbr_gave_t < 350u && damage > 0) {   /* (CQBREACH) */
        static int nd; if (nd++ < 10) tt_dbg("[CQBREACH] native blow %d on %08X right after ours: dropped\n", damage, victim);
        return 0;
    }
    if (cqbr_on()) cqbr_note(victim, attacker, damage);
    if (victim == coop_first_char && attacker >= 0x10000u && attacker == jf1_e && damage > 0 && !jf2_foe_blow(attacker, damage)) return 0;   /* (JF3) no blow from his roar, stun, fall or a native tail */
    if (victim == coop_first_char) {
        if (cls && !cq_promoted && cq_soldier(attacker, enemy)) {
            if (cq19_classes()) {
                float dx=MEMF(attacker+0xF0)-MEMF(victim+0xF0),dy=MEMF(attacker+0xF4)-MEMF(victim+0xF4);
                if (cq19_cls==0 && cqbr_facing(victim,dx,dy,sqrtf(dx*dx+dy*dy),0)) return cq19_bonus(damage,70);
                if (cq19_cls==2 && source!=attacker) return cq19_bonus(damage,115);
                return damage;
            }
            int take = cq_archer ? 70 : cq3_pike() ? 60 : 50;
            if (cq3t_on() && source != attacker && source >= 0x10000u) {   /* (CQ3T) an arrow: the shield, or none */
                take = cq_archer ? 70 : cq3_pike() ? 80 : 25;
                if (!cq_archer && !cq3_pike()) cq3f_say(0, "SHIELD: ARROW STOPPED", "ESCUDO: FLECHA PARADA");   /* (CQ3F) */
                static int na; if (na++ < 6) tt_dbg("[CQ3T] P1 (%s) arrow: %d%% of %d\n", cq_archer ? "archer" : cq3_pike() ? "pike" : "sword", take, damage);
            }
            static int n; if (n++ < 6) tt_dbg("[CQCLASS] P1 (%s) takes %d%% of %d\n", cq_archer ? "archer" : cq3_pike() ? "pike" : "soldier", take, damage);
            if (cq3t_on() && cq3_pike() && cq29_inside >= 0) {   /* (CQ3T) the pike holds a point: -25% */
                take = take * 3 / 4;
                cq3f_say(1, "PIKE HOLDS THE FLAG: -25% HURT", "PICA FIRME EN LA BANDERA: -25%");   /* (CQ3F) */
                static int np; if (np++ < 6) tt_dbg("[CQ3T] pike holds point %c: %d%% of %d\n", 'A' + cq29_inside, take, damage);
            }
            return (int)((int64_t)damage * take / 100) + (damage < 3);
        }
        return -1;
    }
    if (attacker != coop_first_char || victim == coop_p2 || !coop_va_ok(victim, 0x500u)) return -1;
    foe_role = enemy ? MEM32(victim + 0x114u) == 2u || MEM32(victim + 0x114u) == 23u : MEM32(victim + 0x114u) == 3u;
    if (!foe_role) return -1;
    if (cq19_classes() && cls && !cq_promoted) {
        float dist=cq_distance2(attacker,victim);
        if (cq19_cls==1) damage=cq19_bonus(damage,dist>64?150:source==attacker?70:100);
        if (cq19_cls==2) {
            uint32_t inst=MEM32(attacker+0x3D0u);
            if (cqb_boss(victim) || victim==cq13h_e[enemy] || coop_boss_kind(victim)) damage=cq19_bonus(damage,140);
            if (source==attacker && coop_va_ok(inst,0x250u) &&
                (MEM32(inst+0x248u)==43u || MEM32(inst+0x248u)==91u)) damage=cq19_bonus(damage,125);
        }
        if (!cqb_on() || !cqb_boss(victim)) return damage;
    }
    if (cqb_on() && cqb_boss(victim)) {
        cqb_last = victim; cqb_last_t = coop_now() | 1u;
        if (cq_merit_enabled() && !cq_promoted) {
            static int n; if (n++ < 6) tt_dbg("[CQBOSS] P1 hits boss %08X '%s' whole: %d (health %d of %d)\n", victim, cqb_name(victim), damage,
                (int32_t)MEM32(victim + 0x2FCu), (int32_t)MEM32(victim + 0x300u));
            if (!cq19_classes() && cq3t_on() && !cq_archer) {   /* (CQ3T) the pike fells the big ones, the sword struggles */
                int pct = cq3_pike() ? 150 : 80;
                if (cq3_pike()) cq3f_say(2, "PIKE: x1.5 ON THE BOSS", "PICA: x1,5 AL JEFE");   /* (CQ3F) */
                static int nb; if (nb++ < 6) tt_dbg("[CQ3T] %s on boss: x%d%%\n", cq3_pike() ? "pike" : "sword", pct);
                damage = (int)((int64_t)damage * pct / 100) + (damage < 2);
            }
            float jf = jf2_boss_hit(victim, damage, 1);   /* (JF3) his openings and his stun: x1.5 */
            if (jf != 1.0f) damage = (int)((float)damage * jf + 0.5f);
            if (!getenv("TT_VS_OLDCQBOCAP")) {   /* (CQBOCAP) one blow takes a tenth of his health at most (150 at least): the kill move
                * on a boss on the ground (msg +0x14 = 1030) took Lurtz or the AI hero down in one, as the Survival boss (SVBO2/3) */
                int32_t mx = (int32_t)MEM32(victim + 0x300u), cap = mx / 10 > 150 ? mx / 10 : 150;
                if (jf > 1.0f) cap = (int32_t)((float)cap * jf);
                if (damage > cap) { static int nc; if (nc++ < 6) tt_dbg("[CQBOCAP] boss %08X '%s' blow %d capped to %d (max %d)\n", victim, cqb_name(victim), damage, cap, mx); damage = cap; }
            }
            return damage;
        }
        return -1;
    }
    if (cls && cq_merit_enabled() && !cq_promoted) {
        if (cq_archer && source != coop_first_char) {   /* (his arrows) */
            if (cq3t_on()) {   /* (CQ3T) from afar, +30% */
                float dx = MEMF(victim + 0xF0) - MEMF(attacker + 0xF0), dy = MEMF(victim + 0xF4) - MEMF(attacker + 0xF4);
                if (dx * dx + dy * dy >= 15.0f * 15.0f) {
                    static int nf; if (nf++ < 6) tt_dbg("[CQ3T] archer's arrow from %.1f u: x0.98\n", sqrtf(dx * dx + dy * dy));
                    cq3f_say(3, "LONG SHOT +30%", "TIRO LARGO +30%");   /* (CQ3F) */
                    return (int)((int64_t)damage * 98 / 100) + (damage < 2);
                }
            }
            return (int)((int64_t)damage * 3 / 4) + (damage < 2);
        }
        if (cq_archer && cq3t_on()) {   /* (CQ3T) the archer's dagger: weak */
            static int nm; if (nm++ < 6) tt_dbg("[CQ3T] archer melee %d: x0.45\n", damage);
            return (int)((int64_t)damage * 45 / 100) + (damage < 2);
        }
        if (!cq_archer && !cq3_pike() && cq3t_on() && cq3t_archer_foe(victim)) {   /* (CQ3T) the sword cuts archers down */
            static int nk; if (nk++ < 6) tt_dbg("[CQ3T] sword on archer '%s': x1.0\n", coop_nm(victim));
            cq3f_say(4, "SWORD: ARCHER CUT DOWN +50%", "ESPADA: ARQUERO CAZADO +50%");   /* (CQ3F) */
            return damage;
        }
        if (cq3_pike()) {   /* (CQ3) the lunge's reach */
            float dx = MEMF(victim + 0xF0) - MEMF(attacker + 0xF0), dy = MEMF(victim + 0xF4) - MEMF(attacker + 0xF4);
            int far = dx * dx + dy * dy >= 2.5f * 2.5f;
            if (far && cq3t_on()) cq3f_say(5, "PIKE: STRUCK AT REACH", "PICA: GOLPE A DISTANCIA");   /* (CQ3F) */
            static int n; if (n++ < 8) tt_dbg("[CQ3] pike blow %d at %.1f u: x%s\n", damage, sqrtf(dx * dx + dy * dy), far ? "0.85" : "0.55");
            return (int)((int64_t)damage * (far ? 85 : 55) / 100) + (damage < 2);
        }
        if (!cq_archer) return (int)((int64_t)damage * 2 / 3) + (damage < 2);
    }
    return -1;
}
/* once a life: the class's health */
static void cqb_frame(uint32_t now)
{
    uint32_t a = coop_first_char; int32_t mx, hp, want, base; int pct;
    (void)now;
    if (!cqb_class_on() || vs_state != 0 || a < 0x10000u || !coop_va_ok(a, 0x500u)) return;
    if (!cq19_classes() && cq3t_on() && cq_archer && !cq_promoted && !coop_down[0]) {   /* (CQ3T) the quiver refills: an arrow every 3 s, up to 60 */
        static uint32_t tq; int have = (int)(MEM32(a + 0x304) & 0xFFFF);
        if (have >= 60) tq = now;
        else if (now - tq >= 3000u) { tq = now; sv_ammo(0, have + 1); }
    }
    if (coop_down[0] || a != cqb_life_e) { cqb_life_done = 0; cqb_life_e = a; if (coop_down[0]) return; }
    if (cqb_life_done || cq_promoted) { cqb_life_done = 1; return; }
    if (cq3_cls() >= 0) { cq_archer = cq3_cls() == 1; if (cq_archer) sv_ammo(0, 60); }   /* (CQ3) the body's class, each life */
    mx = (int32_t)MEM32(a + 0x300u); hp = (int32_t)MEM32(a + 0x2FCu);
    if (mx <= 0 || hp <= 0) return;
    base = (cqb_set_mx && mx == (int32_t)cqb_set_mx) ? 0 : mx;   /* (our own last value: keep the base we had) */
    { static int32_t b0; if (base) b0 = base; base = b0; }
    if (base <= 0) return;
    pct = cq_archer ? (cq19_classes()?100:85) : cq3_pike() ? 100 : 125;
    want = (int32_t)((int64_t)base * pct / 100); if (want < 1) want = 1;
    MEM32(a + 0x300u) = (uint32_t)want;
    hp = (int32_t)((int64_t)hp * want / mx); if (hp < 1) hp = 1; if (hp > want) hp = want;
    MEM32(a + 0x2FCu) = (uint32_t)hp;
    cqb_set_mx = (uint32_t)want; cqb_life_done = 1;
    if (!cq19u_on() && !cq19_classes() && cq3t_on()) cq3f_say(6, cq_archer ? "ARCHER: BOW, ARROWS REFILL" : cq3_pike() ? "PIKE: REACH, FELLS BOSSES" : "SWORD: SHIELD, +25% HEALTH",
        cq_archer ? "ARQUERO: ARCO, FLECHAS QUE VUELVEN" : cq3_pike() ? "PICA: ALCANCE, TUMBA JEFES" : "ESPADA: ESCUDO, +25% DE VIDA");   /* (CQ3F) */
    tt_dbg("[CQCLASS] P1 %s: health %d -> %d (base %d)\n", cq_archer ? "archer" : cq3_pike() ? "pike" : "soldier", mx, want, base);
}
static const char *cqb_class_line(void)
{
    if (!cqb_class_on()) return NULL;
    if (cq19_classes() && cq_spawn_class!=2) {
        if (!cq19_body(cq_spawn_class,NULL)) return cq_spawn_class==1?
            tt_mode_text("NO FREE ARCHERS","SIN ARQUEROS LIBRES"):tt_mode_text("NO FREE SOLDIERS","SIN SOLDADOS LIBRES");
        if (cq_spawn_class==1) return tt_mode_text("BOW +50% BEYOND 8 M / RUN +10%","ARCO +50% A MAS DE 8 M / CARRERA +10%");
        if (cq_spawn_class==3) return tt_mode_text("PIKE +40% VS BOSSES / LUNGE +25%","PICAS +40% A JEFES / EMBESTIDA +25%");
        return tt_mode_text("SWORD +25% HP / FRONT -30%","ESPADA +25% VIDA / DE FRENTE -30%");
    }
    if (cq_spawn_class == 2) return tt_mode_text("HERO: BLOWS x2.5", "HEROE: GOLPES x2,5");
    if (cq3t_on()) {   /* (CQ3T) */
        if (cq3_pike() && cq_spawn_class != 1) return tt_mode_text("PIKE: x1.5 ON BOSSES, HOLDS POINTS, NO SHIELD", "PICA: x1,5 A JEFES, AGUANTA PUNTOS, SIN ESCUDO");
        if (cq_spawn_class == 1 || cq_archer) return tt_mode_text("ARCHER: ARROWS REFILL, +30% FROM AFAR", "ARQUERO: FLECHAS QUE SE RECARGAN, +30% LEJOS");
        return tt_mode_text("SWORD: +25% HEALTH, SHIELD, HUNTS ARCHERS", "ESPADA: +25% VIDA, ESCUDO, CAZA ARQUEROS");
    }
    if (cq3_pike() && cq_spawn_class != 1) return tt_mode_text("PIKE: LONG LUNGES, STRONG AT REACH", "PICA: ESTOCADA LARGA, FUERTE A DISTANCIA");
    if (cq_spawn_class == 1) return tt_mode_text("ARCHER: 60 ARROWS, STRONG ARROWS, -15% HEALTH", "ARQUERO: 60 FLECHAS, FLECHA FUERTE, -15% VIDA");
    return tt_mode_text("SOLDIER: +25% HEALTH, HARDER BLOWS, TOUGHER", "SOLDADO: +25% VIDA, GOLPE FUERTE, MAS AGUANTE");
}
/* the bar: the boss P1 hit in the last 8 s, else the enemy AI hero within 45 u */
static void cqb_draw(uint32_t tmpl)
{
    extern int tt_split_on_now(void);
    uint32_t e = 0, now = coop_now(), p1 = coop_first_char; int foe;
    if (!cqb_on() || getenv("TT_VS_OLDBOSSBAR") || cq29_winner || vs_state != 0 || tt_split_on_now() || !coop_va_ok(tmpl, 0xDCu) || !cq_alive(p1)) return;
    if (cqb_last && now - cqb_last_t < 8000u && cq_alive(cqb_last)) e = cqb_last;
    else {
        foe = cq9k_foe();
        if (foe >= 0 && foe < 2 && cq13h_e[foe] && cq_alive(cq13h_e[foe])) {
            uint32_t c = cq13h_e[foe]; float dx = MEMF(c + 0xF0) - MEMF(p1 + 0xF0), dy = MEMF(c + 0xF4) - MEMF(p1 + 0xF4);
            if (dx * dx + dy * dy <= 45.0f * 45.0f || getenv("TT_VS_JF3FAR")) e = c;
        }
    }
    if (!getenv("TT_VS_OLDSVMARK2") && !cq19u_menu()) {
        if (!e && jf_cq_cur && cq_alive(jf_cq_cur) && cqb_boss(jf_cq_cur)) e=jf_cq_cur;
        if (e && coop_va_ok(e,0x530u)) { cq19_marked=e; sv19_mark(tmpl,e,1,150); }
    }
    if (!e || rev4a_hide(166, 150, 308, 40)) return;
    tt_bossbar_draw(tmpl, 150, cqb_name(e), (int32_t)MEM32(e + 0x2FCu), (int32_t)MEM32(e + 0x300u), 0xFF2020E0u);
}

/* (JF3, anim_jefes) Conquest's boss gets the Survival boss's own animation set and fight (versus_jefes.inc JF1/JF2): the enemy AI
 * hero or Lurtz P1 hit in the last 8 s, else the enemy AI hero within 45 u (the boss bar's); kept while alive and within 60 u.
 * Only that actor, only while he is the boss; then his native bank comes back.  TT_VS_OLDJF3=1: off in Conquest */
/* CQ19J. Keep a phase clock per opponent. Movement never jumps over a
 * blocked ray, an unwalkable tile or an edge. Damage uses the normal hook. */
static void cq19_escort(uint32_t b,uint32_t now)
{
    int slot,i,side=cq9k_foe();
    cq19_guard[0]=cq19_guard[1]=0; cq19_guard_until=now+20000u;
    for (slot=0;slot<2;++slot) {
        uint32_t best=0; float score=1e20f;
        for (i=0;i<coop_nchars;++i) {
            uint32_t e=coop_chars[i]; float d;
            if (e==b || e==cq19_guard[0] || !cq_soldier(e,side) || ia4_archer(e) ||
                coop_boss_kind(e) || coop_is_lurtz(e) || e==cq13h_e[side] || cq_party_actor(e)) continue;
            d=cq_distance2(e,b);
            if (strstr(coop_nm(e),"erserk")) d-=1000000.0f;
            if (d<score) {score=d;best=e;}
        }
        if (!best) break;
        cq19_guard[slot]=best; cq_engage(best,coop_first_char,now);
        tt_dbg("[CQBOSS] escort %d %08X %.32s berserker role 20 s\n",slot+1,best,coop_nm(best));
    }
    if (slot<2) tt_dbg("[CQBOSS] escort short %d/2 available\n",slot);
}
static void cq19_threat(uint32_t b,uint32_t now)
{
    static struct {uint32_t actor,epoch,due,start,order; float x,y,z,dx,dy,moved; int half,hit;} phase[2];
    int idx=coop_is_lurtz(b)?0:1,i;
    uint32_t p=coop_first_char,hp=MEM32(b+0x2FCu),mx=MEM32(b+0x300u),key=idx?cq13h_t[cq9k_foe()]:cq44_start;
    float d=sqrtf(cq_distance2(b,p));
    if (cq19_menu || coop_down[0] || !hp || !mx || hp>mx || !(d>=0)) return;
    if (phase[idx].actor!=b || phase[idx].epoch!=key) {
        memset(&phase[idx],0,sizeof phase[idx]); phase[idx].actor=b; phase[idx].epoch=key;
        phase[idx].due=now+2500u;
    }
    if (!phase[idx].half && hp<=mx/2u) {
        phase[idx].half=1; phase[idx].start=0; phase[idx].due=now+2000u;
        if (d<=6 && cq14n_clear_melee(b,p)) { cq19_stunned=now+900u; coop_hero_state(p,5u); }
        for (i=0;i<coop_nchars;++i) {
            uint32_t e=coop_chars[i],c;
            if (!cq_soldier(e,!cq9k_foe()) || cq_distance2(e,b)>36 || !cq14n_clear_melee(b,e)) continue;
            c=MEM32(e+0x494u);
            if (coop_va_ok(c,0x240u) && !(MEM32(c)&0x68000u)) tt_gcall(0x53B30u,c,0,NULL);
            coop_hero_state(e,5u);
        }
        tt_dbg("[CQBOSS] extra roar %08X radius 6 P1 %.1f stun %d\n",b,d,cq19_stunned==now+900u);
        cq19_escort(b,now);
    }
    if (now-phase[idx].order>=1500u && (int32_t)(cq19_guard_until-now)>0) {
        phase[idx].order=now;
        for (i=0;i<2;++i) if (cq_soldier(cq19_guard[i],cq9k_foe())) cq_engage(cq19_guard[i],p,now);
    }
    if (!phase[idx].start) {
        if ((int32_t)(now-phase[idx].due)<0 || d<1 || d>12 || !cq14n_clear_melee(b,p) || !jf_boss_can_swing(b)) return;
        phase[idx].x=MEMF(b+0xF0); phase[idx].y=MEMF(b+0xF4); phase[idx].z=MEMF(b+0xF8);
        phase[idx].dx=(MEMF(p+0xF0)-phase[idx].x)/d; phase[idx].dy=(MEMF(p+0xF4)-phase[idx].y)/d;
        phase[idx].start=now; phase[idx].moved=0; phase[idx].hit=0;
        cq19u_push(tt_mode_text("CHARGE! DODGE","CARGA! ESQUIVA"),800u,1,0xFF4040FFu,1);
        tt_dbg("[CQBOSS] charge %08X warn 800 ms length 10\n",b); return;
    }
    if (now-phase[idx].start<800u) return;
    {
        float step=(now-phase[idx].start-800u)*0.016f,q[3],from[3]; uint32_t a[3];
        if (step>10) step=10;
        if (step>phase[idx].moved+0.65f) step=phase[idx].moved+0.65f;
        sv26_xyz26(b,from);
        q[0]=phase[idx].x+phase[idx].dx*step; q[1]=phase[idx].y+phase[idx].dy*step; q[2]=phase[idx].z;
        if (cq29_d2(from,q)>9 || cq19_risk(q) || !sv26_ground26(q,2,4) || fabsf(from[2]-q[2])>1.5f ||
            vs_ray(from[0],from[1],from[2]+1,q[0],q[1],q[2]+1)<0.97f || now-phase[idx].start>2500u) {
            phase[idx].start=0; phase[idx].due=now+4000u;
            tt_dbg("[CQBOSS] charge stopped %.1f u\n",phase[idx].moved); return;
        }
        q[2]+=0.1f; memcpy(a,q,sizeof a); tt_gcall(0x865D0u,b,3,a);
        memcpy(XBOX_PTR(b+0x90),q,sizeof q); phase[idx].moved=step; phase[idx].z=q[2];
        if (!phase[idx].hit && cq_distance2(b,p)<9 && cq14n_clear_melee(b,p)) {
            int before=(int)MEM32(p+0x2FCu);
            phase[idx].hit=1; cqbr_hit(p,b,idx?150:180);
            if (before>(int)MEM32(p+0x2FCu)) tt_dbg("[CQBOSS] blow landed charge %08X damage %d\n",b,before-(int)MEM32(p+0x2FCu));
        }
        if (step>=10) { phase[idx].start=0; phase[idx].due=now+9000u; tt_dbg("[CQBOSS] charge done 10 u\n"); }
    }
}
static void jf_cq_frame(uint32_t now)
{
    uint32_t e = 0, p1 = coop_first_char; int foe;
    if (!cqb_on() || getenv("TT_VS_OLDJF3") || vs_state != 0 || cq29_winner || !cq_alive(p1)) { jf_cq_cur = 0; jf1_tick(now); return; }
    if (!getenv("TT_VS_OLDCQ19J")) {
        int i; uint32_t hero=cq_asc_hero?p1:coop_twin;
        uint32_t ref=coop_va_ok(hero,0x500u)?MEM32(hero+0x300u):0;
        if (ref<2000 || ref>50000) ref=2000;
        {   /* (CQBOSSHP3, jefes25) Lurtz at x1.5 the hero's health, was x4: jefes24's playtest, 8000 and some 6 minutes on him
             * ("demasiado larga"); at 3000 with the tenth-a-blow cap (CQBOCAP) and his openings it is 2 minutes or so. The time
             * from P1's first blow on him to his death goes to the log ([CQBOSSHP3]). TT_VS_OLDCQBOSSHP3=1: x4;
             * TT_VS_CQBOSSMUL=n: x n/10 (15 = x1.5) */
            static int mul = -1; uint32_t want;
            if (mul < 0) { const char *q = getenv("TT_VS_CQBOSSMUL"); mul = getenv("TT_VS_OLDCQBOSSHP3") ? 40 : q && atoi(q) >= 5 && atoi(q) <= 60 ? atoi(q) : 15; }
            want = ref * (uint32_t)mul / 10u;
        for (i=0;i<coop_nchars;++i) {
            uint32_t b=coop_chars[i],old;
            if (!cq_soldier(b,cq9k_foe()) || !coop_is_lurtz(b)) continue;
            jf_cq_lurtz=b; old=MEM32(b+0x300u);
            if (old && old<want) {
                MEM32(b+0x300u)=want; MEM32(b+0x2FCu)+=want-old;
                tt_dbg("[CQ19J] boss %08X hp %u hero %u (x%d/10, CQBOSSHP3)\n",b,want,ref,mul);
            }
        }
        }
        {   static uint32_t le, lt0, lhits; static int32_t lh;
            uint32_t b = jf_cq_lurtz;
            if (b && b == cqb_last && !lt0 && le != b) { le = b; lt0 = now; lhits = 0; lh = (int32_t)MEM32(b + 0x2FCu); tt_dbg("[CQBOSSHP3] t %u P1 on Lurtz %08X: health %d of %u\n", now, b, lh, MEM32(b + 0x300u)); }
            if (lt0 && le && coop_va_ok(le, 0x500u)) {
                int32_t h = (int32_t)MEM32(le + 0x2FCu);
                if (h < lh) { ++lhits; lh = h; }
                if (h <= 0 || !cq_alive(le)) { tt_dbg("[CQBOSSHP3] t %u Lurtz %08X down after %u s (%u blows took health)\n", now, le, (now - lt0) / 1000u, lhits); lt0 = 0; }
                else if (now - lt0 > 600000u) lt0 = 0;
            }
        }
    }
    if (jf_cq_cur && cq_alive(jf_cq_cur) && cqb_boss(jf_cq_cur)) {
        float dx = MEMF(jf_cq_cur + 0xF0) - MEMF(p1 + 0xF0), dy = MEMF(jf_cq_cur + 0xF4) - MEMF(p1 + 0xF4);
        if (dx * dx + dy * dy <= 60.0f * 60.0f || getenv("TT_VS_JF3FAR")) e = jf_cq_cur;   /* (TT_VS_JF3FAR: testing, any distance) */
    }
    if (!e && cqb_last && now - cqb_last_t < 8000u && cq_alive(cqb_last) && cqb_boss(cqb_last)) e = cqb_last;
    if (!e && jf_cq_lurtz && cq_alive(jf_cq_lurtz) && cqb_boss(jf_cq_lurtz)) {   /* Lurtz fighting within 30 u of P1 */
        float dx = MEMF(jf_cq_lurtz + 0xF0) - MEMF(p1 + 0xF0), dy = MEMF(jf_cq_lurtz + 0xF4) - MEMF(p1 + 0xF4);
        if (dx * dx + dy * dy <= 30.0f * 30.0f || getenv("TT_VS_JF3FAR")) e = jf_cq_lurtz;
    }
    if (!e) {
        foe = cq9k_foe();
        if (foe >= 0 && foe < 2 && cq13h_e[foe] && cq_alive(cq13h_e[foe])) {
            uint32_t c = cq13h_e[foe]; float dx = MEMF(c + 0xF0) - MEMF(p1 + 0xF0), dy = MEMF(c + 0xF4) - MEMF(p1 + 0xF4);
            if (dx * dx + dy * dy <= 45.0f * 45.0f || getenv("TT_VS_JF3FAR")) e = c;
        }
    }
    if (e != jf_cq_cur && jf1_log()) tt_dbg("[JF3] Conquest boss %08X (%s) -> %08X (%s)\n", jf_cq_cur, jf_cq_cur ? coop_nm(jf_cq_cur) : "-", e, e ? coop_nm(e) : "-");
    jf_cq_cur = e;
    jf1_tick(now);
    if (e) jf_boss_frame(e, now);
    if (e && !getenv("TT_VS_OLDCQ19J")) cq19_threat(e,now);
    cqbr_frame(now, e);   /* (CQBREACH) the blows that go through */
}

/* (CQDBG, 2026-12-20) test lines on the screen for a recorded playtest: what the code believes (P1, the boss and his
 * logical distance, the blows that counted, where each side's men are), so the video shows it next to what is drawn.
 * Off unless TT_VS_CQDEBUG=1; the same lines go to the log as [CQDBG] once a second, to match the video's time. */
static int cqdbg_on(void) { static int v = -1; if (v < 0) v = getenv("TT_VS_CQDEBUG") && atoi(getenv("TT_VS_CQDEBUG")) > 0; return v && cq43_solo(); }
static int cqdbg_dn, cqdbg_dd, cqdbg_rn, cqdbg_rd, cqdbg_bn, cqdbg_bd, cqdbg_br; static uint32_t cqdbg_epoch;
static void cqdbg_match(void)
{
    if (cqdbg_epoch == cq44_start) return;
    cqdbg_epoch = cq44_start; cqdbg_dn = cqdbg_dd = cqdbg_rn = cqdbg_rd = cqdbg_bn = cqdbg_bd = cqdbg_br = 0;
}
/* from cq_class_damage: every Conquest blow that landed (in: as the game dealt it, out: after Conquest's rules) */
static void cqdbg_hit(uint32_t victim, uint32_t source, int in, int out)
{
    uint32_t a = source, p1 = coop_first_char;
    (void)in;
    if (!cqdbg_on() || !p1) return;
    cqdbg_match();
    if (a != p1 && !cq_party_actor(a) && !cq_soldier(a, 0) && !cq_soldier(a, 1) && coop_va_ok(a, 0x120u)) a = MEM32(a + 0x11Cu);   /* (an arrow: its archer) */
    if (a == p1 && victim != p1) {
        ++cqdbg_dn; cqdbg_dd += out;
        if (cqb_boss(victim)) { ++cqdbg_bn; cqdbg_bd += out; }
    } else if (victim == p1) {
        ++cqdbg_rn; cqdbg_rd += out;
        if (cqb_boss(a)) ++cqdbg_br;
    }
}
static void cqdbg_side(int sd, char *t, size_t n)   /* "H15 A3 B2 C1 b4 x5": alive, at each point, at the base, elsewhere */
{
    int np = cq45_npoints(), at[CQ_MAXPTS + 2] = { 0 }, alive = 0, k, j, w;
    for (k = 0; k < coop_nchars; ++k) {
        uint32_t e = coop_chars[k]; float p[3]; int where;
        if (!cq_soldier(e, sd)) continue;
        sv26_xyz26(e, p); ++alive; where = np + 1;
        for (j = 0; j < np && j < CQ_MAXPTS; ++j) if (cq29_d2(p, cq29_points[j].p) < (cq29_radius + 6.0f) * (cq29_radius + 6.0f)) { where = j; break; }
        if (where > np && cq29_d2(p, cq29_bases[sd ? 0 : 1]) < 1600.0f) where = np;
        at[where]++;
    }
    w = snprintf(t, n, "%c%d", sd ? 'H' : 'V', alive);
    for (j = 0; j < np && j < CQ_MAXPTS && w > 0 && (size_t)w < n; ++j)
        w += snprintf(t + w, n - (size_t)w, " %c%d%s", 'A' + j, at[j], cq29_points[j].owner == (sd ? 1 : -1) ? "*" : "");
    if (w > 0 && (size_t)w < n) snprintf(t + w, n - (size_t)w, " b%d x%d", at[np], at[np + 1]);
}
/* (CQLAYOUT) the same counts in two short lines for the screen's corner: "H15 b4 x5" and "A3*B2C1D0E0" */
static void cqdbg_side2(int sd, char *top, char *bot, size_t n)
{
    int np = cq45_npoints(), at[CQ_MAXPTS + 2] = { 0 }, alive = 0, k, j, w = 0;
    for (k = 0; k < coop_nchars; ++k) {
        uint32_t e = coop_chars[k]; float p[3]; int where;
        if (!cq_soldier(e, sd)) continue;
        sv26_xyz26(e, p); ++alive; where = np + 1;
        for (j = 0; j < np && j < CQ_MAXPTS; ++j) if (cq29_d2(p, cq29_points[j].p) < (cq29_radius + 6.0f) * (cq29_radius + 6.0f)) { where = j; break; }
        if (where > np && cq29_d2(p, cq29_bases[sd ? 0 : 1]) < 1600.0f) where = np;
        at[where]++;
    }
    snprintf(top, n, "%c%d b%d x%d", sd ? 'H' : 'V', alive, at[np], at[np + 1]);
    bot[0] = 0;
    for (j = 0; j < np && j < CQ_MAXPTS && w >= 0 && (size_t)w < n; ++j)
        w += snprintf(bot + w, n - (size_t)w, "%c%d%s", 'A' + j, at[j], cq29_points[j].owner == (sd ? 1 : -1) ? "*" : "");
}
static void cqdbg_draw(uint32_t tmpl)
{
    extern uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
    static uint32_t el[11], t_build, t_log; static char ln[6][48], sl[11][20];
    static int lay = -1;
    uint32_t now = coop_now(), p1 = coop_first_char, b = 0; int i, foe;
    if (!cqdbg_on() || vs_state != 0 || !coop_va_ok(tmpl, 0xDCu) || !coop_va_ok(p1, 0x500u)) return;
    cqdbg_match();
    if (!t_build || now - t_build >= 250u) {
        t_build = now | 1u;
        snprintf(ln[0], sizeof ln[0], "T%u VIDA %d P1 %.0f,%.0f,%.0f", (now - cq44_start) / 1000u, (int32_t)MEM32(p1 + 0x2FCu),
                 MEMF(p1 + 0xF0u), MEMF(p1 + 0xF4u), MEMF(p1 + 0xF8u));
        if (jf_cq_cur && cq_alive(jf_cq_cur)) b = jf_cq_cur;
        else if (cqb_last && now - cqb_last_t < 8000u && cq_alive(cqb_last)) b = cqb_last;
        else { foe = cq9k_foe(); if (foe >= 0 && foe < 2 && cq13h_e[foe] && cq_alive(cq13h_e[foe])) b = cq13h_e[foe]; }
        if (b && coop_va_ok(b, 0x500u)) {
            float dx = MEMF(b + 0xF0u) - MEMF(p1 + 0xF0u), dy = MEMF(b + 0xF4u) - MEMF(p1 + 0xF4u), dz = MEMF(b + 0xF8u) - MEMF(p1 + 0xF8u);
            snprintf(ln[1], sizeof ln[1], "JEFE %.6s %d/%d %.1fu z%+.1f E%u", cqb_name(b), (int32_t)MEM32(b + 0x2FCu), (int32_t)MEM32(b + 0x300u),
                     sqrtf(dx * dx + dy * dy), dz, MEM32(b + 0x3E0u));
        } else snprintf(ln[1], sizeof ln[1], "JEFE -");
        snprintf(ln[2], sizeof ln[2], "DAS %d=%d  AL JEFE %d=%d", cqdbg_dn, cqdbg_dd, cqdbg_bn, cqdbg_bd);
        snprintf(ln[3], sizeof ln[3], "RECIBES %d=%d  DEL JEFE %d", cqdbg_rn, cqdbg_rd, cqdbg_br);
        cqdbg_side(1, ln[4], sizeof ln[4]);
        cqdbg_side(0, ln[5], sizeof ln[5]);
        /* (CQLAYOUT) the screen's short lines (14 letters at most: the corner is ~148 HUD units wide, ~10 a letter) */
        snprintf(sl[0], sizeof sl[0], "T%u V%d", (now - cq44_start) / 1000u, (int32_t)MEM32(p1 + 0x2FCu));
        snprintf(sl[1], sizeof sl[1], "P %.0f,%.0f", MEMF(p1 + 0xF0u), MEMF(p1 + 0xF4u));
        if (b && coop_va_ok(b, 0x500u)) {
            float dx = MEMF(b + 0xF0u) - MEMF(p1 + 0xF0u), dy = MEMF(b + 0xF4u) - MEMF(p1 + 0xF4u), dz = MEMF(b + 0xF8u) - MEMF(p1 + 0xF8u);
            snprintf(sl[2], sizeof sl[2], "%.5s %d/%d", cqb_name(b), (int32_t)MEM32(b + 0x2FCu), (int32_t)MEM32(b + 0x300u));
            snprintf(sl[3], sizeof sl[3], "%.1fu z%+.0f E%u", sqrtf(dx * dx + dy * dy), dz, MEM32(b + 0x3E0u) % 1000u);
        } else { snprintf(sl[2], sizeof sl[2], "JEFE -"); sl[3][0] = 0; }
        snprintf(sl[4], sizeof sl[4], "DAS %d=%d", cqdbg_dn, cqdbg_dd);
        snprintf(sl[5], sizeof sl[5], "JEFE %d=%d", cqdbg_bn, cqdbg_bd);
        snprintf(sl[6], sizeof sl[6], "REC %d=%d J%d", cqdbg_rn, cqdbg_rd, cqdbg_br);
        cqdbg_side2(1, sl[7], sl[8], sizeof sl[7]);
        cqdbg_side2(0, sl[9], sl[10], sizeof sl[9]);
    }
    if (lay < 0) lay = !getenv("TT_VS_OLDCQLAYOUT");
    if (!lay) {
        for (i = 0; i < 6; ++i) {
            if (!el[i]) el[i] = xbox_ContiguousAlloc(0xDCu, 16u);
            if (el[i] && ln[i][0]) cq_hud_text(el[i], tmpl, 6, 150 + 24 * i, 470, 32, 0xFF40FFFFu, ln[i]);
        }
    } else {
        /* (CQLAYOUT, 2026-12-20) the playtest's lines out of the way: bottom right, where solo Conquest draws nothing (the
         * health sword is top left, the score top middle, the arrows' gauge bottom left; the points' edge markers keep x <= 440
         * under y 284), each line right-aligned in a box its own width, 15 apart; was mid-left, 470 wide, over the fight */
        for (i = 0; i < 11; ++i) {
            int w = (int)strlen(sl[i]) * 10 + 8;
            if (w > 150) w = 150;
            if (!el[i]) el[i] = xbox_ContiguousAlloc(0xDCu, 16u);
            if (el[i] && sl[i][0]) cq_hud_text(el[i], tmpl, 634 - w, 294 + 15 * i, w, 32, 0xFF40FFFFu, sl[i]);
        }
    }
    if (!t_log || now - t_log >= 1000u) {
        t_log = now | 1u;
        tt_dbg("[CQDBG] %s | %s | %s | %s | %s | %s\n", ln[0], ln[1], ln[2], ln[3], ln[4], ln[5]);
    }
}

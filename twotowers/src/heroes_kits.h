/* (2.0.7) The guests' own fighting kits, campaign only.
 *
 * What each slot of the heroes' combat machine is (read off the three heroes' plans, the same in all):
 *   light chain  55 -> 57 -> 59, their recoveries 56, 58, 60;  heavy chain 45 -> 47, the recovery of 45 is 46;
 *   opened only by a bought combo: 193 the light finisher, 191 the heavy finisher, 35 the charge,
 *   54 the leap onto a fallen foe, 48 the blow while getting up.
 * 55 and 56 had been taken for the parry (which is 155), so every guest opened every light chain with Aragorn's cut,
 * and 46, 58 and 60 were given a whole blow each: a second swing that hit nothing after the first.
 *
 * Each blow here was looked at and measured (its weapon hand's speed, reach, feet): {motion, start, hit, end} in his own
 * set's milliseconds. H: he has no fit motion of his own for it, the hero's fitted to him. The recoveries are the rest
 * of the same motion. TT_NOKIT: without them */
#ifndef HEROES_KITS_H
#define HEROES_KITS_H
typedef struct { short src; unsigned short from, hit, to; } KitBlow;
enum { KIT_NONE, KIT_OWN, KIT_HERO, KIT_REST };
static const unsigned char s_kit_slot[10] = { 55, 57, 59, 193, 45, 47, 191, 35, 54, 48 };
#define H { -1, 0, 0, 0 }
static const struct { const char *name; KitBlow b[10]; } s_kits[] = {
    /*  light 1, 2, 3 | light finisher | heavy 1, 2 | heavy finisher | charge | leap | rising */
    { "boromir",      { {43,420,584,854}, {43,900,1112,1320}, H, {41,210,536,960}, {41,300,536,806}, {43,1020,1112,1500}, {43,350,584,1400}, H, H, H } },
    { "eomer",        { {41,330,536,886}, {43,480,584,854}, {43,900,1112,1320}, {43,380,584,1400}, {43,360,584,1140}, {41,90,536,960}, H, H, H, H } },
    { "rohanwarrior", { {43,900,1112,1222}, {41,240,536,740}, H, H, {43,360,584,900}, H, {41,100,536,1200}, H, H, H } },
    { "rohanarcher",  { H, H, H, H, H, H, H, H, H, H } },
    { "elrond",       { {66,20,200,420}, {66,420,600,1060}, H, {66,0,200,1133}, {66,330,600,1000}, H, H, H, H, H } },
    { "elvenwarrior", { {66,420,600,1040}, {66,20,200,420}, H, H, H, {66,330,600,1133}, {66,0,200,1133}, H, H, H } },
    { "elfarcher",    { H, H, H, H, H, H, H, H, H, H } },
    { "frodo",        { {41,460,664,1014}, {41,1040,1240,1390}, {43,290,376,660}, {41,430,664,1560}, {43,100,376,800}, H, H, H, H, H } },
    { "lurtz",        { {45,120,360,566}, {41,0,248,480}, {41,480,712,800}, {43,120,504,1200}, {69,150,392,720}, H, {41,0,248,800}, H, H, H } },
    { "sauron",       { {43,120,424,574}, {41,380,640,880}, {41,900,1208,1560}, {43,150,424,1433}, {41,200,680,1340}, {43,60,424,1380}, {41,0,680,1666}, H, {41,200,680,1500}, H } },
    { "uruk",         { {41,40,216,446}, {41,440,616,900}, {41,900,1048,1320}, {41,900,1160,2000}, {69,340,552,933}, {43,270,600,1240}, {41,90,216,2000}, H, H, {30,80,536,866} } },
    { "saruman",      { {62,340,600,870}, {64,400,584,720}, {66,1560,1768,2100}, {64,120,584,760}, {48,1450,1736,2120}, {62,310,600,1160}, {62,0,600,2000}, H, {62,200,600,1500}, H } },
    { "urukcap",      { {172,380,560,800}, {41,50,376,646}, {41,640,856,1150}, {41,290,376,1250}, {43,430,680,1250}, {172,60,184,1220}, {172,0,560,1333}, H, H, H } },
    { "urukhai",      { {41,240,408,760}, {41,760,936,1046}, {172,470,560,800}, {172,90,184,1000}, {43,430,648,1050}, H, {41,240,408,1400}, H, H, H } },
    { "scout",        { {41,320,552,822}, {43,180,408,640}, {172,380,560,800}, {41,150,552,1166}, {43,100,408,1120}, {172,0,184,1220}, {43,0,408,1166}, H, H, H } },
    { "urukarcher",   { H, H, H, H, {43,700,952,1300}, H, H, H, H, H } },
    { "nazgul",       { {41,480,728,980}, {43,560,792,1400}, {45,1150,1256,1560}, {43,290,792,1400}, {45,960,1256,1900}, {43,220,792,1620}, {41,120,808,1666}, H, H, H } },
    { "orc",          { {41,300,472,902}, {43,450,536,1046}, {45,210,392,640}, {43,20,536,1100}, {40,460,696,1160}, {43,420,536,1160}, {40,460,696,1700}, {166,120,424,900}, H, H } },
    { "orcmelee",     { {41,240,408,520}, {43,180,360,840}, {45,910,1000,1240}, {41,60,152,900}, {43,100,360,800}, H, {45,700,1000,1700}, {166,120,424,900}, {166,0,424,1033}, H } },
    { "goblin",       { {41,140,312,702}, {43,90,184,360}, {43,380,520,760}, {166,420,680,1100}, {41,80,312,460}, {166,350,680,1140}, {166,0,680,1200}, {166,200,680,1000}, {166,440,680,1200}, H } },
    { "goblinshield", { {41,140,312,502}, {43,330,536,646}, {45,240,472,760}, {43,200,536,1200}, {43,300,536,680}, {166,350,680,1140}, {166,0,680,1200}, {166,200,680,1000}, {166,440,680,1200}, H } },
    { "orcarcher",    { {43,220,392,620}, H, H, {43,60,392,1100}, H, {43,160,392,900}, H, H, H, H } },
    { "bomber",       { H, H, H, H, H, H, H, H, H, H } },
    { "gandalf",      { {41,180,392,533}, {43,60,344,533}, {55,180,456,666}, {35,330,848,1400}, {55,160,456,566}, {57,70,520,1040}, {36,1000,1432,2100}, H, {36,1100,1432,2100}, H } },
    { "gandalfwhite", { {55,240,456,566}, {41,180,392,533}, {57,120,520,800}, {36,1020,1432,1900}, {57,240,520,760}, {43,0,344,533}, {35,200,848,1800}, H, {35,400,848,1600}, H } },
    /* (the trolls: their slams have their own rules, heroes_troll*.h; the Ent: all his the hero's, his rtcls) */
};
#undef H
/* what slot s is for guest g, and the piece of motion it plays */
static int kit_blow(int g, unsigned s, KitBlow *o)
{
    unsigned i, k, rest = s == 56 ? 55 : s == 58 ? 57 : s == 60 ? 59 : s == 46 ? 45 : 0;
    if (g < 0 || !extras2_on() || getenv("TT_NOKIT")) return KIT_NONE;
    for (i = 0; i < sizeof s_kits / sizeof s_kits[0]; i++) {
        if (strcmp(s_kits[i].name, s_pools[g].name)) continue;
        for (k = 0; k < 10; k++) if (s_kit_slot[k] == (rest ? rest : s)) {
            *o = s_kits[i].b[k];
            return o->src < 0 ? KIT_HERO : rest ? KIT_REST : KIT_OWN;
        }
    }
    return KIT_NONE;
}
#endif

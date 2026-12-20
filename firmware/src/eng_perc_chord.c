/* DR0GO-OS v2.3.6: Clean Monophonic CLAP & HIHAT (+8dB) + Rich 4-Voice CHORD (Min6, Min9, Maj9, Add9) */
typedef struct { uint32_t rng, age; int32_t env, bp1, bp2; } clap_part_t;
static void clap_note_on(track_t *t, voice_t *v) {
    clap_part_t *p = (clap_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    (void)v; p->age = 0; p->env = 32767; p->bp1 = 0; p->bp2 = 0;
}
static void clap_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    clap_part_t *p = (clap_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t i, gap = 220u + (uint32_t)t->p[P_E1] * 5u;
    int32_t nb = 3 + (t->p[P_E0] >> 4);
    int32_t pitch_sh = clamp((m->pitch16 + t->p[P_E7] * 12) - (60 << 4), -384, 384);
    int32_t bpf = clamp(3200 + t->p[P_E2] * 160 + pitch_sh * 14, 1500, 28000);
    int32_t dsh = 5 + ((127 - t->p[P_E3]) >> 4);
    int32_t snap = t->p[P_E4] * 258, drv = 6144 + t->p[P_E5] * 220, cr = t->p[P_E6] >> 4;
    if (!p->rng) p->rng = 0xC1A98089u;
    for (i = 0; i < n; i++) {
        uint32_t age = p->age++; int32_t e = p->env; e -= (e >> dsh) + 1;
        if (e <= 0 && age > (uint32_t)nb * gap + 500u) { e = 0; v->active = 0; }
        p->env = e > 0 ? e : 0; p->rng = p->rng * 1664525u + 1013904223u;
        int32_t nz = (int32_t)(p->rng >> 16) - 32768;
        p->bp1 += ((nz - p->bp1) * bpf) >> 16; p->bp2 += ((p->bp1 - p->bp2) * (bpf >> 2)) >> 16;
        int32_t b = (age < (uint32_t)nb * gap) ? clamp(32767 - (int32_t)((age % gap) * 52u), 0, 32767) : 0;
        int32_t s = mulq15(p->bp1 - p->bp2, clamp(mulq15(snap, b) + (p->env >> 1), 0, 32767));
        if (cr > 0) s = (s >> (cr + 4)) << (cr + 4);
        out[i] = softclip(((s * drv) >> 12) * 14500 >> 12);
    }
}
static const preset_t CLAP_PRESETS[] = {
    {"808 CLAP",{35,55,62,62,120,85,0,-4},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"909 CLAP",{50,42,88,54,127,100,0,4},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"LINN DRY",{18,28,108,36,127,92,20,8},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CROWD 8X",{127,95,58,88,105,105,0,-6},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"IND SLAP",{85,72,112,64,127,127,40,10},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"HC-2 BOX",{42,32,74,48,124,95,25,2},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"TIGHT 707",{20,24,102,32,126,82,0,6},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"DUB HALL",{60,92,46,96,108,88,0,-10},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"RAVE 1991",{78,64,84,72,125,112,15,3},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CRUSH 8B",{48,52,90,56,122,120,85,7},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"SNAP SHOT",{12,18,122,28,127,98,0,14},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"GABBER CL",{95,50,104,58,127,127,50,9},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"DARK ROOM",{68,80,40,84,114,96,10,-12},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"WIDE CLAP",{115,110,68,94,106,90,0,-2},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"ACID SLAP",{62,68,94,66,120,108,15,5},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CIGNALE C",{100,82,98,74,127,125,30,1},{0,92,127,24},0,1,FX(35,0,18,24),PAT(12)},
};
static const engine_t ENG_CLAP = {.name="CLAP",.page_title={"CLAP","ENV"},
    .edit={{"SLAP",F_PCT,0,127,50,0,0},{"SPRD",F_PCT,0,127,55,0,0},{"TONE",F_PCT,0,127,80,0,0},{"TAIL",F_PCT,0,127,60,0,0},
           {"SNAP",F_PCT,0,127,122,0,0},{"DRIV",F_PCT,0,127,95,0,0},{"CRSH",F_PCT,0,127,0,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=CLAP_PRESETS,.npresets=NELEM(CLAP_PRESETS),.note_on=clap_note_on,.render=clap_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=0,.mem=sizeof(clap_part_t)};

typedef struct { uint32_t ph[6], rng; int32_t env, hp; } hh_part_t;
static void hh_note_on(track_t *t, voice_t *v) {
    hh_part_t *h = (hh_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    (void)v; h->env = 32767; h->hp = 0;
}
static void hh_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    hh_part_t *h = (hh_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t i, k;
    int32_t met = t->p[P_E0]*258, nz = t->p[P_E1]*258, dsh = 4+((127-t->p[P_E2])>>4);
    int32_t hpf = 11000+t->p[P_E3]*380, sh = 12+(t->p[P_E4]>>2), drv = 6144+t->p[P_E5]*200;
    uint32_t bi = pitch_inc(clamp(((m->pitch16 + t->p[P_E7]*12) << 4), 36 << 8, 108 << 8));
    static const uint32_t RAT[6] = {100u, 148u, 179u, 223u, 271u, 337u};
    if (!h->rng) h->rng = 0x90980877u;
    for (i = 0; i < n; i++) {
        int32_t e = h->env; e -= (e >> dsh) + 2; if (e <= 0) { e = 0; v->active = 0; } h->env = e;
        int32_t sq = 0;
        for (k = 0; k < 6u; k++) { h->ph[k] += (bi*RAT[k])/64u; sq += (h->ph[k]&0x80000000u)?5400:-5400; }
        h->rng = h->rng*1664525u + 1013904223u;
        int32_t raw = mulq15(sq, met) + mulq15((int32_t)(h->rng>>16)-32768, nz);
        h->hp += ((raw - h->hp)*hpf)>>16;
        int32_t mod = (int32_t)(((h->ph[5]>>24)*(uint32_t)sh)>>1);
        out[i] = softclip(((mulq15(raw - h->hp, clamp(e-mod,0,32767))*drv)>>12)*15000>>12);
    }
}
static const preset_t HIHAT_PRESETS[] = {
    {"909 CH",{108,88,26,96,22,92,0,0},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 OH",{112,92,88,94,38,96,0,0},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 TIGHT",{104,84,18,104,15,94,0,3},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 CRISP",{114,96,32,112,28,98,0,5},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 DARK",{98,82,36,68,24,102,0,-6},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 SHIM",{118,94,64,98,68,96,0,2},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 RIDE",{122,86,98,102,52,104,0,4},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 ACID",{102,98,22,116,18,100,0,7},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"808 SILVER",{127,32,24,110,16,88,0,4},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"606 SIZZ",{122,68,74,114,58,96,0,6},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"707 TINNY",{114,72,28,108,22,90,0,7},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"RAVE 909",{118,98,78,96,48,112,0,1},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"MICRO 909",{100,90,14,120,12,94,0,9},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"HARDTEK 9",{116,102,30,104,44,120,0,4},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"DUB 909",{96,94,68,72,32,88,0,-4},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"CIGNALE 9",{124,108,52,98,72,126,0,2},{0,95,127,16},0,1,FX(30,0,12,18),PAT(12)},
};
static const engine_t ENG_HIHAT = {.name="HIHAT",.page_title={"HIHAT","ENV"},
    .edit={{"METAL",F_PCT,0,127,112,0,0},{"NOISE",F_PCT,0,127,90,0,0},{"DECY",F_PCT,0,127,30,0,0},{"TONE",F_PCT,0,127,98,0,0},
           {"SHIM",F_PCT,0,127,30,0,0},{"DRIV",F_PCT,0,127,96,0,0},{"OPEN",F_PCT,0,127,50,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=HIHAT_PRESETS,.npresets=NELEM(HIHAT_PRESETS),.note_on=hh_note_on,.render=hh_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=0,.mem=sizeof(hh_part_t)};

typedef struct { uint32_t ph[NVOICE][4]; int32_t lp[NVOICE]; } chord_part_t;
static void chord_note_on(track_t *t, voice_t *v) {
    chord_part_t *p = (chord_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    p->ph[vi][0]=0; p->ph[vi][1]=0x33333333u; p->ph[vi][2]=0x77777777u; p->ph[vi][3]=0xBBBBBBBBu;
}
static void chord_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    chord_part_t *p = (chord_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    static const int8_t CH[12][4] = {
        {0, 3, 7, 10},  /* 0: Min7 (Dub Techno) */
        {0, 3, 7, 9},   /* 1: Min6 (Detroit / Maurizio) */
        {0, 3, 7, 14},  /* 2: Min9 */
        {0, 4, 7, 14},  /* 3: Maj9 */
        {0, 2, 7, 12},  /* 4: Add9 */
        {0, 4, 7, 11},  /* 5: Maj7 */
        {0, 5, 7, 12},  /* 6: Sus4 */
        {0, 7, 12, 19}, /* 7: 5ths Drone */
        {0, 3, 6, 10},  /* 8: Half-Dim */
        {-12, 0, 7, 12},/* 9: Sub Power */
        {0, 12, 15, 19},/* 10: Wide Min */
        {0, 4, 7, 12}   /* 11: Rave Triad */
    };
    uint32_t ci = ((uint32_t)t->p[P_E0] * 12u) >> 7;
    if (ci >= 12u) ci = 11u;
    int32_t det=4 + t->p[P_E1]*4, shp=t->p[P_E2]*258, sub=t->p[P_E3]*220, flt=3200+t->p[P_E4]*450, drv=5120+t->p[P_E5]*160;
    int32_t bp = clamp(((m->pitch16 + t->p[P_E7]*8) << 4), 24 << 8, 96 << 8);
    uint32_t i0=pitch_inc(bp+(CH[ci][0]<<8)), i1=pitch_inc(bp+(CH[ci][1]<<8)+det), i2=pitch_inc(bp+(CH[ci][2]<<8)-det), i3=pitch_inc(bp+(CH[ci][3]<<8)+(det>>1));
    for (i = 0; i < n; i++) {
        int32_t v0=osc_saw(p->ph[vi][0],i0), v1=osc_saw(p->ph[vi][1],i1), v2=osc_saw(p->ph[vi][2],i2), v3=osc_saw(p->ph[vi][3],i3);
        int32_t mx = (v0 + v1 + v2 + v3) >> 1;
        int32_t s_mx = (osc_sine(p->ph[vi][0]) + osc_sine(p->ph[vi][1]) + osc_sine(p->ph[vi][2]) + osc_sine(p->ph[vi][3])) >> 1;
        mx = mulq15(s_mx, 32767 - shpe) + mulq15(mx, shpe) + mulq15(osc_sine(p->ph[vi][0] >> 1), sub);
        p->lp[vi] += ((mx - p->lp[vi])*flt)>>16;
        out[i] = softclip(((p->lp[vi]*drv)>>12)*10500>>12);
        p->ph[vi][0]+=i0; p->ph[vi][1]+=i1; p->ph[vi][2]+=i2; p->ph[vi][3]+=i3;
    }
}
static const preset_t CHORD_PRESETS[] = {
    {"DUB MIN7",{0,42,95,55,68,85,64,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"DET MIN6",{12,45,98,60,64,90,64,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"DEEP MIN9",{24,48,92,58,72,86,90,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"CINEMA MAJ9",{34,44,75,45,80,76,100,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"OPEN ADD9",{46,40,82,50,84,80,95,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"WARM MAJ7",{56,38,70,45,74,72,90,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"SUS4 DET",{66,54,96,55,78,92,80,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"5TH DRONE",{78,34,88,95,58,96,127,-12},{35,95,127,95},0,1,FX(40,20,42,48),PAT(12)},
    {"NOIR DIM",{88,58,105,65,62,102,110,-5},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"SUB POWER",{98,36,100,115,54,114,127,-12},{35,95,127,95},0,1,FX(40,20,42,48),PAT(12)},
    {"WIDE MIN",{108,52,110,60,82,98,85,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"RAVE STAB",{118,50,127,70,104,118,50,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"MAURIZIO 6",{14,48,104,65,58,96,70,0},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"CLOUD 9TH",{26,46,68,40,86,74,115,12},{0,65,95,55},0,1,FX(40,20,42,48),PAT(12)},
    {"IND DRONE",{80,76,127,105,66,126,127,-12},{35,95,127,95},0,1,FX(40,20,42,48),PAT(12)},
    {"CIGNALE C",{14,68,125,100,72,124,127,-12},{35,95,127,95},0,1,FX(40,20,42,48),PAT(12)},
};
static const engine_t ENG_CHORD = {.name="CHORD",.page_title={"CHORD","ENV"},
    .edit={{"CHRD",F_PCT,0,127,0,0,0},{"DETN",F_PCT,0,127,45,0,0},{"SHPE",F_PCT,0,127,95,0,0},{"SUB",F_PCT,0,127,55,0,0},
           {"FILT",F_PCT,0,127,72,0,0},{"DRIV",F_PCT,0,127,90,0,0},{"DRNE",F_PCT,0,127,95,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=CHORD_PRESETS,.npresets=NELEM(CHORD_PRESETS),.note_on=chord_note_on,.render=chord_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=1,.mem=sizeof(chord_part_t)};

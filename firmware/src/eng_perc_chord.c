/* DR0GO-OS v2.3.0: CLAP, HIHAT & CHORD Engines */
typedef struct { uint32_t rng, age[NVOICE]; int32_t env[NVOICE], bp1[NVOICE], bp2[NVOICE]; } clap_part_t;
static void clap_note_on(track_t *t, voice_t *v) {
    clap_part_t *p = (clap_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE; p->age[vi] = 0; p->env[vi] = 32767;
}
static void clap_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    clap_part_t *p = (clap_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i, gap = 260u + (uint32_t)t->p[P_E1]*4u;
    int32_t nb = 3 + (t->p[P_E0]>>4), bpf = 4000 + t->p[P_E2]*140, dsh = 5 + ((127-t->p[P_E3])>>4);
    int32_t snap = t->p[P_E4]*258, drv = 4096 + t->p[P_E5]*180, cr = t->p[P_E6]>>4;
    if (!p->rng) p->rng = 0xC1A98089u; (void)m;
    for (i = 0; i < n; i++) {
        uint32_t age = p->age[vi]++; int32_t e = p->env[vi]; e -= (e >> dsh) + 1;
        if (e <= 0 && age > (uint32_t)nb*gap + 600u) { e = 0; v->active = 0; }
        p->env[vi] = e > 0 ? e : 0; p->rng = p->rng*1664525u + 1013904223u;
        int32_t nz = (int32_t)(p->rng>>16) - 32768;
        p->bp1[vi] += ((nz - p->bp1[vi])*bpf)>>16; p->bp2[vi] += ((p->bp1[vi] - p->bp2[vi])*(bpf>>2))>>16;
        int32_t b = (age < (uint32_t)nb*gap) ? clamp(32767 - (int32_t)((age%gap)*48u), 0, 32767) : 0;
        int32_t s = mulq15(p->bp1[vi] - p->bp2[vi], clamp(mulq15(snap, b) + (p->env[vi]>>1), 0, 32767));
        if (cr > 0) s = (s >> (cr+4)) << (cr+4);
        out[i] = softclip(((s*drv)>>12)*9000>>12);
    }
}
static const preset_t CLAP_PRESETS[] = {
    {"808 CLAP",{35,55,68,62,120,75,0,0},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"909 CLAP",{50,45,82,58,125,90,0,2},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"LINN CLP",{20,35,95,44,127,80,25,4},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CROWD 8X",{127,90,62,82,110,95,0,-2},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"IND SLAP",{80,70,105,66,127,125,45,5},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"HC-2 BOX",{40,30,75,50,122,85,30,1},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"ACID CLP",{60,65,88,64,118,98,15,3},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CIGNALE C",{95,80,96,72,127,122,35,0},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"TIGHT 707",{25,28,90,40,124,70,0,2},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"DUB SLAP",{55,85,52,88,112,76,10,-4},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"RAVE 1991",{75,60,78,70,125,104,20,1},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"CRUSH CLP",{45,50,84,54,120,115,90,6},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"WIDE HALL",{110,105,66,92,108,82,0,-1},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"SNAP SHOT",{15,20,115,36,127,92,0,8},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"GABBER CL",{90,55,98,60,127,127,55,4},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
    {"DARK ROOM",{65,75,48,78,115,88,15,-5},{0,90,127,24},0,1,FX(35,0,18,24),PAT(12)},
};
static const engine_t ENG_CLAP = {.name="CLAP",.page_title={"CLAP","ENV"},
    .edit={{"SLAP",F_PCT,0,127,50,0,0},{"SPRD",F_PCT,0,127,55,0,0},{"TONE",F_PCT,0,127,80,0,0},{"TAIL",F_PCT,0,127,60,0,0},
           {"SNAP",F_PCT,0,127,122,0,0},{"DRIV",F_PCT,0,127,90,0,0},{"CRSH",F_PCT,0,127,15,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=CLAP_PRESETS,.npresets=NELEM(CLAP_PRESETS),.note_on=clap_note_on,.render=clap_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=1,.mem=sizeof(clap_part_t)};
typedef struct { uint32_t ph[6], rng; int32_t env[NVOICE], hp[NVOICE]; } hh_part_t;
static void hh_note_on(track_t *t, voice_t *v) {
    hh_part_t *h = (hh_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART); h->env[(uint32_t)(v - t->v) % NVOICE] = 32767;
}
static void hh_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    hh_part_t *h = (hh_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i, k;
    int32_t met = t->p[P_E0]*258, nz = t->p[P_E1]*258, dsh = 4+((127-t->p[P_E2])>>4);
    int32_t hpf = 12000+t->p[P_E3]*360, sh = 16+(t->p[P_E4]>>2), drv = 4096+t->p[P_E5]*160;
    uint32_t bi = pitch_inc(clamp(((m->pitch16 + t->p[P_E7]*12) << 4), 36 << 8, 108 << 8));
    static const uint32_t RAT[6] = {100u, 148u, 179u, 223u, 271u, 337u};
    if (!h->rng) h->rng = 0x90980877u;
    for (i = 0; i < n; i++) {
        int32_t e = h->env[vi]; e -= (e >> dsh) + 2; if (e <= 0) { e = 0; v->active = 0; } h->env[vi] = e;
        int32_t sq = 0;
        for (k = 0; k < 6u; k++) { h->ph[k] += (bi*RAT[k])/64u; sq += (h->ph[k]&0x80000000u)?5400:-5400; }
        h->rng = h->rng*1664525u + 1013904223u;
        int32_t raw = mulq15(sq, met) + mulq15((int32_t)(h->rng>>16)-32768, nz);
        h->hp[vi] += ((raw - h->hp[vi])*hpf)>>16;
        int32_t mod = (int32_t)(((h->ph[5]>>24)*(uint32_t)sh)>>1);
        out[i] = softclip(((mulq15(raw - h->hp[vi], clamp(e-mod,0,32767))*drv)>>12)*9000>>12);
    }
}
static const preset_t HIHAT_PRESETS[] = {
    {"909 CH",{105,85,28,95,25,78,0,0},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"909 OH",{110,90,86,92,45,82,0,0},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"808 CH",{127,25,24,110,15,68,0,4},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"808 OH",{127,30,92,105,35,72,0,4},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"606 SIZZ",{120,60,72,115,65,88,0,6},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"IND METAL",{127,95,64,88,95,125,0,-4},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"ACID TICK",{85,110,18,120,10,84,0,8},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"CIGNALE H",{122,105,54,98,80,120,0,2},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"CRISP 16",{95,95,22,112,20,74,0,3},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"TRASH CYM",{127,115,105,75,110,118,0,-6},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"DARK HAT",{90,80,42,45,30,92,0,-8},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"LASER HAT",{127,20,36,125,90,96,0,14},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"SHAKER",{20,127,34,85,55,70,0,2},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"RAVE RIDE",{127,75,96,102,70,104,0,5},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"GABBER OH",{127,120,88,94,85,127,0,1},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
    {"SQUAT HH",{124,108,48,96,75,122,0,2},{0,94,127,16},0,1,FX(30,0,12,18),PAT(12)},
};
static const engine_t ENG_HIHAT = {.name="HIHAT",.page_title={"HIHAT","ENV"},
    .edit={{"METAL",F_PCT,0,127,115,0,0},{"NOISE",F_PCT,0,127,85,0,0},{"DECY",F_PCT,0,127,34,0,0},{"TONE",F_PCT,0,127,98,0,0},
           {"SHIM",F_PCT,0,127,40,0,0},{"DRIV",F_PCT,0,127,85,0,0},{"OPEN",F_PCT,0,127,50,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=HIHAT_PRESETS,.npresets=NELEM(HIHAT_PRESETS),.note_on=hh_note_on,.render=hh_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=1,.mem=sizeof(hh_part_t)};

typedef struct { uint32_t ph[NVOICE][4]; int32_t lp[NVOICE]; } chord_part_t;
static void chord_note_on(track_t *t, voice_t *v) {
    chord_part_t *p = (chord_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    p->ph[vi][0]=0; p->ph[vi][1]=0x40000000u; p->ph[vi][2]=0x80000000u; p->ph[vi][3]=0xC0000000u;
}
static void chord_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    chord_part_t *p = (chord_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i, ci = ((uint32_t)t->p[P_E0]>>4)&7u;
    static const int8_t CH[8][4] = {{0,3,7,10},{0,4,7,11},{0,5,7,12},{0,3,7,14},{0,7,12,19},{0,3,6,10},{0,4,7,14},{-12,0,7,12}};
    int32_t det=t->p[P_E1]*3, shp=t->p[P_E2]*258, sub=t->p[P_E3]*258, flt=2000+t->p[P_E4]*420, drv=4096+t->p[P_E5]*140;
    int32_t bp = clamp(((m->pitch16 + t->p[P_E7]*8) << 4), 24 << 8, 96 << 8);
    uint32_t i0=pitch_inc(bp+(CH[ci][0]<<8)), i1=pitch_inc(bp+(CH[ci][1]<<8)+det), i2=pitch_inc(bp+(CH[ci][2]<<8)-det), i3=pitch_inc(bp+(CH[ci][3]<<8)+(det>>1));
    for (i = 0; i < n; i++) {
        int32_t mx = (osc_saw(p->ph[vi][0],i0)+osc_saw(p->ph[vi][1],i1)+osc_saw(p->ph[vi][2],i2)+osc_saw(p->ph[vi][3],i3))>>2;
        mx = mulq15(osc_sine(p->ph[vi][0]),32767-shp) + mulq15(mx,shp) + mulq15(osc_sine(p->ph[vi][0]>>1),sub);
        p->lp[vi] += ((mx - p->lp[vi])*flt)>>16;
        out[i] = softclip(((p->lp[vi]*drv)>>12)*8500>>12);
        p->ph[vi][0]+=i0; p->ph[vi][1]+=i1; p->ph[vi][2]+=i2; p->ph[vi][3]+=i3;
    }
}
static const preset_t CHORD_PRESETS[] = {
    {"DUB MIN7",{0,35,85,60,48,72,64,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"RAVE STAB",{96,48,120,75,95,105,64,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"5TH DRONE",{64,28,70,110,42,84,127,-12},{40,95,127,90},0,1,FX(40,20,42,48),PAT(12)},
    {"MAJ9 PAD",{100,42,65,55,58,65,100,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"SUB POWER",{115,32,95,127,38,112,127,-12},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"MIN9 DEEP",{48,38,75,70,44,76,90,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"SUS4 DET",{32,52,90,65,64,88,80,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"CIGNALE D",{64,65,125,120,56,124,127,-12},{40,95,127,90},0,1,FX(40,20,42,48),PAT(12)},
    {"DETROIT 7",{4,40,92,68,54,82,64,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"ACID STAB",{80,55,127,80,105,115,50,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"VOID DRN",{118,45,55,125,30,96,127,-12},{40,95,127,90},0,1,FX(40,20,42,48),PAT(12)},
    {"HYPER SAW",{68,85,127,90,88,110,85,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"DUB ECHO",{8,34,80,72,42,78,55,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
    {"IND DRONE",{88,78,127,115,48,126,127,-12},{40,95,127,90},0,1,FX(40,20,42,48),PAT(12)},
    {"MONOLITH",{124,36,92,127,32,114,127,-12},{40,95,127,90},0,1,FX(40,20,42,48),PAT(12)},
    {"ANARCHO C",{90,82,127,110,62,127,127,0},{0,55,80,45},0,1,FX(40,20,42,48),PAT(12)},
};
static const engine_t ENG_CHORD = {.name="CHORD",.page_title={"CHORD","ENV"},
    .edit={{"CHRD",F_PCT,0,127,0,0,0},{"DETN",F_PCT,0,127,38,0,0},{"SHPE",F_PCT,0,127,85,0,0},{"SUB",F_PCT,0,127,75,0,0},
           {"FILT",F_PCT,0,127,58,0,0},{"DRIV",F_PCT,0,127,82,0,0},{"DRNE",F_PCT,0,127,90,0,0},{"TUNE",F_BIPCT,-64,63,0,0,0}},
    .presets=CHORD_PRESETS,.npresets=NELEM(CHORD_PRESETS),.note_on=chord_note_on,.render=chord_render,.knob={P_E0,P_E1,P_E2,P_E3},.poly=1,.mem=sizeof(chord_part_t)};

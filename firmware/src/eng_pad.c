/* DR0GO-OS: PADD — Lush Ambient Pad Engine with Slow Swell, Ensemble Detune & LFO Filter Drift */
typedef struct {
    uint32_t ph0[NVOICE], ph1[NVOICE], ph2[NVOICE], lfo_ph;
    int32_t swell[NVOICE], lp1[NVOICE], lp2[NVOICE];
} pad_part_t;

static void pad_note_on(track_t *t, voice_t *v) {
    pad_part_t *p = (pad_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    p->ph0[vi] = 0;
    p->ph1[vi] = 0x2A519300u;
    p->ph2[vi] = 0x55AA3311u;
    p->swell[vi] = (t->p[P_E0] <= 8) ? 32767 : 0;
    p->lp1[vi] = 0;
    p->lp2[vi] = 0;
}

static void pad_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    pad_part_t *p = (pad_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t slow = t->p[P_E0];
    int32_t detn = t->p[P_E1];
    int32_t shim = t->p[P_E2] * 210;
    int32_t drft = t->p[P_E3];
    int32_t base_flt = 1800 + t->p[P_E4] * 320;
    int32_t reso = t->p[P_E5] * 180;
    int32_t warm = 4096 + t->p[P_E6] * 95;
    int32_t tune = t->p[P_E7] * 8;

    int32_t bp = clamp(m->pitch16 + tune, 24 << 4, 108 << 4);
    int32_t spread = 1 + (detn >> 2);
    uint32_t inc0 = pitch_inc(bp);
    uint32_t inc1 = pitch_inc(clamp(bp + spread, 0, 127 << 4));
    uint32_t inc2 = pitch_inc(clamp(bp - spread, 0, 127 << 4));
    /* Ottava superiore per il layer shimmer */
    uint32_t inc_sh = inc0 << 1;

    /* Velocità swell lento: 0 = istantaneo, 127 = ~3.5 secondi di gonfiaggio morbido */
    int32_t sw_step = (slow <= 8) ? 32767 : clamp(48 - ((slow * 45) >> 7), 2, 48);
    uint32_t lfo_inc = 18000u + (uint32_t)drft * 2600u;

    for (i = 0; i < n; i++) {
        int32_t sw = p->swell[vi];
        if (v->gate) {
            sw += sw_step;
            if (sw > 32767) sw = 32767;
        } else {
            sw -= (sw >> 9) + 1;
            if (sw < 0) sw = 0;
        }
        p->swell[vi] = sw;

        /* LFO lento che fa respirare filtro e detune */
        int32_t lfo = osc_sine(p->lfo_ph);
        p->lfo_ph += lfo_inc;

        /* 3 oscillatori caldi (mix sinusoide + triangolo/saw morbida) + shimmer */
        int32_t s0 = osc_sine(p->ph0[vi]);
        int32_t s1 = osc_sine(p->ph1[vi]);
        int32_t s2 = osc_sine(p->ph2[vi]);
        int32_t tri = (int32_t)(p->ph0[vi] >> 16) - 32768;
        if (tri < 0) tri = -tri;
        tri = (tri << 1) - 32768;

        int32_t body = ((s0 + s1 + s2) >> 2) + (tri >> 3);
        int32_t sh_sig = osc_sine(p->ph0[vi] << 1);
        int32_t mx = body + mulq15(sh_sig, shim);

        /* Filtro passa-basso a 2 poli con risonanza gentile e drift LFO */
        int32_t mod_flt = clamp(base_flt + ((lfo * drft * 90) >> 15), 900, 30000);
        int32_t fb = p->lp1[vi] - p->lp2[vi];
        int32_t inp = mx + mulq15(fb, reso);
        p->lp1[vi] += ((inp - p->lp1[vi]) * mod_flt) >> 16;
        p->lp2[vi] += ((p->lp1[vi] - p->lp2[vi]) * mod_flt) >> 16;

        int32_t sig = softclip(((p->lp2[vi] * warm) >> 12) * 8400 >> 12);
        out[i] = mulq15(sig, sw);

        p->ph0[vi] += inc0;
        p->ph1[vi] += inc1;
        p->ph2[vi] += inc2;
        (void)inc_sh;
    }
}

static const preset_t PAD_PRESETS[] = {
    {"SILK PAD ", { 48,  46,  28,  34,  62,  18,  24,   0}, { 36, 110, 118,  90}, 0, 0, FX(60, 28, 62, 34), PAT(0)},
    {"ENO TAPE ", { 94,  68,  18, 115,  54,  24,  88,   0}, { 72, 120, 125, 108}, 0, 0, FX(64, 56, 78, 35), PAT(0)},
    {"DEEP SPCE", { 98,  58,  20,  46,  36,  30,  48, -12}, { 78, 124, 127, 114}, 0, 0, FX(68, 52, 90, 38), PAT(0)},
    {"GLASS CHR", { 34,  38, 127,  30, 112,  36,  14,  12}, { 28, 104, 114,  84}, 0, 0, FX(66, 36, 76, 32), PAT(0)},
    {"WARM JUNO", { 16,  98,   0,  42,  82,  52,  56,   0}, { 14,  98, 110,  76}, 0, 0, FX(86, 22, 52, 35), PAT(0)},
    {"SOLARIS  ", {106,  64,  76,  72,  74,  76,  44,  12}, { 84, 125, 127, 118}, 0, 0, FX(62, 60, 88, 34), PAT(0)},
    {"ICE SHIMR", { 56,  50, 120,  58, 122,  64,  18,  12}, { 44, 112, 118,  96}, 0, 0, FX(70, 68, 86, 32), PAT(0)},
    {"ANLG CLD ", { 74, 127,  24,  66,  66,  28,  68,   0}, { 58, 116, 122,  98}, 0, 0, FX(82, 40, 68, 35), PAT(0)},
    {"SUB OCEAN", { 82,  36,   0,  38,  26,  20,  74, -12}, { 64, 118, 125, 104}, 0, 0, FX(44, 24, 60, 40), PAT(0)},
    {"VELVET 5T", { 46,  52,  72,  36,  72,  26,  34,   7}, { 34, 108, 116,  88}, 0, 0, FX(58, 34, 70, 34), PAT(0)},
    {"TAPE STRG", { 14,  88,  44,  54,  96,  46,  95,   0}, { 12,  96, 112,  74}, 0, 0, FX(76, 28, 60, 35), PAT(0)},
    {"MIST VLLY", {124,  56,  38,  78,  48,  22,  26,   0}, { 96, 126, 127, 120}, 0, 0, FX(64, 72, 94, 35), PAT(0)},
    {"CATHEDRAL", { 68,  74, 105,  28,  88,  68,  62, -12}, { 52, 118, 124, 108}, 0, 0, FX(62, 46, 105, 36), PAT(0)},
    {"AURORA   ", { 80,  72,  86, 127,  86,  74,  38,   0}, { 62, 120, 125, 108}, 0, 0, FX(74, 54, 88, 34), PAT(0)},
    {"COSMIC DR", {105,  92,  60,  96,  64,  58,  72,   0}, { 82, 124, 127, 125}, 0, 0, FX(72, 78, 92, 36), PAT(0)},
    {"CIGNAL ZN", { 76,  84,  68,  64,  78,  44,  82,   0}, { 58, 120, 126, 110}, 0, 0, FX(78, 50, 90, 36), PAT(0)},
};

static const engine_t ENG_PADD = {
    .name = "PADD", .page_title = {"PADD", "ENV"},
    .edit = {{"SLOW", F_PCT, 0, 127, 54, 0, 0}, {"DETN", F_PCT, 0, 127, 48, 0, 0},
             {"SHIM", F_PCT, 0, 127, 34, 0, 0}, {"DRFT", F_PCT, 0, 127, 42, 0, 0},
             {"FILT", F_PCT, 0, 127, 68, 0, 0}, {"RESO", F_PCT, 0, 127, 24, 0, 0},
             {"WARM", F_PCT, 0, 127, 28, 0, 0}, {"TUNE", F_BIPCT, -64, 63, 0, 0, 0}},
    .presets = PAD_PRESETS, .npresets = NELEM(PAD_PRESETS),
    .note_on = pad_note_on, .render = pad_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(pad_part_t)
};

/* DR0GO-OS: KETCH — Pure Silky, Dreamy & Lush Ambient Poly-Synth Engine */
static const char *const N_KETCH_MODE[] = {"DREAM", "SWIRL", "GLASS", "AETHER"};

typedef struct {
    uint32_t ph[NVOICE][5];
    uint32_t ph_sub[NVOICE];
    int32_t swell[NVOICE], declick[NVOICE], lp1[NVOICE], lp2[NVOICE];
    uint32_t drift_ph[NVOICE];
} ketch_part_t;

static void ketch_note_on(track_t *t, voice_t *v) {
    ketch_part_t *k = (ketch_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    uint32_t seed = (vi + 1u) * 0x27D4EB2Du ^ fm1_ms;
    k->ph[vi][0] = seed;
    k->ph[vi][1] = seed + 0x33333333u;
    k->ph[vi][2] = seed + 0x66666666u;
    k->ph[vi][3] = seed + 0x99999999u;
    k->ph[vi][4] = seed + 0xCCCCCCCCu;
    k->ph_sub[vi] = seed >> 1;
    k->drift_ph[vi] = vi * 0x40000000u;
    k->swell[vi] = (t->p[P_E6] > 6) ? 0 : 32767;
    k->declick[vi] = 0;
}

static void ketch_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    ketch_part_t *k = (ketch_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t mode = clamp(t->p[P_E0], 0, 3);
    int32_t flow = clamp(t->p[P_E1], 0, 127);
    int32_t filt = clamp(t->p[P_E2], 0, 127);
    int32_t sub_amt = t->p[P_E3] * 140;
    int32_t halo = clamp(t->p[P_E4], 0, 127);
    int32_t drift = clamp(t->p[P_E5], 0, 127);
    int32_t swell_p = clamp(t->p[P_E6], 0, 127);
    int32_t tune = t->p[P_E7] * 8;

    int32_t bp = clamp(m->pitch16 + tune, 12 << 4, 114 << 4);
    uint32_t inc0 = pitch_inc(bp);
    uint32_t inc_sub = inc0 >> 1;

    int32_t det = 1 + (drift >> 4);
    uint32_t inc1, inc2, inc3, inc4;
    if (mode == 0) {
        inc1 = pitch_inc(clamp(bp + det, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp - det, 0, 127 << 4));
        inc3 = pitch_inc(clamp(bp + (7 << 4) + (det >> 1), 0, 127 << 4));
        inc4 = pitch_inc(clamp(bp + (14 << 4) - (det >> 1), 0, 127 << 4));
    } else if (mode == 1) {
        inc1 = pitch_inc(clamp(bp + det, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp - det, 0, 127 << 4));
        inc3 = pitch_inc(clamp(bp + (det << 1), 0, 127 << 4));
        inc4 = pitch_inc(clamp(bp + (12 << 4) - det, 0, 127 << 4));
    } else if (mode == 2) {
        inc1 = pitch_inc(clamp(bp + (det >> 1), 0, 127 << 4));
        inc2 = inc0 << 1;
        inc3 = pitch_inc(clamp(bp + (19 << 4) - (det >> 1), 0, 127 << 4));
        inc4 = inc0 << 2;
    } else {
        inc1 = pitch_inc(clamp(bp - det, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp + (7 << 4), 0, 127 << 4));
        inc3 = pitch_inc(clamp(bp + (12 << 4) + det, 0, 127 << 4));
        inc4 = pitch_inc(clamp(bp + (14 << 4) - det, 0, 127 << 4));
    }

    int32_t sw_step = (swell_p <= 6) ? 32767 : clamp(460 / (swell_p + 4) + 1, 1, 450);
    uint32_t drift_inc = (uint32_t)(12000u + (uint32_t)flow * 1600u);
    int32_t base_cut = 480 + (filt * 135);
    int32_t q_fb = (halo * 950) >> 7;
    int32_t halo_mix = halo * 140;

    for (i = 0; i < n; i++) {
        if (k->swell[vi] < 32767) {
            k->swell[vi] += sw_step;
            if (k->swell[vi] > 32767) k->swell[vi] = 32767;
        }
        if (k->declick[vi] < 32767) { k->declick[vi] += 280; if (k->declick[vi] > 32767) k->declick[vi] = 32767; }
        int32_t sw2 = mulq15(k->swell[vi], k->swell[vi]);
        int32_t sw_q15 = mulq15(sw2, k->swell[vi]);

        k->drift_ph[vi] += drift_inc;
        int32_t lfo = osc_sine(k->drift_ph[vi]);
        uint32_t pm = (uint32_t)(lfo * flow * 18);

        int32_t s0 = osc_sine(k->ph[vi][0] + pm);
        int32_t s1 = osc_sine(k->ph[vi][1] - pm);
        int32_t s2 = osc_sine(k->ph[vi][2] + (pm >> 1));
        int32_t s3 = osc_sine(k->ph[vi][3] - (pm >> 1));
        int32_t s4 = osc_sine(k->ph[vi][4]);
        int32_t ssub = osc_sine(k->ph_sub[vi]);

        k->ph[vi][0] += inc0;
        k->ph[vi][1] += inc1;
        k->ph[vi][2] += inc2;
        k->ph[vi][3] += inc3;
        k->ph[vi][4] += inc4;
        k->ph_sub[vi] += inc_sub;

        /* Gain staging ampio: somma max ~18000 su 32767 -> zero clipping sull'oscilloscopio */
        int32_t body = (s0 + s1 + s2) >> 3;
        int32_t upper = mulq15((s3 + s4) >> 2, halo_mix);
        int32_t sub = mulq15(ssub >> 1, sub_amt);
        int32_t raw = body + upper + sub;

        int32_t ev_q15 = m->amp1 >> 1;
        int32_t mod_cut = base_cut + ((sw_q15 * (1600 + flow * 28)) >> 15) + ((ev_q15 * (1200 + flow * 24)) >> 15) + ((lfo * flow * 12) >> 15);
        int32_t cut = clamp(mod_cut, 420, 18500);
        int32_t fb = (k->lp2[vi] * q_fb) >> 12;
        int32_t u = clamp(raw - fb, -32767, 32767);
        k->lp1[vi] += ((u - k->lp1[vi]) * cut) >> 15;
        k->lp2[vi] += ((k->lp1[vi] - k->lp2[vi]) * cut) >> 15;

        out[i] = mulq15(mulq15(k->lp2[vi], sw_q15), k->declick[vi]) >> 1;
    }
}

static const preset_t KETCH_PRESETS[] = {
    {"KETCH PAD", { 0,  42,  56,  42,  58,  48,  74,   0}, { 64, 118, 126, 102}, 0, 0, FX(0, 48, 88, 36), PAT(0)},
    {"LUCID DRM", { 1,  58,  64,  34,  72,  62,  82,   0}, { 70, 120, 127, 106}, 0, 0, FX(0, 56, 94, 38), PAT(0)},
    {"VELVET 9 ", { 0,  32,  48,  54,  64,  42,  64,   0}, { 56, 114, 124,  98}, 0, 0, FX(0, 42, 84, 34), PAT(0)},
    {"ASTRAL 5 ", { 3,  54,  70,  28,  80,  58,  88,   0}, { 74, 122, 127, 108}, 0, 0, FX(0, 62, 96, 38), PAT(0)},
    {"MIST CLD ", { 1,  68,  58,  38,  74,  70,  92,   0}, { 78, 124, 127, 110}, 0, 0, FX(0, 66, 98, 40), PAT(0)},
    {"SLOW BLOM", { 0,  48,  62,  46,  68,  54, 114,   0}, { 88, 125, 127, 114}, 0, 0, FX(0, 54, 94, 38), PAT(0)},
    {"LIQID SKY", { 1,  76,  72,  24,  64,  74,  68,   0}, { 60, 116, 125, 100}, 0, 0, FX(0, 60, 92, 36), PAT(0)},
    {"GLASS MST", { 2,  44,  78,  14,  82,  44,  52,  12}, { 44, 110, 120,  98}, 0, 0, FX(0, 68, 94, 36), PAT(0)},
    {"COSMC SEA", { 3,  64,  54,  58,  72,  66,  96,   0}, { 80, 124, 127, 110}, 0, 0, FX(0, 58, 96, 38), PAT(0)},
    {"SILK CHIR", { 3,  38,  64,  36,  58,  50,  68,   0}, { 58, 116, 125,  98}, 0, 0, FX(0, 46, 88, 36), PAT(0)},
    {"DRFT BELL", { 2,  52,  82,  18,  76,  56,  28,  12}, { 24, 102, 115,  96}, 0, 0, FX(0, 72, 94, 36), PAT(0)},
    {"AURORA   ", { 1,  72,  74,  30,  86,  68,  86,   0}, { 70, 120, 127, 106}, 0, 0, FX(0, 64, 96, 38), PAT(0)},
    {"DEEP PECE", { 0,  24,  38,  74,  44,  36,  78, -12}, { 64, 118, 126, 102}, 0, 0, FX(0, 38, 86, 34), PAT(0)},
    {"TAPE DRM ", { 1,  56,  50,  44,  52,  82,  58,   0}, { 52, 114, 124,  96}, 0, 0, FX(0, 52, 90, 36), PAT(0)},
    {"HALO SWEL", { 2,  62,  70,  34,  90,  60, 106,   0}, { 82, 124, 127, 112}, 0, 0, FX(0, 66, 98, 40), PAT(0)},
    {"STILLNESS", { 3,  30,  42,  62,  60,  40, 100,   0}, { 78, 122, 127, 108}, 0, 0, FX(0, 48, 92, 38), PAT(0)},
};

static const engine_t ENG_KETCH = {
    .name = "KETCH", .page_title = {"KETCH", "ENV"},
    .edit = {
        {"MODE",  F_ENUM, 0, 3, 0, N_KETCH_MODE, 0},
        {"FLOW",  F_PCT, 0, 127, 46, 0, 0},
        {"FILT",  F_PCT, 0, 127, 58, 0, 0},
        {"SUB",   F_PCT, 0, 127, 42, 0, 0},
        {"HALO",  F_PCT, 0, 127, 62, 0, 0},
        {"DRIFT", F_PCT, 0, 127, 52, 0, 0},
        {"SWELL", F_PCT, 0, 127, 78, 0, 0},
        {"TUNE",  F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = KETCH_PRESETS, .npresets = NELEM(KETCH_PRESETS),
    .note_on = ketch_note_on, .render = ketch_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(ketch_part_t),
};

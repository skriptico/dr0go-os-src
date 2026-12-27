/* DR0GO-OS: EMI — Classic Macro-Synth Engine inspired by Emilie Gillet */
static const char *const N_EMI_MODE[] = {"AGNUS", "VADUAL", "WVSHP", "FM2OP", "SUPERS", "STRING"};

typedef struct {
    uint32_t ph[NVOICE][5];
    int32_t env[NVOICE], lp1[NVOICE], lp2[NVOICE], z1[NVOICE];
} emi_part_t;

static void emi_note_on(track_t *t, voice_t *v) {
    emi_part_t *e = (emi_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    (void)t;
    e->ph[vi][0] = 0u;
    e->ph[vi][1] = 0x19999999u;
    e->ph[vi][2] = 0x4CCCCC00u;
    e->ph[vi][3] = 0x80000000u;
    e->ph[vi][4] = 0xB3333300u;
    e->env[vi] = 32767;
    e->z1[vi] = 16384;
}

static void emi_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    emi_part_t *e = (emi_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t mode = clamp(t->p[P_E0], 0, 5);
    int32_t timb = clamp(t->p[P_E1], 0, 127);
    int32_t filt = clamp(t->p[P_E2], 0, 127);
    int32_t sub_amt = t->p[P_E3] * 210;
    int32_t reso = clamp(t->p[P_E4], 0, 127);
    int32_t env_amt = clamp(t->p[P_E5], 0, 127);
    int32_t decy = clamp(t->p[P_E6], 0, 127);
    int32_t tune = t->p[P_E7] * 8;

    int32_t bp = clamp(m->pitch16 + tune, 12 << 4, 114 << 4);
    uint32_t inc0 = pitch_inc(bp);
    uint32_t inc_sub = inc0 >> 1;

    uint32_t inc1, inc2, inc3, inc4;
    if (mode == 0) {
        int32_t det = 1 + (timb >> 4);
        inc1 = pitch_inc(clamp(bp + (3 << 4) + det, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp + (7 << 4) - det, 0, 127 << 4));
        inc3 = pitch_inc(clamp(bp + (10 << 4) + (det << 1), 0, 127 << 4));
        inc4 = pitch_inc(clamp(bp + (14 << 4) - (det << 1), 0, 127 << 4));
    } else if (mode == 4) {
        int32_t sp = 2 + (timb >> 2);
        inc1 = pitch_inc(clamp(bp + sp, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp - sp, 0, 127 << 4));
        inc3 = pitch_inc(clamp(bp + (sp << 1), 0, 127 << 4));
        inc4 = pitch_inc(clamp(bp - (sp << 1), 0, 127 << 4));
    } else {
        int32_t det = 1 + (timb >> 3);
        inc1 = pitch_inc(clamp(bp + det, 0, 127 << 4));
        inc2 = pitch_inc(clamp(bp - det, 0, 127 << 4));
        inc3 = inc0 << 1;
        inc4 = inc0 * 3u;
    }

    int32_t dec_step = clamp(120 - ((decy * 116) >> 7), 2, 120);
    int32_t q_fb = (reso * 3400) >> 7;
    int32_t base_cut = 1200 + filt * 360;
    int32_t env_cut = env_amt * 340;
    uint32_t pwm = 0x20000000u + ((uint32_t)timb << 23);

    for (i = 0; i < n; i++) {
        int32_t ev = e->env[vi];
        if (ev > 0) {
            ev -= dec_step;
            if (ev < 0) ev = 0;
            e->env[vi] = ev;
        }

        int32_t raw = 0;
        if (mode == 0) {
            int32_t s0 = ((int32_t)(e->ph[vi][0] >> 16) - 32768);
            int32_t s1 = ((int32_t)(e->ph[vi][1] >> 16) - 32768);
            int32_t s2 = ((int32_t)(e->ph[vi][2] >> 16) - 32768);
            int32_t s3 = ((int32_t)(e->ph[vi][3] >> 16) - 32768);
            int32_t s4 = ((int32_t)(e->ph[vi][4] >> 16) - 32768);
            int32_t p0 = (e->ph[vi][0] < pwm) ? 16384 : -16384;
            raw = ((s0 + p0) >> 2) + ((s1 + s2 + s3 + s4) >> 3);
            e->ph[vi][0] += inc0; e->ph[vi][1] += inc1; e->ph[vi][2] += inc2;
            e->ph[vi][3] += inc3; e->ph[vi][4] += inc4;
        } else if (mode == 1) {
            int32_t saw1 = ((int32_t)(e->ph[vi][0] >> 16) - 32768) >> 1;
            int32_t pls2 = (e->ph[vi][1] < pwm) ? 16384 : -16384;
            raw = saw1 + (pls2 >> 1);
            e->ph[vi][0] += inc0; e->ph[vi][1] += inc1;
        } else if (mode == 2) {
            int32_t sinv = clamp(osc_sine(e->ph[vi][0]) >> 1, -32767, 32767);
            int32_t gain = clamp(16384 + timb * 240 + ((ev * env_amt) >> 9), 16384, 56000);
            int32_t wf = (sinv * gain) >> 14;
            if (wf > 16384) wf = 32768 - wf;
            else if (wf < -16384) wf = -32768 - wf;
            if (wf > 16384) wf = 32768 - wf;
            else if (wf < -16384) wf = -32768 - wf;
            raw = clamp(wf, -16384, 16384);
            e->ph[vi][0] += inc0;
        } else if (mode == 3) {
            int32_t idx = clamp((timb * 220) + ((ev * env_amt) >> 7), 0, 32767);
            int32_t mod = clamp(osc_sine(e->ph[vi][1] + (uint32_t)(e->z1[vi] * 4096)) >> 1, -32767, 32767);
            e->z1[vi] = mod >> 2;
            raw = osc_sine(e->ph[vi][0] + (uint32_t)(mod * idx)) >> 1;
            e->ph[vi][0] += inc0;
            e->ph[vi][1] += (timb > 64) ? inc4 : inc3;
        } else if (mode == 4) {
            int32_t s0 = ((int32_t)(e->ph[vi][0] >> 16) - 32768);
            int32_t s1 = ((int32_t)(e->ph[vi][1] >> 16) - 32768);
            int32_t s2 = ((int32_t)(e->ph[vi][2] >> 16) - 32768);
            int32_t s3 = ((int32_t)(e->ph[vi][3] >> 16) - 32768);
            int32_t s4 = ((int32_t)(e->ph[vi][4] >> 16) - 32768);
            raw = (s0 >> 2) + ((s1 + s2 + s3 + s4) >> 3);
            e->ph[vi][0] += inc0; e->ph[vi][1] += inc1; e->ph[vi][2] += inc2;
            e->ph[vi][3] += inc3; e->ph[vi][4] += inc4;
        } else {
            uint32_t prev = e->ph[vi][0];
            e->ph[vi][0] += inc0;
            if (e->ph[vi][0] < prev) {
                int32_t excit = (ev > 24000) ? (((int32_t)((e->ph[vi][1] >> 16) & 0x7FFFu) - 16384)) : 0;
                int32_t damp = 30800 + (reso * 14);
                e->z1[vi] = mulq15(e->z1[vi] + excit, damp);
            }
            e->ph[vi][1] = e->ph[vi][1] * 1664525u + 1013904223u;
            int32_t body = osc_sine(e->ph[vi][0]) >> 2;
            raw = clamp(e->z1[vi] + ((body * timb) >> 7), -32767, 32767);
        }

        int32_t sub = (e->ph[vi][4] & 0x80000000u) ? 14000 : -14000;
        e->ph[vi][4] += inc_sub;
        raw += mulq15(sub, sub_amt);

        int32_t cut = clamp(base_cut + ((ev * env_cut) >> 15), 600, 31000);
        int32_t fb = (e->lp2[vi] * q_fb) >> 12;
        int32_t u = clamp(raw - fb, -32767, 32767);
        e->lp1[vi] += ((u - e->lp1[vi]) * cut) >> 15;
        e->lp2[vi] += ((e->lp1[vi] - e->lp2[vi]) * cut) >> 15;
        int32_t dc = (e->env[vi] > 32400) ? ((32767 - e->env[vi]) * 88) : 32767; if (dc > 32767) dc = 32767;
        out[i] = softclip((mulq15(e->lp2[vi], dc) * 3200) >> 12);
    }
}

static const preset_t EMI_PRESETS[] = {
    {"AGNUS DEI", { 0,  54,  10,  58,  72, 118,  14,   0}, { 0,  26,  28,  14}, 0, 0, FX(35, 78, 82, 24), PAT(0)},
    {"BASIC DUB", { 0,  46,   8,  74,  76, 112,  11, -12}, { 0,  22,  22,  12}, 0, 0, FX(28, 86, 88, 22), PAT(0)},
    {"DETROIT 9", { 0,  58,  38,  35,  52, 108,  34,   0}, { 0,  42,  50,  22}, 0, 0, FX(35, 64, 68, 26), PAT(0)},
    {"TECH STAB", { 0,  24,  32,  50,  72, 115,  14,   0}, { 0,  22,  20,  12}, 0, 0, FX(15, 55, 45, 24), PAT(0)},
    {"WARM PAD ", { 1,  68,  52,  35,  24,  28,  96,   0}, { 38, 108, 120,  86}, 0, 0, FX(78, 42, 74, 34), PAT(0)},
    {"JUNO STRG", { 4,  96,  92,  10,  28,  32, 118,   0}, { 44, 116, 125,  98}, 0, 0, FX(108, 42, 76, 36), PAT(0)},
    {"DUB CLOUD", { 0,  76,  44,  40,  42,  54,  88,   0}, { 34, 105, 118,  84}, 0, 0, FX(65, 84, 92, 34), PAT(0)},
    {"SUPERSAW ", { 4,  78,  82,  45,  30,  45,  78,   0}, { 10,  96, 118,  64}, 0, 0, FX(82, 36, 58, 34), PAT(0)},
    {"BUCHLA FD", { 2,  74,  76,  30,  48,  84,  46,   0}, { 0,  56,  70,  28}, 0, 0, FX(25, 52, 62, 28), PAT(0)},
    {"WEST BELL", { 2,  96,  92,   0,  36,  95,  64,  12}, { 0,  72,  80,  45}, 0, 0, FX(30, 62, 78, 30), PAT(0)},
    {"UK BASS  ", { 3,  62,  48,  85,  44,  92,  32, -12}, { 0,  44,  60,  20}, 0, 0, FX(15, 18, 22, 22), PAT(0)},
    {"FM ORGAN ", { 3,  48,  78,  30,  20,  68,  28,   0}, { 0,  38,  85,  18}, 0, 0, FX(45, 34, 48, 26), PAT(0)},
    {"RINGS PLK", { 5,  64,  88,   0,  86,  60,  54,   0}, { 0,  64,  70,  38}, 0, 0, FX(35, 68, 84, 30), PAT(0)},
    {"GLASS HRP", { 5,  94, 104,   0,  96,  72,  68,  12}, { 0,  78,  85,  50}, 0, 0, FX(45, 74, 90, 32), PAT(0)},
    {"DEEP SUB ", { 1,  12,  24, 127,  16,  52,  48, -12}, { 0,  54, 110,  28}, 0, 0, FX(0,  10, 15, 22), PAT(0)},
    {"EMI CIGN ", { 2,  88,  68,  55,  68, 104,  52,   0}, { 8,  62,  75,  32}, 0, 0, FX(55, 76, 86, 30), PAT(0)},
};

static const engine_t ENG_EMI = {
    .name = "EMI", .page_title = {"EMI", "ENV"},
    .edit = {
        {"MODE", F_ENUM, 0, 5, 0, N_EMI_MODE, 0},
        {"TIMB", F_PCT, 0, 127, 42, 0, 0},
        {"FILT", F_PCT, 0, 127, 26, 0, 0},
        {"SUB",  F_PCT, 0, 127, 45, 0, 0},
        {"RESO", F_PCT, 0, 127, 58, 0, 0},
        {"ENV",  F_PCT, 0, 127, 98, 0, 0},
        {"DECY", F_PCT, 0, 127, 28, 0, 0},
        {"TUNE", F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = EMI_PRESETS, .npresets = NELEM(EMI_PRESETS),
    .note_on = emi_note_on, .render = emi_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(emi_part_t),
};

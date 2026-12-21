/* DR0GO-OS: SNARE - Ignorant Rave / Model:Cycles / 808-909 Snare & Clap Engine (32 presets) */
typedef struct {
    uint32_t ph1[NVOICE], ph2[NVOICE], rng, age[NVOICE];
    int32_t env[NVOICE], penv[NVOICE], senv[NVOICE], bp1[NVOICE], bp2[NVOICE];
} snare_part_t;

static void snare_note_on(track_t *t, voice_t *v) {
    snare_part_t *s = (snare_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph1[vi] = 0; s->ph2[vi] = 0; s->age[vi] = 0;
    s->env[vi] = 32767; s->penv[vi] = 32767; s->senv[vi] = 32767;
}

static void snare_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    snare_part_t *s = (snare_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t body  = t->p[P_E0] * 258;
    int32_t tone  = t->p[P_E1] * 258;
    int32_t snap  = t->p[P_E2] * 258;
    int32_t clap  = t->p[P_E3] * 258;
    int32_t dec_sh = 5 + ((127 - t->p[P_E4]) >> 4);
    int32_t driv  = 4096 + t->p[P_E5] * 170;
    int32_t sweep = t->p[P_E6] * 300;
    int32_t tune  = t->p[P_E7] * 8;
    int32_t base_p = clamp(((m->pitch16 + tune) << 4), 24 << 8, 96 << 8);
    uint32_t binc = pitch_inc(base_p);
    if (!s->rng) s->rng = 0x5A17C1A9u;
    for (i = 0; i < n; i++) {
        uint32_t age = s->age[vi]++;
        int32_t e = s->env[vi];
        e -= (e >> (dec_sh + 1)) + 2;
        int32_t se = s->senv[vi];
        se -= (se >> dec_sh) + 1;
        if (se < 0) se = 0;
        if (e <= 0 && se <= 0) { e = 0; v->active = 0; }
        s->env[vi] = e > 0 ? e : 0;
        s->senv[vi] = se;

        int32_t pe = s->penv[vi]; pe -= (pe >> 4) + 4; if (pe < 0) pe = 0; s->penv[vi] = pe;
        uint32_t inc1 = binc + (uint32_t)(((int64_t)binc * ((pe * sweep) >> 15)) >> 10);
        uint32_t inc2 = (inc1 * 19u) >> 3;

        int32_t o1 = osc_sine(s->ph1[vi]);
        int32_t o2 = osc_sine(s->ph2[vi] + (uint32_t)(o1 * (tone >> 6)));
        int32_t shell = mulq15(o1 + mulq15(o2, tone), mulq15(body, s->env[vi]));

        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t nz = (int32_t)(s->rng >> 16) - 32768;
        s->bp1[vi] += ((nz - s->bp1[vi]) * 18000) >> 16;
        s->bp2[vi] += ((s->bp1[vi] - s->bp2[vi]) * 4500) >> 16;
        int32_t band_nz = s->bp1[vi] - s->bp2[vi];

        int32_t burst = 0;
        if (age < 1920u) {
            uint32_t sub_a = age % 480u;
            burst = (int32_t)(32767u - (sub_a * 64u));
        }
        int32_t wire = mulq15(band_nz, mulq15(snap, se));
        int32_t clp  = mulq15(band_nz, mulq15(clap, (se >> 1) + (burst >> 1)));

        int32_t mix = shell + wire + clp;
        out[i] = softclip((((mix * driv) >> 12) * 8192) >> 12);
        s->ph1[vi] += inc1;
        s->ph2[vi] += inc2;
    }
}

static const preset_t SNARE_PRESETS[] = {
    {"909 SNARE", { 90,  55, 110,  20,  56,  75,  88,   0}, {0, 90, 127, 25}, 0, 1, FX(30, 0, 10, 15), PAT(12)},
    {"CYCLES SN", {105, 115,  88,  10,  52,  82, 112,   4}, {0, 90, 127, 22}, 0, 1, FX(35, 0, 15, 18), PAT(12)},
    {"808 CLAP",  { 15,  25,  45, 127,  64,  68,  20,   2}, {0, 92, 127, 28}, 0, 1, FX(25, 0, 20, 25), PAT(12)},
    {"IND CRACK", {115,  95, 125,  65,  48, 122, 120,  -3}, {0, 85, 127, 20}, 0, 1, FX(65, 0, 12, 20), PAT(12)},
    {"GABBER SN", {127, 120, 127,  85,  62, 127, 127,   5}, {0, 82, 127, 18}, 0, 1, FX(78, 0, 10, 15), PAT(12)},
    {"METAL RIM", { 95, 127,  40,   0,  34,  92,  95,  12}, {0, 92, 127, 18}, 0, 1, FX(40, 0, 15, 22), PAT(12)},
    {"ACID CLAP", { 35,  60,  70, 120,  58,  88,  45,   7}, {0, 90, 127, 24}, 0, 1, FX(45, 15, 25, 28), PAT(12)},
    {"RAVE 1992", { 85,  75, 118,  95,  68,  96,  78,   1}, {0, 88, 127, 26}, 0, 1, FX(50, 10, 20, 30), PAT(12)},
    {"CIGNALE S", {122, 108, 124,  75,  58, 118, 115,  -1}, {0, 86, 127, 22}, 0, 1, FX(62, 0, 15, 22), PAT(12)},
    {"HARDTEK S", {112,  90, 120,  40,  44, 110, 118,   6}, {0, 88, 127, 20}, 0, 1, FX(55, 0, 10, 16), PAT(12)},
    {"TIGHT 707", { 75,  45, 105,  15,  42,  65,  70,   3}, {0, 92, 127, 20}, 0, 1, FX(22, 0, 10, 18), PAT(12)},
    {"NOISE HIT", { 20,  80, 127,  90,  76, 105,  30,   0}, {0, 86, 127, 28}, 0, 1, FX(58, 10, 20, 32), PAT(12)},
    {"FM BELL S", { 80, 127,  55,   0,  66,  72,  82,  14}, {0, 90, 127, 24}, 0, 1, FX(28, 20, 25, 35), PAT(12)},
    {"CLAP 909",  { 25,  35,  65, 127,  60,  82,  35,   4}, {0, 90, 127, 26}, 0, 1, FX(36, 0, 15, 24), PAT(12)},
    {"SLAP BACK", {100,  70, 115,  55,  50,  98,  98,  -2}, {0, 88, 127, 22}, 0, 1, FX(46, 0, 18, 22), PAT(12)},
    {"ZAP SNARE", { 88, 110,  92,  25,  40,  84, 127,   9}, {0, 90, 127, 20}, 0, 1, FX(34, 0, 15, 18), PAT(12)},
    {"DARK WIRE", { 92,  65, 122,  35,  72,  94,  74,  -6}, {0, 88, 127, 26}, 0, 1, FX(48, 0, 20, 34), PAT(12)},
    {"CRUNCH SN", {118,  88, 116,  70,  54, 125, 104,   2}, {0, 84, 127, 20}, 0, 1, FX(72, 0, 12, 20), PAT(12)},
    {"TEKNO RIM", { 82, 118,  68,  20,  36,  90,  92,   8}, {0, 92, 127, 18}, 0, 1, FX(42, 0, 14, 18), PAT(12)},
    {"DUB SNARE", { 96,  60, 108,  30,  78,  70,  80,  -4}, {0, 92, 127, 30}, 0, 1, FX(26, 15, 45, 42), PAT(12)},
    {"SHARP 808", { 78,  50,  98,  45,  46,  62,  84,   5}, {0, 94, 127, 22}, 0, 1, FX(20, 0, 10, 16), PAT(12)},
    {"ANARCHO S", {125, 115, 127,  95,  64, 126, 122,   1}, {0, 82, 127, 20}, 0, 1, FX(76, 0, 15, 24), PAT(12)},
    {"CLAP BOX",  { 10,  40,  50, 127,  68,  92,  15,   3}, {0, 88, 127, 26}, 0, 1, FX(44, 10, 22, 28), PAT(12)},
    {"LASER SN",  { 70, 122,  85,  15,  38,  86, 127,  15}, {0, 90, 127, 18}, 0, 1, FX(38, 0, 18, 20), PAT(12)},
    {"HEAVY 909", {110,  68, 118,  40,  60, 104,  94,  -2}, {0, 86, 127, 24}, 0, 1, FX(54, 0, 12, 22), PAT(12)},
    {"TIN CAN",   { 65, 127,  75,  10,  48,  96,  86,  11}, {0, 88, 127, 20}, 0, 1, FX(48, 0, 15, 25), PAT(12)},
    {"SQUAT CLP", { 40,  72,  82, 127,  62, 114,  52,   0}, {0, 85, 127, 24}, 0, 1, FX(60, 0, 20, 30), PAT(12)},
    {"PUNCH RIM", {102, 104,  52,  15,  34,  88,  96,   7}, {0, 92, 127, 18}, 0, 1, FX(36, 0, 10, 16), PAT(12)},
    {"RAW NOISE", { 30,  55, 127,  80,  70, 116,  40,  -3}, {0, 84, 127, 24}, 0, 1, FX(64, 0, 15, 26), PAT(12)},
    {"CYBER SN",  { 94, 120, 102,  50,  52,  95, 108,   6}, {0, 88, 127, 22}, 0, 1, FX(46, 20, 22, 26), PAT(12)},
    {"DRY SNAP",  { 84,  58, 112,   5,  36,  74,  82,   2}, {0, 92, 127, 18}, 0, 1, FX(28, 0,  8, 14), PAT(12)},
    {"909 CRACK", { 88,  74, 116,  24,  44,  92,  86,   0}, {0, 88, 127, 20}, 0, 1, FX(36, 0, 0, 16), PAT(0)},
    {"808 SNAP ", { 72,  54,  98,  12,  38,  78,  68,  -3}, {0, 90, 127, 18}, 0, 1, FX(24, 0, 0, 14), PAT(0)},
    {"IND METAL", {106, 118, 112,  84,  64, 116, 118,   4}, {0, 84, 127, 26}, 0, 1, FX(64, 10, 0, 22), PAT(0)},
    {"NOISE SNR", { 96, 108, 124,  42,  76, 104,  98,   0}, {0, 82, 127, 28}, 0, 1, FX(52, 0, 0, 20), PAT(0)},
    {"TIGHT RIM", { 92,  42, 104,   8,  22,  88,  74,   5}, {0, 94, 127, 14}, 0, 1, FX(32, 0, 0, 10), PAT(0)},
    {"RAVE HIT ", { 84,  96, 110,  68,  58, 108,  92,   0}, {0, 86, 127, 24}, 0, 1, FX(48, 15, 0, 22), PAT(0)},
    {"CRUSH SNR", {102, 114, 118,  74,  68, 120, 112,  -2}, {0, 80, 127, 24}, 0, 1, FX(68, 0, 0, 18), PAT(0)},
    {"DUB RIM  ", { 78,  48,  96,  16,  32,  84,  72,   2}, {0, 92, 127, 16}, 0, 1, FX(28, 0, 0, 24), PAT(0)},
    {"MEGA CLAP", { 45,  65,  88, 127,  74, 112,  58,  -1}, {0, 86, 127, 28}, 0, 1, FX(58, 15, 25, 34), PAT(12)},
};

static const engine_t ENG_SNARE = {
    .name = "SNARE", .page_title = {"SNARE", "ENV"},
    .edit = {
        {"BODY",  F_PCT, 0, 127,  95, 0, 0}, {"TONE",  F_PCT, 0, 127,  88, 0, 0},
        {"SNAP",  F_PCT, 0, 127, 115, 0, 0}, {"CLAP",  F_PCT, 0, 127,  45, 0, 0},
        {"DECY",  F_PCT, 0, 127,  56, 0, 0}, {"DRIV",  F_PCT, 0, 127,  92, 0, 0},
        {"SWEEP", F_PCT, 0, 127,  95, 0, 0}, {"TUNE",  F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = SNARE_PRESETS, .npresets = NELEM(SNARE_PRESETS),
    .note_on = snare_note_on, .render = snare_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(snare_part_t),
};

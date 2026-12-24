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
    {"IND CRACK", {115,  95, 125,  65,  48, 122, 120,  -3}, {0, 85, 127, 20}, 0, 1, FX(65, 0, 12, 20), PAT(12)},
    {"CIGNALE S", {122, 108, 124,  75,  58, 118, 115,  -1}, {0, 86, 127, 22}, 0, 1, FX(62, 0, 15, 22), PAT(12)},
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

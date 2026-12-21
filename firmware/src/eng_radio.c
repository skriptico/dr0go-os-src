/* SPDX-License-Identifier: GPL-3.0-only */
/* DR0GO-OS: RADIO Engine — Ham Radio / Shortwave / SSB Heterodyne / Morse & Numbers Station */
typedef struct {
    uint32_t ph[NVOICE], bfo_ph[NVOICE], rng, m_cnt;
    int32_t lp, bp, env[NVOICE];
    uint8_t m_bit;
} radio_part_t;

static void radio_note_on(track_t *t, voice_t *v) {
    radio_part_t *s = (radio_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph[vi] = 0; s->bfo_ph[vi] = 0; s->env[vi] = 32767;
    s->m_cnt = 0; s->m_bit = 1;
}

static void radio_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    radio_part_t *s = (radio_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t dial = t->p[P_E0], bfo = t->p[P_E1], stat = t->p[P_E2], mors = t->p[P_E3];
    int32_t flt = 1200 + t->p[P_E4] * 360, driv = 4096 + t->p[P_E5] * 140;
    int32_t gate = t->p[P_E6], tune = t->p[P_E7] * 8;
    uint32_t inc = pitch_inc(clamp(m->pitch16 + tune, 0, 127 << 4));
    int32_t bfo_off = (bfo - 64) * 320000;
    uint32_t bfo_inc = (uint32_t)((int32_t)inc + bfo_off);
    uint32_t stn_inc = (uint32_t)(((uint64_t)inc * (uint32_t)(192 + dial)) >> 8);
    uint32_t m_period = (uint32_t)(6200 - mors * 42);
    if (!s->rng) s->rng = 0x7050C0DEu;
    for (i = 0; i < n; i++) {
        int32_t e = s->env[vi];
        if (gate && v->gate) { if (e < 28000) e = 28000; }
        else { e -= (e >> 7) + 1; if (e <= 0) { e = 0; v->active = 0; } }
        s->env[vi] = e;

        if (mors > 4) {
            if (++s->m_cnt >= m_period) {
                s->m_cnt = 0;
                s->rng = s->rng * 1664525u + 1013904223u;
                s->m_bit = (uint8_t)((s->rng >> 24) & 1u);
            }
        } else {
            s->m_bit = 1;
        }

        int32_t car = osc_sine(s->ph[vi]);
        int32_t bfo_s = osc_sine(s->bfo_ph[vi]);
        int32_t stn = osc_sine(s->ph[vi] + s->bfo_ph[vi]);
        int32_t ssb = mulq15(car, bfo_s) + (car >> 1) + mulq15(stn, dial * 160);
        if (!s->m_bit) ssb >>= 3;

        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t wn = (int32_t)(s->rng >> 16) - 32768;
        int32_t crack = ((s->rng & 0x3FFu) < (uint32_t)(2 + (stat >> 4))) ? (wn * 2) : (wn >> 2);
        int32_t nz = mulq15(crack, stat * 250);

        int32_t raw = ssb + nz;
        s->lp += ((raw - s->lp) * clamp(flt, 800, 30000)) >> 15;
        s->bp += ((s->lp - s->bp) * clamp(flt >> 1, 400, 16000)) >> 15;
        int32_t sig = s->lp - (s->bp >> 1);

        out[i] = mulq15(softclip((sig * driv) >> 11), e);
        s->ph[vi] += inc;
        s->bfo_ph[vi] += bfo_inc + (stn_inc >> 5);
    }
}

static const preset_t RADIO_PRESETS[] = {
    {"7.050 MHZ",{ 64,  64,  38,  45,  88,  72,   1,   0}, {0, 82, 127, 30}, 0, 1, FX(25, 0, 0, 22), PAT(0)},
    {"NUMBERS  ",{ 48,  82,  52,  78,  76,  84,   1,   0}, {0, 86, 127, 35}, 0, 1, FX(35, 0, 0, 28), PAT(0)},
    {"CW BEACON",{ 64,  64,  18,  64,  96,  64,   1,  12}, {0, 74, 120, 20}, 0, 1, FX(15, 0, 0, 25), PAT(0)},
    {"SSB VOICE",{ 86,  98,  44,  32,  72,  92,   1,   0}, {0, 88, 127, 32}, 0, 1, FX(45, 15, 0, 20), PAT(0)},
    {"SOLAR STM",{ 112, 34, 118,  20,  64, 108,   1, -12}, {15, 98, 127, 65}, 0, 1, FX(55, 25, 0, 40), PAT(0)},
    {"HF DRIFT ",{ 72,  70,  48,   0,  92,  76,   1,   0}, {10, 94, 127, 55}, 0, 1, FX(20, 30, 0, 35), PAT(0)},
    {"SPY RADIO",{ 36,  92,  64,  96,  68,  96,   1,   0}, {0, 80, 127, 28}, 0, 1, FX(50, 0, 0, 30), PAT(0)},
    {"QRM NOISE",{ 124, 18, 124,  84,  58, 118,   1,  -5}, {0, 84, 127, 38}, 0, 1, FX(65, 10, 0, 25), PAT(0)},
    {"VLF PULSE",{ 24,  64,  30,  88,  84,  88,   1, -12}, {0, 78, 127, 24}, 0, 1, FX(40, 0, 0, 20), PAT(0)},
    {"MORSE 909",{ 64,  64,  24, 112, 104,  82,   1,  12}, {0, 70, 110, 18}, 0, 1, FX(30, 0, 0, 18), PAT(0)},
    {"IONO PAD ",{ 58,  68,  42,   0,  94,  68,   1,   0}, {35, 115, 127, 92}, 0, 1, FX(15, 45, 0, 55), PAT(0)},
    {"RADAR PNG",{ 94,  64,  16,  54, 110,  78,   1,  12}, {0, 72, 115, 22}, 0, 1, FX(20, 15, 0, 45), PAT(0)},
    {"SHORTWAVE",{ 80,  78,  68,  40,  78,  86,   1,   0}, {0, 86, 127, 36}, 0, 1, FX(35, 20, 0, 30), PAT(0)},
    {"CARRIER X",{ 64, 116,  28,   0, 100,  94,   1,   0}, {0, 82, 127, 28}, 0, 1, FX(48, 0, 0, 20), PAT(0)},
    {"STATC SUB",{ 18,  64,  96,  36,  52, 112,   1, -12}, {0, 92, 127, 42}, 0, 1, FX(60, 0, 0, 18), PAT(0)},
    {"PIRATE FM",{ 102, 88,  46,  68,  90, 102,   1,   0}, {0, 84, 127, 30}, 0, 1, FX(55, 25, 0, 32), PAT(0)},
};

static const engine_t ENG_RADIO = {
    .name = "RADIO", .page_title = {"RADIO", "ENV"},
    .edit = {{"TUNE", F_PCT, 0, 127, 64, 0, 0}, {"BFO ", F_PCT, 0, 127, 64, 0, 0},
             {"STAT", F_PCT, 0, 127, 38, 0, 0}, {"MORS", F_PCT, 0, 127, 45, 0, 0},
             {"FILT", F_PCT, 0, 127, 88, 0, 0}, {"DRIV", F_PCT, 0, 127, 72, 0, 0},
             {"GATE", F_PCT, 0, 127,  1, 0, 0}, {"FINE", F_BIPCT, -64, 63, 0, 0, 0}},
    .presets = RADIO_PRESETS, .npresets = NELEM(RADIO_PRESETS),
    .note_on = radio_note_on, .render = radio_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(radio_part_t)
};
        }
        int32_t car = osc_sine(s->ph[vi]);
        int32_t bfo_s = osc_sine(s->bfo_ph[vi]);
        int32_t stn = osc_sine(s->ph[vi] + s->bfo_ph[vi]);
        int32_t ssb = mulq15(car, bfo_s) + (car >> 1) + mulq15(stn, dial * 160);
        if (!s->m_bit) ssb >>= 3;
        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t wn = (int32_t)(s->rng >> 16) - 32768;
        int32_t crack = ((s->rng & 0x3FFu) < (uint32_t)(2 + (stat >> 4))) ? (wn * 2) : (wn >> 2);
        int32_t nz = mulq15(crack, stat * 250);
        int32_t raw = ssb + nz;
        s->lp += ((raw - s->lp) * clamp(flt, 800, 30000)) >> 15;
        s->bp += ((s->lp - s->bp) * clamp(flt >> 1, 400, 16000)) >> 15;
        int32_t sig = s->lp - (s->bp >> 1);
        out[i] = mulq15(softclip((sig * driv) >> 11), e);
        s->ph[vi] += inc;
        s->bfo_ph[vi] += bfo_inc + (stn_inc >> 5);
    }
}

static const preset_t RADIO_PRESETS[] = {
    {"7.050 MHZ",{ 64,  64,  38,  45,  88,  72,   1,   0}, {0, 82, 127, 30}, 0, 1, FX(25, 0, 0, 22), PAT(0)},
    {"NUMBERS  ",{ 48,  82,  52,  78,  76,  84,   1,   0}, {0, 86, 127, 35}, 0, 1, FX(35, 0, 0, 28), PAT(0)},
    {"CW BEACON",{ 64,  64,  18,  64,  96,  64,   1,  12}, {0, 74, 120, 20}, 0, 1, FX(15, 0, 0, 25), PAT(0)},
    {"SSB VOICE",{ 86,  98,  44,  32,  72,  92,   1,   0}, {0, 88, 127, 32}, 0, 1, FX(45, 15, 0, 20), PAT(0)},
    {"SOLAR STM",{ 112, 34, 118,  20,  64, 108,   1, -12}, {15, 98, 127, 65}, 0, 1, FX(55, 25, 0, 40), PAT(0)},
    {"HF DRIFT ",{ 72,  70,  48,   0,  92,  76,   1,   0}, {10, 94, 127, 55}, 0, 1, FX(20, 30, 0, 35), PAT(0)},
    {"SPY RADIO",{ 36,  92,  64,  96,  68,  96,   1,   0}, {0, 80, 127, 28}, 0, 1, FX(50, 0, 0, 30), PAT(0)},
    {"QRM NOISE",{ 124, 18, 124,  84,  58, 118,   1,  -5}, {0, 84, 127, 38}, 0, 1, FX(65, 10, 0, 25), PAT(0)},
    {"VLF PULSE",{ 24,  64,  30,  88,  84,  88,   1, -12}, {0, 78, 127, 24}, 0, 1, FX(40, 0, 0, 20), PAT(0)},
    {"MORSE 909",{ 64,  64,  24, 112, 104,  82,   1,  12}, {0, 70, 110, 18}, 0, 1, FX(30, 0, 0, 18), PAT(0)},
    {"IONO PAD ",{ 58,  68,  42,   0,  94,  68,   1,   0}, {35, 115, 127, 92}, 0, 1, FX(15, 45, 0, 55), PAT(0)},
    {"RADAR PNG",{ 94,  64,  16,  54, 110,  78,   1,  12}, {0, 72, 115, 22}, 0, 1, FX(20, 15, 0, 45), PAT(0)},
    {"SHORTWAVE",{ 80,  78,  68,  40,  78,  86,   1,   0}, {0, 86, 127, 36}, 0, 1, FX(35, 20, 0, 30), PAT(0)},
    {"CARRIER X",{ 64, 116,  28,   0, 100,  94,   1,   0}, {0, 82, 127, 28}, 0, 1, FX(48, 0, 0, 20), PAT(0)},
    {"STATC SUB",{ 18,  64,  96,  36,  52, 112,   1, -12}, {0, 92, 127, 42}, 0, 1, FX(60, 0, 0, 18), PAT(0)},
    {"PIRATE FM",{ 102, 88,  46,  68,  90, 102,   1,   0}, {0, 84, 127, 30}, 0, 1, FX(55, 25, 0, 32), PAT(0)},
};

static const engine_t ENG_RADIO = {
    .name = "RADIO", .page_title = {"RADIO", "ENV"},
    .edit = {{"TUNE", F_PCT, 0, 127, 64, 0, 0}, {"BFO ", F_PCT, 0, 127, 64, 0, 0},
             {"STAT", F_PCT, 0, 127, 38, 0, 0}, {"MORS", F_PCT, 0, 127, 45, 0, 0},
             {"FILT", F_PCT, 0, 127, 88, 0, 0}, {"DRIV", F_PCT, 0, 127, 72, 0, 0},
             {"GATE", F_PCT, 0, 127,  1, 0, 0}, {"FINE", F_BIPCT, -64, 63, 0, 0, 0}},
    .presets = RADIO_PRESETS, .npresets = NELEM(RADIO_PRESETS),
    .note_on = radio_note_on, .render = radio_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(radio_part_t)
};
             {"FILT", F_PCT, 0, 127, 88, 0, 0}, {"DRIV", F_PCT, 0, 127, 72, 0, 0},
             {"GATE", F_PCT, 0, 127,  1, 0, 0}, {"FINE", F_BIPCT, -64, 63, 0, 0, 0}},
    .presets = RADIO_PRESETS, .npresets = NELEM(RADIO_PRESETS),
    .note_on = radio_note_on, .render = radio_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(radio_part_t)
};

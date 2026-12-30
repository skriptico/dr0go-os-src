/* DR0GO-OS: KICK - Dedicated Rave / 909 / Gabber / Industrial Rumble Kick Engine (32 presets) */
typedef struct {
    uint32_t ph[NVOICE], sub_ph[NVOICE], rng;
    int32_t env[NVOICE], penv1[NVOICE], penv2[NVOICE], cenv[NVOICE], rmb_lp[NVOICE];
} kick_part_t;

static void kick_note_on(track_t *t, voice_t *v) {
    kick_part_t *s = (kick_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph[vi] = 0; s->sub_ph[vi] = 0;
    s->env[vi] = 32767 << 4; s->penv1[vi] = 32767; s->penv2[vi] = 32767; s->cenv[vi] = 0;
}

static void kick_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    kick_part_t *s = (kick_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t punch = t->p[P_E0] * 258;
    int32_t sub_a = t->p[P_E1] * 258;
    int32_t sweep = t->p[P_E2] * 340;
    int32_t driv  = 4096 + t->p[P_E3] * 175;
    int32_t dec_sh = 6 + ((127 - t->p[P_E4]) >> 3);
    int32_t clk_a = t->p[P_E5] * 115;
    int32_t rmbl  = t->p[P_E6] * 220;
    int32_t tune  = t->p[P_E7] * 8;
    int32_t base_p = clamp(m->pitch16 + tune - 12 * 16, 12 << 4, 108 << 4);
    uint32_t binc = pitch_inc(base_p);
    if (!s->rng) s->rng = 0x909B0A2u;
    for (i = 0; i < n; i++) {
        int32_t e_hi = s->env[vi];
        e_hi -= (e_hi >> dec_sh) + 1;
        if (e_hi <= 0) { e_hi = 0; v->active = 0; }
        s->env[vi] = e_hi;
        int32_t atk = s->cenv[vi];
        if (atk < 32767) { atk += 480; if (atk > 32767) atk = 32767; s->cenv[vi] = atk; }
        int32_t e = mulq15(e_hi >> 4, atk);
        int32_t p1 = s->penv1[vi]; p1 -= (p1 >> 4) + 4; if (p1 < 0) p1 = 0; s->penv1[vi] = p1;
        int32_t p2 = s->penv2[vi]; p2 -= (p2 >> 6) + 2; if (p2 < 0) p2 = 0; s->penv2[vi] = p2;
        int32_t pmod = ((p1 * punch) >> 15) + ((p2 * sweep) >> 15);
        uint32_t inc = binc + (uint32_t)(((int64_t)binc * pmod) >> 10);
        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t nz = (int32_t)(s->rng >> 16) - 32768;
        int32_t clk = mulq15(mulq15(nz, p1), clk_a);
        int32_t body_sin = osc_sine(s->ph[vi]);
        int32_t sub_sin  = osc_sine(s->sub_ph[vi]);
        int32_t sig = ((body_sin * 3) >> 2) + mulq15(sub_sin, sub_a) + clk;
        int32_t dry_k = mulq15(softclip((sig * driv) >> 12), e);
        int32_t r_in = mulq15(nz, e >> 1) + (dry_k >> 1);
        s->rmb_lp[vi] += ((r_in - s->rmb_lp[vi]) * 1100) >> 16;
        int32_t y = softclip(dry_k + mulq15(s->rmb_lp[vi], rmbl));
        out[i] = y;
        s->ph[vi] += inc;
        s->sub_ph[vi] += (inc >> 1);
    }
}

static const preset_t KICK_PRESETS[] = {
    {"909 CLUB",  { 95,  90,  88,  65,  58,  72,  10,   0}, {0, 90, 127, 25}, 0, 1, FX(25, 0, 0,  8), PAT(12)},
    {"GABBER 96", {127, 110, 125, 127,  82, 118,  20,   5}, {0, 80, 127, 20}, 0, 1, FX(70, 0, 0, 10), PAT(12)},
    {"BERGHAIN",  { 90, 120,  82,  75,  72,  55,  95,  -4}, {0, 95, 127, 30}, 0, 1, FX(30, 0, 0, 22), PAT(12)},
    {"HARDTEK",   {122,  95, 127, 112,  54, 110,  15,   7}, {0, 85, 127, 22}, 0, 1, FX(55, 0, 0, 10), PAT(12)},
    {"SUB BOOM",  { 70, 127,  68,  45,  88,  30,  35,  -7}, {0, 95, 127, 35}, 0, 1, FX(18, 0, 0, 12), PAT(12)},
    {"IND RUMBL", {105, 115,  96,  92,  78,  80, 120,  -2}, {0, 88, 127, 28}, 0, 1, FX(45, 0, 0, 25), PAT(12)},
    {"PSY PUNCH", {127,  85, 127,  62,  46, 105,   0,   4}, {0, 92, 127, 20}, 0, 1, FX(22, 0, 0,  8), PAT(12)},
    {"ACID KICK", {110, 100, 112,  88,  62,  92,  25,   2}, {0, 88, 127, 25}, 0, 1, FX(38, 0, 0, 12), PAT(12)},
    {"TERROR",    {127, 127, 127, 127,  96, 127,  40,   9}, {0, 75, 127, 18}, 0, 1, FX(85, 0, 0, 12), PAT(12)},
    {"DUB THUMP", { 65, 125,  60,  38,  84,  25,  75,  -9}, {0, 95, 127, 35}, 0, 1, FX(15, 0, 0, 20), PAT(12)},
    {"WAREHOUSE", {100, 118,  92,  84,  74,  76, 110,  -3}, {0, 90, 127, 28}, 0, 1, FX(40, 0, 0, 24), PAT(12)},
    {"PUNCH 808", { 55, 127,  52,  32, 108,  20,  10, -12}, {0, 96, 127, 40}, 0, 1, FX(15, 0, 0, 10), PAT(12)},
    {"DIST 909",  {105,  96,  95, 108,  64,  88,  15,   1}, {0, 85, 127, 24}, 0, 1, FX(58, 0, 0, 10), PAT(12)},
    {"CAVE SUB",  { 80, 127,  74,  58,  92,  42, 127,  -6}, {0, 92, 127, 32}, 0, 1, FX(25, 0, 0, 28), PAT(12)},
    {"CIGNALE K", {125, 122, 118, 118,  76, 108,  85,   0}, {0, 88, 127, 25}, 0, 1, FX(64, 0, 0, 18), PAT(12)},
    {"TEKNO 23",  {124,  92, 124, 106,  52, 114,  18,   6}, {0, 86, 127, 22}, 0, 1, FX(52, 0, 0, 10), PAT(12)},
};

static const engine_t ENG_KICK = {
    .name = "KICK", .page_title = {"KICK", "ENV"},
    .edit = {
        {"PUNCH", F_PCT, 0, 127, 105, 0, 0}, {"SUB",   F_PCT, 0, 127, 110, 0, 0},
        {"SWEEP", F_PCT, 0, 127,  96, 0, 0}, {"DRIV",  F_PCT, 0, 127,  85, 0, 0},
        {"DECY",  F_PCT, 0, 127,  68, 0, 0}, {"CLCK",  F_PCT, 0, 127,  88, 0, 0},
        {"RMBL",  F_PCT, 0, 127,  40, 0, 0}, {"TUNE",  F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = KICK_PRESETS, .npresets = NELEM(KICK_PRESETS),
    .note_on = kick_note_on, .render = kick_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(kick_part_t),
};

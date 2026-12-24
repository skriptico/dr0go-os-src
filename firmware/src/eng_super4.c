/* DR0GO-OS: PUNCH, FERAL, ELDER, TINY (16 presets each) */
typedef struct {
    uint32_t ph[NVOICE], sub_ph[NVOICE], rng;
    int32_t env[NVOICE], penv[NVOICE], cenv[NVOICE];
} punch_part_t;

static void punch_note_on(track_t *t, voice_t *v) {
    punch_part_t *s = (punch_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph[vi] = 0; s->sub_ph[vi] = 0; s->env[vi] = 32767; s->penv[vi] = 32767; s->cenv[vi] = 32767;
}

static void punch_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    punch_part_t *s = (punch_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t body = t->p[P_E0] * 258, snap = t->p[P_E1] * 258, pamt = t->p[P_E2] * 320;
    int32_t driv = 4096 + t->p[P_E3] * 140, dec_sh = 6 + ((127 - t->p[P_E4]) >> 4);
    int32_t clk_a = t->p[P_E5] * 258, gate = t->p[P_E6], tune = t->p[P_E7] * 8;
    uint32_t binc = pitch_inc(clamp(m->pitch16 + tune, 0, 127 << 4));
    if (!s->rng) s->rng = 0x51A7BEEFu;
    for (i = 0; i < n; i++) {
        int32_t e = s->env[vi];
        if (gate && v->gate) { if (e < 26000) e = 26000; }
        else { e -= (e >> dec_sh) + 1; if (e <= 0) { e = 0; v->active = 0; } }
        s->env[vi] = e;
        int32_t pe = s->penv[vi]; pe -= (pe >> 3) + 6; if (pe < 0) pe = 0; s->penv[vi] = pe;
        int32_t ce = s->cenv[vi]; ce -= (ce >> 3) + 8; if (ce < 0) ce = 0; s->cenv[vi] = ce;
        uint32_t inc = binc + (uint32_t)(((int64_t)binc * ((pe * pamt) >> 15)) >> 11);
        int32_t tri = (int32_t)((s->ph[vi] >> 16) ^ ((s->ph[vi] & 0x80000000u) ? 0xFFFFu : 0u)) - 32768;
        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t clk = mulq15(mulq15((int32_t)(s->rng >> 16) - 32768, ce), clk_a);
        int32_t sig = osc_sine(s->ph[vi]) + mulq15(osc_sine(s->sub_ph[vi]), body) + mulq15(tri, snap >> 1) + clk;
        out[i] = mulq15(softclip((sig * driv) >> 11), e);
        s->ph[vi] += inc; s->sub_ph[vi] += (inc >> 1);
    }
}
static const preset_t PUNCH_PRESETS[] = {
    {"PNC KICK",  { 95,  88, 118,  85,  48,  75, 0,   0}, {0, 90, 127, 30}, 0, 1, FX(30, 0, 0, 10), PAT(12)},
    {"GABBER",    {127, 120, 127, 127,  68, 110, 0,   4}, {0, 80, 127, 25}, 0, 1, FX(65, 0, 10, 15), PAT(12)},
    {"SUB PUNCH", {127,  30,  75,  45,  64,  20, 0, -12}, {0, 95, 127, 35}, 0, 1, FX(18, 0, 0, 10), PAT(2)},
    {"IND TOM",   { 65,  70,  92,  78,  52,  65, 0,   7}, {0, 85, 127, 35}, 0, 1, FX(25, 10, 20, 30), PAT(12)},
    {"HARD BASS", { 85,  60,  40,  96,  62,  35, 1, -12}, {0, 88, 120, 40}, 0, 1, FX(35, 0, 0, 15), PAT(2)},
    {"ACID BASS", { 60,  85,  32,  82,  55,  40, 1,   0}, {0, 75,  95, 30}, 0, 1, FX(28, 15, 25, 20), PAT(1)},
    {"HOOVER",    {110,  75,  64, 105,  95,  30, 1,   0}, {0, 95, 127, 65}, 0, 1, FX(35, 45, 30, 40), PAT(5)},
    {"CYBER SUB", {120,  55,  60,  74,  74,  45, 1, -12}, {0, 90, 127, 40}, 0, 1, FX(25, 10, 15, 20), PAT(8)},
    {"THUMP",     {115,  68,  98,  68,  46,  55, 0,  -5}, {0, 92, 127, 30}, 0, 1, FX(22, 0, 0, 12), PAT(12)},
    {"DOOM BASS", {127,  80,  50, 115, 108,  40, 1, -24}, {0, 85, 120, 55}, 0, 1, FX(55, 25, 25, 40), PAT(8)},
    {"HARD DONK", { 94, 118,  88,  72,  42, 110,   0,   0}, {0, 74, 120, 22}, 0, 1, FX(40, 0, 0, 18), PAT(0)},
    {"PNC CIGN ", {127,  74,  73, 122,  99,  60,   1, -17}, {0, 85, 120, 55}, 0, 1, FX(55, 25, 25, 40), PAT(8)},
};

static const engine_t ENG_PUNCH = {
    .name = "PUNCH", .page_title = {"PUNCH", "ENV"},
    .edit = {
        {"BODY", F_PCT, 0, 127, 95, 0, 0}, {"SNAP", F_PCT, 0, 127, 88, 0, 0},
        {"PENV", F_PCT, 0, 127, 90, 0, 0}, {"DRIV", F_PCT, 0, 127, 75, 0, 0},
        {"DECY", F_PCT, 0, 127, 52, 0, 0}, {"CLCK", F_PCT, 0, 127, 70, 0, 0},
        {"GATE", F_ONOFF, 0, 1, 0, 0, 0},  {"TUNE", F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = PUNCH_PRESETS, .npresets = NELEM(PUNCH_PRESETS),
    .note_on = punch_note_on, .render = punch_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(punch_part_t),
};

typedef struct {
    uint32_t ph1[NVOICE], ph2[NVOICE], rng;
    int32_t fb[NVOICE], env[NVOICE], lp[NVOICE], bp[NVOICE];
} feral_part_t;

static void feral_note_on(track_t *t, voice_t *v) {
    feral_part_t *s = (feral_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph1[vi] = 0; s->ph2[vi] = 0; s->fb[vi] = 0; s->env[vi] = 32767;
}

static void feral_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    feral_part_t *s = (feral_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    int32_t wild = t->p[P_E0] * 258, fold = 4096 + t->p[P_E1] * 160, ratio = 128 + t->p[P_E2] * 6; (void)ratio;
    int32_t flt = 1800 + t->p[P_E3] * 380, dec_sh = 6 + ((127 - t->p[P_E4]) >> 4);
    int32_t reso = 32000 - t->p[P_E5] * 210, grit = t->p[P_E6] * 180, tune = t->p[P_E7] * 8;
    uint32_t inc1 = pitch_inc(clamp(m->pitch16 + tune, 0, 127 << 4));
    static const uint32_t FMULT[4] = {128u, 256u, 384u, 512u}; uint32_t inc2 = (uint32_t)(((uint64_t)inc1 * FMULT[(t->p[P_E1] >> 5) & 3u]) >> 8);
    if (!s->rng) s->rng = 0xFE12A799u;
    for (i = 0; i < n; i++) {
        int32_t e = s->env[vi];
        if (v->gate) { if (e < 27000) e = 27000; }
        else { e -= (e >> dec_sh) + 1; if (e <= 0) { e = 0; v->active = 0; } }
        s->env[vi] = e;
        s->rng = s->rng * 1664525u + 1013904223u;
        int32_t nz = mulq15((int32_t)(s->rng >> 16) - 32768, grit);
        int32_t o2 = osc_sine(s->ph2[vi] + (uint32_t)(s->fb[vi] * (wild >> 3)));
        int32_t o1 = osc_sine(s->ph1[vi] + (uint32_t)(o2 * (wild >> 2)) + (uint32_t)(nz << 12));
        s->fb[vi] = (s->fb[vi] + o1) >> 1;
        int32_t d = (o1 * fold) >> 12;
        if (d > 24000) d = 48000 - d;
        if (d < -24000) d = -48000 - d;
        int32_t f = clamp(flt + ((e * 12000) >> 15), 800, 46000);
        int32_t hp = d - s->lp[vi] - ((s->bp[vi] * reso) >> 15);
        s->bp[vi] += (hp * f) >> 16; s->lp[vi] += (s->bp[vi] * f) >> 16;
        out[i] = softclip(mulq15(s->lp[vi] + (s->bp[vi] >> 2), e));
        s->ph1[vi] += inc1; s->ph2[vi] += inc2;
    }
}
static const preset_t FERAL_PRESETS[] = {
    {"FERAL 01",  { 88,  95,  64,  85,  68,  75,  25,   0}, {0, 85, 115, 35}, 0, 1, FX(30, 15, 25, 30), PAT(6)},
    {"SCREAMER",  {115, 118,  96, 110,  76, 108,  40,   0}, {0, 80, 110, 40}, 0, 1, FX(45, 25, 35, 45), PAT(6)},
    {"BEAST",     {105, 110,  48,  78,  84,  85,  55, -12}, {0, 88, 120, 45}, 0, 1, FX(50, 10, 20, 35), PAT(2)},
    {"ACID RIP",  { 78,  92,  64,  72,  54, 115,  15,   0}, {0, 72,  90, 25}, 0, 1, FX(35, 20, 30, 25), PAT(1)},
    {"CHAOS FM",  {127,  85, 112,  95,  62,  65,  30,   7}, {0, 85, 115, 40}, 0, 1, FX(25, 30, 40, 45), PAT(7)},
    {"TEAR LEAD", { 96, 122,  80, 105,  80,  90,  35,   0}, {0, 88, 120, 50}, 0, 1, FX(40, 30, 35, 45), PAT(6)},
    {"NOISE BASS",{120, 100,  32,  68,  72,  70,  95, -12}, {0, 85, 115, 35}, 0, 1, FX(45, 10, 15, 25), PAT(8)},
    {"SHREDDER",  {110, 127, 104, 118,  66,  95,  60,   0}, {0, 82, 110, 45}, 0, 1, FX(55, 20, 30, 40), PAT(13)},
    {"SWARM 666", {114, 118, 106,  96,  72, 112,  32,   0}, {0, 84, 127, 35}, 0, 1, FX(45, 25, 0, 22), PAT(0)},
    {"REESE DRK", { 68,  94,  82,  64, 108,  88,  44, -12}, {10, 96, 127, 50}, 0, 1, FX(35, 35, 0, 25), PAT(0)},
    {"INDUSTRL ", {118, 122, 120, 112,  58, 124,  36,   0}, {0, 76, 127, 26}, 0, 1, FX(65, 10, 0, 20), PAT(0)},
    {"FER CIGN ", { 82,  98,  87, 101,  67,  92,  29,   7}, {0, 88, 120, 50}, 0, 1, FX(35, 15, 25, 35), PAT(6)},
};

static const engine_t ENG_FERAL = {
    .name = "FERAL", .page_title = {"FERAL", "ENV"},
    .edit = {
        {"WILD", F_PCT, 0, 127, 88, 0, 0}, {"FOLD", F_PCT, 0, 127, 95, 0, 0},
        {"SYNC", F_PCT, 0, 127, 64, 0, 0}, {"FILT", F_PCT, 0, 127, 85, 0, 0},
        {"DECY", F_PCT, 0, 127, 68, 0, 0}, {"RESO", F_PCT, 0, 127, 75, 0, 0},
        {"GRIT", F_PCT, 0, 127, 25, 0, 0}, {"TUNE", F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = FERAL_PRESETS, .npresets = NELEM(FERAL_PRESETS),
    .note_on = feral_note_on, .render = feral_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(feral_part_t),
};

typedef struct {
    uint32_t ph[NVOICE][5];
    int32_t env[NVOICE], lp[NVOICE];
} elder_part_t;

static void elder_note_on(track_t *t, voice_t *v) {
    elder_part_t *s = (elder_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->env[vi] = 1;
}

static void elder_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    elder_part_t *s = (elder_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i, p_i;
    int32_t spec = t->p[P_E0] * 258, detn = (uint32_t)t->p[P_E1] * 1400u;
    int32_t sub_a = t->p[P_E2] * 258, lpk = 1800 + (127 - t->p[P_E3]) * 380;
    int32_t dec_sh = 7 + ((127 - t->p[P_E4]) >> 4), atk_step = 4096 - t->p[P_E5] * 31;
    int32_t gate = t->p[P_E6], tune = t->p[P_E7] * 8; (void)gate;
    static const uint32_t mult[5] = {128u, 256u, 256u, 512u, 512u};
    uint32_t binc = pitch_inc(clamp(m->pitch16 + tune, 0, 127 << 4));
    if (atk_step < 16) atk_step = 16;
    for (i = 0; i < n; i++) {
        int32_t e = s->env[vi];
        if (v->gate) {
            if (e < 32767) { e += atk_step; if (e > 32767) e = 32767; }
        } else {
            e -= (e >> dec_sh) + 1;
            if (e <= 0) { e = 0; v->active = 0; }
        }
        s->env[vi] = e;
        int32_t sum = 0;
        for (p_i = 0; p_i < 5u; p_i++) {
            uint32_t inc = (uint32_t)(((uint64_t)binc * mult[p_i]) >> 8) + (p_i & 1u ? detn : 0u);
            int32_t w = p_i == 0u ? sub_a : (32767 - ((int32_t)p_i * (32767 - spec) >> 2));
            if (w < 0) w = 0;
            sum += mulq15(osc_sine(s->ph[vi][p_i]), w);
            s->ph[vi][p_i] += inc;
        }
        sum >>= 1;
        s->lp[vi] += ((sum - s->lp[vi]) * lpk) >> 16;
        out[i] = softclip(mulq15(s->lp[vi], e));
    }
}
static const preset_t ELDER_PRESETS[] = {
    {"ELDER PAD", { 75,  68,  85,  55, 112,  75, 1,   0}, {15, 105, 127, 85}, 0, 1, FX(10, 50, 35, 75), PAT(5)},
    {"DARK ORG",  { 95,  45, 110,  48,  85,  15, 1,   0}, {0, 95, 127, 60}, 0, 1, FX(15, 35, 25, 55), PAT(4)},
    {"VOID",      { 60,  95, 127,  80, 122,  95, 1, -12}, {25, 115, 127, 95}, 0, 1, FX(20, 60, 45, 85), PAT(5)},
    {"BELL TOMB", {118,  85,  40,  35,  88,   5, 0,  12}, {0, 95, 127, 65}, 0, 1, FX(12, 30, 40, 65), PAT(7)},
    {"DRONE 01",  { 88, 115, 120,  65, 127, 105, 1, -12}, {35, 115, 127, 95}, 0, 1, FX(25, 55, 45, 80), PAT(5)},
    {"CHOIR",     { 82,  78,  65,  50, 108,  85, 1,   0}, {20, 105, 127, 80}, 0, 1, FX(8, 55, 35, 75), PAT(4)},
    {"ABYSS",     { 50, 105, 127,  95, 120,  90, 1, -24}, {30, 115, 127, 90}, 0, 1, FX(30, 50, 40, 80), PAT(8)},
    {"GLASS",     {124,  60,  20,  25,  76,  10, 0,  12}, {0, 95, 127, 55}, 0, 1, FX(5, 40, 45, 65), PAT(7)},
    {"GHOST",     { 68, 120,  75,  70, 115,  98, 1,   7}, {25, 110, 127, 85}, 0, 1, FX(15, 65, 50, 85), PAT(5)},
    {"CATHEDRL",  {105,  55, 115,  42, 118,  65, 1,   0}, {20, 110, 127, 85}, 0, 1, FX(18, 45, 40, 90), PAT(4)},
    {"SUB DRONE", { 35,  80, 127,  88, 125,  80, 1, -12}, {30, 115, 127, 90}, 0, 1, FX(28, 40, 30, 70), PAT(8)},
    {"ETHEREAL",  {112,  90,  55,  38, 114,  88, 1,  12}, {20, 110, 127, 85}, 0, 1, FX(8, 60, 50, 85), PAT(5)},
    {"IRON BELL", {127,  98,  60,  30,  82,   2, 0,   5}, {0, 92, 127, 60}, 0, 1, FX(22, 25, 35, 60), PAT(7)},
    {"MIST",      { 72, 110,  80,  62, 116,  92, 1,   0}, {25, 112, 127, 85}, 0, 1, FX(10, 65, 45, 80), PAT(5)},
    {"MONOLITH",  { 92,  72, 124,  74, 124,  70, 1, -12}, {25, 115, 127, 90}, 0, 1, FX(35, 45, 35, 75), PAT(2)},
    {"SOLARIS",   {100,  84,  95,  46, 110,  78, 1,   0}, {18, 108, 127, 80}, 0, 1, FX(12, 55, 40, 78), PAT(4)},
    {"VOID DRNE", { 72,  64, 110,  48, 124,  88,   0, -12}, {35, 115, 127, 95}, 0, 1, FX(20, 40, 0, 55), PAT(0)},
    {"SPACE DUB", { 96,  82, 104,  62, 116,  82,   0,   0}, {25, 110, 127, 90}, 0, 1, FX(10, 50, 0, 65), PAT(0)},
    {"SUB CLOUD", { 54,  48,  96,  38, 127,  74,   0, -12}, {30, 118, 127, 92}, 0, 1, FX(25, 30, 0, 45), PAT(0)},
    {"COLD WIND", {108,  88, 122,  74, 122, 104,   0,  12}, {45, 122, 127, 100}, 0, 1, FX(18, 55, 0, 70), PAT(0)},
    {"DEEP OCN ", { 66,  58, 108,  44, 126,  80,   0, -12}, {38, 116, 127, 96}, 0, 1, FX(15, 45, 0, 58), PAT(0)},
    {"ELD CIGN ", {110,  78, 118,  53, 101,  98,   1,   7}, {18, 108, 127, 80}, 0, 1, FX(12, 55, 40, 78), PAT(4)},
};

static const engine_t ENG_ELDER = {
    .name = "ELDER", .page_title = {"ELDER", "ENV"},
    .edit = {
        {"SPEC", F_PCT, 0, 127, 75, 0, 0}, {"DETN", F_PCT, 0, 127, 68, 0, 0},
        {"SUB",  F_PCT, 0, 127, 85, 0, 0}, {"DARK", F_PCT, 0, 127, 55, 0, 0},
        {"DECY", F_PCT, 0, 127, 110, 0, 0},{"ATCK", F_PCT, 0, 127, 75, 0, 0},
        {"GATE", F_ONOFF, 0, 1, 1, 0, 0},  {"TUNE", F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = ELDER_PRESETS, .npresets = NELEM(ELDER_PRESETS),
    .note_on = elder_note_on, .render = elder_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(elder_part_t),
};

typedef struct {
    uint32_t ph[NVOICE], sub_ph[NVOICE], arp_cnt;
    int32_t env[NVOICE], hold[NVOICE];
    uint8_t hold_c[NVOICE], arp_st;
} tiny_part_t;

static void tiny_note_on(track_t *t, voice_t *v) {
    tiny_part_t *s = (tiny_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE;
    s->ph[vi] = 0; s->sub_ph[vi] = 0; s->env[vi] = 32767; s->hold_c[vi] = 0;
}

static void tiny_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m) {
    tiny_part_t *s = (tiny_part_t *)ENG_MEM((uint32_t)(t - trk) % NPART);
    uint32_t vi = (uint32_t)(v - t->v) % NVOICE, i;
    uint32_t pwm = 0x10000000u + (uint32_t)t->p[P_E0] * 0x01C00000u;
    uint8_t clck = (uint8_t)(1 + (t->p[P_E1] >> 3));
    int32_t sub_a = t->p[P_E2] * 258, bite = 4096 + t->p[P_E3] * 130;
    int32_t dec_sh = 6 + ((127 - t->p[P_E4]) >> 4), arp_on = (t->p[P_E5] > 96);
    int32_t gate = t->p[P_E6], tune = t->p[P_E7] * 8;
    static const int32_t arp_semi[4] = {0, 3 << 8, 7 << 8, 12 << 8};
    if (arp_on && ++s->arp_cnt > (uint32_t)(180 - arp_on)) {
        s->arp_cnt = 0; s->arp_st = (uint8_t)((s->arp_st + 1u) & 3u);
    }
    int32_t pitch = (m->pitch16 + tune) + (arp_on ? (arp_semi[s->arp_st] >> 4) : 0);
    uint32_t inc = pitch_inc(clamp(pitch, 0, 127 << 4));
    for (i = 0; i < n; i++) {
        int32_t e = s->env[vi];
        if (gate && v->gate) { if (e < 26000) e = 26000; }
        else { e -= (e >> dec_sh) + 1; if (e <= 0) { e = 0; v->active = 0; } }
        s->env[vi] = e;
        if (++s->hold_c[vi] >= clck) {
            s->hold_c[vi] = 0;
            int32_t sq = s->ph[vi] < pwm ? 24000 : -24000;
            int32_t sub = (s->sub_ph[vi] & 0x80000000u) ? 20000 : -20000;
            int32_t step4 = ((int32_t)((s->ph[vi] >> 28) & 15u) - 8) * 3200;
            int32_t mix = ((sq + step4) >> 1) + mulq15(sub, sub_a);
            s->hold[vi] = softclip((mix * bite) >> 12);
        }
        out[i] = mulq15(s->hold[vi], e);
        s->ph[vi] += inc; s->sub_ph[vi] += (inc >> 1);
    }
}
static const preset_t TINY_PRESETS[] = {
    {"TINY 8BIT", { 64,  28,  75,  60,  55,   0, 1,   0}, {0, 88, 120, 40}, 0, 1, FX(15, 15, 25, 25), PAT(6)},
    {"CHIP BASS", { 32,  16, 127,  80,  62,   0, 1, -12}, {0, 90, 120, 45}, 0, 1, FX(25, 0, 0, 15), PAT(2)},
    {"ARCADE",    { 85,  42,  60,  75,  68,  95, 1,   0}, {0, 92, 127, 45}, 0, 1, FX(10, 20, 30, 35), PAT(7)},
    {"PWM LEAD",  { 24,   8,  85,  65,  82,   0, 1,   0}, {0, 90, 127, 50}, 0, 1, FX(20, 35, 30, 40), PAT(6)},
    {"GAMEBOY",   { 48,  36,  90,  85,  50,  80, 1,  12}, {0, 88, 120, 35}, 0, 1, FX(18, 10, 20, 25), PAT(7)},
    {"LASER",     {110,  64,  30,  95,  32, 120, 0,  19}, {0, 85, 115, 30}, 0, 1, FX(25, 20, 35, 30), PAT(12)},
    {"RETRO ARP", { 72,  24,  70,  70,  74, 110, 1,   0}, {0, 92, 127, 50}, 0, 1, FX(15, 25, 35, 40), PAT(7)},
    {"SID BASS",  { 40,  40, 127, 105,  60,  50, 1, -12}, {0, 85, 115, 40}, 0, 1, FX(35, 15, 20, 30), PAT(2)},
    {"CHIP ACID", { 74, 112,  92,  88,  78,   0,   0,   0}, {0, 74, 127, 24}, 0, 1, FX(40, 15, 0, 18), PAT(0)},
    {"TNY CIGN ", { 98,  14,  63,  57,  75,  60,   0,  19}, {0, 92, 127, 55}, 0, 1, FX(8, 35, 40, 55), PAT(7)},
};

static const engine_t ENG_TINY = {
    .name = "TINY", .page_title = {"TINY", "ENV"},
    .edit = {
        {"WAVE", F_PCT, 0, 127, 64, 0, 0}, {"CLCK", F_PCT, 0, 127, 28, 0, 0},
        {"SUB",  F_PCT, 0, 127, 75, 0, 0}, {"BITE", F_PCT, 0, 127, 60, 0, 0},
        {"DECY", F_PCT, 0, 127, 55, 0, 0}, {"ARP",  F_PCT, 0, 127,  0, 0, 0},
        {"GATE", F_ONOFF, 0, 1, 1, 0, 0},  {"TUNE", F_BIPCT, -64, 63, 0, 0, 0},
    },
    .presets = TINY_PRESETS, .npresets = NELEM(TINY_PRESETS),
    .note_on = tiny_note_on, .render = tiny_render,
    .knob = {P_E0, P_E1, P_E2, P_E3}, .poly = 1, .mem = sizeof(tiny_part_t),
};

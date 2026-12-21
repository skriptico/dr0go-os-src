/* SPDX-License-Identifier: MIT */
/* BIAS: six-oscillator percussion voice (100demons/bias) wrapped for Felucca. */

#define BIAS_HOST
static char *bias_voice0;
#define knob bias_knob
#include "bias/bias.c"
#undef knob

static uint8_t bias_voices_buf[NPART * CYC_VSTRIDE] __attribute__((aligned(4)));

typedef struct {
    uint8_t pbuf[0x44] __attribute__((aligned(4)));
    uint8_t trig_pending;
    uint8_t prev_gate;
} bias_part_t;

ENG_MEM_FITS("BIAS", sizeof(bias_part_t));

static inline bias_part_t *bias_part(const track_t *t)
{
    uint32_t p = (uint32_t)(t - trk);
    return (bias_part_t *)ENG_MEM(p < NPART ? p : 0u);
}

static void bias_eng_note_on(track_t *t, voice_t *v)
{
    bias_part_t *bp = bias_part(t);
    (void)v;
    bp->trig_pending = 1;
}

static void bias_eng_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    uint32_t p = (uint32_t)(t - trk);
    bias_part_t *bp = bias_part(t);
    char *vb;
    uint8_t *pb = bp->pbuf;
    s32 tmp[32];
    uint32_t i, frames = n < 32u ? n : 32u;
    int32_t pitch_q16, fine_val, harm, morph, spread, fold, decay, punch, gate_on;
    int32_t a, da;

    if (p >= NPART)
        return;

    bias_voice0 = (char *)bias_voices_buf;
    vb = bias_voice0 + p * CYC_VSTRIDE;

    harm    = clamp(t->p[P_E0], 0, 127);
    morph   = clamp((t->p[P_E1] << 8) + m->shape - (64 << 8), 0, 127 << 8) >> 8;
    spread  = clamp(t->p[P_E2], 0, 127);
    fold    = clamp((t->p[P_E3] << 8) + m->cutoff - (64 << 8), 0, 127 << 8) >> 8;
    decay   = clamp(t->p[P_E4], 0, 127);
    punch   = t->p[P_E5] ? 1 : 0;
    gate_on = (t->p[P_E6] && v->gate) ? 1 : 0;

    pitch_q16 = m->pitch16 << 12;
    fine_val  = clamp(64 + t->p[P_E7], 0, 127);

    *(s32 *)(vb + 0x34) = 0;
    *(s32 *)(vb + 0x38) = bp->trig_pending ? 1 : 0;
    *(s32 *)(vb + 0x3c) = (!v->gate && bp->prev_gate) ? 1 : 0;
    bp->trig_pending = 0;
    bp->prev_gate = v->gate;

    *(s16 *)(pb + 0x14) = (s16)(64 << 8);
    *(s16 *)(pb + 0x16) = (s16)(harm << 8);
    *(s16 *)(pb + 0x18) = (s16)(morph << 8);
    *(s16 *)(pb + 0x1a) = (s16)(spread << 8);
    *(s16 *)(pb + 0x1c) = (s16)(fold << 8);
    *(s16 *)(pb + 0x1e) = (s16)(punch ? (1 << 8) : 0);
    *(s16 *)(pb + 0x20) = (s16)(gate_on ? (1 << 8) : 0);
    *(s16 *)(pb + 0x22) = (s16)(fine_val << 8);
    pb[0x24] = (uint8_t)decay;

    bias_update((s32)pitch_q16, vb, (const char *)pb);

    bias_trk[p].harm   = bias_knob(harm << 8);
    bias_trk[p].morph  = bias_knob(morph << 8);
    bias_trk[p].spread = bias_knob(spread << 8);
    bias_trk[p].fold   = bias_knob(fold << 8);

    bias_render(tmp, vb);

    a = mulq15(m->amp0, VOICE_FS);
    da = (mulq15(m->amp1, VOICE_FS) - a) >> 5;
    for (i = 0; i < frames; i++) {
        int32_t s = soft_knee(tmp[i] >> 12, 30000);
        a += da;
        out[i] += (s * a) >> 15;
    }
}

/* {HARM, MRPH, SPRD, FOLD, DECY, LIQD, GATE, TUNE} */
static const preset_t BIAS_PRESETS[] = {
{"BIA KICK",  { 18,   0,   0,  42,  42, 1, 0,   0}, {0, 90, 127, 45}, 0, 1, FX(18, 0, 0, 10), PAT(12)},
    {"IND KICK",  { 62,  35,  48,  88,  50, 1, 0,  -5}, {0, 85, 110, 40}, 0, 1, FX(35, 0, 10, 15), PAT(12)},
    {"BIA SNARE", { 88,  45,  78,  62,  44, 1, 0,  12}, {0, 90, 127, 45}, 0, 1, FX(12, 0, 15, 25), PAT(12)},
    {"CRSH SNR",  {112,  82, 118,  98,  56, 1, 0,  17}, {0, 80,  95, 35}, 0, 1, FX(30, 0, 25, 35), PAT(12)},
    {"BIA HAT",   {127, 110, 127, 108,  16, 0, 0,  36}, {0, 40,   0, 25}, 0, 1, FX(0, 0, 10, 20), PAT(12)},
    {"OPEN HAT",  {124, 102, 122, 115,  54, 0, 0,  31}, {0, 55,  20, 30}, 0, 1, FX(10, 15, 20, 25), PAT(12)},
    {"BIA METAL", {115,  95, 110,  88,  55, 0, 0,  24}, {0, 95, 127, 55}, 0, 1, FX(0, 20, 30, 40), PAT(7)},
    {"ZAP PERC",  { 35,  75,  40,  72,  24, 1, 0,  29}, {0, 95, 127, 30}, 0, 1, FX(15, 25, 35, 20), PAT(12)},
    {"BIA ACID",  { 70,  85,  12,  95,  52, 1, 1,   0}, {0, 80,  90, 35}, 0, 1, FX(25, 15, 30, 25), PAT(1)},
    {"ACID SQCH", { 92, 105,  24, 118,  46, 1, 1,   0}, {0, 65,  75, 25}, 0, 1, FX(40, 20, 35, 30), PAT(1)},
    {"BIA BASS",  { 50,  64,  15,  65,  68, 1, 1, -12}, {0, 95, 127, 45}, 0, 1, FX(20, 0, 0, 10), PAT(2)},
    {"SUB FOLD",  { 12,  22,   5,  84,  76, 1, 1, -24}, {0, 90, 120, 50}, 0, 1, FX(28, 0, 0, 15), PAT(8)},
    {"BIA TOM",   { 45,  25,  30,  48,  50, 1, 0,   5}, {0, 90, 127, 45}, 0, 1, FX(10, 0, 15, 20), PAT(12)},
    {"FM BELL",   { 96,  18,  84,  42,  78, 0, 0,  19}, {0, 95, 127, 65}, 0, 1, FX(0, 35, 45, 50), PAT(7)},
    {"GLITCH FM", {120, 122,  96, 124,  38, 1, 0,  14}, {0, 75,  85, 30}, 0, 1, FX(35, 30, 40, 35), PAT(13)},
    {"BIA DRONE", {105,  72,  65, 102, 127, 0, 1, -12}, {35, 110, 127, 85}, 0, 1, FX(15, 45, 40, 65), PAT(5)},
    {"BIA II   ", {  0,   9,   0,  64,  48,   0,   0, -12}, {0, 90, 127, 45}, 0, 1, FX(18, 0, 0, 10), PAT(12)},
    {"BIA X    ", { 59,  16,  58,  82,  73,   8,   0,   2}, {0, 85, 110, 40}, 0, 1, FX(35, 0, 10, 15), PAT(12)},
    {"BIA DARK ", {102,  43,  60,  73,  39,  25,   0,   0}, {0, 90, 127, 45}, 0, 1, FX(12, 0, 15, 25), PAT(12)},
    {"BIA RAW  ", { 98,  97, 117,  81,  68,   0,   0,  24}, {0, 80,  95, 35}, 0, 1, FX(30, 0, 25, 35), PAT(12)},
    {"BIA ACID ", {127,  97, 127, 108,   0,  13,   0,  24}, {0, 40,   0, 25}, 0, 1, FX(0, 0, 10, 20), PAT(12)},
    {"BIA DEEP ", {127, 106, 110, 127,  55,   0,   0,  24}, {0, 55,  20, 30}, 0, 1, FX(10, 15, 20, 25), PAT(12)},
    {"BIA HARD ", {107, 116, 115,  77,  73,   2,   0,  12}, {0, 95, 127, 55}, 0, 1, FX(0, 20, 30, 40), PAT(7)},
    {"BIA MUT  ", { 44,  68,  62,  78,  14,  20,   0,  24}, {0, 95, 127, 30}, 0, 1, FX(15, 25, 35, 20), PAT(12)},
    {"BIA WILD ", { 51,  95,   6, 118,  59,   0,   1, -12}, {0, 80,  90, 35}, 0, 1, FX(25, 15, 30, 25), PAT(1)},
    {"BIA SUB  ", { 90,  87,  35, 113,  70,   9,   1,   7}, {0, 65,  75, 25}, 0, 1, FX(40, 20, 35, 30), PAT(1)},
    {"BIA LIVE ", { 65,  63,   0,  77,  64,   0,   1, -24}, {0, 95, 127, 45}, 0, 1, FX(20, 0, 0, 10), PAT(2)},
    {"BIA GRIT ", {  0,  38,   5,  68,  89,   0,   1, -17}, {0, 90, 120, 50}, 0, 1, FX(28, 0, 0, 15), PAT(8)},
    {"BIA FLUX ", { 49,  13,  47,  49,  35,  15,   0,  -7}, {0, 90, 127, 45}, 0, 1, FX(10, 0, 15, 20), PAT(12)},
    {"BIA TUNE ", {117,  23,  73,  60,  80,   0,   0,  24}, {0, 95, 127, 65}, 0, 1, FX(0, 35, 45, 50), PAT(7)},
    {"BIA BITE ", {113, 127, 102, 114,  57,   4,   0,   2}, {0, 75,  85, 30}, 0, 1, FX(35, 30, 40, 35), PAT(13)},
    {"ACID RIOT", {112, 118,  84,  96,  64,   2,   0,   0}, {0, 78, 127, 25}, 0, 1, FX(35, 0, 0, 15), PAT(0)},
    {"303 SQUAT", { 96, 124,  72, 110,  48,   0,   0, -12}, {0, 68, 127, 20}, 0, 1, FX(45, 0, 0, 10), PAT(0)},
    {"TEKNO SAW", {122,  92, 108,  88,  90,   1,   0,   0}, {0, 85, 127, 30}, 0, 1, FX(55, 15, 0, 18), PAT(0)},
    {"SUB WORM ", { 46,  86,  60,  54, 118,   0,   0, -12}, {0, 95, 127, 45}, 0, 1, FX(25, 0, 0, 10), PAT(0)},
    {"SCREAM 95", {126, 127, 115, 120,  76,   3,   0,  12}, {0, 72, 127, 28}, 0, 1, FX(65, 20, 0, 22), PAT(0)},
    {"NOISE 303", {104, 122,  94, 105,  82,   4,   0,   0}, {0, 74, 127, 22}, 0, 1, FX(50, 0, 0, 15), PAT(0)},
    {"FREE PRTY", {118, 108,  98,  92,  70,   1,   0,   0}, {0, 80, 127, 26}, 0, 1, FX(40, 25, 0, 20), PAT(0)},
    {"HARDTEK B", { 88, 114, 102,  82, 112,   2,   0, -12}, {0, 76, 127, 24}, 0, 1, FX(60, 0, 0, 12), PAT(0)},
    {"BIA CIGN ", {115,  66,  88, 109, 118,  20,   1,  -5}, {35, 110, 127, 85}, 0, 1, FX(15, 45, 40, 65), PAT(5)},
};

static const engine_t ENG_BIAS = {
    .name = "BIAS",
    .page_title = {"TONE", "ENV"},
    .edit = {
        {"HARM", F_PCT,    0, 127, 40, 0, 0},
        {"MRPH", F_PCT,    0, 127,  0, 0, 0},
        {"SPRD", F_PCT,    0, 127,  0, 0, 0},
        {"FOLD", F_PCT,    0, 127, 30, 0, 0},
        {"DECY", F_PCT,    0, 127, 45, 0, 0},
        {"LIQD", F_ONOFF,  0,   1,  1, 0, 0},
        {"GATE", F_ONOFF,  0,   1,  0, 0, 0},
        {"TUNE", F_BIPCT, -64, 63,  0, 0, 0},
    },
    .presets = BIAS_PRESETS,
    .npresets = NELEM(BIAS_PRESETS),
    .note_on = bias_eng_note_on,
    .render = bias_eng_render,
    .knob = {P_E0, P_E1, P_E2, P_E3},
    .poly = 1,
    .mem = sizeof(bias_part_t),
};

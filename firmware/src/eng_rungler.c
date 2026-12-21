/* SPDX-License-Identifier: GPL-3.0-only */
/* RUNGLER: Rob Hordijk Benjolin-inspired dual-oscillator chaotic shift-register synth in pure fixed-point C. */

typedef struct {
    uint32_t ph1;
    uint32_t ph2;
    uint32_t sr;
    uint32_t prev_clk;
    int32_t  dac;
    int32_t  env;
    int32_t  lp;
    int32_t  bp;
    uint32_t rng;
} rungler_part_t;

ENG_MEM_FITS("RUNGLER", sizeof(rungler_part_t));

static inline rungler_part_t *rungler_part(const track_t *t)
{
    uint32_t p = (uint32_t)(t - trk);
    return (rungler_part_t *)ENG_MEM(p < NPART ? p : 0u);
}

static void rungler_note_on(track_t *t, voice_t *v)
{
    rungler_part_t *rp = rungler_part(t);
    (void)v;
    rp->env = 32767;
    if (!rp->sr) {
        rp->rng = rp->rng ? rp->rng : 0xACE1u;
        rp->rng = rp->rng * 1664525u + 1013904223u;
        rp->sr = (rp->rng >> 24) | 0x15u;
    }
}

static void rungler_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    rungler_part_t *rp = rungler_part(t);
    uint32_t i, frames = n < 32u ? n : 32u;
    int32_t rate  = clamp(t->p[P_E0], 0, 127);
    int32_t loop  = clamp((t->p[P_E1] << 8) + m->shape - (64 << 8), 0, 127 << 8) >> 8;
    int32_t xmod  = clamp(t->p[P_E2], 0, 127);
    int32_t filt  = clamp((t->p[P_E3] << 8) + m->cutoff - (64 << 8), 0, 127 << 8) >> 8;
    int32_t decy  = clamp(t->p[P_E4], 0, 127);
    int32_t reso  = clamp(t->p[P_E5], 0, 127);
    int32_t bits  = clamp(t->p[P_E6], 0, 127);
    int32_t tune  = clamp(t->p[P_E7], -64, 63);

    int32_t pitch16 = m->pitch16 + (tune << 2);
    uint32_t base_inc = pitch_inc(pitch16);
    /* Osc2 ratio: from sub-octave (0.25x) up to 8x chaotic audio rate */
    uint32_t ratio_q8 = (uint32_t)(64 + ((rate * rate) >> 3));
    uint32_t inc2_base = (uint32_t)(((uint64_t)base_inc * ratio_q8) >> 8);

    /* Decay per block of 32 samples */
    int32_t dec_step = (127 - decy);
    dec_step = 2 + ((dec_step * dec_step) >> 4);
    if (decy >= 126 && v->gate)
        dec_step = 0;

    /* SVF filter damping Q15 (high reso = low q) */
    int32_t q_damp = 30000 - (reso * 220);
    if (q_damp < 1800)
        q_damp = 1800;

    int32_t a = mulq15(m->amp0, VOICE_FS);
    int32_t da = (mulq15(m->amp1, VOICE_FS) - a) >> 5;

    uint32_t ph1 = rp->ph1;
    uint32_t ph2 = rp->ph2;
    uint32_t sr  = rp->sr ? rp->sr : 0x5Au;
    uint32_t prev_clk = rp->prev_clk;
    int32_t  dac = rp->dac;
    int32_t  lp  = rp->lp;
    int32_t  bp  = rp->bp;

    for (i = 0; i < frames; i++) {
        /* Triangle waves in -16384..+16383 */
        int32_t t1 = (int32_t)(ph1 >> 17) - 16384;
        int32_t tri1 = (t1 < 0 ? -t1 : t1) * 2 - 16384;

        int32_t t2 = (int32_t)(ph2 >> 17) - 16384;
        int32_t tri2 = (t2 < 0 ? -t2 : t2) * 2 - 16384;

        /* Cross-modulation + Rungler stepped CV into both oscillators */
        int32_t fm1 = ((tri2 * xmod) >> 7) + ((dac * xmod) >> 6);
        int32_t fm2 = ((tri1 * xmod) >> 7) - ((dac * xmod) >> 7);

        int32_t inc1 = (int32_t)base_inc + (int32_t)(((int64_t)base_inc * fm1) >> 14);
        int32_t inc2 = (int32_t)inc2_base + (int32_t)(((int64_t)inc2_base * fm2) >> 14);
        if (inc1 < 1024) inc1 = 1024;
        if (inc2 < 1024) inc2 = 1024;

        ph1 += (uint32_t)inc1;
        ph2 += (uint32_t)inc2;

        /* Shift register clocked on rising edge of Osc2 MSB */
        uint32_t clk = ph2 >> 31;
        if (clk && !prev_clk) {
            uint32_t data_bit = (ph1 >> 31) & 1u;
            uint32_t fb_bit = (sr >> 7) & 1u;
            uint32_t new_bit;
            if (loop >= 118) {
                /* Locked loop mode */
                new_bit = fb_bit;
            } else if (loop <= 10) {
                /* Pure chaotic XOR mode */
                new_bit = data_bit ^ fb_bit;
            } else {
                /* Probability blend between XOR chaos and locked loop */
                rp->rng = rp->rng * 1664525u + 1013904223u;
                uint32_t thresh = (uint32_t)loop << 25;
                new_bit = (rp->rng < thresh) ? fb_bit : (data_bit ^ fb_bit);
            }
            sr = ((sr << 1) | new_bit) & 0xFFu;
            /* 3-bit weighted Rungler DAC from top 3 bits (-16384..+16384) */
            int32_t raw_dac = (int32_t)(((sr >> 5) & 7u) * 4680u) - 16380;
            dac += ((raw_dac - dac) * (2048 + bits * 240)) >> 15;
        }
        prev_clk = clk;

        /* Benjolin PWM/Comparator + Triangle + Rungler mix */
        int32_t cmp = (tri1 > tri2) ? 14000 : -14000;
        int32_t sig = (tri1 >> 1) + (cmp >> 2) + ((dac * (32 + bits)) >> 8);
        sig = (sig * rp->env) >> 15;

        /* Rungler CV modulates the resonant filter cutoff */
        int32_t cut_mod = clamp(filt + ((dac * (16 + (xmod >> 1))) >> 13), 4, 127);
        int32_t f_q15 = 800 + ((cut_mod * cut_mod) << 1);
        if (f_q15 > 28000) f_q15 = 28000;

        /* State Variable Filter (Lowpass + Bandpass blend) */
        int32_t hp = sig - lp - ((bp * q_damp) >> 15);
        bp += (hp * f_q15) >> 15;
        lp += (bp * f_q15) >> 15;
        if (bp > 32000) bp = 32000; else if (bp < -32000) bp = -32000;
        if (lp > 32000) lp = 32000; else if (lp < -32000) lp = -32000;

        int32_t out_s = soft_knee(((lp + (bp >> 2)) * 5) >> 1, 31500);
        a += da;
        out[i] += (out_s * a) >> 15;
    }

    if (rp->env > dec_step)
        rp->env -= dec_step;
    else
        rp->env = 0;

    rp->ph1 = ph1;
    rp->ph2 = ph2;
    rp->sr  = sr;
    rp->prev_clk = prev_clk;
    rp->dac = dac;
    rp->lp  = lp;
    rp->bp  = bp;
}

/* {RATE, LOOP, XMOD, FILT, DECY, RESO, BITS, TUNE} */
static const preset_t RUNGLER_PRESETS[] = {
{"RNG CHAOS",  { 68,   0,  95,  88,  72,  85,  90,   0}, {0, 80, 110, 45}, 0, 1, FX(25, 20, 35, 30), PAT(13)},
    {"RNG LOOP",   { 48, 124,  62,  76,  84,  70, 110,   0}, {0, 90, 127, 45}, 0, 1, FX(15, 25, 30, 25), PAT(1)},
    {"RNG ACID",   { 64, 118,  45,  64,  62, 115,  80, -12}, {0, 75,  95, 35}, 0, 1, FX(35, 15, 25, 20), PAT(1)},
    {"RNG GLITCH", {112,  15, 120, 105,  42,  95, 127,  12}, {0, 85, 100, 30}, 0, 1, FX(30, 30, 45, 35), PAT(12)},
    {"RNG BASS",   { 32, 126,  38,  52,  78,  88,  65, -24}, {0, 95, 127, 45}, 0, 1, FX(28, 0, 10, 15), PAT(2)},
    {"RNG BELL",   { 94,  85,  82,  98,  86,  65,  50,  19}, {0, 95, 127, 65}, 0, 1, FX(10, 35, 45, 50), PAT(7)},
    {"RNG NOISE",  {127,   0, 127, 118,  64, 105, 127,  24}, {0, 90, 127, 50}, 0, 1, FX(40, 20, 40, 45), PAT(12)},
    {"RNG DRONE",  { 54,  40,  74,  68, 127,  92,  85, -12}, {35, 110, 127, 85}, 0, 1, FX(20, 45, 45, 65), PAT(5)},
    {"RNG KICK",   { 24, 110,  55,  46,  44, 112,  70, -24}, {0, 90, 127, 40}, 0, 1, FX(32, 0, 0, 10), PAT(12)},
    {"RNG ZAP",    { 88,  30,  92,  96,  22,  98,  85,  24}, {0, 95, 127, 30}, 0, 1, FX(20, 25, 35, 25), PAT(12)},
    {"RNG ALIEN",  {104,  50, 108,  92,  58, 118, 115,  14}, {0, 80, 100, 35}, 0, 1, FX(15, 35, 45, 40), PAT(13)},
    {"RNG CRUSH",  { 76,  95,  84,  82,  52,  78, 127,  -5}, {0, 85, 115, 40}, 0, 1, FX(38, 10, 20, 25), PAT(1)},
    {"RNG WOBBLE", { 40, 120,  68,  58,  92, 122,  95, -12}, {0, 80, 110, 35}, 0, 1, FX(30, 15, 25, 20), PAT(2)},
    {"RNG METAL",  {118,  70, 114, 110,  48,  82,  60,  31}, {0, 95, 127, 55}, 0, 1, FX(15, 25, 35, 35), PAT(7)},
    {"RNG STEP",   { 56, 127,  72,  84,  68,  90, 120,   7}, {0, 90, 127, 45}, 0, 1, FX(10, 30, 40, 30), PAT(13)},
    {"RNG DOOM",   { 28,  18, 112,  48, 115, 108, 110, -24}, {20, 105, 127, 75}, 0, 1, FX(45, 30, 40, 50), PAT(8)},
    {"RNG II   ", { 48,   9,  88, 110,  78,  75, 109, -12}, {0, 80, 110, 45}, 0, 1, FX(25, 20, 35, 30), PAT(13)},
    {"RNG X    ", { 45, 105,  72,  70, 107,  77, 101,   7}, {0, 90, 127, 45}, 0, 1, FX(15, 25, 30, 25), PAT(1)},
    {"RNG DARK ", { 78, 116,  27,  75,  57, 127,  88, -24}, {0, 75,  95, 35}, 0, 1, FX(35, 15, 25, 20), PAT(1)},
    {"RNG RAW  ", { 98,  30, 119,  88,  54,  91, 107,  19}, {0, 85, 100, 30}, 0, 1, FX(30, 30, 45, 35), PAT(12)},
    {"RNG ACID ", { 35, 113,  54,  52,  62, 101,  62, -24}, {0, 95, 127, 45}, 0, 1, FX(28, 0, 10, 15), PAT(2)},
    {"RNG DEEP ", {114,  89,  70, 115,  87,  50,  64,  24}, {0, 95, 127, 65}, 0, 1, FX(10, 35, 45, 50), PAT(7)},
    {"RNG HARD ", {119,  21, 127, 107,  82, 107, 113,  12}, {0, 90, 127, 50}, 0, 1, FX(40, 20, 40, 45), PAT(12)},
    {"RNG MUT  ", { 63,  33,  96,  74, 117, 111,  88,  -5}, {35, 110, 127, 85}, 0, 1, FX(20, 45, 45, 65), PAT(5)},
    {"RNG WILD ", {  5, 120,  49,  69,  51, 103,  90, -24}, {0, 90, 127, 40}, 0, 1, FX(32, 0, 0, 10), PAT(12)},
    {"RNG SUB  ", { 86,  12, 103,  91,  46, 106,  77,  24}, {0, 95, 127, 30}, 0, 1, FX(20, 25, 35, 25), PAT(12)},
    {"RNG LIVE ", {119,  49,  91, 104,  54,  98, 124,   2}, {0, 80, 100, 35}, 0, 1, FX(15, 35, 45, 40), PAT(13)},
    {"RNG GRIT ", { 63, 111,  84,  66,  65,  75, 108,   2}, {0, 85, 115, 40}, 0, 1, FX(38, 10, 20, 25), PAT(1)},
    {"RNG FLUX ", { 44, 108,  85,  59,  77, 127,  93, -24}, {0, 80, 110, 35}, 0, 1, FX(30, 15, 25, 20), PAT(2)},
    {"RNG TUNE ", {127,  75, 103, 127,  50,  68,  75,  24}, {0, 95, 127, 55}, 0, 1, FX(15, 25, 35, 35), PAT(7)},
    {"RNG BITE ", { 49, 127,  78,  74,  87,  93, 107,  -5}, {0, 90, 127, 45}, 0, 1, FX(10, 30, 40, 30), PAT(13)},
    {"CHAOS REG", {110,  96, 118,  84,  62,  74,  90,   0}, {0, 82, 127, 30}, 0, 1, FX(30, 15, 0, 20), PAT(0)},
    {"BEND WIRE", { 84, 122,  94, 112,  48,  92, 110, -12}, {0, 76, 127, 25}, 0, 1, FX(45, 0, 0, 15), PAT(0)},
    {"GLITCH FM", {124,  88, 127,  68,  86, 118,  64,  12}, {0, 64, 110, 22}, 0, 1, FX(35, 20, 0, 25), PAT(0)},
    {"ALIEN MOD", { 66, 108,  82,  96,  74,  88, 120,   0}, {10, 92, 127, 45}, 0, 1, FX(20, 30, 0, 30), PAT(0)},
    {"CIRCUIT X", {116, 114, 104, 122,  58, 102,  82,  -5}, {0, 78, 127, 28}, 0, 1, FX(50, 0, 0, 18), PAT(0)},
    {"BIT STORM", { 92, 127, 112,  76,  94, 124,  98,   7}, {0, 70, 120, 24}, 0, 1, FX(55, 10, 0, 20), PAT(0)},
    {"DATA ROT ", { 52,  94, 120, 108, 110,  84,  76, -12}, {0, 88, 127, 35}, 0, 1, FX(40, 25, 0, 22), PAT(0)},
    {"CYBER RNG", {102, 106,  90,  90,  68,  96, 104,   0}, {0, 80, 127, 32}, 0, 1, FX(35, 20, 0, 25), PAT(0)},
    {"RNG CIGN ", { 38,  12, 127,  55, 106, 127, 114, -17}, {20, 105, 127, 75}, 0, 1, FX(45, 30, 40, 50), PAT(8)},
};

static const engine_t ENG_RUNGLER = {
    .name = "RUNGLER",
    .page_title = {"CHAOS", "ENV"},
    .edit = {
        {"RATE", F_PCT,    0, 127, 64, 0, 0},
        {"LOOP", F_PCT,    0, 127, 20, 0, 0},
        {"XMOD", F_PCT,    0, 127, 80, 0, 0},
        {"FILT", F_PCT,    0, 127, 85, 0, 0},
        {"DECY", F_PCT,    0, 127, 75, 0, 0},
        {"RESO", F_PCT,    0, 127, 85, 0, 0},
        {"BITS", F_PCT,    0, 127, 90, 0, 0},
        {"TUNE", F_BIPCT, -64, 63,  0, 0, 0},
    },
    .presets = RUNGLER_PRESETS,
    .npresets = NELEM(RUNGLER_PRESETS),
    .note_on = rungler_note_on,
    .render = rungler_render,
    .knob = {P_E0, P_E1, P_E2, P_E3},
    .poly = 1,
    .mem = sizeof(rungler_part_t),
};

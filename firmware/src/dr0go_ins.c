/* DR0GO-OS Custom Insert FX: COMP, RING, DEST, EQ3 (LOW/MID/HIGH), GEQ (5-Band Graphic), SUBH (Sub-Octaver) */
static __attribute__((noinline)) void ins_dr0go(ins_t *s, const track_t *t, int32_t *b, uint32_t n, int32_t tw)
{
    uint32_t i;
    int32_t a = clamp(t->p[P_IA], 0, 127);
    int32_t bp = clamp(t->p[P_IB], 0, 127);
    int32_t c = clamp(t->p[P_IC], 0, 127);

    if (s->type == IT_COMP) {
        int32_t thresh = 30000 - a * 210;
        int32_t rel_sh = 5 + ((127 - bp) >> 4);
        int32_t makeup = 4096 + c * 64;
        int32_t env = s->lp1;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            int32_t ax = x < 0 ? -x : x;
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            if (ax > env)
                env += (ax - env) >> 2;
            else
                env -= (env - ax) >> rel_sh;
            int32_t g_q12 = 4096;
            if (env > thresh && env > 0) {
                int32_t target = thresh + ((env - thresh) >> 3);
                g_q12 = (target << 12) / env;
            }
            int32_t y = (x * g_q12) >> 12;
            y = softclip((y * makeup) >> 12);
            b[i] = pf_mix(x, y, s->w);
        }
        s->lp1 = env;
    } else if (s->type == IT_RING) {
        uint32_t inc = (uint32_t)(300000u + (uint32_t)a * (uint32_t)a * 6500u);
        int32_t fm_amt = bp * 420;
        int32_t lpk = 2000 + c * 480;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            int32_t car = osc_sine(s->ph + (uint32_t)(x * fm_amt));
            int32_t y = (x * car) >> 14;
            y = softclip(y);
            s->lp1 += ((y - s->lp1) * lpk) >> 16;
            b[i] = pf_mix(x, s->lp1, s->w);
            s->ph += inc;
        }
    } else if (s->type == IT_DEST) {
        int32_t drv = 4096 + a * 180;
        int32_t rect_mix = bp * 258;
        uint8_t hold_n = (uint8_t)(1 + (c >> 3));
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            if (++s->cnt >= hold_n) {
                s->cnt = 0;
                int32_t d = (x * drv) >> 12;
                if (d > 24000) d = 48000 - d;
                if (d < -24000) d = -48000 - d;
                if (d > 24000) d = 48000 - d;
                if (d < -24000) d = -48000 - d;
                int32_t ax = d < 0 ? -d : d;
                int32_t y = d + (((ax - (d >> 1)) * rect_mix) >> 15);
                s->hold = softclip(y);
            }
            b[i] = pf_mix(x, s->hold, s->w);
        }
    } else if (s->type == IT_EQ3) {
        int32_t g_lo = (a - 64) * 380;
        int32_t g_md = (bp - 64) * 340;
        int32_t g_hi = (c - 64) * 380;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            s->lp1 += ((x - s->lp1) * 1550) >> 16;
            s->lp2 += ((x - s->lp2) * 14500) >> 16;
            int32_t lo = s->lp1;
            int32_t md = s->lp2 - s->lp1;
            int32_t hi = x - s->lp2;
            int32_t y = x + ((lo * g_lo) >> 14) + ((md * g_md) >> 14) + ((hi * g_hi) >> 14);
            b[i] = pf_mix(x, softclip(y), s->w);
        }
    } else if (s->type == IT_GEQ) {
        int32_t tilt = (a - 64) * 320;
        static const int32_t fk[5] = {820, 2400, 7400, 21000, 44000};
        uint32_t band = (uint32_t)bp * 5u / 128u;
        if (band > 4u) band = 4u;
        int32_t k_sel = fk[band];
        int32_t k_prev = band > 0u ? fk[band - 1u] : 220;
        int32_t g_band = (c - 64) * 440;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            s->lp1 += ((x - s->lp1) * k_prev) >> 16;
            s->lp2 += ((x - s->lp2) * k_sel) >> 16;
            int32_t bp_sig = s->lp2 - s->lp1;
            int32_t lo_tilt = s->lp1;
            int32_t hi_tilt = x - s->lp2;
            int32_t y = x + ((bp_sig * g_band) >> 14) + (((hi_tilt - lo_tilt) * tilt) >> 15);
            b[i] = pf_mix(x, softclip(y), s->w);
        }
    } else if (s->type == IT_ACID) {
        /* 4-Pole Resonant Acid Ladder Filter (24dB/oct) with screaming resonance & drive */
        uint32_t ua = (uint32_t)a;
        int32_t f = 420 + (int32_t)((ua * ua * 46000u) >> 14);
        if (f > 54000) f = 54000;
        int32_t res_q12 = (bp * 4600) >> 7;
        int32_t drv = 4096 + c * 150;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            int32_t xin = softclip((x * drv) >> 12);
            int32_t fb_sig = softclip((s->dc * res_q12) >> 12);
            int32_t u = clamp(xin - fb_sig, -32767, 32767);
            s->lp1 += ((u - s->lp1) * f) >> 16;
            s->lp2 += ((s->lp1 - s->lp2) * f) >> 16;
            s->fb  += ((s->lp2 - s->fb)  * f) >> 16;
            s->dc  += ((s->fb  - s->dc)  * f) >> 16;
            int32_t y = softclip((s->dc * (4096 + (bp * 24))) >> 12);
            b[i] = pf_mix(x, y, s->w);
        }
    } else if (s->type == IT_GRAIN) {
        /* GRAIN: Dual-Tap Overlapping Granular Particle Cloud (2048-sample buffer, ~46ms) */
        uint32_t glen = 256u + ((uint32_t)a * 1664u >> 7); /* 256..1920 samples (~6..44ms) */
        uint32_t half = glen >> 1;
        if (!half) half = 1u;
        uint32_t rate_q8 = (bp < 28) ? 128u : (bp < 56) ? 256u : (bp < 88) ? 384u : 512u;
        int32_t rev_dir = (bp >= 108) ? -1 : 1;
        int32_t fbk = (c * 28500) >> 7;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);

            /* Grano A */
            uint32_t pos1 = (s->ph >> 8) % glen;
            int32_t win1 = (pos1 < half) ? (int32_t)((pos1 << 15) / half)
                                         : (int32_t)(((glen - pos1) << 15) / half);
            int32_t off1 = rev_dir > 0 ? (int32_t)pos1 : (int32_t)(glen - 1u - pos1);
            uint32_t ridx1 = (uint32_t)((int32_t)s->wp - 1 - off1) & (IL_LEN - 1u);
            int32_t g1 = mulq15((int32_t)s->line[ridx1] << 3, win1);

            /* Grano B sfalsato di mezza finestra per nuvola continua e densa */
            uint32_t pos2 = (pos1 + half) % glen;
            int32_t win2 = (pos2 < half) ? (int32_t)((pos2 << 15) / half)
                                         : (int32_t)(((glen - pos2) << 15) / half);
            int32_t off2 = rev_dir > 0 ? (int32_t)pos2 : (int32_t)(glen - 1u - pos2);
            uint32_t ridx2 = (uint32_t)((int32_t)s->wp - 1 - off2 - (int32_t)half) & (IL_LEN - 1u);
            int32_t g2 = mulq15((int32_t)s->line[ridx2] << 3, win2);

            int32_t g_sum = g1 + g2;
            s->line[s->wp] = (int16_t)clamp((x >> 2) + softclip(mulq15(g_sum >> 2, fbk)), -32767, 32767);
            s->wp = (uint16_t)((s->wp + 1u) & (IL_LEN - 1u));
            s->ph += rate_q8;
            int32_t y = softclip((x >> 1) + g_sum);
            b[i] = pf_mix(x, y, s->w);
        }
    } else {
        int32_t sub_lvl = a * 260;
        int32_t lpk = 700 + bp * 95;
        int32_t grit = 4096 + c * 96;
        for (i = 0; i < n; i++) {
            int32_t x = b[i];
            s->w += clamp(tw - s->w, -SL_SLOPE, SL_SLOPE);
            uint8_t sign_now = x >= 0 ? 1u : 0u;
            if (sign_now && !(s->cnt & 1u))
                s->cnt ^= 2u;
            s->cnt = (uint8_t)((s->cnt & 2u) | sign_now);
            int32_t env = x < 0 ? -x : x;
            int32_t sub_raw = (s->cnt & 2u) ? env : -env;
            s->lp1 += ((sub_raw - s->lp1) * lpk) >> 16;
            int32_t sub_sat = softclip((s->lp1 * grit) >> 12);
            int32_t y = softclip(x + ((sub_sat * sub_lvl) >> 15));
            b[i] = pf_mix(x, y, s->w);
        }
    }
}


/* DR0GO-OS: Universal Sound Scramble (ARP) & Pattern Create/Evolve (ENV) + Reactive OLED Bg */


static uint32_t dr0go_rng(uint32_t *s) {
    *s ^= fm1_ms * 2654435761u + 0x9E3779B9u;
    *s = *s * 1664525u + 1013904223u;
    return *s;
}

static void dr0go_scramble(void) {
    static uint32_t seed = 0x1337BEEFu;
    track_t *dt = TSEL;
    uint32_t eng = dt->eng_req % NENGINES;
    uint32_t r = dr0go_rng(&seed);
    dr0go_bg_mode = (uint8_t)((dr0go_bg_mode + 1u) % 5u);
    dr0go_glitch_until = fm1_ms + 130u;
    dr0go_glitch_until = fm1_ms + 130u;
    ui.force = 1;
    if (eng == ENGI_DRUM) {
        static const uint8_t kits[9] = {DK_STD, DK_80, DK_10, DK_66, DK_55, DK_77, DK_DEEP, DK_TIGHT, DK_PERC};
        uint8_t kit = kits[(r >> 24) % 9u];
        r = dr0go_rng(&seed);
        dt->p[P_E0] = kit;
        dt->p[P_E1] = (int16_t)(28 + ((r >> 24) % 72));
        dt->p[P_E2] = (int16_t)(10 + ((r >> 16) % 115));
        dt->p[P_E3] = (int16_t)(18 + ((r >> 8) % 96));
        r = dr0go_rng(&seed);
        dt->p[P_E4] = (int16_t)(15 + ((r >> 24) % 112));
        dt->p[P_E6] = (int16_t)(r & 1);
        dt->p[P_E7] = (int16_t)(25 + ((r >> 16) % 103));
        dt->p[P_DIST] = (int16_t)((r >> 8) % 75);
        char msg[24];
        const char *kn = N_DRUM_KIT[kit], *pre = "SCRAMBLE ";
        uint32_t j = 0, k = 0, dv = (uint32_t)dt->p[P_E7];
        while (pre[k] && j < 22) msg[j++] = pre[k++];
        k = 0;
        while (kn[k] && j < 18) msg[j++] = kn[k++];
        msg[j++] = ' '; msg[j++] = 'D';
        if (dv >= 100) msg[j++] = (char)('0' + (dv / 100) % 10);
        if (dv >= 10)  msg[j++] = (char)('0' + (dv / 10) % 10);
        msg[j++] = (char)('0' + dv % 10);
        msg[j] = 0;
        dr0go_modal_say("SCRAMBLE", msg);
    } else if (eng == ENGI_BIAS) {
        dt->p[P_E0] = (int16_t)((r >> 24) & 127);
        dt->p[P_E1] = (int16_t)((r >> 16) & 127);
        dt->p[P_E2] = (int16_t)((r >> 8) & 127);
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)(20 + ((r >> 24) % 108));
        dt->p[P_E4] = (int16_t)(24 + ((r >> 16) % 92));
        dt->p[P_E5] = (int16_t)((r >> 8) % 115);
        r = dr0go_rng(&seed);
        dt->p[P_E6] = (int16_t)(r & 1);
        dt->p[P_DIST] = (int16_t)((r >> 16) % 65);
        dr0go_modal_say("CINGHIALE", "SCRAMBLE BIAS");
    } else if (eng == ENGI_KICK) {
        dt->p[P_E0] = (int16_t)(75 + ((r >> 24) % 53));
        dt->p[P_E1] = (int16_t)(85 + ((r >> 16) % 43));
        dt->p[P_E2] = (int16_t)(65 + ((r >> 8) % 63));
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)(40 + ((r >> 24) % 88));
        dt->p[P_E4] = (int16_t)(42 + ((r >> 16) % 65));
        dt->p[P_E5] = (int16_t)(35 + ((r >> 8) % 93));
        r = dr0go_rng(&seed);
        dt->p[P_E6] = (int16_t)((r >> 24) & 127);
        dt->p[P_DIST] = (int16_t)(15 + ((r >> 16) % 65));
        dr0go_modal_say("CINGHIALE", "SCRAMBLE KICK");
    } else if (eng == ENGI_SNARE) {
        dt->p[P_E0] = (int16_t)(30 + ((r >> 24) % 98));
        dt->p[P_E1] = (int16_t)(35 + ((r >> 16) % 93));
        dt->p[P_E2] = (int16_t)(65 + ((r >> 8) % 63));
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)((r >> 24) & 127);
        dt->p[P_E4] = (int16_t)(36 + ((r >> 16) % 52));
        dt->p[P_E5] = (int16_t)(55 + ((r >> 8) % 73));
        r = dr0go_rng(&seed);
        dt->p[P_E6] = (int16_t)(40 + ((r >> 24) % 88));
        dt->p[P_DIST] = (int16_t)(20 + ((r >> 16) % 65));
        dr0go_modal_say("CINGHIALE", "SCRAMBLE SNARE");
    } else if (eng == ENGI_CLAP || eng == ENGI_HIHAT || eng == ENGI_CHORD) {
        dt->p[P_E0] = (int16_t)((r >> 24) & 127);
        dt->p[P_E1] = (int16_t)(20 + ((r >> 16) % 90));
        dt->p[P_E2] = (int16_t)(20 + ((r >> 8) % 108));
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)(30 + ((r >> 24) % 98));
        dt->p[P_E4] = (int16_t)(25 + ((r >> 16) % 95));
        dt->p[P_E5] = (int16_t)(55 + ((r >> 8) % 73));
        dt->p[P_DIST] = (int16_t)(15 + ((r >> 16) % 60));
        dr0go_modal_say("CINGHIALE", ENGINES[eng]->name);
    } else if (eng == ENGI_FERAL) {
        dt->p[P_E0] = (int16_t)(12 + ((r >> 24) % 68));   /* WILD controllato */
        dt->p[P_E1] = (int16_t)(10 + ((r >> 16) % 72));   /* FOLD musicale */
        dt->p[P_E2] = (int16_t)(18 + ((r >> 8) % 84));    /* SYNC */
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)(32 + ((r >> 24) % 82));   /* FILT */
        dt->p[P_E4] = (int16_t)(22 + ((r >> 16) % 76));   /* DECY */
        dt->p[P_E5] = (int16_t)(20 + ((r >> 8) % 62));    /* RESO senza auto-oscillazione estrema */
        r = dr0go_rng(&seed);
        dt->p[P_E6] = (int16_t)(12 + ((r >> 24) % 58));   /* GRIT bilanciato */
        dt->p[P_DIST] = (int16_t)((r >> 16) % 42);
        dr0go_modal_say("CINGHIALE", "SCRAMBLE FERAL");
    } else {
        dt->p[P_E0] = (int16_t)(16 + ((r >> 24) % 112));
        dt->p[P_E1] = (int16_t)((r >> 16) & 127);
        dt->p[P_E2] = (int16_t)(25 + ((r >> 8) % 103));
        r = dr0go_rng(&seed);
        dt->p[P_E3] = (int16_t)(35 + ((r >> 24) % 93));
        dt->p[P_E4] = (int16_t)(20 + ((r >> 16) % 85));
        dt->p[P_E5] = (int16_t)(30 + ((r >> 8) % 95));
        r = dr0go_rng(&seed);
        if (eng == ENGI_PUNCH || eng == ENGI_ELDER || eng == ENGI_TINY)
            dt->p[P_E6] = (int16_t)(r & 1);
        else
            dt->p[P_E6] = (int16_t)(20 + ((r >> 24) % 108));
        dt->p[P_DIST] = (int16_t)((r >> 16) % 60);
        dr0go_modal_say("CINGHIALE", ENGINES[eng]->name);
    }
}

static void dr0go_transpose(int32_t semi) {
    track_t *dt = TSEL;
    uint32_t eng = dt->eng_req % NENGINES;
    uint32_t i;
    int32_t moved = 0;
    if (eng == ENGI_DRUM) {
        int32_t dir = semi > 0 ? 1 : -1;
        for (i = 0; i < NSTEP; i++) {
            uint8_t h = dt->step[i].hit, a = dt->step[i].acc;
            if (h) {
                moved = 1;
                if (dir > 0) {
                    dt->step[i].hit = (uint8_t)(((h << 1) | (h >> 7)) & 0xFFu);
                    dt->step[i].acc = (uint8_t)(((a << 1) | (a >> 7)) & 0xFFu);
                } else {
                    dt->step[i].hit = (uint8_t)(((h >> 1) | (h << 7)) & 0xFFu);
                    dt->step[i].acc = (uint8_t)(((a >> 1) | (a << 7)) & 0xFFu);
                }
            }
        }
        dr0go_modal_say("CINGHIALE", moved ? (semi > 0 ? "DRUM SHIFT +1" : "DRUM SHIFT -1") : "SEQ EMPTY");
    } else {
        for (i = 0; i < NSTEP; i++) {
            if (dt->step[i].n) {
                uint32_t k;
                for (k = 0; k < dt->step[i].n && k < 4u; k++) {
                    int32_t nn = (int32_t)dt->step[i].note[k] + semi;
                    dt->step[i].note[k] = (uint8_t)clamp(nn, 12, 115);
                }
                moved = 1;
            }
        }
        if (!moved) {
            dr0go_modal_say("CINGHIALE", "SEQ EMPTY");
        } else if (semi == 12) {
            dr0go_modal_say("CINGHIALE", "TRANSPOSE +12");
        } else if (semi == -12) {
            dr0go_modal_say("CINGHIALE", "TRANSPOSE -12");
        } else if (semi > 0) {
            dr0go_modal_say("CINGHIALE", "TRANSPOSE +1");
        } else {
            dr0go_modal_say("CINGHIALE", "TRANSPOSE -1");
        }
    }
    ui.force = 1;
}

static void dr0go_evolve(void) {
    static uint32_t seed = 0xCAFEBABEu;
    static uint32_t last_ev_ms = 0;
    track_t *dt = TSEL;
    uint32_t eng = dt->eng_req % NENGINES;
    uint32_t dbl = (fm1_ms - last_ev_ms) < 480u ? 1u : 0u;
    last_ev_ms = fm1_ms;
    uint32_t len = (uint32_t)clamp(dt->p[P_SLEN], 4, NSTEP);
    uint32_t empty = 1u, i;
    for (i = 0; i < len; i++) {
        if (dt->step[i].n || dt->step[i].hit) { empty = 0u; break; }
    }
    if (empty || dbl) {
        if (len <= 16u) {
            dt->p[P_SLEN] = 64;
            len = 64u;
        }
        empty = 1u;
    }
    ui.force = 1;
    if (eng == ENGI_DRUM) {
        if (empty) {
            for (i = 0; i < len; i++) {
                uint32_t r = dr0go_rng(&seed);
                uint8_t h = 0, ac = 0;
                uint32_t bar_end = (i >= 56u && i < 64u) ? 1u : 0u;
                if ((i & 3u) == 0u || ((r >> 28) == 0u) || (bar_end && (i & 1u) == 0u)) h |= 1u;
                if ((i & 7u) == 4u || ((r >> 24) & 15u) == 1u || (bar_end && (i & 1u) == 1u)) h |= 2u;
                if ((i & 1u) == 1u || ((r >> 20) & 3u) == 0u) h |= 8u;
                if (((r >> 16) & 7u) == 0u) h |= 4u;
                if (((r >> 12) & 7u) == 1u) h |= 16u;
                if (((r >> 8) & 7u) == 2u) h |= (uint8_t)(32u << ((r >> 4) % 3u));
                if ((i & 3u) == 0u || bar_end) ac = h;
                dt->step[i].hit = h; dt->step[i].acc = ac;
                dt->step[i].n = 0; dt->step[i].time = ST_NOTE;
            }
            dr0go_modal_say("CINGHIALE", len >= 64u ? "NEW 64-STEP DRUM" : "NEW DRUM SEQ");
        } else {
            uint32_t muts = len > 16u ? 8u : 4u;
            for (i = 0; i < muts; i++) {
                uint32_t r = dr0go_rng(&seed);
                uint32_t idx = (r >> 24) % len;
                uint8_t bit = (uint8_t)(1u << ((r >> 16) & 7u));
                dt->step[idx].hit ^= bit;
                dt->step[idx].acc ^= (r & 1u) ? bit : 0u;
            }
            dr0go_modal_say("CINGHIALE", len >= 64u ? "EVOLVE 64 DRUM" : "EVOLVE DRUM");
        }
    } else {
        static const uint8_t sc[7] = {0, 2, 3, 5, 7, 8, 10};
        uint8_t root = (uint8_t)(36 + (song.octave + 1) * 12);
        int is_xox = (eng == ENGI_KICK || eng == ENGI_SNARE || eng == ENGI_CLAP || eng == ENGI_HIHAT);
        if (empty) {
            for (i = 0; i < len; i++) {
                uint32_t r = dr0go_rng(&seed);
                int hit = 0;
                uint8_t note = root;
                if (eng == ENGI_KICK) {
                    hit = ((i & 3u) == 0u) || (i >= 56u && ((r >> 24) & 3u) == 0u);
                } else if (eng == ENGI_SNARE || eng == ENGI_CLAP) {
                    hit = ((i & 7u) == 4u) || (i >= 56u && (i & 3u) == 2u && ((r >> 24) & 1u));
                } else if (eng == ENGI_HIHAT) {
                    hit = ((i & 1u) == 0u) || ((r >> 24) & 3u) == 0u;
                } else {
                    hit = ((i & 1u) == 0u || ((r >> 24) & 3u) != 0u);
                    uint8_t deg = sc[(r >> 16) % 7u];
                    uint8_t oct = (uint8_t)((((r >> 8) & 1u) + (i >= 32u && ((r >> 6) & 1u) ? 1u : 0u)) * 12u);
                    note = (uint8_t)clamp((int32_t)root + deg + oct, 24, 96);
                }
                if (hit) {
                    dt->step[i].note[0] = note;
                    dt->step[i].n = 1;
                    dt->step[i].time = ST_NOTE;
                    dt->step[i].vel = 100;
                    dt->step[i].flags = 0u;
                } else {
                    dt->step[i].n = 0;
                    dt->step[i].flags = 0u;
                }
            }
            dr0go_modal_say("CINGHIALE", is_xox ? "NEW XOX 64-STEP" : "NEW 64-STEP");
        } else {
            uint32_t muts = len > 16u ? 6u : 3u;
            for (i = 0; i < muts; i++) {
                uint32_t r = dr0go_rng(&seed);
                uint32_t idx = (r >> 24) % len;
                if (dt->step[idx].n && ((r >> 16) & 1u)) {
                    dt->step[idx].n = 0;
                    dt->step[idx].flags = 0u;
                } else {
                    dt->step[idx].time = ST_NOTE;
                    dt->step[idx].n = 1;
                    dt->step[idx].vel = 100;
                    dt->step[idx].flags = 0u;
                    if (is_xox) {
                        dt->step[idx].note[0] = root;
                    } else {
                        uint8_t deg = sc[(r >> 8) % 7u];
                        dt->step[idx].note[0] = (uint8_t)clamp((int32_t)root + deg, 24, 96);
                    }
                }
            }
            for (i = 0; i < len; i++) {
                dt->step[i].flags = 0u;
                if (is_xox && dt->step[i].n) dt->step[i].note[0] = root;
            }
            dr0go_modal_say("CINGHIALE", is_xox ? "EVOLVE XOX" : "EVOLVE 64-STEP");
        }
    }
}

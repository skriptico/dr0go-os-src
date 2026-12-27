# Dr0go-OS — Handoff Operativo (`v3.4.1`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca `GPL-3.0-only`, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Repository:** `~/Dr0go-OS` -> `https://github.com` (sorgenti C) | `~/dr0go-os-web` -> `https://github.com` (GitHub Pages: `https://github.io`).
- **Sorgenti chiave:** `firmware/src/` (`ui_input.c`, `ui_menu.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_drum.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.
- **Fast Web Test (2s):** `./web/emu/build.sh && cp web/emu/index.html web/emu/manual.html build/emu/` -> `http://localhost:8080`.

## Roadmap Prossima Sessione (`v3.5.0` — Chiusura & Distribuzione)
1. **Field-Test Feedback (`v3.4.1`):** revisione e ritocchi sugli appunti raccolti su Turing Shift Register 64-step, Markovista (4 stili), Genie Sparkle e DRUM Pad-Hold / `LANES`.
2. **CV Hardware Feasibility:** verificare cosa è fattibile sull'hardware M-VAVE FM-1 per eventuali uscite/controlli CV.
3. **Ottimizzazione & Rifinitura Finale:** audit prestazioni, pulizia codice e stabilizzazione finale senza aggiungere feature superflue.
4. **Pacchetto Distribuzione & Licenze (`GPL-3.0-only`):** preparare release pack pubblico (Patchstorage, GitHub Releases, forum) con attribuzione completa a Leo Kuroshita / Hügelton Instruments (Felucca), file `LICENSE` (GPL-3.0-only) e link diretti ai sorgenti (`https://github.com`).

## Vincoli Critici (Non Rompere)
- **Continuità di Fase & Anti-Click Step (`v3.2.2`–`v3.4.1`):**
  - In `voice.c` (`env_tick`), rampa minima d'attacco `ast <= (1u << 22)` (~2.9 ms anche con `ATK = 0`) per evitare click tra step sequenziali.
  - In `ketch_note_on`, `emi_note_on`, `chord_note_on`, NON azzerare fasi/filtri quando `v->active && v->stage != 0`.
  - Mantenere gain staging pulito su tutti i motori (`DRUM` senza `<< 1` finale).
- **Canvas GFX & Colori ST7789 (`gfx.c` / `ui_draw.c`):** `cv_px` ha max `2880` pixel (`CV_MAX`, usare `<= 144x18` con `lcd_sync()`). I colori RGB565 custom (`acc_col`) passati a `cv_text()` devono usare `swap16(acc_col)` (mentre `0xFFFFu` e `T_THEME` sono già pre-swappati). Niente viola (`0xF81Fu`) nelle modali.
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti — TUTTI E 11 I TASTI NERI ATTIVI SU PIANO ROLL IN PLAY):**
  - 5 tasti neri bassi: `1(F#3)=Reverse`, `3(G#3)=Invert`, `5(A#3)=Shift`, `8(C#4)=CycleLen`, `10(D#4)=ScaleSpread`.
  - 6 tasti neri alti: `13(F#4)=Turing Prob`, `15(G#4)=Turing Len/Mutate`, `17(A#4)=Live Scale/Root`, `20(C#5)=Turing Capture`, `22(D#5)=Markov Call & Response (BACH/SATIE/APHEX/DUB)`, `25(F#5)=Genie Sparkle (Ratchet/Accent/Prob)`.
  - `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).

## Moduli Chiusi (`v3.4.1`)
- Per-Lane Drum Channel Strip Model:Cycles style (`K2L[27]` pad-hold + `KNOB 1..4` = `VOL` nativo `P_LN0..P_LN7`, `TUNE` ±24 st, `DECY`, `TONE`) + `EDIT` `LANES`/`LANES 2` + smussamento rampa d'attacco `1u << 22` (`v3.4.1`)
- Markov Call & Response 4 stili (`BACH`, `SATIE`, `APHEX`, `DUB ECHO` fino a `LEN` 64) su `D#5` + Genie Sparkle su `F#5` (`v3.3.0`)
- Fix anti-click continuità di fase su `KETCH`, `EMI`, `CHORD` + `m->amp1` filter mod (`v3.2.2`)
- Turing Shift Register 64-bit (`5..64` step + `SUPER FREEDOM`) & `A#4` 16 scale distinte + `C#5` Capture (`v3.2.2`)
- Modal Cutey a colori (`144x18` canvas, `swap16` text, zero viola) con cinghialino HD (`v3.2.2`)
- `ABOUT / CREDITS` (`DR0GO-OS — The ket is on the table` `v3.4.1`, Giacomo & Gemini in prima schermata — `v3.2.2`)
- Gain staging & headroom pulito ricalibrato su tutti i motori DSP (`v3.2.1`)
- `eng_ketch.c` (`KETCH` poly-synth Ambient/Dream/Psychedelic, 4 modi, 16 preset clean — `v3.2.0`)
- `dr0go_ins.c` (`GRAIN` 4-Grain Pitch-Cloud & Silky Shimmer in `INSERT FX` — `v3.1.9`)
- `OCT+` / `OCT-` contestuale: ottava da fermo + Vinyl Sync in `PLAY` + Transpose (`v3.1.8`)

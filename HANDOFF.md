# Dr0go-OS — Handoff Operativo (`v3.2.2`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Repository:** `~/Dr0go-OS` -> `skriptico/dr0go-os-src` (sorgenti C) | `~/dr0go-os-web` -> `skriptico/dr0go-os` (GitHub Pages: emulatore WASM, `manual.html`, binari `.fwsc`/`.rfm1`).
- **Sorgenti chiave:** `firmware/src/` (`ui_input.c`, `ui_menu.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_drum.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.
- **Fast Web Test (2s):** `./web/emu/build.sh && cp web/emu/index.html web/emu/manual.html build/emu/` -> `http://localhost:8080`.

## Stato Corrente (`v3.2.2`) & Prossimi Task
- **In corso (`v3.2.2`):** fix visibilità titolo `dr0go_modal_a` nella Modal Cutey a colori (`ui_draw.c` `dr0go_draw_modal`).
- **Prossimo Task 1 (`v3.3.0`):** **Per-Lane Drum Volume Mixer (`eng_drum.c` + `ui_input.c`)** — volume individuale per ciascuno degli 8 pezzi della `DRUM` senza rompere il formato Flash.
- **Prossimo Task 2 (`v3.3.0`):** **Sequence Generators su Piano Roll (`GR_ROLL`, ultimi 2 tasti neri alti `D#5=22`, `F#5=25`)**:
  - `D#5` (bit 22): **Markov Call & Response** (genera step 9..16 come variazione/risposta in scala degli step 1..8).
  - `F#5` (bit 25): **Genie Sparkle** (spruzza ratchet `x2`/`x3`, accenti e probabilità sugli step).

## Vincoli Critici (Non Rompere)
- **Continuità di Fase & Headroom (`v3.2.1`–`v3.2.2`):** in `ketch_note_on`, `emi_note_on`, `chord_note_on` NON azzerare fasi/filtri quando `v->active && v->stage != 0 && v->env_out > 128` (previene i click sui suoni lunghi). Mantenere gain staging pulito su tutti i motori (`DRUM` senza `<< 1` finale).
- **Canvas GFX (`gfx.c`):** `cv_px` ha max `2880` pixel (`CV_MAX`), usare sempre canvas `<= 140x18` (`2520 px`) con `lcd_sync()` dopo ogni `cv_blit()`.
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti):** `bit 0 = F3` .. `bit 26 = G5`.
  - 5 tasti neri bassi: `1(F#3)=Reverse`, `3(G#3)=Invert`, `5(A#3)=Shift`, `8(C#4)=CycleLen`, `10(D#4)=ScaleSpread`.
  - 4 tasti neri alti attivi (Turing Shift Register 64-bit): `13(F#4)=Prob (0/25/50/100/SuperFreedom)`, `15(G#4)=Len (16/32/64/8/12/5/7)/Mutate`, `17(A#4)=Capture`, `20(C#5)=Live Scale/Root`.
  - `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).

## Moduli Chiusi
- Fix anti-click continuità di fase su `KETCH`, `EMI`, `CHORD` + `m->amp1` filter mod (`v3.2.2`)
- Turing Shift Register 64-bit (`5..64` step + `SUPER FREEDOM`) & `C#5` live Scale/Root su Piano Roll (`v3.2.2`)
- `ABOUT / CREDITS` (`DR0GO-OS — The ket is on the table` `v3.2.2`, Giacomo & Gemini in prima schermata — `v3.2.2`)
- Gain staging & headroom pulito ricalibrato su tutti i motori DSP (`v3.2.1`)
- `eng_ketch.c` (`KETCH` poly-synth Ambient/Dream/Psychedelic, 4 modi, 16 preset clean — `v3.2.0`)
- `dr0go_ins.c` (`GRAIN` 4-Grain Pitch-Cloud & Silky Shimmer in `INSERT FX` — `v3.1.9`)
- `OCT+` / `OCT-` contestuale: ottava da fermo + Vinyl Sync in `PLAY` + Transpose (`v3.1.8`)
- `eng_emi.c` (macro-synth polifonico 6 modelli, 16 preset — `v3.1.7`)

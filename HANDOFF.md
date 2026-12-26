# Dr0go-OS — Handoff Operativo (`v3.2.0`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Sorgenti:** `firmware/src/` (`ui_input.c`, `ui.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.

## Vincoli Critici (Non Rompere)
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti):** `bit 0 = F3` .. `bit 26 = G5`. I 5 tasti neri bassi sono `1(F#3), 3(G#3), 5(A#3), 8(C#4), 10(D#4)`; i 3 tasti neri alti per il Turing Shift Register sono `13(F#4), 15(G#4), 17(A#4)`. `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).
- **Controlli `OCT+` / `OCT-` Contestuali (`ui_input.c` — `v3.1.8`):** ottava nativa da fermo (`!song.playing`), Vinyl Pitch & Nudge in `PLAY` (`±1 BPM` tap <=180ms, `±4 BPM` hold >180ms), `GLO + OCT±` ottava in play, Transpose su `GR_ROLL`/`GR_PATS`/`ARP`.
- **Modali Selettive (`dr0go_modal_say`):** scollegate da `ui_say()` globale e agganciate solo alle azioni creative/live (incluso `SHIFT REG`), con cooldown hardware `950ms` + debounce `play_cmd_prev` e pausa `draw_graph` in `PLAY`.
- **Encoder:** mantenere turbo-boost attivo di default (`ACC_GAP=90`, `ACC_RATE=110`, cap `12x`).

## Moduli Chiusi (Dettagli in `CHANGELOG_v3.2.0.md`)
- `eng_ketch.c` (`KETCH` poly-synth Ambient/Dream/Psychedelic, 4 modi, 16 preset — `v3.2.0`)
- Turing Shift Register O&C Hemisphere live su Piano Roll (`F#4`, `G#4`, `A#4` — `v3.2.0`)
- `dr0go_ins.c` (`GRAIN` 4-Grain Pitch-Cloud & Silky Shimmer in `INSERT FX` — `v3.1.9`)
- `OCT+` / `OCT-` contestuale: ottava da fermo + Vinyl Sync in `PLAY` + Transpose (`v3.1.8`)
- `eng_emi.c` (macro-synth polifonico 6 modelli, 16 preset — `v3.1.7`)
- Piano Roll Scale Spread (`D#4` / `GLO + D#4`, 15 scale + `CHR` — `v3.1.7`)

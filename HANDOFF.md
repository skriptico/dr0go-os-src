# Dr0go-OS — Handoff Operativo (`v3.2.0`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Repository:** `~/Dr0go-OS` -> `skriptico/dr0go-os-src` (sorgenti C) | `~/dr0go-os-web` -> `skriptico/dr0go-os` (GitHub Pages: emulatore WASM, `manual.html`, binari `.fwsc`/`.rfm1`).
- **Sorgenti chiave:** `firmware/src/` (`ui_input.c`, `ui_menu.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.

## Idee Prossimo Task (`v3.3.0` — Sequence Generators su Piano Roll)
Sull'ottava alta del Piano Roll (`GR_ROLL`, in PLAY / non-REC) restano ancora **3 tasti neri liberi** (`bit 20 = C#5`, `bit 22 = D#5`, `bit 25 = F#5`) per completare la suite generativa stile Model:Cycles Genie:
1. **`C#5` (bit 20) — Euclidean Generator:** cicla `E(3,8)`, `E(5,8)`, `E(5,16)`, `E(7,16)`, `E(9,16)`, `E(11,16)` (ritmi su Drum, note in scala su Synth).
2. **`D#5` (bit 22) — Call & Response:** genera la seconda metà del pattern (step 9..16) come variazione/risposta in scala della prima metà (step 1..8).
3. **`F#5` (bit 25) — Genie Sparkle (Ratchet/Prob):** spruzza ratchet (`x2`/`x3`), accenti e probabilità (`50%..75%`) sugli step esistenti.

## Vincoli Critici (Non Rompere)
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti):** `bit 0 = F3` .. `bit 26 = G5`.
  - 5 tasti neri bassi: `1(F#3)=Reverse`, `3(G#3)=Invert`, `5(A#3)=Shift`, `8(C#4)=CycleLen`, `10(D#4)=ScaleSpread`.
  - 3 tasti neri alti attivi (Turing Shift Register): `13(F#4)=Prob`, `15(G#4)=Len/Mutate`, `17(A#4)=Capture`.
  - `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).
- **Controlli `OCT+` / `OCT-` Contestuali (`ui_input.c` — `v3.1.8`):** ottava nativa da fermo (`!song.playing`), Vinyl Pitch & Nudge in `PLAY` (`±1 BPM` tap <=180ms, `±4 BPM` hold >180ms), `GLO + OCT±` ottava in play, Transpose su `GR_ROLL`/`GR_PATS`/`ARP`.
- **Modali Selettive (`dr0go_modal_say`):** scollegate da `ui_say()` globale e agganciate solo alle azioni creative/live (incluso `SHIFT REG`), con cooldown hardware `950ms` + debounce `play_cmd_prev` e pausa `draw_graph` in `PLAY`.
- **Encoder:** mantenere turbo-boost attivo di default (`ACC_GAP=90`, `ACC_RATE=110`, cap `12x`).

## Moduli Chiusi (`v3.2.0` — Dettagli in `CHANGELOG_v3.2.0.md`)
- `eng_ketch.c` (`KETCH` poly-synth Ambient/Dream/Psychedelic, 4 modi, 16 preset clean `FX(0,...)` — `v3.2.0`)
- Turing Shift Register O&C Hemisphere live su Piano Roll (`F#4`, `G#4`, `A#4` — `v3.2.0`)
- `ui_menu.c` (`ABOUT / CREDITS`: `DR0GO-OS — Tekno & Ambient with a Twist` `v3.2.0`, Giacomo & Gemini in prima pagina + credits Felucca — `v3.2.0`)
- `dr0go_ins.c` (`GRAIN` 4-Grain Pitch-Cloud & Silky Shimmer in `INSERT FX` — `v3.1.9`)
- `OCT+` / `OCT-` contestuale: ottava da fermo + Vinyl Sync in `PLAY` + Transpose (`v3.1.8`)
- `eng_emi.c` (macro-synth polifonico 6 modelli, 16 preset — `v3.1.7`)
- Piano Roll Scale Spread (`D#4` / `GLO + D#4`, 15 scale + `CHR` — `v3.1.7`)

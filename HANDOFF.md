# Dr0go-OS — Handoff Operativo (`v3.1.9`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Sorgenti:** `firmware/src/` (`ui_input.c`, `ui.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_emi.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.

## Prossimo Task
- **Nuovo Motore Ambient Synth (16° motore):** progettare e aggiungere un nuovo motore polifonico dedicato a suoni Ambient / Drone / Pad organici (8 parametri dedicati `P_E0..P_E7` + preset factory, ispirato a `eng_emi.c`).

## Vincoli Critici (Non Rompere)
- **Controlli `OCT+` / `OCT-` Contestuali (`ui_input.c` — `v3.1.8`):**
  - **Fermo (`!song.playing`):** cambio ottava nativo (`song.octave ±1`), reset `0` su `OCT- + OCT+`.
  - **In `PLAY` (`song.playing`):** **Vinyl Pitch & Nudge** (`±1 BPM` tap <= 180ms, `±4 BPM` temporaneo hold > 180ms con ripristino esatto al rilascio o allo stop); **`GLO + OCT±`** cambia ottava anche in play (su Drum `GLO + OCT+` fa `DRUM SCRAMBLE`).
  - **Piano Roll (`GR_ROLL`) / Patterns (`GR_PATS`) / `ARP` held:** **Transpose** (`±1` semitono, `±12` con `GLO`).
- **Modali Selettive (`dr0go_modal_say`):** lasciarle scollegate da `ui_say()` globale e agganciate **solo** alle 12 azioni creative/live (`SCRAMBLE`, `EVOLVE`, `SCALE SPREAD`, `INVERT`, `REVERSE`, `SHIFT`, `303 ACC+SLIDE`, `MIDI CHORD`, `PAGE LOOP`, `LIVE FILL`, `LFO QUICK`, `MIXER MUTE/SOLO`).
- **Anti-loop Modali (`v3.1.7`):** mantenere il cooldown hardware `950ms` + debounce `play_cmd_prev`, il render single-shot della modale e la pausa di `draw_graph` (`ui_graph.c`) mentre la modale è visibile durante `PLAY`.
- **Encoder:** mantenere turbo-boost attivo di default (`ACC_GAP=90`, `ACC_RATE=110`, cap `12x`).

## Moduli Chiusi (Dettagli in `CHANGELOG_v3.1.9.md`)
- `dr0go_ins.c` (`GRAIN` 4-Grain Pitch-Cloud & Silky Shimmer in `INSERT FX` — `v3.1.9`)
- `OCT+` / `OCT-` contestuale: ottava nativa da fermo + Vinyl Sync in `PLAY` + Transpose su Piano Roll (`v3.1.8`)
- `eng_emi.c` (15° motore polifonico, 6 modelli, 16 preset — `v3.1.7`)
- Piano Roll Scale Spread (`D#4` / `GLO + D#4`, 15 scale + `CHR` — `v3.1.7`)
- Modali Cinghialino HD (`48x30` da `dr0go_boar.h`, auto-dismiss su encoder — `v3.1.7`)

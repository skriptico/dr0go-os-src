# Dr0go-OS — Handoff Operativo (`v3.1.7`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca, output in `build/` -> `.bin` / `.fwsc`).
- **Sorgenti:** `firmware/src/` (`ui_input.c`, `ui.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `eng_emi.c`, `dr0go_boar.h`).
- **Build:** vedere `BUILDING.md` / `tools/` (toolchain JieLi in `~/.jieli/toolchain`, SDK in `~/fw-AC79_AIoT_SDK`).

## Task Attivo (Santo Stefano)
- **Fix `OCT+` / `OCT-` vs Vinyl Sync (`firmware/src/ui_input.c`):** recuperare e liberare la piena funzionalità nativa di `OCT+` / `OCT-` (cambio ottava tastiera e navigazione pagine) evitando conflitti/blocchi quando Vinyl Sync è attivo.

## Vincoli Critici (Non Rompere)
- **Modali Selettive (`dr0go_modal_say`):** lasciarle scollegate da `ui_say()` globale e agganciate **solo** alle 12 azioni creative/live (`SCRAMBLE`, `EVOLVE`, `SCALE SPREAD`, `INVERT`, `REVERSE`, `SHIFT`, `303 ACC+SLIDE`, `MIDI CHORD`, `PAGE LOOP`, `LIVE FILL`, `LFO QUICK`, `MIXER MUTE/SOLO`).
- **Anti-loop Modali (`v3.1.7`):** mantenere il cooldown hardware `950ms` + debounce `play_cmd_prev`, il render single-shot della modale e la pausa di `draw_graph` (`ui_graph.c`) mentre la modale è visibile durante `PLAY`.
- **Encoder:** mantenere turbo-boost attivo di default (`ACC_GAP=90`, `ACC_RATE=110`, cap `12x`).

## Moduli Chiusi in `v3.1.7` (Dettagli in `CHANGELOG_v3.1.7.md`)
- `eng_emi.c` (15° motore polifonico, 6 modelli, 16 preset)
- `dr0go_ins.c` (`GRAIN` granular particle echo in `INSERT FX`)
- Piano Roll Scale Spread (`D#4` / `GLO + D#4`, 15 scale + `CHR`)
- Modali Cinghialino HD (`48x30` da `dr0go_boar.h`, auto-dismiss su encoder)

# HANDOFF PROGETTO — DR0GO-OS v3.5.0 (M-VAVE FM-1)
**Data:** 30 Dicembre 2026 (Aggiornato ore 15:35)
**Autore:** Giacomo Brunetti (con supporto Gemini)
**Nuova Scadenza Target Lancio Pubblico:** 6 Gennaio 2027 (Epifania — spostata dal 2 gennaio per girare e montare con calma il video demo)

---

## 1. STATO ATTUALE (COMPLETATO AL 100% E PUBBLICATO SU GITHUB)
* **Firmware `DR0GO-OS v3.5.0` (`~/Dr0go-OS` -> repo `dr0go-os-src`):**
  * Tutti e 15 i motori sonori calibrati, percussioni cromatiche, KICK 808 lungo anti-click, motore `FRZRV`.
  * **Fix & Rifiniture 30 Dicembre:**
    * Modali popup cinghiale (`dr0go_draw_modal`) rese fluide e prive di re-trigger loop nel Piano Roll (rendering cached su `dr0go_modal_dirty` + debounce 250ms su `play_cmd_edge`).
    * Rimosso `SF_RATCH` (colpi spezzati / quadratini righettati) dal generatore random-matto sulla DRUM (`dr0go_drum_row_gen`).
    * Collegata rimappatura live non-distruttiva (`dr0go_apply_scale`) anche sui tasti `A#4` (`SHIFT SCALE`) e `GLO + A#4` (`ROOT +1`), così le note già registrate nel Piano Roll si spostano in tempo reale cambiando scala o tonalità.
  * Compilato, flashato e testato sul M-VAVE FM-1 fisico (`build/dr0go-os-3.5.0.fwsc`, `build/dr0go-os-3.5.0.rfm1`, copie anche su `~/Scrivania/` e `~/dr0go-os-web/`).
* **Sito Web, Emulatore WASM & Manuale Ufficiale (`~/dr0go-os-web` -> repo `dr0go-os`):**
  * Emulatore WASM ricompilato e rinominato in **`dr0go.wasm`** (aggiornati `index.html` e `worklet.js`).
  * **Manuale Ufficiale Completo (`manual.html`)** online con tutte le combo e i tastini illuminati (volumi DRUM su `LANES` / `LANES 2`, Pad-Hold `F3..F4`, `DIV` velocità singola traccia, Arpeggiatore microKORG, Scramble, Evolve, Turing SR, Markov, BPM via `GLO + SELECT`, Vinyl Pitch/Nudge, Mixer Mute/Solo e LFO Momentary).
* **GitHub Releases `v3.5.0`:**
  * Entrambe le release `v3.5.0` (su `dr0go-os` e `dr0go-os-src`) aggiornate con gli ultimi binari `dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1` e tag `v3.5.0` allineati.

---

## 2. PIANO DI LAVORO (1 Gennaio – 6 Gennaio 2027)
1. **1–4 Gennaio — Riprese & Montaggio Video Demo (Kdenlive):**
   * Clip demo sull'FM-1 (Piano Roll, Scale Live, Turing SR, Markov, Drum Randomizer, 808 lungo, FRZRV, Arpeggiatore) + eventuale cattura schermo emulatore `dr0go.wasm`, montaggio su **Kdenlive**.
2. **Prima del 6 Gennaio — Rifinitura Web & Schede di Lancio:**
   * Aggiungere toggle lingua **`IT / EN`** su `manual.html` (stesso file e look).
   * Generare le schede di lancio pronte al copia-incolla (**EN / IT**) per **Patchstorage**, **Reddit** (`r/synthesizers`, ecc.), **Discord FM-1 / Felucca** e **PR/Issue su `hugelton/felucca-bsp`**.
3. **6 Gennaio 2027 (Epifania) — Lancio Pubblico Ufficiale.**

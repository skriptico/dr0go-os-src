# HANDOFF PROGETTO — DR0GO-OS v3.5.0 (M-VAVE FM-1)
**Data:** 30 Dicembre 2026 (Aggiornato ore 15:20)
**Autore:** Giacomo Brunetti (con supporto Gemini)
**Scadenza Target Lancio Pubblico:** Prima del 3 Gennaio 2027 (previsto 2 Gennaio 2027)

---

## 1. STATO ATTUALE (COMPLETATO AL 100% E TESTATO SU HARDWARE)
* **Firmware `DR0GO-OS v3.5.0` (`~/Dr0go-OS` -> repo `dr0go-os-src`):**
  * Tutti e 15 i motori sonori calibrati, percussioni cromatiche, KICK 808 lungo anti-click, motore `FRZRV`.
  * **Fix & Rifiniture Pomeriggio 30 Dic:**
    * Modali popup cinghiale (`dr0go_draw_modal`) rese fluide e prive di re-trigger loop nel Piano Roll (rendering cached su `dr0go_modal_dirty` + debounce 250ms su `play_cmd_edge`).
    * Rimosso `SF_RATCH` (quadratini righettati / colpi spezzati) dal generatore random-matto sulla DRUM (`dr0go_drum_row_gen`).
    * Collegata rimappatura live non-distruttiva (`dr0go_apply_scale`) anche sui tasti `A#4` (`SHIFT SCALE`) e `GLO + A#4` (`ROOT +1`), così le note già registrate nel Piano Roll si spostano in tempo reale cambiando scala o tonalità.
  * Compilato, flashato e verificato con successo sul M-VAVE FM-1 fisico (`build/dr0go-os-3.5.0.fwsc`, `build/dr0go-os-3.5.0.rfm1`, copie anche su `~/Scrivania/` e `~/dr0go-os-web/`).
* **Sito Web, Emulatore WASM & Manuale Ufficiale (`~/dr0go-os-web` -> repo `dr0go-os`):**
  * Emulatore WASM ricompilato con gli ultimi fix e rinominato da `felucca.wasm` a **`dr0go.wasm`** (aggiornati `index.html` e `worklet.js`).
  * **Manuale Ufficiale Completo (`manual.html`)** espanso con tutte le combo e i tastini illuminati (inclusa guida passo-passo per volumi DRUM su `LANES` / `LANES 2`, Pad-Hold `F3..F4`, `DIV` velocità singola traccia, Arpeggiatore microKORG, Scramble, Evolve, Turing SR, Markov, BPM via `GLO + SELECT`, Vinyl Pitch/Nudge, Mixer Mute/Solo e LFO Momentary).

---

## 2. DA FARE SUBITO DAL BROWSER (2 MINUTI)
* Aggiornare i due allegati (`dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1`) dentro le due GitHub Release **`v3.5.0`** esistenti (su `dr0go-os` e `dr0go-os-src`) tramite *Edit release* -> rimuovi vecchi file -> carica i nuovi da `~/Scrivania/` -> *Update release* (senza creare `v3.5.1`).

---

## 3. PROSSIMI STEP (2 Gennaio 2027 — GIORNO DI LANCIO)
1. **Aggiungere toggle lingua `IT / EN` su `manual.html`** (stesso file e look).
2. **Video Demo (Kdenlive):** montaggio clip demo (Piano Roll, Scale Live, Turing SR, Markov, Drum Randomizer, 808 lungo, FRZRV, Arpeggiatore).
3. **Generazione schede di lancio pronte al copia-incolla (EN / IT) e pubblicazione:**
   * **Patchstorage**
   * **Reddit** (`r/synthesizers`, ecc.)
   * **Discord FM-1 / Felucca**
   * **PR / Issue su `hugelton/felucca-bsp`** per listing ufficiale.

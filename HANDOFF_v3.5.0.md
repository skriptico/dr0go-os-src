# HANDOFF PROGETTO — DR0GO-OS v3.5.0 (M-VAVE FM-1)
**Data:** 31 Dicembre 2026 (Aggiornato ore 14:30)
**Autore:** Giacomo Brunetti (con supporto Gemini)
**Scadenza Target Lancio Pubblico:** 6 Gennaio 2027 (Epifania — mantenendo rigorosamente la versione `v3.5.0`)

---

## 1. STATO ATTUALE (COMPLETATO AL 100% E PUBBLICATO SU GITHUB)
* **Firmware `DR0GO-OS v3.5.0` (`~/Dr0go-OS` -> repo `dr0go-os-src`):**
  * Tutti e 15 i motori sonori calibrati, percussioni cromatiche, KICK 808 lungo anti-click, motore `FRZRV`.
  * Modali popup cinghiale (`dr0go_draw_modal`) fluide senza re-trigger loop nel Piano Roll (`dr0go_modal_dirty` cached + debounce 250ms).
  * Rimosso `SF_RATCH` (colpi spezzati) dal generatore random-matto sulla DRUM (`dr0go_drum_row_gen`).
  * Collegata rimappatura live non-distruttiva (`dr0go_apply_scale`) anche su `A#4` (`SHIFT SCALE`) e `GLO + A#4` (`ROOT +1`).
  * Compilato, flashato e testato sul M-VAVE FM-1 fisico (`build/dr0go-os-3.5.0.fwsc`), con USB Audio Class stereo attivo (`Felucca: USB Audio`) per registrare direttamente su Audacity/PC.
* **Emulatore Mobile `.rfm1` (`~/rocco-os-rfm1/FM1VST/build-rfm1`):**
  * Ricompilato con `FM1VST` (`rfm1_pack` + manifest `rfm1` + 14 licenze + versione `v3.5.0` nell'ABOUT) e verificato funzionante su smartphone nell'app **RemoteFM1** (`dr0go-os-3.5.0.rfm1`, `1151204 bytes`).
* **Sito Web, Emulatore WASM & Manuale Ufficiale (`~/dr0go-os-web` -> repo `dr0go-os`):**
  * Emulatore browser WASM rinominato in **`dr0go.wasm`** (aggiornati `index.html` e `worklet.js`).
  * **Manuale Ufficiale Completo (`manual.html`)** online con tutte le combo e i tastini illuminati.
  * Entrambe le Release GitHub **`v3.5.0`** (`dr0go-os` e `dr0go-os-src`) aggiornate con i binari definitivi `dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1` e tag `v3.5.0` allineati.

---

## 2. PIANO DI LAVORO (1 Gennaio – 6 Gennaio 2027)
1. **Primo Step nel 2027 — Screensaver Reattivo al BPM (`v3.5.0`):**
   * Progettare e implementare uno screensaver originale reattivo al BPM (es. scatta dopo 20s dall'accensione, poi ogni 5 min di inattività quando `!song.rec`; si disattiva al primo tocco di tasto/knob; disabilitabile fino al riavvio con 3 tap su un tasto di sistema), ricompilando `.fwsc`, `dr0go.wasm` e `.rfm1` sempre su **`v3.5.0`**.
2. **Riprese & Montaggio Video Demo (Kdenlive):**
   * Riprese Landscape 16:9 sull'FM-1 + registrazione audio stereo digitale via USB (`Felucca: USB Audio` su Audacity), montaggio su **Kdenlive**.
3. **Prima del 6 Gennaio — Rifinitura Web & Schede di Lancio:**
   * Aggiungere toggle lingua **`IT / EN`** su `manual.html` (più nota sull'Audio Stereo USB Class Compliant).
   * Generare le schede di lancio pronte al copia-incolla (**EN / IT**) per **Patchstorage**, **Reddit** (`r/synthesizers`, ecc.), **Discord FM-1 / Felucca** e **PR/Issue su `hugelton/felucca-bsp`**.
4. **6 Gennaio 2027 (Epifania) — Lancio Pubblico Ufficiale.**

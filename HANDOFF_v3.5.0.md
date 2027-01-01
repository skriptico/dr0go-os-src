# HANDOFF PROGETTO — DR0GO-OS v3.5.0 (M-VAVE FM-1)
**Data:** 1 Gennaio 2027 (Aggiornato ore 16:40)
**Autore:** Giacomo Brunetti (con supporto Gemini)
**Scadenza Target Lancio Pubblico:** 6 Gennaio 2027 (Epifania — mantenendo rigorosamente la versione `v3.5.0`)

---

## 1. STATO ATTUALE (COMPLETATO AL 100% E TESTATO SU HARDWARE, WEB E MOBILE)
* **Cartella Anti-Stress (`~/Dr0go-OS/file-anti-stress-per-il-maestro` e copia in `~/Scrivania/file-anti-stress-per-il-maestro`):**
  * Contiene percorsi disco esatti (`01_PERCORSI_E_BUILD_FIRMWARE.md`), procedura compilazione `.rfm1` con `FM1VST` (`02_COMPILAZIONE_RFM1_REMOTEFM1.md`) e backup schermata `ABOUT` (`03_BACKUP_ABOUT_DEVICE.md`).
* **Firmware `DR0GO-OS v3.5.0` (`~/Dr0go-OS` -> repo `dr0go-os-src`):**
  * Tutti e 15 i motori sonori calibrati, percussioni cromatiche, KICK 808 lungo anti-click, motore `FRZRV`.
  * **Novità 1 Gennaio 2027:**
    * Splash screen aggiornata con **`ULTRALOST CREW`** e `DR0GO-OS v3.5.0`.
    * **Screensaver Reattivo al BPM (Flicker-Free Off-Screen):** cornice verde acido pulsante sul battere, Doppio Nastro Oscilloscopio 3D bianco/argento e VU-meter a 16 barre sincronizzati al BPM (`song.g[G_BPM]`). Scatta dopo 20s dall'accensione e poi ogni 5 minuti di inattività (mai in `REC`); risveglio istantaneo su qualsiasi tasto o encoder; disattivabile/riattivabile fino al riavvio con **3 tap rapidi su `HOME`** (`SCREENSAVER: OFF / ON` nell'header).
  * Compilato, flashato e verificato sia sull'FM-1 fisico (`dr0go-os-3.5.0.fwsc`), sia su emulatore web (`dr0go.wasm`), sia su app mobile **RemoteFM1** (`dr0go-os-3.5.0.rfm1`).
* **Sito Web & Manuale Ufficiale (`~/dr0go-os-web` -> repo `dr0go-os`):**
  * `manual.html` aggiornato con fix colore link visitati (`a, a:visited`), spiegazione screensaver 3-tap su `HOME` e nota sull'Audio Digitale Stereo via USB-C (`Felucca: USB Audio`).

---

## 2. DA FARE ORA DAL BROWSER (2 MINUTI)
* Aggiornare i due allegati (`dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1`) dentro le due GitHub Release **`v3.5.0`** esistenti (`dr0go-os` e `dr0go-os-src`) tramite *Edit release* -> rimuovi vecchi file con `X` -> carica i nuovi dalla **`Scrivania/`** -> *Update release* (e opzionalmente aggiorna la riga descrittiva di `.rfm1` in *WebAssembly core module for RemoteFM1 mobile app*).

---

## 3. PROSSIMI STEP (2 Gennaio – 6 Gennaio 2027)
1. **Riprese Landscape 16:9 + Audio Stereo USB (Audacity) & Montaggio su Kdenlive.**
2. **Toggle lingua `IT / EN` su `manual.html`** (stesso file e look).
3. **Schede di lancio pronte al copia-incolla (EN / IT)** per **Patchstorage**, **Reddit** (`r/synthesizers`, ecc.), **Discord FM-1 / Felucca** e **PR/Issue su `hugelton/felucca-bsp`**.
4. **6 Gennaio 2027 (Epifania) — Lancio Pubblico Ufficiale `v3.5.0`.**

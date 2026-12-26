# Manualino Tascabile — Dr0go-OS v1.8.5

Firmware custom sintetico/industriale per **M-VAVE FM-1** (basato su Felucca 1.8.5) con **3 motori cattivi**, **Vinyl Pitch & Nudge**, **DRUM SCRAMBLE** stile Supermodel, risonatore **COMB** e tema **BLOOD**.

---

## 1. I 3 Motori Sonori (Engine) di Dr0go-OS
Si selezionano da `PRESETS` girando la 1ª manopola (`ENG`), oppure tenendo premuto `EDIT` e toccando i primi 3 tasti bianchi (`F3`, `G3`, `A3`).

### A) `BIAS` (6 Oscillatori + Wavefolder — 16 Preset)
* **Manopole principali (`TONE`):** `HARM` (armoniche), `MRPH` (forma d'onda: sine -> tri -> saw -> square), `SPRD` (detune/apertura), `FOLD` (wavefolder + impulsi).
* **Pagina `ENV`:** `DECY` (decadimento), `LIQD` (inviluppo pitch punchy), `GATE` (sustain alla nota), `TUNE` (intonazione fine).
* **Preset:** `BIA KICK`, `IND KICK`, `BIA SNARE`, `CRSH SNR`, `BIA HAT`, `OPEN HAT`, `BIA METAL`, `ZAP PERC`, `BIA ACID`, `ACID SQCH`, `BIA BASS`, `SUB FOLD`, `BIA TOM`, `FM BELL`, `GLITCH FM`, `BIA DRONE`.

### B) `RUNGLER` (Sintetizzatore Caotico Benjolin — 16 Preset)
Due oscillatori incrociati dentro uno shift-register a 8 bit con feedback XOR e filtro risonante SVF.
* **Manopole principali (`CHAOS`):** `RATE` (rapporto frequenza Osc2), `LOOP` (`0` = caos imprevedibile -> `127` = loop melodico/ritmico bloccato), `XMOD` (modulazione incrociata), `FILT` (taglio filtro modulato dal Rungler).
* **Pagina `ENV`:** `DECY` (decadimento), `RESO` (risonanza filtro), `BITS` (quantizzazione/bit-crush DAC), `TUNE` (intonazione fine).
* **Preset:** `RNG CHAOS`, `RNG LOOP`, `RNG ACID`, `RNG GLITCH`, `RNG BASS`, `RNG BELL`, `RNG NOISE`, `RNG DRONE`, `RNG KICK`, `RNG ZAP`, `RNG ALIEN`, `RNG CRUSH`, `RNG WOBBLE`, `RNG METAL`, `RNG STEP`, `RNG DOOM`.

### C) `DRUM` (Batteria Sintetica 8 Corsie + Wavefolder — 10 Kit)
* **Caricare il pattern completo a 8 corsie (`BEAT`):** Premi `SAVE` -> clicca di nuovo `SAVE` fino a **`PHRASES`** -> scegli **`BEAT`** (n. 12) -> premi **`OCT+`**.
* **DRUM SCRAMBLE (1 click stile Supermodel):** Quando sei sulla traccia `DRUM` (`T4`), premi **`ARP`** (1 click singolo!) per rimescolare al volo **Kit + Tono + Decay + Snap + Drive Wavefolder + Distorsione**!
* **Kit:** `DR0GO`, `SUB80`, `ZAP10`, `CRUSH`, `RAW55`, `IND77`, `DOOM`, `PUNK`, `METAL`.

---

## 2. Controlli Live & Effetti Su Misura
* **Controlli `OCT-` / `OCT+` Contestuali (`v3.1.8`):**
  * **Da FERMO:** cambio ottava classico della tastiera (`OCT-` + `OCT+` insieme = reset ottava `0`).
  * **In `PLAY` — Vinyl Pitch & Nudge:**
    * **Tap singolo (`<= 180 ms`):** `-1 BPM` / `+1 BPM` permanente.
    * **Tieni premuto (`> 180 ms`):** `-4 BPM` / `+4 BPM` temporaneo stile tocco sul bordo del vinile (al rilascio torna al BPM originale).
    * **`GLO` + `OCT-`/`OCT+`:** cambio ottava classico anche durante `PLAY`.
  * **Su Piano Roll / Patterns (o tenendo `ARP`):** Transpose (`±1` semitono, `±12` con `GLO`).
* **Insert `COMB` (Risonatore Metallico):** `FX` -> `INSERT` -> gira il tipo fino in fondo dopo `RESO`/`FORM`.
* **Tema `BLOOD`:** `MENU > DISPLAY > THEME > BLOOD`.
* **Cancellare solo le automazioni (tenendo le note):** Apri `AUTO`, tieni premuto `AUTO` -> premi `CLEAR AUTO`.

---

## 3. Dove girano le versioni di Dr0go-OS
* **Android (App RemoteFM1):** Importa `felucca-1.8.5-DR0GO.rfm1` dalla libreria dell'app.
* **Browser / Telefonino (PWA):** Carica il contenuto di `~/dr0go-os-web/` su GitHub Pages.
* **Hardware M-VAVE FM-1:** Firmware compilato in `~/Dr0go-OS/build/felucca.fwsc` (ricorda `MENU > SYSTEM > CPU2 > ON`).

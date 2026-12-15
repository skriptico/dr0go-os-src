# Manualino Tascabile — ROCCO-OS v1.8.5

Firmware custom per **M-VAVE FM-1** (basato su Felucca 1.8.5), con motori sonori **BIAS** e **ADPCM**, risonatore **COMB** e tema **BLOOD**.

---

## 1. Motori Sonori (Engine) Aggiunti
* **BIAS (6 oscillatori + Wavefolder):** Si seleziona da `PRESETS` girando la 1ª manopola (`ENG`) fino in fondo, oppure tenendo premuto `EDIT` e premendo l'ultimo tasto bianco dei motori (`D5`/`E5`).
  * **Manopole principali (`TONE`):** `HARM` (armoniche), `MRPH` (forma d'onda: sine -> tri -> saw -> square), `SPRD` (apertura/detune), `FOLD` (wavefolder + impulsi).
  * **Pagina `ENV`:** `DECY` (decadimento), `LIQD` (inviluppo pitch punchy), `GATE` (sustain alla nota), `TUNE` (intonazione fine).
  * **Preset inclusi:** `BIA KICK`, `BIA SNARE`, `BIA HAT`, `BIA METAL`, `BIA TOM`, `BIA ACID`, `BIA BASS`, `BIA DRONE`.
  * **Multi-traccia:** Puoi caricare `BIAS` contemporaneamente su tutte e 4 le tracce (`T1`–`T4`) con preset e sequencer indipendenti (assicurati di non essere in modalità `GLOBAL`).
* **ADPCM (Sampler 8 voci stile SNES + Eco FIR):** Si seleziona esclusivamente da `PRESETS` girando la 1ª manopola (`ENG`) dopo `SLICE`.

---

## 2. Effetti & Tema Custom
* **COMB (Risonatore Metallico / Karplus-Strong):** Vai su `FX` -> pagina `INSERT` -> gira il selettore del tipo fino in fondo dopo `RESO`/`FORM`. Regola frequenza di risonanza, feedback e damping.
* **Tema BLOOD:** Vai su `MENU > DISPLAY > THEME` e seleziona `BLOOD` (rosso sangue su sfondo nero).

---

## 3. Comandi Rapidi Sequencer & Automazioni
* **Cancellare tutte le note di una traccia:** Tieni premuto `SEQ` (si apre `SEQ TOOLS`) -> premi il 1° tasto bianco (`F3` = `CLEAR`).
* **Cancellare solo le automazioni (tenendo le note):** Apri `AUTO`, tieni premuto `AUTO` (o `SEQ`) -> premi `CLEAR AUTO`.
* **Azzerare tutto il progetto (tutte e 4 le tracce):** `MENU > SYSTEM > CLEAR ALL` -> conferma con `OCT+`.

---

## 4. Dove girano le versioni di ROCCO-OS
* **Android (App RemoteFM1):** Importa `felucca-1.8.5-ROCCO.rfm1` dalla libreria dell'app. Pronto sia standalone che come cervello via USB/MIDI per l'M-VAVE FM-1 fisico.
* **Browser / Telefonino (PWA):** `https://github.io` (usa il tasto `⛶ FULL` in alto a destra per il fullscreen; aggiungi `?v=8` all'URL se devi forzare l'aggiornamento della cache).
* **Hardware M-VAVE FM-1:** Firmware compilato in `~/Felucca/build/felucca.fwsc` (ricorda di attivare `MENU > SYSTEM > CPU2 > ON` sull'FM-1 reale per raddoppiare la potenza con 4 tracce `BIAS`).

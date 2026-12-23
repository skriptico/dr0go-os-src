# HANDOFF.md — DR0GO-OS (M-VAVE FM-1 Custom Firmware)

Questo documento serve per riprendere immediatamente lo sviluppo di **DR0GO-OS** in una nuova chat mantenendo tutto il contesto tecnico, lo stato attuale dell'hardware e il metodo di lavoro condiviso.

---

## 1. Chi siamo e come lavoriamo insieme
- **Autore / Creatore:** Giacomo Brunetti (`skriptico`, account Linux `rocco`), laboratorio Firenze (`FIRENZE LAB`), con la compagna Rossella e il fratello ("il bro").
- **Dinamica di lavoro ("Genius & Butler"):**
  - Chiamare sempre l'utente **Giacomo** (che scherzosamente si definisce il "Butler" mentre l'AI è il "Genius").
  - Tono diretto, amichevole, concreto e collaborativo in italiano.
  - Un passo chiaro alla volta, con comandi bash pronti da copiare e incollare.
  - **Regola terminale:** usare sempre `git --no-pager` o `| cat` (mai lasciare comandi bloccati nei paginatori interattivi tipo `less` su `:`).
  - **Flusso di sviluppo:**
    1. Si progetta e si modifica il codice C in `~/Dr0go-OS/firmware/src/`.
    2. Si verifica subito su PC Linux con **AddressSanitizer** (`hostsim`) e con l'**emulatore web locale** (`./web/emu/build.sh` -> `build/emu/felucca.wasm`, copiando anche `web/emu/manual.html` in `build/emu/` e servendo su `http://localhost:8099/index.html`) su **Chromium** (mai Firefox per Web MIDI/AudioWorklet).
    3. Ad ogni compilazione si incrementa la versione e si aggiorna `HANDOFF.md`, si compila il pacchetto hardware `.fwsc` (`./build.sh --release X.Y.Z`) + il pacchetto telefonino `.rfm1` (`ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all`), si copiano entrambi subito su `~/Scrivania/` e `~/dr0go-os-web/`, si flasha sull'FM-1 reale e si fa `git push` su entrambi i repository GitHub.

---

## 2. Stato attuale dell'Hardware (M-VAVE FM-1)
- **Chip:** JieLi AC79 / WL82 (architettura Pi32v2, dual-core).
- **Bootloader installato sull'FM-1 di Giacomo:** **`m-bootloader 3.0`** (permanente e anti-brick).
  - **Entrata manuale in Recovery / MIDI Mode:** spegnere (`OFF`), tenere premuto **`PLAY`**, accendere (`ON`), selezionare **`MIDI MODE`** con `OCT-/+` e confermare con **`PLAY`**. La porta ALSA MIDI appare come `FM-1 Update MIDI 1`.
  - **Entrata manuale in USB Download Mode:** tenere premuto **`REC`** all'accensione (o scegliere `DOWNLOAD MODE` nel menu di `PLAY`).
  - **Flash rapido da Linux (quando DR0GO-OS è già avviato):**
    ```bash
    python3 ~/Dr0go-OS/tools/fm1_install.py ~/Dr0go-OS/build/dr0go-os-2.9.5.fwsc --yes
    ```
  - **Nota sull'FM-1 del bro (usato come chiave USB di unbrick):** ha ancora il bootloader originale M-VAVE di fabbrica; in caso di necessità può essere aggiornato in 10 secondi.

---

## 3. Versione attuale: `DR0GO-OS v2.9.5`
- **Repository sorgenti:** `~/Dr0go-OS` (GitHub: `skriptico/dr0go-os`, branch `main`).
- **Repository sito web & download:** `~/dr0go-os-web` (pubblica `index.html`, `manual.html`, `felucca.wasm`, `dr0go-os-2.9.5.fwsc`, `dr0go-os-2.9.5.rfm1`).
- **Pacchetto RemoteFM1 (Android/Mobile):** compilato da `~/rocco-os-rfm1/FM1VST/build-rfm1` (`ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all` -> output `felucca-1.8.5-DR0GO.rfm1`, copiato come `dr0go-os-2.9.5.rfm1`).
- **Novità introdotte nella `v2.9.5`:**
  - **14° motore DSP `PADD` (`firmware/src/eng_pad.c`, 16 preset):** paddoni ambient evolutivi con swell lento, ensemble detune, shimmer e LFO filter drift (`HOME: SLOW / DETN / SHIM / DRFT | EDIT 2: FILT / RESO / WARM / TUNE`).
  - **Nuovo Insert FX `ACID` (`firmware/src/dr0go_ins.c`):** filtro risonante 4-pole stile TB-303 / MS-20 selezionabile per traccia in `[FX] Click 3 -> INSRT`.

### Fix critici già risolti (da NON rompere mai!)
1. **Watchdog hardware JieLi al boot (`firmware/src/main.c`):**
   - `fm1_wdt_arm(0x0D)` arma il watchdog prima dell'avvio dei timer; `fm1_ms` non avanza finché non parte `timer5_start()`. Non inserire mai cicli `while (fm1_ms - sp0 < ...)` prima di `timer5_start()`.
2. **Splash screen lampo (`firmware/src/ui_draw.c`):**
   - `static uint16_t dr0go_splash_frames = 0u;` (evita 2,5 secondi di loop glitch all'accensione).
3. **Tabella `ENGINES` in `firmware/src/engines.c`:**
   - **NON sostituire mai** gli indici `0..13` originali di Felucca con `&ENG_BIAS`: il core assume che gli indici `9` (`ENGI_PHYS`) e `12` (`ENGI_FM6`) puntino alle rispettive strutture originali.
   - I **14 engine visibili** di `DR0GO-OS` sono registrati nella `giunta giacomella` in coda a `ENGINES` e selezionati tramite `ENGINE_ORDER[NENG_SHOWN]` (`NENG_SHOWN = 14`):
     `BIAS`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `PADD`, `DRUM`.
4. **Motore `RADIO` 100% cromatico (`firmware/src/eng_radio.c`):**
   - `bfo_inc` e `stn_inc` scalano proporzionalmente a `note_p = clamp(m->pitch16 + tune, 0, 127 << 4)` tramite `pitch_inc()`.
5. **Vinyl Pitch & Nudge (`firmware/src/ui_input.c`):**
   - Tap breve (`<= 180 ms`) su `OCT-` / `OCT+`: `-1` / `+1` BPM fisso; hold (`> 180 ms`): `±4` BPM temporaneo con ripristino esatto del BPM base al rilascio.
6. **Limiti memoria hardware (`firmware/app.ld`):**
   - `.text` (XIP): max `0x8DFBC` byte (581.564 B).
   - `RAM` (`.data` + `.bss`): max `72K` (73.728 B).
   - `POOL`: max `0x5A000` byte (368.640 B).

---

## 4. Comandi rapidi di riferimento
- **Test AddressSanitizer su Linux:**
  ```bash
  cc -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -std=gnu99 -w \
     -Ibuild/gen -Ifirmware/src -Ifirmware/hal -Ifirmware/bsp/chip -Ifirmware/bsp/boards/fm1 \
     tests/hostsim.c -lm -o /tmp/hostsim_asan
  ```
- **Build completa `.fwsc` + `.wasm` + `.rfm1` + copia su Scrivania e Web:**
  ```bash
  cd ~/Dr0go-OS && ./build.sh --release X.Y.Z && cp build/felucca-X.Y.Z.fwsc build/dr0go-os-X.Y.Z.fwsc && \
  ./web/emu/build.sh && cp web/emu/manual.html build/emu/ && \
  touch ~/rocco-os-rfm1/FM1VST/core-glue/felucca_web/core_felucca.c && \
  ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all && \
  cp build/dr0go-os-X.Y.Z.fwsc ~/Scrivania/ && \
  cp ~/rocco-os-rfm1/FM1VST/build-rfm1/rfm1/felucca-1.8.5-DR0GO.rfm1 ~/Scrivania/dr0go-os-X.Y.Z.rfm1
  ```

---

## 5. Prossimi punti in agenda
- Testare su hardware FM-1 reale `dr0go-os-2.9.5.fwsc` (motore `PADD` + insert `ACID`).
- Nuove feature DSP / UI su `DR0GO-OS`.

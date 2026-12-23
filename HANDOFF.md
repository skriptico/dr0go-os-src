# HANDOFF.md — DR0GO-OS (M-VAVE FM-1 Custom Firmware)

Questo documento serve per riprendere immediatamente lo sviluppo di **DR0GO-OS** in una nuova chat mantenendo tutto il contesto tecnico, lo stato attuale dell'hardware e il metodo di lavoro condiviso.

---

## 1. Chi siamo e come lavoriamo insieme
- **Autore / Creatore:** Rocco (`skriptico`), laboratorio Firenze (`FIRENZE LAB`).
- **Stile di lavoro e comunicazione:**
  - Tono diretto, amichevole, concreto e collaborativo in italiano.
  - Un passo chiaro alla volta, con comandi bash pronti da copiare e incollare.
  - **Regola terminale:** usare sempre `git --no-pager` o `| cat` (mai lasciare comandi bloccati nei paginatori interattivi tipo `less` su `:`).
  - **Flusso di sviluppo:**
    1. Si progetta e si modifica il codice C in `~/Dr0go-OS/firmware/src/`.
    2. Si verifica subito su PC Linux con **AddressSanitizer** (`hostsim`) e con l'**emulatore web locale** (`web/emu/build.sh`) su **Chromium** (mai Firefox per Web MIDI/AudioWorklet).
    3. Quando le novità sono pronte e testate, si compila il pacchetto hardware `.fwsc` (`./build.sh --release X.Y.Z`) + il pacchetto telefonino `.rfm1` (`ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all`), si copiano su `~/Scrivania/` e `~/dr0go-os-web/`, si flasha sull'FM-1 reale e si fa `git push` su entrambi i repository GitHub.

---

## 2. Stato attuale dell'Hardware (M-VAVE FM-1)
- **Chip:** JieLi AC79 / WL82 (architettura Pi32v2, dual-core).
- **Bootloader installato sull'FM-1 di Rocco:** **`m-bootloader 3.0`** (permanente e anti-brick).
  - **Entrata manuale in Recovery / MIDI Mode:** spegnere (`OFF`), tenere premuto **`PLAY`**, accendere (`ON`), selezionare **`MIDI MODE`** con `OCT-/+` e confermare con **`PLAY`**. La porta ALSA MIDI appare come `FM-1 Update MIDI 1`.
  - **Entrata manuale in USB Download Mode:** tenere premuto **`REC`** all'accensione (o scegliere `DOWNLOAD MODE` nel menu di `PLAY`).
  - **Flash rapido da Linux (quando DR0GO-OS è già avviato):**
    ```bash
    python3 ~/Dr0go-OS/tools/fm1_install.py ~/Dr0go-OS/build/dr0go-os-2.9.4.fwsc --yes
    ```
  - **Nota sull'FM-1 del bro (usato come chiave USB di unbrick):** ha ancora il bootloader originale M-VAVE di fabbrica; in caso di necessità può essere aggiornato in 10 secondi.

---

## 3. Versione attuale: `DR0GO-OS v2.9.4` (Testata e funzionante su hardware)
- **Repository sorgenti:** `~/Dr0go-OS` (GitHub: `skriptico/dr0go-os`, branch `main`).
- **Repository sito web & download:** `~/dr0go-os-web` (pubblica `index.html`, `manual.html`, `felucca.wasm`, `dr0go-os-2.9.4.fwsc`, `dr0go-os-2.9.4.rfm1`).
- **Pacchetto RemoteFM1 (Android/Mobile):** compilato da `~/rocco-os-rfm1/FM1VST/build-rfm1` (`ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all`).

### Fix critici già risolti nella `v2.9.4` (da NON rompere mai!)
1. **Watchdog hardware JieLi al boot (`firmware/src/main.c`):**
   - `fm1_wdt_arm(0x0D)` arma il watchdog prima dell'avvio dei timer; `fm1_ms` non avanza finché non parte `timer5_start()`. Non inserire mai cicli `while (fm1_ms - sp0 < ...)` prima di `timer5_start()`.
2. **Splash screen lampo (`firmware/src/ui_draw.c`):**
   - `static uint16_t dr0go_splash_frames = 0u;` (evita 2,5 secondi di loop glitch all'accensione; la splash hardware di `draw_splash()` si intravede per ~0,4 s e poi entra subito in `HOME`).
3. **Tabella `ENGINES` in `firmware/src/engines.c`:**
   - **NON sostituire mai** gli indici `0..13` originali di Felucca con `&ENG_BIAS`: il core assume che gli indici `9` (`ENGI_PHYS`) e `12` (`ENGI_FM6`) puntino alle rispettive strutture originali.
   - I **13 engine visibili** di `DR0GO-OS` sono registrati nella `giunta giacomella` in coda a `ENGINES` e selezionati tramite `ENGINE_ORDER[NENG_SHOWN]` (`NENG_SHOWN = 13`):
     `BIAS`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `DRUM`.
4. **Motore `RADIO` 100% cromatico (`firmware/src/eng_radio.c`):**
   - `bfo_inc` e `stn_inc` scalano proporzionalmente a `note_p = clamp(m->pitch16 + tune, 0, 127 << 4)` tramite `pitch_inc()`, garantendo intonazione cromatica precisa su tutte le ottave (16 preset shortwave/CW/SSB/noise).
5. **Limiti memoria hardware (`firmware/app.ld`):**
   - `.text` (XIP): max `0x8DFBC` byte (581.564 B) — attualmente ~526 KB (circa 55 KB liberi).
   - `RAM` (`.data` + `.bss`): max `72K` (73.728 B) — attualmente ~63 KB.
   - `POOL`: max `0x5A000` byte (368.640 B) — attualmente ~326 KB.

---

## 4. Comandi rapidi di riferimento
- **Test AddressSanitizer su Linux:**
  ```bash
  cc -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -std=gnu99 -w \
     -Ibuild/gen -Ifirmware/src -Ifirmware/hal -Ifirmware/bsp/chip -Ifirmware/bsp/boards/fm1 \
     tests/hostsim.c -lm -o /tmp/hostsim_asan
  ```
- **Build firmware hardware `.fwsc`:**
  ```bash
  ./build.sh --release X.Y.Z
  cp build/felucca-X.Y.Z.fwsc build/dr0go-os-X.Y.Z.fwsc
  ```
- **Build WebAssembly + `.rfm1` mobile:**
  ```bash
  ./web/emu/build.sh
  touch ~/rocco-os-rfm1/FM1VST/core-glue/felucca_web/core_felucca.c
  ninja -C ~/rocco-os-rfm1/FM1VST/build-rfm1 rfm1_all
  ```

---

## 5. Prossimi punti in agenda
- Due ritocchi sul sito web (`~/dr0go-os-web` / `web/emu/index.html` & `manual.html`).
- Eventuale rifinitura del comportamento del **vinyl jog** al rilascio del tasto.
- Nuove feature DSP / UI su `DR0GO-OS`.

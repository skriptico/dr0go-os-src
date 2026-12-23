# HANDOFF.md — DR0GO-OS (M-VAVE FM-1 Custom Firmware)

Questo documento serve per riprendere immediatamente lo sviluppo di **DR0GO-OS** in una nuova chat mantenendo tutto il contesto tecnico, lo stato attuale dell hardware e il metodo di lavoro condiviso.

---

## 1. Chi siamo e come lavoriamo insieme
- **Autore / Creatore:** Giacomo Brunetti (`skriptico`, account Linux `rocco`), laboratorio Firenze (`FIRENZE LAB`), con la compagna Rossella e il fratello ("il bro").
- **Dinamica di lavoro ("Genius & Butler"):**
  - Chiamare sempre l utente **Giacomo** (o **fra** / **Butler**; l AI viene chiamata **mae** / **maestro** / **Genius**).
  - Spiegare sempre prima cosa si modifica, dove e perche, con passaggi brevi e comandi bash diretti (`git --no-pager` o `| cat`).
  - **Flusso di sviluppo:**
    1. Modifica codice C in `~/Dr0go-OS/firmware/src/` + test AddressSanitizer (`hostsim`) + emulatore web locale (`./web/emu/build.sh` -> `build/emu/felucca.wasm`, copiando anche `web/emu/manual.html` in `build/emu/` e servendo su `http://localhost:8099/index.html`) su **Chromium**.
    2. Ad ogni compilazione si incrementa la versione e si aggiorna `HANDOFF.md`, si compila `.fwsc` + `.rfm1`, si copiano subito su `~/Scrivania/` e `~/dr0go-os-web/`, si verifica `size build/felucca.elf`, si flasha sull FM-1 e si fa `git push` su entrambi i repository GitHub (`skriptico/dr0go-os-src` e `skriptico/dr0go-os`).

---

## 2. Stato attuale dell Hardware (M-VAVE FM-1)
- **Chip:** JieLi AC79 / WL82 (architettura Pi32v2, dual-core).
- **Bootloader installato sull FM-1 di Giacomo:** **`m-bootloader 3.0`** (permanente e anti-brick).
  - **Recovery / MIDI Mode manuale:** spegnere (`OFF`), tenere premuto **`PLAY`**, accendere (`ON`), selezionare **`MIDI MODE`** con `OCT-/+` e confermare con **`PLAY`** (`FM-1 Update MIDI 1`).
  - **USB Download Mode manuale:** tenere premuto **`REC`** all accensione.
  - **Nota sull FM-1 del bro (chiave USB di unbrick):** usato con successo ieri per recuperare un brick al primo tentativo e installare `m-bootloader 3.0`.

---

## 3. Versione attuale: `DR0GO-OS v2.9.5`
- **Repository sorgenti:** `~/Dr0go-OS` (GitHub: `skriptico/dr0go-os-src`, branch `main`).
- **Repository sito web & download:** `~/dr0go-os-web` (GitHub: `skriptico/dr0go-os`, branch `main`).
- **Novita v2.9.5:**
  - **14° motore DSP `PADD` (`firmware/src/eng_pad.c`, 16 preset):** pad ambient evolutivi (`HOME: SLOW / DETN / SHIM / DRFT | EDIT 2: FILT / RESO / WARM / TUNE`).
  - **Insert FX `ACID` (`firmware/src/dr0go_ins.c`):** filtro risonante 4-pole TB-303 / MS-20 in `[FX] Click 3 -> INSRT`.
- **Controlli memoria ELF (`build/felucca.elf`):**
  - `.text` (XIP): `527.832` B / `581.564` B max (~52,5 KB liberi).
  - `.data + .bss` (RAM + POOL): `405.228` B / `442.368` B max (~36,3 KB liberi).
- **Fix critici da NON rompere mai:**
  1. `main.c`: `fm1_wdt_arm(0x0D)` — mai inserire `while (fm1_ms ...)` prima di `timer5_start()`.
  2. `ui_draw.c`: `static uint16_t dr0go_splash_frames = 0u;` (splash lampo).
  3. `engines.c`: non sostituire gli indici `0..13` originali; i 14 engine visibili (`NENG_SHOWN = 14`) sono nella `giunta giacomella` in coda (`BIAS`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `PADD`, `DRUM`).
  4. `eng_radio.c`: `RADIO` 100% cromatico via `pitch_inc()`.
  5. `ui_input.c`: Vinyl Pitch & Nudge su `OCT-`/`OCT+` (tap `<=180ms` = `±1` BPM, hold `>180ms` = `±4` BPM temporaneo con ritorno esatto al rilascio).

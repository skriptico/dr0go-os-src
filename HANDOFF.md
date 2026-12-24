# HANDOFF.md — DR0GO-OS (M-VAVE FM-1 Custom Firmware)

Questo documento serve per riprendere immediatamente lo sviluppo di **DR0GO-OS** in una nuova chat mantenendo tutto il contesto tecnico, lo stato attuale dell hardware e il metodo di lavoro condiviso.

---

## 1. Chi siamo e come lavoriamo insieme
- **Autore / Creatore:** Giacomo Brunetti (`skriptico`, account Linux `rocco`), laboratorio Firenze (`FIRENZE LAB`), con la compagna Rossella e il fratello ("il bro").
- **Dinamica di lavoro ("Genius & Butler"):**
  - Chiamare sempre l utente **Giacomo** (o **fra** / **Butler**; l AI viene chiamata **mae** / **maestro** / **Genius**).
  - Spiegare sempre prima cosa si modifica, dove e perche, con passaggi brevi e comandi bash diretti (`git --no-pager` o `| cat`, UBSan con `-fno-sanitize=shift`).
  - **Flusso di sviluppo:**
    1. Modifica codice C in `~/Dr0go-OS/firmware/src/` + test AddressSanitizer (`hostsim`) + emulatore web locale (`./web/emu/build.sh` -> `build/emu/felucca.wasm`, copiando anche `web/emu/manual.html` in `build/emu/` e servendo su `http://localhost:8099/index.html`) su **Chromium**.
    2. Ad ogni compilazione release si incrementa la versione e si aggiorna `HANDOFF.md`, si compila `.fwsc` + `.rfm1` con `AC79_SDK=/home/rocco/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=/home/rocco/.jieli/toolchain python3 tools/build.py --release X.Y.Z`, si copiano subito su `~/Scrivania/` e `~/dr0go-os-web/`, si verifica `size build/felucca.elf`, si flasha sull FM-1 e si fa `git push` su entrambi i repository GitHub (`skriptico/dr0go-os-src` e `skriptico/dr0go-os`).

---

## 2. Stato attuale dell Hardware (M-VAVE FM-1)
- **Chip:** JieLi AC79 / WL82 (architettura Pi32v2, dual-core).
- **Bootloader installato sull FM-1 di Giacomo:** **`m-bootloader 3.0`** (permanente e anti-brick).
  - **Recovery / MIDI Mode manuale:** spegnere (`OFF`), tenere premuto **`PLAY`**, accendere (`ON`), selezionare **`MIDI MODE`** con `OCT-/+` e confermare con **`PLAY`** (`FM-1 Update MIDI 1`).
  - **USB Download Mode manuale:** tenere premuto **`REC`** all accensione.
  - **Nota sull FM-1 del bro (chiave USB di unbrick):** usato con successo per recuperare un brick e installare `m-bootloader 3.0`.

---

## 3. Versione attuale: `DR0GO-OS v2.9.7`
- **Repository sorgenti:** `~/Dr0go-OS` (GitHub: `skriptico/dr0go-os-src`, branch `main`).
- **Repository sito web & download:** `~/dr0go-os-web` (GitHub: `skriptico/dr0go-os`, branch `main`).
- **Novita v2.9.6 & v2.9.7 (`firmware/src/seq.c`, `firmware/src/ui_input.c`, `firmware/src/ui_draw.c`):**
  1. **Piano Roll — 4 Tasti Neri Comando illuminati (`F#3, G#3, A#3, C#4`):**
     - **In Step Recording da fermo (`REC` attivo, `PLAY` fermo):** `F#3 = BACK` (indietro di 1 step), `G#3 = REST` (pausa + avanza), `A#3 = TIE` (lega nota precedente + avanza), `C#4 = LEN` (cicla 15 lunghezze: `2, 3, 4, 6, 8, 9, 12, 16, 23, 24, 32, 36, 47, 48, 64`).
     - **303 Acid Accent + Slide rapido:** tenere premuto **`ARP` + Nota** in Step Recording da fermo inserisce istantaneamente `SF_ACCENT | SF_SLIDE` (`303 ACC+SLIDE`).
     - **In `PLAY` sul Piano Roll (senza Live Rec):** `F#3 = PATTERN REV` (inverte ordine step), `G#3 = MELODY INV` (ribalta note a specchio), `A#3 = SHIFT +1 STEP` (rotazione circolare), `C#4 = LEN` (cambio lunghezza al volo). Tutte con Undo salvato.
  2. **Performance Mixer Live (`[TRK]`):** i 4 tasti bianchi `C4, D4, E4, F4` fanno **MUTE / LIVE** istantaneo di T1..T4 (LED acceso = traccia attiva); i 4 tasti neri `C#4, D#4, F#4, G#4` (sempre illuminati in `[TRK]`) fanno **SOLO / UNSOLO ALL** istantaneo di T1..T4.
  3. **Step Arpeggiator stile MicroKORG (`[ARP]`):** i primi 8 tasti bianchi (`F3..F4`) sono gli 8 step ritmici ON/OFF con LED in tempo reale; `F#3` resetta tutti gli 8 step su ON (`XXXXXXXX`).
  4. **Tasti `[ARP]` ed `[ENV]`:** click corto naviga le pagine (`ARP 1/2`, `ENV 1/2`); click lungo (`> 0.3s`) attiva **Scramble** (su `ARP`) ed **Evolve** (su `ENV`).
  5. **Auto-Duplicate Elektron Model:Cycles (`16 -> 32 -> 48 -> 64`) & Fix `DRUM` grid bank (`dr0go_on_slen_change` in `ui_input.c`):** espandendo `P_SLEN` da 16 a 32/48/64 copia i primi 16 step sugli step nuovi vuoti; riducendo `P_SLEN` riallinea `ui.bank` e `ui.cursor` evitando la scomparsa dei pallini sulla griglia `DRUM`.
  6. **Page Loop (`GLO + SEQ` in `STEP`/`GRID`):** blocca/sblocca la riproduzione della traccia selezionata sui soli 16 step della pagina corrente (`dr0go_page_loop_trk` / `dr0go_page_loop_bank` in `seq.c`), funzionante su tutti i 14 motori.
  7. **Sample cleanup (`tools/gen_samples.py`):** `FLUTE` e `SAX` convertiti in alias di `PIANO` (~60 KB di Flash liberati).
- **Novita precedenti (v2.9.5):**
  - **14° motore DSP `PADD` (`firmware/src/eng_pad.c`, 16 preset)** + **Insert FX `ACID` (`firmware/src/dr0go_ins.c`)**.
- **Fix critici da NON rompere mai:**
  1. `main.c`: `fm1_wdt_arm(0x0D)` — mai inserire `while (fm1_ms ...)` prima di `timer5_start()`.
  2. `ui_draw.c`: `static uint16_t dr0go_splash_frames = 0u;` (splash lampo).
  3. `engines.c`: non sostituire gli indici `0..13` originali; i 14 engine visibili (`NENG_SHOWN = 14`) sono nella `giunta giacomella` in coda (`BIAS`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `PADD`, `DRUM`).
  4. `eng_radio.c`: `RADIO` 100% cromatico via `pitch_inc()`.
  5. `ui_input.c`: Vinyl Pitch & Nudge su `OCT-`/`OCT+` (tap `<=180ms` = `±1` BPM, hold `>180ms` = `±4` BPM temporaneo con ritorno esatto al rilascio).

  6. **Bare-metal Pi32v2:** mai usare `snprintf` / `sprintf` nei file C firmware (manca la libc); formattare i numeri a mano in buffer `char`.

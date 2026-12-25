# HANDOFF.md — DR0GO-OS (M-VAVE FM-1 Custom Firmware)

## 1. Chi siamo e metodo di lavoro
- **Autore:** Giacomo Brunetti (`skriptico`, Linux `rocco`), Firenze (`FIRENZE LAB`), con la compagna Rossella, la mamma Gisella, la sorella "la Cecca", il cognato Michele e il fratello ("il bro").
- **Dinamica ("Genius & Butler"):** ricordare che Giacomo e' orgogliosamente palloso al punto giusto; chiamare sempre l'utente variando tra **Giacomo**, **Giacomi'**, **Giacomino**, **Giacomella**, **Giacomerda**, **giacomeider**, **ceppicone** (come fa Rossella!) o **fra**; spiegare prima cosa si modifica, dove e perché, con passaggi brevi (`| cat`, UBSan `-fno-sanitize=shift`).
- **Build & Release (`v3.0.4`):**
  1. WASM: `./web/emu/build.sh && cp web/emu/manual.html build/emu/` (test su `http://localhost:8099/index.html` in Chromium).
  2. Firmware: `AC79_SDK=/home/rocco/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=/home/rocco/.jieli/toolchain python3 tools/build.py --release X.Y.Z`
  3. Package `.rfm1`: `python3 tools/fm1pkg_make.py build/felucca.bin build/loader/ota.bin build/dr0go-os-X.Y.Z.rfm1 --sdk /home/rocco/fw-AC79_AIoT_SDK`
  4. Flash: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`
  5. Deploy: copiare `.fwsc` + `.rfm1` su `~/Scrivania/` e `~/dr0go-os-web/` (insieme a `build/emu/*`) e fare `git push` su `skriptico/dr0go-os-src` e `skriptico/dr0go-os`.

## 2. Hardware M-VAVE FM-1
- **Bootloader:** `m-bootloader 3.0` installato (recovery manuale: spegnere, tenere `PLAY`, accendere, `MIDI MODE`).
- **Margini attuali (`v3.0.4`):** `text = 468368 B`, `data = 456 B`, `bss = 404824 B` (~110 KB Flash e ~52 KB RAM/Pool liberi).

## 3. Novità implementate (`v2.9.5` -> `v3.0.4`)
- **14 Motori DSP Custom (`NENG_SHOWN = 14` in `engines.c`):** `BIAS`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `PADD` (`eng_pad.c`, 16 preset), `DRUM`.
- **Insert FX `ACID` (`dr0go_ins.c`):** filtro risonante stile TB-303 con overdrive.
- **Piano Roll 4 Tasti Neri Comando (`F#3, G#3, A#3, C#4` in `ui_input.c`):**
  - *Step Rec da fermo:* `BACK`, `REST`, `TIE`, `LEN` (15 lunghezze: `2, 3, 4, 6, 8, 9, 12, 16, 23, 24, 32, 36, 47, 48, 64`) + **`ARP` + Nota = `303 ACC+SLIDE`**.
  - *Playback Live:* `PATTERN REV`, `MELODY INV`, `SHIFT +1 STEP`, `LEN` (tutti con Undo).
- **Auto-Duplicate Elektron Model:Cycles (`16 -> 32 -> 48 -> 64`) & Fix Griglia `DRUM` (`dr0go_on_slen_change`):** espandendo `P_SLEN` duplica i primi 16 step sugli step vuoti; riducendo `P_SLEN` riallinea `ui.bank` e `ui.cursor`.
- **Page Loop (`GLO + SEQ` in `STEP`/`GRID`):** blocca/sblocca la riproduzione sui 16 step della pagina corrente (`PG 1..4`) su tutti i 14 motori.
- **Performance Mixer (`[TRK]`):** `C4..F4` = `MUTE/LIVE`; `C#4..G#4` (tutti e 4 illuminati) = `SOLO/UNSOLO ALL`.
- **Step Arpeggiator stile MicroKORG (`[ARP]`):** `F3..F4` = 8 step ON/OFF con LED; `F#3` = Reset (`XXXXXXXX`). Click corto su `ARP`/`ENV` sfoglia le pagine; click lungo (`> 0.3s`) attiva `Scramble`/`Evolve`.
- **Sample cleanup (`tools/gen_samples.py`):** `FLUTE` e `SAX` convertiti in alias di `PIANO` (~62 KB Flash recuperati).

## 4. Regole critiche da NON rompere mai
1. `main.c`: `fm1_wdt_arm(0x0D)` — mai `while (fm1_ms ...)` prima di `timer5_start()`.
2. `ui_draw.c`: `static uint16_t dr0go_splash_frames = 0u;`.
3. `engines.c`: non toccare gli indici `0..13` originali; tenere i 14 motori custom nella `giunta giacomella` in coda.
4. `eng_radio.c`: `RADIO` 100% cromatico via `pitch_inc()`.
5. `ui_input.c`: Vinyl Pitch & Nudge su `OCT-`/`OCT+` (tap `<=180ms` = `±1` BPM, hold `>180ms` = `±4` BPM temporaneo).
6. Bare-metal Pi32v2: **mai** usare `snprintf`/`sprintf` nel firmware (manca la libc).

- **Preset curation (`v3.0.4`):** snelliti i preset dei motori eliminando 160+ riempitivi (`RADIO`: 2 preset `7.050 MHZ` e `NUMBERS`; `SNARE`: 4; `CLAP`: 4; `ELDER`: 22; `KICK`: 16; `BIAS`/`RUNGLER`/`PUNCH`/`FERAL`: 12; `TINY`: 10).
- **Sistema `GLO` = `FUNC` Elektron (`v3.0.4`):** `GLO + SEQ` = `PAGE LOOP (PG 1..4)`; `GLO + LFO` = `LFO MACRO` (`ACID WOBBLE` / `TIMBRE MORPH` / `TAPE VIBRATO` / `OFF`); `GLO + ARP` (tenuto in `PLAY`) = `FILL: RATCHET 3x` momentaneo.
- **MIDI OUT Chord Memory (`GLO + FX` — `v3.0.4`):** cicla 5 modalità accordo su MIDI OUT per la traccia attiva (`OFF`, `MIN7`, `MIN9`, `SUS4`, `5TH+OCT`) suonando con un solo dito mentre l'FM-1 suona la nota fondamentale interna.
- **Prossimo obiettivo (`v3.0.4`):** potenziamento **CV/Gate OUT** sul jack stereo TRS (`firmware/src/cv.c`).
- **UI Tight & Oscilloscopio coordinato (`v3.0.4`):** rimossi tutti i glitch pesanti e le forme SVG da `ui_draw.c` per una UI 100% tight; oscilloscopio `1px` coordinato al colore `T_ACCENT` della UI.
- **UI Tight & Splash Cinghialino HD (`v3.0.4`):** rimossi tutti i glitch pesanti e le forme SVG per una UI 100% tight; oscilloscopio `1px` blu/ciano coordinato (`T_ACCENT`); splash screen al boot (~1.1s, saltabile toccando un tasto) con il vero Cinghialino DR0GO `96x60` anti-aliased (`firmware/src/dr0go_boar.h`).

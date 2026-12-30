# Dr0go-OS — Handoff Operativo (`v3.5.0`)

## Stato Attuale (Pronto per GitHub Release `v3.5.0` — Deadline: 3 Gennaio 2027)
- **Hardware & Firmware (`v3.5.0`):** compilato, testato e flashato sul M-VAVE FM-1 fisico (`build/dr0go-os-3.5.0.fwsc`, `build/dr0go-os-3.5.0.rfm1`, copie anche in `~/Scrivania/`).
- **15 Motori Calibrati (`ENGINE_ORDER`):** `BIAS`, `KETCH`, `EMI`, `RUNGLER`, `PUNCH`, `FERAL`, `ELDER`, `TINY`, `KICK`, `SNARE`, `CLAP`, `HIHAT`, `CHORD`, `RADIO`, `DRUM`.
  - `KICK`, `SNARE`, `CLAP`, `HIHAT`: tracking cromatico su tutta la tastiera (`m->pitch16`), `KICK` con rampa anti-click morbida e decay fino a ~3.5s.
  - `FERAL`, `RUNGLER`, `CHORD`, `EMI`: headroom calibrati, `DIST = 0` sui pad/accordi, release morbido su `EMI`, preset curati e sfoltiti.
- **Insert FX & Strumenti Generativi:**
  - `FRZRV` (FX #18): Hadamard 4x4 Breathing Cathedral & Auto-Retrigger Freeze Reverb (`18.4 KB` `.pool`, headroom `> 9.6 KB`).
  - Griglia `DRUM`: tap `C#5` = **Clear Row** (o `C#5` + bianco = Accent), tap `D#5` = **Row Random Classico** (5 stili), tap `F#5` = **Row Random Follia**, press lungo `> 0.35s` su `D#5`/`F#5` = **Random All (8 righe)**, LED guida su `C#5`/`D#5`/`F#5`.
  - Piano Roll: Turing Shift Register (`F#4`, `G#4`, `A#4`, `C#5`), Markov Call & Response (`D#5`), Genie Sparkle (`F#5`).
  - UI: zero modali luppanti (azioni rapide su `ui_message` nell'header), `ABOUT` su device completo.
- **Web & GitHub (`dr0go-os-src` & `dr0go-os`):** Emulatore WASM, Web Flasher USB 1-Click (`webapp/installer/`), Manuale Chiaro/Scuro (`manual.html`) e `README.md` con **Giacomo Brunetti (@skriptico) & Gemini** allineati.

## Prossimi Passi (Nuova Conversazione)
1. **Creare la GitHub Release Ufficiale `v3.5.0`** su `dr0go-os-src` e `dr0go-os` allegando `dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1` (`GPL-3.0-only`).
2. **Schede di Lancio Community (EN/IT):** testi pronti per Patchstorage, Reddit (`r/synthesizers`), Discord FM-1/Felucca e PR per listing nella tabella ufficiale di `hugelton/felucca-bsp`.

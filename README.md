# DR0GO-OS v3.5.0 — Custom Boutique Firmware for M-VAVE FM-1

> **Created by Giacomo Brunetti (@skriptico) & Gemini** · Forked from Felucca by Leo Kuroshita / Hügelton Instruments (`GPL-3.0-only`).

**DR0GO-OS** is an open-source custom synthesizer and groovebox firmware for the **M-VAVE FM-1** (JieLi AC791N / `pi32v2`), forked from [Felucca](https://github.com) by **Leo Kuroshita (@kurogedelic), Hügelton Instruments** (`GPL-3.0-only`).

## Links & Web Tools
- **Try in Browser, Manual & 1-Click USB Web Installer:** [skriptico.github.io/dr0go-os](https://github.io)
- **Source Code Repository (`GPL-3.0-only`):** [https://github.com](https://github.com)
- **Upstream Felucca Repository:** [https://github.com](https://github.com)

## Key Additions in DR0GO-OS v3.5.0
- **14 Synthesis Engines:** `ANALOG`, `PHASE`, `LOFI`, `SAMPLE`, `VOICE`, `TRIO`, `WHEEL`, `GRAIN`, `PHYS`, `DRUM`, `NOISE`, `FM6`, `SLICE`, `KETCH`, `EMI`, plus custom engines (`RUNGLER`, `PUNCH`, `KICK`, `FERAL`, `ELDER`, `TINY`).
- **18 Track Insert Effects (`OFF .. FRZRV`):** including `COMP`, `RING`, `DEST`, `EQ3`, `GEQ`, `SUBH`, `ACID` (24dB/oct resonant ladder), `GRAIN` (4-grain pitch-cloud & shimmer), and **`FRZRV`** (Breathing 4x4 Hadamard Cathedral & Auto-Retrigger Lossless Infinite Freeze Reverb).
- **Generative Sequencer & Performance Tools:**
  - **64-bit Turing Shift Register** (`5..64` steps + `SUPER FREEDOM`) on the Piano Roll.
  - **Markov Call & Response** (`BACH`, `SATIE`, `APHEX`, `DUB ECHO`) on `D#5` and **Genie Sparkle** on `F#5`.
  - **Drum Single-Row Randomizer:** select any drum lane (`F#3`) and press `D#5` (Regular Groove) or `F#5` (Wild IDM/Breakcore).
  - **Per-Lane Drum Channel Strip** (hold any drum pad + turn `KNOB 1..4` for `VOL`, `TUNE`, `DECY`, `TONE`).

## Credits & Licences
- **DR0GO-OS & Felucca:** Licensed under **GNU GPL-3.0-only** (see `LICENSE`, `LICENSING.md`, and `CREDITS.md`).
- **Engines (`Felucca-Engines`):** **MIT** | **Hardware Layer (`felucca-bsp`):** **MPL-2.0** | **Samples & Mascot Art:** **CC0 1.0**.
- Full contributor acknowledgements for upstream Felucca and DR0GO-OS are listed in [`CREDITS.md`](CREDITS.md).

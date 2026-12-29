# Credits

Felucca is Leo Kuroshita's ([@kurogedelic](https://github.com/kurogedelic), [Hügelton Instruments](https://hugelton.com)). It uses and
thanks the work below; each keeps its own licence (see [LICENSE](LICENSE), [LICENSING.md](LICENSING.md) and [LICENSES/](LICENSES/)).

- **[Hügelton Instruments](https://hugelton.com)** (Leo Kuroshita, [@kurogedelic](https://github.com/kurogedelic)):
  Felucca itself; the DRUM voices and kits; the Hügelton Sample
  Pack (the drum samples, CC0 1.0); the [Fukiai](https://github.com/hugelton/Fukiai) icon
  font ([MIT](LICENSES/MIT-Fukiai.txt)); the ANALOG, LOFI, TRIO, WHEEL, NOISE and PHASE engines
  ([Felucca-Engines](https://github.com/hugelton/Felucca-Engines), [MIT](LICENSES/MIT-Felucca-Engines.txt))
- Fonts: [Inter Tight](https://github.com/rsms/inter-tight) by The Inter Project Authors, [SIL OFL 1.1](LICENSES/OFL-InterTight.txt);
  the browser emulator's labels: [DotGothic16](https://github.com/fontworks-fonts/DotGothic16) by The DotGothic16 Project Authors, [SIL OFL 1.1](LICENSES/OFL-DotGothic16.txt)
- Samples: [Versilian Studios](https://versilian-studios.com/) [VSCO-2 Community Edition](https://github.com/sgossner/VSCO-2-CE) and [VCSL](https://github.com/sgossner/VCSL), CC0 1.0: the SAMPLE sets, also SLICE's PIANO and PIANO HD ([attribution](assets/samples-cc0/ATTRIBUTION.txt))
- VOICE engine: after [klattsch](https://github.com/tgies/klattsch) by Tony Gies (MIT); formant data from Klatt (1980) and Hillenbrand et al. (1995)
- PHYS engine: models ported from [DaisySP](https://github.com/electro-smith/DaisySP) by Electrosmith and Emilie Gillet ([MIT](LICENSES/MIT-DaisySP.txt)) and from Emilie Gillet's [eurorack](https://github.com/pichenettes/eurorack) code ([MIT](LICENSES/MIT-Rings.txt))
- FM6 engine: msfa from [Dexed](https://github.com/asb2m10/dexed) by Google Inc. and Pascal Gauthier ([Apache-2.0](LICENSES/Apache-2.0-msfa.txt))
- ADPCM engine (kept in the tree, off by default: `FELUCCA_ADPCM=1`): its DSP from snes_spc by Shay Green ([LGPL-2.1-or-later](LICENSES/LGPL-2.1-snes_spc.txt)), ported by [ugotworms](https://github.com/ugotworms) (#172)
- Hardware layer: [felucca-bsp](https://github.com/hugelton/felucca-bsp) ([MPL-2.0](LICENSES/MPL-2.0-felucca-bsp.txt)), maintained by
  [charlesvestal](https://github.com/charlesvestal) and [keremimo](https://github.com/keremimo); its authors in `firmware/bsp/NOTICE`
- Second core: [Melodee](https://github.com/keremimo/melodee)'s by [keremimo](https://github.com/keremimo), with the start and API of
  [X0X](https://github.com/charlesvestal/fm1-x0x) by [charlesvestal](https://github.com/charlesvestal) (in felucca-bsp); the parts' split,
  measurements and hardening after [Jangada](https://github.com/zednaked/jangada) by [zednaked](https://github.com/zednaked) (GPL-3.0)
- AFTERTOUCH's key pressure: after [fm1-base](https://github.com/charlesvestal/fm1-base) by [charlesvestal](https://github.com/charlesvestal) ([MPL-2.0](LICENSES/MPL-2.0-felucca-bsp.txt); `firmware/src/keytouch.{c,h}`)
- Browser emulator: after [X0X](https://github.com/charlesvestal/fm1-x0x) by [charlesvestal](https://github.com/charlesvestal) (GPL-3.0), a Felucca fork whose browser build showed the way
- Package format and boot files: [JieLi AC79 SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK) ([Apache-2.0](LICENSES/Apache-2.0.txt); three of its files are in every package, none in this tree)
- Contributions: [keremimo](https://github.com/keremimo) (white-key scales, #2), [ChanceTheMaker](https://github.com/ChanceTheMaker)
  (TRS MIDI, bend, sustain and clock, palettes, favourites, editor display settings: #8, #10, #11, #12),
  [andreahaku](https://github.com/andreahaku) (sample recording and trim, #29; SLICE manual slices and tests, #27, #22),
  [spinkham](https://github.com/spinkham) (the boot fix for 0.9 projects, #111; the emulator's MIDI knobs, #182),
  [ugai](https://github.com/ugai) (the Try page's horizontal knob drag, #240),
  [zednaked](https://github.com/zednaked) (ratchets, #100),
  [jasonpersinger](https://github.com/jasonpersinger) (the ROOM reverb click fix, #121),
  [renebohne](https://github.com/renebohne) (MIDI Program Change, #179),
  [gospodindilly-ops](https://github.com/gospodindilly-ops) (the second core, #247),
  [bonszaimusic](https://www.youtube.com/@bonszaimusic) / [fgunited](https://github.com/fgunited)
  (external MIDI-clock sequencer and ARP phase drift fix, #269; TRS MIDI clock timestamping under CC load, #258;
  STEP REC during playback, #256)

## DR0GO-OS (`v3.5.0`) — Credits, Licences & Inspirations
- **Core Development & DSP Architecture:** **Gemini** (AI DSP/Firmware Engineering) & **Giacomo** (`scriptico@gmail.com` / [@skriptico](https://github.com)) — Project Direction, Sound Design, Preset Curation & Hardware Testing.
- **Repositories & Online Manual:**
  - Source Code (`GPL-3.0-only`): [https://github.com](https://github.com)
  - Web Emulator, Web USB Flasher & Official Manual: [skriptico.github.io/dr0go-os](https://github.io)
- **Upstream Firmware & Base Engines (`BIAS`, `DRUM`):** [Leo Kuroshita / Hügelton Instruments](https://github.com) (`Felucca`, `GPL-3.0-only`).
- **Custom Engines & DSP Inspirations:**
  - **`RUNGLER`:** inspired by the *Benjolin* and Rungler shift-register circuit by **Rob Hordijk**.
  - **`PUNCH` & `KICK`:** inspired by classic analog drum machines (**Roland TR-808 / TR-909**) and open-source drum synthesis by **Émilie Gillet (Mutable Instruments)**.
  - **`FERAL`:** inspired by West Coast wavefolding and cross-feedback synthesis (**Buchla / Make Noise — Tony Rolando & Alessandro Cortini**).
  - **`ELDER`:** inspired by spectral additive and modal resonator synthesis (**Émilie Gillet / Mutable Instruments**).
  - **`TINY`:** inspired by 8-bit sound chips (**MOS SID**, **Game Boy DMG**) and handheld micro-synths (**Hügelton Pocket Eight / P.O.S.G.**).
  - **`KETCH` & `EMI`:** inspired by physical-modeling plucked string / Karplus-Strong resonators and warm ensemble string synthesizers.
  - **`FRZRV` (Insert FX #18):** 4x4 Hadamard Feedback Delay Network (FDN) Cathedral & Auto-Retrigger Lossless Infinite Freeze Reverb.
- **Mascot Artwork (`wild-boar.png` / `dr0go_boar.h`):** Public Domain **CC0 1.0** vector silhouette (`SVGrepo` / `Openclipart`), quantized to 2-bit anti-aliased bitmap under `CC0 / GPL-3.0-only`.

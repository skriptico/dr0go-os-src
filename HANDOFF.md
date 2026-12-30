# Dr0go-OS — Handoff Operativo (`v3.5.0`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca `GPL-3.0-only`, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Repository:** `~/Dr0go-OS` -> `https://github.com` (sorgenti C) | `~/dr0go-os-web` -> `https://github.com` (GitHub Pages: `https://github.io`).
- **Sorgenti chiave:** `firmware/src/` (`ui_input.c`, `ui_menu.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `fx.c`, `params.c`, `eng_drum.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.
- **Fast Web Test (2s):** `./web/emu/build.sh && cp web/emu/index.html web/emu/manual.html build/emu/` -> `http://localhost:8080`.

## Prossimi Passi (Check Notturno -> Release Ufficiale 3 Gennaio 2027)
1. **Audit Pagine Web, Restyling Manuale & Sfoltimento Preset Duplicati:**
   - **Restyling `manual.html`:** rifare il look del manuale online in una versione chiara, classica e ultra-leggibile (tipografia pulita, contrasto alto, eventuale toggle Chiaro/Scuro) prima del push finale.
   - Applicare eventuali fix emersi dal controllo manuale delle 5 pagine pubblicate (`skriptico.github.io/dr0go-os/`, `webapp/installer/`, `manual.html`, `dr0go-os-src`, `dr0go-os`).
   - Rimuovere i preset duplicati/superflui dalla lista raccolta dall'utente dopo l'ascolto notturno e riflashare i binari definitivi.
2. **Creazione GitHub Release Ufficiale (`v3.5.0`):**
   - Creare tag + GitHub Release (`gh release create v3.5.0` o interfaccia web) su `dr0go-os-src` e `dr0go-os` allegando `dr0go-os-3.5.0.fwsc` e `dr0go-os-3.5.0.rfm1` + Release Notes complete (`GPL-3.0-only`).
3. **Schede di Lancio Community & Portali Firmware:**
   - Preparare testo di presentazione pronto per Patchstorage, Reddit, Discord FM-1/Felucca e (opzionale) listing su `hugelton/felucca-bsp`.

## Vincoli Critici (Non Rompere)
- **Headroom `.pool` & `INS_DESC[][3]` (`dr0go_ins.c` / `params.c` / `fx.c`):**
  - `build.py` richiede almeno `8192 B` di headroom in `.pool`: `frz_fdn` deve restare `[4][2304]` (`18.4 KB`, headroom attuale `9636 B` — NON aumentare a `3072` o `4096`).
  - `INS_DESC[][3]` ha dimensione implicita `[]` per coprire tutte le 19 voci `N_ITYPE` (`OFF .. FRZRV`).
  - In `fx.c` (`mix_part`), mantenere `else if (t->p[P_ITYPE] == IT_FRZRV) { t->tail = 64; memset(b, 0, n * sizeof(int32_t)); }` prima dello spegnimento `t->tail`.
  - Aritmetica DSP 32-bit overflow-free: evitare divisioni 64-bit e moltiplicazioni `int32_t` che superino `2^31 - 1` (es. `vg` pre-shiftato in `IT_GRAIN`).
- **Continuità di Fase & Anti-Click Step (`v3.2.2`–`v3.4.0`):** in `voice.c` (`env_tick`), rampa minima d'attacco `ast <= (1u << 22)` (~2.9 ms); in `ketch_note_on`, `emi_note_on`, `chord_note_on`, NON azzerare fasi/filtri quando `v->active && v->stage != 0`.
- **Canvas GFX & Colori ST7789 (`gfx.c` / `ui_draw.c`):** `cv_px` ha max `2880` pixel (`CV_MAX`). Colori custom in `cv_text()` richiedono `swap16(acc_col)` (mentre `0xFFFFu` e `T_THEME` sono già pre-swappati). Niente viola (`0xF81Fu`) nelle modali.
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti):**
  - 5 tasti neri bassi: `1(F#3)=Reverse` (o seleziona riga su griglia `DRUM`), `3(G#3)=Invert`, `5(A#3)=Shift`, `8(C#4)=CycleLen`, `10(D#4)=ScaleSpread`.
  - 6 tasti neri alti: `13(F#4)=Turing Prob`, `15(G#4)=Turing Len/Mutate`, `17(A#4)=Live Scale/Root`, `20(C#5)=Turing Capture`, `20(C#5)=Turing Capture` (su griglia `DRUM`: tap = **Clear Row**, hold+bianco = Accent), `22(D#5)=Markov Call & Response` (su griglia `DRUM`: tap = **Row Random Classico 5 stili**, hold 0.35s = **Random All Classico**), `25(F#5)=Genie Sparkle` (su griglia `DRUM`: tap = **Row Random Follia**, hold 0.35s = **Random All Follia**).
  - `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).
- **Navigazione Tasti FM-1:** `LAYER_SEQ` e `LAYER_EDIT` hanno double-tap lock disattivato (`ui_layer.c`); in `GR_ROLL`, `[EDIT]` cancella lo step (`[HOME]` -> `[EDIT]` 3/4 click apre `LANES`/`LANES 2`; `[SAVE]` tenuto 0.5s = Undo).

## Moduli Chiusi (`v3.5.0`)
- Insert FX #18 `FRZRV`: Boutique Breathing Hadamard 4x4 Cathedral & Auto-Retrigger Lossless Infinite Freeze Reverb (`SIZE`, `DAMP`, `FRZE > 90`, `MIX`) + 2-pole silky smoothing + +2 dB freeze presence (`24KB`->`18.4KB` `.pool` fit) (`v3.5.0`)
- Drum Single-Row Randomizer sulla griglia `DRUM` (`ui.lane` + `D#5` Regolare / `F#5` Follia IDM/Breakcore con `grid_hit()`, LED guida e `ui_message()` zero-lag) (`v3.5.0`)
- Fix overflow 32-bit su `IT_GRAIN` & dimensione implicita `INS_DESC[][3]` (`v3.5.0`)
- Modali Boutique con border unico pulito, font grande `&AF_L` (28px ROM), barra countdown animata e cinghialino CC0 (`dr0go_boar.h`) (`v3.5.0`)
- `ABOUT / CREDITS` completo con impaginazione corretta (`y + 206`), tutti i coder originali (`MENU_CREDITS`), licenze (`GPL-3.0-only`/`MIT`/`MPL-2.0`/`CC0`) e link GitHub completi (`v3.5.0`)
- Pulizia repository GitHub (`dr0go-os-src` & `dr0go-os`) + Web Flasher USB 1-Click (`webapp/installer/`) + `README.md` / `CREDITS.md` / `manual.html` allineati (`v3.5.0`)

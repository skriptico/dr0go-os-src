# Dr0go-OS — Handoff Operativo (`v3.5.0`)

## Target & Architettura
- **Hardware / SoC:** M-VAVE FM-1 (JieLi AC791N / `pi32v2`, fork di Felucca `GPL-3.0-only`, output in `build/` -> `.bin` / `.fwsc` / `.rfm1`).
- **Repository:** `~/Dr0go-OS` -> `https://github.com` (sorgenti C) | `~/dr0go-os-web` -> `https://github.com` (GitHub Pages: `https://github.io`).
- **Sorgenti chiave:** `firmware/src/` (`ui_input.c`, `ui_menu.c`, `ui_draw.c`, `ui_graph.c`, `seq.c`, `perform.c`, `dr0go_ins.c`, `fx.c`, `params.c`, `eng_drum.c`, `eng_emi.c`, `eng_ketch.c`, `dr0go_boar.h`).
- **Build & Flash:** `AC79_SDK=~/fw-AC79_AIoT_SDK JIELI_TOOLCHAIN=~/.jieli/toolchain python3 tools/build.py --release X.Y.Z` | Flash USB: `python3 tools/fm1_install.py build/dr0go-os-X.Y.Z.fwsc --yes`.
- **Fast Web Test (2s):** `./web/emu/build.sh && cp web/emu/index.html web/emu/manual.html build/emu/` -> `http://localhost:8080`.

## Prossimi Passi (Dopo Flash `v3.5.0` -> Release 1 Gennaio 2027)
1. **Pulizia Repository GitHub & Paginette Credits/About:** ispezionare `~/Dr0go-OS` e `~/dr0go-os-web` per rimuovere vecchi file/manuali residui fatti in corso d'opera, allineando `README.md`, `CREDITS.md` e pagine GitHub con tutte le attribuzioni (`GPL-3.0-only`, `MIT`, `MPL-2.0`, `CC0`).
2. **Sfoltimento Preset Duplicati/Superflui:** applicare la lista di timbri duplicati annotata dall'utente dopo l'ascolto notturno per ripulire i banchi.
3. **Audit Ottimizzazione Finale & Release Pack Ufficiale (1 Gennaio 2027):** verifica finale CPU/RAM/Flash e pacchetto pronto per distribuzione pubblica.

## Vincoli Critici (Non Rompere)
- **Insert FX `INS_DESC[][3]` & Tail `IT_FRZRV` (`params.c` / `fx.c` / `dr0go_ins.c`):**
  - `INS_DESC[][3]` ha dimensione implicita `[]` per coprire tutte le 19 voci `N_ITYPE` (`OFF .. FRZRV`).
  - In `fx.c` (`mix_part`), mantenere `else if (t->p[P_ITYPE] == IT_FRZRV) { t->tail = 64; memset(b, 0, n * sizeof(int32_t)); }` prima dello spegnimento `t->tail`.
  - Aritmetica DSP 32-bit overflow-free: evitare divisioni 64-bit e moltiplicazioni `int32_t` che superino `2^31 - 1` (es. `vg` pre-shiftato in `IT_GRAIN`).
- **Continuità di Fase & Anti-Click Step (`v3.2.2`–`v3.4.0`):** in `voice.c` (`env_tick`), rampa minima d'attacco `ast <= (1u << 22)` (~2.9 ms); in `ketch_note_on`, `emi_note_on`, `chord_note_on`, NON azzerare fasi/filtri quando `v->active && v->stage != 0`.
- **Canvas GFX & Colori ST7789 (`gfx.c` / `ui_draw.c`):** `cv_px` ha max `2880` pixel (`CV_MAX`). Colori custom in `cv_text()` richiedono `swap16(acc_col)` (mentre `0xFFFFu` e `T_THEME` sono già pre-swappati). Niente viola (`0xF81Fu`) nelle modali.
- **Tastiera Fisica FM-1 (`F3 .. G5`, 27 tasti):**
  - 5 tasti neri bassi: `1(F#3)=Reverse` (o seleziona riga su griglia `DRUM`), `3(G#3)=Invert`, `5(A#3)=Shift`, `8(C#4)=CycleLen`, `10(D#4)=ScaleSpread`.
  - 6 tasti neri alti: `13(F#4)=Turing Prob`, `15(G#4)=Turing Len/Mutate`, `17(A#4)=Live Scale/Root`, `20(C#5)=Turing Capture`, `22(D#5)=Markov Call & Response` (su griglia `DRUM`: **Row Random Regolare**), `25(F#5)=Genie Sparkle` (su griglia `DRUM`: **Row Random Follia IDM/Breakcore**).
  - `NENG_SHOWN` deve restare `<= 14` (`ly_init_fits` in `ui_layer.c`).
- **Navigazione Tasti FM-1:** `LAYER_SEQ` e `LAYER_EDIT` hanno double-tap lock disattivato (`ui_layer.c`); in `GR_ROLL`, `[EDIT]` cancella lo step (`[HOME]` -> `[EDIT]` 3/4 click apre `LANES`/`LANES 2`; `[SAVE]` tenuto 0.5s = Undo).

## Moduli Chiusi (`v3.5.0`)
- Insert FX #18 `FRZRV`: Boutique Breathing Hadamard 4x4 Cathedral & Auto-Retrigger Lossless Infinite Freeze Reverb (`SIZE`, `DAMP`, `FRZE > 90`, `MIX`) + 2-pole silky smoothing + +2 dB freeze presence (`v3.5.0`)
- Drum Single-Row Randomizer sulla griglia `DRUM` (`ui.lane` + `D#5` Regolare / `F#5` Follia IDM/Breakcore con `grid_hit()` + LED guida sui tasti) (`v3.5.0`)
- Fix overflow 32-bit su `IT_GRAIN` & dimensione implicita `INS_DESC[][3]` (`v3.5.0`)
- Modali Boutique con border unico pulito, font grande `&AF_L` (28px ROM), barra countdown animata e cinghialino CC0 (`dr0go_boar.h`) (`v3.5.0`)
- `ABOUT / CREDITS` completo con tutti i coder originali (`MENU_CREDITS`), licenze (`GPL-3.0-only`/`MIT`/`MPL-2.0`/`CC0`) e link GitHub non troncati (`v3.5.0`)
- Per-Lane Drum Channel Strip Model:Cycles style (`K2L[27]` pad-hold + `KNOB 1..4` = `VOL`, `TUNE`, `DECY`, `TONE`) + `LANES`/`LANES 2` + rampa anti-click (`v3.4.0`–`v3.4.1`)
- Markov Call & Response 4 stili (`BACH`, `SATIE`, `APHEX`, `DUB ECHO`) su `D#5` + Genie Sparkle su `F#5` (`v3.3.0`)
- Turing Shift Register 64-bit (`5..64` step + `SUPER FREEDOM`) & `A#4` 16 scale distinte + `C#5` Capture (`v3.2.2`)

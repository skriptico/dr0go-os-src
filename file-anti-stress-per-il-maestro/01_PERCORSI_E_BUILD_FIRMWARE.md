# 01 — Percorsi Disco & Build Completa Firmware + Web WASM + Flash FM-1

## Percorsi Esatti sul PC di Giacomo (`rocco`)
- **Sorgenti Firmware (`dr0go-os-src`):** `/home/rocco/Dr0go-OS`
- **Sito Web, Manuale & Emulatore (`dr0go-os`):** `/home/rocco/dr0go-os-web`
- **Toolchain JieLi (clang pi32v2):** `/home/rocco/.jieli/toolchain`
- **SDK JieLi AC79:** `/home/rocco/fw-AC79_AIoT_SDK`
- **Cartella Build `.rfm1` (RemoteFM1):** `/home/rocco/rocco-os-rfm1/FM1VST/build-rfm1`
- **Copie pronte per upload GitHub Release:** `/home/rocco/Scrivania/`
- **Dispositivo Audio USB (per Audacity/arecord):** `scheda 2: Felucca [Felucca], dispositivo 0: USB Audio` (`plughw:2,0`, 48000 Hz stereo)

## Comando Unico: Compila Firmware `.fwsc` + `dr0go.wasm` + Flash su FM-1
*(Nota: non tocca il numero di versione, resta rigorosamente `v3.5.0`)*

```bash
cd ~/Dr0go-OS && \
JIELI_TOOLCHAIN="\(HOME/.jieli/toolchain" AC79_SDK="\)HOME/fw-AC79_AIoT_SDK" python3 tools/build.py && \
cp build/felucca.fwsc build/dr0go-os-3.5.0.fwsc && \
cp build/felucca.fwsc ~/Scrivania/dr0go-os-3.5.0.fwsc && \
cp build/felucca.fwsc ~/dr0go-os-web/dr0go-os-3.5.0.fwsc && \
EMU_PREVIEW=0 sh web/emu/build.sh && \
cp build/emu/felucca.wasm ~/dr0go-os-web/dr0go.wasm && \
python3 tools/fm1_install.py build/dr0go-os-3.5.0.fwsc
```

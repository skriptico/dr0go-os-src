# 02 — Procedura Compilazione `.rfm1` per App Smartphone RemoteFM1

## Regola Fondamentale (Anti-Panico!)
- Il file **`.fwsc`** è il firmware binario per l'FM-1 fisico (`tools/build.py`).
- Il file **`.rfm1`** NON è un `.fwsc` rinominato e NON è un `.wasm` grezzo: è un pacchetto WebAssembly con sezione manifest `"rfm1"` e licenze compilato con **FM1VST**.
- Il symlink `/home/rocco/rocco-os-rfm1/FM1VST/cores/Felucca` punta già a `/home/rocco/Dr0go-OS`.
- La modifica a `build.ninja` tocca **solo** la build mobile in `build-rfm1` e non altera in alcun modo i sorgenti o l'ABOUT del firmware hardware in `~/Dr0go-OS`.

## Comando Unico per Generare `dr0go-os-3.5.0.rfm1` Aggiornato
```bash
cd ~/rocco-os-rfm1/FM1VST/build-rfm1 && \
sed -i 's/1\.8\.5-DR0GO/3.5.0/g' build.ninja && \
cmake --build . --target rfm1/felucca-3.5.0.rfm1 && \
cp rfm1/felucca-3.5.0.rfm1 ~/Scrivania/dr0go-os-3.5.0.rfm1 && \
cp rfm1/felucca-3.5.0.rfm1 ~/Dr0go-OS/build/dr0go-os-3.5.0.rfm1 && \
cp rfm1/felucca-3.5.0.rfm1 ~/dr0go-os-web/dr0go-os-3.5.0.rfm1
```

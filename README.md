# CPU/GPU Monitor Mini

Aplikasi mini untuk memantau penggunaan CPU dan GPU secara real-time dengan overlay transparan di desktop. Dibangun dengan C++ dan Qt 6.

## Fitur
- Monitor CPU usage (cross-platform).
- Monitor GPU usage (fokus NVIDIA; extend untuk AMD/Intel).
- Overlay widget always-on-top dan transparan.
- Konfigurasi via jendela utama.

## Build & Run
1. Install Qt 6 dan CMake.
2. `cmake -B build -S . -DCMAKE_PREFIX_PATH=/path/to/Qt6`
3. `cmake --build build`
4. `./build/CPU_GPU_Monitor_Mini`

## Struktur Proyek
- `src/`: Kode C++.
- `ui/`: File Qt UI.
- `resources/`: Ikon dan aset (kosong untuk sekarang).

## Dependencies
- Qt 6 (Core, Widgets, Gui).
- NVIDIA driver dengan `nvidia-smi` untuk GPU.

## Lisensi
MIT License (lihat LICENSE).
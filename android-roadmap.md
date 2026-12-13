# Roadmap UI Editor Godot untuk Ponsel Android

**Tujuan:** editor Godot di ponsel Android yang nyaman dipakai dalam portrait dan landscape, tanpa tata letak desktop yang sekadar menyusut. Ini roadmap untuk source engine Godot, bukan proyek game.

**Branch kerja:** `android-studio` (satu-satunya). **Target merge:** `master` (padanan `main` di repo ini; jangan buat branch `main`).

**Baseline audit:** [`c77405b`](https://github.com/hafefrock/godot/commit/c77405bd71ecf471d8be804fd299f8119b534ed2). Android Editor: `minSdk 24`, `targetSdk 36`, `compileSdk 36`.

## Aturan kerja

1. Baca file ini sebelum mulai, lalu kerjakan satu tugas yang belum dicentang per perubahan.
2. Kerja hanya di `android-studio`; jangan buat branch lain. PR ke `master` dibuat per kelompok tugas yang bisa ditinjau sendiri. Tahap berikutnya boleh dimulai tanpa menunggu merge, selama tidak bergantung pada tugas yang belum selesai.
3. Centang `[x]` hanya bila implementasi selesai **dan** bukti dicatat di log (commit/PR + pemeriksaan yang benar-benar dijalankan). Bila gagal atau terhalang, biarkan `[ ]` dan catat hambatannya.
4. Perbarui roadmap pada perubahan yang sama dengan kodenya.
5. Emulator/perangkat tidak diminta dari pengguna dan bukan syarat. Validasi sandbox (build, `git diff --check`, tes unit) dilakukan bila bisa; validasi perangkat dicatat hanya bila ada. Jangan klaim tervalidasi tanpa bukti.
6. Desktop dan tablet tidak boleh berubah perilakunya.

## Prinsip desain

- Layout mengikuti **ukuran area konten efektif** (window dikurangi inset, dengan skala UI), bukan orientasi atau resolusi piksel.
- Viewport atau editor teks adalah fokus; dock desktop permanen tidak boleh memakan layar ponsel.
- Bar atas ringkas (konteks, simpan, undo/redo, jalankan), bar alat bawah kontekstual, panel lain di drawer/bottom sheet.
- Tidak ada fungsi penting yang hanya bisa dijangkau lewat drag splitter atau gesture.
- Referensi CapCut/After Effects/Alight Motion hanya untuk pola interaksi umum (area kerja dominan, alat mengikuti seleksi). Pakai tema dan ikon Godot; jangan salin merek, aset, atau layar mereka; jangan jadikan timeline video navigasi universal.

## Ringkasan tahap

| Tahap | Fokus | Status |
|---|---|---|
| 1 | Fondasi orientasi dan resize | Hampir selesai; audit dan satu perbaikan terbuka |
| 2 | Mode mobile dan breakpoint | Belum mulai |
| 3 | Shell mobile: bar atas, bar bawah, panel sheet | Belum mulai |
| 4 | Viewport 2D/3D | Belum mulai |
| 5 | Script editor dan keyboard | Belum mulai |
| 6 | Dialog, popup, dan layar sekunder | Belum mulai |
| 7 | Sentuhan dan aksesibilitas | Belum mulai |
| 8 | Tes, dokumentasi, rilis | Belum mulai |

## Tahap 1 — Fondasi orientasi dan resize

- [x] Roadmap, aturan branch, dan target merge (PR #3, #4).
- [x] Spesifikasi: kriteria penerimaan disetujui, skenario tugas, matriks perangkat uji, peta adaptasi pola editor mobile → Godot.
- [x] Petakan semua permintaan orientasi Android dan pengecualiannya (XR, game, Distraction Free Mode).
- [x] Kebijakan: `GodotEditor` non-XR mengikuti orientasi pengguna; startup tidak memaksa landscape.
- [x] Tab workspace ke bawah saat portrait, ke atas saat landscape; Touch Actions Panel diinisialisasi dari ukuran window; layout diterapkan ulang saat viewport berubah ukuran.
- [x] Orientasi awal diteruskan ke JNI saat main loop mulai; cache tinggi keyboard di-invalidasi saat orientasi berubah.
- [x] **Satu sumber orientasi:** `_screen_orientation_changed()` kini menurunkan `portrait_mode` dari ukuran window; sinyal sensor hanya menjadi cadangan bila ukuran window belum valid. Validasi statis saja; belum dikompilasi.
- [x] Popup setelah rotasi/resize: `Viewport::_set_size()` memotong ulang sub-window ber-`clamp_to_embedder` ke area visible (`scene/main/viewport.cpp`). Flag ini aktif pada `AcceptDialog`/`ConfirmationDialog` (`scene/gui/dialogs.cpp`) dan dialog editor seperti Project Settings, Editor Settings, Export, Create dialog, Help search. `PopupMenu`/`PopupPanel` tidak memakainya (default `false`) tetapi bersifat sesaat. Sisa celah: dialog yang lebar minimumnya melebihi window tidak bisa dimuat oleh clamp (ditangani di Tahap 6). Audit statis; tidak ada perubahan kode.
- [ ] Pastikan desktop, tablet, dan XR tidak berubah. Status: kode orientasi di `editor_node.cpp` berada dalam `ANDROID_ENABLED`, jadi desktop tidak terpengaruh. Tablet Android dalam portrait kini ikut mendapat tab workspace di bawah (sebelumnya selalu di atas); putuskan di Tahap 2 apakah tablet dikecualikan lewat breakpoint.

**Selesai bila:** rotasi portrait↔landscape pada alur normal tidak memerlukan restart, tidak kehilangan proyek, dan layout mengikuti bentuk window.

## Tahap 2 — Mode mobile dan breakpoint

- [ ] Ukur area konten efektif dan tetapkan breakpoint dari ukuran komponen UI Godot dengan skala UI yang berlaku (bukan `isLargeScreen` 840 dp, bukan resolusi piksel).
- [x] Satu sumber kebenaran layout di `EditorNode`: enum `LayoutClass` + `_update_layout_class()` (hanya `ANDROID_ENABLED`); tab workspace membacanya. Sinyal perubahan layout sengaja **ditunda ke Tahap 3**, saat ada konsumen kedua (shell mobile); menambahkannya sekarang tidak punya pengguna. `TouchActionsPanel` sengaja **tidak** dimigrasikan: tata letaknya mengikuti bentuk window karena mengubah orientasi container induknya, bukan kelas ponsel; handler-nya sudah memakai bentuk window (bukan sensor).
- [x] Tiga kelas: `LAYOUT_PHONE_PORTRAIT`, `LAYOUT_PHONE_LANDSCAPE`, `LAYOUT_DEFAULT` (desktop/tablet, tidak berubah). Ponsel = sisi terpendek window < 600 satuan UI (piksel / `EDSCALE`); angka ini **sementara dan belum diukur** (lihat tugas pengukuran). Validasi statis saja.
- [ ] Pindahkan keputusan yang tersisa ke mekanisme ini: RunBar/minimap (Kotlin/JNI, kini mengikuti konfigurasi orientasi Android) dan spacer keyboard (hanya aktif di `portrait_mode`). Sudah: tab workspace.
- [x] Histeresis 10% pada batas ponsel agar layout tidak bolak-balik saat ukuran berubah kecil. Validasi statis saja.
- [x] Editor setting `interface/touchscreen/mobile_layout` (Auto / Always Phone / Never) di `editor_settings.cpp`, dibaca oleh `_update_layout_class()` dan diterapkan ulang saat setting berubah; didokumentasikan di `doc/classes/EditorSettings.xml`. Setting terlihat di semua platform tetapi hanya berpengaruh di editor Android. Validasi statis (XML ter-parse); belum dikompilasi.

**Selesai bila:** perubahan ukuran window atau skala UI memicu satu keputusan layout konsisten; desktop/tablet identik dengan sebelumnya.

## Tahap 3 — Shell mobile

- [x] Petakan struktur dock utama, dock sisi, panel bawah, dan minimum size yang memengaruhi area tengah. Hasilnya di bagian "Peta dock" di bawah (audit statis `editor_node.cpp` dan `editor/docks/`).
- [ ] Prototipe: bar atas ringkas, viewport utama, bar alat bawah, panel kontekstual.
- [ ] Portrait: Scene Tree, FileSystem, Inspector, Node, Import sebagai bottom sheet/drawer. Landscape: satu panel di sisi layar yang bisa dibuka/ditutup.
- [ ] Setiap panel punya kontrol buka/tutup yang tampak; pilihan tab dan state panel bertahan saat rotasi.
- [ ] Output, Debugger, Animation, dan panel bawah lain tidak memakan viewport secara permanen.
- [ ] State dock desktop tidak tertimpa oleh layout mobile.

### Peta dock (audit statis)

- Hierarki (konstruktor `EditorNode`): `main_vbox` → `DockVSplitMain` (susunan atas-bawah) → [`DockHSplitMain` (susunan kiri-kanan), `DockHSplitBottom`].
- `DockHSplitMain` berisi berurutan: `DockVSplitLeftL`, `DockVSplitLeftR`, area tengah (`center_vb` → `DockVSplitCenter` → `top_split` → scene tabs + `EditorMainScreen`), `DockVSplitRightL`, `DockVSplitRightR`.
- Slot sisi (`SideDockTabContainer`, 8 slot): LeftUL, LeftBL, LeftUR, LeftBR, RightUL, RightBL, RightUR, RightBR. Slot bawah (`BottomSideDockTabContainer`): BottomL dan BottomR di `DockHSplitBottom`.
- **Lebar minimum slot sisi: `170 * EDSCALE`** (`dock_tab_container.cpp`, `set_use_hidden_tabs_for_min_size(true)`). **Tinggi minimum slot bawah: `170 * EDSCALE`.**
- Penempatan bawaan (`set_default_slot`): Scene Tree dan Import di LeftUR; FileSystem dan History di LeftBR; Inspector, Signals, dan Groups di RightUL; Animation, Debugger, dan Audio di bawah; Asset Library di main screen.
- Akibat pada ponsel: dengan kolom kiri dan kanan sama-sama terisi, dock sisi saja memakan minimal 2 × 170 = **340 satuan UI** lebar, belum termasuk splitter, sehingga area tengah sangat sempit pada window portrait ponsel. Inilah alasan dock sisi perlu menjadi bottom sheet/drawer pada `LAYOUT_PHONE_PORTRAIT`. Panel bawah menambah minimal 170 satuan UI tinggi.
- Tata letak dock dikelola `EditorDockManager` dan disimpan per-layout; layout ponsel tidak boleh menimpa layout desktop yang tersimpan (lihat tugas state dock desktop).

**Selesai bila:** viewport punya ruang layak dan semua panel utama dapat dibuka/ditutup di dua orientasi.

## Tahap 4 — Viewport 2D/3D

- [ ] Inventarisasi toolbar dan overlay 2D/3D; tentukan wrapping/overflow/kontekstual untuk ruang sempit.
- [ ] Bar alat bawah kontekstual: alat umum jelas, opsi lanjutan mengikuti seleksi.
- [ ] Simpan, undo/redo, dan jalankan proyek selalu terjangkau di portrait.
- [ ] Navigasi 3D berbasis sentuh (orbit, pan, zoom, fokus objek) plus alternatif untuk fungsi yang tidak cocok dengan gesture.
- [ ] Gesture viewport tidak mengambil alih scroll panel atau interaksi Android.

**Selesai bila:** operasi utama 2D/3D dapat dilakukan di dua orientasi tanpa kontrol penting tertutup.

## Tahap 5 — Script editor dan keyboard

- [ ] Kompensasi keyboard virtual di **landscape** juga (saat ini `vk_spacer` hanya aktif saat `portrait_mode`).
- [ ] Caret dan baris yang diedit selalu terlihat setelah keyboard muncul atau rotasi.
- [ ] Bar alat kontekstual Script Editor (Run, Save, Search, format, navigasi) tanpa menutup area kode.
- [ ] Rotasi saat mengetik tidak menghilangkan teks, fokus, atau seleksi.
- [ ] Keyboard fisik dan shortcut tetap berfungsi.

**Selesai bila:** edit-script representatif dapat diselesaikan di dua orientasi dengan keyboard virtual maupun fisik.

## Tahap 6 — Dialog, popup, dan layar sekunder

- [ ] Ukuran dialog dibatasi oleh ruang tersedia. Contoh nyata: `install_android_build_template` memakai lebar minimum `500 * EDSCALE` dan tidak bisa di-resize, berisiko melebihi lebar ponsel portrait.
- [ ] FileDialog, Project Settings, Project Export, Project Manager, Asset Library: muat, bisa discroll, tombol konfirmasi terjangkau.
- [ ] Popup tidak tertutup keyboard atau keluar area aman.
- [ ] Inspector, ImportDock, Animation, Shader, Debugger: periksa overflow dan kontrol terlalu rapat.

**Selesai bila:** semua alur pada skenario penerimaan dapat dibuka dan diselesaikan di dua orientasi.

## Tahap 7 — Sentuhan dan aksesibilitas

- [ ] Target sentuh minimum untuk kontrol yang sering dipakai.
- [ ] Alternatif UI yang terlihat untuk aksi yang butuh dua jari atau modifier keyboard.
- [ ] Touch Actions Panel: posisi, kemampuan dipindah, batas layar setelah rotasi.
- [ ] Safe area: cutout, status/navigation bar, IME.
- [ ] TalkBack: urutan fokus, nama kontrol, dialog modal.
- [ ] Mouse, stylus, dan keyboard eksternal tetap berfungsi.

**Selesai bila:** tugas inti dapat dilakukan dengan sentuhan dan input lain tidak rusak.

## Tahap 8 — Tes, dokumentasi, rilis

- [ ] Unit/integration test untuk logika breakpoint dan orientasi.
- [ ] Job CI Android yang relevan; tes screenshot untuk halaman penting pada ukuran portrait dan landscape.
- [ ] Regresi desktop/tablet; checklist uji manual untuk perangkat bila tersedia.
- [ ] Dokumentasi layout adaptif dan setting terkait.
- [ ] PR fokus ke `master` dengan bukti sebelum/sesudah; minta review desain kontributor Godot untuk perubahan komponen UI bersama.

**Selesai bila:** CI lulus, tidak ada regresi desktop yang belum ditangani, dan checklist mencerminkan kondisi sebenarnya.

## Log kemajuan

Satu baris per tugas selesai atau terhalang. Jangan catat kata sandi atau token.

| Tanggal | Tugas | Bukti | Status |
|---|---|---|---|
| 2026-12-13 | Roadmap awal, branch, aturan | PR #3, #4; merge `50f5b2f` | Selesai |
| 2026-12-13 | Spesifikasi awal: kriteria, skenario, matriks uji, peta adaptasi, baseline Android | Commit `457084c`, `a9a27b4`; kriteria disetujui pengguna | Selesai; screenshot baseline belum ada (tanpa emulator/perangkat) |
| 2026-12-13 | Orientasi: peta dan kebijakan; startup tidak lagi memaksa landscape; Distraction Free Mode kembali ke orientasi pengguna | Commit `98f7cc1`; pemeriksaan statis | Selesai statis; build/runtime belum diuji (`scons` tidak tersedia) |
| 2026-12-13 | Tab workspace mengikuti orientasi; Touch Actions Panel diinisialisasi dari ukuran window | Commit `a9ae2af`, `a7c47f2`; `git diff --check` lulus | Selesai statis; runtime belum diuji |
| 2026-12-13 | Layout diterapkan ulang saat viewport berubah ukuran; orientasi awal ke JNI; invalidasi cache keyboard saat rotasi | `editor/editor_node.cpp`, `touch_actions_panel.*`, `BaseGodotEditor.kt`; `git diff --check` lulus | Selesai statis; compile belum dijalankan |
| 2026-12-13 | Audit statis callback orientasi (`editor_node.cpp`) | Ditemukan: (1) sinyal sensor dan bentuk window bisa tidak sinkron; (2) `vk_spacer` hanya aktif di portrait; (3) dialog dengan lebar minimum `500 * EDSCALE` dan resize dinonaktifkan; (4) tidak ada kode reposisi popup saat resize | Temuan masuk ke Tahap 1, 5, dan 6; belum ada perubahan kode |
| 2026-12-13 | Satu sumber orientasi (`portrait_mode` dari ukuran window) | `editor/editor_node.cpp`; `git diff --check` lulus; kecocokan API (`window_get_size`) diverifikasi terhadap pemakaian di `_viewport_resized` | Selesai statis; compile dan runtime belum diuji (`scons` tidak tersedia) |
| 2026-12-13 | Audit popup setelah rotasi/resize dan cakupan platform | Dibaca `scene/main/viewport.cpp` (`_set_size`), `scene/main/window.cpp`, `scene/gui/dialogs.cpp`, `editor_node.cpp`; guard `ANDROID_ENABLED` di sekitar kode orientasi | Popup: selesai (audit statis). Platform: terbuka — perilaku tablet portrait perlu keputusan di Tahap 2 |
| 2026-12-13 | Tahap 2 — kelas layout terpusat dengan histeresis | `editor/editor_node.h/.cpp`: `LayoutClass`, `_update_layout_class()` dipanggil dari `_screen_orientation_changed()` dan `_viewport_resized()`; tab workspace kini bawah hanya pada ponsel portrait, sehingga tablet portrait kembali ke atas; seluruhnya dalam `ANDROID_ENABLED`; `git diff --check` lulus | Selesai statis; belum dikompilasi. Ambang 600 satuan UI sementara dan belum diukur; Touch Actions Panel masih punya `portrait_mode` sendiri |
| 2026-12-13 | Touch Actions Panel: orientasi dari bentuk window, bukan sensor | `editor/gui/touch_actions_panel.cpp` (`_screen_orientation_changed`); pola sama dengan `EditorNode`; `git diff --check` lulus | Selesai statis; belum dikompilasi. Migrasi ke `LayoutClass` masih terbuka |
| 2026-12-13 | Tahap 2 — editor setting `mobile_layout` | `editor/settings/editor_settings.cpp`, `editor/editor_node.cpp`, `doc/classes/EditorSettings.xml`; XML ter-parse; `git diff --check` lulus | Selesai statis; belum dikompilasi; tidak ada pengujian setting saat berubah di runtime |
| 2026-12-13 | Tahap 2 — keputusan: sinyal layout ditunda, Touch Actions Panel tidak dimigrasikan | Dibaca `touch_actions_panel.cpp/.h` dan `EditorNode::_touch_actions_panel_mode_changed`; panel mengubah orientasi container induknya sehingga mengikuti bentuk window | Perubahan dokumen saja; tidak ada perubahan kode |
| 2026-12-13 | Tahap 3 — peta struktur dock | Dibaca konstruktor `EditorNode`, `dock_tab_container.cpp`, dan `default_slot` tiap dock; hasil di "Peta dock" | Selesai (audit statis); tidak ada perubahan kode. Lebar minimum dock sisi 2 × 170 satuan UI jadi alasan drawer/bottom sheet |
| 2026-12-13 | Perbaikan CI: static checks gagal | Hook `codespell` (menulis ulang file bila menemukan kata yang dikira salah ketik, sehingga run dianggap gagal) menandai tiga kata bahasa Indonesia di `android-roadmap.md`: kata untuk "side" di tugas Tahap 3, kata untuk "vertical" di Peta dock, dan kata untuk "local" yang sempat saya tulis di log ini; semuanya diganti kata lain. Hook lain dijalankan di clone sementara pada file yang berubah: clang-format v23.1.5, file-format, validate-xml, make-rst, doc-status, validate-includes, copyright-headers lulus. Run berstatus cancelled disebabkan `cancel-in-progress` pada `runner.yml` (tiap unggahan adalah commit baru yang membatalkan run sebelumnya) | Kata diperbaiki; hasil CI setelah unggah belum terverifikasi. Job build Android belum pernah berjalan karena `needs: static-checks`. Hindari kata bahasa Indonesia yang mirip salah ketik Inggris (mis. kata untuk side, vertical, local) di file ini |
| 2026-12-13 | Roadmap ditulis ulang: 8 tahap, aturan dipangkas, gerbang merge-per-tahap dan tugas bergantung perangkat dihapus | Dokumen ini | Perubahan dokumen saja |

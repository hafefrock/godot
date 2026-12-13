# Roadmap UI Editor Godot untuk Ponsel Android

**Status:** Tahap 0 selesai; spesifikasi Tahap 1 sebagian tersedia. Tahap 2 sedang berjalan. Roadmap disusun ulang mobile-first pada 13 Desember 2026: prototipe UI ponsel didahulukan, validasi perangkat berjalan paralel dan bukan prasyarat.

**Cakupan:** editor Godot Engine pada ponsel Android, dalam portrait dan landscape. Ini roadmap untuk source code engine Godot, bukan proyek game.

**Baseline audit:** commit [`c77405bd71ecf471d8be804fd299f8119b534ed2`](https://github.com/hafefrock/godot/commit/c77405bd71ecf471d8be804fd299f8119b534ed2).

**Branch kerja tunggal:** `android-studio`.

**Target merge:** `master`, branch default repository saat ini. Permintaan menyebut `main`; gunakan `master` sebagai branch tujuan yang setara pada repository ini dan jangan membuat branch `main` baru.

Tujuan akhirnya adalah membuat alur editor dapat digunakan pada layar ponsel tanpa memaksakan tata letak desktop yang menyusut. Kedua orientasi harus didukung. Layar lebih besar tetap menggunakan tata letak yang sesuai untuk ruang yang tersedia.

## Aturan wajib sebelum dan sesudah pekerjaan

Aturan ini berlaku setiap kali pekerjaan roadmap dimulai, dilanjutkan, ditinjau, atau diserahkan.

1. **Baca seluruh file `android-roadmap.md` sebelum setiap tugas dan sebelum mengubah source code.** Setelah itu baca lagi tahap, tugas, batas cakupan, dan kriteria selesai yang sedang dikerjakan.
2. Periksa status Git, branch aktif, commit, aturan kontribusi Godot, dan perubahan terbaru pada file yang akan disentuh. Jangan menganggap source masih sama dengan baseline audit.
3. Kerjakan semua perubahan hanya di branch `android-studio`. **Dilarang membuat branch kerja lain.** `master` hanya menjadi target integrasi, bukan branch untuk mengerjakan fitur.
4. Kerjakan hanya tugas yang disetujui dan belum dicentang. Batasi tiap perubahan pada satu masalah UI yang dapat ditinjau secara terpisah.
5. Setelah implementasi dan validasi tugas selesai, **perbarui file roadmap ini pada pekerjaan yang sama**. Centang tugas hanya jika kriteria selesai terpenuhi. Catat tautan PR/commit dan bukti tes.
6. Setiap tahap baru selesai setelah semua tugas tahap itu tervalidasi dan perubahan tahap tersebut digabung ke `master`. Jangan mulai tahap berikutnya sebelum merge berhasil. Lanjutkan pada `android-studio` yang sama dan sinkronkan dengan `master`; jangan membuat branch pengganti.
7. Jika pekerjaan terhalang, gagal diuji, atau hanya sebagian selesai, biarkan `[ ]` tetap kosong dan catat kondisi serta langkah lanjut. Jangan mencentang hanya karena kode sudah ditulis.
8. Sebelum membuka PR, pastikan roadmap ikut diperbarui. Setiap PR tahap ditujukan dari `android-studio` ke `master` dan dipisahkan sesuai tahap/kelompok perubahan yang dapat ditinjau.
9. Jangan meminta pengguna memeriksa, memasang, atau melaporkan versi aplikasi referensi maupun menyediakan emulator/perangkat untuk memulai pekerjaan. Referensi aplikasi bersifat konseptual; validasi sandbox harus diteruskan, sementara validasi perangkat hanya dicatat bila memang tersedia.

> **Aturan centang:** `[x]` berarti implementasi yang diminta selesai dan bukti validasinya dicatat. `[ ]` berarti belum selesai, belum tervalidasi, atau terhalang.

## Prinsip desain dan batas cakupan

- Portrait dan landscape merupakan orientasi kerja yang didukung, bukan mode sementara yang rusak.
- Tata letak menyesuaikan ruang layar efektif, safe area, skala UI, dan keyboard. Jangan memakai orientasi saja sebagai satu-satunya ukuran perangkat.
- Pertahankan cara kerja editor desktop dan tablet. Perubahan mobile tidak boleh membuat alur desktop menyempit atau kehilangan fungsi.
- Utamakan panel yang dapat dibuka sesuai kebutuhan, navigasi jelas, tombol yang mudah disentuh, dan ruang maksimum untuk viewport atau editor teks.
- Jangan menyembunyikan fungsi penting tanpa menyediakan jalur alternatif yang tampak dan dapat dijangkau.
- Jangan mengunci ukuran atau posisi kontrol berdasarkan satu model ponsel. Validasi pada beberapa lebar, tinggi, densitas, inset, dan konfigurasi keyboard.
- Gunakan kontrol khusus sentuh jika meningkatkan kemudahan tanpa merusak mouse, stylus, keyboard eksternal, atau aksesibilitas.
- Semua keputusan desain yang mengubah kebiasaan editor harus ditinjau terhadap pola UI Godot dan kebutuhan kontribusi upstream.

## Arah visual: CapCut, After Effects, dan Alight Motion sebagai referensi

CapCut, Adobe After Effects, dan Alight Motion adalah referensi pola editor mobile—bukan template atau target untuk menyalin layar. Gunakan prinsip umum seperti area kerja yang dominan, aksi global yang ringkas, alat kontekstual mengikuti seleksi, dan panel yang dapat dibuka sesuai kebutuhan. Alur Godot tetap berpusat pada scene, node, resource, script, viewport 2D/3D, dan debugger; jangan mengubah editor Godot menjadi editor video atau memakai timeline video sebagai navigasi universal. Panduan resmi CapCut untuk mobile menjelaskan alur proyek baru, memilih klip, membuka opsi edit dari timeline, lalu mengekspor dari tombol di bagian atas [panduan editor mobile CapCut](https://www.capcut.com/resource/capcut-tutorial-for-beginners).

Arah gaya awal: workspace gelap, kontras tinggi, satu aksen untuk seleksi/aksi utama, label singkat, kontrol sentuh jelas, batas panel halus, top bar ringkas, area kerja luas, dan toolbar/panel bawah yang kontekstual. Pertahankan tema, ikon, dan identitas Godot; nilai visual dapat disempurnakan sambil membangun prototipe tanpa menyalin merek, aset, ikon proprietary, atau layar aplikasi referensi.

- Tampilkan viewport atau editor dokumen sebagai fokus utama; jangan biarkan dock desktop permanen mengambil sebagian besar layar ponsel.
- Gunakan bar atas ringkas untuk konteks proyek dan aksi global. Gunakan bar alat bawah yang berubah sesuai editor atau objek yang dipilih.
- Letakkan pilihan panel dan alat sekunder di drawer, tab, menu overflow, atau bottom sheet yang dapat dibuka tanpa kehilangan konteks kerja.
- Jaga akses ke aksi umum seperti kembali, simpan, undo/redo, dan jalankan proyek, sambil menghindari deretan ikon yang tidak berlabel.
- Terjemahkan pola itu untuk kebutuhan scene, node, resource, script, viewport 2D/3D, dan debugger Godot. Jangan membuat timeline video sebagai navigasi universal; timeline tetap untuk editor yang memang berbasis waktu.
- Gunakan tema, ikon, dan komponen Godot. Jangan menyalin logo, aset, ikon proprietary, atau layar CapCut secara persis.
- Anggap tampilan aplikasi referensi dapat berubah antarversi. Gunakan pola interaksi umum saja; roadmap tidak mensyaratkan pemeriksaan versi atau validasi pada instalasi aplikasi tertentu.

## Ringkasan tahap

Urutan baru (13 Desember 2026): fondasi orientasi diselesaikan lebih dulu, lalu mode mobile dan breakpoint (Tahap 3) menjadi pintu masuk semua layout ponsel, kemudian shell dan viewport sebagai prototipe inti. Aksesibilitas, safe area, dan lifecycle digabung ke Tahap 9; otomasi, dokumentasi, dan rilis digabung ke Tahap 10.

| Tahap | Fokus | Status |
|---|---|---|
| 0 | Roadmap, aturan branch, dan aturan kemajuan | Selesai; digabung ke `master` melalui PR #3 dan #4 |
| 1 | Baseline dan spesifikasi penerimaan | Spesifikasi dan kriteria diterima; baseline visual/perangkat ditunda dan tidak menghalangi prototipe |
| 2 | Orientasi dan fondasi tata letak adaptif | Sedang dikerjakan; tab workspace, Touch Actions Panel, dan resize dinamis ditangani secara statis; audit popup/dock/state dan validasi build/runtime belum |
| 3 | Mode mobile dan breakpoint berbasis area konten | Belum mulai (**baru**) |
| 4 | Shell editor mobile: bar atas, bar bawah, panel sheet | Belum mulai |
| 5 | Viewport 2D/3D dan toolbar kontekstual | Belum mulai |
| 6 | Script editor dan keyboard | Belum mulai |
| 7 | Dialog, picker, pengaturan, dan layar sekunder | Belum mulai |
| 8 | Sentuhan dan input eksternal | Belum mulai |
| 9 | Aksesibilitas, safe area, dan lifecycle Android | Belum mulai |
| 10 | Otomasi, validasi, dokumentasi, dan rilis bertahap | Belum mulai |

## Tahap 0 — Roadmap dan aturan kemajuan

- [x] Membuat roadmap awal dari temuan audit source dan menetapkan aturan membaca serta memperbarui checklist.
- [x] Menambahkan arah visual CapCut-inspired dengan batas adaptasi khusus untuk alur Godot; ini perubahan rencana saja, bukan implementasi UI.
- [x] Membuat satu branch kerja `android-studio`; target merge repository adalah `master`.

**Gerbang selesai:** roadmap dan aturan branch digabung ke `master`. Centang checklist tahap ini tidak berarti implementasi UI telah dimulai atau selesai.

## Tahap 1 — Baseline dan kriteria penerimaan

**Tujuan:** menetapkan kondisi awal dan cara mengukur keberhasilan sebelum mengubah UI.

- [ ] Catat commit baseline dan buat rekaman tampilan saat ini untuk Project Manager, editor utama, 2D, 3D, Script, Scene Tree, FileSystem, Inspector, Output/Debugger, Import, Project Settings, FileDialog, Export, serta dialog konfirmasi.
- [x] Tetapkan aplikasi editor mobile (CapCut, After Effects, dan Alight Motion) hanya sebagai referensi pola konseptual; tidak perlu memeriksa instalasi atau versinya.
- [x] Buat peta adaptasi CapCut → Godot yang menjelaskan apa yang dipinjam sebagai pola, apa yang berbeda karena model kerja engine, dan bagaimana pengguna menemukan panel/aksi Godot.
- [x] Susun matriks perangkat uji yang mencakup ponsel berlayar sempit dan lebar, portrait dan landscape, beberapa ukuran layar efektif, densitas/skala UI, cutout, navigasi perangkat, dan keyboard virtual.
- [x] Tentukan versi Android minimum/target yang benar-benar akan didukung berdasarkan konfigurasi build Godot saat pengerjaan dimulai.
- [ ] Jika emulator atau perangkat tersedia pada tahap validasi, catat model, resolusi, versi OS, skala, dan IME; ketersediaannya bukan syarat untuk memulai atau melanjutkan implementasi.
- [x] Buat skenario tugas pengguna yang mewakili membuka proyek, memilih scene, mengedit 2D/3D, mengubah properti, menyunting script, menjalankan proyek, serta mengakses Output dan Debugger.
- [x] Sepakati kriteria bersama: tidak ada kontrol utama yang hilang, tertutup, atau berada di luar area aman; tidak ada teks/tombol yang tak dapat dijangkau; orientasi dapat diubah; alur utama dapat diselesaikan dengan sentuhan.
- [ ] Simpan hasil baseline dan keputusan desain agar perubahan setelahnya dapat dibandingkan dengan kondisi awal.

> Tugas "Tetapkan ukuran layar efektif dan breakpoint adaptif" dipindahkan ke Tahap 3 karena merupakan inti mekanisme breakpoint.

**Gerbang prototipe (direvisi atas arahan pengguna, 13 Desember 2026):** kriteria penerimaan disetujui dan baseline source ditinjau; screenshot aplikasi terpasang serta uji perangkat bukan prasyarat untuk memulai atau melanjutkan layout. Jangan mengklaim layout tervalidasi pada perangkat tanpa bukti.

### Hasil awal Tahap 1

Bagian ini memuat spesifikasi perencanaan yang sudah disusun. Atas arahan pengguna, pekerjaan UI mobile boleh berjalan berdasarkan audit source dan kriteria yang disetujui; rekaman build dan pengujian perangkat tetap menjadi validasi lanjutan.

#### Baseline source dan konfigurasi Android

- Commit baseline audit adalah [`c77405bd71ecf471d8be804fd299f8119b534ed2`](https://github.com/hafefrock/godot/commit/c77405bd71ecf471d8be804fd299f8119b534ed2). Branch `android-studio` dimulai dari commit `50f5b2f`; pemeriksaan menunjukkan konfigurasi Android Editor yang dirujuk di bawah tidak berubah sejak baseline.
- Flavor Android pada aplikasi Godot Android Editor memakai `minSdk 24`, `targetSdk 36`, dan `compileSdk 36`. Nilai tersebut tercatat pada [config.gradle](platform/android/java/app/config.gradle#L1-L9) dan diterapkan pada [build.gradle Android Editor](platform/android/java/editor/build.gradle#L72-L85). Nilai ini adalah baseline build, bukan keputusan untuk menaikkan atau menurunkan dukungan Android.
- Tangkapan layar baseline Godot belum tersedia. Sandbox ini tidak memiliki Android SDK, `adb`, emulator, atau `/dev/kvm`, dan tidak ada perangkat fisik yang terhubung.

#### Referensi CapCut yang diperiksa

- Listing resmi [Google Play Indonesia](https://play.google.com/store/apps/details?id=com.lemon.lvoverseas&hl=id&gl=ID) diperiksa pada 13 Desember 2026. Halaman menampilkan pembaruan 12 Desember 2026 dan galeri 13 screenshot, tetapi tidak menampilkan nomor versi yang terpasang pada perangkat pengguna.
- Screenshot publik mobile yang relevan dari galeri resmi:
  - [1 — beranda dan navigasi bawah](https://play-lh.googleusercontent.com/Wjt6xuAWyuuTHlu3N6EB4J-LnKwSdWHEoAUMkKnaqeQMhEzZTtc61RNl4WFTcwb4gGsPgoSzrUGErX5s9VVpZQ=w526-h296-rw)
  - [4 — editor chroma dan toolbar kontekstual](https://play-lh.googleusercontent.com/twEGA6SjrsUjdnJw4fBhsdPK-uB1K5TvXVd6Q2l4JjdWtTT4KBHHbujNrbSJDFHf7YooVL20Q5t_DlnEFYJK6Q=w526-h296-rw)
  - [5 — subtitle dan alat teks](https://play-lh.googleusercontent.com/2FM9Wmnxim39Wv5HclAaO8mqfaHSyrBGMH8sKSNfaC6a5vTHbjKsbIf5LFQCXGfRJCyHFSxVMrEdYQmJZxr_=w526-h296-rw)
  - [7 — efek dan filter](https://play-lh.googleusercontent.com/x5cZQ10NkmLzbsKcQnlOmL_BI6TKpHtIIEk5XOfzbMIYoSTV4C-jnQw-EtXBZFx869LeuBXdC1m6R6UJynYQhHc=w526-h296-rw)
  - [8 — alat animasi transisi](https://play-lh.googleusercontent.com/zwlRYowl2HnYGv2RM2iFGG4J_JIAGN75ZfAxh6YoOfKEXGgXCIzFAssqh-Pi2a0fFdNhZQV0BbA_iXfxGp96Cg=w526-h296-rw)
- Screenshot 9–13 menampilkan promosi desktop/web, bukan layout Android.
- Galeri publik menunjukkan navigasi bawah pada beranda serta panel alat kontekstual pada beberapa layar edit. Screenshot tersebut adalah materi promosi, bukan rekaman aplikasi yang terpasang atau bukti versi tertentu; gunakan pola hierarki dan kontrolnya saja, bukan sebagai aset produk.
- [Panduan resmi CapCut Mobile](https://www.capcut.com/resource/capcut-tutorial-for-beginners) (diterbitkan 2 Desember 2026) menjelaskan alur membuat proyek baru, memilih media, mengetuk klip pada timeline untuk membuka opsi edit kontekstual, lalu mengekspor dari tombol di bagian atas.
- Posisi tool dan menu dapat berubah antarversi; informasi publik tersebut hanya dipakai sebagai konteks konseptual, tanpa pemeriksaan versi terpasang atau keharusan mencocokkan tampilan final ke versi tertentu.

#### Peta adaptasi pola CapCut ke Godot

| Pola editor mobile | Padanan kerja Godot | Adaptasi yang direncanakan |
|---|---|---|
| Beranda dan tombol proyek baru | Project Manager | Pertahankan alur buat, buka, dan impor proyek Godot; jangan menyalin susunan atau aset CapCut. |
| Area pratinjau utama | Viewport 2D/3D atau Script Editor | Jadikan editor aktif sebagai fokus; viewport Godot mengedit scene dan objek, bukan memutar hasil video. |
| Memilih klip untuk membuka kontrol kontekstual | Memilih node atau objek melalui Scene Tree/viewport | Tampilkan alat yang sesuai seleksi; Inspector tetap menjadi jalur penuh untuk properti node dan resource. |
| Timeline dan panel alat | Scene Tree, dock, panel bawah; Animation hanya untuk kerja berbasis waktu | Panel Godot dibuka melalui navigasi yang terlihat. Jangan memakai timeline video sebagai navigasi universal. |
| Aksi akhir di bagian atas | Simpan, Undo/Redo, Run, dan Export Project Godot | Pertahankan aksi editor yang umum dan bedakan Run untuk iterasi dari Export Project untuk build aplikasi. |

#### Matriks perangkat uji yang direncanakan

Ukuran berikut adalah profil jendela konten uji dalam dp setelah memperhitungkan inset OS, bukan breakpoint UI yang sudah diukur. Breakpoint tetap menunggu rekaman baseline dan pengukuran source/UI.

| Profil | Portrait | Landscape | Variasi yang harus dicakup |
|---|---:|---:|---|
| Ponsel kompak | 320 × 640 dp | 640 × 320 dp | Densitas emulator target 240 dpi; skala UI Godot default dan lebih besar; cutout ada/tidak; navigasi gesture dan 3 tombol; IME tampil/sembunyi. |
| Ponsel umum | 360 × 800 dp | 800 × 360 dp | Densitas emulator target 320 dpi; skala UI default; inset status/navigation bar; keyboard virtual saat Script Editor aktif. |
| Ponsel lebar | 412 × 915 dp | 915 × 412 dp | Densitas emulator target 420 dpi; skala UI default dan lebih besar; cutout; mode navigasi Android; IME virtual dan keyboard eksternal. |

Catat resolusi fisik, density, skala display/font Android, skala UI Godot, versi OS, model perangkat, mode navigasi, dan IME pada eksekusi pengujian. Profil di atas belum dijalankan pada emulator atau perangkat fisik.

#### Skenario tugas pengguna

1. Buka proyek yang sudah ada melalui Project Manager, lalu buka scene utama.
2. Temukan scene dan resource melalui FileSystem, pilih node di Scene Tree, lalu ubah posisi atau skala objek di editor 2D.
3. Beralih ke editor 3D, pilih node, lakukan transformasi, dan tinjau propertinya di Inspector.
4. Ubah satu properti node, simpan scene, dan pastikan perubahan tetap ada setelah berpindah panel.
5. Buka script, ubah kode, gunakan keyboard virtual, simpan, dan jalankan proyek.
6. Saat proyek berjalan atau gagal, buka Output dan Debugger, baca pesan, lalu kembali ke editor.
7. Ulangi alur utama dalam portrait dan landscape setelah pengujian perangkat tersedia.

#### Kriteria penerimaan yang disetujui

- Seluruh kontrol utama tetap terlihat dan dapat dijangkau dalam area konten aman; status bar, navigation bar, cutout, dan keyboard tidak menutup aksi yang sedang dibutuhkan.
- Tugas membuka proyek, mengedit 2D/3D, mengubah properti, mengedit script, menjalankan proyek, dan memeriksa Output/Debugger dapat diselesaikan dengan sentuhan dalam portrait maupun landscape.
- Pengguna dapat mengganti orientasi tanpa kehilangan proyek aktif, perubahan script, pilihan penting, atau konteks editor.
- Semua panel utama memiliki jalur buka/tutup yang tampak; drag splitter bukan satu-satunya cara mencapai panel.

Pengguna menyetujui kriteria penerimaan ini pada 13 Desember 2026. Persetujuan tersebut menutup tugas persetujuan kriteria, tetapi bukan bukti bahwa implementasi maupun validasi perangkat sudah lulus.

#### Audit statis ukuran jendela dan orientasi

- Audit source pra-perubahan pada commit [`c91f6703c14f91deb9ebb4aeda8471f2f0594b05`](https://github.com/hafefrock/godot/blob/c91f6703c14f91deb9ebb4aeda8471f2f0594b05/platform/android/java/editor/src/main/java/org/godotengine/editor/BaseGodotEditor.kt#L850-L864) menemukan `isLargeScreen` dihitung dari dimensi minimum pada **maximum window metrics**, dikonversi ke dp dengan `resources.displayMetrics.density`, lalu diklasifikasikan besar pada `>= 840 dp`. Ini bukan pengukuran area konten efektif setelah inset atau batas jendela saat ini, sehingga tidak cukup untuk menetapkan breakpoint adaptif final.
- Sebelum prototipe dimulai, startup editor non-XR pada layar kecil meminta `SCREEN_ORIENTATION_USER_LANDSCAPE`; callback konfigurasi meneruskan perubahan orientasi ke `EditorUtils.orientationChanged()` hanya untuk perangkat yang tidak diklasifikasikan besar ([perilaku sebelumnya](https://github.com/hafefrock/godot/blob/c91f6703c14f91deb9ebb4aeda8471f2f0594b05/platform/android/java/editor/src/main/java/org/godotengine/editor/BaseGodotEditor.kt#L330-L352)). Activity `GodotEditor` di manifest menyatakan `screenOrientation="user"` dan menangani perubahan `orientation|screenSize|smallestScreenSize` ([AndroidManifest.xml](platform/android/java/editor/src/main/AndroidManifest.xml#L57-L65)).
- Perubahan prototipe menghapus permintaan landscape saat startup dan, saat keluar dari Distraction Free Mode, mengembalikan `SCREEN_ORIENTATION_USER` agar Android mengikuti preferensi orientasi pengguna ([kebijakan orientasi saat ini](platform/android/java/editor/src/main/java/org/godotengine/editor/BaseGodotEditor.kt#L337-L347)). Callback `orientationChanged()` mengatur visibilitas RunBar dan minimap saat portrait; kini keadaan awal juga diteruskan ketika main loop dimulai, bukan hanya setelah rotasi berikutnya. Percobaan ulang `./gradlew --no-daemon :editor:compileDebugKotlin` setelah perubahan terbaru berhenti pada konfigurasi project `:lib` karena executable `scons` tidak ditemukan, sehingga Kotlin belum terkompilasi dan runtime Android belum diuji. Ini belum membuktikan area aman, layout akhir, ataupun pemulihan state saat rotasi.
- Temuan ukuran jendela tetap berguna untuk desain adaptif; breakpoint final masih harus disempurnakan melalui pengukuran UI dan area konten, namun bukan penghalang bagi prototipe awal.

#### Kebijakan orientasi Android

- Activity `GodotEditor` pada manifest memakai `screenOrientation="user"` dan menangani perubahan `orientation`, `screenSize`, serta `smallestScreenSize`. Kebijakan editor non-XR adalah mengikuti pilihan orientasi pengguna serta mendukung portrait dan landscape; startup tidak meminta landscape khusus untuk ponsel.
- `BaseGodotEditor.setRequestedOrientation()` mengabaikan permintaan programatik saat `isLargeScreen`, Project Manager aktif, atau `changingOrientationAllowed` bernilai false. `isLargeScreen` saat ini dihitung dari **maximum window metrics** dengan ambang 840 dp; ini hanya gate permintaan orientasi yang sudah ada, bukan breakpoint UI atau ukuran area konten yang telah disetujui.
- Distraction Free Mode pada layar non-besar sementara mengizinkan orientasi `SENSOR`, lalu mengembalikan `USER` saat mode dimatikan. Project Manager tetap mengikuti batasan kelas Activity yang sama.
- Activity runtime game `GodotGame0/1` menggunakan `userLandscape`; `.GodotXRGame` dan `.GodotSpatialContainerGame0/1` dideklarasikan landscape dan non-resizable. `GodotXRGame` juga mengabaikan permintaan orientasi runtime. Aturan tersebut berlaku pada Activity menjalankan game/XR, bukan lock UI Activity `GodotEditor`, dan tidak diubah oleh pekerjaan ini.
- Pemetaan ini didasarkan pada pencarian statis `screenOrientation`, `SCREEN_ORIENTATION_*`, `requestedOrientation`, `overrideOrientationRequest()`, serta pembacaan manifest dan kelas Activity Android Editor. Tidak ada build/runtime Android yang diklaim.

#### Validasi lanjutan Tahap 1 (tidak menghalangi prototipe)

- Rekaman layar Godot untuk daftar halaman pada checklist belum diambil dari build yang sesuai dengan baseline source.
- Tidak dilakukan pemeriksaan instalasi atau versi CapCut; aplikasi referensi hanya menyumbang pola interaksi umum, bukan spesifikasi UI yang harus direproduksi.
- Validasi runtime pada emulator/perangkat belum dilakukan; hal ini tidak menghalangi perubahan source dan pemeriksaan yang tersedia di sandbox.
- Breakpoint final disempurnakan di Tahap 3; prototipe awal boleh memakai perilaku adaptif berbasis ukuran jendela tanpa menyatakan breakpoint final.
- Persetujuan kriteria penerimaan sudah diberikan; validasi hasil implementasinya tetap menunggu pekerjaan dan pengujian selanjutnya.

## Tahap 2 — Orientasi dan fondasi tata letak adaptif

**Tujuan:** membuat kedua orientasi dapat dipakai dan menyediakan fondasi untuk UI yang menyesuaikan lebar/tinggi efektif.

- [x] Petakan semua permintaan orientasi dan pembatas rotasi pada aplikasi editor Android, termasuk pengecualian seperti native XR dan Distraction Free Mode. Peta statis ada pada bagian “Kebijakan orientasi Android”; ini tidak menyatakan runtime tervalidasi.
- [x] Tetapkan kebijakan: GodotEditor non-XR mengikuti orientasi pengguna pada ponsel/tablet dan mendukung portrait/landscape; layout menyesuaikan ukuran window, bukan memaksa landscape pada ponsel. Activity menjalankan game/XR tetap mengikuti aturan orientasi game masing-masing.
- [x] Ubah alur startup agar tidak memaksa landscape pada ponsel biasa. Perubahan dan pemeriksaan statis tercatat pada commit `98f7cc1`; build/runtime Android belum diuji.
- [x] Atur tab workspace utama ke bawah saat portrait dan pulihkan ke atas saat landscape; inisialisasi orientasi dibaca dari ukuran window. Validasi statis sandbox dan `git diff --check` lulus pada commit `a9ae2af`; build/runtime Android belum diuji.
- [x] Inisialisasi Touch Actions Panel dari ukuran window saat masuk tree, bukan hanya menunggu event rotasi; pemeriksaan statis dan `git diff --check` lulus pada commit `a7c47f2`.
- [ ] Audit semua callback orientasi agar perubahan ukuran memperbarui layout, panel, popup, spacer keyboard, dan kontrol overlay tanpa kehilangan state proyek. (Tab workspace, Touch Actions Panel, kontrol JNI awal, serta invalidasi cache spacer keyboard ditangani; audit popup/dock/state lintas-platform dan validasi runtime masih terbuka.)
- [ ] Tambahkan pengujian untuk rotasi saat proyek terbuka, saat popup tampil, saat panel terbuka, dan saat keyboard muncul.
- [ ] Pastikan alur desktop, tablet, native XR, dan orientasi yang memang dikecualikan tetap berjalan sesuai tujuan awal.

> Tugas "Tentukan mekanisme breakpoint" dipindahkan ke Tahap 3.

**Gerbang selesai:** ponsel bisa berpindah portrait↔landscape di alur editor normal tanpa restart, kehilangan proyek, atau layout yang tertinggal pada orientasi sebelumnya.

## Tahap 3 — Mode mobile dan breakpoint berbasis area konten (baru)

**Tujuan:** satu mekanisme terpusat yang memutuskan kapan editor memakai layout ponsel, supaya tahap shell, viewport, script, dan dialog tidak masing-masing menebak ukuran layar.

- [ ] Ukur area konten efektif (ukuran window dikurangi inset, bukan resolusi piksel atau `isLargeScreen`) dan tetapkan breakpoint berdasarkan pengukuran UI Godot dengan skala UI yang berlaku.
- [ ] Tambahkan satu sumber kebenaran, misalnya enum/ukuran layout di `EditorNode`, dengan sinyal perubahan; komponen UI membaca dari sana, bukan dari orientasi langsung.
- [ ] Definisikan minimal tiga kelas: ponsel portrait sempit, ponsel landscape/lebar, dan desktop/tablet; desktop/tablet harus tetap identik dengan perilaku sekarang.
- [ ] Sediakan override pengaturan editor agar pengguna dapat memaksa atau mematikan layout mobile.
- [ ] Pindahkan keputusan layout yang sudah ada (tab workspace bawah/atas, Touch Actions Panel, RunBar/minimap) ke mekanisme ini.
- [ ] Tambahkan histeresis agar layout tidak bolak-balik saat ukuran berubah kecil (misalnya saat keyboard muncul).
- [ ] Dokumentasikan nilai breakpoint dan alasan pengukurannya pada catatan kemajuan.

**Gerbang selesai:** perubahan ukuran window dan skala UI memicu satu keputusan layout yang konsisten, dan desktop/tablet tidak berubah.

## Tahap 4 — Shell editor mobile: bar atas, bar bawah, panel sheet

**Tujuan:** menjaga viewport utama tetap luas dan membuat panel editor mudah ditemukan di layar ponsel. Tahap ini adalah prototipe inti.

- [ ] Petakan struktur split dock utama, dock di sisi editor, bottom panel, tab, dan minimum size yang memengaruhi area tengah.
- [ ] Buat prototipe shell: bar atas ringkas (konteks proyek, simpan, undo/redo, jalankan), viewport utama, bar alat bawah, dan panel kontekstual.
- [ ] Rancang portrait: viewport sebagai area utama; Scene Tree, FileSystem, Inspector, Node, dan Import dibuka sebagai bottom sheet atau drawer.
- [ ] Rancang landscape: manfaatkan ruang horizontal untuk satu panel samping yang dapat dibuka/ditutup tanpa mengasumsikan tinggi layar besar.
- [ ] Uji bottom sheet, drawer, dan tab untuk panel sekunder terhadap skenario pengguna; pilih berdasarkan hasil.
- [ ] Pastikan setiap panel dapat dibuka, ditutup, diganti, dan dikembalikan lewat kontrol yang tampak; splitter bukan satu-satunya cara.
- [ ] Pertahankan pilihan tab dan state panel saat berpindah orientasi atau breakpoint.
- [ ] Tinjau minimum width dan perilaku splitter agar area konten tetap berguna pada lebar ponsel.
- [ ] Pastikan state dock desktop tidak tertimpa atau rusak ketika layout mobile digunakan.
- [ ] Tinjau Output, Debugger, Animation, dan panel bawah lain agar tidak memakan viewport secara permanen.

**Gerbang selesai:** viewport memiliki ruang kerja layak, dan setiap panel utama dapat dibuka serta ditutup pada kedua orientasi.

## Tahap 5 — Viewport 2D/3D dan toolbar kontekstual

**Tujuan:** membuat alat viewport dapat ditemukan dan dipakai dengan jari tanpa menutupi kanvas.

- [ ] Inventarisasi toolbar, menu konteks, overlay navigasi, kontrol zoom, pilihan tool, grid, gizmo, dan status viewport 2D/3D.
- [ ] Tentukan perilaku toolbar pada ruang sempit: wrapping, overflow menu, kelompok yang dapat digeser, atau kontrol kontekstual; pilih setelah prototipe diuji.
- [ ] Rancang bar alat bawah kontekstual untuk 2D/3D: alat umum tampil jelas, opsi lanjutan mengikuti tool/objek terpilih.
- [ ] Pastikan kembali, simpan, undo/redo, dan jalankan proyek tetap di lokasi konsisten atau menu yang mudah ditemukan; RunBar dapat diakses pada portrait.
- [ ] Tetapkan aturan visibilitas minimap dan indikator viewport agar fungsi penting tidak hilang di portrait.
- [ ] Uji pan, pinch zoom, pilih objek, drag, rotate, scale, multi-select, dan undo/redo pada viewport 2D dengan satu dan beberapa jari.
- [ ] Rancang dan uji navigasi 3D berbasis sentuh (orbit, pan, zoom, fokus objek) beserta kontrol alternatif untuk fungsi yang tidak cocok dengan gesture umum.
- [ ] Pastikan gesture viewport tidak mengambil alih scroll panel, perpindahan tab, atau interaksi Android.
- [ ] Validasi toolbar pada portrait sempit, landscape pendek, dan layar besar; periksa clipping, ikon, label, dan target sentuh.

**Gerbang selesai:** operasi utama 2D/3D dapat dilakukan pada dua orientasi, kontrol penting dapat ditemukan, dan overlay tidak menutupi area kerja secara tak terkendali.

## Tahap 6 — Script editor dan keyboard

**Tujuan:** membuat penulisan dan navigasi kode tetap nyaman saat keyboard virtual mengambil sebagian layar.

- [ ] Petakan perilaku Script Editor saat IME dibuka/ditutup: tinggi viewport, posisi caret, tab, panel bawah, scroll.
- [ ] Pastikan editor mengikuti perubahan tinggi jendela dari keyboard dan memulihkan ruang setelah keyboard ditutup.
- [ ] Pastikan caret dan baris yang diedit selalu terlihat setelah rotasi atau perubahan ukuran keyboard.
- [ ] Tinjau toolbar script, minimap, tab script, pencarian, autocomplete, popup, dan menu konteks pada portrait.
- [ ] Adaptasikan bar alat kontekstual Script Editor tanpa memindahkan aksi coding penting ke menu yang sulit ditemukan; Run, Save, Search, format, dan navigasi tetap tersedia.
- [ ] Uji IME berbeda, autocomplete, emoji/Unicode, Enter/Tab, clipboard, dan seleksi teks.
- [ ] Uji keyboard fisik dan shortcut editor, termasuk saat IME virtual tidak tampil.
- [ ] Pastikan rotasi saat mengetik tidak kehilangan teks, fokus, seleksi, atau caret.

**Gerbang selesai:** satu tugas edit-script representatif dapat diselesaikan dalam portrait dan landscape dengan keyboard virtual maupun fisik tanpa kontrol penting tertutup.

## Tahap 7 — Dialog, picker, pengaturan, dan layar sekunder

**Tujuan:** memastikan seluruh alur di luar viewport utama juga muat serta dapat dipakai pada ponsel.

- [ ] Audit dan sesuaikan FileDialog: Favorites/Recent, daftar berkas, path, nama file, filter, splitter, tombol aksi, dan ukuran popup.
- [ ] Audit Project Settings: baris custom property, kategori, pencarian, editor nilai, popup, fokus keyboard.
- [ ] Audit Project Export: ukuran dialog tersimpan, perubahan orientasi, daftar preset, opsi, konfirmasi.
- [ ] Audit dialog konfirmasi, penyimpanan/perubahan tak tersimpan, import, warning/error, dan popup kontekstual.
- [ ] Hitung ulang ukuran, posisi, dan anchor dialog terhadap area aman setelah rotasi dan perubahan inset.
- [ ] Pastikan konten panjang dapat discroll dan tombol konfirmasi tetap terjangkau pada layar pendek.
- [ ] Gunakan bottom sheet untuk detail sekunder hanya bila prototipe menunjukkan alur lebih jelas; pertahankan dialog untuk keputusan penting.
- [ ] Audit Project Manager dan alur membuat/membuka/mengimpor proyek, termasuk pemilih direktori dan izin akses Android.
- [ ] Audit Asset Library pada koneksi lambat dan layar sempit.
- [ ] Audit ImportDock, Inspector, Animation, Shader, Audio, Version Control, Debugger, dan panel sekunder lain untuk overflow, scroll, popup, dan kontrol terlalu rapat.
- [ ] Pastikan popup tidak tampil di balik keyboard atau keluar area aman; pulihkan ukuran tersimpan dengan batas minimum/maksimum sesuai ruang terkini.

**Gerbang selesai:** semua alur layar sekunder dalam matriks penerimaan dapat dibuka, dibaca, discroll, dan diselesaikan pada kedua orientasi.

## Tahap 8 — Sentuhan dan input eksternal

**Tujuan:** mengurangi salah sentuh dan memastikan editor tetap dapat dipakai oleh pola input berbeda.

- [ ] Ukur kontrol yang sering dipakai dan tetapkan target sentuh minimum setelah dibandingkan dengan panduan Android dan pola tema Godot.
- [ ] Tinjau jarak antar-target, jangkauan satu tangan, hover-only affordance, dan kebutuhan menu konteks.
- [ ] Uji drag-and-drop dock, splitter, tree, file, handle transform, timeline, dan panel floating dengan jari.
- [ ] Tinjau Touch Actions Panel: discoverability, lokasi awal, posisi setelah rotasi, kemampuan dipindah, batas layar, dan tindakan.
- [ ] Sediakan alternatif UI yang terlihat bila gesture dua jari atau modifier keyboard tidak tersedia.
- [ ] Uji stylus, mouse, trackpad, keyboard eksternal, dan kombinasinya.
- [ ] Pastikan kontrol sentuh tidak menghilangkan jalur mouse/keyboard.

**Gerbang selesai:** tugas inti dapat dilakukan dengan sentuhan dan input eksternal tetap berfungsi.

## Tahap 9 — Aksesibilitas, safe area, dan lifecycle Android

**Tujuan:** mencegah kontrol tertutup oleh notch, navigation bar, keyboard, atau perubahan lifecycle, dan menjaga editor dapat diakses.

- [ ] Petakan penggunaan safe area/insets dan konsistensinya antara Java/Kotlin, DisplayServer Android, dan UI editor.
- [ ] Uji cutout, status bar, navigation bar, edge-to-edge, navigasi gesture/tombol, dan perubahan inset saat rotasi.
- [ ] Uji IME dengan beberapa tinggi keyboard dan mode resize/pan, termasuk saat popup atau panel terbuka.
- [ ] Uji dijeda/dilanjutkan, layar terkunci, rotasi saat kembali dari background, dan pemulihan state editor.
- [ ] Uji ponsel lipat atau perubahan ukuran dinamis bila perangkat tersedia.
- [ ] Uji beberapa skala UI dan ukuran teks Android; tidak ada kontrol utama bergantung pada DPI/piksel tertentu.
- [ ] Baca ulang status orientasi, safe area, dan ukuran window setelah konfigurasi Android berubah.
- [ ] Uji TalkBack: urutan fokus, nama kontrol, state, aksi, modal dialog, perpindahan antar panel.
- [ ] Uji kontras, pembesaran teks/UI, navigasi fokus, dan indikator fokus untuk keyboard fisik.
- [ ] Pastikan kontrol aksesibilitas tidak bergantung pada gesture saja.

**Gerbang selesai:** kontrol tetap terlihat dan interaktif pada system bars, cutout, IME, rotasi, dan lifecycle yang masuk matriks uji; TalkBack tidak terjebak pada alur utama.

## Tahap 10 — Otomasi, validasi, dokumentasi, dan rilis bertahap

**Tujuan:** menjaga perbaikan tidak kembali rusak, tidak mengganggu desktop, dan siap ditinjau.

- [ ] Tambahkan unit/integration test untuk breakpoint, orientasi, pemulihan panel, popup bounds, dan state yang dapat direproduksi.
- [ ] Tambahkan Android build/test job relevan ke CI tanpa menghidupkan kembali job platform yang tidak diperlukan.
- [ ] Buat tes screenshot/golden untuk halaman dan dialog penting pada ukuran efektif portrait dan landscape.
- [ ] Buat checklist uji manual: langkah reproduksi, hasil diharapkan, model perangkat, ruang bukti.
- [ ] Bila emulator/perangkat tersedia, jalankan skenario tugas pengguna dan rekam clipping, kontrol tertutup, salah sentuh, dan kegagalan rotasi. Ketiadaan perangkat tidak menghentikan validasi sandbox.
- [ ] Jalankan regresi desktop dan tablet untuk shell, dock, 2D/3D, script, dialog, dan export.
- [ ] Ulangi perbaikan dan validasi untuk isu yang gagal; jangan menandai lulus hanya karena build berhasil.
- [ ] Pastikan laporan bug memuat versi/commit, perangkat, langkah, orientasi, skala UI, dan bukti visual.
- [ ] Dokumentasikan layout adaptif, breakpoint, kontrol sentuh, dan pengaturan yang terlihat pengguna; perbarui dokumentasi editor setting bila ada perubahan.
- [ ] Pecah perubahan menjadi PR fokus dengan tujuan, bukti sebelum/sesudah, perangkat uji, hasil tes, dan dampak desktop.
- [ ] Minta review desain/arsitektur kontributor Godot sebelum memperluas perubahan lintas komponen UI bersama; tangani review.
- [ ] Pastikan adaptasi CapCut hanya pola interaksi, tanpa menyalin tampilan, merek, ikon, atau aset.
- [ ] Uji build kandidat pada pengguna/perangkat terbatas bila memungkinkan.
- [ ] Tandai roadmap final hanya setelah gerbang semua tahap dalam cakupan rilis terpenuhi dan bukti PR/commit dicatat.

**Gerbang selesai:** CI Android lulus; tes visual dan manual lulus; tidak ada regresi desktop yang belum ditangani; checklist mencerminkan status sebenarnya.

## Catatan kemajuan pengerjaan

Tambahkan satu baris untuk setiap tugas yang selesai atau terhalang. Jangan mencatat kata sandi, token, atau data privat di file ini.

| Tanggal | Tahap/tugas | Bukti PR/commit dan tes | Status atau hambatan |
|---|---|---|---|
| 2026-12-13 | Tahap 0 — roadmap awal dan aturan kemajuan | Dokumen ini dibuat; implementasi belum dimulai | Selesai |
| 2026-12-13 | Tahap 0 — arah visual CapCut-inspired | Panduan mobile dan catatan perubahan UI CapCut ditinjau; roadmap diperbarui tanpa perubahan source code | Selesai |
| 2026-12-13 | Tahap 0 — integrasi roadmap dan validasi | [PR #3](https://github.com/hafefrock/godot/pull/3); commit `ec6440e`; merge `3d8f01f`; codespell dan git diff --check pada working copy lulus; static checks, Android Editor, template arm32/arm64 lulus | Selesai; Android Editor lulus setelah rerun usai kegagalan resolusi plugin Gradle pada percobaan pertama |
| 2026-12-13 | Tahap 0 — pembaruan status merge | [PR #4](https://github.com/hafefrock/godot/pull/4); merge commit `50f5b2f` | Selesai |
| 2026-12-13 | Tahap 1 — baseline source dan spesifikasi awal | Commit `457084c`; konfigurasi Android Editor dibandingkan dengan baseline; listing Google Play Indonesia dan panduan CapCut resmi diperiksa; peta adaptasi, matriks rencana, serta skenario ditambahkan; `git diff --check` lulus; source code tidak berubah | Sebagian selesai; tangkapan layar dan breakpoint masih tertunda; validasi perangkat bukan prasyarat; kriteria disetujui kemudian pada 13 Desember 2026 |
| 2026-12-13 | Tahap 1 — referensi publik CapCut | [Commit `a9a27b4`](https://github.com/hafefrock/godot/commit/a9a27b4); galeri Google Play 13 screenshot diperiksa; screenshot mobile 1–8 dibedakan dari promosi desktop/web 9–13; referensi 1, 4, 5, 7, dan 8 ditautkan; `git diff --check` lulus; source UI tidak berubah | Selesai untuk referensi konseptual; pemeriksaan versi terpasang tidak diperlukan; validasi perangkat belum dilakukan dan bukan prasyarat |
| 2026-12-13 | Tahap 1 — persetujuan kriteria dan audit statis orientasi | Pengguna menyetujui kriteria penerimaan; audit `BaseGodotEditor.kt` dan Android manifest pada `c91f6703c1`; temuan beserta batas validitas dicatat di bagian audit statis; `git diff --check` lulus setelah pembaruan roadmap | Kriteria disetujui; screenshot baseline dan pengukuran breakpoint aktual masih tertunda; akses emulator/perangkat bukan syarat melanjutkan implementasi |
| 2026-12-13 | Perubahan prioritas — mulai prototipe UI mobile tanpa menunggu perangkat | Arahan pengguna: fokus pada tampilan editor ponsel; CapCut, After Effects, dan Alight Motion hanya referensi; startup editor Android tidak lagi mengunci ponsel ke landscape, dan keluar dari Distraction Free Mode kembali mengikuti pilihan orientasi Android; pemeriksaan statis memastikan landscape lock tidak ada, callback orientasi tetap dipanggil, dan manifest mengizinkan orientasi pengguna | `git diff --check` dan pemeriksaan statis lulus; Gradle berhenti saat konfigurasi karena executable `scons` tidak ditemukan; validasi orientasi runtime belum dijalankan |
| 2026-12-13 | Tahap 2/3 (penomoran lama) — posisi tab workspace mengikuti orientasi | `editor/editor_node.cpp`: orientasi awal ditentukan dari dimensi window saat masuk tree; tab workspace diatur ke bawah pada portrait dan ke atas pada landscape; callback rotasi berikutnya tetap memakai sensor orientation; `git diff --check` lulus dan API diverifikasi terhadap source | Validasi statis sandbox lulus; build C++ tidak dapat dijalankan karena `scons` tidak tersedia dan `clang-format` juga tidak terpasang; validasi runtime belum dilakukan |
| 2026-12-13 | Tahap 2 — inisialisasi Touch Actions Panel | Commit `a7c47f2`; handler `orientation_changed` kini juga dijalankan saat panel masuk tree berdasarkan dimensi window, mengatur orientasi awal tanpa menunggu rotasi; `git diff --check` lulus | Validasi source statis lulus; build/runtime Android belum diuji karena `scons` tidak tersedia; audit callback orientasi yang lain masih berlangsung |
| 2026-12-13 | Tahap 2 — audit statis callback orientasi dan resize | Ditelusuri `BaseGodotEditor.kt`, JNI `EditorUtils.orientationChanged`, `EditorNode`, serta `TouchActionsPanel`: request orientasi Android dipagari oleh `overrideOrientationRequest()` dengan pengecualian sementara Distraction Free Mode; konfigurasi Android meneruskan perubahan sensor ke JNI pada layar kecil; tab utama, RunBar/minimap, Touch Actions Panel, dan keyboard spacer memiliki jalur callback masing-masing | Audit statis sebagian selesai. Sebelum perubahan resize dinamis di bawah, `_viewport_resized()` hanya mencatat mode window; popup/dock dan pemulihan state juga belum terbukti. Tugas audit callback dan uji tetap terbuka; tidak ada build/runtime Android atau tes desktop/tablet yang dapat diklaim |
| 2026-12-13 | Tahap 2 — peta dan kebijakan orientasi | Pencarian statis `screenOrientation`, `SCREEN_ORIENTATION_*`, `requestedOrientation`, dan `overrideOrientationRequest()`; pembacaan manifest, `BaseGodotEditor.kt`, serta `GodotXRGame.kt`; rincian kebijakan non-XR dan pengecualian game/XR dicatat pada bagian “Kebijakan orientasi Android” | Tugas pemetaan dan kebijakan orientasi selesai sebagai audit source. Ambang 840 dp tidak dijadikan breakpoint layout. Runtime Android, resize, dan regresi perangkat tetap belum diuji |
| 2026-12-13 | Tahap 2 — terapkan layout saat ukuran viewport berubah | `editor/editor_node.cpp` dan `editor/gui/touch_actions_panel.cpp/.h`: hubungkan `Viewport.size_changed`, baca ukuran window dan terapkan ulang layout portrait/landscape hanya bila rasio berubah; lepas koneksi panel pada `NOTIFICATION_EXIT_TREE`. `git diff --check` lulus; kecocokan pola koneksi diverifikasi terhadap callback resize EditorNode yang sudah ada | Implementasi selesai, tetapi pemeriksaan compile/runtime belum dapat dijalankan karena `scons` dan `clang-format` tidak tersedia. Tugas audit callback dan uji rotasi/resize tetap `[ ]`; popup, dock, inset, keyboard, serta perubahan layar tanpa perbedaan rasio masih perlu audit/validasi |
| 2026-12-13 | Tahap 2 — inisialisasi orientasi kontrol Android | `BaseGodotEditor.onGodotMainLoopStarted()` kini meneruskan konfigurasi portrait/landscape awal ke `EditorUtils.orientationChanged()` setelah loop siap; menutup celah RunBar/minimap yang sebelumnya baru berubah setelah event konfigurasi berikutnya. `git diff --check` dan pemeriksaan statis cabang orientasi lulus; `./gradlew --no-daemon :editor:compileDebugKotlin` dicoba ulang | Gradle berhenti saat konfigurasi project `:lib` karena tidak menemukan executable `scons`; Kotlin belum terkompilasi dan runtime Android belum diuji. Pengujian visual/runtime portrait awal masih terbuka |
| 2026-12-13 | Tahap 2 — invalidasi cache spacer keyboard saat orientasi berubah | `EditorNode::_screen_orientation_changed()` kini mengatur `last_vk_height = -1` sebelum mereset spacer, agar loop berikutnya menerapkan ulang tinggi IME walau nilai numeriknya sama setelah rotasi kembali ke portrait; verifikasi source statis dan `git diff --check` | Implementasi statis tercatat; build C++/Android dan pengujian IME/rotasi belum berjalan. Checklist callback luas tetap terbuka |
| 2026-12-13 | Roadmap — susun ulang tahap mobile-first | Atas permintaan pengguna: Tahap 3 baru (mode mobile dan breakpoint) disisipkan; shell dimajukan ke Tahap 4; viewport, script, dialog menjadi Tahap 5–7; sentuhan Tahap 8; aksesibilitas + safe area + lifecycle digabung Tahap 9; otomasi + dokumentasi + rilis digabung Tahap 10. Tugas breakpoint dipindah dari Tahap 1 dan 2 ke Tahap 3. Tidak ada perubahan source code | Hanya perubahan dokumen; belum digabung ke `master`. Penomoran tahap pada baris log lama mengikuti penomoran sebelum penyusunan ulang |

## Temuan audit yang menjadi alasan urutan kerja

Audit source pada baseline di atas menemukan bahwa editor meminta landscape pada ponsel yang diklasifikasikan sebagai layar kecil dan memblokir perubahan orientasi normal. Audit juga menemukan lebar minimum dock di sisi editor, dialog konfirmasi yang memiliki lebar minimum, struktur FileDialog berdampingan, risiko posisi Touch Actions Panel setelah rotasi, serta perilaku pan dua jari viewport 3D yang bukan jalur pan umum.

Source Godot sudah menyediakan beberapa fondasi yang dapat dipakai: toolbar 2D/3D yang dapat membungkus, kontrol navigasi sentuh viewport 3D, pilihan pengaturan skala, safe-area/keyboard Android, serta touchscreen optimization pada splitter. Roadmap memprioritaskan pengujian perangkat sebelum menganggap fondasi tersebut cukup untuk UX ponsel.

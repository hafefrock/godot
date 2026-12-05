# Roadmap: editor video di fork Godot

Terakhir diperbarui: 5 Des 2026 (kode terakhir di `master`: commit `f4e052d`, 30 Nov 2026).

## Tujuan
APK dari fork `hafefrock/godot` yang saat dibuka **langsung menjadi editor video**, bukan editor game:
tulis cerita, AI membuat adegan, edit dengan timeline, lalu render jadi mp4.
Tampilannya setingkat aplikasi video seperti CapCut, InShot, dan Alight Motion, dengan AI di depan.
Semua dikerjakan dari satu HP (Redmi A3, tanpa komputer).

## Cara kerja kita
- Kode editor video: repo `hafefrock/godot`, folder `modules/video_tab` (C++).
- APK dibuild otomatis di GitHub Actions (job Editor, arm32) setiap commit ke `master`.
- Render video: repo `hafefrock/godot-render` (Godot + FFmpeg di GitHub Actions).
- Siklus: ubah kode, build, pasang APK, coba, kirim tangkapan layar atau log bila ada masalah.
- Batas yang perlu diingat:
  - File di `.github/workflows` harus ditempel sendiri (connector tidak punya izin menulisnya).
  - Kode C++ belum bisa dicoba sebelum dibuild, jadi build pertama sering ada galat kecil.
  - Satu putaran build memakan waktu lama, jadi perubahan dikirim dalam langkah kecil.

## Status saat ini
Sudah berhasil dan terbukti di HP:
- Render adegan JSON menjadi mp4 lewat GitHub Actions (juga dengan teks, gerak, fade, zoom).
- APK editor arm32 terpasang di Redmi A3.
- Mode Video tampil langsung saat aplikasi dibuka (di atas Project Manager).

Sudah ditulis tetapi belum dikonfirmasi di HP:
- Tata letak HP tegak (panel di bawah) dan mendatar (panel di kanan), skala otomatis.
- Timeline: geser batang, tarik ujung untuk memotong, ketuk angka untuk pindah waktu.
- Urung/ulang, simpan otomatis, panel properti, pratinjau, tombol putar.
- Render lewat GitHub dari dalam editor (butuh token GitHub).
- Artifact build hanya berisi APK debug.

## Tahap

### Tahap 1: mantapkan tampilan sekarang (sedang berjalan)
- Isi: pastikan tata letak tegak dan mendatar rapi, tidak ada yang terpotong, tombol nyaman disentuh.
- Selesai bila: semua bagian terlihat di layar tegak maupun mendatar, dan alur tambah teks, ubah, geser, putar bekerja tanpa galat.

### Tahap 2: mulai dari cerita (AI di dalam editor)
- Isi: layar awal "Tulis ceritamu" dan tombol "Buat video". Gemini dipanggil dari C++, hasilnya jadi adegan di timeline. Kunci Gemini disimpan di pengaturan, hanya di HP.
- Selesai bila: satu cerita pendek menghasilkan adegan lengkap (judul dan subtitle) tanpa mengetik JSON.
- Risiko: format jawaban AI tidak selalu rapi, jadi perlu pembersihan dan pesan galat yang jelas.

### Tahap 3: edit lewat perintah AI
- Isi: kolom "Minta AI" ("judul lebih besar", "warna biru", "tambah jeda"). AI mengubah adegan, dan hasilnya bisa dibatalkan dengan Urung.
- Selesai bila: perintah sederhana mengubah adegan dengan benar dan tidak merusak item lain.

### Tahap 4: sentuhan tampilan HP
- Isi: bilah alat bawah yang berubah sesuai item terpilih, panel properti sebagai lembar yang naik dari bawah, pengaturan (token, kunci) di dialog tersendiri, tombol Render dengan status dan hasil yang jelas.
- Selesai bila: pemakaian terasa seperti aplikasi video, bukan formulir.

### Tahap 5: media
- Isi: gambar dari galeri, klip video, musik latar dengan volume, pengatur suara narasi.
- Selesai bila: gambar dan musik dari HP bisa dipakai di adegan dan muncul di video hasil render.
- Risiko: pemilih file Android dan pengiriman file besar ke GitHub; perlu keputusan cara kirimnya.

### Tahap 6: rasio dan kualitas
- Isi: pilihan 9:16, 1:1, dan 16:9; pilihan resolusi dan FPS. Skrip render di `godot-render` menyesuaikan.
- Selesai bila: video vertikal untuk Shorts dan Reels bisa dirender tanpa potongan.

### Tahap 7: animasi dan gaya
- Isi: animasi gerak sederhana (geser, zoom, muncul), gaya subtitle (kata per kata, warna menyala), template siap pakai.
- Selesai bila: satu template menghasilkan video yang enak ditonton tanpa mengatur satu per satu.

### Tahap 8: hasil render kembali ke aplikasi
- Isi: aplikasi memantau proses render, mengunduh mp4, lalu memutarnya di dalam aplikasi. Opsi: APK diunduh langsung lewat GitHub Releases tanpa zip.
- Selesai bila: dari tombol Render sampai video bisa ditonton, tanpa membuka GitHub.

### Tahap 9: kerapian dan identitas
- Isi: banyak proyek dan daftar proyek, cadangan, nama dan ikon aplikasi, hilangkan sisa tampilan editor game, penanganan galat yang ramah.
- Selesai bila: aplikasi terasa seperti produk sendiri.

### Tahap 10: rilis dan pemeliharaan
- Isi: APK rilis bertanda tangan, halaman rilis, cara pembaruan. Opsional: render langsung di HP dengan Movie Maker (perlu diuji di Redmi A3), dan sinkron dengan pembaruan upstream Godot.
- Selesai bila: ada versi stabil yang bisa dipasang orang lain.

## Keputusan terbuka
- Render di cloud (butuh token dan internet) atau juga di HP (belum pasti kuat di Redmi A3).
- Cara mengirim file besar (gambar, musik, klip) ke render.
- Nama aplikasi dan ikon.
- Seberapa jauh editor game disembunyikan, dan apakah Project Manager masih perlu diakses.

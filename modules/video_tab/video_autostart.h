#pragma once

// Saat aplikasi dibuka dan yang tampil adalah Project Manager (bukan editor proyek),
// buat dan buka project bawaan "Video AI" secara otomatis supaya langsung masuk ke Mode Video.
// Tidak berlaku bila aplikasi dibuka dengan argumen (misalnya "Quit to Project List"),
// sehingga Project Manager masih bisa diakses.
void video_autostart_install();

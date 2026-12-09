# Contributing

> **DISCLAIMER — repositori ujian, bukan proyek open source sungguhan.**
> Panduan ini meniru alur kontribusi proyek open source untuk keperluan ujian
> GitHub. Tidak ada rilis, tidak ada SLA, dan tidak ada merge oleh peserta.
> Semua issue, PR, dan identitas kontributor bersifat fiktif. Pengelola repo
> adalah dosen; peserta berperan sebagai kontributor eksternal.

Terima kasih sudah ikut latihan kontribusi. Repo ini kecil dan sengaja tanpa
dependensi: satu perintah build untuk kompilasi dan tes.

## Daftar isi

- [Kode etik singkat](#kode-etik-singkat)
- [Cara berkontribusi](#cara-berkontribusi)
- [Menyiapkan lingkungan](#menyiapkan-lingkungan)
- [Mengklaim quest (khusus ujian)](#mengklaim-quest-khusus-ujian)
- [Branch dan commit](#branch-dan-commit)
- [Menulis tes](#menulis-tes)
- [Aturan kode](#aturan-kode)
- [Mengirim pull request](#mengirim-pull-request)
- [Review dan counter PR](#review-dan-counter-pr)
- [Checklist PR](#checklist-pr)
- [Lisensi](#lisensi)

## Kode etik singkat

- Kritik kode, bukan orangnya.
- Sertakan bukti (tes, perintah, output), bukan opini saja.
- Jangan menyalin pekerjaan peserta lain; tulis commit dan tes sendiri.

## Cara berkontribusi

Ada empat jenis kontribusi yang dinilai pada ujian ini:

1. **Bug** — perbaiki cacat di `toko.ds` atau `toko.sort`, sertakan tes regresi.
2. **Fitur kecil** — menu, ringkasan, atau utilitas kecil beserta tes.
3. **Fitur kompleks** — struktur data atau integrasi besar; sertakan catatan desain singkat.
4. **Counter PR** — sanggah PR lama dengan PR baru yang membawa tes gagal di branch lama.

Laporkan bug baru lewat issue dengan menyertakan OS, versi compiler, langkah
reproduksi, hasil yang diharapkan, dan hasil sebenarnya.

## Menyiapkan lingkungan

```bash
# 1. Fork repositori, lalu clone fork-mu
git clone https://github.com/muhammadzaini213/Cashier-Escape-Room-ULTRA-HD-Bedrock-Edition.git.git

# 2. Masuk ke folder proyek
cd Cashier-Escape-Room-ULTRA-HD-Bedrock-Edition

# 3. Jalankan tes publik (Linux/macOS)
./build.sh test

# 4. Jalankan aplikasi kasir (Linux/macOS)
./build.sh run

# 5. Windows (MinGW/MSYS2, dari cmd)
build.bat test
```

Kebutuhan: **compiler C++17**. Tanpa Maven, Gradle, atau dependensi lain.

## Mengklaim quest (khusus ujian)

> Bagian ini hanya berlaku untuk simulasi ujian, bukan proyek open source biasa.

- Setiap peserta mengerjakan **4 quest**; satu quest = satu issue = satu PR.
- Klaim issue dengan komentar singkat, misalnya `ambil #123`. Komentar tidak dinilai.
- Satu issue maksimal diklaim **4 peserta**; klaim pertama berdasarkan waktu komentar.
- Issue yang sudah memiliki PR benar, issue bukan-bug, info kurang, dan noise **bukan quest**.
- Setiap quest dinilai dari head PR: tidak ada merge.

## Branch dan commit

Buat branch dari `main`, satu branch per quest.

```bash
# 1. Selalu mulai dari main terbaru
git checkout main && git pull

# 2. Buat branch dengan nama konvensional
git checkout -b bugfix/hashmap-remove-size

# 3. Commit kecil dan jelas
git commit -m "fix(hashmap): kurangi size saat remove"
```

Kaidah penamaan:

- `bugfix/<ringkas>` untuk perbaikan bug
- `feature/<ringkas>` untuk fitur
- `docs/<ringkas>` atau `chore/<ringkas>` untuk non-perilaku

Format commit mengikuti Conventional Commits: `fix(...)`, `feat(...)`,
`test(...)`, `docs(...)`, `refactor(...)`, `chore(...)`.

## Menulis tes

- Tes diletakkan di `src/test/toko/` dengan nama berkas berakhiran `Test.cpp`.
- Satu tes ditulis dengan makro `TEST(NamaKelas, testXxx) { ... }`.
- Gunakan asersi mini dari `toko/testkit/T.hpp` (`assertEquals`, `assertTrue`, `assertThrows`).
- Tes harus deterministik: jangan bergantung pada OS, locale, atau waktu.
- Untuk bug, tambahkan tes yang **gagal sebelum perbaikan** dan lulus sesudahnya.
- **Jangan mengubah atau menghapus tes lama.** Hanya tambah tes baru.

```bash
# Menjalankan seluruh tes setelah menambah tes
./build.sh test
```

## Aturan kode

Ditegakkan oleh `PolicyTest` di `src/test/toko/`:

- Pustaka standar C++ boleh dipakai; struktur data inti tetap milik proyek ini.
- Uang memakai `long long` rupiah. Jangan `double` atau `float`.
- Tanpa karakter non-ASCII di `src/main`.
- Output memakai `"\n"` eksplisit; jangan `std::endl` atau `printf`.
- Jangan memakai `setlocale` atau `std::locale`.
- Baca/tulis file memakai aliran C++ eksplisit, bukan `fopen`.
- Jangan mengubah `build.sh`, workflow CI, atau konfigurasi repo.

## Mengirim pull request

1. Push branch ke fork-mu.
2. Buka PR dari fork ke repositori asal.
3. Tulis judul yang jelas dan badan PR berisi:
   - ringkasan perubahan,
   - issue yang ditutup (`Closes #N`),
   - cara menguji (`./build.sh test` (Linux/macOS) atau `build.bat test` (Windows)),
   - catatan risiko atau perubahan perilaku.
4. Pastikan CI hijau dan semua tes publik lulus.

## Review dan counter PR

- Reviewer mengomentari kode, bukan sekadar menyetujui.
- Bantahan terhadap PR lain wajib berupa **PR baru** yang membawa tes gagal di
  branch PR lama.
- Argumen tanpa tes tidak dihitung.
- Peserta tidak melakukan merge; pengelola yang menilai.

```bash
# 1. Ambil branch PR lama untuk diperiksa
git fetch origin pull/<nomor-PR>/head:review/pr-<nomor-PR>

# 2. Jalankan tes di branch itu, lalu buktikan kegagalannya
git checkout review/pr-<nomor-PR>
./build.sh test
```

## Checklist PR

- [ ] Satu PR untuk satu quest.
- [ ] Branch dibuat dari `main` terbaru.
- [ ] `./build.sh test` (Linux/macOS) atau `build.bat test` (Windows) lulus.
- [ ] Tes baru gagal sebelum perbaikan (untuk bug) dan lulus sesudahnya.
- [ ] Tidak mengubah atau menghapus tes lama.
- [ ] `PolicyTest` lulus.
- [ ] Badan PR memuat `Closes #N` atau `Refs PR #M` untuk counter PR.
- [ ] Tidak ada file build, `.class`, atau kredensial yang ikut ter-commit.

## Lisensi

Materi ujian internal. Kontribusi di repositori ini hanya untuk kegiatan
pembelajaran dan tidak dimaksudkan untuk dipakai di produksi.

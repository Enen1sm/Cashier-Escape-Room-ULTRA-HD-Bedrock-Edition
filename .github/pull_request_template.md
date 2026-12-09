## Deskripsi

<!-- Jelaskan perubahan: apa masalahnya, apa yang diubah, dan mengapa. -->

## Jenis quest

- [ ] Bug
- [ ] Fitur kecil
- [ ] Fitur kompleks
- [ ] Counter PR (sanggahan PR lama)

## Issue terkait

Closes #

<!-- Khusus counter PR, tulis: Refs PR #<nomor> -->

## Before

<!-- WAJIB: screenshot kondisi sebelum perbaikan. Tempel gambar dengan drag & drop. -->

| Before |
|---|
| _tempel screenshot di sini_ |

## After

<!-- WAJIB: screenshot kondisi sesudah perbaikan. -->

| After |
|---|
| _tempel screenshot di sini_ |

> Untuk perubahan non-UI, screenshot output terminal sebelum dan sesudah, misalnya hasil `java Build.java test` atau keluaran aplikasi.

## Files affected

- `path/ke/berkas` — alasan perubahan
- `path/ke/berkas` — alasan perubahan

## Cara menguji

```bash
java Build.java test
```

## Checklist

- [ ] Satu PR untuk satu quest (tidak menumpuk beberapa issue)
- [ ] Tes regresi baru gagal sebelum perbaikan dan lulus sesudahnya
- [ ] Tidak mengubah atau menghapus tes lama
- [ ] `PolicyTest` lulus
- [ ] Screenshot Before dan After terlampir
- [ ] Badan PR memuat `Closes #N` (atau `Refs PR #M` untuk counter PR)

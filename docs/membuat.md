# Membuat library sendiri

Punya kode yang sudah pernah kalian salin ke dua proyek? Itu calon library. Baru dipakai di satu proyek? Biarkan saja dulu.

## Langkah 1: buat foldernya

```
NamaLibrary/
  src/NamaLibrary.h
  library.json
  README.md
```

- `src/` berisi kodenya. Contohnya [`src/RelayAman.h`](https://github.com/hendrieepis/RelayAman/blob/main/src/RelayAman.h).
- `library.json` berisi nama dan nomor versinya. Salin dari [`library.json`](https://github.com/hendrieepis/RelayAman/blob/main/library.json) di sini, lalu ganti nama, keterangan, dan alamatnya.

**Yang jangan masuk ke library:** nomor pin yang sudah pasti, nama Wi-Fi, dan password. Itu urusan proyek. Di sini pinnya dikirim lewat `RelayAman pompa(19)`.

## Langkah 2: coba dulu di laptop

Taruh library dan proyeknya bersebelahan:

```
Documents/
  NamaLibrary/
  proyek-pompa/
```

Di `platformio.ini` milik `proyek-pompa`:

```ini
lib_deps =
  symlink://../NamaLibrary
```

Sekarang setiap perubahan di library langsung terpakai di proyek, tanpa push.

Kode lama yang disalin ke proyek jangan lupa dihapus, supaya tidak bingung mana yang dipakai.

## Langkah 3: kirim ke GitHub dan beri versi

Buat repo kosong di GitHub, lalu di folder library:

```bash
git init -b main
git add .
git commit -m "Versi pertama"
git remote add origin https://github.com/NAMA-KALIAN/NamaLibrary.git
git tag -a v1.0.0 -m "Versi pertama"
git push -u origin main v1.0.0
```

Nomor di tag dan di `library.json` harus sama.

### Dari mana file zip dan tar.gz-nya?

Buka repo kalian di GitHub, klik **Tags**, lalu klik `v1.0.0`. Di bagian **Assets** sudah ada dua file:

- **Source code (zip)**
- **Source code (tar.gz)**

**Kalian tidak perlu membuatnya.** GitHub membuat keduanya sendiri begitu tag di-push. Isinya sama, yaitu semua file di repo pada versi itu. Yang berbeda cuma bungkusnya: zip biasa dipakai di Windows, tar.gz di Linux.

Contohnya di repo ini: [halaman v1.1.0](https://github.com/hendrieepis/RelayAman/releases/tag/v1.1.0).

| Pertanyaan | Jawaban |
|---|---|
| File-nya tidak muncul? | tag-nya belum di-push. Jalankan `git push origin v1.0.0` |
| Perlu diunduh untuk memakai library? | tidak. PlatformIO mengambilnya sendiri dari `lib_deps` |
| Perlu mengunggah zip buatan sendiri? | tidak |

**Opsional: tambahkan catatan rilis.** Supaya orang tahu apa yang baru di versi itu:

1. Di halaman repo, klik **Releases**, lalu **Draft a new release**.
2. Di pilihan tag, pilih `v1.0.0` yang sudah ada.
3. Isi judul dan catatannya, misalnya "Versi pertama: nyala dan mati".
4. Klik **Publish release**.

Tanpa langkah ini pun, library-nya sudah bisa dipasang orang lain.

## Langkah 4: pakai alamat GitHub-nya

Ganti baris `symlink` tadi. Jangan sampai lupa, karena folder itu cuma ada di laptop kalian:

```ini
lib_deps =
  https://github.com/NAMA-KALIAN/NamaLibrary.git#v1.0.0
```

## Langkah 5: ada bug atau tambahan?

1. Betulkan di library, bukan di proyeknya.
2. Naikkan nomor di `library.json`, lalu commit.
3. Beri tag baru dan push: `git tag -a v1.1.0 -m "Tambah batas waktu"`, lalu `git push origin main v1.1.0`.
4. Di tiap proyek, ganti nomor setelah `#`, kompilasi, lalu uji di alatnya.

Proyek yang nomornya belum diganti tetap memakai versi lama. Itu memang sengaja, supaya alat yang sudah jalan tidak berubah tanpa kalian tahu.

| Yang berubah | Nomornya | Proyek lama |
|---|---|---|
| Bug dibetulkan | 1.1.0 menjadi 1.1.**1** | aman |
| Ada tambahan | 1.0.0 menjadi 1.**1**.0 | aman |
| Cara pakainya berubah, misalnya nama fungsi diganti | 1.1.0 menjadi **2**.0.0 | harus disesuaikan |

Tag yang sudah dipakai jangan dipindah. Ada yang salah? Buat nomor baru.

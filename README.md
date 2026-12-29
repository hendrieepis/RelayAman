# RelayAman

Library kecil untuk menyalakan relay di ESP32, yang bisa **mati sendiri kalau kelamaan menyala**. Cocok untuk pompa, kipas, atau lampu.

Ini kode untuk video episode 16 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE). Bisa langsung dipakai, bisa juga jadi contoh untuk membuat library sendiri.

| Papan | Sudah dicoba? |
|---|---|
| Papan relay ESP32-C6, pin 19 | sudah, di alat sungguhan |
| ESP32 biasa (DevKit) | baru kompilasi |
| Tipe lain | belum |

> **Untuk pompa sungguhan, jangan mengandalkan library ini saja.** Program bisa macet dan relay bisa lengket. Pasang juga pengaman lain, misalnya pelampung.

## Mulai dari mana? Pakai cara ATM

Jangan buru-buru membuat library sendiri. Coba dulu yang ini, supaya tidak pusing di awal.

1. **Amati:** buka [`src/RelayAman.h`](src/RelayAman.h) dan [`library.json`](library.json). Isinya pendek.
2. **Tiru:** pasang di proyek kalian sampai jalan. Ikuti [Cara memakai](#cara-memakai).
3. **Modifikasi:** ubah sedikit-sedikit jadi library kalian sendiri. Ikuti [Membuat library sendiri](#membuat-library-sendiri).

Sambil menonton videonya, ini bagian yang cocok:

| Bab di video | Bagian di sini |
|---|---|
| 2. Isi library | [Langkah 1](#langkah-1-buat-foldernya) dan [Langkah 3](#langkah-3-kirim-ke-github-dan-beri-versi) |
| 3. Dipakai di proyek | [Cara memakai](#cara-memakai) |
| 4. Kenapa versinya dikunci | [Kalau ada masalah](#kalau-ada-masalah) |
| 5. Dibetulkan sekali | [Langkah 5](#langkah-5-ada-bug-atau-tambahan) |
| 6. Arti nomor versi | [Langkah 5](#langkah-5-ada-bug-atau-tambahan) |
| 7. Coba dulu, baru beri tag | [Langkah 2](#langkah-2-coba-dulu-di-laptop) |

Di video, bab 3 memakai `v1.0.0`, lalu naik ke `v1.1.0` di bab 5. Contoh di bawah langsung memakai `v1.1.0`.

## Cara memakai

**1. Tambahkan alamatnya** di `platformio.ini` proyek kalian. Untuk cara ini, Git harus sudah terpasang di laptop.

```ini
lib_deps =
  https://github.com/hendrieepis/RelayAman.git#v1.1.0
```

Tidak ada yang perlu diunduh sendiri, termasuk file zip dan tar.gz di halaman rilis. Waktu kompilasi, PlatformIO mengambilnya dari alamat itu. Tulisan `#v1.1.0` adalah nomor versinya, jangan dihapus.

Belum memasang Git? Pakai alamat zip-nya:

```ini
lib_deps =
  https://github.com/hendrieepis/RelayAman/archive/refs/tags/v1.1.0.zip
```

Pilih salah satu saja, jangan dua-duanya.

**2. Pakai di `src/main.cpp`:**

```cpp
#include <Arduino.h>
#include <RelayAman.h>

RelayAman pompa(19);  // ganti dengan pin relay kalian

void setup() {
  pompa.mulai();
  pompa.batas(600);   // paling lama 600 detik, atau 10 menit
  pompa.nyala();
}

void loop() {
  pompa.cek();        // wajib, tanpa ini batasnya tidak bekerja
}
```

**3. Kompilasi** dengan `pio run`. Di hasilnya harus muncul:

```
RelayAman @ 1.1.0
```

Pin 19 cuma contoh. Di ESP32-C3 dan S3, pin 19 dipakai USB. Cara memilih pin ada di [satu-kode-banyak-esp32](https://github.com/hendrieepis/satu-kode-banyak-esp32#langkah-2-cocokkan-nomor-pin).

## Daftar fungsi

| Fungsi | Gunanya |
|---|---|
| `RelayAman nama(pin)` | relay yang menyala waktu HIGH |
| `RelayAman nama(pin, LOW)` | relay yang menyala waktu LOW (aktif LOW) |
| `mulai()` | siapkan pinnya, relay mati. Panggil sekali di `setup()` |
| `nyala()` | nyalakan |
| `mati()` | matikan |
| `batas(detik)` | paling lama menyala. `0` berarti tanpa batas |
| `cek()` | panggil terus di `loop()`. Hasilnya `true` waktu relay baru saja dimatikan karena kelamaan |

Dua hal yang perlu diingat:

- **`cek()` cuma bekerja kalau `loop()` terus jalan.** Batas 10 detik dengan `delay(15000)` di `loop()`? Relay baru mati setelah 15 detik.
- **Memanggil `nyala()` berulang tidak memperpanjang waktunya.** Hitungannya dari pertama kali menyala.

## Mencoba contohnya langsung

```bash
git clone https://github.com/hendrieepis/RelayAman.git
cd RelayAman
pio run -e c6 -t upload
pio device monitor
```

Papannya ESP32 biasa? Ganti `c6` menjadi `esp32`. Relay menyala, lalu mati sendiri 10 detik kemudian:

```
pompa nyala, lalu sengaja tidak dimatikan
kelamaan, dimatikan
```

## Membuat library sendiri

Punya kode yang sudah pernah kalian salin ke dua proyek? Itu calon library. Baru dipakai di satu proyek? Biarkan saja dulu.

### Langkah 1: buat foldernya

```
NamaLibrary/
  src/NamaLibrary.h
  library.json
  README.md
```

- `src/` berisi kodenya. Contohnya [`src/RelayAman.h`](src/RelayAman.h).
- `library.json` berisi nama dan nomor versinya. Salin dari [`library.json`](library.json) di sini, lalu ganti nama, keterangan, dan alamatnya.

**Yang jangan masuk ke library:** nomor pin yang sudah pasti, nama Wi-Fi, dan password. Itu urusan proyek. Di sini pinnya dikirim lewat `RelayAman pompa(19)`.

### Langkah 2: coba dulu di laptop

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

### Langkah 3: kirim ke GitHub dan beri versi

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

#### Dari mana file zip dan tar.gz-nya?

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

### Langkah 4: pakai alamat GitHub-nya

Ganti baris `symlink` tadi. Jangan sampai lupa, karena folder itu cuma ada di laptop kalian:

```ini
lib_deps =
  https://github.com/NAMA-KALIAN/NamaLibrary.git#v1.0.0
```

### Langkah 5: ada bug atau tambahan?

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

## Kalau ada masalah

| Yang muncul | Sebabnya | Yang dilakukan |
|---|---|---|
| `RelayAman.h: No such file or directory` | `lib_deps` belum ditulis, atau ditulis di bagian yang salah | taruh di bawah `[env:...]` yang dipakai, atau di `[env]` |
| `has no member named 'batas'` | versinya masih 1.0.0 | ganti menjadi `#v1.1.0` |
| Di laptop sendiri jalan, di laptop teman gagal | nomor versinya tidak ditulis, atau masih memakai `symlink` | tulis alamat GitHub lengkap dengan nomornya |
| Relay tidak mati sendiri | `cek()` belum dipanggil di `loop()`, atau `loop()` tertahan `delay` | panggil `cek()` terus, kurangi `delay` |
| Relay menyala waktu harusnya mati | relay kalian aktif LOW | tulis `RelayAman pompa(19, LOW)` |
| Git tidak ditemukan | Git belum terpasang | pasang dari [git-scm.com](https://git-scm.com/downloads), atau pakai alamat zip di [Cara memakai](#cara-memakai) |

## Riwayat versi

| Versi | Isinya |
|---|---|
| 1.1.0 | tambah `batas()` dan `cek()` |
| 1.0.0 | `mulai()`, `nyala()`, dan `mati()` |

## Rujukan

- [`lib_deps` di PlatformIO](https://docs.platformio.org/en/latest/projectconf/sections/env/options/library/lib_deps.html)
- [Isi `library.json`](https://docs.platformio.org/en/latest/manifests/library-json/index.html)
- [Aturan nomor versi (SemVer), bahasa Indonesia](https://semver.org/lang/id/)

Lisensi: [MIT](LICENSE). Boleh dipakai, diubah, dan dibagikan.

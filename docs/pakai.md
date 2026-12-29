# Memakai RelayAman

## Yang disiapkan

| Barang | Keterangan |
|---|---|
| Papan ESP32 dengan relay | atau modul relay terpisah. Untuk latihan, LED dengan resistor 220 ohm juga bisa |
| VS Code dan ekstensi PlatformIO | library-nya diambil otomatis waktu kompilasi |
| Git | belum ada? Ada cara tanpa Git di bawah |
| Pompa atau lampu | **belum perlu.** Dengarkan dulu bunyi klik relay-nya |

## Cara memakai

**1. Tambahkan alamatnya** di `platformio.ini` proyek kalian. Untuk cara ini, Git harus sudah terpasang di laptop.

```ini
lib_deps =
  https://github.com/hendrieepis/RelayAman.git#v1.1.0
```

Tidak ada yang perlu diunduh sendiri, termasuk file zip dan tar.gz di halaman rilis. Waktu kompilasi, PlatformIO mengambilnya dari alamat itu. Tulisan `#v1.1.0` adalah nomor versinya, jangan dihapus.

**Kenapa versinya ditulis?** Tanpa nomor, yang diambil adalah isi terbaru. Bulan depan isinya bisa berubah, lalu proyek yang tadinya jalan mendadak gagal, padahal tidak kalian sentuh.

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

Pin 19 cuma contoh. Di ESP32-C3 dan S3, pin 19 dipakai USB. Cara memilih pin ada di [satu-kode-banyak-esp32](https://hendrieepis.github.io/satu-kode-banyak-esp32/langkah/#langkah-2-cocokkan-nomor-pin).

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

**Kenapa `cek()` harus dipanggil terus?** Library ini tidak memakai `delay`, supaya program kalian tetap bisa mengerjakan hal lain. Gantinya, dia perlu diberi kesempatan melihat jam.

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

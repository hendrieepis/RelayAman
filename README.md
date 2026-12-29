# RelayAman

![RelayAman](docs/gambar/relay-aman.png)

Library kecil untuk menyalakan relay di ESP32, yang bisa **mati sendiri kalau kelamaan menyala**. Bisa langsung dipakai, bisa juga jadi contoh untuk membuat library sendiri.

**Tutorial lengkap: https://hendrieepis.github.io/RelayAman/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

Di `platformio.ini`:

```ini
lib_deps =
  https://github.com/hendrieepis/RelayAman.git#v1.1.0
```

Di `src/main.cpp`:

```cpp
#include <RelayAman.h>

RelayAman pompa(19);  // ganti dengan pin relay kalian

void setup() {
  pompa.mulai();
  pompa.batas(600);   // paling lama 600 detik
  pompa.nyala();
}

void loop() {
  pompa.cek();        // wajib, tanpa ini batasnya tidak bekerja
}
```

Sudah dicoba di papan relay ESP32-C6. ESP32 biasa baru sampai kompilasi.

> **Untuk pompa sungguhan, jangan mengandalkan library ini saja.** Pasang juga pengaman lain, misalnya pelampung.

Mau membuat library sendiri? [Ikuti caranya di sini](https://hendrieepis.github.io/RelayAman/membuat/).

Video: episode 16 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE). Lisensi: [MIT](LICENSE).

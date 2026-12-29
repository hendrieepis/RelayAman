# RelayAman: sudah dibetulkan, kok banjir lagi?

![Pompa menyala terus sampai banjir, lalu ada kotak library RelayAman](gambar/relay-aman.png)

Pompa tanaman lupa mati. Semalaman. Paginya, teras jadi kolam.

Kodenya dibetulkan: pompa mati sendiri kalau kelamaan. Beres. Seminggu kemudian, **banjir lagi**.

Lho, kan sudah dibetulkan? Sudah. Tapi yang ini pompa yang lain, dan kodenya hasil salinan yang lama.

## Kenapa ini menarik?

- **Dibetulkan di satu tempat.** Proyek lain tinggal menaikkan nomor versinya.
- **Relay mati sendiri kalau kelamaan menyala.** Cocok untuk pompa, kipas, atau lampu.
- **Memasangnya cukup menulis alamatnya** di `platformio.ini`.
- **Sekalian contoh membuat library sendiri.** Isinya cuma satu file kode dan satu file keterangan.

## Masalahnya: salinan kode tidak ikut dibetulkan

Menyalin kode itu cepat. Tapi begitu disalin, dia hidup sendiri-sendiri. Yang satu dibetulkan, yang lain tetap salah. Dan biasanya kita sudah lupa, dulu disalin ke mana saja.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Salin-tempel kodenya | paling cepat | tiap salinan harus dibetulkan sendiri |
| Folder bersama di laptop | dibetulkan sekali | semua proyek ikut berubah, dan di laptop teman tidak ada |
| Library yang sudah ada | tinggal pakai | belum tentu pas dengan kebutuhan kalian. **Tapi cari dulu di sini** |
| Library sendiri dengan nomor versi | dibetulkan sekali, dan proyek lama tidak berubah diam-diam | harus rajin memberi nomor |

Kodenya baru dipakai di satu proyek? **Biarkan saja dulu.** Begitu mau disalin ke proyek kedua, nah, itu waktunya jadi library.

## Idenya: satu library, tiap proyek memilih versinya

![Tiap proyek memilih versinya sendiri](gambar/versi.svg)

Di dalam alatnya, cara kerjanya begini:

![Blok diagram cara kerjanya](gambar/alur.svg)

## Sudah dicoba di mana?

| Papan | Sudah dicoba? |
|---|---|
| Papan relay ESP32-C6, pin 19 | sudah, di alat sungguhan |
| ESP32 biasa (DevKit) | baru kompilasi |
| Tipe lain | belum |

> **Untuk pompa sungguhan, jangan mengandalkan library ini saja.** Program bisa macet dan relay bisa lengket. Pasang juga pengaman lain, misalnya pelampung.

[Mulai: Mulai dari mana?](mulai.md){ .tombol }

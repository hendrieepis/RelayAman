# Tantangan: tambahkan `sisa()`

Pompanya menyala, tapi tinggal berapa detik lagi? Library ini belum bisa menjawab. Kalian yang menambahkan.

1. **Mudah:** clone repo ini, lalu ubah batasnya dari 10 menjadi 5 detik di `examples/BatasWaktu`. Dengarkan bedanya.
2. **Sedang:** tambahkan fungsi `sisa()` di `src/RelayAman.h`, yang menjawab sisa waktunya dalam detik. Coba sendiri dulu.
3. **Pertanyaan bonus:** setelah ditambah, nomor versinya jadi berapa? `1.1.1`, `1.2.0`, atau `2.0.0`?

<details markdown="1">
<summary>Lihat jawabannya</summary>

Taruh di atas baris `private:`:

```cpp
  // Sisa waktu menyala, dalam detik. 0 kalau mati atau tanpa batas.
  unsigned long sisa() {
    unsigned long lama = millis() - sejak_;
    if (!menyala_ || lama >= batas_) return 0;
    return (batas_ - lama) / 1000;
  }
```

Nomornya `1.2.0`, karena ada tambahan dan proyek lama tidak perlu diubah.

</details>

Punya ide fungsi lain? Tulis di [Issues](https://github.com/hendrieepis/RelayAman/issues).

# Kalau ada masalah

| Yang muncul | Sebabnya | Yang dilakukan |
|---|---|---|
| `RelayAman.h: No such file or directory` | `lib_deps` belum ditulis, atau ditulis di bagian yang salah | taruh di bawah `[env:...]` yang dipakai, atau di `[env]` |
| `has no member named 'batas'` | versinya masih 1.0.0 | ganti menjadi `#v1.1.0` |
| Di laptop sendiri jalan, di laptop teman gagal | nomor versinya tidak ditulis, atau masih memakai `symlink` | tulis alamat GitHub lengkap dengan nomornya |
| Relay tidak mati sendiri | `cek()` belum dipanggil di `loop()`, atau `loop()` tertahan `delay` | panggil `cek()` terus, kurangi `delay` |
| Relay menyala waktu harusnya mati | relay kalian aktif LOW | tulis `RelayAman pompa(19, LOW)` |
| Git tidak ditemukan | Git belum terpasang | pasang dari [git-scm.com](https://git-scm.com/downloads), atau pakai alamat zip di [Cara memakai](pakai.md#cara-memakai) |

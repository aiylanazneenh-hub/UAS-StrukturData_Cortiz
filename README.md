# FastTrack Logistics — UAS Struktur Data (Versi A)

## Identitas Kelompok

**Nama Kelompok:** Cortiz

| No | Nama Anggota | NIM | Peran |
|----|--------------|-----|-------|
| 1 | Aini Raisyah Ridho Harahap | 251401067 | Ketua & Integrasi (Sorting) |
| 2 | Aiyla Nazneen Ramadhan Hutapea | 251401070 | Hash Table & Searching |
| 3 | Nadia Aulia Putri Nasution | 251401094 | Manifest & Transaksi |
| 4 | Raina Zhafira | 251401103 | BFS, DFS & Dijkstra |
| 5 | Houra Farrin Pulungan | 251401125 | MST (Kruskal) |

## Video Presentasi

[link youtube]

## Deskripsi Program

**FastTrack Logistics** adalah aplikasi berbasis terminal (C++) untuk perusahaan ekspedisi.
Aplikasi membantu admin gudang mengelola daftar paket, melacak pengiriman, merencanakan
rute kurir, dan merancang jaringan distribusi antarkota. Data awal berisi 20 paket
(ID 101–120) dan jaringan 10 titik cabang (titik 0 = Gudang Pusat).

### Fitur

| No | Fitur | Materi | Keterangan |
|----|-------|--------|------------|
| 1 | Urutkan daftar paket | Sorting | Berdasarkan kategori dan biaya (termurah→termahal / sebaliknya) |
| 2 | Cari paket by ID | Hash Table | Pencarian cepat berdasarkan ID paket, collision ditangani |
| 3 | Cari paket by nama / rentang biaya | Linear & Binary Search | Linear Search untuk nama barang, Binary Search untuk rentang biaya |
| 4 | Manifest kurir & riwayat transaksi | Array & Hash Table | Tambah/hapus paket, proses pengiriman, lihat riwayat by ID Transaksi |
| 5 | Penelusuran jaringan cabang | BFS & DFS | Urutan kunjungan dari Gudang Pusat (titik 0) |
| 6 | Rute terpendek & ongkos kirim | Dijkstra | Tarif Rp 4.000/km dari titik 0 ke kota tujuan |
| 7 | Jalur distribusi utama | Minimum Spanning Tree | Kruskal (DSU), menampilkan total jarak dan biaya operasional |

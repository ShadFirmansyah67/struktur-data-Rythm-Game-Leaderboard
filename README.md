# Rhythm Game Leaderboard (Multi Linked List)
 
Tugas Besar Struktur Data, S1 Teknologi Informasi, Telkom University.
 
Program C++ untuk mengelola papan peringkat (leaderboard) game ritme ala osu!, memakai struktur data **Multi Linked List model List to List**. Setiap lagu punya daftar catatan permainannya sendiri, dan daftar itu selalu terurut dari skor tertinggi.
 
## Anggota Kelompok
 
- Rashaad Dzar Ghallabee Firmansyah (103032530006)
- Martin Odalis (103032500188)
 
## Studi Kasus
 
- **Parent (Lagu):** judul, artis, tingkat kesulitan (1-10)
- **Child (Catatan Permainan):** username, skor, combo, akurasi (0-100), grade
 
Satu lagu bisa punya banyak catatan permainan (atau belum punya sama sekali), sedangkan satu catatan hanya milik satu lagu.
 
Aturan data:
- Judul lagu unik.
- Username unik di dalam satu lagu.
- Catatan di setiap lagu terurut dari skor tertinggi.
- Grade dihitung otomatis dari akurasi: SS (100%), S (95% ke atas), A (90% ke atas), B (80% ke atas), C (70% ke atas), D (di bawahnya).
 
 
## Fitur
 
**Parent (lagu)**
- `createParent`, `insertParent`, `findParent`, `deleteParent` (ikut menghapus seluruh catatannya), `printParent`
 
**Child (catatan permainan)**
- `createChild`, `insertChild` (penyisipan terurut berdasarkan skor), `findChild`, `deleteChild`, `printChild`
 
**Seluruh data**
- `printAll` menampilkan setiap lagu beserta leaderboard-nya
 
**Fitur tambahan**
- Akurasi dan grade otomatis
- Cari pemain di semua lagu (peringkat, skor, akurasi, combo, dan grade per lagu, tidak peka huruf besar/kecil)
- Jumlah catatan per lagu (`countChild`)
- Data contoh terisi otomatis saat program dijalankan
- Validasi input angka dan akurasi

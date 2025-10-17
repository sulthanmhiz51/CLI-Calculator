# UAS Struktur Data 2025
<p align="center">
  <h2 align="center">
    Aplikasi Kalkulator Sederhana Menggunakan Shunting Yard Algorithm
  </h2>
</p>

<!-- Daftar Isi -->
<details open="open">
  <summary><h2 style="display: inline-block">Daftar Isi</h2></summary>
  <ol>
    <li><a href="#anggota-tim">Anggota Tim</a></li>
    <li><a href="#latar-belakang">Latar Belakang</a></li>
    <li><a href="#tujuan-dan-manfaat">Tujuan dan Manfaat</a></li>
    <li><a href="#penjelasan-aplikasi">Penjelasan Aplikasi</a></li>
    <li><a href="#gambar-rancangan-antarmuka">Gambar Rancangan Antarmuka</a></li>
    <li><a href="#rencana-pengerjaan-proyek">Rencana Pengerjaan Proyek</a></li>
    <li><a href="#lisensi">Lisensi</a></li>
  </ol>
</details>

<!-- Anggota Tim -->
## Anggota Tim
|      NPM      |             Nama Lengkap             |
| ------------- |--------------------------------------|
| 140810240033  |         Muhammad Farras Atha         |
| 140810240051  |         Bagas Abrar Abhirama         |
| 140810240035  | Sulthan Muhammad Hizbullah Saripudin |

<!-- Latar Belakang -->
## Latar Belakang
Perhitungan ekspresi matematika dalam bentuk infix (seperti 1 + 6 * 3) sulit dilakukan langsung oleh komputer karena harus mempertimbangkan urutan prioritas operator dalam operasi matematika termasuk penggunaan tanda kurung. Jika dihitung tanpa aturan tersebut, hasil bisa saja salah. Oleh karena itu, dibutuhkan algoritma yang dapat mengubah ekspresi infix menjadi bentuk yang lebih mudah diproses, yaitu postfix. Algoritma Shunting Yard dapat menyelesaikan masalah ini dengan efisien menggunakan struktur data seperti stack dan queue.

<!-- Tujuan dan Manfaat -->
## Tujuan dan Manfaat
- Tujuan -
-> Mengembangkan aplikasi kalkulator yang dapat membaca dan menghitung ekspresi matematika infix dengan benar.

- Manfaat -
-> Memudahkan pengguna dalam menghitung ekspresi matematika yang kompleks dan panjang secara otomatis.
-> Mengurangi risiko kesalahan perhitungan manual akibat urutan operasi yang salah.
-> Dapat digunakan sebagai alat bantu pembelajaran untuk memahami cara kerja evaluasi ekspresi.

<!-- Penjelasan Aplikasi -->
## Penjelasan Aplikasi
Aplikasi ini adalah kalkulator berbasis CLI (Command Line Interface) yang dirancang untuk menghitung ekspresi matematika dalam bentuk infix, dengan hasil yang akurat. Karena komputer tidak dapat langsung menghitung ekspresi infix tanpa memperhatikan aturan prioritas operator dan tanda kurung, aplikasi ini menggunakan algoritma Shunting Yard untuk mengubah ekspresi infix menjadi postfix, yang lebih mudah dihitung dalam program.

Setelah ekspresi dikonversi ke postfix, aplikasi menghitung dan menampilkan hasilnya dengan memanfaatkan stack dan queue. Lalu aplikasi ini juga menyimpan riwayat perhitungan ke dalam linked list, sehingga pengguna dapat melihat hasil-hasil sebelumnya.

<!-- Gambar Rancangan Antarmuka -->
# Gambar Rancangan Antarmuka
Buat rancangan antarmuka selengkap mungkin sesuai fungsi aplikasi. Rancangan antarmuka diupayakan menggambarkan produk akhir. Tools yang digunakan dibebaskan.

```
==============================
      Simple CLI Calculator
==============================

1. New Expression
2. View Result History
3. Exit

Enter your choice: _
```

User memilih 1
```
Enter expression: 3 + 4 * 2
Result: 11

Do you want to continue with this result? (Y/N): Y
Enter next operation: * 3
Result: 33

Do you want to continue with this result? (Y/N): N

Press Enter to return to menu...
```
User memilih 2
```
==== Result History ====

[1] 3 + 4 * 2 = 11
[2] * 3 = 33

Navigate: (P)revious | (N)ext | (B)ack to Menu
```
User memilih 3
```
Goodbye! 👋
```

<!-- Rencana Pengerjaan Proyek -->
# Rancangan Pengerjaan Proyek
Sulthan
Membuat algoritma & program Shunting Yard (stack dan queue)

Bagas
Mengembangkan algoritma untuk mengevaluasi ekspresi postfix.
Menangani kasus pembagian nol dan kesalahan input.
Menampilkan hasil akhir ke pengguna.

Atha – Linked List dan Antarmuka CLI
Membuat struktur linked list untuk menyimpan dan menampilkan riwayat perhitungan.
Mendesain dan mengatur alur menu CLI (input/output pengguna).

<!-- Lisensi -->
## Lisensi

MIT License 2024

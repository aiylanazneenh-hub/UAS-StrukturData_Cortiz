#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};

void cetakAngka(int n) {
    if (n < 1000) {
        cout << n;
    } else {
        cetakAngka(n / 1000);
        cout << ".";
        int sisa = n % 1000;
        if (sisa < 100) cout << "0";
        if (sisa < 10) cout << "0";
        cout << sisa;
    }
}

// nyetak jadi ada "Rp. " nya
void cetakRupiah(int n) {
    cout << "Rp ";
    cetakAngka(n);
}

// nyetak teks trs nnambah spasi sampai selebar "lebar"
void cetakKolom(string teks, int lebar) {
    cout << teks;
    for (int i = teks.length(); i < lebar; i++) {
        cout << " ";
    }
}

// 20 data paket sesuai tabel di soal
vector<Paket> inisialisasiData() {
    vector<Paket> data = {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000},
        {103, "Keyboard Mechanical", "Elektronik", 25000},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
        {105, "Printer Inkjet", "Elektronik", 75000},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
        {107, "Ijazah & Transkrip", "Dokumen", 18000},
        {108, "Sertifikat Tanah", "Dokumen", 22000},
        {109, "Buku Katalog Produk", "Dokumen", 12000},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
        {111, "Jaket Denim Tebal", "Pakaian", 28000},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
        {114, "Tas Ransel Gunung", "Pakaian", 40000},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
        {117, "Kue Kering Lebaran", "Makanan", 30000},
        {118, "Madu Hutan Murni", "Makanan", 26000},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000}
    };
    return data;
}

// nampilin daftar paket dalam bentuk tabel
void tampilkanPaket(const vector<Paket>& data) {
    cetakKolom("ID", 6);
    cetakKolom("Nama Barang", 30);
    cetakKolom("Kategori", 14);
    cout << "Biaya Dasar" << endl;
    cout << "------------------------------------------------------------------" << endl;

    int n = data.size();
    for (int i = 0; i < n; i++) {
        cout << data[i].id << "   ";   // ID 3 digit + 3 spasi = lebar 6
        cetakKolom(data[i].nama, 30);
        cetakKolom(data[i].kategori, 14);
        cetakRupiah(data[i].biaya);
        cout << endl;
    }

    cout << "------------------------------------------------------------------" << endl;
    cout << "Total: " << n << " paket" << endl;
}
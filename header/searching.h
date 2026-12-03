#include <iostream>
#include <string>
#include <vector>
using namespace std;

// fitur 3 searching
// ubah semua huruf jadi kecil biar pencarian tidak peduli besar/kecil
string hurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// linear search nama barang
// cek satu per satu dari awal sampai akhir, kalau nama mengandung kata yg dicari -> ambil
vector<Paket> linearSearchNama(const vector<Paket>& data, string kata) {
    vector<Paket> hasil;
    kata = hurufKecil(kata);
    for (int i = 0; i < (int)data.size(); i++) {
        if (hurufKecil(data[i].nama).find(kata) != string::npos) {
            hasil.push_back(data[i]);
        }
    }
    return hasil;
}

// binary search cari index pertama yg biayanya >= x
// (data harus sudah urut berdasarkan biaya naik)
int batasBawah(const vector<Paket>& data, int x) {
    int low = 0, high = data.size();
    while (low < high) {
        int mid = (low + high) / 2;
        if (data[mid].biaya < x) low = mid + 1;
        else high = mid;
    }
    return low;
}

// cari semua paket dengan biaya antara minBiaya s/d maxBiaya
vector<Paket> binarySearchBiaya(const vector<Paket>& dataUrut, int minBiaya, int maxBiaya) {
    vector<Paket> hasil;
    int i = batasBawah(dataUrut, minBiaya);   // binary search titik awal
    while (i < (int)dataUrut.size() && dataUrut[i].biaya <= maxBiaya) {
        hasil.push_back(dataUrut[i]);
        i++;
    }
    return hasil;
}

void menuSearching(const vector<Paket>& data) {
    char pilih;
    do {
        cout << "\n--- CARI PAKET BERDASARKAN NAMA / BIAYA ---\n";
        cout << "1. Cari by nama barang (Linear Search)\n";
        cout << "2. Cari by rentang biaya (Binary Search)\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : " << endl;
        cin >> pilih;

        cout << endl;
        switch (pilih) {
            case '1': {
                string kata;
                cout << "Masukkan nama barang : ";
                cin.ignore();
                getline(cin, kata);
                vector<Paket> hasil = linearSearchNama(data, kata);
                if (hasil.empty()) cout << "Paket tidak ditemukan.\n";
                else tampilkanPaket(hasil);
                break;
            }
            case '2': {
                int minB, maxB;
                cout << "Biaya minimum (Rp) : ";
                cin >> minB;
                cout << "Biaya maksimum (Rp) : ";
                cin >> maxB;
                // binary search butuh data urut -> pakai fungsi sorting dari Orang 1
                vector<Paket> dataUrut = urutBerdasarkanBiaya(data, true);
                vector<Paket> hasil = binarySearchBiaya(dataUrut, minB, maxB);
                if (hasil.empty()) cout << "Tidak ada paket di rentang biaya tersebut.\n";
                else tampilkanPaket(hasil);
                break;
            }
            case '0':
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');
}
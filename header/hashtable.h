#include <iostream>
#include <vector>
using namespace std;

// fitur 2 hash tabel id paket
// fungsi hash = id % 10 (hasilnya nomor slot 0-9)
// collision = chaining (1 slot bisa berisi banyak paket)
vector<Paket> tabelHash[10];

int fungsiHash(int id) {
    return id % 10;
}

// masukin 1 paket ke slotnya
void insertHash(Paket p) {
    tabelHash[fungsiHash(p.id)].push_back(p);
}

// masukin semua data paket ke hash table (dipanggil 1x di main)
void buatHashTable(const vector<Paket>& data) {
    for (int i = 0; i < data.size(); i++) {
        insertHash(data[i]);
    }
}

// cari paket: langsung ke slotnya, lalu cek isinya satu per satu
void cariHash(int id) {
    int slot = fungsiHash(id);
    for (int i = 0; i < tabelHash[slot].size(); i++) {
        if (tabelHash[slot][i].id == id) {
            vector<Paket> hasil = {tabelHash[slot][i]};
            tampilkanPaket(hasil);
            return;
        }
    }
    cout << "Paket dengan ID " << id << " tidak ditemukan.\n";
}

// nampilin isi hash table (biar kelihatan collision-nya)
void tampilkanHashTable() {
    for (int i = 0; i < 10; i++) {
        cout << "[" << i << "] ";
        for (int j = 0; j < tabelHash[i].size(); j++) {
            cout << tabelHash[i][j].id << " ";
        }
        cout << endl;
    }
}

void menuHashSearch() {
    char pilih;
    do {
        cout << "\n--- CARI PAKET BERDASARKAN ID (HASH) ---\n";
        cout << "1. Cari paket by ID\n";
        cout << "2. Lihat isi Hash Table\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : " << endl;
        cin >> pilih;

        if (pilih == '1') {
            int id;
            cout << "Masukkan ID Paket : ";
            cin >> id;
            cariHash(id);
        } else if (pilih == '2') {
            tampilkanHashTable();
        }
    } while (pilih != '0');
}
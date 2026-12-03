#ifndef MANIFEST_H
#define MANIFEST_H

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// ======================= MANIFEST KURIR (ARRAY) =======================

const int MAX_MANIFEST = 20;

struct Manifest {
    Paket data[MAX_MANIFEST];
    int jumlah = 0;
};

// Cari index paket di manifest berdasarkan ID, -1 kalau tidak ada
int cariIndexManifest(const Manifest &m, int idPaket) {
    for (int i = 0; i < m.jumlah; i++) {
        if (m.data[i].id == idPaket) return i;
    }
    return -1;
}

bool tambahPaket(Manifest &m, const Paket &p) {
    if (m.jumlah >= MAX_MANIFEST) {
        cout << "Manifest penuh (maks " << MAX_MANIFEST << " paket)." << endl;
        return false;
    }
    if (cariIndexManifest(m, p.id) != -1) {
        cout << "Paket " << p.id << " sudah ada di manifest." << endl;
        return false;
    }
    m.data[m.jumlah++] = p;
    cout << "Paket " << p.id << " (" << p.nama << ") berhasil ditambahkan ke manifest." << endl;
    return true;
}

bool hapusPaket(Manifest &m, int idPaket) {
    int idx = cariIndexManifest(m, idPaket);
    if (idx == -1) {
        cout << "Paket " << idPaket << " tidak ditemukan di manifest." << endl;
        return false;
    }
    // geser elemen setelahnya ke kiri
    for (int i = idx; i < m.jumlah - 1; i++) {
        m.data[i] = m.data[i + 1];
    }
    m.jumlah--;
    cout << "Paket " << idPaket << " berhasil dihapus dari manifest." << endl;
    return true;
}

void tampilManifest(const Manifest &m) {
    if (m.jumlah == 0) {
        cout << "Manifest kosong." << endl;
        return;
    }
    cetakKolom("ID", 6);
    cetakKolom("Nama Barang", 30);
    cetakKolom("Kategori", 14);
    cout << "Biaya Dasar" << endl;
    cout << "------------------------------------------------------------------" << endl;
    for (int i = 0; i < m.jumlah; i++) {
        cout << m.data[i].id << "   ";
        cetakKolom(m.data[i].nama, 30);
        cetakKolom(m.data[i].kategori, 14);
        cetakRupiah(m.data[i].biaya);
        cout << endl;
    }
    cout << "------------------------------------------------------------------" << endl;
    cout << "Total di manifest: " << m.jumlah << " paket" << endl;
}

// ======================= TRANSAKSI & HASH TABLE =======================

struct Transaksi {
    string idTransaksi;
    Paket paket;
    string waktu;
};

// Node untuk separate chaining (collision handling)
struct NodeTransaksi {
    Transaksi data;
    NodeTransaksi *next;
};

const int TRX_TABLE_SIZE = 11;

struct TransaksiHashTable {
    NodeTransaksi *table[TRX_TABLE_SIZE];
    int jumlah;
    int counterID;   // untuk generate ID transaksi

    TransaksiHashTable() {
        for (int i = 0; i < TRX_TABLE_SIZE; i++) table[i] = nullptr;
        jumlah = 0;
        counterID = 0;
    }

    ~TransaksiHashTable() {
        for (int i = 0; i < TRX_TABLE_SIZE; i++) {
            NodeTransaksi *cur = table[i];
            while (cur) {
                NodeTransaksi *tmp = cur;
                cur = cur->next;
                delete tmp;
            }
        }
    }
};

// Fungsi hash: polynomial rolling (basis 31) mod ukuran tabel
int hashTransaksi(const string &key) {
    unsigned long hash = 0;
    for (size_t i = 0; i < key.length(); i++) {
        hash = hash * 31 + (unsigned char)key[i];
    }
    return (int)(hash % TRX_TABLE_SIZE);
}

// Generate ID unik: TRX001, TRX002, ...
string generateIDTransaksi(TransaksiHashTable &ht) {
    ht.counterID++;
    string angka = to_string(ht.counterID);
    while (angka.length() < 3) angka = "0" + angka;
    return "TRX" + angka;
}

string waktuSekarang() {
    time_t now = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", localtime(&now));
    return string(buf);
}

// Insert ke hash table (chaining: sisip di depan)
void insertTransaksi(TransaksiHashTable &ht, const Transaksi &t) {
    int idx = hashTransaksi(t.idTransaksi);
    NodeTransaksi *baru = new NodeTransaksi{t, ht.table[idx]};
    ht.table[idx] = baru;
    ht.jumlah++;
}

// Search berdasarkan ID transaksi, nullptr kalau tidak ketemu
Transaksi *cariTransaksi(TransaksiHashTable &ht, const string &id) {
    int idx = hashTransaksi(id);
    NodeTransaksi *cur = ht.table[idx];
    while (cur) {
        if (cur->data.idTransaksi == id) return &cur->data;
        cur = cur->next;
    }
    return nullptr;
}

// ======================= PROSES PENGIRIMAN =======================

// Ambil paket dari manifest -> buat transaksi -> simpan ke hash table
bool prosesPengiriman(Manifest &m, TransaksiHashTable &ht, int idPaket) {
    int idx = cariIndexManifest(m, idPaket);
    if (idx == -1) {
        cout << "Paket " << idPaket << " tidak ada di manifest." << endl;
        return false;
    }

    Transaksi t;
    t.idTransaksi = generateIDTransaksi(ht);
    t.paket = m.data[idx];
    t.waktu = waktuSekarang();

    insertTransaksi(ht, t);

    // keluarkan paket dari manifest (sudah dikirim)
    for (int i = idx; i < m.jumlah - 1; i++) m.data[i] = m.data[i + 1];
    m.jumlah--;

    cout << "Paket " << idPaket << " (" << t.paket.nama << ") berhasil dikirim." << endl;
    cout << "ID Transaksi: " << t.idTransaksi << endl;
    return true;
}

// ======================= LIHAT DETAIL TRANSAKSI =======================

void tampilDetailTransaksi(const Transaksi &t) {
    cout << "=== Detail Transaksi ===" << endl;
    cout << "ID Transaksi : " << t.idTransaksi << endl;
    cout << "Waktu        : " << t.waktu << endl;
    cout << "ID Paket     : " << t.paket.id << endl;
    cout << "Nama Barang  : " << t.paket.nama << endl;
    cout << "Kategori     : " << t.paket.kategori << endl;
    cout << "Biaya        : ";
    cetakRupiah(t.paket.biaya);
    cout << endl;
}

void lihatDetailTransaksi(TransaksiHashTable &ht, const string &idTransaksi) {
    Transaksi *t = cariTransaksi(ht, idTransaksi);
    if (!t) {
        cout << "Transaksi " << idTransaksi << " tidak ditemukan." << endl;
        return;
    }
    tampilDetailTransaksi(*t);
}

// Opsional: tampilkan semua transaksi
void tampilSemuaTransaksi(TransaksiHashTable &ht) {
    if (ht.jumlah == 0) {
        cout << "Belum ada transaksi." << endl;
        return;
    }
    for (int i = 0; i < TRX_TABLE_SIZE; i++) {
        for (NodeTransaksi *cur = ht.table[i]; cur; cur = cur->next) {
            cout << cur->data.idTransaksi << " -> paket "
                 << cur->data.paket.id << " (" << cur->data.waktu << ")" << endl;
        }
    }
}

// ======================= MENU =======================

// Cari paket di data utama berdasarkan ID, nullptr kalau tidak ada
const Paket *cariPaketDiData(const vector<Paket> &dataPaket, int id) {
    for (size_t i = 0; i < dataPaket.size(); i++) {
        if (dataPaket[i].id == id) return &dataPaket[i];
    }
    return nullptr;
}

// Baca angka dengan aman (kalau input bukan angka, kembalikan false)
bool bacaAngka(int &hasil) {
    if (cin >> hasil) return true;
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Input harus berupa angka." << endl;
    return false;
}

void menuManifest(const vector<Paket> &dataPaket) {
    // static supaya isi manifest & riwayat tetap ada tiap menu dibuka lagi
    static Manifest manifest;
    static TransaksiHashTable riwayat;

    char pilih;
    do {
        cout << "\n--- MANAJEMEN MUATAN & RIWAYAT TRANSAKSI ---\n";
        cout << "1. Tambah paket ke manifest\n";
        cout << "2. Hapus paket dari manifest\n";
        cout << "3. Lihat manifest kurir\n";
        cout << "4. Kirim paket (proses pengiriman)\n";
        cout << "5. Lihat detail transaksi (by ID Transaksi)\n";
        cout << "6. Lihat semua transaksi\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : " << endl;
        cin >> pilih;

        cout << endl;
        int id;
        string idTrx;
        switch (pilih) {
            case '1': {
                cout << "Masukkan ID paket (101-120): ";
                if (!bacaAngka(id)) break;
                const Paket *p = cariPaketDiData(dataPaket, id);
                if (!p) cout << "Paket dengan ID " << id << " tidak ada di data." << endl;
                else tambahPaket(manifest, *p);
                break;
            }
            case '2':
                cout << "Masukkan ID paket yang dihapus: ";
                if (bacaAngka(id)) hapusPaket(manifest, id);
                break;
            case '3':
                tampilManifest(manifest);
                break;
            case '4':
                cout << "Masukkan ID paket yang dikirim: ";
                if (bacaAngka(id)) prosesPengiriman(manifest, riwayat, id);
                break;
            case '5':
                cout << "Masukkan ID Transaksi (contoh: TRX001): ";
                cin >> idTrx;
                lihatDetailTransaksi(riwayat, idTrx);
                break;
            case '6':
                tampilSemuaTransaksi(riwayat);
                break;
            case '0':
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');
}

#endif
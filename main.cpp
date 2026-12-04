#include <iostream>
#include <string>
#include <vector>
#include "header/paket.h" //hrs paling atas krna data
#include "header/sorting.h"
#include "header/hashtable.h"
#include "header/searching.h"
#include "header/manifest.h"
#include "header/graph.h"
#include "header/traversal.h"
#include "header/shortest_path.h"
#include "header/mst.h"
using namespace std;

// Data paket utama (variabel global, dipakai semua modul)
vector<Paket> dataPaket;

void tungguEnter() {
    string dummy;
    cout << "\nTekan Enter untuk kembali...";
    getline(cin, dummy);
}

// SORTING = AIYLA
void menuSorting() {
    char pilih;
    do {
        cout << "\n--- URUTKAN DAFTAR PAKET ---\n";
        cout << "1. Urutkan berdasarkan kategori\n";
        cout << "2. Urutkan berdasarkan biaya (termurah -> termahal)\n";
        cout << "3. Urutkan berdasarkan biaya (termahal -> termurah)\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : "<<endl;
        cin >> pilih;

        cout << endl;
        switch (pilih) {
            case '1':
                tampilkanPaket(urutBerdasarkanKategori(dataPaket));
                break;
            case '2':
                tampilkanPaket(urutBerdasarkanBiaya(dataPaket, true));
                break;
            case '3':
                tampilkanPaket(urutBerdasarkanBiaya(dataPaket, false));
                break;
            case '0':
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');
}

// (ganti dengan fungsi yg kln kerjain), ini contoh aja
// void menuHashSearch()   
// void menuSearching()    
// void menuManifest()     
// void menuTraversal()    
// void menuShortestPath() 
// void menuMST()         

int main() {
    dataPaket = inisialisasiData();
    buatHashTable(dataPaket);
    buatGraf();
    
    char pilih;
    do {
        cout << "\n===== FASTTRACK LOGISTICS =====\n";
        cout << "1. Urutkan Daftar Paket\n";
        cout << "2. Cari Paket by ID (Hash)\n";
        cout << "3. Cari Paket by Nama / Rentang Biaya\n";
        cout << "4. Manajemen Muatan & Riwayat Transaksi\n";
        cout << "5. Simulasi Jaringan Cabang (BFS & DFS)\n";
        cout << "6. Rute Terpendek & Ongkos Kirim\n";
        cout << "7. Jalur Distribusi Utama (MST)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu : ";
        cin >> pilih;

        switch (pilih) {
            case '1' : menuSorting(); break;
            case '2' : menuHashSearch(); break;
            case '3' : menuSearching(dataPaket); break;
            case '4' : menuManifest(dataPaket); break;
            case '5' : menuTraversal(); break;
            case '6' : menuShortestPath(); break;
            case '7' : menuMST(); break;
            case '0' : cout << "Terima kasih!\n"; break;
            default : cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');

    return 0;
}
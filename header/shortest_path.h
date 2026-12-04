#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include <iostream>
using namespace std;

// ======================= FITUR DIJKSTRA =======================
const int TARIF_PER_KM = 4000;       // Rp 4.000 per km
const int TAK_HINGGA = 1000000000;

void dijkstra(int awal, int jarak[], int asal[]) {
    bool selesai[JUMLAH_TITIK];
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        jarak[i] = TAK_HINGGA;
        asal[i] = -1;
        selesai[i] = false;
    }
    jarak[awal] = 0;

    for (int k = 0; k < JUMLAH_TITIK; k++) {
        int u = -1;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            if (!selesai[i] && (u == -1 || jarak[i] < jarak[u])) u = i;
        }
        if (u == -1 || jarak[u] == TAK_HINGGA) break;
        selesai[u] = true;

        for (int i = 0; i < (int)graf[u].size(); i++) {
            int v = graf[u][i].tujuan;
            int w = graf[u][i].jarak;
            if (jarak[u] + w < jarak[v]) {
                jarak[v] = jarak[u] + w;
                asal[v] = u;
            }
        }
    }
}

void cetakRute(int asal[], int tujuan) {
    if (asal[tujuan] != -1) {
        cetakRute(asal, asal[tujuan]);
        cout << " -> ";
    }
    cout << tujuan;
}

void hitungRuteTerpendek(int tujuan) {
    int jarak[JUMLAH_TITIK], asal[JUMLAH_TITIK];
    dijkstra(0, jarak, asal);

    if (jarak[tujuan] == TAK_HINGGA) {
        cout << "Titik " << tujuan << " tidak terjangkau dari Gudang Pusat." << endl;
        return;
    }

    cout << "=== Rute Terpendek Gudang Pusat (0) -> Titik " << tujuan << " ===" << endl;
    cout << "Rute          : ";
    cetakRute(asal, tujuan);
    cout << endl;
    cout << "Jarak total   : " << jarak[tujuan] << " km" << endl;
    cout << "Tarif per km  : ";
    cetakRupiah(TARIF_PER_KM);
    cout << endl;
    cout << "Ongkos kirim  : " << jarak[tujuan] << " km x ";
    cetakRupiah(TARIF_PER_KM);
    cout << " = ";
    cetakRupiah(jarak[tujuan] * TARIF_PER_KM);
    cout << endl;
}

void tampilSemuaRute() {
    int jarak[JUMLAH_TITIK], asal[JUMLAH_TITIK];
    dijkstra(0, jarak, asal);

    cetakKolom("Tujuan", 8);
    cetakKolom("Jarak", 10);
    cetakKolom("Ongkos", 14);
    cout << "Rute" << endl;
    cout << "------------------------------------------------------------" << endl;
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        cout << i << "       ";
        cetakKolom(to_string(jarak[i]) + " km", 10);
        cetakRupiah(jarak[i] * TARIF_PER_KM);
        int lebar = 3 + to_string(jarak[i] * TARIF_PER_KM).length() + (to_string(jarak[i] * TARIF_PER_KM).length() - 1) / 3;
        for (int s = lebar; s < 14; s++) cout << " ";
        cetakRute(asal, i);
        cout << endl;
    }
    cout << "------------------------------------------------------------" << endl;
}

void menuShortestPath() {
    char pilih;
    do {
        cout << "\n RUTE TERPENDEK & ONGKOS KIRIM (DIJKSTRA) \n";
        cout << "1. Hitung rute & ongkos ke kota tujuan\n";
        cout << "2. Lihat rute & ongkos ke semua titik\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : " << endl;
        cin >> pilih;

        cout << endl;
        switch (pilih) {
            case '1': {
                int tujuan;
                cout << "Masukkan titik tujuan (0-" << JUMLAH_TITIK - 1 << ") : ";
                if (!bacaAngka(tujuan)) break;
                if (tujuan < 0 || tujuan >= JUMLAH_TITIK) {
                    cout << "Titik tidak valid." << endl;
                } else {
                    hitungRuteTerpendek(tujuan);
                }
                break;
            }
            case '2':
                tampilSemuaRute();
                break;
            case '0':
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');
}

#endif
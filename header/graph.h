#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
using namespace std;

// ======================= REPRESENTASI GRAF =======================
const int JUMLAH_TITIK = 10;

struct Edge {
    int tujuan;
    int jarak;
};

struct SisiGraf {
    int a;
    int b;
    int jarak;
};

vector<Edge> graf[JUMLAH_TITIK];
vector<SisiGraf> daftarSisi;

void tambahSisi(int a, int b, int jarak) {
    graf[a].push_back({b, jarak});
    graf[b].push_back({a, jarak});
    daftarSisi.push_back({a, b, jarak});
}

// isi graf sesuai gambar & teks di soal
void buatGraf() {
    tambahSisi(0, 1, 4);
    tambahSisi(0, 2, 6);
    tambahSisi(0, 3, 5);
    tambahSisi(1, 4, 7);
    tambahSisi(1, 5, 3);
    tambahSisi(2, 3, 2);
    tambahSisi(2, 6, 8);
    tambahSisi(3, 5, 6);
    tambahSisi(3, 6, 4);
    tambahSisi(4, 7, 5);
    tambahSisi(4, 8, 9);
    tambahSisi(5, 7, 4);
    tambahSisi(5, 9, 10);
    tambahSisi(6, 9, 3);
    tambahSisi(7, 8, 2);
    tambahSisi(8, 9, 6);
}

#endif
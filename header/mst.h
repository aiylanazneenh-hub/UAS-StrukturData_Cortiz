#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class DSU { // mencatat 2 hal: siapa parent tiap titik, dan seberapa tinggi rank-nya
    vector<int> parent, tinggi;
public:
    DSU(int n) { 
        parent.resize(n);
        tinggi.resize(n, 1);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int i) { // cari parent tertinggi dari titik i 
        return (parent[i] == i) ? i : (parent[i] = find(parent[i]));
    }

    void unite(int x, int y) { // gabungkan himpunan x dan y (union by rank)
        int s1 = find(x), s2 = find(y);
        if (s1 != s2) {
            if (tinggi[s1] < tinggi[s2])
                parent[s1] = s2;
            else if (tinggi[s1] > tinggi[s2])
                parent[s2] = s1;
            else {
                parent[s2] = s1;
                tinggi[s1]++;
            }
        }
    }
};

// pengurutan edge: dari jarak paling kecil (edge = {titik awal, titik tujuan, jarak})
bool comparator(const vector<int> &a, const vector<int> &b) {
    return a[2] < b[2];
}

int kruskalsMST() {
    vector<vector<int>> edges;
    for (int i = 0; i < (int)daftarSisi.size(); i++) {
        edges.push_back({daftarSisi[i].a, daftarSisi[i].b, daftarSisi[i].jarak});
    }

    // ini untuk mengurutkan semua edge berdasarkan jarak
    sort(edges.begin(), edges.end(), comparator);

    DSU dsu(JUMLAH_TITIK);
    int totalJarak = 0, jumlahEdge = 0;

    cout << "=== MST dengan Algoritma KRUSKAL ===" << endl;
    cout << "Jalur distribusi utama yang dipilih:" << endl;
    cetakKolom("No", 5);
    cetakKolom("Jalur", 10);
    cetakKolom("Jarak", 10);
    cout << "Biaya Operasional" << endl;
    cout << "--------------------------------------------------" << endl;

    // buat ngambil edge terkecil yang tidak membentuk siklus
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i][0], v = edges[i][1], w = edges[i][2];

        if (dsu.find(u) != dsu.find(v)) { 
            dsu.unite(u, v);
            totalJarak += w;
            jumlahEdge++;

            cetakKolom(to_string(jumlahEdge), 5);
            cetakKolom(to_string(u) + " - " + to_string(v), 10);
            cetakKolom(to_string(w) + " km", 10);
            cetakRupiah(w * TARIF_PER_KM);
            cout << endl;

            if (jumlahEdge == JUMLAH_TITIK - 1) break; 
        }
    }

    cout << "--------------------------------------------------" << endl;
    if (jumlahEdge != JUMLAH_TITIK - 1) {
        cout << "Graf tidak terhubung, MST tidak dapat dibentuk." << endl;
        return totalJarak;
    }
    cout << "Jumlah edge             : " << jumlahEdge << " (menghubungkan " << JUMLAH_TITIK << " titik)" << endl;
    cout << "Total jarak             : " << totalJarak << " km" << endl;
    cout << "Tarif per km            : ";
    cetakRupiah(TARIF_PER_KM);
    cout << endl;
    cout << "Total biaya operasional : " << totalJarak << " km x ";
    cetakRupiah(TARIF_PER_KM);
    cout << " = ";
    cetakRupiah(totalJarak * TARIF_PER_KM);
    cout << endl;
    return totalJarak;
}

void menuMST() {
    cout << "\n--- PERENCANAAN JALUR DISTRIBUSI UTAMA (MST) ---\n";
    kruskalsMST();
}


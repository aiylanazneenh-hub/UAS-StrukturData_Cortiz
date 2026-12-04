#ifndef TRAVERSAL_H
#define TRAVERSAL_H

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// ======================= BFS & DFS =======================
vector<Edge> tetanggaTerdekat(int u) {
    vector<Edge> t = graf[u];
    for (int i = 1; i < (int)t.size(); i++) {
        Edge key = t[i];
        int j = i - 1;
        while (j >= 0 && (t[j].jarak > key.jarak ||
              (t[j].jarak == key.jarak && t[j].tujuan > key.tujuan))) {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = key;
    }
    return t;
}

vector<Edge> tetanggaUrutNomor(int u) {
    vector<Edge> t = graf[u];
    for (int i = 1; i < (int)t.size(); i++) {
        Edge key = t[i];
        int j = i - 1;
        while (j >= 0 && t[j].tujuan > key.tujuan) {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = key;
    }
    return t;
}

// ---------- BFS (pakai queue) ----------
void bfs(int awal) {
    bool dikunjungi[JUMLAH_TITIK];
    int tahap[JUMLAH_TITIK];
    int urutan[JUMLAH_TITIK];
    int jumlah = 0;
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        dikunjungi[i] = false;
        tahap[i] = -1;
    }

    queue<int> antrian;
    dikunjungi[awal] = true;
    tahap[awal] = 0;
    antrian.push(awal);

    while (!antrian.empty()) {
        int u = antrian.front();
        antrian.pop();
        urutan[jumlah++] = u;

        vector<Edge> tetangga = tetanggaTerdekat(u);
        for (int i = 0; i < (int)tetangga.size(); i++) {
            int v = tetangga[i].tujuan;
            if (!dikunjungi[v]) {
                dikunjungi[v] = true;
                tahap[v] = tahap[u] + 1;
                antrian.push(v);
            }
        }
    }

    cout << "Urutan kunjungan BFS dari titik " << awal << " :\n";
    for (int i = 0; i < jumlah; i++) {
        cout << urutan[i];
        if (i < jumlah - 1) cout << " -> ";
    }
    cout << endl;

    cout << "\nRincian per tahap:\n";
    int maxTahap = tahap[urutan[jumlah - 1]];
    for (int t = 0; t <= maxTahap; t++) {
        cout << "Tahap " << t << " : ";
        for (int i = 0; i < jumlah; i++) {
            if (tahap[urutan[i]] == t) cout << urutan[i] << " ";
        }
        cout << endl;
    }
    cout << "\nTotal cabang terkunjungi: " << jumlah << " titik" << endl;
}

// ---------- DFS (rekursif)----------
void dfsRekursif(int u, int induk, bool dikunjungi[], int urutan[], int induknya[], int &jumlah) {
    dikunjungi[u] = true;
    urutan[jumlah] = u;
    induknya[jumlah] = induk;
    jumlah++;

    vector<Edge> tetangga = tetanggaUrutNomor(u);
    for (int i = 0; i < (int)tetangga.size(); i++) {
        int v = tetangga[i].tujuan;
        if (!dikunjungi[v]) {
            dfsRekursif(v, u, dikunjungi, urutan, induknya, jumlah);
        }
    }
}

void dfs(int awal) {
    bool dikunjungi[JUMLAH_TITIK];
    int urutan[JUMLAH_TITIK];
    int induknya[JUMLAH_TITIK];
    int jumlah = 0;
    for (int i = 0; i < JUMLAH_TITIK; i++) dikunjungi[i] = false;

    dfsRekursif(awal, -1, dikunjungi, urutan, induknya, jumlah);

    cout << "Urutan kunjungan DFS dari titik " << awal << " :\n";
    for (int i = 0; i < jumlah; i++) {
        cout << urutan[i];
        if (i < jumlah - 1) cout << " -> ";
    }
    cout << endl;

    cout << "\nRincian (titik dicapai dari titik mana):\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "Titik " << urutan[i];
        if (induknya[i] == -1) cout << " : titik awal (Gudang Pusat)" << endl;
        else cout << " : dari titik " << induknya[i] << endl;
    }
    cout << "\nTotal cabang terkunjungi: " << jumlah << " titik" << endl;
}

void menuTraversal() {
    char pilih;
    do {
        cout << "\n--- SIMULASI PENELUSURAN JARINGAN CABANG ---\n";
        cout << "1. BFS dari Gudang Pusat (titik 0)\n";
        cout << "2. DFS dari Gudang Pusat (titik 0)\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu : " << endl;
        cin >> pilih;

        cout << endl;
        switch (pilih) {
            case '1': bfs(0); break;
            case '2': dfs(0); break;
            case '0': break;
            default: cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilih != '0');
}

#endif
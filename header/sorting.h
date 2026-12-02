#include <vector>
using namespace std;

// insertion Sort berdasarkan biaya
// naik = true  -> termurah ke termahal (ascending)
// naik = false -> termahal ke termurah (descending)
vector<Paket> urutBerdasarkanBiaya(vector<Paket> data, bool naik) {
    int n = data.size();

    for (int i = 1; i < n; i++) {
        Paket key = data[i];
        int j = i - 1;

        if (naik) {
            while (j >= 0 && data[j].biaya > key.biaya) {
                data[j + 1] = data[j];
                j--;
            }
        } else {
            // descending: tanda ">" diganti "<"  (sesuai catatan di insertion.cpp)
            while (j >= 0 && data[j].biaya < key.biaya) {
                data[j + 1] = data[j];
                j--;
            }
        }
        data[j + 1] = key;
    }
    return data;
}

// insertion Sort berdasarkan kategori (A-Z)
// di kategori yang sama, urut biaya termurah ke termahal.
// urutanny jadi:
//   1. urutkan biaya dulu (naik)
//   2. urutkan kategori 
vector<Paket> urutBerdasarkanKategori(vector<Paket> data) {
    data = urutBerdasarkanBiaya(data, true);

    int n = data.size();
    for (int i = 1; i < n; i++) {
        Paket key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].kategori > key.kategori) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
    return data;
}
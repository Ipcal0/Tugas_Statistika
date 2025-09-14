#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <iomanip>
#include <cmath>

using namespace std;

// Fungsi untuk menghitung mean (rata-rata)
double hitungMean(const vector<double>& data) {
    double sum = 0.0;
    for (double nilai : data) {
        sum += nilai;
    }
    return sum / data.size();
}

// Fungsi untuk menghitung median (nilai tengah)
double hitungMedian(vector<double> data) {
    sort(data.begin(), data.end());
    int n = data.size();
    
    if (n % 2 == 0) {
        return (data[n/2 - 1] + data[n/2]) / 2.0;
    } else {
        return data[n/2];
    }
}

// Fungsi untuk menghitung modus (nilai yang paling sering muncul)
vector<double> hitungModus(const vector<double>& data) {
    map<double, int> frekuensi;
    vector<double> modus;
    int maxFrekuensi = 0;
    
    // Hitung frekuensi setiap nilai
    for (double nilai : data) {
        frekuensi[nilai]++;
        if (frekuensi[nilai] > maxFrekuensi) {
            maxFrekuensi = frekuensi[nilai];
        }
    }
    
    // Cari nilai dengan frekuensi tertinggi
    for (const auto& pair : frekuensi) {
        if (pair.second == maxFrekuensi) {
            modus.push_back(pair.first);
        }
    }
    
    return modus;
}

// Fungsi untuk menghitung kuartil
vector<double> hitungKuartil(vector<double> data) {
    sort(data.begin(), data.end());
    int n = data.size();
    vector<double> kuartil(3);
    
    // Q2 (median)
    kuartil[1] = hitungMedian(data);
    
    // Q1 (kuartil bawah)
    vector<double> bagianBawah;
    if (n % 2 == 0) {
        bagianBawah = vector<double>(data.begin(), data.begin() + n/2);
    } else {
        bagianBawah = vector<double>(data.begin(), data.begin() + n/2);
    }
    kuartil[0] = hitungMedian(bagianBawah);
    
    // Q3 (kuartil atas)
    vector<double> bagianAtas;
    if (n % 2 == 0) {
        bagianAtas = vector<double>(data.begin() + n/2, data.end());
    } else {
        bagianAtas = vector<double>(data.begin() + n/2 + 1, data.end());
    }
    kuartil[2] = hitungMedian(bagianAtas);
    
    return kuartil;
}

// Fungsi untuk menampilkan data
void tampilkanData(const vector<double>& data) {
    cout << "Data: ";
    for (double nilai : data) {
        cout << nilai << " ";
    }
    cout << endl;
}

int main() {
    int n;
    
    cout << "PROGRAM STATISTIK DATA TUNGGAL" << endl;
    cout << "==============================" << endl;
    cout << "Masukkan jumlah data: ";
    cin >> n;
    
    if (n <= 0) {
        cout << "Jumlah data harus lebih dari 0!" << endl;
        return 1;
    }
    
    vector<double> data(n);
    
    cout << "Masukkan " << n << " data:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Data ke-" << i+1 << ": ";
        cin >> data[i];
    }
    
    cout << "\nHASIL PERHITUNGAN" << endl;
    cout << "=================" << endl;
    
    // Tampilkan data
    tampilkanData(data);
    
    // Hitung dan tampilkan mean
    double mean = hitungMean(data);
    cout << fixed << setprecision(2);
    cout << "Mean (Rata-rata) : " << mean << endl;
    
    // Hitung dan tampilkan median
    double median = hitungMedian(data);
    cout << "Median           : " << median << endl;
    
    // Hitung dan tampilkan modus
    vector<double> modus = hitungModus(data);
    cout << "Modus            : ";
    if (modus.size() == data.size()) {
        cout << "Tidak ada modus (semua nilai unik)";
    } else {
        for (size_t i = 0; i < modus.size(); i++) {
            cout << modus[i];
            if (i < modus.size() - 1) cout << ", ";
        }
    }
    cout << endl;
    
    // Hitung dan tampilkan kuartil
    vector<double> kuartil = hitungKuartil(data);
    cout << "Kuartil 1 (Q1)   : " << kuartil[0] << endl;
    cout << "Kuartil 2 (Q2)   : " << kuartil[1] << endl;
    cout << "Kuartil 3 (Q3)   : " << kuartil[2] << endl;
    
    // Tampilkan data terurut
    vector<double> dataTerurut = data;
    sort(dataTerurut.begin(), dataTerurut.end());
    cout << "\nData Terurut: ";
    for (double nilai : dataTerurut) {
        cout << nilai << " ";
    }
    cout << endl;
    
    return 0;
}
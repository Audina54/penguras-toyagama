// E-Commerce Dynamic Filter Engine
// Kelompok Penguras Toyagama
// Kolom CSV: title, final_price, reviews_count, rating

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

const int JUMLAH_TAMPIL = 10;

struct Produk {
    int id;
    string nama;
    double harga;
    double rating;
    int terjual;                   // diambil dari kolom reviews_count
    double Skor_Relevansi_Produk;  // hasil perhitungan skor relevansi
};

// Potong nama produk jika lebih dari 50 huruf agar tabel tetap rapi
string Potong_Teks(string teks, int maks) {
    if ((int)teks.length() <= maks) {
        return teks;
    }
    return teks.substr(0, maks - 3) + "...";
}

// =========================================================================
// TAHAP 1: MUAT DATA PRODUK DARI CSV
// =========================================================================
int Muat_Data_Produk(Produk katalog[]) {
    int jumlahData = 0;
    int idOtomatis = 1001;

    ifstream file("data/amazon_clean.csv");
    if (!file.is_open()) {
        file.open("amazon_clean.csv");
    }

    if (!file.is_open()) {
        return 0;
    }

    string baris;
    getline(file, baris); // Lewati baris pertama (judul kolom)

    string teksHarga, teksTerjual, teksRating;

    // Baca 4 kolom per baris: title, final_price, reviews_count, rating
    while (getline(file, katalog[jumlahData].nama, ',')) {
        getline(file, teksHarga, ',');
        getline(file, teksTerjual, ',');
        getline(file, teksRating);

        if (katalog[jumlahData].nama == "") continue;

        katalog[jumlahData].id = idOtomatis;
        katalog[jumlahData].harga = stod(teksHarga);
        katalog[jumlahData].terjual = stoi(teksTerjual);
        katalog[jumlahData].rating = stod(teksRating);
        katalog[jumlahData].Skor_Relevansi_Produk = 0.0;

        idOtomatis++;
        jumlahData++;
    }

    file.close();

    cout << "BERHASIL MEMUAT DATASET AMAZON" << endl;
    cout << "Total produk terbaca : " << jumlahData << " produk" << endl << endl;
    return jumlahData;
}

// =========================================================================
// OPSI 1: PENGURUTAN KATALOG (WEIGHTED QUICK SORT)
// =========================================================================
void Hitung_Skor_Relevansi(Produk katalog[], int n,
                           double bobotHarga, double bobotRating, double bobotTerjual) {
    for (int i = 0; i < n; i++) {
        katalog[i].Skor_Relevansi_Produk = (katalog[i].harga   * bobotHarga)
                                         + (katalog[i].rating  * bobotRating)
                                         + (katalog[i].terjual * bobotTerjual);
    }
}

// Custom Comparator: urutan menurun (skor lebih besar di depan; jika sama, ID lebih kecil dulu)
bool Lebih_Besar(Produk A, Produk B) {
    if (A.Skor_Relevansi_Produk != B.Skor_Relevansi_Produk) {
        return A.Skor_Relevansi_Produk > B.Skor_Relevansi_Produk;
    }
    return A.id < B.id;
}

void Manual_Quick_Sort(Produk katalog[], int awal, int akhir) {
    if (awal < akhir) {
        int tengah = awal + (akhir - awal) / 2;
        Produk pivot = katalog[tengah];

        swap(katalog[tengah], katalog[akhir]);
        int indeksPivot = awal;

        for (int j = awal; j < akhir; j++) {
            if (Lebih_Besar(katalog[j], pivot)) {
                swap(katalog[j], katalog[indeksPivot]);
                indeksPivot++;
            }
        }
        swap(katalog[indeksPivot], katalog[akhir]);

        Manual_Quick_Sort(katalog, awal, indeksPivot - 1);
        Manual_Quick_Sort(katalog, indeksPivot + 1, akhir);
    }
}

void Tampilkan_Katalog_Terurut(Produk katalog[], int n) {
    int jumlah = (n < JUMLAH_TAMPIL) ? n : JUMLAH_TAMPIL;

    cout << endl << "--- " << jumlah << " PRODUK TERATAS (dari " << n
         << " produk, urut skor relevansi menurun) ---" << endl;
    cout << left << setw(5) << "No" << setw(7) << "ID" << setw(52) << "Nama"
         << right << setw(10) << "Harga" << setw(8) << "Rating" << setw(10) << "Terjual"
         << setw(16) << "Skor" << endl;
    cout << string(108, '-') << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(5) << (i + 1)
             << setw(7) << katalog[i].id
             << setw(52) << Potong_Teks(katalog[i].nama, 50)
             << right << fixed
             << setw(10) << setprecision(2) << katalog[i].harga
             << setw(8)  << setprecision(1) << katalog[i].rating
             << setw(10) << katalog[i].terjual
             << setw(16) << setprecision(2) << katalog[i].Skor_Relevansi_Produk << endl;
    }
    cout << endl;
}

void Pengurutan_Katalog(Produk katalogAsli[], int n) {
    double bobotHarga, bobotRating, bobotTerjual;

    cout << endl << "=== PENGURUTAN KATALOG ===" << endl;
    cout << "Skor = (Harga x Bobot_Harga) + (Rating x Bobot_Rating) + (Terjual x Bobot_Terjual)" << endl;
    cout << "Bobot boleh 0 atau negatif (mis. bobot harga negatif = harga murah diprioritaskan)." << endl;

    cout << "Bobot Harga   : ";
    cin >> bobotHarga;
    cout << "Bobot Rating  : ";
    cin >> bobotRating;
    cout << "Bobot Terjual : ";
    cin >> bobotTerjual;

    // Salin ke array sementara agar urutan ID pada katalogAsli tetap terjaga untuk Opsi 2
    Produk katalogSalinan[1000];
    for (int i = 0; i < n; i++) {
        katalogSalinan[i] = katalogAsli[i];
    }

    Hitung_Skor_Relevansi(katalogSalinan, n, bobotHarga, bobotRating, bobotTerjual);
    Manual_Quick_Sort(katalogSalinan, 0, n - 1);
    Tampilkan_Katalog_Terurut(katalogSalinan, n);
}

// =========================================================================
// OPSI 2: PENCARIAN ID PRODUK (INTERPOLATION SEARCH)
// =========================================================================
int Interpolation_Search(Produk katalog[], int n, int targetID) {
    int awal = 0;
    int akhir = n - 1;

    while (awal <= akhir && targetID >= katalog[awal].id && targetID <= katalog[akhir].id) {
        if (awal == akhir) {
            if (katalog[awal].id == targetID) return awal;
            return -1;
        }

        int pos = awal + (((double)(targetID - katalog[awal].id) /
                          (katalog[akhir].id - katalog[awal].id)) * (akhir - awal));

        if (katalog[pos].id == targetID) {
            return pos;
        } else if (katalog[pos].id < targetID) {
            awal = pos + 1;
        } else {
            akhir = pos - 1;
        }
    }
    return -1;
}

void Pencarian_ID(Produk katalog[], int n) {
    int targetID;

    cout << endl << "=== PENCARIAN PRODUK BERDASARKAN ID ===" << endl;
    cout << "Masukkan ID produk yang dicari : ";
    cin >> targetID;

    int pos = Interpolation_Search(katalog, n, targetID);

    if (pos != -1) {
        cout << endl << "--- DETAIL RINCIAN PRODUK ---" << endl;
        cout << "ID Produk : " << katalog[pos].id << endl;
        cout << "Nama      : " << katalog[pos].nama << endl;
        cout << "Harga     : $" << fixed << setprecision(2) << katalog[pos].harga << endl;
        cout << "Rating    : " << fixed << setprecision(1) << katalog[pos].rating << endl;
        cout << "Terjual   : " << katalog[pos].terjual << endl << endl;
    } else {
        cout << endl << "Data Produk Tidak Ditemukan" << endl << endl;
    }
}

// =========================================================================
// PROGRAM UTAMA
// =========================================================================
void Tampilkan_Menu_Utama() {
    cout << "========================================" << endl;
    cout << "   E-COMMERCE DYNAMIC FILTER ENGINE" << endl;
    cout << "========================================" << endl;
    cout << " 1. Pengurutan Katalog" << endl;
    cout << " 2. Pencarian ID Produk" << endl;
    cout << " 3. Keluar" << endl;
    cout << "========================================" << endl;
}

int main() {
    Produk katalog[1000];
    int totalProduk = Muat_Data_Produk(katalog);

    if (totalProduk == 0) {
        cout << "File amazon_clean.csv tidak ditemukan atau kosong!" << endl;
        return 0;
    }

    int pilihan = 0;
    do {
        Tampilkan_Menu_Utama();
        cout << "Pilih Opsi (1-3) : ";
        cin >> pilihan;

        if (pilihan == 1) {
            Pengurutan_Katalog(katalog, totalProduk);
        } else if (pilihan == 2) {
            Pencarian_ID(katalog, totalProduk);
        } else if (pilihan == 3) {
            cout << endl << "Terima kasih. Program selesai." << endl;
        } else {
            cout << endl << "Opsi tidak valid, pilih 1 sampai 3." << endl << endl;
        }
    } while (pilihan != 3);

    return 0;
}
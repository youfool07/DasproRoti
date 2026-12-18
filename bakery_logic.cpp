#include "bakery_logic.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

string trimTeks(string teks) {
    while (!teks.empty() && (teks.back() == '\r' || teks.back() == ' ' || teks.back() == '\t')) {
        teks.pop_back();
    }
    int awal = 0;
    while (awal < (int)teks.size() && (teks[awal] == ' ' || teks[awal] == '\t' || teks[awal] == '\r')) {
        awal++;
    }
    return teks.substr(awal);
}

bool cekAngkaBulat(const string& teks) {
    string s = trimTeks(teks);
    if (s.empty()) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool cekAngkaDesimal(const string& teks) {
    string s = trimTeks(teks);
    if (s.empty()) return false;
    bool adaTitik = false;
    bool adaDigit = false;
    for (char c : s) {
        if (c == '.') {
            if (adaTitik) return false;
            adaTitik = true;
        } else if (c >= '0' && c <= '9') {
            adaDigit = true;
        } else {
            return false;
        }
    }
    return adaDigit;
}

int cariBahan(const vector<BahanBaku>& daftar, const string& kode) {
    for (int i = 0; i < (int)daftar.size(); i++) {
        if (daftar[i].kode_bahan == kode) {
            return i;
        }
    }
    return -1;
}

int cariProduk(const vector<Produk>& daftar, const string& kode) {
    for (int i = 0; i < (int)daftar.size(); i++) {
        if (daftar[i].kode_produk == kode) {
            return i;
        }
    }
    return -1;
}

bool tambahBahan(vector<BahanBaku>& daftar, const BahanBaku& baru) {
    if (trimTeks(baru.kode_bahan).empty() || trimTeks(baru.nama_bahan).empty() ||
        trimTeks(baru.satuan).empty()) {
        return false;
    }
    if (baru.stok < 0 || baru.harga < 0 || baru.stok_minimum < 0) {
        return false;
    }
    if (cariBahan(daftar, baru.kode_bahan) != -1) {
        return false;
    }
    daftar.push_back(baru);
    return true;
}

bool ubahBahan(vector<BahanBaku>& daftar, const string& kode, const BahanBaku& data) {
    int idx = cariBahan(daftar, kode);
    if (idx == -1) return false;
    if (trimTeks(data.nama_bahan).empty() || trimTeks(data.satuan).empty()) {
        return false;
    }
    if (data.stok < 0 || data.harga < 0 || data.stok_minimum < 0) {
        return false;
    }
    daftar[idx] = data;
    return true;
}

bool hapusBahan(vector<BahanBaku>& daftar, const vector<Resep>& resep, const string& kode) {
    int idx = cariBahan(daftar, kode);
    if (idx == -1) return false;
    for (const auto& r : resep) {
        if (r.kode_bahan == kode) {
            return false;
        }
    }
    daftar.erase(daftar.begin() + idx);
    return true;
}

bool simpanBahan(const vector<BahanBaku>& daftar, const string& namaFile) {
    ofstream file(namaFile);
    if (!file) {
        cerr << "Gagal menyimpan " << namaFile << '\n';
        return false;
    }
    for (const auto& b : daftar) {
        file << b.kode_bahan << "," << b.nama_bahan << "," << b.stok << "," << b.satuan << "," << b.harga << "," << b.stok_minimum << '\n';
    }
    return file.good();
}

bool muatBahan(vector<BahanBaku>& daftar, const string& namaFile) {
    daftar.clear();
    ifstream file(namaFile);
    if (!file) {
        cerr << "File " << namaFile << " tidak ditemukan atau gagal dibuka\n";
        return false;
    }
    string baris;
    while (getline(file, baris)) {
        baris = trimTeks(baris);
        if (baris.empty()) continue;

        istringstream iss(baris);
        string kode, nama, stk, sat, hrg, stkMin;
        if (!getline(iss, kode, ',') || !getline(iss, nama, ',') ||
            !getline(iss, stk, ',') || !getline(iss, sat, ',') ||
            !getline(iss, hrg, ',') || !getline(iss, stkMin)) {
            continue;
        }
        if (!cekAngkaDesimal(stk) || !cekAngkaDesimal(hrg) || !cekAngkaDesimal(stkMin)) {
            continue;
        }

        BahanBaku b;
        b.kode_bahan = trimTeks(kode);
        b.nama_bahan = trimTeks(nama);
        b.stok = stof(stk);
        b.satuan = trimTeks(sat);
        b.harga = stof(hrg);
        b.stok_minimum = stof(stkMin);

        tambahBahan(daftar, b);
    }
    return true;
}

bool simpanProduk(const vector<Produk>& daftar, const string& namaFile) {
    ofstream file(namaFile);
    if (!file) {
        cerr << "Gagal menyimpan " << namaFile << '\n';
        return false;
    }
    for (const auto& p : daftar) {
        file << p.kode_produk << "," << p.nama_produk << "," << p.hasil_per_batch << "," << p.stok << '\n';
    }
    return file.good();
}

bool muatProduk(vector<Produk>& daftar, const string& namaFile) {
    daftar.clear();
    ifstream file(namaFile);
    if (!file) {
        cerr << "File " << namaFile << " tidak ditemukan\n";
        return false;
    }
    string baris;
    while (getline(file, baris)) {
        baris = trimTeks(baris);
        if (baris.empty()) continue;

        istringstream iss(baris);
        string kode, nama, hasil, stk;
        if (!getline(iss, kode, ',') || !getline(iss, nama, ',') ||
            !getline(iss, hasil, ',') || !getline(iss, stk)) {
            continue;
        }
        if (!cekAngkaBulat(hasil) || !cekAngkaBulat(stk)) {
            continue;
        }

        Produk p;
        p.kode_produk = trimTeks(kode);
        p.nama_produk = trimTeks(nama);
        p.hasil_per_batch = stoi(hasil);
        p.stok = stoi(stk);

        if (!p.kode_produk.empty() && !p.nama_produk.empty() &&
            p.hasil_per_batch > 0 && cariProduk(daftar, p.kode_produk) == -1) {
            daftar.push_back(p);
        }
    }
    return true;
}

bool simpanResep(const vector<Resep>& daftar, const string& namaFile) {
    ofstream file(namaFile);
    if (!file) {
        cerr << "Gagal menyimpan " << namaFile << '\n';
        return false;
    }
    for (const auto& r : daftar) {
        file << r.kode_produk << "," << r.kode_bahan << "," << r.takaran << '\n';
    }
    return file.good();
}

bool muatResep(vector<Resep>& daftar, const string& namaFile) {
    daftar.clear();
    ifstream file(namaFile);
    if (!file) {
        cerr << "File " << namaFile << " belum ada\n";
        return false;
    }
    string baris;
    while (getline(file, baris)) {
        baris = trimTeks(baris);
        if (baris.empty()) continue;

        istringstream iss(baris);
        string kdProduk, kdBahan, tkr;
        if (!getline(iss, kdProduk, ',') || !getline(iss, kdBahan, ',') || !getline(iss, tkr)) {
            continue;
        }
        if (!cekAngkaDesimal(tkr)) {
            continue;
        }

        Resep r;
        r.kode_produk = trimTeks(kdProduk);
        r.kode_bahan = trimTeks(kdBahan);
        r.takaran = stof(tkr);

        if (!r.kode_produk.empty() && !r.kode_bahan.empty() && r.takaran > 0) {
            daftar.push_back(r);
        }
    }
    return true;
}

bool simpanProduksi(const vector<Produksi>& daftar, const string& namaFile) {
    ofstream file(namaFile);
    if (!file) {
        cerr << "Gagal menulis " << namaFile << '\n';
        return false;
    }
    for (const auto& p : daftar) {
        file << p.tanggal << "," << p.kode_produk << "," << p.jumlah_batch << "," << p.penanggung_jawab << '\n';
    }
    return file.good();
}

bool muatProduksi(vector<Produksi>& daftar, const string& namaFile) {
    daftar.clear();
    ifstream file(namaFile);
    if (!file) {
        cerr << "File " << namaFile << " belum ada\n";
        return false;
    }
    string baris;
    while (getline(file, baris)) {
        baris = trimTeks(baris);
        if (baris.empty()) continue;

        istringstream iss(baris);
        string tgl, kdProduk, jml, pj;
        if (!getline(iss, tgl, ',') || !getline(iss, kdProduk, ',') ||
            !getline(iss, jml, ',') || !getline(iss, pj)) {
            continue;
        }
        if (!cekAngkaBulat(jml)) {
            continue;
        }

        Produksi p;
        p.tanggal = trimTeks(tgl);
        p.kode_produk = trimTeks(kdProduk);
        p.jumlah_batch = stoi(jml);
        p.penanggung_jawab = trimTeks(pj);

        if (!p.kode_produk.empty() && p.jumlah_batch > 0) {
            daftar.push_back(p);
        }
    }
    return true;
}

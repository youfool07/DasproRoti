#ifndef BAKERY_LOGIC_H
#define BAKERY_LOGIC_H

#include <string>
#include <vector>

struct BahanBaku {
    std::string kode_bahan;
    std::string nama_bahan;
    float stok;
    std::string satuan;
    float harga;
    float stok_minimum;
};

struct Produk {
    std::string kode_produk;
    std::string nama_produk;
    int hasil_per_batch;
    int stok;
};

struct Resep {
    std::string kode_produk;
    std::string kode_bahan;
    float takaran;
};

struct Produksi {
    std::string tanggal;
    std::string kode_produk;
    int jumlah_batch;
    std::string penanggung_jawab;
};

int cariBahan(const std::vector<BahanBaku>& daftar, const std::string& kode);
int cariProduk(const std::vector<Produk>& daftar, const std::string& kode);

bool tambahBahan(std::vector<BahanBaku>& daftar, const BahanBaku& baru);
bool ubahBahan(std::vector<BahanBaku>& daftar, const std::string& kode, const BahanBaku& data);
bool hapusBahan(std::vector<BahanBaku>& daftar, const std::vector<Resep>& resep, const std::string& kode);

bool tambahProduk(std::vector<Produk>& daftar, const Produk& baru);
bool tambahResep(std::vector<Resep>& daftarResep, const Resep& baru);

bool catatProduksi(
    std::vector<Produksi>& riwayat,
    std::vector<BahanBaku>& bahan,
    const std::vector<Resep>& resep,
    std::vector<Produk>& produk,
    const std::string& tanggal,
    const std::string& kodeProduk,
    int batch,
    const std::string& penanggungJawab,
    std::string& pesanHasil
);

std::vector<BahanBaku> cekStokMinimum(const std::vector<BahanBaku>& daftar);
std::string konversiTanggal(const std::string& ddmmyyyy);
int hitungTotalBatchPeriode(const std::vector<Produksi>& riwayat, const std::string& tglAwal, const std::string& tglAkhir);
bool tanggalValid(const std::string& ddmmyyyy);

bool simpanBahan(const std::vector<BahanBaku>& daftar, const std::string& namaFile);
bool muatBahan(std::vector<BahanBaku>& daftar, const std::string& namaFile);

bool simpanProduk(const std::vector<Produk>& daftar, const std::string& namaFile);
bool muatProduk(std::vector<Produk>& daftar, const std::string& namaFile);

bool simpanResep(const std::vector<Resep>& daftar, const std::string& namaFile);
bool muatResep(std::vector<Resep>& daftar, const std::string& namaFile);

bool simpanProduksi(const std::vector<Produksi>& daftar, const std::string& namaFile);
bool muatProduksi(std::vector<Produksi>& daftar, const std::string& namaFile);

#endif

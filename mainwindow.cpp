#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDate>
#include <QDir>
#include <QMessageBox>
#include <iostream>
#include <fstream>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);


    ui->dateProduksi->setDate(QDate::currentDate());
    ui->dateAwal->setDate(QDate::currentDate().addDays(-7));
    ui->dateAkhir->setDate(QDate::currentDate());

    QDir().mkpath("data");
    muatSemuaData();
    refreshComboBox();
    refreshTabelBahan();
    refreshDashboard();
    refreshLaporan(false);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event) {
    auto jawab = QMessageBox::question(this, "Keluar", "Yakin keluar dari aplikasi?", QMessageBox::Yes | QMessageBox::No);
    if (jawab != QMessageBox::Yes) {
        event->ignore();
        return;
    }

    if (!simpanSemuaData()) {
        QMessageBox::warning(this, "Gagal Simpan", "Gagal menyimpan data ke berkas CSV. Periksa izin berkas.");
        event->ignore();
        return;
    }
    event->accept();
}

void MainWindow::muatSemuaData() {
    muatBahan(daftarBahan, "data/bahan.csv");
    muatProduk(daftarProduk, "data/produk.csv");
    muatResep(daftarResep, "data/resep.csv");
    muatProduksi(riwayatProduksi, "data/produksi.csv");
}

bool MainWindow::simpanSemuaData() {
    bool ok1 = simpanBahan(daftarBahan, "data/bahan.csv");
    bool ok2 = simpanProduk(daftarProduk, "data/produk.csv");
    bool ok3 = simpanResep(daftarResep, "data/resep.csv");
    bool ok4 = simpanProduksi(riwayatProduksi, "data/produksi.csv");
    return ok1 && ok2 && ok3 && ok4;
}

void MainWindow::on_btnDashboard_clicked() {
    refreshDashboard();
    ui->lblHeaderPage->setText("Dashboard");
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_btnBahan_clicked() {
    refreshTabelBahan();
    ui->lblHeaderPage->setText("Bahan Baku");
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_btnProdukResep_clicked() {
    refreshComboBox();
    refreshTabelResep();
    ui->lblHeaderPage->setText("Produk dan Resep");
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::on_btnProduksi_clicked() {
    refreshComboBox();
    ui->lblHeaderPage->setText("Produksi");
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::on_btnLaporan_clicked() {
    refreshLaporan(false);
    ui->lblHeaderPage->setText("Laporan");
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::refreshDashboard() {
    vector<BahanBaku> menipis = cekStokMinimum(daftarBahan);
    ui->lblJumlahMenipis->setText(QString::number(menipis.size()));

    QString hariIni = QDate::currentDate().toString("dd-MM-yyyy");
    int batchHariIni = hitungTotalBatchPeriode(riwayatProduksi, hariIni.toStdString(), hariIni.toStdString());
    ui->lblTotalBatch->setText(QString::number(batchHariIni));

    ui->tableMenipis->setRowCount((int)menipis.size());
    for (int i = 0; i < (int)menipis.size(); i++) {
        ui->tableMenipis->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(menipis[i].nama_bahan)));
        ui->tableMenipis->setItem(i, 1, new QTableWidgetItem(QString::number(menipis[i].stok)));
        ui->tableMenipis->setItem(i, 2, new QTableWidgetItem(QString::number(menipis[i].stok_minimum)));
    }
}

void MainWindow::refreshTabelBahan() {
    ui->tableBahan->setRowCount((int)daftarBahan.size());
    for (int i = 0; i < (int)daftarBahan.size(); i++) {
        ui->tableBahan->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].kode_bahan)));
        ui->tableBahan->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].nama_bahan)));
        ui->tableBahan->setItem(i, 2, new QTableWidgetItem(QString::number(daftarBahan[i].stok)));
        ui->tableBahan->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].satuan)));
        ui->tableBahan->setItem(i, 4, new QTableWidgetItem(QString::number(daftarBahan[i].harga, 'f', 0)));
        ui->tableBahan->setItem(i, 5, new QTableWidgetItem(QString::number(daftarBahan[i].stok_minimum)));
    }
}

void MainWindow::refreshComboBox() {
    ui->comboBahanResep->clear();
    for (const auto& b : daftarBahan) {
        ui->comboBahanResep->addItem(
            QString::fromStdString(b.nama_bahan),
            QString::fromStdString(b.kode_bahan)
        );
    }

    ui->comboProdukResep->clear();
    ui->comboProdukProduksi->clear();
    for (const auto& p : daftarProduk) {
        QString label = QString::fromStdString(p.nama_produk);
        QString kode = QString::fromStdString(p.kode_produk);
        ui->comboProdukResep->addItem(label, kode);
        ui->comboProdukProduksi->addItem(label, kode);
    }
}

void MainWindow::refreshTabelResep() {
    ui->tableResep->setRowCount(0);
    if (ui->comboProdukResep->currentIndex() < 0) return;

    QString namaProduk = ui->comboProdukResep->currentText();
    ui->lblJudulResep->setText("Resep " + namaProduk);
    string kodeProduk = ui->comboProdukResep->currentData().toString().toStdString();
    int row = 0;
    for (const auto& r : daftarResep) {
        if (r.kode_produk == kodeProduk) {
            int idxBahan = cariBahan(daftarBahan, r.kode_bahan);
            string namaBahan = (idxBahan != -1) ? daftarBahan[idxBahan].nama_bahan : r.kode_bahan;
            string satuan = (idxBahan != -1) ? daftarBahan[idxBahan].satuan : "-";

            ui->tableResep->insertRow(row);
            ui->tableResep->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(namaBahan)));
            ui->tableResep->setItem(row, 1, new QTableWidgetItem(QString::number(r.takaran)));
            ui->tableResep->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(satuan)));
            row++;
        }
    }
}

void MainWindow::refreshLaporan(bool tampilkanInfoKosong) {
    string awal = konversiTanggal(ui->dateAwal->date().toString("dd-MM-yyyy").toStdString());
    string akhir = konversiTanggal(ui->dateAkhir->date().toString("dd-MM-yyyy").toStdString());

    if (awal > akhir) {
        if (tampilkanInfoKosong) {
            QMessageBox::warning(this, "Peringatan", "Rentang tanggal tidak valid (tanggal awal melebihi tanggal akhir).");
        }
        return;
    }

    ui->tableRekapStok->setRowCount((int)daftarBahan.size());
    for (int i = 0; i < (int)daftarBahan.size(); i++) {
        ui->tableRekapStok->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].kode_bahan)));
        ui->tableRekapStok->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].nama_bahan)));
        ui->tableRekapStok->setItem(i, 2, new QTableWidgetItem(QString::number(daftarBahan[i].stok)));
        ui->tableRekapStok->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(daftarBahan[i].satuan)));
    }

    ui->tableRingkasanProduksi->setRowCount(0);
    int row = 0;
    int totalBatch = 0;
    for (const auto& p : riwayatProduksi) {
        string tgl = konversiTanggal(p.tanggal);
        if (tgl >= awal && tgl <= akhir) {
            int idxP = cariProduk(daftarProduk, p.kode_produk);
            string namaP = (idxP != -1) ? daftarProduk[idxP].nama_produk : p.kode_produk;

            ui->tableRingkasanProduksi->insertRow(row);
            ui->tableRingkasanProduksi->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(p.tanggal)));
            ui->tableRingkasanProduksi->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(namaP)));
            ui->tableRingkasanProduksi->setItem(row, 2, new QTableWidgetItem(QString::number(p.jumlah_batch)));
            totalBatch += p.jumlah_batch;
            row++;
        }
    }

    if (tampilkanInfoKosong && totalBatch == 0) {
        QMessageBox::information(this, "Info", "Tidak ada produksi pada periode ini.");
    }
}

void MainWindow::on_btnTambahBahan_clicked() {
    BahanBaku b;
    b.kode_bahan = ui->editKodeBahan->text().trimmed().toStdString();
    b.nama_bahan = ui->editNamaBahan->text().trimmed().toStdString();
    b.stok = (float)ui->spinStokBahan->value();
    b.satuan = ui->comboSatuanBahan->currentText().toStdString();
    b.harga = (float)ui->spinHargaBahan->value();
    b.stok_minimum = (float)ui->spinStokMinBahan->value();

    if (!tambahBahan(daftarBahan, b)) {
        QMessageBox::warning(this, "Gagal", "Data tidak valid atau kode bahan sudah dipakai.");
        return;
    }

    if (!simpanBahan(daftarBahan, "data/bahan.csv")) {
        QMessageBox::warning(this, "Gagal", "Gagal menulis berkas data/bahan.csv.");
        return;
    }

    refreshTabelBahan();
    refreshDashboard();
    QMessageBox::information(this, "Berhasil", "Bahan baku berhasil ditambahkan.");
}

void MainWindow::on_btnUbahBahan_clicked() {
    BahanBaku b;
    b.kode_bahan = ui->editKodeBahan->text().trimmed().toStdString();
    b.nama_bahan = ui->editNamaBahan->text().trimmed().toStdString();
    b.stok = (float)ui->spinStokBahan->value();
    b.satuan = ui->comboSatuanBahan->currentText().toStdString();
    b.harga = (float)ui->spinHargaBahan->value();
    b.stok_minimum = (float)ui->spinStokMinBahan->value();

    if (!ubahBahan(daftarBahan, b.kode_bahan, b)) {
        QMessageBox::warning(this, "Gagal", "Data baru tidak valid atau kode bahan tidak ditemukan.");
        return;
    }

    if (!simpanBahan(daftarBahan, "data/bahan.csv")) {
        QMessageBox::warning(this, "Gagal", "Gagal menulis berkas data/bahan.csv.");
        return;
    }

    refreshTabelBahan();
    refreshDashboard();
    QMessageBox::information(this, "Berhasil", "Data bahan baku berhasil diubah.");
}

void MainWindow::on_btnHapusBahan_clicked() {
    string kode = ui->editKodeBahan->text().trimmed().toStdString();
    if (cariBahan(daftarBahan, kode) == -1) {
        QMessageBox::warning(this, "Gagal", "Bahan tidak ditemukan.");
        return;
    }

    auto jawab = QMessageBox::question(this, "Konfirmasi Hapus", "Yakin ingin menghapus bahan ini?", QMessageBox::Yes | QMessageBox::No);
    if (jawab != QMessageBox::Yes) return;

    if (!hapusBahan(daftarBahan, daftarResep, kode)) {
        QMessageBox::warning(this, "Gagal", "Bahan masih dipakai di resep, hapus resep terkait dulu.");
        return;
    }

    if (!simpanBahan(daftarBahan, "data/bahan.csv")) {
        QMessageBox::warning(this, "Gagal", "Gagal menulis berkas data/bahan.csv.");
        return;
    }

    refreshTabelBahan();
    refreshDashboard();
    QMessageBox::information(this, "Berhasil", "Bahan baku berhasil dihapus.");
}

void MainWindow::on_tableBahan_cellClicked(int row, int column) {
    Q_UNUSED(column);
    if (row < 0 || row >= (int)daftarBahan.size()) return;
    ui->editKodeBahan->setText(QString::fromStdString(daftarBahan[row].kode_bahan));
    ui->editNamaBahan->setText(QString::fromStdString(daftarBahan[row].nama_bahan));
    ui->spinStokBahan->setValue(daftarBahan[row].stok);
    ui->comboSatuanBahan->setCurrentText(QString::fromStdString(daftarBahan[row].satuan));
    ui->spinHargaBahan->setValue(daftarBahan[row].harga);
    ui->spinStokMinBahan->setValue(daftarBahan[row].stok_minimum);
}

void MainWindow::on_btnTambahProduk_clicked() {
    Produk p;
    p.kode_produk = ui->editKodeProduk->text().trimmed().toStdString();
    p.nama_produk = ui->editNamaProduk->text().trimmed().toStdString();
    p.hasil_per_batch = ui->spinHasilBatch->value();
    p.stok = 0;

    if (!tambahProduk(daftarProduk, p)) {
        QMessageBox::warning(this, "Gagal", "Data produk tidak valid atau kode sudah dipakai.");
        return;
    }

    if (!simpanProduk(daftarProduk, "data/produk.csv")) {
        QMessageBox::warning(this, "Gagal", "Gagal menulis berkas data/produk.csv.");
        return;
    }

    refreshComboBox();
    QMessageBox::information(this, "Berhasil", "Produk baru berhasil ditambahkan.");
}

void MainWindow::on_btnTambahResep_clicked() {
    if (ui->comboProdukResep->currentIndex() < 0 || ui->comboBahanResep->currentIndex() < 0) {
        QMessageBox::warning(this, "Peringatan", "Pilih produk dan bahan terlebih dahulu.");
        return;
    }

    Resep r;
    r.kode_produk = ui->comboProdukResep->currentData().toString().toStdString();
    r.kode_bahan = ui->comboBahanResep->currentData().toString().toStdString();
    r.takaran = (float)ui->spinTakaranResep->value();

    if (!tambahResep(daftarResep, r)) {
        QMessageBox::warning(this, "Gagal", "Takaran tidak valid atau bahan sudah ada di resep produk ini.");
        return;
    }

    if (!simpanResep(daftarResep, "data/resep.csv")) {
        QMessageBox::warning(this, "Gagal", "Gagal menulis berkas data/resep.csv.");
        return;
    }

    refreshTabelResep();
    QMessageBox::information(this, "Berhasil", "Bahan berhasil ditambahkan ke resep.");
}

void MainWindow::on_comboProdukResep_currentIndexChanged(int index) {
    Q_UNUSED(index);
    refreshTabelResep();
}

void MainWindow::on_btnProsesProduksi_clicked() {
    if (ui->comboProdukProduksi->currentIndex() < 0) {
        QMessageBox::warning(this, "Peringatan", "Belum ada produk yang dipilih.");
        return;
    }

    string kodeProduk = ui->comboProdukProduksi->currentData().toString().toStdString();
    int batch = ui->spinJumlahBatch->value();
    string pj = ui->editPenanggungJawab->text().trimmed().toStdString();
    string tanggal = ui->dateProduksi->date().toString("dd-MM-yyyy").toStdString();

    string pesan;
    bool ok = catatProduksi(riwayatProduksi, daftarBahan, daftarResep, daftarProduk,
                            tanggal, kodeProduk, batch, pj, pesan);
    ui->lblHasilProduksi->setText(QString::fromStdString(pesan));

    if (ok) {
        if (!simpanSemuaData()) {
            QMessageBox::warning(this, "Peringatan", "Data diproses tetapi gagal tersimpan ke berkas CSV.");
        }
        refreshDashboard();
        refreshTabelBahan();
    }
}

void MainWindow::on_btnTampilkanLaporan_clicked() {
    refreshLaporan(true);
}

void MainWindow::on_btnEksporLaporan_clicked() {
    ofstream file("data/laporan.csv");
    if (!file) {
        QMessageBox::warning(this, "Gagal", "Gagal mengekspor laporan ke data/laporan.csv.");
        return;
    }

    file << "Tanggal,Produk,Batch\n";
    for (int i = 0; i < ui->tableRingkasanProduksi->rowCount(); i++) {
        file 
        << ui->tableRingkasanProduksi->item(i, 0)->text().toStdString() << ","
        << ui->tableRingkasanProduksi->item(i, 1)->text().toStdString() << ","
        << ui->tableRingkasanProduksi->item(i, 2)->text().toStdString() << '\n';
    }

    if (!file.good()) {
        QMessageBox::warning(this, "Gagal", "Terjadi kesalahan saat menulis data/laporan.csv.");
        return;
    }
    QMessageBox::information(this, "Berhasil", "Laporan berhasil diekspor ke data/laporan.csv.");
}

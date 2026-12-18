#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>
#include <vector>
#include "bakery_logic.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_btnDashboard_clicked();
    void on_btnBahan_clicked();
    void on_btnProdukResep_clicked();
    void on_btnProduksi_clicked();
    void on_btnLaporan_clicked();

    void on_btnTambahBahan_clicked();
    void on_btnUbahBahan_clicked();
    void on_btnHapusBahan_clicked();
    void on_tableBahan_cellClicked(int row, int column);

    void on_btnTambahProduk_clicked();
    void on_btnTambahResep_clicked();
    void on_comboProdukResep_currentIndexChanged(int index);

    void on_btnProsesProduksi_clicked();

    void on_btnTampilkanLaporan_clicked();
    void on_btnEksporLaporan_clicked();

private:
    Ui::MainWindow *ui;

    std::vector<BahanBaku> daftarBahan;
    std::vector<Produk> daftarProduk;
    std::vector<Resep> daftarResep;
    std::vector<Produksi> riwayatProduksi;

    void muatSemuaData();
    bool simpanSemuaData();

    void refreshDashboard();
    void refreshTabelBahan();
    void refreshComboBox();
    void refreshTabelResep();
    void refreshLaporan(bool tampilkanInfoKosong = false);
};

#endif

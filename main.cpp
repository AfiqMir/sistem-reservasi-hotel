// Muhammad Afiq Mirza Choiruzan
// 537942

#include "Hotel.h"
#include "Room.h"
#include "SingleRoom.h"
#include "DoubleRoom.h"
#include "SuiteRoom.h"
#include "Customer.h"
#include "Reservation.h"
#include "Payment.h"
#include "RoomBuilder.h"
#include "Viewer.h"
#include "PaymentStrategy.h"

#include <iostream>
#include <memory>
#include <iomanip>
#include <limits>
#include <sstream>

using namespace std;

// Counter global
int globalReservationCounter = 0;
int globalPaymentCounter = 0;
int globalCustomerCounter = 0;

// IMPLEMENTASI HOTEL
Hotel::Hotel(string nama, string alamat, string telepon) 
    : namaHotel(nama), alamat(alamat), nomorTelepon(telepon) {}

void Hotel::tambahKamar(shared_ptr<Room> kamar) {
    daftarKamar.push_back(kamar);
}

void Hotel::hapusKamar(int nomorKamar) {
    for (auto it = daftarKamar.begin(); it != daftarKamar.end(); ++it) {
        if ((*it)->getNomorKamar() == nomorKamar) {
            daftarKamar.erase(it);
            cout << "Kamar nomor " << nomorKamar << " berhasil dihapus.\n";
            return;
        }
    }
    cout << "Kamar nomor " << nomorKamar << " tidak ditemukan.\n";
}

void Hotel::tampilkanSemuaKamar() {
    cout << "\n========== DAFTAR KAMAR " << namaHotel << " ==========\n";
    for (auto& kamar : daftarKamar) {
        kamar->tampilkanInfo();
        kamar->tampilkanFasilitas();
        cout << "---------------------------------------------------\n";
    }
}

void Hotel::tambahCustomer(shared_ptr<Customer> customer) {
    daftarCustomer.push_back(customer);
}

void Hotel::tambahReservasi(shared_ptr<Reservation> reservasi) {
    daftarReservasi.push_back(reservasi);
}

void Hotel::registerViewer(ReservationViewer* viewer) {
    viewers.push_back(viewer);
}

void Hotel::notifyViewers(int reservationId, string customerName, string roomType) {
    for (auto viewer : viewers) {
        viewer->notifyReservationCreated(reservationId, customerName, roomType);
    }
}

void Hotel::notifyCancellation(int reservationId, string customerName) {
    for (auto viewer : viewers) {
        viewer->notifyReservationCancelled(reservationId, customerName);
    }
}

shared_ptr<Reservation> Hotel::cariReservasiById(int id) {
    for (auto& res : daftarReservasi) {
        if (res->getIdReservasi() == id) {
            return res;
        }
    }
    return nullptr;
}

void Hotel::tampilkanRingkasan() {
    cout << "\n";
    cout << "==========================================================\n";
    cout << "             RINGKASAN SISTEM HOTEL                     \n";
    cout << "==========================================================\n";
    
    cout << "\n INFORMASI HOTEL:\n";
    cout << "   Nama Hotel    : " << namaHotel << endl;
    cout << "   Alamat        : " << alamat << endl;
    cout << "   No. Telepon   : " << nomorTelepon << endl;
    
    cout << "\n RINGKASAN KAMAR:\n";
    cout << "   Total Kamar   : " << daftarKamar.size() << " kamar\n";
    
    int tersedia = 0, dipesan = 0;
    for (auto& kamar : daftarKamar) {
        if (kamar->getStatusTersedia()) tersedia++;
        else dipesan++;
    }
    cout << "   Kamar Tersedia: " << tersedia << " kamar\n";
    cout << "   Kamar Dipesan : " << dipesan << " kamar\n";
    
    cout << "\n   Daftar Jenis Kamar dan Harga:\n";
    for (auto& kamar : daftarKamar) {
        cout << "   - Kamar " << kamar->getNomorKamar() 
             << " | " << kamar->getTipeKamar() 
             << " | Rp" << fixed << setprecision(0) << kamar->getHargaPerMalam() 
             << "/malam | Kapasitas: " << kamar->getKapasitas() << " orang" << endl;
    }
    
    cout << "\n DAFTAR CUSTOMER DAN STATUS RESERVASI:\n";
    if (daftarCustomer.empty()) {
        cout << "   Belum ada customer yang terdaftar.\n";
    } else {
        for (auto& customer : daftarCustomer) {
            cout << "\n   Customer: " << customer->getNama() 
                 << " (ID: " << customer->getIdCustomer() << ")\n";
            cout << "   Email   : " << customer->getEmail() << endl;
            cout << "   Telepon : " << customer->getNomorTelepon() << endl;
            
            auto& riwayat = customer->getRiwayatReservasi();
            if (riwayat.empty()) {
                cout << "   Status  : Belum ada reservasi\n";
            } else {
                cout << "   Reservasi:\n";
                for (auto& res : riwayat) {
                    string statusPembayaran = "BELUM BAYAR";
                    if (res->getPembayaran() && res->getPembayaran()->isSudahBayar()) {
                        statusPembayaran = "LUNAS";
                    }
                    
                    cout << "     ID: " << res->getIdReservasi() 
                         << " | Kamar: " << res->getKamar()->getNomorKamar()
                         << " (" << res->getKamar()->getTipeKamar() << ")"
                         << " | " << res->getTanggalCheckIn() 
                         << " s/d " << res->getTanggalCheckOut()
                         << " | Status: " << (res->isStatusAktif() ? "AKTIF" : "DIBATALKAN")
                         << " | Pembayaran: " << statusPembayaran
                         << endl;
                }
            }
        }
    }
    
    cout << "\n STATUS KAMAR SAAT INI:\n";
    for (auto& kamar : daftarKamar) {
        cout << "   ";
        kamar->tampilkanInfo();
    }
    
    cout << "\n=====================================================\n";
}

vector<shared_ptr<Room>>& Hotel::getDaftarKamar() { return daftarKamar; }
vector<shared_ptr<Customer>>& Hotel::getDaftarCustomer() { return daftarCustomer; }
vector<shared_ptr<Reservation>>& Hotel::getDaftarReservasi() { return daftarReservasi; }
string Hotel::getNamaHotel() { return namaHotel; }

// IMPLEMENTASI ROOM
Room::Room(int nomor, string tipe, double harga, int kapasitas)
    : nomorKamar(nomor), tipeKamar(tipe), hargaPerMalam(harga), 
      statusTersedia(true), kapasitasOrang(kapasitas) {}

void Room::cekKetersediaan() {
    if (statusTersedia) {
        cout << "Kamar nomor " << nomorKamar << " tersedia.\n";
    } else {
        cout << "Kamar nomor " << nomorKamar << " sudah dipesan.\n";
    }
}

void Room::pesanKamar() {
    if (statusTersedia) {
        statusTersedia = false;
        cout << "Kamar nomor " << nomorKamar << " berhasil dipesan.\n";
    } else {
        cout << "Kamar nomor " << nomorKamar << " sudah dipesan sebelumnya.\n";
    }
}

bool Room::cekKetersediaanTanggal(string checkIn, string checkOut) {
    for (auto& tanggal : tanggalDipesan) {
        if (!(checkOut <= tanggal.first || checkIn >= tanggal.second)) {
            return false;
        }
    }
    return true;
}

void Room::tambahPemesananTanggal(string checkIn, string checkOut) {
    tanggalDipesan.push_back(make_pair(checkIn, checkOut));
    statusTersedia = false;
}

void Room::hapusPemesananTanggal(string checkIn, string checkOut) {
    for (auto it = tanggalDipesan.begin(); it != tanggalDipesan.end(); ++it) {
        if (it->first == checkIn && it->second == checkOut) {
            tanggalDipesan.erase(it);
            if (tanggalDipesan.empty()) {
                statusTersedia = true;
            }
            break;
        }
    }
}

void Room::ubahStatusKetersediaan(bool status) {
    statusTersedia = status;
}

int Room::getNomorKamar() { return nomorKamar; }
string Room::getTipeKamar() { return tipeKamar; }
double Room::getHargaPerMalam() { return hargaPerMalam; }
bool Room::getStatusTersedia() { return statusTersedia; }
int Room::getKapasitas() { return kapasitasOrang; }

// IMPLEMENTASI SINGLE ROOM
SingleRoom::SingleRoom(int nomor, double harga)
    : Room(nomor, "Standard", harga, 1) {}

void SingleRoom::tampilkanInfo() {
    cout << "Kamar " << nomorKamar << " | " << tipeKamar 
         << " | Rp" << fixed << setprecision(0) << hargaPerMalam 
         << "/malam | Kapasitas: " << kapasitasOrang << " orang | "
         << (statusTersedia ? " Tersedia" : " Dipesan") << endl;
}

void SingleRoom::tampilkanFasilitas() {
    cout << "  Fasilitas: Single Bed, TV, AC, Shower" << endl;
}

// IMPLEMENTASI DOUBLE ROOM
DoubleRoom::DoubleRoom(int nomor, double harga)
    : Room(nomor, "Deluxe", harga, 2) {}

void DoubleRoom::tampilkanInfo() {
    cout << "Kamar " << nomorKamar << " | " << tipeKamar 
         << " | Rp" << fixed << setprecision(0) << hargaPerMalam 
         << "/malam | Kapasitas: " << kapasitasOrang << " orang | "
         << (statusTersedia ? " Tersedia" : " Dipesan") << endl;
}

void DoubleRoom::tampilkanFasilitas() {
    cout << "  Fasilitas: Queen Bed, Smart TV, AC, Mini Bar, Balkon" << endl;
}

// IMPLEMENTASI SUITE ROOM
SuiteRoom::SuiteRoom(int nomor, double harga, bool balkon)
    : Room(nomor, "Suite", harga, 4), balkon(balkon) {}

void SuiteRoom::tampilkanInfo() {
    cout << "Kamar " << nomorKamar << " | " << tipeKamar 
         << " | Rp" << fixed << setprecision(0) << hargaPerMalam 
         << "/malam | Kapasitas: " << kapasitasOrang << " orang | Balkon: "
         << (balkon ? "Ya" : "Tidak") << " | "
         << (statusTersedia ? " Tersedia" : " Dipesan") << endl;
}

void SuiteRoom::tampilkanFasilitas() {
    cout << "  Fasilitas: King Bed, 2 Kamar, Living Room, Kitchenette, Jacuzzi, VIP Service" << endl;
}

// IMPLEMENTASI CUSTOMER
Customer::Customer(int id, string nama, string email, string telepon)
    : idCustomer(id), nama(nama), email(email), nomorTelepon(telepon) {}

void Customer::buatReservasi(shared_ptr<Reservation> reservasi) {
    riwayatReservasi.push_back(reservasi);
}

void Customer::lihatRiwayatReservasi() {
    cout << "\n========== RIWAYAT RESERVASI ==========\n";
    cout << "Customer: " << nama << " (ID: " << idCustomer << ")\n";
    cout << "Total Reservasi: " << riwayatReservasi.size() << endl;
    
    if (riwayatReservasi.empty()) {
        cout << "Belum ada riwayat reservasi.\n";
    } else {
        for (size_t i = 0; i < riwayatReservasi.size(); i++) {
            cout << "\n--- Reservasi #" << (i+1) << " ---\n";
            riwayatReservasi[i]->tampilkanDetailReservasi();
        }
    }
    cout << "=======================================\n";
}

void Customer::updateProfil(string nama, string email, string telepon) {
    this->nama = nama;
    this->email = email;
    this->nomorTelepon = telepon;
    cout << "Profil berhasil diupdate.\n";
}

vector<shared_ptr<Reservation>>& Customer::getRiwayatReservasi() {
    return riwayatReservasi;
}

int Customer::getIdCustomer() { return idCustomer; }
string Customer::getNama() { return nama; }
string Customer::getEmail() { return email; }
string Customer::getNomorTelepon() { return nomorTelepon; }

// IMPLEMENTASI RESERVATION
Reservation::Reservation(int id, shared_ptr<Customer> customer, shared_ptr<Room> kamar,
                         string checkIn, string checkOut, int malam)
    : idReservasi(id), customer(customer), kamar(kamar),
      tanggalCheckIn(checkIn), tanggalCheckOut(checkOut), 
      jumlahMalam(malam), statusAktif(false), pembayaran(nullptr) {
    hitungTotalHarga();
}

void Reservation::hitungTotalHarga() {
    totalHarga = kamar->getHargaPerMalam() * jumlahMalam;
}

void Reservation::konfirmasiReservasi() {
    if (!kamar->cekKetersediaanTanggal(tanggalCheckIn, tanggalCheckOut)) {
        cout << "\n GAGAL! Kamar " << kamar->getNomorKamar() 
             << " sudah dipesan pada tanggal " << tanggalCheckIn 
             << " s/d " << tanggalCheckOut << endl;
        return;
    }
    
    kamar->tambahPemesananTanggal(tanggalCheckIn, tanggalCheckOut);
    statusAktif = true;
    customer->buatReservasi(shared_from_this());
    
    cout << "\n Reservasi ID " << idReservasi << " berhasil dikonfirmasi!\n";
    cout << "  Customer: " << customer->getNama() << endl;
    cout << "  Kamar: " << kamar->getNomorKamar() << " (" << kamar->getTipeKamar() << ")\n";
    cout << "  Tanggal: " << tanggalCheckIn << " s/d " << tanggalCheckOut << endl;
    cout << "  Total: Rp" << fixed << setprecision(0) << totalHarga << endl;
}

void Reservation::batalkanReservasi() {
    if (!statusAktif) {
        cout << "\n Reservasi ini sudah dibatalkan sebelumnya.\n";
        return;
    }
    
    kamar->hapusPemesananTanggal(tanggalCheckIn, tanggalCheckOut);
    statusAktif = false;
    
    cout << "\n Reservasi ID " << idReservasi << " berhasil dibatalkan!\n";
    cout << "  Customer: " << customer->getNama() << endl;
    cout << "  Kamar " << kamar->getNomorKamar() << " kembali tersedia.\n";
}

void Reservation::tampilkanDetailReservasi() {
    cout << "ID Reservasi  : " << idReservasi << endl;
    cout << "Customer      : " << customer->getNama() << endl;
    cout << "Kamar         : " << kamar->getNomorKamar() 
         << " (" << kamar->getTipeKamar() << ")" << endl;
    cout << "Check-in      : " << tanggalCheckIn << endl;
    cout << "Check-out     : " << tanggalCheckOut << endl;
    cout << "Jumlah Malam  : " << jumlahMalam << endl;
    cout << "Total Harga   : Rp" << fixed << setprecision(0) << totalHarga << endl;
    cout << "Status        : " << (statusAktif ? "AKTIF" : "DIBATALKAN") << endl;
    
    if (pembayaran) {
        cout << "Pembayaran    : " << (pembayaran->isSudahBayar() ? "LUNAS" : "BELUM BAYAR") << endl;
    } else {
        cout << "Pembayaran    : BELUM BAYAR" << endl;
    }
}

void Reservation::setPembayaran(shared_ptr<Payment> payment) {
    pembayaran = payment;
}

int Reservation::getIdReservasi() { return idReservasi; }
double Reservation::getTotalHarga() { return totalHarga; }
shared_ptr<Customer> Reservation::getCustomer() { return customer; }
shared_ptr<Room> Reservation::getKamar() { return kamar; }
string Reservation::getTanggalCheckIn() { return tanggalCheckIn; }
string Reservation::getTanggalCheckOut() { return tanggalCheckOut; }
bool Reservation::isStatusAktif() { return statusAktif; }
shared_ptr<Payment> Reservation::getPembayaran() { return pembayaran; }

// IMPLEMENTASI PAYMENT
Payment::Payment(int id, shared_ptr<Reservation> reservasi, double jumlah, string tanggal)
    : idPembayaran(id), reservasi(reservasi), jumlahDibayar(jumlah),
      tanggalPembayaran(tanggal), statusBayar(false) {}

void Payment::hitungTotalPembayaran() {
    jumlahDibayar = reservasi->getTotalHarga();
}

void Payment::prosesPembayaran(PaymentMethod* metode) {
    if (!metode) return;
    
    metodePembayaran = metode->getMethodName();

    cout << "\n========================================" << endl;
    cout << "       KONFIRMASI PEMBAYARAN" << endl;
    cout << "========================================" << endl;
    cout << "ID Pembayaran : " << idPembayaran << endl;
    cout << "ID Reservasi  : " << reservasi->getIdReservasi() << endl;
    cout << "Metode        : " << metodePembayaran << endl;
    cout << "Jumlah        : Rp" << fixed << setprecision(0) << jumlahDibayar << endl;

    metode->executePayment(jumlahDibayar);

    statusBayar = true;
    cout << "\n Pembayaran berhasil diproses!" << endl;
    cout << "========================================\n" << endl;
}

void Payment::prosesRefund() {
    cout << "\n--- Memproses Refund ---\n";
    cout << "Jumlah Refund: Rp" << fixed << setprecision(0) << jumlahDibayar << endl;
    cout << "Metode: " << metodePembayaran << endl;
    cout << " Refund berhasil diproses!\n";
}

void Payment::tampilkanBuktiPembayaran() {
    cout << "\n========== BUKTI PEMBAYARAN ==========\n";
    cout << "ID Pembayaran : " << idPembayaran << endl;
    cout << "ID Reservasi  : " << reservasi->getIdReservasi() << endl;
    cout << "Customer      : " << reservasi->getCustomer()->getNama() << endl;
    cout << "Jumlah Bayar  : Rp" << fixed << setprecision(0) << jumlahDibayar << endl;
    cout << "Tanggal       : " << tanggalPembayaran << endl;
    cout << "Metode        : " << metodePembayaran << endl;
    cout << "Status        : " << (statusBayar ? "LUNAS" : "BELUM BAYAR") << endl;
    cout << "======================================\n";
}

bool Payment::isSudahBayar() {
    return statusBayar;
}

// FUNGSI HELPER
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void tampilkanHeader(string judul) {
    cout << "\n==========================================================\n";
    cout << "   " << judul << "\n";
    cout << "==========================================================\n";
}

bool validasiTanggal(string tanggal) {
    // Format: DD-MM-YYYY
    if (tanggal.length() != 10) return false;
    if (tanggal[2] != '-' || tanggal[5] != '-') return false;
    
    int day = stoi(tanggal.substr(0, 2));
    int month = stoi(tanggal.substr(3, 2));
    int year = stoi(tanggal.substr(6, 4));
    
    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;
    if (year < 2025) return false;
    
    return true;
}

int hitungMalam(string checkIn, string checkOut) {
    // Simplified: asumsi format DD-MM-YYYY valid
    int dayIn = stoi(checkIn.substr(0, 2));
    int dayOut = stoi(checkOut.substr(0, 2));
    return dayOut - dayIn;
}

// FUNGSI MENU
void tampilkanMenuUtama() {
    cout << "\n";
    cout << "==========================================================\n";
    cout << "=       SISTEM RESERVASI HOTEL - MENU UTAMA              =\n";
    cout << "==========================================================\n";
    cout << "  1. Lihat Daftar Kamar\n";
    cout << "  2. Reservasi Kamar\n";
    cout << "  3. Lihat Semua Reservasi\n";
    cout << "  4. Batalkan Reservasi\n";
    cout << "  5. Proses Pembayaran\n";
    cout << "  6. Lihat Ringkasan Hotel\n";
    cout << "  7. Lihat Riwayat Customer\n";
    cout << "  0. Keluar\n";
    cout << "-----------------------------------------------------------\n";
    cout << "  Pilih menu: ";
}

void lihatDaftarKamar(shared_ptr<Hotel> hotel) {
    tampilkanHeader("DAFTAR KAMAR TERSEDIA");
    hotel->tampilkanSemuaKamar();
    pause();
}

void reservasiKamar(shared_ptr<Hotel> hotel) {
    tampilkanHeader("RESERVASI KAMAR BARU");
    
    // Input nama customer
    string namaCustomer, email, telepon;
    cout << "\n[INPUT CUSTOMER]\n";
    cout << "Nama Customer: ";
    cin.ignore();
    getline(cin, namaCustomer);
    cout << "Email: ";
    getline(cin, email);
    cout << "No. Telepon: ";
    getline(cin, telepon);
    
    // Buat customer baru
    auto customer = make_shared<Customer>(++globalCustomerCounter, namaCustomer, email, telepon);
    hotel->tambahCustomer(customer);
    
    cout << "\n Customer berhasil ditambahkan (ID: " << customer->getIdCustomer() << ")\n";
    
    // Tampilkan daftar kamar
    cout << "\n[PILIH KAMAR]\n";
    auto& daftarKamar = hotel->getDaftarKamar();
    
    // Group by tipe
    cout << "\nTipe Kamar Tersedia:\n";
    cout << "1. Standard (Rp 400.000/malam)\n";
    cout << "2. Deluxe (Rp 650.000/malam)\n";
    cout << "3. Suite (Rp 1.200.000/malam)\n";
    
    int pilihanTipe;
    cout << "\nPilih tipe kamar (1-3): ";
    cin >> pilihanTipe;
    
    // Tampilkan kamar sesuai tipe
    vector<shared_ptr<Room>> kamarTersedia;
    string tipeNama[] = {"", "Standard", "Deluxe", "Suite"};
    
    cout << "\nKamar " << tipeNama[pilihanTipe] << " yang tersedia:\n";
    for (auto& kamar : daftarKamar) {
        if (kamar->getTipeKamar() == tipeNama[pilihanTipe]) {
            cout << "  - Kamar " << kamar->getNomorKamar() 
                 << " (" << (kamar->getStatusTersedia() ? "Tersedia" : "Sedang dipesan") << ")\n";
            kamarTersedia.push_back(kamar);
        }
    }
    
    if (kamarTersedia.empty()) {
        cout << "\n Tidak ada kamar tersedia untuk tipe ini.\n";
        pause();
        return;
    }
    
    int nomorKamar;
    cout << "\nMasukkan nomor kamar: ";
    cin >> nomorKamar;
    
    // Cari kamar
    shared_ptr<Room> kamarDipilih = nullptr;
    for (auto& kamar : kamarTersedia) {
        if (kamar->getNomorKamar() == nomorKamar) {
            kamarDipilih = kamar;
            break;
        }
    }
    
    if (!kamarDipilih) {
        cout << "\n Nomor kamar tidak valid!\n";
        pause();
        return;
    }
    
    // Input tanggal
    string checkIn, checkOut;
    cout << "\n[INPUT TANGGAL]\n";
    cout << "Tanggal Check-in (DD-MM-YYYY): ";
    cin >> checkIn;
    cout << "Tanggal Check-out (DD-MM-YYYY): ";
    cin >> checkOut;
    
    // Validasi tanggal
    if (!validasiTanggal(checkIn) || !validasiTanggal(checkOut)) {
        cout << "\n Format tanggal tidak valid!\n";
        pause();
        return;
    }
    
    int jumlahMalam = hitungMalam(checkIn, checkOut);
    
    if (jumlahMalam <= 0) {
        cout << "\n Tanggal check-out harus setelah check-in!\n";
        pause();
        return;
    }
    
    // Cek ketersediaan
    if (!kamarDipilih->cekKetersediaanTanggal(checkIn, checkOut)) {
        cout << "\n GAGAL! Kamar " << nomorKamar 
             << " sudah dipesan pada tanggal tersebut.\n";
        cout << "\nSilakan pilih:\n";
        cout << "  - Kamar lain dari tipe yang sama\n";
        cout << "  - Tipe kamar berbeda\n";
        cout << "  - Tanggal berbeda\n";
        pause();
        return;
    }
    
    // Hitung total
    double total = kamarDipilih->getHargaPerMalam() * jumlahMalam;
    
    // Konfirmasi
    cout << "\n[KONFIRMASI RESERVASI]\n";
    cout << "Customer    : " << customer->getNama() << "\n";
    cout << "Kamar       : " << kamarDipilih->getNomorKamar() 
         << " (" << kamarDipilih->getTipeKamar() << ")\n";
    cout << "Check-in    : " << checkIn << "\n";
    cout << "Check-out   : " << checkOut << "\n";
    cout << "Jumlah Malam: " << jumlahMalam << " malam\n";
    cout << "Total Biaya : Rp" << fixed << setprecision(0) << total << "\n";
    cout << "\nLanjutkan reservasi? (y/n): ";
    
    char konfirmasi;
    cin >> konfirmasi;
    
    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        cout << "\n Reservasi dibatalkan.\n";
        pause();
        return;
    }
    
    // Buat reservasi
    auto reservasi = make_shared<Reservation>(++globalReservationCounter,
                                               customer, kamarDipilih,
                                               checkIn, checkOut, jumlahMalam);
    reservasi->konfirmasiReservasi();
    hotel->tambahReservasi(reservasi);
    
    // Trigger observer
    hotel->notifyViewers(reservasi->getIdReservasi(),
                          customer->getNama(),
                          kamarDipilih->getTipeKamar());
    
    pause();
}

void lihatSemuaReservasi(shared_ptr<Hotel> hotel) {
    tampilkanHeader("DAFTAR SEMUA RESERVASI");
    
    auto& daftarReservasi = hotel->getDaftarReservasi();
    
    if (daftarReservasi.empty()) {
        cout << "\nBelum ada reservasi.\n";
    } else {
        for (auto& res : daftarReservasi) {
            cout << "\n----------------------------------------------------\n";
            res->tampilkanDetailReservasi();
        }
    }
    
    pause();
}

void batalkanReservasi(shared_ptr<Hotel> hotel) {
    tampilkanHeader("BATALKAN RESERVASI");
    
    auto& daftarReservasi = hotel->getDaftarReservasi();
    
    if (daftarReservasi.empty()) {
        cout << "\nTidak ada reservasi untuk dibatalkan.\n";
        pause();
        return;
    }
    
    // Tampilkan daftar reservasi aktif
    cout << "\nReservasi Aktif:\n";
    bool adaAktif = false;
    for (auto& res : daftarReservasi) {
        if (res->isStatusAktif()) {
            cout << "  ID: " << res->getIdReservasi() 
                 << " | " << res->getCustomer()->getNama()
                 << " | Kamar " << res->getKamar()->getNomorKamar()
                 << " | " << res->getTanggalCheckIn() 
                 << " s/d " << res->getTanggalCheckOut() << "\n";
            adaAktif = true;
        }
    }
    
    if (!adaAktif) {
        cout << "\nTidak ada reservasi aktif.\n";
        pause();
        return;
    }
    
    int idReservasi;
    cout << "\nMasukkan ID Reservasi yang ingin dibatalkan: ";
    cin >> idReservasi;
    
    auto reservasi = hotel->cariReservasiById(idReservasi);
    
    if (!reservasi) {
        cout << "\n Reservasi dengan ID " << idReservasi << " tidak ditemukan!\n";
        pause();
        return;
    }
    
    if (!reservasi->isStatusAktif()) {
        cout << "\n Reservasi ini sudah dibatalkan sebelumnya!\n";
        pause();
        return;
    }
    
    // Konfirmasi
    cout << "\n[KONFIRMASI PEMBATALAN]\n";
    reservasi->tampilkanDetailReservasi();
    cout << "\nYakin ingin membatalkan? (y/n): ";
    
    char konfirmasi;
    cin >> konfirmasi;
    
    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        cout << "\n Pembatalan dibatalkan.\n";
        pause();
        return;
    }
    
    // Proses pembatalan
    reservasi->batalkanReservasi();
    hotel->notifyCancellation(reservasi->getIdReservasi(),
                               reservasi->getCustomer()->getNama());
    
    pause();
}

void prosesPembayaran(shared_ptr<Hotel> hotel) {
    tampilkanHeader("PROSES PEMBAYARAN");
    
    auto& daftarReservasi = hotel->getDaftarReservasi();
    
    // Tampilkan reservasi yang belum bayar
    cout << "\nReservasi yang belum dibayar:\n";
    bool adaBelumBayar = false;
    
    for (auto& res : daftarReservasi) {
        if (res->isStatusAktif() && (!res->getPembayaran() || !res->getPembayaran()->isSudahBayar())) {
            cout << "  ID: " << res->getIdReservasi()
                 << " | " << res->getCustomer()->getNama()
                 << " | Total: Rp" << fixed << setprecision(0) << res->getTotalHarga() << "\n";
            adaBelumBayar = true;
        }
    }
    
    if (!adaBelumBayar) {
        cout << "\nSemua reservasi sudah dibayar atau tidak ada reservasi aktif.\n";
        pause();
        return;
    }
    
    int idReservasi;
    cout << "\nMasukkan ID Reservasi: ";
    cin >> idReservasi;
    
    auto reservasi = hotel->cariReservasiById(idReservasi);
    
    if (!reservasi || !reservasi->isStatusAktif()) {
        cout << "\n Reservasi tidak valid!\n";
        pause();
        return;
    }
    
    // Pilih metode pembayaran
    cout << "\n[METODE PEMBAYARAN]\n";
    cout << "1. Transfer Bank\n";
    cout << "2. Kartu Kredit\n";
    cout << "3. Dompet Digital\n";
    cout << "4. Tunai\n";
    cout << "\nPilih metode (1-4): ";
    
    int pilihan;
    cin >> pilihan;
    
    PaymentMethod* metode = nullptr;
    TransferBankPayment transferBank;
    KartuKreditPayment kartuKredit;
    DompetDigitalPayment dompetDigital;
    TunaiPayment tunai;
    
    switch(pilihan) {
        case 1: metode = &transferBank; break;
        case 2: metode = &kartuKredit; break;
        case 3: metode = &dompetDigital; break;
        case 4: metode = &tunai; break;
        default:
            cout << "\n Pilihan tidak valid!\n";
            pause();
            return;
    }
    
    // Proses pembayaran
    auto payment = make_shared<Payment>(++globalPaymentCounter,
                                        reservasi,
                                        reservasi->getTotalHarga(),
                                        "22-12-2025");
    
    payment->prosesPembayaran(metode);
    reservasi->setPembayaran(payment);
    
    pause();
}

void lihatRingkasan(shared_ptr<Hotel> hotel) {
    hotel->tampilkanRingkasan();
    pause();
}

void lihatRiwayatCustomer(shared_ptr<Hotel> hotel) {
    tampilkanHeader("RIWAYAT CUSTOMER");
    
    auto& daftarCustomer = hotel->getDaftarCustomer();
    
    if (daftarCustomer.empty()) {
        cout << "\nBelum ada customer terdaftar.\n";
        pause();
        return;
    }
    
    cout << "\nDaftar Customer:\n";
    for (size_t i = 0; i < daftarCustomer.size(); i++) {
        cout << "  " << (i+1) << ". " << daftarCustomer[i]->getNama()
             << " (ID: " << daftarCustomer[i]->getIdCustomer() << ")\n";
    }
    
    int pilihan;
    cout << "\nPilih customer (1-" << daftarCustomer.size() << "): ";
    cin >> pilihan;
    
    if (pilihan < 1 || pilihan > (int)daftarCustomer.size()) {
        cout << "\n Pilihan tidak valid!\n";
        pause();
        return;
    }
    
    daftarCustomer[pilihan-1]->lihatRiwayatReservasi();
    pause();
}

// MAIN PROGRAM
int main() {
    // Setup awal
    tampilkanHeader("SISTEM RESERVASI HOTEL");
    
    cout << "\n[SETUP AWAL]\n";
    cout << "Membuat hotel dan data kamar...\n";
    
    auto hotel = make_shared<Hotel>("Hotel Punya AFIQQQ",
                                     "Jl. Jalan-jalan No. 123, Sleman",
                                     "0274-777-123");
    
    // Register observer
    EmailNotifier emailNotifier;
    hotel->registerViewer(&emailNotifier);
    
    // Tambah kamar
    auto standard1 = RoomFactory::buatKamar(1, 101, 400000);
    auto standard2 = RoomFactory::buatKamar(1, 102, 400000);
    auto deluxe1 = RoomFactory::buatKamar(2, 201, 650000);
    auto deluxe2 = RoomFactory::buatKamar(2, 202, 650000);
    auto suite1 = RoomFactory::buatKamar(3, 301, 1200000);
    auto suite2 = RoomFactory::buatKamar(3, 302, 1200000);
    
    hotel->tambahKamar(standard1);
    hotel->tambahKamar(standard2);
    hotel->tambahKamar(deluxe1);
    hotel->tambahKamar(deluxe2);
    hotel->tambahKamar(suite1);
    hotel->tambahKamar(suite2);
    
    cout << " Hotel '" << hotel->getNamaHotel() << "' siap digunakan!\n";
    cout << " Berhasil menambahkan 6 kamar (2 Standard, 2 Deluxe, 2 Suite)\n";
    
    pause();
    
    // Menu loop
    while (true) {
        clearScreen();
        tampilkanMenuUtama();
        
        int pilihan;
        cin >> pilihan;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n Input tidak valid!\n";
            pause();
            continue;
        }
        
        switch (pilihan) {
            case 1:
                lihatDaftarKamar(hotel);
                break;
            case 2:
                reservasiKamar(hotel);
                break;
            case 3:
                lihatSemuaReservasi(hotel);
                break;
            case 4:
                batalkanReservasi(hotel);
                break;
            case 5:
                prosesPembayaran(hotel);
                break;
            case 6:
                lihatRingkasan(hotel);
                break;
            case 7:
                lihatRiwayatCustomer(hotel);
                break;
            case 0:
                cout << "\n";
                cout << "======================================================\n";
                cout << "  Terima kasih telah menggunakan sistem kami!       \n";
                cout << "======================================================\n";
                return 0;
            default:
                cout << "\n Pilihan tidak valid!\n";
                pause();
        }
    }
    
    return 0;
}
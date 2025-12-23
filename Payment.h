#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
#include <memory>
#include "PaymentStrategy.h"

using namespace std;

class Reservation;

class Payment {
private:
    int idPembayaran;
    shared_ptr<Reservation> reservasi;
    double jumlahDibayar;
    string tanggalPembayaran;
    string metodePembayaran;
    bool statusBayar;

public:
    Payment(int id, shared_ptr<Reservation> reservasi, double jumlah,
            string tanggal);
    
    void hitungTotalPembayaran();
    void prosesPembayaran(PaymentMethod* metode);
    void prosesRefund();
    void tampilkanBuktiPembayaran();
    bool isSudahBayar();
};

#endif
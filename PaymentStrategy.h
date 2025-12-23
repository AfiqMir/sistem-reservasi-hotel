#ifndef PAYMENTSTRATEGY_H
#define PAYMENTSTRATEGY_H

#include <iostream>
#include <string>

using namespace std;

// Strategy Pattern untuk metode pembayaran
class PaymentMethod {
public:
    virtual ~PaymentMethod() {}
    virtual void executePayment(double amount) = 0;
    virtual string getMethodName() = 0;
};

class TransferBankPayment : public PaymentMethod {
public:
    void executePayment(double amount) override {
        cout << "   Menghubungkan ke Bank API..." << endl;
        cout << "   Transfer sebesar Rp" << amount << " berhasil diverifikasi." << endl;
    }
    string getMethodName() override { return "Transfer Bank"; }
};

class KartuKreditPayment : public PaymentMethod {
public:
    void executePayment(double amount) override {
        cout << "   Memvalidasi kartu kredit..." << endl;
        cout << "   Pembayaran Rp" << amount << " berhasil diproses." << endl;
    }
    string getMethodName() override { return "Kartu Kredit"; }
};

class DompetDigitalPayment : public PaymentMethod {
public:
    void executePayment(double amount) override {
        cout << "   Membuka aplikasi dompet digital..." << endl;
        cout << "   Saldo Rp" << amount << " berhasil dipotong." << endl;
    }
    string getMethodName() override { return "Dompet Digital"; }
};

class TunaiPayment : public PaymentMethod {
public:
    void executePayment(double amount) override {
        cout << "   Menerima pembayaran tunai sebesar Rp" << amount << endl;
    }
    string getMethodName() override { return "Tunai"; }
};

#endif
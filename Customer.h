#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
#include <memory>

using namespace std;

class Reservation;

class Customer {
private:
    int idCustomer;
    string nama;
    string email;
    string nomorTelepon;
    vector<shared_ptr<Reservation>> riwayatReservasi;

public:
    Customer(int id, string nama, string email, string telepon);
    void buatReservasi(shared_ptr<Reservation> reservasi);
    void lihatRiwayatReservasi();
    void updateProfil(string nama, string email, string telepon);
    vector<shared_ptr<Reservation>>& getRiwayatReservasi();
    
    int getIdCustomer();
    string getNama();
    string getEmail();
    string getNomorTelepon();
};

#endif
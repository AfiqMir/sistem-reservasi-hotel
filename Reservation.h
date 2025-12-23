#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <memory>

using namespace std;

class Customer;
class Room;
class Payment;

class Reservation : public enable_shared_from_this<Reservation> {
private:
    int idReservasi;
    shared_ptr<Customer> customer;
    shared_ptr<Room> kamar;
    string tanggalCheckIn;
    string tanggalCheckOut;
    int jumlahMalam;
    double totalHarga;
    bool statusAktif;
    shared_ptr<Payment> pembayaran;

public:
    Reservation(int id, shared_ptr<Customer> customer, shared_ptr<Room> kamar,
                string checkIn, string checkOut, int malam);
    
    void hitungTotalHarga();
    void konfirmasiReservasi();
    void batalkanReservasi();
    void tampilkanDetailReservasi();
    void setPembayaran(shared_ptr<Payment> payment);
    
    int getIdReservasi();
    double getTotalHarga();
    shared_ptr<Customer> getCustomer();
    shared_ptr<Room> getKamar();
    string getTanggalCheckIn();
    string getTanggalCheckOut();
    bool isStatusAktif();
    shared_ptr<Payment> getPembayaran();
};

#endif
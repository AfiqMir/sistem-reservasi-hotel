#ifndef HOTEL_H
#define HOTEL_H

#include <string>
#include <vector>
#include <memory>
#include "Viewer.h"

using namespace std;

class Room;
class Customer;
class Reservation;

class Hotel {
private:
    string namaHotel;
    string alamat;
    string nomorTelepon;
    vector<shared_ptr<Room>> daftarKamar;
    vector<shared_ptr<Customer>> daftarCustomer;
    vector<shared_ptr<Reservation>> daftarReservasi;
    vector<ReservationViewer*> viewers;

public:
    Hotel(string nama, string alamat, string telepon);
    void tambahKamar(shared_ptr<Room> kamar);
    void hapusKamar(int nomorKamar);
    void tampilkanSemuaKamar();
    void tambahCustomer(shared_ptr<Customer> customer);
    void tambahReservasi(shared_ptr<Reservation> reservasi);
    void tampilkanRingkasan();
    
    // Observer pattern methods
    void registerViewer(ReservationViewer* viewer);
    void notifyViewers(int reservationId, string customerName, string roomType);
    void notifyCancellation(int reservationId, string customerName);
    
    vector<shared_ptr<Room>>& getDaftarKamar();
    vector<shared_ptr<Customer>>& getDaftarCustomer();
    vector<shared_ptr<Reservation>>& getDaftarReservasi();
    string getNamaHotel();
    shared_ptr<Reservation> cariReservasiById(int id);
};

#endif
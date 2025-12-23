#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <vector>
using namespace std;

class Room {
protected:
    int nomorKamar;
    string tipeKamar;
    double hargaPerMalam;
    bool statusTersedia;
    int kapasitasOrang;
    vector<pair<string, string>> tanggalDipesan;

public:
    Room(int nomor, string tipe, double harga, int kapasitas);
    virtual ~Room() {}
    
    void cekKetersediaan();
    void pesanKamar();
    virtual void tampilkanInfo() = 0;
    virtual void tampilkanFasilitas() = 0;
    void ubahStatusKetersediaan(bool status);
    bool cekKetersediaanTanggal(string checkIn, string checkOut);
    void tambahPemesananTanggal(string checkIn, string checkOut);
    void hapusPemesananTanggal(string checkIn, string checkOut);
    
    int getNomorKamar();
    string getTipeKamar();
    double getHargaPerMalam();
    bool getStatusTersedia();
    int getKapasitas();
};

#endif
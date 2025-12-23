#ifndef ROOMBUILDER_H
#define ROOMBUILDER_H

#include "SingleRoom.h"
#include "DoubleRoom.h"
#include "SuiteRoom.h"
#include <memory>

using namespace std;

class RoomFactory {
public:
    static shared_ptr<Room> buatKamar(int tipe, int nomor, double harga) {
        switch(tipe) {
            case 1: return make_shared<SingleRoom>(nomor, harga);
            case 2: return make_shared<DoubleRoom>(nomor, harga);
            case 3: return make_shared<SuiteRoom>(nomor, harga);
            default: return nullptr;
        }
    }
};

#endif
#ifndef SINGLEROOM_H
#define SINGLEROOM_H

#include "Room.h"

class SingleRoom : public Room {
public:
    SingleRoom(int nomor, double harga);
    void tampilkanInfo() override;
    void tampilkanFasilitas() override;
};

#endif
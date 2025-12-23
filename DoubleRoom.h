#ifndef DOUBLEROOM_H
#define DOUBLEROOM_H

#include "Room.h"

class DoubleRoom : public Room {
public:
    DoubleRoom(int nomor, double harga);
    void tampilkanInfo() override;
    void tampilkanFasilitas() override;
};

#endif
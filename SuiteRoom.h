#ifndef SUITEROOM_H
#define SUITEROOM_H

#include "Room.h"

class SuiteRoom : public Room {
private:
    bool balkon;

public:
    SuiteRoom(int nomor, double harga, bool balkon = true);
    void tampilkanInfo() override;
    void tampilkanFasilitas() override;
};

#endif
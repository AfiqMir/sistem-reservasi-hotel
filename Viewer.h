#ifndef VIEWER_H
#define VIEWER_H

#include <string>
#include <iostream>

using namespace std;

// Interface Observer untuk notification system
class ReservationViewer {
public:
    virtual ~ReservationViewer() {}
    virtual void notifyReservationCreated(int reservationId, string customerName, string roomType) = 0;
    virtual void notifyReservationCancelled(int reservationId, string customerName) = 0;
};

// Concrete Observer: Email Notification
class EmailNotifier : public ReservationViewer {
public:
    void notifyReservationCreated(int reservationId, string customerName, string roomType) override {
        cout << "\n[EMAIL] Halo " << customerName 
             << ", reservasi Anda untuk kamar " << roomType 
             << " (ID: " << reservationId << ") telah dikonfirmasi!" << endl;
    }
    
    void notifyReservationCancelled(int reservationId, string customerName) override {
        cout << "\n[EMAIL] Halo " << customerName 
             << ", reservasi ID " << reservationId 
             << " telah dibatalkan." << endl;
    }
};

#endif
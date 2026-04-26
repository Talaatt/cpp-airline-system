#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

class Reservation {
private:
    std::string reservationId;
    std::string passengerId;
    std::string flightNumber;
    std::string seatNumber;
    std::string paymentMethod;
    std::string paymentDetails;
    double totalCost;

public:
    Reservation(const std::string& resId, const std::string& passId, const std::string& flightNum, const std::string& seat, const std::string& payMethod, const std::string& payDetails, double cost)
        : reservationId(resId), passengerId(passId), flightNumber(flightNum), seatNumber(seat), paymentMethod(payMethod), paymentDetails(payDetails), totalCost(cost) {}

    void displayReservationDetails() const;
    std::string getReservationId() const { return reservationId; }
    std::string getPassengerId() const { return passengerId; }
    std::string getFlightNumber() const { return flightNumber; }
    std::string getSeatNumber() const { return seatNumber; }
    std::string getPaymentMethod() const { return paymentMethod; }
    std::string getPaymentDetails() const { return paymentDetails; }
    double getTotalCost() const { return totalCost; }

    static void saveReservationsToFile(const std::string& filename, const std::vector<Reservation>& reservations);
    static std::vector<Reservation> loadReservationsFromFile(const std::string& filename);
};

#endif
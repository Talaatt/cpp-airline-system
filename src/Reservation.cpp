#include "User.h"
#include "Flight.h"
#include "Reservation.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

void Reservation::displayReservationDetails() const {
    std::cout << "Reservation ID: " << reservationId << "\n";
    std::cout << "Passenger ID: " << passengerId << "\n";
    std::cout << "Flight Number: " << flightNumber << "\n";
    std::cout << "Seat Number: " << seatNumber << "\n";
    std::cout << "Payment Method: " << paymentMethod << "\n";
    std::cout << "Total Cost: $" << totalCost << "\n";
}

void Reservation::saveReservationsToFile(const std::string& filename, const std::vector<Reservation>& reservations) {
    // Create the 'data' directory if it doesn't exist
    if (!std::experimental::filesystem::exists("data")) {
        std::experimental::filesystem::create_directory("data");
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for writing.\n";
        std::cerr << "Please ensure the 'data' folder exists and the program has write permissions.\n";
        return;
    }

    for (const auto& reservation : reservations) {
        file << reservation.reservationId << "," << reservation.passengerId << "," << reservation.flightNumber << ","
             << reservation.seatNumber << "," << reservation.paymentMethod << "," << reservation.paymentDetails << ","
             << reservation.totalCost << "\n";
    }
    file.close();
}

std::vector<Reservation> Reservation::loadReservationsFromFile(const std::string& filename) {
    std::vector<Reservation> reservations;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for reading.\n";
        return reservations;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string reservationId, passengerId, flightNumber, seatNumber, paymentMethod, paymentDetails;
        double totalCost;
        std::getline(ss, reservationId, ',');
        std::getline(ss, passengerId, ',');
        std::getline(ss, flightNumber, ',');
        std::getline(ss, seatNumber, ',');
        std::getline(ss, paymentMethod, ',');
        std::getline(ss, paymentDetails, ',');
        ss >> totalCost;

        reservations.push_back(Reservation(reservationId, passengerId, flightNumber, seatNumber, paymentMethod, paymentDetails, totalCost));
    }
    file.close();
    return reservations;
}
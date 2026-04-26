#include "User.h"
#include "Flight.h"
#include "Reservation.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

void Flight::displayFlightDetails() const {
    std::cout << "Flight Number: " << flightNumber << "\n";
    std::cout << "Origin: " << origin << "\n";
    std::cout << "Destination: " << destination << "\n";
    std::cout << "Departure: " << departureTime << "\n";
    std::cout << "Arrival: " << arrivalTime << "\n";
    std::cout << "Aircraft: " << aircraftType << "\n";
    std::cout << "Seats: " << totalSeats << "\n";
    std::cout << "Status: " << status << "\n";
}

void Flight::saveFlightsToFile(const std::string& filename, const std::vector<Flight>& flights) {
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

    for (const auto& flight : flights) {
        file << flight.getFlightNumber() << "," << flight.origin << "," << flight.destination << ","
             << flight.departureTime << "," << flight.arrivalTime << "," << flight.aircraftType << ","
             << flight.totalSeats << "," << flight.status << "\n";
    }
    file.close();
}

std::vector<Flight> Flight::loadFlightsFromFile(const std::string& filename) {
    std::vector<Flight> flights;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for reading.\n";
        return flights;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string flightNumber, origin, destination, departureTime, arrivalTime, aircraftType, status;
        int totalSeats;
        std::getline(ss, flightNumber, ',');
        std::getline(ss, origin, ',');
        std::getline(ss, destination, ',');
        std::getline(ss, departureTime, ',');
        std::getline(ss, arrivalTime, ',');
        std::getline(ss, aircraftType, ',');
        ss >> totalSeats;
        ss.ignore(); // Ignore the comma
        std::getline(ss, status, ',');

        flights.push_back(Flight(flightNumber, origin, destination, departureTime, arrivalTime, aircraftType, totalSeats, status));
    }
    file.close();
    return flights;
}
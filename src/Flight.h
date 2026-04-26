#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

class Flight {
private:
    std::string flightNumber;
    std::string origin;
    std::string destination;
    std::string departureTime;
    std::string arrivalTime;
    std::string aircraftType;
    int totalSeats;
    std::string status;

public:
    Flight(const std::string& num, const std::string& org, const std::string& dest, const std::string& dep, const std::string& arr, const std::string& type, int seats, const std::string& stat)
        : flightNumber(num), origin(org), destination(dest), departureTime(dep), arrivalTime(arr), aircraftType(type), totalSeats(seats), status(stat) {}

    void displayFlightDetails() const;
    std::string getFlightNumber() const { return flightNumber; }
    std::string getOrigin() const { return origin; }
    std::string getDestination() const { return destination; }
    std::string getDepartureTime() const { return departureTime; }
    std::string getArrivalTime() const { return arrivalTime; }
    std::string getAircraftType() const { return aircraftType; }
    int getTotalSeats() const { return totalSeats; }
    std::string getStatus() const { return status; }

    static void saveFlightsToFile(const std::string& filename, const std::vector<Flight>& flights);
    static std::vector<Flight> loadFlightsFromFile(const std::string& filename);
};

#endif
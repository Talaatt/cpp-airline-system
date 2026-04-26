#include "User.h"
#include "Flight.h"
#include "Reservation.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

// Declare global vectors for flights and reservations
std::vector<Flight> flights; // Global flights vector
std::vector<Reservation> reservations; // Global reservations vector

void Administrator::displayMenu() {
    int choice;
    while (true) { // Keep displaying the menu until user chooses to log out
        std::cout << "--- Administrator Menu ---\n";
        std::cout << "1. Manage Flights\n";
        std::cout << "2. Manage Aircraft\n";
        std::cout << "3. Manage Users\n";
        std::cout << "4. Generate Reports\n";
        std::cout << "5. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                manageFlights();  // Manage flights function
                break;
            case 2:
                std::cout << "Manage Aircraft selected\n";
                break;
            case 3:
                std::cout << "Manage Users selected\n";
                break;
            case 4:
                generateReports();  // Generate reports function
                break;
            case 5:
                std::cout << "Logging out...\n";
                return; // Exit the menu and log out
            default:
                std::cout << "Invalid choice, please try again.\n";
                break;
        }
    }
}

void Administrator::manageFlights() {
    int flightChoice;
    while (true) {
        std::cout << "--- Manage Flights ---\n";
        std::cout << "1. Add New Flight\n";
        std::cout << "2. Update Existing Flight\n";
        std::cout << "3. Remove Flight\n";
        std::cout << "4. View All Flights\n";
        std::cout << "5. Back to Main Menu\n";
        std::cout << "Enter choice: ";
        std::cin >> flightChoice;

        switch (flightChoice) {
            case 1: {
                std::string flightNumber, origin, destination, departureTime, arrivalTime, aircraftType, status;
                int totalSeats;
                std::cout << "--- Add New Flight ---\n";
                std::cout << "Enter Flight Number: ";
                std::cin >> flightNumber;
                std::cout << "Enter Origin: ";
                std::cin >> origin;
                std::cout << "Enter Destination: ";
                std::cin >> destination;
                std::cout << "Enter Departure Date and Time (YYYY-MM-DD HH:MM): ";
                std::cin >> departureTime;
                std::cout << "Enter Arrival Date and Time (YYYY-MM-DD HH:MM): ";
                std::cin >> arrivalTime;
                std::cout << "Enter Aircraft Type: ";
                std::cin >> aircraftType;
                std::cout << "Enter Total Seats: ";
                std::cin >> totalSeats;
                std::cout << "Enter Status (Scheduled/Delayed/Canceled): ";
                std::cin >> status;

                Flight newFlight(flightNumber, origin, destination, departureTime, arrivalTime, aircraftType, totalSeats, status);
                flights.push_back(newFlight); // Add the new flight to the global flights vector
                std::cout << "Flight " << flightNumber << " has been successfully added to the schedule.\n";
                break;
            }
            case 2: {
                std::string flightNumber;
                std::cout << "--- Update Existing Flight ---\n";
                std::cout << "Enter Flight Number to Update: ";
                std::cin >> flightNumber;

                int updateChoice;
                std::cout << "Select information to update:\n";
                std::cout << "1. Flight Details\n";
                std::cout << "2. Crew Assignments\n";
                std::cout << "3. Status\n";
                std::cout << "4. Back to Manage Flights\n";
                std::cout << "Enter choice: ";
                std::cin >> updateChoice;

                if (updateChoice == 2) {
                    std::cout << "--- Crew Assignments ---\n";
                    std::cout << "Available Pilots:\n";
                    std::cout << "1. Pilot ID: PL001 - Captain Sarah Connor\n";
                    std::cout << "2. Pilot ID: PL002 - Captain James Kirk\n";
                    std::string pilotID;
                    std::cout << "Select Pilot by ID: ";
                    std::cin >> pilotID;

                    std::cout << "Available Flight Attendants:\n";
                    std::cout << "1. FA001 - Emma Watson\n";
                    std::cout << "2. FA002 - John Cena\n";
                    std::string flightAttendantID;
                    std::cout << "Select Flight Attendant by ID: ";
                    std::cin >> flightAttendantID;

                    std::cout << "Crew assigned successfully to Flight " << flightNumber << ".\n";
                }
                break;
            }
            case 3:
                std::cout << "Remove Flight selected\n";
                break;
            case 4:
                std::cout << "View All Flights selected\n";
                break;
            case 5:
                return; // Exit the manage flights menu
            default:
                std::cout << "Invalid choice, please try again.\n";
                break;
        }
    }
}

void Administrator::generateReports() {
    int reportChoice;
    std::cout << "--- Generate Reports ---\n";
    std::cout << "1. Operational Reports\n";
    std::cout << "2. Maintenance Reports\n";
    std::cout << "3. User Activity Reports\n";
    std::cout << "4. Back to Main Menu\n";
    std::cout << "Enter choice: ";
    std::cin >> reportChoice;

    switch (reportChoice) {
        case 1: {
            std::string monthYear;
            std::cout << "--- Operational Reports ---\n";
            std::cout << "Enter Month and Year for Report (MM-YYYY): ";
            std::cin >> monthYear;

            std::cout << "Generating Operational Report for " << monthYear << "...\n";
            std::cout << "Report Summary:\n";
            std::cout << "- Total Flights Scheduled: 150\n";
            std::cout << "- Flights Completed: 145\n";
            std::cout << "- Flights Delayed: 3\n";
            std::cout << "- Flights Canceled: 2\n";
            std::cout << "- Total Reservations Made: 10,500\n";
            std::cout << "- Total Revenue: $3,675,000.00\n";
            std::cout << "Detailed Flight Performance:\n";
            std::cout << "1. Flight AA123: On Time (120 Bookings, $42,000)\n";
            std::cout << "2. Flight BA456: Delayed (80 Bookings, $20,000)\n";
            break;
        }
        case 2:
            std::cout << "Maintenance Reports selected\n";
            break;
        case 3:
            std::cout << "User Activity Reports selected\n";
            break;
        case 4:
            return; // Back to main menu
        default:
            std::cout << "Invalid choice, please try again.\n";
            break;
    }
}

void BookingAgent::bookFlight() {
    std::string passengerID, flightNumber, seatNumber, paymentMethod, paymentDetails;
    std::cout << "--- Book a Flight ---\n";
    std::cout << "Enter Passenger ID: ";
    std::cin >> passengerID;
    std::cout << "Enter Flight Number: ";
    std::cin >> flightNumber;
    std::cout << "Enter Seat Number (e.g., 12A): ";
    std::cin >> seatNumber;
    std::cout << "Enter Payment Method (Credit Card/Cash/PayPal): ";
    std::cin >> paymentMethod;
    std::cout << "Enter Payment Details: ";
    std::cin >> paymentDetails;

    // Check if the seat is available
    bool seatAvailable = true; // Assume seat is available for now
    for (const auto& reservation : reservations) {
        if (reservation.getFlightNumber() == flightNumber && reservation.getSeatNumber() == seatNumber) {
            seatAvailable = false;
            break;
        }
    }

    if (seatAvailable) {
        // Create a new reservation
        std::string reservationId = "R" + std::to_string(rand() % 1000); // Generate a random reservation ID
        double totalCost = 350.00; // Assume a fixed cost for now
        Reservation newReservation(reservationId, passengerID, flightNumber, seatNumber, paymentMethod, paymentDetails, totalCost);
        reservations.push_back(newReservation); // Add the new reservation to the global reservations vector
        std::cout << "Booking successful!\n";
        std::cout << "Reservation ID: " << reservationId << "\n";
        std::cout << "Passenger: John Doe\n"; // Assume passenger name is known
        std::cout << "Flight: " << flightNumber << " from New York (JFK) to Los Angeles (LAX)\n";
        std::cout << "Seat: " << seatNumber << "\n";
        std::cout << "Total Cost: $" << totalCost << "\n";
        std::cout << "Payment Method: " << paymentMethod << "\n";
    } else {
        std::cout << "Error: Seat " << seatNumber << " on Flight " << flightNumber << " is already occupied. Please choose a different seat.\n";
    }
}

void BookingAgent::cancelReservation() {
    std::string reservationID;
    std::cout << "--- Cancel Reservation ---\n";
    std::cout << "Enter Reservation ID: ";
    std::cin >> reservationID;

    std::string confirmation;
    std::cout << "Are you sure you want to cancel Reservation ID " << reservationID << "? (yes/no): ";
    std::cin >> confirmation;

    if (confirmation == "yes") {
        // Find the reservation and remove it
        for (auto it = reservations.begin(); it != reservations.end(); ++it) {
            if (it->getReservationId() == reservationID) {
                std::cout << "Processing refund to PayPal account: " << it->getPaymentDetails() << "\n";
                std::cout << "Reservation " << reservationID << " has been successfully canceled.\n";
                std::cout << "Refund Amount: $" << it->getTotalCost() << " has been credited to your PayPal account.\n";
                reservations.erase(it);
                break;
            }
        }
    } else {
        std::cout << "Cancellation aborted.\n";
    }
}

void BookingAgent::displayMenu() {
    int choice;
    while (true) {
        std::cout << "--- Booking Agent Menu ---\n";
        std::cout << "1. Search Flights\n";
        std::cout << "2. Book a Flight\n";
        std::cout << "3. Modify Reservation\n";
        std::cout << "4. Cancel Reservation\n";
        std::cout << "5. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Searching flights...\n";
                break;
            case 2:
                bookFlight();  // Book a flight functionality
                break;
            case 3:
                std::cout << "Modifying reservation...\n";
                break;
            case 4:
                cancelReservation();  // Cancel reservation functionality
                break;
            case 5:
                std::cout << "Logging out...\n";
                return; // Exit the menu and log out
            default:
                std::cout << "Invalid choice, please try again.\n";
                break;
        }
    }
}

void Passenger::displayMenu() {
    int choice;
    while (true) {
        std::cout << "--- Passenger Menu ---\n";
        std::cout << "1. Search Flights\n";
        std::cout << "2. View My Reservations\n";
        std::cout << "3. Check-In\n";
        std::cout << "4. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                searchFlights();  // Search flights functionality
                break;
            case 2:
                viewReservations();  // View reservations functionality
                break;
            case 3:
                checkIn();  // Check-in functionality
                break;
            case 4:
                std::cout << "Logging out...\n";
                return; // Exit the menu and log out
            default:
                std::cout << "Invalid choice, please try again.\n";
                break;
        }
    }
}

void Passenger::searchFlights() {
    std::string origin, destination, date;
    std::cout << "--- Search Flights ---\n";
    std::cout << "Enter Origin: ";
    std::cin >> origin;
    std::cout << "Enter Destination: ";
    std::cin >> destination;
    std::cout << "Enter Departure Date (YYYY-MM-DD): ";
    std::cin >> date;

    // Display available flights (this would be handled by a flight search function)
    std::cout << "Available Flights:\n";
    for (const auto& flight : flights) {
        if (flight.getOrigin() == origin && flight.getDestination() == destination && flight.getDepartureTime().substr(0, 10) == date) {
            std::cout << "Flight Number: " << flight.getFlightNumber() << "\n";
            std::cout << "Departure: " << flight.getDepartureTime() << "\n";
            std::cout << "Arrival: " << flight.getArrivalTime() << "\n";
            std::cout << "Aircraft: " << flight.getAircraftType() << "\n";
            std::cout << "Available Seats: " << flight.getTotalSeats() << "\n";
            std::cout << "Price: $" << 250.00 << "\n"; // Assume a fixed price for now
        }
    }

    std::string flightNumber;
    std::cout << "Enter the Flight Number you wish to book (or '0' to cancel): ";
    std::cin >> flightNumber;

    if (flightNumber != "0") {
        std::string seatNumber, paymentMethod, paymentDetails;
        std::cout << "Enter Seat Number (e.g., 14C): ";
        std::cin >> seatNumber;
        std::cout << "Enter Payment Method (Credit Card/Cash/PayPal): ";
        std::cin >> paymentMethod;
        std::cout << "Enter Payment Details: ";
        std::cin >> paymentDetails;

        // Check if the seat is available
        bool seatAvailable = true; // Assume seat is available for now
        for (const auto& reservation : reservations) {
            if (reservation.getFlightNumber() == flightNumber && reservation.getSeatNumber() == seatNumber) {
                seatAvailable = false;
                break;
            }
        }

        if (seatAvailable) {
            // Create a new reservation
            std::string reservationId = "R" + std::to_string(rand() % 1000); // Generate a random reservation ID
            double totalCost = 250.00; // Assume a fixed cost for now
            Reservation newReservation(reservationId, getUsername(), flightNumber, seatNumber, paymentMethod, paymentDetails, totalCost);
            reservations.push_back(newReservation); // Add the new reservation to the global reservations vector
            std::cout << "Booking successful!\n";
            std::cout << "Reservation ID: " << reservationId << "\n";
            std::cout << "Flight: " << flightNumber << " from " << origin << " to " << destination << "\n";
            std::cout << "Seat: " << seatNumber << "\n";
            std::cout << "Total Cost: $" << totalCost << "\n";
            std::cout << "Payment Method: " << paymentMethod << "\n";
        } else {
            std::cout << "Error: Seat " << seatNumber << " on Flight " << flightNumber << " is already occupied. Please choose a different seat.\n";
        }
    }
}

void Passenger::viewReservations() {
    std::cout << "--- My Reservations ---\n";
    std::cout << "Fetching reservations for Passenger " << getUsername() << "...\n";

    for (const auto& reservation : reservations) {
        if (reservation.getPassengerId() == getUsername()) {
            std::cout << "Reservation ID: " << reservation.getReservationId() << "\n";
            std::cout << "Flight: " << reservation.getFlightNumber() << "\n";
            std::cout << "Seat: " << reservation.getSeatNumber() << "\n";
            std::cout << "Status: Confirmed\n"; // Assume status is confirmed
        }
    }
}

void Passenger::checkIn() {
    std::string reservationID;
    std::cout << "--- Check-In ---\n";
    std::cout << "Enter Reservation ID: ";
    std::cin >> reservationID;

    // Simulate check-in and display boarding pass
    std::cout << "Check-In successful!\n";
    std::cout << "Boarding Pass:\n";
    std::cout << "-----------------------------\n";
    std::cout << "Reservation ID: " << reservationID << "\n";
    std::cout << "Passenger: Mike Smith\n"; // Assume passenger name is known
    std::cout << "Flight: BA456\n"; // Assume flight details are known
    std::cout << "Origin: Chicago (ORD)\n";
    std::cout << "Destination: Miami (MIA)\n";
    std::cout << "Departure: 2023-12-20 09:00\n";
    std::cout << "Seat: 22A\n";
    std::cout << "Gate: B12\n";
    std::cout << "Boarding Time: 07:30\n";
    std::cout << "-----------------------------\n";
}

void User::saveUsersToFile(const std::string& filename, const std::vector<User*>& users) {
    // Create the 'data' directory if it doesn't exist
    if (!std::experimental::filesystem::exists("data")) {
        std::experimental::filesystem::create_directory("data");
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for writing.\n";
        return;
    }

    for (const auto& user : users) {
        file << user->getUsername() << "," << user->getPassword() << "," << user->getRole() << "\n";
    }
    file.close();
}

std::vector<User*> User::loadUsersFromFile(const std::string& filename) {
    std::vector<User*> users;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for reading.\n";
        return users;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string username, password, role;
        std::getline(ss, username, ',');
        std::getline(ss, password, ',');
        std::getline(ss, role, ',');

        if (role == "Administrator") {
            users.push_back(new Administrator(username, password));
        } else if (role == "BookingAgent") {
            users.push_back(new BookingAgent(username, password));
        } else if (role == "Passenger") {
            users.push_back(new Passenger(username, password));
        }
    }
    file.close();
    return users;
}
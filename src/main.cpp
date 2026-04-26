#include "User.h"
#include "Flight.h"
#include "Reservation.h"
#include <iostream>
#include <vector>
#include <experimental/filesystem> // For directory creation in GCC 7.3

int main() {
    try {
        // Create the 'data' directory if it doesn't exist
        if (!std::experimental::filesystem::exists("data")) {
            std::experimental::filesystem::create_directory("data");
        }

        // Load users from file
        std::vector<User*> users = User::loadUsersFromFile("data/users.csv");

        // Load flights from file
        std::vector<Flight> flights = Flight::loadFlightsFromFile("data/flights.csv");

        // Load reservations from file
        std::vector<Reservation> reservations = Reservation::loadReservationsFromFile("data/reservations.csv");

        // Simulated login
        std::string username, password;
        std::cout << "Welcome to Airline Reservation and Management System\n";
        std::cout << "Please select your role:\n";
        std::cout << "1. Administrator\n";
        std::cout << "2. Booking Agent\n";
        std::cout << "3. Passenger\n";
        std::cout << "Enter choice: ";
        int roleChoice;
        std::cin >> roleChoice;

        std::cout << "--- Login ---\n";
        std::cout << "Username: ";
        std::cin >> username;
        std::cout << "Password: ";
        std::cin >> password;

        User* loggedInUser = nullptr;
        for (const auto& user : users) {
            if (user->getUsername() == username && user->getPassword() == password) {
                loggedInUser = user;
                break;
            }
        }

        if (loggedInUser) {
            // Based on user role, display the appropriate menu
            switch (roleChoice) {
                case 1:
                    loggedInUser->displayMenu(); // Administrator menu
                    break;
                case 2:
                    loggedInUser->displayMenu(); // Booking Agent menu
                    break;
                case 3:
                    loggedInUser->displayMenu(); // Passenger menu
                    break;
                default:
                    std::cout << "Invalid role selected.\n";
                    break;
            }
        } else {
            std::cout << "Login failed. Invalid username or password.\n";
        }

        // Save data back to files before exiting
        User::saveUsersToFile("data/users.csv", users);
        Flight::saveFlightsToFile("data/flights.csv", flights);
        Reservation::saveReservationsToFile("data/reservations.csv", reservations);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}
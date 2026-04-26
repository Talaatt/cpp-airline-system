#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <experimental/filesystem> // For directory creation in GCC 7.3

class User {
protected:
    std::string username;
    std::string password;
    std::string role;

    public:
    User(const std::string& uname, const std::string& pwd, const std::string& r)
        : username(uname), password(pwd), role(r) {}

    virtual void displayMenu() = 0; // Pure virtual function for role-specific menus
    std::string getUsername() const { return username; }
    std::string getPassword() const { return password; }
    std::string getRole() const { return role; }

    static void saveUsersToFile(const std::string& filename, const std::vector<User*>& users);
    static std::vector<User*> loadUsersFromFile(const std::string& filename);
};

class Administrator : public User {
    public:
        Administrator(const std::string& uname, const std::string& pwd)
            : User(uname, pwd, "Administrator") {}
    
        void displayMenu() override;
        void manageFlights();  // Add/manage flight functionality
        void generateReports(); // Generate reports functionality
    };

class BookingAgent : public User {
    public:
        BookingAgent(const std::string& uname, const std::string& pwd)
            : User(uname, pwd, "BookingAgent") {}
    
        void displayMenu() override; // Implement the pure virtual function
        void bookFlight();  // Book a flight functionality
        void cancelReservation();  // Cancel reservation functionality
    };
    

    class Passenger : public User {
        public:
            Passenger(const std::string& uname, const std::string& pwd)
                : User(uname, pwd, "Passenger") {}
        
            void displayMenu() override;
            void searchFlights();  // Search flights functionality
            void checkIn();  // Check-in functionality
            void viewReservations();  // View reservations functionality
        };
        
        #endif

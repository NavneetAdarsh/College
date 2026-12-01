#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Abstract Base Class (Abstraction & Encapsulation)
class Vehicle {
protected:
    string vehicleID;
    string model;
    double dailyRate;
    bool isAvailable;

public:
    Vehicle(string id, string m, double rate)
        : vehicleID(id), model(m), dailyRate(rate), isAvailable(true) {}

    string getID() const { return vehicleID; }
    bool available() const { return isAvailable; }
    void setAvailability(bool status) { isAvailable = status; }

    // Pure virtual functions for Polymorphism
    virtual double calculateRent(int days) const = 0;
    virtual void display() const = 0;

    virtual ~Vehicle() {}
};

// Derived Class 1: Car (Inheritance)
class Car : public Vehicle {
private:
    int seats;

public:
    Car(string id, string m, double rate, int s)
        : Vehicle(id, m, rate), seats(s) {}

    double calculateRent(int days) const override {
        return dailyRate * days; // Flat daily rate
    }

    void display() const override {
        cout << "[Car]  ID: " << vehicleID << " | Model: " << model
             << " | Seats: " << seats << " | Rate: Rs." << dailyRate << "/day"
             << " | Status: " << (isAvailable ? "Available" : "Rented") << endl;
    }
};

// Derived Class 2: Bike (Inheritance)
class Bike : public Vehicle {
private:
    int engineCC;

public:
    Bike(string id, string m, double rate, int cc)
        : Vehicle(id, m, rate), engineCC(cc) {}

    double calculateRent(int days) const override {
        return (dailyRate * days) + 100.0; // Includes Rs.100 helmet/gear fee
    }

    void display() const override {
        cout << "[Bike] ID: " << vehicleID << " | Model: " << model
             << " | Engine: " << engineCC << "cc | Rate: Rs." << dailyRate << "/day"
             << " | Status: " << (isAvailable ? "Available" : "Rented") << endl;
    }
};

// Application Controller Class
class RentalSystem {
private:
    vector<Vehicle*> fleet;

public:
    void addVehicle(Vehicle* v) {
        fleet.push_back(v);
    }

    void showFleet() const {
        cout << "\n=== Available Vehicle Fleet ===" << endl;
        for (const auto* v : fleet) {
            v->display();
        }
    }

    void rentVehicle(string id, string customerName, long long customerID, int days) {
        for (auto* v : fleet) {
            if (v->getID() == id) {
                if (!v->available()) {
                    cout << "\nVehicle " << id << " is already rented." << endl;
                    return;
                }
                v->setAvailability(false);
                cout << "\n--- Rental Receipt ---" << endl;
                cout << "Customer Name : " << customerName << endl;
                cout << "Customer ID   : " << customerID << endl;
                cout << "Vehicle ID    : " << id << endl;
                cout << "Duration      : " << days << " days" << endl;
                cout << "Total Rent    : Rs." << v->calculateRent(days) << endl;
                return;
            }
        }
        cout << "\nVehicle ID not found." << endl;
    }

    ~RentalSystem() {
        for (auto* v : fleet) delete v;
    }
};

int main() {
    RentalSystem agency;

    agency.addVehicle(new Car("C101", "Honda City", 2000.0, 5));
    agency.addVehicle(new Bike("B201", "Royal Enfield", 800.0, 350));

    agency.showFleet();
    agency.rentVehicle("C101", "Navneet Adarsh", 2508580100031, 3);
    agency.showFleet();

    return 0;
}

/*
 * Car Rental Management System
 * Tech: C++ | MySQL
 * Author: Thokala Yashwanth — NIT Warangal
 *
 * NOTE: To run with real MySQL, install mysql-connector-c++ and update
 *       DB_HOST / DB_USER / DB_PASS / DB_NAME below.
 *       The standalone demo below works without any DB dependency.
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <algorithm>
using namespace std;

// ─── Data Structures ──────────────────────────────────────────────────────────
struct Car {
    int    id;
    string model;
    string type;       // Sedan / SUV / Hatchback
    double rate_per_day;
    bool   available;
};

struct Booking {
    int    booking_id;
    int    user_id;
    int    car_id;
    int    days;
    double total_rent;
    string status;     // Confirmed / Returned
};

struct User {
    int    id;
    string name;
    string role;   // admin / user
    string password;
};

// ─── In-Memory DB (mirrors MySQL schema) ─────────────────────────────────────
vector<Car> cars = {
    {1, "Toyota Camry",    "Sedan",    2500.0, true},
    {2, "Honda City",      "Sedan",    2200.0, true},
    {3, "Hyundai Creta",   "SUV",      3500.0, true},
    {4, "Maruti Swift",    "Hatchback",1800.0, true},
    {5, "Kia Seltos",      "SUV",      4000.0, false},
    {6, "Tata Nexon",      "SUV",      3200.0, true},
};
vector<Booking> bookings;
vector<User> users = {
    {1, "Admin",   "admin", "admin123"},
    {2, "Ramesh",  "user",  "user123"},
    {3, "Sita",    "user",  "sita456"},
};
int next_booking_id = 101;

// ─── Helpers ──────────────────────────────────────────────────────────────────
void printLine(int w = 60) { cout << string(w, '-') << "\n"; }

Car* findCar(int id) {
    for (auto& c : cars) if (c.id == id) return &c;
    return nullptr;
}

// ─── User Functions ───────────────────────────────────────────────────────────
void viewAvailableCars() {
    cout << "\n📋 Available Cars:\n";
    printLine();
    cout << left << setw(5) << "ID" << setw(20) << "Model"
         << setw(12) << "Type" << "Rate/Day (₹)\n";
    printLine();
    for (auto& c : cars) {
        if (c.available)
            cout << left << setw(5) << c.id << setw(20) << c.model
                 << setw(12) << c.type << c.rate_per_day << "\n";
    }
    printLine();
}

void bookCar(int user_id) {
    viewAvailableCars();
    int car_id, days;
    cout << "Enter Car ID to book: "; cin >> car_id;
    cout << "Enter number of days : "; cin >> days;

    Car* car = findCar(car_id);
    if (!car || !car->available) {
        cout << "❌ Car not available.\n"; return;
    }

    double total = car->rate_per_day * days;
    Booking b{next_booking_id++, user_id, car_id, days, total, "Confirmed"};
    bookings.push_back(b);
    car->available = false;

    cout << "\n✅ Booking Confirmed!\n";
    printLine();
    cout << "Booking ID : " << b.booking_id     << "\n";
    cout << "Car        : " << car->model        << "\n";
    cout << "Days       : " << days              << "\n";
    cout << "Total Rent : ₹" << fixed << setprecision(2) << total << "\n";
    printLine();
}

void returnCar(int user_id) {
    cout << "Enter Booking ID to return: ";
    int bid; cin >> bid;
    for (auto& b : bookings) {
        if (b.booking_id == bid && b.user_id == user_id && b.status == "Confirmed") {
            b.status = "Returned";
            Car* car = findCar(b.car_id);
            if (car) car->available = true;
            cout << "✅ Car returned. Total charged: ₹"
                 << fixed << setprecision(2) << b.total_rent << "\n";
            return;
        }
    }
    cout << "❌ Booking not found.\n";
}

void viewMyBookings(int user_id) {
    cout << "\n📒 Your Bookings:\n";
    printLine();
    for (auto& b : bookings) {
        if (b.user_id == user_id) {
            Car* car = findCar(b.car_id);
            cout << "Booking #" << b.booking_id
                 << " | " << (car ? car->model : "?")
                 << " | " << b.days << " days"
                 << " | ₹" << b.total_rent
                 << " | " << b.status << "\n";
        }
    }
    printLine();
}

// ─── Admin Functions ──────────────────────────────────────────────────────────
void addCar() {
    Car c;
    c.id = cars.size() + 1;
    cout << "Model: ";  cin.ignore(); getline(cin, c.model);
    cout << "Type (Sedan/SUV/Hatchback): "; cin >> c.type;
    cout << "Rate/Day (₹): "; cin >> c.rate_per_day;
    c.available = true;
    cars.push_back(c);
    cout << "✅ Car added with ID " << c.id << "\n";
}

void viewAllBookings() {
    cout << "\n📊 All Bookings:\n";
    printLine(70);
    cout << left << setw(10) << "BookingID" << setw(10) << "UserID"
         << setw(20) << "Car" << setw(8) << "Days"
         << setw(12) << "Total(₹)" << "Status\n";
    printLine(70);
    for (auto& b : bookings) {
        Car* car = findCar(b.car_id);
        cout << left << setw(10) << b.booking_id << setw(10) << b.user_id
             << setw(20) << (car ? car->model : "?") << setw(8) << b.days
             << setw(12) << fixed << setprecision(2) << b.total_rent
             << b.status << "\n";
    }
    printLine(70);
}

// ─── Auth ─────────────────────────────────────────────────────────────────────
User* login() {
    string name, pass;
    cout << "\n👤 Username: "; cin >> name;
    cout << "🔑 Password: "; cin >> pass;
    for (auto& u : users)
        if (u.name == name && u.password == pass) return &u;
    cout << "❌ Invalid credentials.\n";
    return nullptr;
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main() {
    cout << "╔══════════════════════════════════════╗\n";
    cout << "║    🚗 Car Rental Management System   ║\n";
    cout << "║       Thokala Yashwanth, NITW        ║\n";
    cout << "╚══════════════════════════════════════╝\n";

    User* current = login();
    if (!current) return 1;

    cout << "\nWelcome, " << current->name << " [" << current->role << "]\n";

    while (true) {
        cout << "\n─── Menu ───────────────────────────\n";
        if (current->role == "admin") {
            cout << "1. View All Cars\n2. Add Car\n3. View All Bookings\n4. Logout\n";
        } else {
            cout << "1. View Available Cars\n2. Book a Car\n3. Return a Car\n4. My Bookings\n5. Logout\n";
        }
        cout << "Choice: ";
        int ch; cin >> ch;

        if (current->role == "admin") {
            if      (ch == 1) { for (auto& c : cars) cout << c.id << " " << c.model << " " << (c.available?"✅":"❌") << "\n"; }
            else if (ch == 2) addCar();
            else if (ch == 3) viewAllBookings();
            else if (ch == 4) { cout << "Goodbye!\n"; break; }
        } else {
            if      (ch == 1) viewAvailableCars();
            else if (ch == 2) bookCar(current->id);
            else if (ch == 3) returnCar(current->id);
            else if (ch == 4) viewMyBookings(current->id);
            else if (ch == 5) { cout << "Goodbye!\n"; break; }
        }
    }
    return 0;
}

# 🚗 Car Rental Management System

A console-based Car Rental system built in **C++** with **MySQL** backend. Supports dual-login (Admin/User), automated rent calculation via SQL queries, and real-time database updates.

## 📌 Features
- **Admin Portal** — Add/remove cars, view all bookings
- **User Portal** — Browse available cars, book, return
- **Automated Rent Calculation** — SQL-computed based on car type × duration
- **Real-time DB Updates** — Every transaction instantly persisted in MySQL

## 🛠️ Tech Stack
`C++17` · `MySQL 8.0` · `mysql-connector-c++`

## 🚀 Build & Run

### Standalone (no MySQL needed)
```bash
g++ -std=c++17 car_rental.cpp -o car_rental
./car_rental
# Default credentials:  Admin/admin123  or  Ramesh/user123
```

### With MySQL
```bash
# 1. Set up DB
mysql -u root -p < schema.sql

# 2. Build with connector
g++ -std=c++17 car_rental.cpp -lmysqlcppconn -o car_rental
./car_rental
```

## 📁 Structure
```
car_rental_system/
├── car_rental.cpp   # Full C++ application
├── schema.sql       # MySQL schema + sample data
└── README.md
```

## 👤 Author
**Thokala Yashwanth** — NIT Warangal | thokalayashwanth143@gmail.com

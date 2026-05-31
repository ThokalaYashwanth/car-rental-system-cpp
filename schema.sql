-- Car Rental System — MySQL Schema
-- Run: mysql -u root -p < schema.sql

CREATE DATABASE IF NOT EXISTS car_rental_db;
USE car_rental_db;

CREATE TABLE IF NOT EXISTS cars (
    id           INT AUTO_INCREMENT PRIMARY KEY,
    model        VARCHAR(100) NOT NULL,
    type         ENUM('Sedan','SUV','Hatchback','Luxury') NOT NULL,
    rate_per_day DECIMAL(10,2) NOT NULL,
    available    BOOLEAN DEFAULT TRUE,
    created_at   TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS users (
    id         INT AUTO_INCREMENT PRIMARY KEY,
    name       VARCHAR(100) NOT NULL,
    email      VARCHAR(150) UNIQUE NOT NULL,
    role       ENUM('admin','user') DEFAULT 'user',
    password   VARCHAR(255) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS bookings (
    id         INT AUTO_INCREMENT PRIMARY KEY,
    user_id    INT NOT NULL,
    car_id     INT NOT NULL,
    days       INT NOT NULL,
    total_rent DECIMAL(10,2) GENERATED ALWAYS AS
                   (days * (SELECT rate_per_day FROM cars WHERE cars.id = car_id)) VIRTUAL,
    status     ENUM('Confirmed','Returned','Cancelled') DEFAULT 'Confirmed',
    booked_at  TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id),
    FOREIGN KEY (car_id)  REFERENCES cars(id)
);

-- Sample Data
INSERT INTO cars (model, type, rate_per_day) VALUES
    ('Toyota Camry',  'Sedan',    2500.00),
    ('Honda City',    'Sedan',    2200.00),
    ('Hyundai Creta', 'SUV',      3500.00),
    ('Maruti Swift',  'Hatchback',1800.00),
    ('Kia Seltos',    'SUV',      4000.00);

INSERT INTO users (name, email, role, password) VALUES
    ('Admin',  'admin@rental.com', 'admin', 'hashed_admin_pass'),
    ('Ramesh', 'ramesh@mail.com',  'user',  'hashed_user_pass');

-- Useful Queries
-- Rent calculation:
-- SELECT c.model, b.days, b.days * c.rate_per_day AS total_rent
-- FROM bookings b JOIN cars c ON b.car_id = c.id WHERE b.user_id = ?;

-- Available cars:
-- SELECT * FROM cars WHERE available = TRUE;

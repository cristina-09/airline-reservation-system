# Airline Reservation System

A console-based airline reservation system written in C++ using object-oriented programming. It manages passengers and seat bookings on a 10-seat airplane with Business and Economy classes, including seat selection, cancellations, seat swaps and suggestions for cheaper seats.

## Features

- **Passenger management:** add passengers manually or generate random ones, then search them by ID or by full name.
- **Two travel classes:** seats 1–5 are Business ($500), seats 6–10 are Economy ($200).
- **Seat booking:** the passenger chooses a specific seat, and the price is deducted from their balance.
- **Cheaper seat suggestions:** if the balance is too low, the program lists the available seats the passenger can afford.
- **Class rules:** Economy passengers cannot book Business seats, and Business passengers can book an Economy seat after confirming a downgrade.
- **Cancellations and swaps:** a cancelled booking is fully refunded, and two passengers can swap seats if both seats are in the same class.
- **Capacity check:** bookings are rejected when the plane is full, and each passenger can hold only one booking.
- **Input validation:** invalid or out-of-range values are rejected and the user is asked again.

## How it works

The program is built around five classes:

- `Passenger`: abstract base class with the common attributes (ID, name, age, weight, balance and travel class), getters, validated setters and the pure virtual method `displayInfo()`.
- `BusinessPassenger` and `EconomyPassenger`: derived classes that override `displayInfo()`.
- `Seat`: stores the seat number, price, class and a non-owning pointer to the assigned passenger.
- `Airplane`: holds the seats in a `std::vector` and implements booking, cancellation, swapping, seat suggestions and the capacity check.

Passengers are stored in a `vector<unique_ptr<Passenger>>`, so memory is released automatically when the program ends. The `search()` function is overloaded to find a passenger either by ID or by name.

OOP concepts used:

- **Encapsulation:** attributes are private or protected and are accessed through getters and setters.
- **Inheritance:** both passenger types derive from `Passenger`.
- **Polymorphism:** `displayInfo()` is called through `Passenger*` pointers and runs the version of the derived class.
- **Abstraction:** `Passenger` is an abstract class, and `Airplane` hides the seat management logic behind simple methods.

## Build and run

Compile with GCC: `g++ -std=c++17 main.cpp -o airline_reservation_system`, then run the program. The project can also be opened in Code::Blocks using `airline_reservation_system.cbp`.

## Example run

```
--- Airline Reservation Menu ---
1. Add passenger manually
2. Generate random passenger
3. Book a seat
4. Display seats
5. Search by ID
6. Swap seats
7. Cancel booking
8. Suggest affordable seats
9. Check if plane is full
10. Search by name
11. Display all passengers
0. Exit
Choice: 1
Full name: Ana Popescu
Age: 25
Weight (kg): 60
Balance ($): 800
1. Business / 2. Economy: 1
Passenger added:
Business customer: Ana Popescu | ID: 1 | Age: 25 | Weight: 60 kg | Balance: $800 | Travel class: Business

Choice: 3
Passenger ID: 1
Seat 1 | Business | $500 | Available
Seat 2 | Business | $500 | Available
...
Seat 10 | Economy | $200 | Available
Choose seat number: 2
Seat 2 booked successfully!
```

If a passenger cannot afford the chosen seat, the program suggests cheaper alternatives:

```
Choose seat number: 1
Insufficient balance. Cheaper alternatives:
Seat 6 | Economy | $200 | Available
Seat 7 | Economy | $200 | Available
Seat 8 | Economy | $200 | Available
Seat 9 | Economy | $200 | Available
Seat 10 | Economy | $200 | Available
```

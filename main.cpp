#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

// Abstract base class
class Passenger {
protected:
    int id;
    string name;
    int age;
    double weight;
    double balance;
    string travelClass;
public:
    Passenger(int id, string name, int age, double weight, double balance, string travelClass)
        : id(id), name(name), age(age), weight(weight), balance(balance), travelClass(travelClass) {}
    virtual ~Passenger() {}
    virtual void displayInfo() = 0;
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
    double getBalance() const { return balance; }
    string getTravelClass() const { return travelClass; }
    void setName(string value) { name = value; }
    void setAge(int value) { if (value >= 0) age = value; }
    void setWeight(double value) { if (value > 0) weight = value; }
    void setBalance(double value) { if (value >= 0) balance = value; }
    void deductBalance(double amount) { setBalance(balance - amount); }
    void refundBalance(double amount) { setBalance(balance + amount); }
    void downgrade() { travelClass = "Economy"; }
};

class BusinessPassenger : public Passenger {
public:
    BusinessPassenger(int id, string name, int age, double weight, double balance)
        : Passenger(id, name, age, weight, balance, "Business") {}
    void displayInfo() override {
        cout << "Business customer: " << name << " | ID: " << id
             << " | Age: " << age << " | Weight: " << weight
             << " kg | Balance: $" << balance << " | Travel class: " << travelClass << '\n';
    }
};

class EconomyPassenger : public Passenger {
public:
    EconomyPassenger(int id, string name, int age, double weight, double balance)
        : Passenger(id, name, age, weight, balance, "Economy") {}
    void displayInfo() override {
        cout << "Economy customer: " << name << " | ID: " << id
             << " | Age: " << age << " | Weight: " << weight
             << " kg | Balance: $" << balance << " | Travel class: " << travelClass << '\n';
    }
};

class Seat {
private:
    int number;
    double price;
    string seatClass;
    Passenger* passenger; // Non-owning pointer; the vector owns the passenger.
public:
    Seat(int number, double price, string seatClass)
        : number(number), price(price), seatClass(seatClass), passenger(nullptr) {}
    bool isAvailable() const { return passenger == nullptr; }
    void assignPassenger(Passenger* p) { passenger = p; }
    void removePassenger() { passenger = nullptr; }
    Passenger* getPassenger() const { return passenger; }
    int getNumber() const { return number; }
    double getPrice() const { return price; }
    string getSeatClass() const { return seatClass; }
    void displaySeatInfo() const {
        cout << "Seat " << number << " | " << seatClass << " | $" << price;
        if (isAvailable()) cout << " | Available";
        else cout << " | Occupied by " << passenger->getName();
        cout << '\n';
    }
};

class Airplane {
private:
    vector<Seat> seats;
public:
    Airplane(int totalSeats) {
        for (int i = 1; i <= totalSeats; i++) {
            if (i <= totalSeats / 2) seats.push_back(Seat(i, 500, "Business"));
            else seats.push_back(Seat(i, 200, "Economy"));
        }
    }
    bool isFull() const {
        for (const Seat& seat : seats)
            if (seat.isAvailable()) return false;
        return true;
    }
    void displaySeats() const {
        for (const Seat& seat : seats) seat.displaySeatInfo();
    }
    Seat* findBookedSeat(int id) {
        for (Seat& seat : seats)
            if (!seat.isAvailable() && seat.getPassenger()->getId() == id)
                return &seat;
        return nullptr;
    }
    void suggestSeats(double budget, double maxPrice, string travelClass) const {
        bool found = false;
        for (const Seat& seat : seats) {
            if (seat.isAvailable() && seat.getPrice() <= budget && seat.getPrice() < maxPrice
                && (seat.getSeatClass() == travelClass || travelClass == "Business")) {
                seat.displaySeatInfo();
                found = true;
            }
        }
        if (!found) cout << "No cheaper affordable seats available.\n";
    }
    void bookSeat(Passenger* p, int number) {
        if (p == nullptr) return;
        if (isFull()) { cout << "Plane is full. Booking rejected.\n"; return; }
        if (findBookedSeat(p->getId()) != nullptr) {
            cout << "Passenger already has a booking.\n"; return;
        }
        for (Seat& seat : seats) {
            if (seat.getNumber() != number) continue;
            if (!seat.isAvailable()) { cout << "Seat is occupied.\n"; return; }
            if (p->getTravelClass() == "Economy" && seat.getSeatClass() == "Business") {
                cout << "Economy passengers cannot book Business seats.\n"; return;
            }
            if (p->getBalance() < seat.getPrice()) {
                cout << "Insufficient balance. Cheaper alternatives:\n";
                suggestSeats(p->getBalance(), seat.getPrice(), p->getTravelClass());
                return;
            }
            if (p->getTravelClass() == "Business" && seat.getSeatClass() == "Economy") {
                cout << "Downgrade to Economy? (y/n): ";
                char answer;
                cin >> answer;
                if (answer != 'y' && answer != 'Y') return;
                p->downgrade();
            }
            seat.assignPassenger(p);
            p->deductBalance(seat.getPrice());
            cout << "Seat " << number << " booked successfully!\n";
            return;
        }
        cout << "Invalid seat number.\n";
    }
    void swapSeats(int id1, int id2) {
        Seat* seat1 = findBookedSeat(id1);
        Seat* seat2 = findBookedSeat(id2);
        if (seat1 == nullptr || seat2 == nullptr || id1 == id2) {
            cout << "Two different booked passengers are required.\n"; return;
        }
        if (seat1->getSeatClass() != seat2->getSeatClass()) {
            cout << "Only seats in the same class can be swapped.\n"; return;
        }
        Passenger* temp = seat1->getPassenger();
        seat1->assignPassenger(seat2->getPassenger());
        seat2->assignPassenger(temp);
        cout << "Seats swapped!\n";
    }
    void cancelBooking(int id) {
        Seat* seat = findBookedSeat(id);
        if (seat == nullptr) { cout << "Booking not found.\n"; return; }
        seat->getPassenger()->refundBalance(seat->getPrice());
        seat->removePassenger();
        cout << "Booking cancelled and ticket refunded.\n";
    }
};

// Overloaded functions: same name, different parameter types.
Passenger* search(const vector<unique_ptr<Passenger>>& passengers, int id) {
    for (const auto& p : passengers)
        if (p->getId() == id) return p.get();
    return nullptr;
}
Passenger* search(const vector<unique_ptr<Passenger>>& passengers, string name) {
    for (const auto& p : passengers)
        if (p->getName() == name) return p.get();
    return nullptr;
}

// Read a number safely, without leaving cin in an error state.
double readNumber(string prompt, double minimum, double maximum) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minimum && value <= maximum) return value;
        }
        if (cin.eof()) throw 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again.\n";
    }
}
int readInt(string prompt, int minimum, int maximum) {
    while (true) {
        double value = readNumber(prompt, minimum, maximum);
        if (value == static_cast<int>(value)) return static_cast<int>(value);
        cout << "Enter a whole number.\n";
    }
}

int main() try {
    srand(time(nullptr));
    vector<unique_ptr<Passenger>> allPassengers;
    Airplane plane(10);
    int idCounter = 1;
    while (true) {
        cout << "\n--- Airline Reservation Menu ---\n"
             << "1. Add passenger manually\n2. Generate random passenger\n"
             << "3. Book a seat\n4. Display seats\n5. Search by ID\n"
             << "6. Swap seats\n7. Cancel booking\n8. Suggest affordable seats\n"
             << "9. Check if plane is full\n10. Search by name\n"
             << "11. Display all passengers\n0. Exit\n";
        int choice = readInt("Choice: ", 0, 11);
        if (choice == 0) break;
        if (choice == 1 || choice == 2) {
            string name;
            int age, type;
            double weight, balance;
            if (choice == 1) {
                cout << "Full name: ";
                getline(cin >> ws, name);
                age = readInt("Age: ", 0, 120);
                weight = readNumber("Weight (kg): ", 1, 500);
                balance = readNumber("Balance ($): ", 0, 1000000000);
                type = readInt("1. Business / 2. Economy: ", 1, 2);
            } else {
                string names[] = {"Alex", "Maria", "Andrei", "Elena", "David"};
                name = names[rand() % 5] + " " + to_string(idCounter);
                age = 18 + rand() % 63;
                weight = 50 + rand() % 61;
                balance = 100 + rand() % 901;
                type = 1 + rand() % 2;
            }
            if (type == 1)
                allPassengers.push_back(make_unique<BusinessPassenger>(idCounter, name, age, weight, balance));
            else
                allPassengers.push_back(make_unique<EconomyPassenger>(idCounter, name, age, weight, balance));
            cout << "Passenger added:\n";
            allPassengers.back()->displayInfo();
            idCounter++;
        } else if (choice == 3) {
            int id = readInt("Passenger ID: ", 1, 2147483647);
            Passenger* p = search(allPassengers, id);
            if (p == nullptr) cout << "Passenger not found.\n";
            else {
                plane.displaySeats();
                int number = readInt("Choose seat number: ", 1, 10);
                plane.bookSeat(p, number);
            }
        } else if (choice == 4) {
            plane.displaySeats();
        } else if (choice == 5 || choice == 10) {
            Passenger* found = nullptr;
            if (choice == 5) found = search(allPassengers, readInt("ID: ", 1, 2147483647));
            else {
                string name;
                cout << "Full name: ";
                getline(cin >> ws, name);
                found = search(allPassengers, name);
            }
            if (found != nullptr) {
                found->displayInfo();
                Seat* seat = plane.findBookedSeat(found->getId());
                if (seat != nullptr) seat->displaySeatInfo();
                else cout << "No current booking.\n";
            } else cout << "Passenger not found.\n";
        } else if (choice == 6) {
            int id1 = readInt("First ID: ", 1, 2147483647);
            int id2 = readInt("Second ID: ", 1, 2147483647);
            plane.swapSeats(id1, id2);
        } else if (choice == 7) {
            plane.cancelBooking(readInt("Passenger ID: ", 1, 2147483647));
        } else if (choice == 8) {
            double budget = readNumber("Maximum budget: ", 0, 1000000000);
            plane.suggestSeats(budget, 501, "Business");
        } else if (choice == 9) {
            if (plane.isFull()) cout << "Plane is full!\n";
            else cout << "Seats are still available.\n";
        } else if (choice == 11) {
            if (allPassengers.empty()) cout << "No passengers registered.\n";
            for (const auto& p : allPassengers) p->displayInfo();
        }
    }
    return 0; // unique_ptr automatically destroys all passengers.
} catch (int) {
    return 0; // End of input: local objects have already been destroyed.
}

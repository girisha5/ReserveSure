#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

class FareStrategy {
public:
    virtual ~FareStrategy() = default;
    virtual double calculateFare(double baseFare, int seatNumber) const = 0;
    virtual std::string categoryName() const = 0;
};

class StandardFare : public FareStrategy {
public:
    double calculateFare(double baseFare, int seatNumber) const override {
        double windowSurcharge = (seatNumber % 4 == 1 || seatNumber % 4 == 0) ? 150.0 : 0.0;
        return baseFare + windowSurcharge;
    }
    std::string categoryName() const override { return "Standard"; }
};

class PriorityFare : public FareStrategy {
public:
    double calculateFare(double baseFare, int seatNumber) const override {
        double surcharge = (seatNumber <= 4) ? 350.0 : 200.0;
        return baseFare + surcharge;
    }
    std::string categoryName() const override { return "Priority"; }
};

class Passenger {
private:
    std::string name;
    std::string phone;

public:
    Passenger(std::string passengerName, std::string passengerPhone)
        : name(std::move(passengerName)), phone(std::move(passengerPhone)) {}

    const std::string& getName() const { return name; }
    const std::string& getPhone() const { return phone; }
};

class SeatBooking {
private:
    int seatNumber;
    bool booked;
    Passenger* passenger;
    double paidFare;

public:
    explicit SeatBooking(int number)
        : seatNumber(number), booked(false), passenger(nullptr), paidFare(0.0) {}

    ~SeatBooking() {
        delete passenger;
        passenger = nullptr;
    }

    SeatBooking(const SeatBooking&) = delete;
    SeatBooking& operator=(const SeatBooking&) = delete;

    int getSeatNumber() const { return seatNumber; }
    bool isBooked() const { return booked; }
    double getPaidFare() const { return paidFare; }
    const Passenger* getPassenger() const { return passenger; }

    bool book(const std::string& name, const std::string& phone, double fare) {
        if (booked) return false;
        delete passenger;
        passenger = new Passenger(name, phone);
        paidFare = fare;
        booked = true;
        return true;
    }

    bool cancel() {
        if (!booked) return false;
        delete passenger;
        passenger = nullptr;
        paidFare = 0.0;
        booked = false;
        return true;
    }
};

class ReservationEngine {
private:
    SeatBooking* seats;
    int totalSeats;
    double baseFare;

    FareStrategy* createStrategy(int choice) const {
        if (choice == 2) return new PriorityFare();
        return new StandardFare();
    }

public:
    ReservationEngine(int capacity, double fare)
        : seats(nullptr), totalSeats(capacity), baseFare(fare) {
        seats = static_cast<SeatBooking*>(::operator new[](sizeof(SeatBooking) * totalSeats));
        for (int i = 0; i < totalSeats; ++i) {
            new (&seats[i]) SeatBooking(i + 1);
        }
    }

    ~ReservationEngine() {
        for (int i = 0; i < totalSeats; ++i) {
            seats[i].~SeatBooking();
        }
        ::operator delete[](seats);
        seats = nullptr;
    }

    ReservationEngine(const ReservationEngine&) = delete;
    ReservationEngine& operator=(const ReservationEngine&) = delete;

    void showSeatMap() const {
        std::cout << "\n--- Seat Map (Total: " << totalSeats << ") ---\n";
        for (int i = 0; i < totalSeats; ++i) {
            std::cout << "[Seat " << std::setw(2) << seats[i].getSeatNumber() << ": "
                      << (seats[i].isBooked() ? "BOOKED" : "FREE  ") << "] ";
            if ((i + 1) % 4 == 0) std::cout << "\n";
        }
        std::cout << "\n";
    }

    void bookSeat(int seatNum, const std::string& name, const std::string& phone, int tierChoice) {
        if (seatNum < 1 || seatNum > totalSeats) {
            std::cout << "Invalid seat number.\n";
            return;
        }
        if (seats[seatNum - 1].isBooked()) {
            std::cout << "Seat " << seatNum << " is already booked.\n";
            return;
        }

        FareStrategy* strategy = createStrategy(tierChoice);
        double fare = strategy->calculateFare(baseFare, seatNum);
        std::string tierName = strategy->categoryName();
        delete strategy;

        seats[seatNum - 1].book(name, phone, fare);
        std::cout << "Confirmed Seat " << seatNum << " for " << name
                  << " (" << tierName << ", Fare: " << std::fixed << std::setprecision(2) << fare << ")\n";
    }

    void cancelSeat(int seatNum) {
        if (seatNum < 1 || seatNum > totalSeats) {
            std::cout << "Invalid seat number.\n";
            return;
        }
        if (!seats[seatNum - 1].cancel()) {
            std::cout << "Seat " << seatNum << " is already free.\n";
            return;
        }
        std::cout << "Cancelled booking for Seat " << seatNum << ".\n";
    }

    void listBookings() const {
        std::cout << "\n--- Active Bookings ---\n";
        bool any = false;
        for (int i = 0; i < totalSeats; ++i) {
            if (seats[i].isBooked() && seats[i].getPassenger() != nullptr) {
                any = true;
                std::cout << "Seat " << seats[i].getSeatNumber()
                          << " | " << seats[i].getPassenger()->getName()
                          << " | " << seats[i].getPassenger()->getPhone()
                          << " | Fare: " << std::fixed << std::setprecision(2) << seats[i].getPaidFare() << "\n";
            }
        }
        if (!any) std::cout << "No active bookings.\n";
        std::cout << "\n";
    }
};

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    const int CAPACITY = 16;
    const double BASE_FARE = 500.0;
    ReservationEngine engine(CAPACITY, BASE_FARE);

    while (true) {
        std::cout << "=== ReserveSure CLI ===\n"
                  << "1. View Seat Map\n"
                  << "2. Book Seat\n"
                  << "3. Cancel Booking\n"
                  << "4. View Active Bookings\n"
                  << "5. Exit\n"
                  << "Choice: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            clearInput();
            continue;
        }
        clearInput();

        if (choice == 1) {
            engine.showSeatMap();
        } else if (choice == 2) {
            int seatNum = 0;
            int tier = 1;
            std::string name, phone;

            engine.showSeatMap();
            std::cout << "Seat number (1-" << CAPACITY << "): ";
            std::cin >> seatNum;
            clearInput();

            std::cout << "Passenger name: ";
            std::getline(std::cin, name);

            std::cout << "Phone number: ";
            std::getline(std::cin, phone);

            std::cout << "Fare tier (1 = Standard, 2 = Priority): ";
            std::cin >> tier;
            clearInput();

            engine.bookSeat(seatNum, name, phone, tier);
        } else if (choice == 3) {
            int seatNum = 0;
            std::cout << "Seat number to cancel: ";
            std::cin >> seatNum;
            clearInput();
            engine.cancelSeat(seatNum);
        } else if (choice == 4) {
            engine.listBookings();
        } else if (choice == 5) {
            break;
        }
    }

    return 0;
}

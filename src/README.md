# ReserveSure

Terminal-based C++ seat reservation and dynamic fare allocation engine.

## Features
- Real-time seat map display, booking, cancellation, and passenger manifest listing.
- Encapsulated `SeatBooking` and `Passenger` states to prevent invalid mutations.
- Runtime polymorphism via `FareStrategy` (`StandardFare`, `PriorityFare`) for dynamic fare calculation.
- Explicit dynamic allocation and destructor cleanup (`~SeatBooking()`, `~ReservationEngine()`) with copy operations deleted to avoid double-free bugs.

## Build & Run
```bash
make
./reservesure

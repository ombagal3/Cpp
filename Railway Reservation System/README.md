# Railway Reservation System (C++)

A simple menu-driven console program made for the C++ Project 2 assignment. It stores train details and lets the user add, display, and search train records.

## Features

- Three sample train records are available when the program starts.
- Add a new train with its number, name, source, destination, and time.
- Display all saved train records.
- Search for a train using its train number.
- Prevent duplicate train numbers.
- Show the current number of active train records.

## OOP concepts used

- **Class and objects:** `Train` stores the details of one train. `RailwaySystem` manages the collection of trains.
- **Encapsulation:** Train data members are private and are accessed through getters and setters.
- **Constructors:** `Train` has a default constructor and a parameterized constructor.
- **Destructor:** The destructor updates the static counter when an active train record is removed from an object's lifetime.
- **Static member:** `trainCount` keeps track of the active train records.
- **Array of objects:** `RailwaySystem` stores up to 100 `Train` objects in an array.

## Sample records

| Train Number | Train Name | Source | Destination | Train Time |
|---:|---|---|---|---|
| 101 | Okha Express | Surat | Mumbai | 10 AM |
| 102 | Gujarat Queen | Ahmedabad | Vadodara | 06:25 AM |
| 103 | Saurashtra Express | Surat | Rajkot | 08:30 PM |

## How to compile and run

### Windows (MinGW / g++)

```bash
g++ -std=c++11 main.cpp -o railway.exe
railway.exe
```

### Linux / macOS

```bash
g++ -std=c++11 main.cpp -o railway
./railway
```

## Example run

The following run displays the three starting records, searches for train `104` (not found), adds train `104`, and displays the updated list.

![Railway Reservation System output](screenshots/output.png)

The same console output is also available in [`sample_output.txt`](sample_output.txt).

## Project files

- `main.cpp` – complete C++ source code.
- `sample_output.txt` – sample console output from a test run.
- `screenshots/output.png` – screenshot-style image of the sample output.

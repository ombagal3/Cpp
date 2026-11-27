# Vehicle Registry System (C++)

A menu-driven C++ console project for registering, displaying, and searching different types of vehicles. It demonstrates classes and objects, encapsulation, constructors, destructors, a static member, an array-based registry, and the four inheritance types requested in Project 3.

## Features

- Add a Car, Electric Car, Sports Car, Flying Car, Sedan, or SUV.
- View all registered vehicle records.
- Search for a vehicle using its unique ID.
- Prevent duplicate vehicle IDs.
- Store up to 100 vehicle records.
- Display the number of active `Vehicle` objects using the static `totalVehicles` member.
- Use virtual functions so the correct derived-class details are displayed.

## Inheritance used

| Inheritance type | Implementation |
|---|---|
| Single | `Car` inherits from `Vehicle`. |
| Multilevel | `ElectricCar` inherits from `Car`; `SportsCar` inherits from `ElectricCar`. |
| Multiple | `FlyingCar` inherits from both `Car` and `Aircraft`. |
| Hierarchical | Both `Sedan` and `SUV` inherit from `Car`. |

## OOP concepts

- **Encapsulation:** Data members are private and accessed through getters and setters.
- **Constructors:** Default and parameterized constructors are provided for the vehicle classes.
- **Destructors:** `Vehicle` has a virtual destructor; `Aircraft` and `VehicleRegistry` also have destructors.
- **Static member:** `Vehicle::totalVehicles` counts active `Vehicle` objects.
- **Array of objects / polymorphic registry:** `VehicleRegistry` maintains an array of 100 `Vehicle*` pointers. Each pointer can refer to a different derived vehicle object. This preserves the derived object's type and avoids object slicing.

## Project structure

```text
VehicleRegistrySystem/
├── main.cpp
├── sample_output.txt
├── README.md
└── screenshots/
    └── output.png
```

## Requirements

- Windows, Linux, or macOS
- A C++ compiler that supports C++11 or later (for example, GCC/G++)
- Visual Studio Code is optional; any C++ IDE or terminal can be used

## Compile and run in VS Code on Windows

Open the project folder in VS Code and open **Terminal → New Terminal**.

If `g++` is not recognized, install the compiler first. One option on Windows is [MSYS2](https://www.msys2.org/):

1. Install MSYS2 and open **MSYS2 UCRT64** from the Start Menu.
2. Run this command in the MSYS2 UCRT64 terminal:

   ```bash
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   ```

3. Add `C:\msys64\ucrt64\bin` to your Windows user `Path` environment variable.
4. Close and reopen VS Code.
5. In the VS Code PowerShell terminal, check the compiler:

   ```powershell
   g++ --version
   ```

Compile the program:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o vehicle_registry.exe
```

Run it in PowerShell:

```powershell
.\vehicle_registry.exe
```

## Compile and run on Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o vehicle_registry
./vehicle_registry
```

## Sample run

The sample run adds an Electric Car, a Flying Car, and an SUV, displays all three records, searches for an existing ID, and then searches for an ID that is not present.

See [`sample_output.txt`](sample_output.txt) for the captured console output and [`screenshots/output.png`](screenshots/output.png) for the output screenshot.

## Notes

- Vehicle IDs must be unique.
- The registry can hold a maximum of 100 records.
- Records are stored in memory while the program is running. They are not saved to a file or database.
- This is an educational console project, not a live vehicle registration service.

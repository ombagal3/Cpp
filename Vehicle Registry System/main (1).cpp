#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Helper functions keep input handling simple and prevent invalid numeric input.
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

// Base class
class Vehicle {
private:
    int vehicleID;
    string manufacturer;
    string model;
    int year;
    static int totalVehicles;

public:
    Vehicle() : vehicleID(0), manufacturer(""), model(""), year(0) {
        ++totalVehicles;
    }

    Vehicle(int id, const string& maker, const string& vehicleModel, int vehicleYear)
        : vehicleID(id), manufacturer(maker), model(vehicleModel), year(vehicleYear) {
        ++totalVehicles;
    }

    // Prevent copying so the static object count stays correct.
    Vehicle(const Vehicle&) = delete;
    Vehicle& operator=(const Vehicle&) = delete;

    virtual ~Vehicle() {
        --totalVehicles;
    }

    int getVehicleID() const { return vehicleID; }
    string getManufacturer() const { return manufacturer; }
    string getModel() const { return model; }
    int getYear() const { return year; }

    void setVehicleID(int id) { vehicleID = id; }
    void setManufacturer(const string& maker) { manufacturer = maker; }
    void setModel(const string& vehicleModel) { model = vehicleModel; }
    void setYear(int vehicleYear) { year = vehicleYear; }

    static int getTotalVehicles() { return totalVehicles; }

    virtual string getVehicleType() const {
        return "Vehicle";
    }

    virtual void inputDetails() {
        setVehicleID(readInt("Enter Vehicle ID: "));
        setManufacturer(readLine("Enter Manufacturer: "));
        setModel(readLine("Enter Model: "));
        setYear(readInt("Enter Manufacturing Year: "));
    }

    virtual void displayDetails() const {
        cout << "Vehicle Type : " << getVehicleType() << '\n';
        cout << "Vehicle ID   : " << vehicleID << '\n';
        cout << "Manufacturer : " << manufacturer << '\n';
        cout << "Model        : " << model << '\n';
        cout << "Year         : " << year << '\n';
    }
};

int Vehicle::totalVehicles = 0;

// Single inheritance: Car inherits Vehicle.
class Car : public Vehicle {
private:
    string fuelType;

public:
    Car() : Vehicle(), fuelType("") {}

    Car(int id, const string& maker, const string& vehicleModel,
        int vehicleYear, const string& fuel)
        : Vehicle(id, maker, vehicleModel, vehicleYear), fuelType(fuel) {}

    string getFuelType() const { return fuelType; }
    void setFuelType(const string& fuel) { fuelType = fuel; }

    string getVehicleType() const override {
        return "Car";
    }

    void inputDetails() override {
        Vehicle::inputDetails();
        setFuelType(readLine("Enter Fuel Type (Petrol/Diesel/CNG): "));
    }

    void displayDetails() const override {
        Vehicle::displayDetails();
        cout << "Fuel Type    : " << fuelType << '\n';
    }
};

// Multilevel inheritance: ElectricCar inherits Car.
class ElectricCar : public Car {
private:
    double batteryCapacity;

public:
    ElectricCar() : Car(), batteryCapacity(0.0) {}

    ElectricCar(int id, const string& maker, const string& vehicleModel,
                int vehicleYear, const string& fuel, double battery)
        : Car(id, maker, vehicleModel, vehicleYear, fuel), batteryCapacity(battery) {}

    double getBatteryCapacity() const { return batteryCapacity; }
    void setBatteryCapacity(double battery) { batteryCapacity = battery; }

    string getVehicleType() const override {
        return "Electric Car";
    }

    void inputDetails() override {
        Car::inputDetails();
        setBatteryCapacity(readDouble("Enter Battery Capacity (kWh): "));
    }

    void displayDetails() const override {
        Car::displayDetails();
        cout << "Battery (kWh): " << batteryCapacity << '\n';
    }
};

// Multilevel inheritance continues: SportsCar inherits ElectricCar.
class SportsCar : public ElectricCar {
private:
    int topSpeed;

public:
    SportsCar() : ElectricCar(), topSpeed(0) {}

    SportsCar(int id, const string& maker, const string& vehicleModel,
              int vehicleYear, const string& fuel, double battery, int speed)
        : ElectricCar(id, maker, vehicleModel, vehicleYear, fuel, battery), topSpeed(speed) {}

    int getTopSpeed() const { return topSpeed; }
    void setTopSpeed(int speed) { topSpeed = speed; }

    string getVehicleType() const override {
        return "Sports Car";
    }

    void inputDetails() override {
        ElectricCar::inputDetails();
        setTopSpeed(readInt("Enter Top Speed (km/h): "));
    }

    void displayDetails() const override {
        ElectricCar::displayDetails();
        cout << "Top Speed    : " << topSpeed << " km/h\n";
    }
};

// Second base class used for multiple inheritance.
class Aircraft {
private:
    double flightRange;

public:
    Aircraft() : flightRange(0.0) {}
    explicit Aircraft(double range) : flightRange(range) {}
    virtual ~Aircraft() {}

    double getFlightRange() const { return flightRange; }
    void setFlightRange(double range) { flightRange = range; }
};

// Multiple inheritance: FlyingCar inherits from both Car and Aircraft.
class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar() : Car(), Aircraft() {}

    FlyingCar(int id, const string& maker, const string& vehicleModel,
              int vehicleYear, const string& fuel, double range)
        : Car(id, maker, vehicleModel, vehicleYear, fuel), Aircraft(range) {}

    string getVehicleType() const override {
        return "Flying Car";
    }

    void inputDetails() override {
        Car::inputDetails();
        setFlightRange(readDouble("Enter Flight Range (km): "));
    }

    void displayDetails() const override {
        Car::displayDetails();
        cout << "Flight Range : " << getFlightRange() << " km\n";
    }
};

// Hierarchical inheritance: Sedan and SUV both inherit from Car.
class Sedan : public Car {
public:
    Sedan() : Car() {}

    Sedan(int id, const string& maker, const string& vehicleModel,
          int vehicleYear, const string& fuel)
        : Car(id, maker, vehicleModel, vehicleYear, fuel) {}

    string getVehicleType() const override {
        return "Sedan";
    }
};

class SUV : public Car {
public:
    SUV() : Car() {}

    SUV(int id, const string& maker, const string& vehicleModel,
        int vehicleYear, const string& fuel)
        : Car(id, maker, vehicleModel, vehicleYear, fuel) {}

    string getVehicleType() const override {
        return "SUV";
    }
};

// Stores different derived vehicle objects through base-class pointers.
// This avoids object slicing and allows virtual functions to work correctly.
class VehicleRegistry {
private:
    static const int MAX_VEHICLES = 100;
    Vehicle* vehicles[MAX_VEHICLES];
    int totalRegistered;

    bool isIDAvailable(int id) const {
        for (int i = 0; i < totalRegistered; ++i) {
            if (vehicles[i]->getVehicleID() == id) {
                return false;
            }
        }
        return true;
    }

public:
    VehicleRegistry() : totalRegistered(0) {
        for (int i = 0; i < MAX_VEHICLES; ++i) {
            vehicles[i] = nullptr;
        }
    }

    ~VehicleRegistry() {
        for (int i = 0; i < totalRegistered; ++i) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
    }

    void addVehicle() {
        if (totalRegistered >= MAX_VEHICLES) {
            cout << "Registry is full. Cannot add more vehicles.\n";
            return;
        }

        cout << "\nSelect Vehicle Type\n";
        cout << "1. Car\n";
        cout << "2. Electric Car\n";
        cout << "3. Sports Car\n";
        cout << "4. Flying Car\n";
        cout << "5. Sedan\n";
        cout << "6. SUV\n";

        int choice = readInt("Enter vehicle type: ");
        Vehicle* newVehicle = nullptr;

        switch (choice) {
            case 1: newVehicle = new Car(); break;
            case 2: newVehicle = new ElectricCar(); break;
            case 3: newVehicle = new SportsCar(); break;
            case 4: newVehicle = new FlyingCar(); break;
            case 5: newVehicle = new Sedan(); break;
            case 6: newVehicle = new SUV(); break;
            default:
                cout << "Invalid vehicle type. Please try again.\n";
                return;
        }

        cout << "\nEnter Vehicle Details\n";
        newVehicle->inputDetails();

        if (!isIDAvailable(newVehicle->getVehicleID())) {
            cout << "A vehicle with this ID already exists. Record not added.\n";
            delete newVehicle;
            return;
        }

        vehicles[totalRegistered] = newVehicle;
        ++totalRegistered;
        cout << "Vehicle record added successfully!\n";
    }

    void displayAllVehicles() const {
        if (totalRegistered == 0) {
            cout << "No vehicle records found.\n";
            return;
        }

        cout << "\n========== ALL VEHICLE RECORDS ==========\n";
        for (int i = 0; i < totalRegistered; ++i) {
            cout << "\nVehicle " << (i + 1) << "\n";
            cout << "-----------------------------------------\n";
            vehicles[i]->displayDetails();
        }
        cout << "-----------------------------------------\n";
        cout << "Total Registered Vehicles: " << totalRegistered << '\n';
        cout << "Active Vehicle Objects   : " << Vehicle::getTotalVehicles() << '\n';
    }

    void searchVehicleByID(int id) const {
        for (int i = 0; i < totalRegistered; ++i) {
            if (vehicles[i]->getVehicleID() == id) {
                cout << "\nVehicle record found!\n";
                cout << "-----------------------------------------\n";
                vehicles[i]->displayDetails();
                cout << "-----------------------------------------\n";
                return;
            }
        }
        cout << "Vehicle with ID " << id << " not found.\n";
    }
};

int main() {
    VehicleRegistry registry;
    int choice;

    do {
        cout << "\n========== VEHICLE REGISTRY SYSTEM ==========\n";
        cout << "1. Add a Vehicle\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Search Vehicle by ID\n";
        cout << "4. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                registry.addVehicle();
                break;
            case 2:
                registry.displayAllVehicles();
                break;
            case 3: {
                int id = readInt("Enter Vehicle ID to search: ");
                registry.searchVehicleByID(id);
                break;
            }
            case 4:
                cout << "Exiting Vehicle Registry System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 1 to 4.\n";
        }
    } while (choice != 4);

    return 0;
}

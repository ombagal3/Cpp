#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

class Train {
private:
    int trainNumber;
    char trainName[50];
    char source[50];
    char destination[50];
    char trainTime[10];
    static int trainCount;


public:
    Train() {
        trainNumber = 0;
        strcpy(trainName, "");
        strcpy(source, "");
        strcpy(destination, "");
        strcpy(trainTime, "");
    }

    Train(int number, const char name[], const char from[],
          const char to[], const char time[]) {
        trainNumber = 0;
        strcpy(trainName, "");
        strcpy(source, "");
        strcpy(destination, "");
        strcpy(trainTime, "");

        setTrainName(name);
        setSource(from);
        setDestination(to);
        setTrainTime(time);
        setTrainNumber(number);
    }

    ~Train() {
        if (trainNumber > 0) {
            trainCount--;
        }
    }

    void setTrainNumber(int number) {
        if (trainNumber == 0 && number > 0) {
            trainCount++;
        } else if (trainNumber > 0 && number <= 0) {
            trainCount--;
        }

        trainNumber = (number > 0) ? number : 0;
    }

    void setTrainName(const char name[]) {
        strncpy(trainName, name, sizeof(trainName) - 1);
        trainName[sizeof(trainName) - 1] = '\0';
    }

    void setSource(const char from[]) {
        strncpy(source, from, sizeof(source) - 1);
        source[sizeof(source) - 1] = '\0';
    }

    void setDestination(const char to[]) {
        strncpy(destination, to, sizeof(destination) - 1);
        destination[sizeof(destination) - 1] = '\0';
    }

    void setTrainTime(const char time[]) {
        strncpy(trainTime, time, sizeof(trainTime) - 1);
        trainTime[sizeof(trainTime) - 1] = '\0';
    }

    int getTrainNumber() const {
        return trainNumber;
    }

    const char* getTrainName() const {
        return trainName;
    }

    const char* getSource() const {
        return source;
    }

    const char* getDestination() const {
        return destination;
    }

    const char* getTrainTime() const {
        return trainTime;
    }

    void inputTrainDetails() {
        int number;
        char name[50];
        char from[50];
        char to[50];
        char time[10];

        cout << "Enter Train Number: ";
        while (!(cin >> number) || number <= 0) {
            cout << "Please enter a valid positive train number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Train Name: ";
        cin.getline(name, 50);

        cout << "Enter Source: ";
        cin.getline(from, 50);

        cout << "Enter Destination: ";
        cin.getline(to, 50);

        cout << "Enter Train Time: ";
        cin.getline(time, 10);

        setTrainName(name);
        setSource(from);
        setDestination(to);
        setTrainTime(time);
        setTrainNumber(number);
    }

    void displayTrainDetails() const {
        cout << "Train Number: " << trainNumber << endl;
        cout << "Train Name: " << trainName << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << destination << endl;
        cout << "Train Time: " << trainTime << endl;
    }

    static int getTrainCount() {
        return trainCount;
    }
};

int Train::trainCount = 0;

class RailwaySystem {
private:
    Train trains[100];
    int totalTrains;

public:
    RailwaySystem() {
        totalTrains = 3;

        // Three sample records are available when the program starts.
        trains[0].setTrainName("Okha Express");
        trains[0].setSource("Surat");
        trains[0].setDestination("Mumbai");
        trains[0].setTrainTime("10 AM");
        trains[0].setTrainNumber(101);

        trains[1].setTrainName("Gujarat Queen");
        trains[1].setSource("Ahmedabad");
        trains[1].setDestination("Vadodara");
        trains[1].setTrainTime("06:25 AM");
        trains[1].setTrainNumber(102);

        trains[2].setTrainName("Saurashtra Express");
        trains[2].setSource("Surat");
        trains[2].setDestination("Rajkot");
        trains[2].setTrainTime("08:30 PM");
        trains[2].setTrainNumber(103);
    }

    void addTrain() {
        if (totalTrains >= 100) {
            cout << "Train record limit reached.\n";
            return;
        }

        cout << "\n--- Add New Train Record ---\n";
        trains[totalTrains].inputTrainDetails();

        int newNumber = trains[totalTrains].getTrainNumber();
        for (int i = 0; i < totalTrains; i++) {
            if (trains[i].getTrainNumber() == newNumber) {
                trains[totalTrains].setTrainNumber(0);
                cout << "A train with this number already exists. Record not added.\n";
                return;
            }
        }

        totalTrains++;
        cout << "Train record added successfully!\n";
        cout << "Total train records: " << Train::getTrainCount() << endl;
    }

    void displayAllTrains() const {
        if (totalTrains == 0) {
            cout << "No train records available.\n";
            return;
        }

        cout << "\n========== All Train Records ==========" << endl;
        for (int i = 0; i < totalTrains; i++) {
            cout << "\nTrain " << i + 1 << " details:\n";
            trains[i].displayTrainDetails();
        }
        cout << "\nTotal train records: " << Train::getTrainCount() << endl;
    }

    void searchTrainByNumber(int number) const {
        for (int i = 0; i < totalTrains; i++) {
            if (trains[i].getTrainNumber() == number) {
                cout << "\nTrain record found:\n";
                trains[i].displayTrainDetails();
                return;
            }
        }

        cout << "Train with number " << number << " not found!\n";
    }
};

int main() {
    RailwaySystem railway;
    int choice = 0;

    do {
        cout << "\n--- Railway Reservation System Menu ---\n";
        cout << "1. Add New Train Record\n";
        cout << "2. Display All Train Records\n";
        cout << "3. Search Train by Number\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 4.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                railway.addTrain();
                break;

            case 2:
                railway.displayAllTrains();
                break;

            case 3: {
                int number;
                cout << "Enter Train Number to search: ";
                if (cin >> number) {
                    railway.searchTrainByNumber(number);
                } else {
                    cout << "Please enter a valid train number.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                break;
            }

            case 4:
                cout << "Exiting the system. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Please select 1 to 4.\n";
        }

    } while (choice != 4);

    return 0;
}

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Vehicle {
    string numberPlate;
    string ownerName;
    string vehicleType;

public:
    Vehicle() {}
    Vehicle(string num, string owner, string type) {
        numberPlate = num;
        ownerName = owner;
        vehicleType = type;
    }

    string getNumberPlate() { return numberPlate; }
    string getOwnerName() { return ownerName; }
    string getVehicleType() { return vehicleType; }


    void saveToFile(ofstream &outFile) {
        outFile << numberPlate << "," << ownerName << "," << vehicleType << "\n";
    }

 
    void display() {
        cout << "Number Plate: " << numberPlate
             << " | Owner: " << ownerName
             << " | Type: " << vehicleType << endl;
    }
};


class ParkingLot {
    vector<Vehicle> vehicles;

public:

    void loadData() {
        ifstream inFile("parking_data.txt");
        if (!inFile) {
            cout << "No previous records found.\n";
            return;
        }
        string num, owner, type;
        while (getline(inFile, num, ',') &&
               getline(inFile, owner, ',') &&
               getline(inFile, type)) {
            vehicles.push_back(Vehicle(num, owner, type));
        }
        inFile.close();
    }


    void saveData() {
        ofstream outFile("parking_data.txt");
        for (auto &v : vehicles) {
            v.saveToFile(outFile);
        }
        outFile.close();
    }


    void addVehicle() {
        string num, owner, type;
        cout << "Enter Number Plate: ";
        cin >> num;
        cout << "Enter Owner Name: ";
        cin.ignore();
        getline(cin, owner);
        cout << "Enter Vehicle Type (Car/Bike/Bus): ";
        cin >> type;

        vehicles.push_back(Vehicle(num, owner, type));
        saveData();
        cout << "Vehicle added successfully!\n";
    }


    void removeVehicle() {
        string num;
        cout << "Enter Number Plate to remove: ";
        cin >> num;

        bool found = false;
        for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
            if (it->getNumberPlate() == num) {
                vehicles.erase(it);
                saveData();
                cout << "Vehicle removed successfully!\n";
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Vehicle not found!\n";
        }
    }

    void displayVehicles() {
        if (vehicles.empty()) {
            cout << "No vehicles parked.\n";
            return;
        }
        cout << "\n--- Parked Vehicles ---\n";
        for (auto &v : vehicles) {
            v.display();
        }
    }
};

int main() {
    ParkingLot lot;
    lot.loadData();

    int choice;
    do {
        cout << "\n     Parking Management System     \n";
        cout << "1. Add Vehicle\n";
        cout << "2. Remove Vehicle\n";
        cout << "3. Display Vehicles\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lot.addVehicle(); break;
            case 2: lot.removeVehicle(); break;
            case 3: lot.displayVehicles(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
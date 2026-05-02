#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int MAX_SLOTS = 10;
const double RATE_PER_HOUR = 5.0;

struct Vehicle {
    string plateNumber;
    string ownerName;
    string vehicleType;
    int slotNumber;
    time_t entryTime;
    Vehicle* next;
};

Vehicle* head = nullptr;
bool slots[MAX_SLOTS + 1] = {false};

int getAvailableSlot() {
    for (int i = 1; i <= MAX_SLOTS; i++)
        if (!slots[i]) return i;
    return -1;
}

void registerEntry() {
    int slot = getAvailableSlot();
    if (slot == -1) {
        cout << "Parking is full!\n";
        return;
    }

    Vehicle* v = new Vehicle();
    cout << "Plate Number: "; cin >> v->plateNumber;

    Vehicle* temp = head;
    while (temp) {
        if (temp->plateNumber == v->plateNumber) {
            cout << "Vehicle already parked!\n";
            delete v;
            return;
        }
        temp = temp->next;
    }

    cin.ignore();
    cout << "Owner Name: "; getline(cin, v->ownerName);
    cout << "Vehicle Type (Car/SUV/Bike): "; cin >> v->vehicleType;

    v->slotNumber = slot;
    v->entryTime = time(nullptr);
    v->next = head;
    head = v;
    slots[slot] = true;

    cout << "\nVehicle registered. Slot #" << slot << "\n";
    cout << "Entry Time: " << ctime(&v->entryTime);
}

void registerExit() {
    string plate;
    cout << "Enter Plate Number: "; cin >> plate;

    Vehicle* curr = head;
    Vehicle* prev = nullptr;

    while (curr) {
        if (curr->plateNumber == plate) {
            time_t exitTime = time(nullptr);
            double duration = difftime(exitTime, curr->entryTime) / 3600.0;
            if (duration < 0.01) duration = 0.01;
            double fee = duration * RATE_PER_HOUR;

            cout << "\nVehicle: " << curr->plateNumber << " | Owner: " << curr->ownerName;
            cout << fixed << setprecision(2);
            cout << "\nDuration: " << duration << " hrs | Fee: $" << fee << "\n";

            ofstream f("history.txt", ios::app);
            f << curr->plateNumber << "," << curr->ownerName << ","
              << ctime(&curr->entryTime) << "Fee: $" << fee << "\n";
            f.close();

            slots[curr->slotNumber] = false;
            if (prev) prev->next = curr->next;
            else head = curr->next;
            delete curr;
            cout << "Vehicle exited. Slot freed.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "Vehicle not found!\n";
}

void displayStatus() {
    int occupied = 0;
    Vehicle* temp = head;
    while (temp) { occupied++; temp = temp->next; }

    cout << "\n--- Parking Status ---\n";
    cout << "Total: " << MAX_SLOTS << " | Occupied: " << occupied << " | Available: " << MAX_SLOTS - occupied << "\n\n";

    temp = head;
    if (!temp) { cout << "No vehicles parked.\n"; return; }

    cout << left << setw(12) << "Plate" << setw(15) << "Owner" << setw(8) << "Type" << "Slot\n";
    cout << string(45, '-') << "\n";
    while (temp) {
        cout << setw(12) << temp->plateNumber << setw(15) << temp->ownerName
             << setw(8) << temp->vehicleType << temp->slotNumber << "\n";
        temp = temp->next;
    }
}

void searchVehicle() {
    string plate;
    cout << "Enter Plate Number: "; cin >> plate;

    Vehicle* temp = head;
    while (temp) {
        if (temp->plateNumber == plate) {
            cout << "\nFound: " << temp->ownerName << " | Type: " << temp->vehicleType;
            cout << " | Slot: " << temp->slotNumber;
            cout << " | Entry: " << ctime(&temp->entryTime);
            return;
        }
        temp = temp->next;
    }
    cout << "Vehicle not found!\n";
}

void saveToFile() {
    ofstream f("parking_state.txt");
    Vehicle* temp = head;
    while (temp) {
        f << temp->plateNumber << "," << temp->ownerName << ","
          << temp->vehicleType << "," << temp->slotNumber << "," << temp->entryTime << "\n";
        temp = temp->next;
    }
    f.close();
}

void loadFromFile() {
    ifstream f("parking_state.txt");
    if (!f.is_open()) return;

    string line;
    while (getline(f, line)) {
        Vehicle* v = new Vehicle();
        size_t p = 0, n;
        n = line.find(',', p); v->plateNumber = line.substr(p, n - p); p = n + 1;
        n = line.find(',', p); v->ownerName = line.substr(p, n - p); p = n + 1;
        n = line.find(',', p); v->vehicleType = line.substr(p, n - p); p = n + 1;
        n = line.find(',', p); v->slotNumber = stoi(line.substr(p, n - p)); p = n + 1;
        v->entryTime = (time_t)stoll(line.substr(p));
        v->next = head;
        head = v;
        slots[v->slotNumber] = true;
    }
    f.close();
}

int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n=== Smart Parking Management System ===\n";
        cout << "1. Register Vehicle Entry\n";
        cout << "2. Register Vehicle Exit\n";
        cout << "3. Display Parking Status\n";
        cout << "4. Search Vehicle\n";
        cout << "5. Exit\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: registerEntry(); break;
            case 2: registerExit(); break;
            case 3: displayStatus(); break;
            case 4: searchVehicle(); break;
            case 5:
                saveToFile();
                cout << "Data saved. Goodbye!\n";
                break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}

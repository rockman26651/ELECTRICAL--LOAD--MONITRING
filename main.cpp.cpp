#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

class Appliance {
private:
    string name;
    double powerWatts;
    double hoursPerDay;

public:
    Appliance() {}
    Appliance(string n, double p, double h) {
        name = n;
        powerWatts = p;
        hoursPerDay = h;
    }

    string getName() const { return name; }
    double getPower() const { return powerWatts; }
    double getHours() const { return hoursPerDay; }

    double calculateEnergy() const {
        return (powerWatts * hoursPerDay) / 1000.0; // kWh
    }

    void display() const {
        cout << left << setw(15) << name
             << setw(12) << powerWatts
             << setw(12) << hoursPerDay
             << setw(12) << fixed << setprecision(2)
             << calculateEnergy() << endl;
    }

    string toFileString() const {
        return name + "," + to_string(powerWatts) + "," + to_string(hoursPerDay);
    }
};

vector<Appliance> appliances;

// ---------------- File Handling ----------------

void loadFromFile() {
    ifstream file("appliances.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        string name;
        double power, hours;

        size_t pos1 = line.find(",");
        size_t pos2 = line.find(",", pos1 + 1);

        name = line.substr(0, pos1);
        power = stod(line.substr(pos1 + 1, pos2 - pos1 - 1));
        hours = stod(line.substr(pos2 + 1));

        appliances.push_back(Appliance(name, power, hours));
    }

    file.close();
}

void saveToFile() {
    ofstream file("appliances.txt");
    for (const auto& a : appliances) {
        file << a.toFileString() << endl;
    }
    file.close();
}

// ---------------- Validation ----------------

double getPositiveNumber(string message) {
    double value;
    while (true) {
        cout << message;
        cin >> value;

        if (cin.fail() || value <= 0) {
            cout << "Invalid input. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            return value;
        }
    }
}

double getUsageHours() {
    double hours;
    while (true) {
        cout << "Enter daily usage hours (0-24): ";
        cin >> hours;

        if (cin.fail() || hours < 0 || hours > 24) {
            cout << "Invalid input. Hours must be between 0 and 24.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            return hours;
        }
    }
}

// ---------------- Core Functions ----------------

void registerAppliance() {
    string name;

    cin.ignore();
    cout << "Enter appliance name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "Appliance name cannot be empty.\n";
        return;
    }

    double power = getPositiveNumber("Enter power rating (Watts): ");
    double hours = getUsageHours();

    appliances.push_back(Appliance(name, power, hours));
    saveToFile();

    cout << "Appliance registered successfully!\n";
}

void viewAppliances() {
    if (appliances.empty()) {
        cout << "No appliances registered.\n";
        return;
    }

    cout << left << setw(15) << "Name"
         << setw(12) << "Watts"
         << setw(12) << "Hours"
         << setw(12) << "kWh" << endl;

    cout << "-----------------------------------------------------\n";

    for (const auto& a : appliances) {
        a.display();
    }
}

void searchAppliance() {
    string searchName;
    cin.ignore();
    cout << "Enter appliance name to search: ";
    getline(cin, searchName);

    bool found = false;

    for (const auto& a : appliances) {
        if (a.getName() == searchName) {
            cout << "Appliance Found:\n";
            a.display();
            found = true;
        }
    }

    if (!found) {
        cout << "Appliance not found.\n";
    }
}

double calculateTotalEnergy() {
    double total = 0;
    for (const auto& a : appliances) {
        total += a.calculateEnergy();
    }
    return total;
}

void billingCalculation() {
    if (appliances.empty()) {
        cout << "No appliances available.\n";
        return;
    }

    double tariff = getPositiveNumber("Enter tariff per kWh: ");

    double totalEnergy = calculateTotalEnergy();
    double totalCost = totalEnergy * tariff;

    cout << "\n----- BILLING SUMMARY -----\n";
    cout << "Total Energy Consumption: " << fixed << setprecision(2)
         << totalEnergy << " kWh\n";
    cout << "Tariff: " << tariff << " per kWh\n";
    cout << "Total Cost: " << totalCost << endl;

    ofstream file("billing_summary.txt", ios::app);
    file << "Energy: " << totalEnergy
         << " kWh | Tariff: " << tariff
         << " | Cost: " << totalCost << endl;
    file.close();
}

// ---------------- Menu ----------------

void showMenu() {
    cout << "\n====== Electrical Load Monitoring System ======\n";
    cout << "1. Register Appliance\n";
    cout << "2. View Appliances\n";
    cout << "3. Search Appliance\n";
    cout << "4. Calculate Billing\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    loadFromFile();

    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: registerAppliance(); break;
            case 2: viewAppliances(); break;
            case 3: searchAppliance(); break;
            case 4: billingCalculation(); break;
            case 5: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
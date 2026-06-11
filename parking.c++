#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>

using namespace std;

class Vehicle
{
private:
    string vehicleNumber;
    string ownerName;
    string vehicleType;
    time_t entryTime;

public:
    Vehicle() {}

    Vehicle(string num, string owner, string type)
    {
        vehicleNumber = num;
        ownerName = owner;
        vehicleType = type;
        entryTime = time(0);
    }

    string getVehicleNumber() const
    {
        return vehicleNumber;
    }

    int calculateFee() const
    {
        time_t currentTime = time(0);

        double totalHours =
            difftime(currentTime, entryTime) / 3600.0;

        if (totalHours < 1)
            totalHours = 1;

        if (vehicleType == "Bike" || vehicleType == "bike")
            return (int)totalHours * 10;
        else
            return (int)totalHours * 20;
    }

    void display() const
    {
        cout << "\n----------------------------------";
        cout << "\nVehicle Number : " << vehicleNumber;
        cout << "\nOwner Name     : " << ownerName;
        cout << "\nVehicle Type   : " << vehicleType;
        cout << "\nEntry Time     : " << ctime(&entryTime);
        cout << "Current Fee    : Rs. " << calculateFee();
        cout << "\n----------------------------------\n";
    }

    void saveToFile(ofstream &file)
    {
        file << vehicleNumber << ","
             << ownerName << ","
             << vehicleType << ","
             << entryTime << endl;
    }
};

class ParkingManagement
{
private:
    vector<Vehicle> vehicles;
    const int MAX_SLOTS = 50;

public:
    void addVehicle()
    {
        if (vehicles.size() >= MAX_SLOTS)
        {
            cout << "\nParking Full! No Slots Available.\n";
            return;
        }

        string num, owner, type;

        cout << "\nEnter Vehicle Number: ";
        cin >> num;

        cin.ignore();

        cout << "Enter Owner Name: ";
        getline(cin, owner);

        cout << "Enter Vehicle Type (Bike/Car): ";
        cin >> type;

        Vehicle v(num, owner, type);
        vehicles.push_back(v);

        cout << "\nVehicle Added Successfully!";
        cout << "\nAvailable Slots: "
             << MAX_SLOTS - vehicles.size() << endl;
    }

    void displayVehicles()
    {
        if (vehicles.empty())
        {
            cout << "\nNo Vehicles Parked.\n";
            return;
        }

        cout << "\n===== PARKED VEHICLES =====\n";

        for (const auto &v : vehicles)
        {
            v.display();
        }

        cout << "\nTotal Parked Vehicles : "
             << vehicles.size();

        cout << "\nAvailable Slots : "
             << MAX_SLOTS - vehicles.size()
             << endl;
    }

    void searchVehicle()
    {
        string num;

        cout << "\nEnter Vehicle Number: ";
        cin >> num;

        bool found = false;

        for (const auto &v : vehicles)
        {
            if (v.getVehicleNumber() == num)
            {
                v.display();
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "\nVehicle Not Found!\n";
        }
    }

    void removeVehicle()
    {
        string num;

        cout << "\nEnter Vehicle Number to Exit: ";
        cin >> num;

        for (auto it = vehicles.begin();
             it != vehicles.end(); ++it)
        {
            if (it->getVehicleNumber() == num)
            {
                cout << "\n========== BILL ==========\n";

                it->display();

                time_t exitTime = time(0);

                cout << "\nExit Time : "
                     << ctime(&exitTime);

                cout << "Total Amount : Rs. "
                     << it->calculateFee();

                cout << "\n==========================\n";

                vehicles.erase(it);

                cout << "\nVehicle Exited Successfully!\n";

                cout << "Available Slots : "
                     << MAX_SLOTS - vehicles.size()
                     << endl;

                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    void saveData()
    {
        ofstream file("parking_data.txt");

        if (!file)
        {
            cout << "\nError Saving Data!\n";
            return;
        }

        for (auto &v : vehicles)
        {
            v.saveToFile(file);
        }

        file.close();

        cout << "\nData Saved Successfully!";
        cout << "\nFile Name : parking_data.txt\n";
    }

    void showParkingStatus()
    {
        cout << "\n========== PARKING STATUS ==========";
        cout << "\nTotal Capacity : " << MAX_SLOTS;
        cout << "\nOccupied Slots : " << vehicles.size();
        cout << "\nAvailable Slots : "
             << MAX_SLOTS - vehicles.size();
        cout << "\n====================================\n";
    }
};

int main()
{
    string username, password;

    cout << "\n====================================";
    cout << "\n      PARKING MANAGEMENT SYSTEM";
    cout << "\n====================================";

    cout << "\n\nAdmin Login";

    cout << "\nUsername: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (username != "admin" ||
        password != "admin123")
    {
        cout << "\nInvalid Login!";
        return 0;
    }

    ParkingManagement parking;

    int choice;

    do
    {
        cout << "\n\n====================================";
        cout << "\n      PARKING MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Add Vehicle";
        cout << "\n2. Display Vehicles";
        cout << "\n3. Search Vehicle";
        cout << "\n4. Vehicle Exit";
        cout << "\n5. Save Data";
        cout << "\n6. Parking Status";
        cout << "\n7. Exit";
        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            parking.addVehicle();
            break;

        case 2:
            parking.displayVehicles();
            break;

        case 3:
            parking.searchVehicle();
            break;

        case 4:
            parking.removeVehicle();
            break;

        case 5:
            parking.saveData();
            break;

        case 6:
            parking.showParkingStatus();
            break;

        case 7:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
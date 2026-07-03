#include <iostream>
#include <string>
#include <vector>
#include <fstream> 
#include <sstream> 

using namespace std;

// ==========================================
// 1. THE ROOM CLASS
// ==========================================
class Room {
private: 
    int roomNumber;
    string type;
    double price;
    bool isBooked; 

public:
    Room(int rNum, string t, double p, bool booked = false) {
        roomNumber = rNum;
        type = t;
        price = p;
        isBooked = booked;
    }

    void displayRoom() {
        string status = isBooked ? "[ BOOKED ]" : "[ AVAILABLE ]";
        cout << "Room: " << roomNumber << " | Type: " << type 
             << " | Price: $" << price << " | Status: " << status << endl;
    }

    int getRoomNumber() { return roomNumber; }
    string getType() { return type; }
    double getPrice() { return price; }
    bool getIsBooked() { return isBooked; }
    void book() { isBooked = true; }
    void checkout() { isBooked = false; }
};

// ==========================================
// 2. USER CLASSES (OOP Inheritance)
// ==========================================
class Person {
protected:
    int id;
    string name;
public:
    Person(int idNum, string fullName) {
        id = idNum;
        name = fullName;
    }
    int getId() { return id; }
    string getName() { return name; }
};

class Manager : public Person { public: Manager(int i, string n) : Person(i, n) {} };
class Employee : public Person { public: Employee(int i, string n) : Person(i, n) {} };
class Guest : public Person { public: Guest(int i, string n) : Person(i, n) {} };

// ==========================================
// 3. THE HOTEL SYSTEM (File I/O Engine)
// ==========================================
class HotelSystem {
private:
    vector<Room> rooms;

public:
    HotelSystem() { 
        loadRoomsFromFile(); 
    }

    void loadRoomsFromFile() {
        ifstream myFile("rooms.csv"); 
        if (!myFile.is_open()) return; 

        string line;
        while (getline(myFile, line)) { 
            stringstream ss(line);
            string numStr, type, priceStr, bookedStr; 

            getline(ss, numStr, ',');
            getline(ss, type, ',');
            getline(ss, priceStr, ',');
            getline(ss, bookedStr, ','); 

            if (!numStr.empty()) {
                try {
                    int num = stoi(numStr);        
                    double price = stod(priceStr); 
                    bool booked = (!bookedStr.empty()) ? stoi(bookedStr) : false;
                    rooms.push_back(Room(num, type, price, booked));
                } catch (...) {
                    continue; 
                }
            }
        }
        myFile.close();
    }

    void saveRoomsToFile() {
        ofstream myFile("rooms.csv"); 
        for (int i = 0; i < rooms.size(); i++) {
            myFile << rooms[i].getRoomNumber() << "," 
                   << rooms[i].getType() << "," 
                   << rooms[i].getPrice() << ","
                   << rooms[i].getIsBooked() << "\n"; 
        }
        myFile.close();
    }

    void addManager(int id, string name) {
        Manager newMgr(id, name);
        ofstream file("managers.csv", ios::app); 
        file << newMgr.getId() << "," << newMgr.getName() << "\n";
        file.close();
        cout << "Success! Saved to managers.csv\n";
    }

    void addEmployee(int id, string name) {
        Employee newEmp(id, name);
        ofstream file("employees.csv", ios::app);
        file << newEmp.getId() << "," << newEmp.getName() << "\n";
        file.close();
        cout << "Success! Saved to employees.csv\n";
    }

    void addGuest(int id, string name) {
        Guest newGuest(id, name);
        ofstream file("guests.csv", ios::app);
        file << newGuest.getId() << "," << newGuest.getName() << "\n";
        file.close();
        cout << "Success! Saved to guests.csv\n";
    }

    void addRoom(int rNum, string t, double p) {
        for (int i = 0; i < rooms.size(); i++) {
            if (rooms[i].getRoomNumber() == rNum) {
                cout << "Error: Room " << rNum << " already exists!\n";
                return;
            }
        }
        rooms.push_back(Room(rNum, t, p, false));
        saveRoomsToFile(); 
        cout << "Success! Room " << rNum << " has been added to the database.\n";
    }

    void displayAllRooms() {
        if (rooms.empty()) {
            cout << "No rooms available right now. Please add a room first.\n";
            return;
        }
        cout << "\n--- All Hotel Rooms ---\n";
        for (int i = 0; i < rooms.size(); i++) {
            rooms[i].displayRoom();
        }
    }

    void bookRoom(int rNum) {
        for (int i = 0; i < rooms.size(); i++) {
            if (rooms[i].getRoomNumber() == rNum) {
                if (rooms[i].getIsBooked() == true) {
                    cout << "Sorry, Room " << rNum << " is already booked!\n";
                } else {
                    rooms[i].book(); 
                    saveRoomsToFile();    
                    cout << "Success! You have booked Room " << rNum << ".\n";
                }
                return; 
            }
        }
        cout << "Error: Room " << rNum << " does not exist.\n";
    }

    void checkoutRoom(int rNum) {
        for (int i = 0; i < rooms.size(); i++) {
            if (rooms[i].getRoomNumber() == rNum) {
                if (rooms[i].getIsBooked() == false) {
                    cout << "Room " << rNum << " is not currently booked.\n";
                } else {
                    rooms[i].checkout(); 
                    saveRoomsToFile();    
                    cout << "Checkout complete! Room " << rNum << " is now available.\n";
                }
                return; 
            }
        }
        cout << "Error: Room " << rNum << " does not exist.\n";
    }
};

// ==========================================
// 4. MAIN MENU LOOP
// ==========================================
int main() {
    HotelSystem myHotel;
    int choice;

    while (true) {
        cout << "\n====================================" << endl;
        cout << "  HOTEL SYSTEM DASHBOARD" << endl;
        cout << "====================================" << endl;
        cout << "1. Add a New Room\n";
        cout << "2. View All Rooms\n";
        cout << "3. Book a Room\n";
        cout << "4. Checkout of a Room\n";
        cout << "5. Add a Person (Manager/Employee/Guest)\n";
        cout << "6. Exit Program\n";
        cout << "Enter your choice: ";
        
        cin >> choice;

        // === THE SAFETY NET ===
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            cout << "\n[ERROR] Invalid input! Please type a number.\n";
            continue; 
        }

        if (choice == 1) {
            int num; string type; double price;
            cout << "Enter Room Number (e.g. 101): "; cin >> num;
            cout << "Enter Type (Single/Double/Suite): "; cin >> type;
            cout << "Enter Price (e.g. 150): "; cin >> price;
            myHotel.addRoom(num, type, price);
            
        } else if (choice == 2) {
            myHotel.displayAllRooms();
            
        } else if (choice == 3) {
            int num;
            cout << "Enter the Room Number you want to book: "; cin >> num;
            myHotel.bookRoom(num); 

        } else if (choice == 4) {
            int num;
            cout << "Enter the Room Number to checkout: "; cin >> num;
            myHotel.checkoutRoom(num);

        } else if (choice == 5) {
            int roleChoice, id; 
            string name;
            
            cout << "\n--- Add a New Person ---\n";
            cout << "1. Manager\n2. Employee\n3. Guest\nSelect Role: ";
            cin >> roleChoice;

            if (cin.fail()) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Invalid input. Returning to menu.\n";
                continue;
            }
            
            cout << "Enter ID Number: "; cin >> id;
            if (cin.fail()) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Invalid input. Returning to menu.\n";
                continue;
            }

            cout << "Enter First Name: "; cin >> name;

            if (roleChoice == 1) myHotel.addManager(id, name);
            else if (roleChoice == 2) myHotel.addEmployee(id, name);
            else if (roleChoice == 3) myHotel.addGuest(id, name);
            else cout << "Invalid Role Choice.\n";

        } else if (choice == 6) {
            cout << "Data saved securely. Shutting down system. Goodnight!\n";
            break;
            
        } else {
            cout << "Invalid choice. Please enter a number between 1 and 6.\n";
        }
    }
    
    return 0;
}
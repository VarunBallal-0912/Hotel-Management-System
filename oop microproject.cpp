#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Hotel {
    int room_no;
    string name;
    string address;
    string phone;

public:
    void mainMenu();   // Display main menu
    void add();        // Book a room
    void display();    // Display customer record
    void showRooms();  // Display all allotted rooms
    int check(int);    // Check room status
    void bill();       // Show the bill for a specific room
};

// Display main menu
void Hotel::mainMenu() {
    int choice;
    do {
        cout << "\n*** Hotel Management ***\n";
        cout << "1. Book a Room\n";
        cout << "2. View Customer Record\n";
        cout << "3. Show Allotted Rooms\n";
        cout << "4. Show Bill\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: add(); break;
            case 2: display(); break;
            case 3: showRooms(); break;
            case 4: bill(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice, please try again.\n";
        }
    } while (choice != 5);
}

// Book a room
void Hotel::add() {
    ofstream fout("Record.dat", ios::app);
    if (!fout) {
        cout << "Error opening file.\n";
        return;
    }
    int r;
    cout << "\nEnter Room Number (1-50): ";
    cin >> r;

    if (check(r)) {
        cout << "Sorry, room is already booked.\n";
    } else {
        room_no = r;
        cin.ignore(); // Clear the newline character left by cin
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Address: ";
        getline(cin, address);
        cout << "Enter Phone: ";
        getline(cin, phone);

        fout << room_no << ' ' << name << ' ' << address << ' ' << phone << '\n';
        cout << "Room booked successfully!\n";
    }
    fout.close();
}

// Display customer record for a specific room
void Hotel::display() {
    ifstream fin("Record.dat");
    if (!fin) {
        cout << "Error opening file.\n";
        return;
    }
    int r, found = 0;
    cout << "\nEnter Room Number: ";
    cin >> r;

    while (fin >> room_no) {
        fin.ignore(); // Skip space
        getline(fin, name, ' ');
        getline(fin, address, ' ');
        getline(fin, phone);
        if (room_no == r) {
            cout << "\nRoom Number: " << room_no;
            cout << "\nName: " << name;
            cout << "\nAddress: " << address;
            cout << "\nPhone: " << phone << '\n';
            found = 1;
            break;
        }
    }

    if (!found) {
        cout << "Room not found or vacant.\n";
    }
    fin.close();
}

// Show all booked rooms
void Hotel::showRooms() {
    ifstream fin("Record.dat");
    if (!fin) {
        cout << "Error opening file.\n";
        return;
    }
    cout << "\nAllotted Rooms:\n";
    cout << "Room No.\tName\t\tAddress\t\tPhone\n";

    bool hasRooms = false;
    while (fin >> room_no) {
        fin.ignore(); // Skip space
        getline(fin, name, ' ');
        getline(fin, address, ' ');
        getline(fin, phone);
        cout << room_no << "\t\t" << name << "\t\t" << address << "\t\t" << phone << '\n';
        hasRooms = true;
    }

    if (!hasRooms) {
        cout << "No rooms are currently booked.\n";
    }
    fin.close();
}

// Check if a room is already booked
int Hotel::check(int r) {
    ifstream fin("Record.dat");
    if (!fin) {
        return 0; // If file doesn't open, assume no booking exists
    }
    while (fin >> room_no) {
        fin.ignore(); // Skip space
        getline(fin, name, ' ');
        getline(fin, address, ' ');
        getline(fin, phone);
        if (room_no == r) {
            fin.close();
            return 1;
        }
    }
    fin.close();
    return 0;
}

// Show bill for a specific room
void Hotel::bill() {
    int r;
    cout << "\nEnter Room Number: ";
    cin >> r;

    if (r >= 1 && r <= 30)
        cout << "Your bill is $2000\n";
    else if (r >= 31 && r <= 45)
        cout << "Your bill is $5000\n";
    else if (r >= 46 && r <= 50)
        cout << "Your bill is $7000\n";
    else
        cout << "Invalid room number.\n";
}

int main() {
    Hotel h;
    h.mainMenu();
    return 0;
}

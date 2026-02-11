#include <iostream>
#include <fstream>
using namespace std;

class Bus {
public:
    int seat[40];

    Bus() {
        for (int i = 0; i < 40; i++)
            seat[i] = 0;
    }

    void displaySeats() {
        cout << "\nSeat Availability:\n";
        for (int i = 0; i < 40; i++) {
            if (seat[i] == 0)
                cout << "[" << i + 1 << ":Empty]  ";
            else
                cout << "[" << i + 1 << ":Booked] ";
            if ((i + 1) % 4 == 0) cout << endl;
        }
    }

    void bookSeat() {
        int s;
        cout << "\nEnter seat number to book (1-40): ";
        cin >> s;
        if (s < 1 || s > 40) {
            cout << "Invalid Seat Number!\n";
        } else if (seat[s - 1] == 1) {
            cout << "Seat already booked!\n";
        } else {
            seat[s - 1] = 1;
            cout << "Seat booked successfully!\n";
        }
    }

    void cancelSeat() {
        int s;
        cout << "\nEnter seat number to cancel (1-40): ";
        cin >> s;
        if (s < 1 || s > 40) {
            cout << "Invalid Seat Number!\n";
        } else if (seat[s - 1] == 0) {
            cout << "Seat already empty!\n";
        } else {
            seat[s - 1] = 0;
            cout << "Seat cancellation successful!\n";
        }
    }

    void saveData() {
        ofstream file("data.dat", ios::binary);
        file.write((char*)this, sizeof(*this));
        file.close();
    }

    void loadData() {
        ifstream file("data.dat", ios::binary);
        if (file)
            file.read((char*)this, sizeof(*this));
        file.close();
    }
};

int main() {
    Bus b;
    b.loadData();

    int choice;
    do {
        cout << "\n==============================";
        cout << "\n   BUS RESERVATION SYSTEM";
        cout << "\n==============================";
        cout << "\n1. View Seats";
        cout << "\n2. Book Seat";
        cout << "\n3. Cancel Seat";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            b.displaySeats();
            break;
        case 2:
            b.bookSeat();
            b.saveData();
            break;
        case 3:
            b.cancelSeat();
            b.saveData();
            break;
        case 4:
            cout << "Thank you for using Bus Reservation System!\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}

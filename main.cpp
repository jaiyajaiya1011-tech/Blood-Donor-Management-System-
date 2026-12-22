#include "donor.h"
#include <limits>

int main() {
    DonorManager manager;
    int choice;

    do {
        cout << "\n====================================";
        cout << "\n     BLOOD DONOR MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Register New Donor";
        cout << "\n2. View All Donors";
        cout << "\n3. Search By Blood Group";
        cout << "\n4. Search By Donor Name";
        cout << "\n5. Search By City";
        cout << "\n6. Update Donor Details";
        cout << "\n7. Delete Donor Record";
        cout << "\n8. Exit";
        cout << "\n====================================";
        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: manager.addDonor(); break;
            case 2: manager.viewDonors(); break;
            case 3: manager.searchByBloodGroup(); break;
            case 4: manager.searchByName(); break;
            case 5: manager.searchByCity(); break;
            case 6: manager.updateDonor(); break;
            case 7: manager.deleteDonor(); break;
            case 8:
                cout << "\nThank you for using our system!\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}

#include "donor.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

vector<Donor> DonorManager::loadDonors() {
    vector<Donor> donors;
    ifstream file("donors.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Donor d;
        string id;

        getline(ss, id, '|');
        getline(ss, d.name, '|');
        getline(ss, d.age, '|');
        getline(ss, d.gender, '|');
        getline(ss, d.bloodGroup, '|');
        getline(ss, d.phone, '|');
        getline(ss, d.city, '|');

        if (!id.empty()) {
            d.id = stoi(id);
            donors.push_back(d);
        }
    }

    file.close();
    return donors;
}

void DonorManager::displayDonor(const Donor& d) {
    cout << "\nDonor ID: " << d.id;
    cout << "\nName: " << d.name;
    cout << "\nAge: " << d.age;
    cout << "\nGender: " << d.gender;
    cout << "\nBlood Group: " << d.bloodGroup;
    cout << "\nPhone: " << d.phone;
    cout << "\nCity: " << d.city << "\n";
}

void DonorManager::addDonor() {
    Donor d;
    vector<Donor> donors = loadDonors();

    d.id = 1;
    if (!donors.empty()) {
        d.id = donors.back().id + 1;
    }

    cout << "\nEnter Donor Name: ";
    getline(cin, d.name);

    cout << "Enter Age: ";
    getline(cin, d.age);

    cout << "Enter Gender: ";
    getline(cin, d.gender);

    cout << "Enter Blood Group: ";
    getline(cin, d.bloodGroup);

    transform(d.bloodGroup.begin(), d.bloodGroup.end(),
              d.bloodGroup.begin(), ::toupper);

    cout << "Enter Phone Number: ";
    getline(cin, d.phone);

    cout << "Enter City: ";
    getline(cin, d.city);

    ofstream file("donors.txt", ios::app);

    file << d.id << "|" << d.name << "|"
         << d.age << "|" << d.gender << "|"
         << d.bloodGroup << "|" << d.phone
         << "|" << d.city << "\n";

    file.close();

    cout << "\nDonor registered successfully!";
    cout << "\nYour Donor ID is: " << d.id << "\n";
}

void DonorManager::viewDonors() {
    vector<Donor> donors = loadDonors();

    if (donors.empty()) {
        cout << "\nNo donor records found.\n";
        return;
    }

    cout << "\n===== REGISTERED DONORS =====\n";

    for (const Donor& d : donors) {
        displayDonor(d);
        cout << "--------------------------\n";
    }
}

void DonorManager::searchByBloodGroup() {
    string group;

    cout << "\nEnter Blood Group: ";
    getline(cin, group);

    transform(group.begin(), group.end(),
              group.begin(), ::toupper);

    vector<Donor> donors = loadDonors();
    bool found = false;

    for (const Donor& d : donors) {
        if (d.bloodGroup == group) {
            displayDonor(d);
            found = true;
        }
    }

    if (!found) {
        cout << "\nNo donors found for "
             << group << ".\n";
    }
}

void DonorManager::searchByName() {
    string name;

    cout << "\nEnter Donor Name: ";
    getline(cin, name);

    vector<Donor> donors = loadDonors();
    bool found = false;

    transform(name.begin(), name.end(),
              name.begin(), ::tolower);

    for (const Donor& d : donors) {
        string donorName = d.name;

        transform(donorName.begin(), donorName.end(),
                  donorName.begin(), ::tolower);

        if (donorName.find(name) != string::npos) {
            displayDonor(d);
            found = true;
        }
    }

    if (!found) {
        cout << "\nDonor not found.\n";
    }
}

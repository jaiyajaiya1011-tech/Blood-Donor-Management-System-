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
        getline(ss, d.city);

        if (!id.empty()) {
            d.id = stoi(id);
            donors.push_back(d);
        }
    }

    return donors;
}

void DonorManager::saveDonors(const vector<Donor>& donors) {
    ofstream file("donors.txt");

    for (const Donor& d : donors) {
        file << d.id << "|" << d.name << "|"
             << d.age << "|" << d.gender << "|"
             << d.bloodGroup << "|" << d.phone
             << "|" << d.city << "\n";
    }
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
    vector<Donor> donors = loadDonors();
    Donor d;

    d.id = donors.empty() ? 1 : donors.back().id + 1;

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

    donors.push_back(d);
    saveDonors(donors);

    cout << "\nDonor registered successfully!";
    cout << "\nDonor ID: " << d.id << "\n";
}

void DonorManager::viewDonors() {
    vector<Donor> donors = loadDonors();

    if (donors.empty()) {
        cout << "\nNo donor records found.\n";
        return;
    }

    for (const Donor& d : donors) {
        displayDonor(d);
        cout << "------------------------\n";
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

    if (!found)
        cout << "\nNo donors found for " << group << ".\n";
}

void DonorManager::searchByName() {
    string name;
    cout << "\nEnter Donor Name: ";
    getline(cin, name);

    transform(name.begin(), name.end(),
              name.begin(), ::tolower);

    vector<Donor> donors = loadDonors();
    bool found = false;

    for (const Donor& d : donors) {
        string donorName = d.name;

        transform(donorName.begin(), donorName.end(),
                  donorName.begin(), ::tolower);

        if (donorName.find(name) != string::npos) {
            displayDonor(d);
            found = true;
        }
    }

    if (!found)
        cout << "\nDonor not found.\n";
}

void DonorManager::searchByCity() {
    string city;
    cout << "\nEnter City: ";
    getline(cin, city);

    transform(city.begin(), city.end(),
              city.begin(), ::tolower);

    vector<Donor> donors = loadDonors();
    bool found = false;

    for (const Donor& d : donors) {
        string donorCity = d.city;

        transform(donorCity.begin(), donorCity.end(),
                  donorCity.begin(), ::tolower);

        if (donorCity.find(city) != string::npos) {
            displayDonor(d);
            found = true;
        }
    }

    if (!found)
        cout << "\nNo donors found in this city.\n";
}

void DonorManager::updateDonor() {
    vector<Donor> donors = loadDonors();
    int id;

    cout << "\nEnter Donor ID to Update: ";
    cin >> id;
    cin.ignore();

    for (Donor& d : donors) {
        if (d.id == id) {
            cout << "Enter New Name: ";
            getline(cin, d.name);

            cout << "Enter New Age: ";
            getline(cin, d.age);

            cout << "Enter New Gender: ";
            getline(cin, d.gender);

            cout << "Enter New Blood Group: ";
            getline(cin, d.bloodGroup);

            transform(d.bloodGroup.begin(), d.bloodGroup.end(),
                      d.bloodGroup.begin(), ::toupper);

            cout << "Enter New Phone: ";
            getline(cin, d.phone);

            cout << "Enter New City: ";
            getline(cin, d.city);

            saveDonors(donors);
            cout << "\nDonor updated successfully!\n";
            return;
        }
    }

    cout << "\nDonor ID not found.\n";
}

void DonorManager::deleteDonor() {
    vector<Donor> donors = loadDonors();
    int id;

    cout << "\nEnter Donor ID to Delete: ";
    cin >> id;
    cin.ignore();

    auto it = remove_if(donors.begin(), donors.end(),
        [id](const Donor& d) {
            return d.id == id;
        });

    if (it == donors.end()) {
        cout << "\nDonor ID not found.\n";
        return;
    }

    donors.erase(it, donors.end());
    saveDonors(donors);

    cout << "\nDonor deleted successfully!\n";
}
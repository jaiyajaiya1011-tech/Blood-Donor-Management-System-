#ifndef DONOR_H
#define DONOR_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Donor {
    int id;
    string name;
    string age;
    string gender;
    string bloodGroup;
    string phone;
    string city;
};

class DonorManager {
public:
    void addDonor();
    void viewDonors();
    void searchByBloodGroup();
    void searchByName();
    void searchByCity();
    void updateDonor();
    void deleteDonor();

private:
    vector<Donor> loadDonors();
    void saveDonors(const vector<Donor>& donors);
    void displayDonor(const Donor& donor);
};

#endif
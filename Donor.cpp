#include "Donor.h"

int Donor::totalDonors = 0;

Donor::Donor() : Person(), donorID(0), bloodGroup("Unknown"),
    donationCount(0), weight(0), isEligible(false), isVerified(false) {}

Donor::Donor(int id, string name, int age, string gender, string contact,
             string bloodGroup, float weight)
    : Person(name, age, gender, contact), donorID(id),
      bloodGroup(bloodGroup), donationCount(0), weight(weight), isVerified(false) 
{
    totalDonors++;
    checkEligibility();
}

int Donor::getDonorID() const { return donorID; }
string Donor::getBloodGroup() const { return bloodGroup; }
int Donor::getDonationCount() const { return donationCount; }
float Donor::getWeight() const { return weight; }
bool Donor::getEligibility() const { return isEligible; }
bool Donor::getVerified() const { return isVerified; }
int Donor::getTotalDonors() { return totalDonors; }

void Donor::setBloodGroup(string bg) { bloodGroup = bg; }
void Donor::setWeight(float w) { weight = w; checkEligibility(); }
void Donor::setVerified(bool v) { isVerified = v; }

void Donor::checkEligibility() {
    // Eligible if age 18-65 and weight >= 50kg
    isEligible = (age >= 18 && age <= 65 && weight >= 50.0);
}

void Donor::incrementDonationCount() {
    donationCount++;
}

void Donor::displayInfo() const {
    cout << "\n--- Donor Info ---" << endl;
    cout << "ID       : " << donorID << endl;
    cout << "Name     : " << name << endl;
    cout << "Age      : " << age << endl;
    cout << "Gender   : " << gender << endl;
    cout << "Contact  : " << contact << endl;
    cout << "Blood Grp: " << bloodGroup << endl;
    cout << "Weight   : " << weight << " kg" << endl;
    cout << "Donations: " << donationCount << endl;
    cout << "Eligible : " << (isEligible ? "Yes" : "No") << endl;
    cout << "Verified : " << (isVerified ? "YES - Face Verified" : "NO - Not Verified Yet") << endl;
}

bool Donor::operator>(const Donor& other) const {
    return donationCount > other.donationCount;
}

bool Donor::operator==(const Donor& other) const {
    return bloodGroup == other.bloodGroup;
}

void printDonorSummary(const Donor& d) {
    cout << "[Donor] " << d.name << " | Blood: " << d.bloodGroup
         << " | Donations: " << d.donationCount
         << " | Eligible: " << (d.isEligible ? "Yes" : "No")
         << " | Verified: " << (d.isVerified ? "YES" : "NO") << endl;
}

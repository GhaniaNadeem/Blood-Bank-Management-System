#include "BloodComponent.h"

BloodComponent::BloodComponent() : bloodType("Unknown"), component("Whole Blood"),
    quantityUnits(0), expiryDate("N/A"), storageCondition("2-6C") {}

BloodComponent::BloodComponent(string bloodType, string component, int quantity,
                               string expiry, string storage)
    : bloodType(bloodType), component(component), quantityUnits(quantity),
      expiryDate(expiry), storageCondition(storage) {}

string BloodComponent::getBloodType() const { return bloodType; }
string BloodComponent::getComponent() const { return component; }
int BloodComponent::getQuantity() const { return quantityUnits; }
string BloodComponent::getExpiryDate() const { return expiryDate; }

void BloodComponent::setQuantity(int q) { quantityUnits = q; }

void BloodComponent::addStock(int units) {
    quantityUnits += units;
    cout << units << " units of " << bloodType << " " << component << " added. Total: " << quantityUnits << endl;
}

bool BloodComponent::removeStock(int units) {
    if (quantityUnits >= units) {
        quantityUnits -= units;
        cout << units << " units of " << bloodType << " issued. Remaining: " << quantityUnits << endl;
        return true;
    }
    cout << "Insufficient stock! Available: " << quantityUnits << " units." << endl;
    return false;
}

bool BloodComponent::isExpired(string currentDate) const {
    // Simple string comparison (format: YYYY-MM-DD)
    return currentDate > expiryDate;
}

bool BloodComponent::isCompatible(string patientBloodType) const {
    // O- is universal donor
    if (bloodType == "O-") return true;
    // O+ can donate to positive types
    if (bloodType == "O+" && (patientBloodType == "A+" || patientBloodType == "B+"
        || patientBloodType == "AB+" || patientBloodType == "O+")) return true;
    // AB+ is universal recipient (can receive all)
    if (patientBloodType == "AB+") return true;
    // Same blood type always compatible
    return bloodType == patientBloodType;
}

void BloodComponent::displayInfo() const {
    cout << "\n--- Blood Component ---" << endl;
    cout << "Blood Type : " << bloodType << endl;
    cout << "Component  : " << component << endl;
    cout << "Quantity   : " << quantityUnits << " units" << endl;
    cout << "Expiry     : " << expiryDate << endl;
    cout << "Storage    : " << storageCondition << endl;
}

BloodComponent BloodComponent::operator+(const BloodComponent& other) const {
    BloodComponent result = *this;
    if (result.bloodType == other.bloodType && result.component == other.component) {
        result.quantityUnits += other.quantityUnits;
    }
    return result;
}

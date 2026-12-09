#ifndef BLOODCOMPONENT_H
#define BLOODCOMPONENT_H

#include <iostream>
#include <string>
using namespace std;

class BloodComponent {
private:
    string bloodType;      // A+, A-, B+, B-, AB+, AB-, O+, O-
    string component;      // Whole Blood, Plasma, RBC, Platelets
    int quantityUnits;
    string expiryDate;
    string storageCondition;

public:
    BloodComponent();
    BloodComponent(string bloodType, string component, int quantity,
                   string expiry, string storage);

    // Getters
    string getBloodType() const;
    string getComponent() const;
    int getQuantity() const;
    string getExpiryDate() const;

    // Setters
    void setQuantity(int q);

    // Functions
    void addStock(int units);
    bool removeStock(int units);
    bool isExpired(string currentDate) const;
    bool isCompatible(string patientBloodType) const;
    void displayInfo() const;

    // Operator overloading - add two blood components
    BloodComponent operator+(const BloodComponent& other) const;
};

#endif

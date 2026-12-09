#ifndef DONOR_H
#define DONOR_H

#include "Person.h"

class Donor : public Person {
private:
    int donorID;
    string bloodGroup;
    int donationCount;
    float weight;
    bool isEligible;
    bool isVerified;

    static int totalDonors; // static member

public:
    Donor();
    Donor(int id, string name, int age, string gender, string contact,
          string bloodGroup, float weight);

    // Getters
    int getDonorID() const;
    string getBloodGroup() const;
    int getDonationCount() const;
    float getWeight() const;
    bool getEligibility() const;
    bool getVerified() const;
    static int getTotalDonors();

    // Setters
    void setBloodGroup(string bg);
    void setWeight(float w);
    void setVerified(bool v);

    // Functions
    void checkEligibility();
    void incrementDonationCount();
    void displayInfo() const override;

    // Operator overloading - compare donors by donation count
    bool operator>(const Donor& other) const;
    bool operator==(const Donor& other) const;

    // Friend function to display donor summary
    friend void printDonorSummary(const Donor& d);
};

#endif

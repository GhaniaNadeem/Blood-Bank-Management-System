#ifndef DONATIONRECORD_H
#define DONATIONRECORD_H

#include <iostream>
#include <string>
using namespace std;

class DonationRecord {
private:
    int recordID;
    int donorID;
    string donorName;
    string bloodGroup;
    float amountML;
    string donationDate;
    string centerName;

public:
    DonationRecord();
    DonationRecord(int recordID, int donorID, string donorName, string bloodGroup,
                   float amountML, string donationDate, string centerName);

    // Getters
    int getRecordID() const;
    int getDonorID() const;
    string getDonorName() const;
    string getBloodGroup() const;
    float getAmountML() const;
    string getDonationDate() const;

    // Functions
    void displayInfo() const;
};

#endif

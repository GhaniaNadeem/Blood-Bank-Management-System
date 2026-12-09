#include "DonationRecord.h"

DonationRecord::DonationRecord() : recordID(0), donorID(0), donorName("Unknown"),
    bloodGroup("Unknown"), amountML(0), donationDate("N/A"), centerName("N/A") {}

DonationRecord::DonationRecord(int recordID, int donorID, string donorName,
                               string bloodGroup, float amountML,
                               string donationDate, string centerName)
    : recordID(recordID), donorID(donorID), donorName(donorName),
      bloodGroup(bloodGroup), amountML(amountML),
      donationDate(donationDate), centerName(centerName) {}

int DonationRecord::getRecordID() const { return recordID; }
int DonationRecord::getDonorID() const { return donorID; }
string DonationRecord::getDonorName() const { return donorName; }
string DonationRecord::getBloodGroup() const { return bloodGroup; }
float DonationRecord::getAmountML() const { return amountML; }
string DonationRecord::getDonationDate() const { return donationDate; }

void DonationRecord::displayInfo() const {
    cout << "\n--- Donation Record ---" << endl;
    cout << "Record ID  : " << recordID << endl;
    cout << "Donor ID   : " << donorID << endl;
    cout << "Donor Name : " << donorName << endl;
    cout << "Blood Group: " << bloodGroup << endl;
    cout << "Amount     : " << amountML << " mL" << endl;
    cout << "Date       : " << donationDate << endl;
    cout << "Center     : " << centerName << endl;
}

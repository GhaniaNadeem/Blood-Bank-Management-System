#include "TestedBlood.h"

TestedBlood::TestedBlood() : testID(0), donorID(0), bloodType("Unknown"),
    testDate("N/A"), isSafe(false), testResult("Not Tested") {}

TestedBlood::TestedBlood(int testID, int donorID, string bloodType, string testDate)
    : testID(testID), donorID(donorID), bloodType(bloodType),
      testDate(testDate), isSafe(false), testResult("Pending") {}

int TestedBlood::getTestID() const { return testID; }
int TestedBlood::getDonorID() const { return donorID; }
string TestedBlood::getBloodType() const { return bloodType; }
bool TestedBlood::getSafetyStatus() const { return isSafe; }
string TestedBlood::getTestResult() const { return testResult; }

void TestedBlood::conductTest(bool safe, string result) {
    isSafe = safe;
    testResult = result;
    cout << "Test " << testID << " completed. Status: "
         << (isSafe ? "SAFE" : "UNSAFE") << endl;
}

void TestedBlood::displayInfo() const {
    cout << "\n--- Blood Test Record ---" << endl;
    cout << "Test ID   : " << testID << endl;
    cout << "Donor ID  : " << donorID << endl;
    cout << "Blood Type: " << bloodType << endl;
    cout << "Test Date : " << testDate << endl;
    cout << "Status    : " << (isSafe ? "SAFE" : "UNSAFE") << endl;
    cout << "Result    : " << testResult << endl;
}

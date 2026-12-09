#ifndef TESTEDBLOOD_H
#define TESTEDBLOOD_H

#include <iostream>
#include <string>
using namespace std;

class TestedBlood {
private:
    int testID;
    int donorID;
    string bloodType;
    string testDate;
    bool isSafe;        // true = safe, false = unsafe
    string testResult;  // Detailed result notes

public:
    TestedBlood();
    TestedBlood(int testID, int donorID, string bloodType, string testDate);

    // Getters
    int getTestID() const;
    int getDonorID() const;
    string getBloodType() const;
    bool getSafetyStatus() const;
    string getTestResult() const;

    // Functions
    void conductTest(bool safe, string result);
    void displayInfo() const;
};

#endif

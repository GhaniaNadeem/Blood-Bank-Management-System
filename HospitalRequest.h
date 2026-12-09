#ifndef HOSPITALREQUEST_H
#define HOSPITALREQUEST_H

#include <iostream>
#include <string>
using namespace std;

class HospitalRequest {
private:
    int requestID;
    string hospitalName;
    string requiredBloodType;
    int quantityNeeded;
    string priority;    // Normal, Emergency
    string status;      // Pending, Approved, Rejected

public:
    HospitalRequest();
    HospitalRequest(int requestID, string hospitalName, string bloodType,
                    int quantity, string priority);

    // Getters
    int getRequestID() const;
    string getHospitalName() const;
    string getRequiredBloodType() const;
    int getQuantityNeeded() const;
    string getPriority() const;
    string getStatus() const;

    // Functions
    void approveRequest();
    void rejectRequest();
    bool isEmergency() const;
    void displayInfo() const;
};

#endif

#include "HospitalRequest.h"

HospitalRequest::HospitalRequest() : requestID(0), hospitalName("Unknown"),
    requiredBloodType("Unknown"), quantityNeeded(0),
    priority("Normal"), status("Pending") {}

HospitalRequest::HospitalRequest(int requestID, string hospitalName,
                                 string bloodType, int quantity, string priority)
    : requestID(requestID), hospitalName(hospitalName),
      requiredBloodType(bloodType), quantityNeeded(quantity),
      priority(priority), status("Pending") {}

int HospitalRequest::getRequestID() const { return requestID; }
string HospitalRequest::getHospitalName() const { return hospitalName; }
string HospitalRequest::getRequiredBloodType() const { return requiredBloodType; }
int HospitalRequest::getQuantityNeeded() const { return quantityNeeded; }
string HospitalRequest::getPriority() const { return priority; }
string HospitalRequest::getStatus() const { return status; }

void HospitalRequest::approveRequest() {
    status = "Approved";
    cout << "Request " << requestID << " from " << hospitalName << " APPROVED." << endl;
}

void HospitalRequest::rejectRequest() {
    status = "Rejected";
    cout << "Request " << requestID << " from " << hospitalName << " REJECTED." << endl;
}

bool HospitalRequest::isEmergency() const {
    return priority == "Emergency";
}

void HospitalRequest::displayInfo() const {
    cout << "\n--- Hospital Request ---" << endl;
    cout << "Request ID : " << requestID << endl;
    cout << "Hospital   : " << hospitalName << endl;
    cout << "Blood Type : " << requiredBloodType << endl;
    cout << "Quantity   : " << quantityNeeded << " units" << endl;
    cout << "Priority   : " << priority << endl;
    cout << "Status     : " << status << endl;
}

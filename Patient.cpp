#include "Patient.h"

Patient::Patient() : Person(), patientID(0), requiredBloodGroup("Unknown"),
    disease("None"), urgencyLevel("Low"), hospitalName("Unknown") {}

Patient::Patient(int id, string name, int age, string gender, string contact,
                 string bloodGroup, string disease, string urgency, string hospital)
    : Person(name, age, gender, contact), patientID(id),
      requiredBloodGroup(bloodGroup), disease(disease),
      urgencyLevel(urgency), hospitalName(hospital) {}

int Patient::getPatientID() const { return patientID; }
string Patient::getRequiredBloodGroup() const { return requiredBloodGroup; }
string Patient::getDisease() const { return disease; }
string Patient::getUrgencyLevel() const { return urgencyLevel; }
string Patient::getHospitalName() const { return hospitalName; }

void Patient::setUrgencyLevel(string urgency) { urgencyLevel = urgency; }
void Patient::setRequiredBloodGroup(string bg) { requiredBloodGroup = bg; }

bool Patient::isUrgent() const {
    return urgencyLevel == "High";
}

void Patient::displayInfo() const {
    cout << "\n--- Patient Info ---" << endl;
    cout << "ID        : " << patientID << endl;
    cout << "Name      : " << name << endl;
    cout << "Age       : " << age << endl;
    cout << "Gender    : " << gender << endl;
    cout << "Contact   : " << contact << endl;
    cout << "Blood Req : " << requiredBloodGroup << endl;
    cout << "Disease   : " << disease << endl;
    cout << "Urgency   : " << urgencyLevel << endl;
    cout << "Hospital  : " << hospitalName << endl;
}

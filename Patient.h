#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"

class Patient : public Person {
private:
    int patientID;
    string requiredBloodGroup;
    string disease;
    string urgencyLevel; // Low, Medium, High
    string hospitalName;

public:
    Patient();
    Patient(int id, string name, int age, string gender, string contact,
            string bloodGroup, string disease, string urgency, string hospital);

    // Getters
    int getPatientID() const;
    string getRequiredBloodGroup() const;
    string getDisease() const;
    string getUrgencyLevel() const;
    string getHospitalName() const;

    // Setters
    void setUrgencyLevel(string urgency);
    void setRequiredBloodGroup(string bg);

    // Functions
    void displayInfo() const override;
    bool isUrgent() const;
};

#endif

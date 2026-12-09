#ifndef STAFF_H
#define STAFF_H

#include "Person.h"

class Staff : public Person {
private:
    int staffID;
    string role;       // e.g., Lab Technician, Manager
    string shift;      // Morning, Evening, Night
    float salary;

public:
    Staff();
    Staff(int id, string name, int age, string gender, string contact,
          string role, string shift, float salary);

    // Getters
    int getStaffID() const;
    string getRole() const;
    string getShift() const;
    float getSalary() const;

    // Setters
    void setRole(string role);
    void setShift(string shift);
    void setSalary(float salary);

    // Functions
    void displayInfo() const override;
    void performDuty() const;
};

#endif

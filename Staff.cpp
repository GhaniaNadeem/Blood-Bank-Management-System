#include "Staff.h"

Staff::Staff() : Person(), staffID(0), role("Unknown"),
    shift("Morning"), salary(0.0) {}

Staff::Staff(int id, string name, int age, string gender, string contact,
             string role, string shift, float salary)
    : Person(name, age, gender, contact), staffID(id),
      role(role), shift(shift), salary(salary) {}

int Staff::getStaffID() const { return staffID; }
string Staff::getRole() const { return role; }
string Staff::getShift() const { return shift; }
float Staff::getSalary() const { return salary; }

void Staff::setRole(string r) { role = r; }
void Staff::setShift(string s) { shift = s; }
void Staff::setSalary(float s) { salary = s; }

void Staff::performDuty() const {
    cout << name << " (" << role << ") is on " << shift << " shift." << endl;
}

void Staff::displayInfo() const {
    cout << "\n--- Staff Info ---" << endl;
    cout << "ID      : " << staffID << endl;
    cout << "Name    : " << name << endl;
    cout << "Age     : " << age << endl;
    cout << "Gender  : " << gender << endl;
    cout << "Contact : " << contact << endl;
    cout << "Role    : " << role << endl;
    cout << "Shift   : " << shift << endl;
    cout << "Salary  : Rs. " << salary << endl;
}

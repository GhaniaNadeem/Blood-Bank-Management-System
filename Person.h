#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// Abstract Base Class
class Person {
protected:
    string name;
    int age;
    string gender;
    string contact;

public:
    Person();
    Person(string name, int age, string gender, string contact);

    // Getters
    string getName() const;
    int getAge() const;
    string getGender() const;
    string getContact() const;

    // Setters
    void setName(string name);
    void setAge(int age);
    void setGender(string gender);
    void setContact(string contact);

    // Pure virtual function - makes Person abstract
    virtual void displayInfo() const = 0;

    // Virtual destructor
    virtual ~Person() {}
};

#endif

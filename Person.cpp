#include "Person.h"

Person::Person() : name("Unknown"), age(0), gender("Unknown"), contact("N/A") {}

Person::Person(string name, int age, string gender, string contact)
    : name(name), age(age), gender(gender), contact(contact) {}

string Person::getName() const { return name; }
int Person::getAge() const { return age; }
string Person::getGender() const { return gender; }
string Person::getContact() const { return contact; }

void Person::setName(string n) { name = n; }
void Person::setAge(int a) { age = a; }
void Person::setGender(string g) { gender = g; }
void Person::setContact(string c) { contact = c; }

#include "Patient.h"

#include <iostream>
#include <string>
using namespace std;

Patient::Patient() : Person(), age(0), gender(""), balance(0.0f) {}

Patient::Patient(int id, const string& name, int age, const string& gender, const string& contact, const string& password, float balance): Person(id, name, contact, password), age(age), gender(gender), balance(balance) 
{}

Patient::~Patient() {}

void Patient::displayInfo() const {
    cout << "Patient [ID: " << id << "] " << name << " | Age: " << age << " | Gender: " << gender << " | Balance: PKR " << balance << endl;
}

string Patient::getRole() const { 
    return "Patient"; 
}

int Patient::getAge() const { 
    return age; 
}
string Patient::getGender() const { 
    return gender;
 }
float Patient::getBalance() const {
    return balance; 
}

void Patient::setAge(int age) { 
    this->age = age; 
}
void Patient::setGender(const string& gender) { 
    this->gender = gender; 
}
void Patient::setBalance(float balance) { 
    this->balance = balance; 
}

Patient& Patient::operator+=(float amount) {
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(float amount) {
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const Patient& p) {
    os << "Patient [ID: " << p.id << "] " << p.name << " | Age: " << p.age << " | Gender: " << p.gender << " | Contact: " << p.contact << " | Balance: PKR " << p.balance;
    return os;
}

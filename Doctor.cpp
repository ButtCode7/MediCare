#include "Doctor.h"
using namespace std;
#include <iostream>
#include <string>


Doctor::Doctor() : Person(), specialization(""), fee(0.0f) {}

Doctor::Doctor(int id, const string& name, const string& specialization, const string& contact, const string& password, float fee) : Person(id, name, contact, password), specialization(specialization), fee(fee) 
{}

Doctor::~Doctor() {}

void Doctor::displayInfo() const {
    cout << "Dr. " << name << " | " << specialization << " | Fee: PKR " << fee << endl;
}

string Doctor::getRole() const { 
    return "Doctor"; 
}

string Doctor::getSpecialization() const { 
    return specialization; 
}
float Doctor::getFee() const { 
    return fee; 
}

void Doctor::setSpecialization(const string& spec) { 
    specialization = spec;
}
void Doctor::setFee(float fee) { 
    this->fee = fee; 
}

bool Doctor::operator==(const Doctor& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const Doctor& d) {
    os << "Doctor [ID: " << d.id << "] Dr. " << d.name << " | Spec: " << d.specialization << " | Contact: " << d.contact << " | Fee: PKR " << d.fee;
    return os;
}
#ifndef DOCTOR_H
#define DOCTOR_H
#include <iostream>
#include <string>

#include "Person.h"
using namespace std;



class Doctor : public Person {
private:
    string specialization;
    float fee;

public:
    Doctor();
    Doctor(int id, const string& name, const string& specialization, const string& contact, const string& password, float fee);
    ~Doctor() override;

    void displayInfo() const override;
    string getRole() const override;

    string getSpecialization() const;
    float getFee() const;

    void setSpecialization(const string& spec);
    void setFee(float fee);

    bool operator==(const Doctor& other) const;
    friend ostream& operator<<(ostream& os, const Doctor& d);
};

#endif
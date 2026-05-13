#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"

#include <iostream>
#include <string>

using namespace std;

class Patient : public Person {
private:
    int age;
    string gender;
    float balance;

public:
    Patient();
    Patient(int id, const string& name, int age, const string& gender, const string& contact, const string& password, float balance);
    ~Patient() override;

    void displayInfo() const override;
    string getRole() const override;

    int getAge() const;
    string getGender() const;
    float getBalance() const;

    void setAge(int age);
    void setGender(const string& gender);
    void setBalance(float balance);

    Patient& operator+=(float amount);   
    Patient& operator-=(float amount);   
    bool operator==(const Patient& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Patient& p);
};

#endif

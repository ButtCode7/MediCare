#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>

#include "Person.h"

using namespace std;

class Admin : public Person {
public:
    Admin();
    Admin(int id, const string& name, const string& password);
    ~Admin() override;

    void displayInfo() const override;
    string getRole() const override;
};

#endif

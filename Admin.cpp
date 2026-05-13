#include "Admin.h"
#include <iostream>
#include <string>
using namespace std;

Admin::Admin() : Person() {}

Admin::Admin(int id, const string& name, const string& password) : Person(id, name, "", password) {}

Admin::~Admin() {}

void Admin::displayInfo() const {
    cout << "Admin [ID: " << id << "] " << name << endl;
}

string Admin::getRole() const { return "Admin"; }

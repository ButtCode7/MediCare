#include "Person.h"
#include <iostream>
#include <string>
using namespace std;

Person::Person() : id(0), name(""), contact(""), password("") {}

Person::Person(int id, const string& name, const string& contact, const string& password) : id(id), name(name), contact(contact), password(password) {}

Person::~Person() {}

int Person::getId() const { 
    return id; 
}
string Person::getName() const { 
    return name; 
}
string Person::getContact() const { 
    return contact; 
}
string Person::getPassword() const { 
    return password; 
}

void Person::setId(int id) { 
    this->id = id; 
}
void Person::setName(const string& name) {
     this->name = name; 
    }
void Person::setContact(const string& contact) { 
    this->contact = contact; 
}
void Person::setPassword(const string& password) { 
    this->password = password; 
}

bool Person::authenticate(int inputId, const string& inputPassword) const {
    return (id == inputId && password == inputPassword);
}

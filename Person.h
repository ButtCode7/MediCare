#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

using namespace std;

class Person {
protected:
    int id;
    string name;
    string contact;
    string password;

public:
    Person();
    Person(int id, const string& name, const string& contact, const string& password);
    virtual ~Person();

    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;

    int getId() const;
    string getName() const;
    string getContact() const;
    string getPassword() const;

    void setId(int id);
    void setName(const string& name);
    void setContact(const string& contact);
    void setPassword(const string& password);

    bool authenticate(int inputId, const string& inputPassword) const;
};

#endif

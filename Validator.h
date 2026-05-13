#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <iostream>
#include <string>
using namespace std;

class Validator {
public:
    static bool isValidId(int id);
    static bool isValidDate(const string& date);
    static bool isValidTimeSlot(const string& slot);
    static bool isValidContact(const string& contact);
    static bool isValidPassword(const string& password);
    static bool isPositiveFloat(float value);
    static bool isValidMenuChoice(int choice, int min, int max);
};

#endif

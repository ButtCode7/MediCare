#include "Validator.h"
#include <iostream>
#include <string>
using namespace std;

bool Validator::isValidId(int id) {
    return id > 0;
}

bool Validator::isValidDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '-' || date[5] != '-') return false;

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;
    if (year < 2025) return false;

    return true;
}

bool Validator::isValidTimeSlot(const string& slot) {
    string validSlots[] = {"09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00"};
    for (int i = 0; i < 8; i++) {
        if (slot == validSlots[i]) return true;
    }
    return false;
}

bool Validator::isValidContact(const string& contact) {
    if (contact.length() != 11) 
        return false;
    for (char c : contact) {
        if (c < '0' || c > '9') 
            return false;
    }
    return true;
}

bool Validator::isValidPassword(const string& password) {
    return password.length() >= 6;
}

bool Validator::isPositiveFloat(float value) {
    return value > 0.0f;
}

bool Validator::isValidMenuChoice(int choice, int min, int max) {
    return choice >= min && choice <= max;
}

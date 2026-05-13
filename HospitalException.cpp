#include "HospitalException.h"
#include <sstream>

#include <string>
#include <iostream>
using namespace std;


HospitalException::HospitalException() : message("Unknown error.") {}
HospitalException::HospitalException(const string& msg) : message(msg) {}
HospitalException::~HospitalException() {}
string HospitalException::what() const { return message; }

FileNotFoundException::FileNotFoundException(const string& filename) : HospitalException("File not found: " + filename) {}

InsufficientFundsException::InsufficientFundsException(float required, float available) : HospitalException("Insufficient funds. Required: PKR " + to_string(required) + ", Available: PKR " + to_string(available)) {}

InvalidInputException::InvalidInputException(const string& detail) : HospitalException("Invalid input: " + detail) {}

SlotUnavailableException::SlotUnavailableException(const string& slot, const string& date) : HospitalException("Slot " + slot + " on " + date + " is already booked.") {}

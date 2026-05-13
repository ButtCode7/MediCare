#ifndef HOSPITAL_EXCEPTION_H
#define HOSPITAL_EXCEPTION_H

#include <string>

#include <string>
#include <iostream>
using namespace std;

class HospitalException {
protected:
    string message;

public:
    HospitalException();
    HospitalException(const string& msg);
    virtual ~HospitalException();
    virtual string what() const;
};

class FileNotFoundException : public HospitalException {
public:
    FileNotFoundException(const string& filename);
};

class InsufficientFundsException : public HospitalException {
public:
    InsufficientFundsException(float required, float available);
};

class InvalidInputException : public HospitalException {
public:
    InvalidInputException(const string& detail);
};

class SlotUnavailableException : public HospitalException {
public:
    SlotUnavailableException(const string& slot, const string& date);
};

#endif

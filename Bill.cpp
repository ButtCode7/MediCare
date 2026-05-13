#include "Bill.h"

#include <string>
#include <iostream>
using namespace std;

Bill::Bill() : billId(0), patientId(0), appointmentId(0), amount(0.0f), status(""), date("") {}

Bill::Bill(int billId, int patientId, int appointmentId, float amount, const string& status, const string& date) : billId(billId), patientId(patientId), appointmentId(appointmentId), amount(amount), status(status), date(date) {}

Bill::~Bill() {}

int Bill::getId() const { 
    return billId; 
}
int Bill::getPatientId() const { 
    return patientId; 
}
int Bill::getAppointmentId() const { 
    return appointmentId; 
}
float Bill::getAmount() const { 
    return amount; 
}
string Bill::getStatus() const { 
    return status; 
}
string Bill::getDate() const { 
    return date; 
}

void Bill::setStatus(const string& status) { 
    this->status = status; 
}

ostream& operator<<(ostream& os, const Bill& b) {
    os << "Bill [ID: " << b.billId << "] Patient: " << b.patientId << " | Appointment: " << b.appointmentId << " | Amount: PKR " << b.amount << " | Status: " << b.status << " | Date: " << b.date;
    return os;
}

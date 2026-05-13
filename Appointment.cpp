#include "Appointment.h"

#include <string>
#include <iostream>
using namespace std;


Appointment::Appointment()
    : appointmentId(0), patientId(0), doctorId(0), date(""), timeSlot(""), status("") {}

Appointment::Appointment(int appointmentId, int patientId, int doctorId, const string& date, const string& timeSlot, const string& status): appointmentId(appointmentId), patientId(patientId), doctorId(doctorId), date(date), timeSlot(timeSlot), status(status) 
{}

Appointment::~Appointment() {}

int Appointment::getId() const { 
    return appointmentId; 
}
int Appointment::getPatientId() const { 
    return patientId; 
}
int Appointment::getDoctorId() const { 
    return doctorId; 
}
string Appointment::getDate() const { 
    return date; 
}
string Appointment::getTimeSlot() const { 
    return timeSlot; 
}
string Appointment::getStatus() const { 
    return status; 
}

void Appointment::setStatus(const string& status) { this->status = status; }

bool Appointment::operator==(const Appointment& other) const {
    return (doctorId == other.doctorId && date == other.date && timeSlot == other.timeSlot && status != "cancelled" && other.status != "cancelled");
}

ostream& operator<<(ostream& os, const Appointment& a) {
    os << "Appointment [ID: " << a.appointmentId << "] Patient: " << a.patientId << " | Doctor: " << a.doctorId << " | Date: " << a.date << " | Time: " << a.timeSlot << " | Status: " << a.status;
    return os;
}

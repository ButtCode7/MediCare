#include "Prescription.h"

#include <iostream>
#include <string>
using namespace std;


Prescription::Prescription()
    : prescriptionId(0), appointmentId(0), patientId(0), doctorId(0),
      date(""), medicines(""), notes("") {}

Prescription::Prescription(int prescriptionId, int appointmentId, int patientId, int doctorId, const string& date, const string& medicines, const string& notes) : prescriptionId(prescriptionId), appointmentId(appointmentId), patientId(patientId), doctorId(doctorId), date(date), medicines(medicines), notes(notes) {}

Prescription::~Prescription() {}

int Prescription::getId() const { 
    return prescriptionId; 
}
int Prescription::getAppointmentId() const { 
    return appointmentId; 
}
int Prescription::getPatientId() const { 
    return patientId; 
}
int Prescription::getDoctorId() const { 
    return doctorId; 
}
string Prescription::getDate() const { 
    return date; 
}
string Prescription::getMedicines() const { 
    return medicines; 
}
string Prescription::getNotes() const { 
    return notes; 
}

ostream& operator<<(ostream& os, const Prescription& p) {
    os << "Prescription [ID: " << p.prescriptionId << "] Appointment: " << p.appointmentId << " | Date: " << p.date << " | Medicines: " << p.medicines << " | Notes: " << p.notes;
    return os;
}

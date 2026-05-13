#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <string>
#include <iostream>
using namespace std;

class Prescription {
private:
    int prescriptionId;
    int appointmentId;
    int patientId;
    int doctorId;
    string date;
    string medicines;
    string notes;

public:
    Prescription();
    Prescription(int prescriptionId, int appointmentId, int patientId, int doctorId, const string& date, const string& medicines, const string& notes);
    ~Prescription();

    int getId() const;
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    string getDate() const;
    string getMedicines() const;
    string getNotes() const;

    friend ostream& operator<<(ostream& os, const Prescription& p);
};

#endif

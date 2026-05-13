#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include <iostream>

using namespace std;

class Appointment {
private:
    int appointmentId;
    int patientId;
    int doctorId;
    string date;
    string timeSlot;
    string status;

public:
    Appointment();
    Appointment(int appointmentId, int patientId, int doctorId, const string& date, const string& timeSlot, const string& status);
    ~Appointment();

    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    string getDate() const;
    string getTimeSlot() const;
    string getStatus() const;

    void setStatus(const string& status);

    bool operator==(const Appointment& other) const;
    friend ostream& operator<<(ostream& os, const Appointment& a);
};

#endif

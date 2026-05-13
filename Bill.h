#ifndef BILL_H
#define BILL_H

#include <string>
#include <iostream>
using namespace std;


class Bill {
private:
    int billId;
    int patientId;
    int appointmentId;
    float amount;
    string status;
    string date;

public:
    Bill();
    Bill(int billId, int patientId, int appointmentId, float amount, const string& status, const string& date);
    ~Bill();

    int getId() const;
    int getPatientId() const;
    int getAppointmentId() const;
    float getAmount() const;
    string getStatus() const;
    string getDate() const;

    void setStatus(const string& status);

    friend ostream& operator<<(ostream& os, const Bill& b);
};

#endif

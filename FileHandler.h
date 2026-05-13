#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <string>
#include <fstream>
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

using namespace std;

class FileHandler {
public:
    static void loadPatients(const string& filename, Storage<Patient>& storage);
    static void loadDoctors(const string& filename, Storage<Doctor>& storage);
    static void loadAdmins(const string& filename, Storage<Admin>& storage);
    static void loadAppointments(const string& filename, Storage<Appointment>& storage);
    static void loadBills(const string& filename, Storage<Bill>& storage);
    static void loadPrescriptions(const string& filename, Storage<Prescription>& storage);

    static void savePatients(const string& filename, Storage<Patient>& storage);
    static void saveDoctors(const string& filename, Storage<Doctor>& storage);
    static void saveAppointments(const string& filename, Storage<Appointment>& storage);
    static void saveBills(const string& filename, Storage<Bill>& storage);
    static void savePrescriptions(const string& filename, Storage<Prescription>& storage);

    static void appendSecurityLog(const string& filename, const string& timestamp, const string& role, int enteredId, const string& result);

    static void splitCSV(const string& line, string* tokens, int& tokenCount, int maxTokens);
};

#endif

#include "FileHandler.h"
#include "HospitalException.h"
#include <sstream>
#include <iostream>
#include <string>
using namespace std;

void FileHandler::splitCSV(const string& line, string* tokens, int& tokenCount, int maxTokens) {
    tokenCount = 0;
    string current = "";
    for (int i = 0; i <= (int)line.length(); i++) {
        if (i == (int)line.length() || line[i] == ',') {
            if (tokenCount < maxTokens) {
                tokens[tokenCount++] = current;
            }
            current = "";
        } else {
            current += line[i];
        }
    }
}

void FileHandler::loadPatients(const string& filename, Storage<Patient>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[7];
        int count = 0;
        splitCSV(line, tokens, count, 7);
        if (count == 7) {
            Patient p(stoi(tokens[0]), tokens[1], stoi(tokens[2]),
                      tokens[3], tokens[4], tokens[5], stof(tokens[6]));
            storage.add(p);
        }
    }
    file.close();
}

void FileHandler::loadDoctors(const string& filename, Storage<Doctor>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[6];
        int count = 0;
        splitCSV(line, tokens, count, 6);
        if (count == 6) {
            Doctor d(stoi(tokens[0]), tokens[1], tokens[2],
                     tokens[3], tokens[4], stof(tokens[5]));
            storage.add(d);
        }
    }
    file.close();
}

void FileHandler::loadAdmins(const string& filename, Storage<Admin>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[3];
        int count = 0;
        splitCSV(line, tokens, count, 3);
        if (count == 3) {
            Admin a(stoi(tokens[0]), tokens[1], tokens[2]);
            storage.add(a);
        }
    }
    file.close();
}

void FileHandler::loadAppointments(const string& filename, Storage<Appointment>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[6];
        int count = 0;
        splitCSV(line, tokens, count, 6);
        if (count == 6) {
            Appointment a(stoi(tokens[0]), stoi(tokens[1]), stoi(tokens[2]),
                          tokens[3], tokens[4], tokens[5]);
            storage.add(a);
        }
    }
    file.close();
}

void FileHandler::loadBills(const string& filename, Storage<Bill>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[6];
        int count = 0;
        splitCSV(line, tokens, count, 6);
        if (count == 6) {
            Bill b(stoi(tokens[0]), stoi(tokens[1]), stoi(tokens[2]),
                   stof(tokens[3]), tokens[4], tokens[5]);
            storage.add(b);
        }
    }
    file.close();
}

void FileHandler::loadPrescriptions(const string& filename, Storage<Prescription>& storage) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string tokens[7];
        int count = 0;
        splitCSV(line, tokens, count, 7);
        if (count == 7) {
            Prescription p(stoi(tokens[0]), stoi(tokens[1]), stoi(tokens[2]),
                           stoi(tokens[3]), tokens[4], tokens[5], tokens[6]);
            storage.add(p);
        }
    }
    file.close();
}

void FileHandler::savePatients(const string& filename, Storage<Patient>& storage) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < storage.size(); i++) {
        Patient& p = storage[i];
        file << p.getId() << "," << p.getName() << "," << p.getAge() << ","
             << p.getGender() << "," << p.getContact() << "," << p.getPassword() << ","
             << p.getBalance() << "\n";
    }
    file.close();
}

void FileHandler::saveDoctors(const string& filename, Storage<Doctor>& storage) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < storage.size(); i++) {
        Doctor& d = storage[i];
        file << d.getId() << "," << d.getName() << "," << d.getSpecialization() << ","
             << d.getContact() << "," << d.getPassword() << "," << d.getFee() << "\n";
    }
    file.close();
}

void FileHandler::saveAppointments(const string& filename, Storage<Appointment>& storage) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < storage.size(); i++) {
        Appointment& a = storage[i];
        file << a.getId() << "," << a.getPatientId() << "," << a.getDoctorId() << ","
             << a.getDate() << "," << a.getTimeSlot() << "," << a.getStatus() << "\n";
    }
    file.close();
}

void FileHandler::saveBills(const string& filename, Storage<Bill>& storage) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < storage.size(); i++) {
        Bill& b = storage[i];
        file << b.getId() << "," << b.getPatientId() << "," << b.getAppointmentId() << ","
             << b.getAmount() << "," << b.getStatus() << "," << b.getDate() << "\n";
    }
    file.close();
}

void FileHandler::savePrescriptions(const string& filename, Storage<Prescription>& storage) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < storage.size(); i++) {
        Prescription& p = storage[i];
        file << p.getId() << "," << p.getAppointmentId() << "," << p.getPatientId() << ","
             << p.getDoctorId() << "," << p.getDate() << "," << p.getMedicines() << ","
             << p.getNotes() << "\n";
    }
    file.close();
}

void FileHandler::appendSecurityLog(const string& filename, const string& timestamp,
                                     const string& role, int enteredId, const string& result) {
    ofstream file(filename, ios::app);
    file << timestamp << "," << role << "," << enteredId << "," << result << "\n";
    file.close();
}

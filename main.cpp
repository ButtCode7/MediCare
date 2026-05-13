#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Doctor.h"
#include "FileHandler.h"
#include "LoginUI.h"
#include "MenuUI.h"
#include "Patient.h"
#include "Prescription.h"
#include "Storage.h"
#include <SFML/Graphics.hpp>
#include <ctime>
#include <iostream>

std::string getCurrentTimestamp() {
  time_t now = time(nullptr);
  char buf[20];
  strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", localtime(&now));
  return std::string(buf);
}

int main() {
  Storage<Patient> patients;
  Storage<Doctor> doctors;
  Storage<Admin> admins;
  Storage<Appointment> appointments;
  Storage<Bill> bills;
  Storage<Prescription> prescriptions;

  FileHandler::loadPatients("data/patients.txt", patients);
  FileHandler::loadDoctors("data/doctors.txt", doctors);
  FileHandler::loadAdmins("data/admin.txt", admins);
  FileHandler::loadAppointments("data/appointments.txt", appointments);
  FileHandler::loadBills("data/bills.txt", bills);
  FileHandler::loadPrescriptions("data/prescriptions.txt", prescriptions);

  std::cout << "Data loaded: " << patients.size() << " patients, "
            << doctors.size() << " doctors, " << admins.size() << " admins."
            << std::endl;

  sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)),
                          "MediCore Hospital Management System");
  window.setFramerateLimit(60);

  LoginUI loginUI(window, "/System/Library/Fonts/Helvetica.ttc");
  MenuUI menuUI(window, "/System/Library/Fonts/Helvetica.ttc");

  bool running = true;
  bool needsReset = true;
  while (running && window.isOpen()) {
    if (needsReset) {
      loginUI.reset();
    }
    needsReset = true;

    LoginResult result = loginUI.run();

    if (result.getRole() == ROLE_EXIT || !window.isOpen()) {
      running = false;
      break;
    }

    if (!result.isSuccess())
      continue;

    bool authenticated = false;

    if (result.getRole() == ROLE_PATIENT) {
      Patient *p = patients.findById(result.getId());
      if (p && p->authenticate(result.getId(), result.getPassword())) {
        menuUI.runPatientMenu(*p, doctors, appointments, bills, prescriptions);
        FileHandler::savePatients("data/patients.txt", patients);
        FileHandler::saveAppointments("data/appointments.txt", appointments);
        FileHandler::saveBills("data/bills.txt", bills);
        authenticated = true;
      } else {
        loginUI.registerFailedAttempt(ROLE_PATIENT);
        FileHandler::appendSecurityLog("data/security_log.txt",
                                       getCurrentTimestamp(), "Patient",
                                       result.getId(), "FAILED");
        if (loginUI.isLocked(ROLE_PATIENT)) {
          loginUI.setError("Account locked after 3 failed attempts.");
        } else {
          loginUI.setError("Invalid Patient ID or Password.");
        }
      }
    } else if (result.getRole() == ROLE_DOCTOR) {
      Doctor *d = doctors.findById(result.getId());
      if (d && d->authenticate(result.getId(), result.getPassword())) {
        menuUI.runDoctorMenu(*d, patients, appointments, prescriptions, bills);
        FileHandler::saveAppointments("data/appointments.txt", appointments);
        FileHandler::savePrescriptions("data/prescriptions.txt", prescriptions);
        FileHandler::saveBills("data/bills.txt", bills);
        authenticated = true;
      } else {
        loginUI.registerFailedAttempt(ROLE_DOCTOR);
        FileHandler::appendSecurityLog("data/security_log.txt",
                                       getCurrentTimestamp(), "Doctor",
                                       result.getId(), "FAILED");
        if (loginUI.isLocked(ROLE_DOCTOR)) {
          loginUI.setError("Account locked after 3 failed attempts.");
        } else {
          loginUI.setError("Invalid Doctor ID or Password.");
        }
      }
    } else if (result.getRole() == ROLE_ADMIN) {
      Admin *a = admins.findById(result.getId());
      if (a && a->authenticate(result.getId(), result.getPassword())) {
        menuUI.runAdminMenu(patients, doctors, appointments, bills,
                            prescriptions);
        FileHandler::savePatients("data/patients.txt", patients);
        FileHandler::saveDoctors("data/doctors.txt", doctors);
        FileHandler::saveAppointments("data/appointments.txt", appointments);
        FileHandler::saveBills("data/bills.txt", bills);
        FileHandler::savePrescriptions("data/prescriptions.txt", prescriptions);
        authenticated = true;
      } else {
        loginUI.registerFailedAttempt(ROLE_ADMIN);
        FileHandler::appendSecurityLog("data/security_log.txt",
                                       getCurrentTimestamp(), "Admin",
                                       result.getId(), "FAILED");
        if (loginUI.isLocked(ROLE_ADMIN)) {
          loginUI.setError("Account locked after 3 failed attempts.");
        } else {
          loginUI.setError("Invalid Admin ID or Password.");
        }
      }
    }

    if (!authenticated) {
      needsReset = false;
    }
  }

  return 0;
}
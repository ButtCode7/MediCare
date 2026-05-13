#ifndef MENUUI_H
#define MENUUI_H

#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Doctor.h"
#include "Patient.h"
#include "Prescription.h"
#include "Storage.h"
#include <SFML/Graphics.hpp>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class MenuUI {
private:
  sf::RenderWindow &window;
  sf::Font font;

  static const int SCREEN_DASHBOARD = 0;
  static const int SCREEN_DATA = 1;
  static const int SCREEN_INPUT = 2;
  static const int SCREEN_MESSAGE = 3;
  static const int SCREEN_SELECT = 4;
  static const int SCREEN_FORM = 5;
  int currentScreen;

  static const int MAX_LINES = 200;
  string dataLines[MAX_LINES];
  int dataLineCount;
  int scrollOffset;
  string dataTitle;

  string inputLabel;
  string inputText;
  bool inputActive;

  string messageText;
  string statusMessage;
  bool showStatus;
  sf::Color statusColor;

  static const int MAX_SELECT = 100;
  int selectIds[MAX_SELECT];
  string selectTexts[MAX_SELECT];
  int selectItemCount;
  int selectScrollOffset;
  string selectTitle;

  static const int MAX_FIELDS = 6;
  string formLabels[MAX_FIELDS];
  string formValues[MAX_FIELDS];
  int formFieldCount;
  int activeFormField;
  string formTitle;

  int pendingAction;

  void drawButton(float x, float y, float w, float h, const string &text,
                  sf::Color color);
  bool isMouseOver(float x, float y, float w, float h);
  void drawHeader(const string &line1, const string &line2,
                  sf::Color accentColor);
  void drawDataScreen();
  void drawInputScreen(sf::Color accentColor);
  void drawMessageScreen(sf::Color accentColor);
  void drawSelectScreen(sf::Color accentColor);
  void drawFormScreen(sf::Color accentColor);

  void resetScreenState();
  string formatFloat(float val);
  string getCurrentDate();

public:
  MenuUI(sf::RenderWindow &window, const string &fontPath);

  void runPatientMenu(Patient &patient, Storage<Doctor> &doctors,
                      Storage<Appointment> &appointments, Storage<Bill> &bills,
                      Storage<Prescription> &prescriptions);

  void runDoctorMenu(Doctor &doctor, Storage<Patient> &patients,
                     Storage<Appointment> &appointments,
                     Storage<Prescription> &prescriptions,
                     Storage<Bill> &bills);

  void runAdminMenu(Storage<Patient> &patients, Storage<Doctor> &doctors,
                    Storage<Appointment> &appointments, Storage<Bill> &bills,
                    Storage<Prescription> &prescriptions);
};

#endif

#include "MenuUI.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;

template <typename T> int getNewId(Storage<T> &storage) {
  int maxId = 0;
  for (int i = 0; i < storage.size(); i++) {
    if (storage[i].getId() > maxId)
      maxId = storage[i].getId();
  }
  return maxId + 1;
}

MenuUI::MenuUI(sf::RenderWindow &win, const string &fontPath)
    : window(win), currentScreen(SCREEN_DASHBOARD), dataLineCount(0),
      scrollOffset(0), inputActive(false), showStatus(false),
      statusColor(sf::Color::White), selectItemCount(0), selectScrollOffset(0),
      formFieldCount(0), activeFormField(-1), pendingAction(0) {
  font.openFromFile(fontPath);
}

void MenuUI::resetScreenState() {
  currentScreen = SCREEN_DASHBOARD;
  dataLineCount = 0;
  scrollOffset = 0;
  inputText = "";
  inputActive = true;
  showStatus = false;
  messageText = "";
  selectItemCount = 0;
  selectScrollOffset = 0;
  formFieldCount = 0;
  activeFormField = -1;
  pendingAction = 0;
}

string MenuUI::formatFloat(float val) {
  stringstream ss;
  ss << fixed << setprecision(0) << val;
  return ss.str();
}

string MenuUI::getCurrentDate() {
  time_t now = time(nullptr);
  char buf[20];
  strftime(buf, sizeof(buf), "%d-%m-%Y", localtime(&now));
  return string(buf);
}

bool MenuUI::isMouseOver(float x, float y, float w, float h) {
  sf::Vector2i mousePos = sf::Mouse::getPosition(window);
  return (mousePos.x >= x && mousePos.x <= x + w && mousePos.y >= y &&
          mousePos.y <= y + h);
}

void MenuUI::drawButton(float x, float y, float w, float h, const string &text,
                        sf::Color color) {
  sf::RectangleShape btn(sf::Vector2f(w, h));
  btn.setPosition(sf::Vector2f(x, y));
  btn.setFillColor(color);
  btn.setOutlineThickness(2);
  btn.setOutlineColor(sf::Color(60, 60, 60));

  if (isMouseOver(x, y, w, h)) {
    btn.setFillColor(
        sf::Color(static_cast<unsigned char>(min((int)color.r + 30, 255)),
                  static_cast<unsigned char>(min((int)color.g + 30, 255)),
                  static_cast<unsigned char>(min((int)color.b + 30, 255))));
    btn.setOutlineColor(sf::Color::White);
  }

  window.draw(btn);

  sf::Text label(font, text, 18);
  label.setFillColor(sf::Color::White);
  sf::FloatRect bounds = label.getLocalBounds();
  label.setPosition(sf::Vector2f(x + (w - bounds.size.x) / 2,
                                 y + (h - bounds.size.y) / 2 - 3));
  window.draw(label);
}

void MenuUI::drawHeader(const string &line1, const string &line2,
                        sf::Color accentColor) {
  sf::RectangleShape bar(sf::Vector2f(800, 4));
  bar.setPosition(sf::Vector2f(0, 0));
  bar.setFillColor(accentColor);
  window.draw(bar);

  sf::Text title(font, line1, 26);
  title.setFillColor(sf::Color::White);
  title.setStyle(sf::Text::Bold);
  sf::FloatRect tb = title.getLocalBounds();
  title.setPosition(sf::Vector2f((800 - tb.size.x) / 2, 15));
  window.draw(title);

  if (!line2.empty()) {
    sf::Text subtitle(font, line2, 17);
    subtitle.setFillColor(sf::Color(180, 180, 180));
    sf::FloatRect sb = subtitle.getLocalBounds();
    subtitle.setPosition(sf::Vector2f((800 - sb.size.x) / 2, 52));
    window.draw(subtitle);
  }

  sf::RectangleShape sep(sf::Vector2f(720, 1));
  sep.setPosition(sf::Vector2f(40, 82));
  sep.setFillColor(sf::Color(70, 70, 70));
  window.draw(sep);
}

void MenuUI::drawDataScreen() {
  sf::Text title(font, dataTitle, 24);
  title.setFillColor(sf::Color::White);
  title.setStyle(sf::Text::Bold);
  sf::FloatRect tb = title.getLocalBounds();
  title.setPosition(sf::Vector2f((800 - tb.size.x) / 2, 15));
  window.draw(title);

  sf::RectangleShape sep(sf::Vector2f(720, 1));
  sep.setPosition(sf::Vector2f(40, 50));
  sep.setFillColor(sf::Color(70, 70, 70));
  window.draw(sep);

  float startY = 65;
  float lineH = 28;
  int maxVis = (int)((520 - startY) / lineH);

  for (int i = 0; i < maxVis && (i + scrollOffset) < dataLineCount; i++) {
    int idx = i + scrollOffset;
    sf::Text line(font, dataLines[idx], 15);
    line.setFillColor(sf::Color(220, 220, 220));
    line.setPosition(sf::Vector2f(50, startY + i * lineH));
    window.draw(line);
  }

  if (dataLineCount > maxVis) {
    string info = to_string(scrollOffset + 1) + "-" +
                  to_string(min(scrollOffset + maxVis, dataLineCount)) +
                  " of " + to_string(dataLineCount);
    sf::Text scrollText(font, info, 13);
    scrollText.setFillColor(sf::Color(120, 120, 120));
    sf::FloatRect ib = scrollText.getLocalBounds();
    scrollText.setPosition(sf::Vector2f(800 - ib.size.x - 40, 535));
    window.draw(scrollText);
  }

  if (dataLineCount == 0) {
    sf::Text noData(font, "No data found.", 20);
    noData.setFillColor(sf::Color(150, 150, 150));
    sf::FloatRect nb = noData.getLocalBounds();
    noData.setPosition(sf::Vector2f((800 - nb.size.x) / 2, 250));
    window.draw(noData);
  }

  drawButton(300, 550, 200, 40, "Back", sf::Color(100, 100, 100));
}

void MenuUI::drawInputScreen(sf::Color accentColor) {
  sf::Text lbl(font, inputLabel, 22);
  lbl.setFillColor(sf::Color::White);
  sf::FloatRect lb = lbl.getLocalBounds();
  lbl.setPosition(sf::Vector2f((800 - lb.size.x) / 2, 180));
  window.draw(lbl);

  sf::RectangleShape box(sf::Vector2f(300, 40));
  box.setPosition(sf::Vector2f(250, 230));
  box.setFillColor(sf::Color(50, 50, 50));
  box.setOutlineThickness(2);
  box.setOutlineColor(inputActive ? sf::Color::Cyan : sf::Color(100, 100, 100));
  window.draw(box);

  sf::Text disp(font, inputText.empty() ? " " : inputText, 20);
  disp.setFillColor(sf::Color::White);
  disp.setPosition(sf::Vector2f(260, 237));
  window.draw(disp);

  drawButton(250, 295, 300, 45, "Submit", accentColor);
  drawButton(250, 355, 300, 45, "Back", sf::Color(100, 100, 100));

  if (showStatus) {
    sf::Text st(font, statusMessage, 18);
    st.setFillColor(statusColor);
    sf::FloatRect sb = st.getLocalBounds();
    st.setPosition(sf::Vector2f((800 - sb.size.x) / 2, 420));
    window.draw(st);
  }
}

void MenuUI::drawSelectScreen(sf::Color accentColor) {
  sf::Text title(font, selectTitle, 24);
  title.setFillColor(sf::Color::White);
  title.setStyle(sf::Text::Bold);
  sf::FloatRect tb = title.getLocalBounds();
  title.setPosition(sf::Vector2f((800 - tb.size.x) / 2, 15));
  window.draw(title);

  sf::RectangleShape sep(sf::Vector2f(720, 1));
  sep.setPosition(sf::Vector2f(40, 50));
  sep.setFillColor(sf::Color(70, 70, 70));
  window.draw(sep);

  float startY = 65;
  float lineH = 40;
  int maxVis = (int)((480 - startY) / lineH);

  for (int i = 0; i < maxVis && (i + selectScrollOffset) < selectItemCount;
       i++) {
    int idx = i + selectScrollOffset;
    drawButton(50, startY + i * lineH, 700, 32, selectTexts[idx],
               sf::Color(50, 50, 50));
  }

  if (selectItemCount > maxVis) {
    string info = to_string(selectScrollOffset + 1) + "-" +
                  to_string(min(selectScrollOffset + maxVis, selectItemCount)) +
                  " of " + to_string(selectItemCount);
    sf::Text scrollText(font, info, 13);
    scrollText.setFillColor(sf::Color(120, 120, 120));
    sf::FloatRect ib = scrollText.getLocalBounds();
    scrollText.setPosition(sf::Vector2f(800 - ib.size.x - 40, 535));
    window.draw(scrollText);
  }

  if (selectItemCount == 0) {
    sf::Text noData(font, "No items available.", 20);
    noData.setFillColor(sf::Color(150, 150, 150));
    sf::FloatRect nb = noData.getLocalBounds();
    noData.setPosition(sf::Vector2f((800 - nb.size.x) / 2, 250));
    window.draw(noData);
  }

  drawButton(300, 550, 200, 40, "Cancel", sf::Color(100, 100, 100));
}

void MenuUI::drawFormScreen(sf::Color accentColor) {
  sf::Text title(font, formTitle, 24);
  title.setFillColor(sf::Color::White);
  title.setStyle(sf::Text::Bold);
  sf::FloatRect tb = title.getLocalBounds();
  title.setPosition(sf::Vector2f((800 - tb.size.x) / 2, 15));
  window.draw(title);

  float startY = 80;
  float gapY = 55;
  for (int i = 0; i < formFieldCount; i++) {
    sf::Text lbl(font, formLabels[i], 18);
    lbl.setFillColor(sf::Color::White);
    lbl.setPosition(sf::Vector2f(100, startY + i * gapY));
    window.draw(lbl);

    sf::RectangleShape box(sf::Vector2f(400, 35));
    box.setPosition(sf::Vector2f(300, startY + i * gapY - 5));
    box.setFillColor(sf::Color(50, 50, 50));
    box.setOutlineThickness(2);
    box.setOutlineColor(activeFormField == i ? sf::Color::Cyan
                                             : sf::Color(100, 100, 100));
    window.draw(box);

    sf::Text val(font, formValues[i].empty() ? " " : formValues[i], 18);
    val.setFillColor(sf::Color::White);
    val.setPosition(sf::Vector2f(310, startY + i * gapY + 2));
    window.draw(val);
  }

  drawButton(200, startY + formFieldCount * gapY + 30, 180, 45, "Submit",
             accentColor);
  drawButton(420, startY + formFieldCount * gapY + 30, 180, 45, "Cancel",
             sf::Color(100, 100, 100));

  if (showStatus) {
    sf::Text st(font, statusMessage, 18);
    st.setFillColor(statusColor);
    sf::FloatRect sb = st.getLocalBounds();
    st.setPosition(sf::Vector2f((800 - sb.size.x) / 2, 550));
    window.draw(st);
  }
}

void MenuUI::drawMessageScreen(sf::Color accentColor) {
  sf::Text msg(font, messageText, 24);
  msg.setFillColor(sf::Color(180, 180, 180));
  sf::FloatRect mb = msg.getLocalBounds();
  msg.setPosition(sf::Vector2f((800 - mb.size.x) / 2, 260));
  window.draw(msg);

  drawButton(300, 350, 200, 45, "Back", sf::Color(100, 100, 100));
}

// ==== ACTION MACROS ====
#define ACT_PAT_BOOK_DOC 1
#define ACT_PAT_BOOK_DATE 2
#define ACT_PAT_CANCEL 3
#define ACT_PAT_PAY 4

#define ACT_DOC_COMP 11
#define ACT_DOC_NOSHOW 12
#define ACT_DOC_PRES_APPT 13
#define ACT_DOC_PRES_FORM 14
#define ACT_DOC_HIST 15

#define ACT_ADM_ADD_DOC 21
#define ACT_ADM_REM_DOC 22
#define ACT_ADM_DISCHARGE 23
#define ACT_ADM_ADD_PAT 24

// ==== PATIENT MENU ====
void MenuUI::runPatientMenu(Patient &patient, Storage<Doctor> &doctors,
                            Storage<Appointment> &appointments,
                            Storage<Bill> &bills,
                            Storage<Prescription> &prescriptions) {
  resetScreenState();
  sf::Color accent(41, 128, 185);

  float x1 = 40, x2 = 420, w = 340, h = 50, gap = 15;
  float y0 = 100, y1 = y0 + h + gap, y2 = y1 + h + gap, y3 = y2 + h + gap;

  int selectedDoctorId = 0;

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
        return;
      }

      if (const auto *mb = event->getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
          if (currentScreen == SCREEN_DASHBOARD) {
            if (isMouseOver(x1, y0, w, h)) {
              selectTitle = "Select Doctor";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < doctors.size(); i++) {
                stringstream ss;
                ss << "Dr. " << doctors[i].getName() << " ("
                   << doctors[i].getSpecialization() << ")";
                if (selectItemCount < MAX_SELECT) {
                  selectIds[selectItemCount] = doctors[i].getId();
                  selectTexts[selectItemCount++] = ss.str();
                }
              }
              pendingAction = ACT_PAT_BOOK_DOC;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x2, y0, w, h)) {
              dataTitle = "My Bills";
              dataLineCount = 0;
              scrollOffset = 0;
              float tot = 0;
              for (int i = 0; i < bills.size(); i++) {
                if (bills[i].getPatientId() == patient.getId()) {
                  stringstream ss;
                  ss << "Bill #" << bills[i].getId() << "  |  PKR "
                     << formatFloat(bills[i].getAmount()) << "  |  "
                     << bills[i].getStatus() << "  |  " << bills[i].getDate();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                  if (bills[i].getStatus() == "unpaid")
                    tot += bills[i].getAmount();
                }
              }
              if (dataLineCount > 0 && dataLineCount < MAX_LINES) {
                dataLines[dataLineCount++] =
                    "--- Total Outstanding: PKR " + formatFloat(tot) + " ---";
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x1, y1, w, h)) {
              selectTitle = "Cancel Appointment";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getPatientId() == patient.getId() &&
                    appointments[i].getStatus() == "scheduled") {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId() << " | Dr. "
                     << appointments[i].getDoctorId() << " | "
                     << appointments[i].getDate() << " "
                     << appointments[i].getTimeSlot();
                  if (selectItemCount < MAX_SELECT) {
                    selectIds[selectItemCount] = appointments[i].getId();
                    selectTexts[selectItemCount++] = ss.str();
                  }
                }
              }
              pendingAction = ACT_PAT_CANCEL;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x2, y1, w, h)) {
              selectTitle = "Pay Unpaid Bills";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < bills.size(); i++) {
                if (bills[i].getPatientId() == patient.getId() &&
                    bills[i].getStatus() == "unpaid") {
                  stringstream ss;
                  ss << "Bill #" << bills[i].getId() << " | PKR "
                     << bills[i].getAmount() << " | " << bills[i].getDate();
                  if (selectItemCount < MAX_SELECT) {
                    selectIds[selectItemCount] = bills[i].getId();
                    selectTexts[selectItemCount++] = ss.str();
                  }
                }
              }
              pendingAction = ACT_PAT_PAY;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x1, y2, w, h)) {
              dataTitle = "My Appointments";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getPatientId() == patient.getId()) {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId()
                     << "  |  Doctor: " << appointments[i].getDoctorId()
                     << "  |  " << appointments[i].getDate() << "  |  "
                     << appointments[i].getTimeSlot() << "  |  "
                     << appointments[i].getStatus();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                }
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y2, w, h)) {
              inputLabel = "Enter amount to add (PKR):";
              inputText = "";
              inputActive = true;
              showStatus = false;
              currentScreen = SCREEN_INPUT;
            } else if (isMouseOver(x1, y3, w, h)) {
              dataTitle = "My Medical Records (Prescriptions)";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < prescriptions.size(); i++) {
                if (prescriptions[i].getPatientId() == patient.getId()) {
                  stringstream ss;
                  ss << "Rx #" << prescriptions[i].getId() << " | Dr. "
                     << prescriptions[i].getDoctorId() << " | "
                     << prescriptions[i].getDate();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                  ss.str("");
                  ss << "   Meds: " << prescriptions[i].getMedicines();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                  ss.str("");
                  ss << "   Notes: " << prescriptions[i].getNotes();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                }
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y3, w, h)) {
              return;
            }
          } else if (currentScreen == SCREEN_DATA ||
                     currentScreen == SCREEN_MESSAGE) {
            if (isMouseOver(300, 550, 200, 40) ||
                isMouseOver(300, 350, 200, 45))
              currentScreen = SCREEN_DASHBOARD;
          } else if (currentScreen == SCREEN_INPUT) {
            if (isMouseOver(250, 230, 300, 40))
              inputActive = true;
            else if (isMouseOver(250, 295, 300, 45)) {
              if (!inputText.empty()) {
                try {
                  float amt = stof(inputText);
                  if (amt > 0) {
                    patient += amt;
                    showStatus = true;
                    statusMessage = "Balance updated! New: PKR " +
                                    formatFloat(patient.getBalance());
                    statusColor = sf::Color(50, 205, 50);
                    inputText = "";
                  } else {
                    showStatus = true;
                    statusMessage = "Enter a positive amount.";
                    statusColor = sf::Color::Red;
                  }
                } catch (...) {
                  showStatus = true;
                  statusMessage = "Invalid number.";
                  statusColor = sf::Color::Red;
                }
              }
            } else if (isMouseOver(250, 355, 300, 45)) {
              currentScreen = SCREEN_DASHBOARD;
              showStatus = false;
            }
          } else if (currentScreen == SCREEN_SELECT) {
            if (isMouseOver(300, 550, 200, 40))
              currentScreen = SCREEN_DASHBOARD;
            else {
              float startY = 65;
              float lineH = 40;
              int maxVis = (int)((480 - startY) / lineH);
              for (int i = 0;
                   i < maxVis && (i + selectScrollOffset) < selectItemCount;
                   i++) {
                if (isMouseOver(50, startY + i * lineH, 700, 32)) {
                  int selId = selectIds[i + selectScrollOffset];
                  if (pendingAction == ACT_PAT_BOOK_DOC) {
                    selectedDoctorId = selId;
                    formTitle = "Book Appointment";
                    formFieldCount = 2;
                    activeFormField = 0;
                    showStatus = false;
                    formLabels[0] = "Date (DD-MM-YYYY)";
                    formValues[0] = "";
                    formLabels[1] = "Time (e.g. 10:00)";
                    formValues[1] = "";
                    pendingAction = ACT_PAT_BOOK_DATE;
                    currentScreen = SCREEN_FORM;
                  } else if (pendingAction == ACT_PAT_CANCEL) {
                    Appointment *a = appointments.findById(selId);
                    if (a)
                      a->setStatus("cancelled");
                    messageText = "Appointment Cancelled!";
                    currentScreen = SCREEN_MESSAGE;
                  } else if (pendingAction == ACT_PAT_PAY) {
                    Bill *b = bills.findById(selId);
                    if (b && b->getStatus() == "unpaid") {
                      if (patient.getBalance() >= b->getAmount()) {
                        patient -= b->getAmount();
                        b->setStatus("paid");
                        messageText = "Bill Paid! Rem Balance: " +
                                      formatFloat(patient.getBalance());
                      } else {
                        messageText = "Insufficient Balance!";
                      }
                    }
                    currentScreen = SCREEN_MESSAGE;
                  }
                  break;
                }
              }
            }
          } else if (currentScreen == SCREEN_FORM) {
            float startY = 80;
            float gapY = 55;
            for (int i = 0; i < formFieldCount; i++) {
              if (isMouseOver(300, startY + i * gapY - 5, 400, 35)) {
                activeFormField = i;
                showStatus = false;
              }
            }
            if (isMouseOver(420, startY + formFieldCount * gapY + 30, 180, 45))
              currentScreen = SCREEN_DASHBOARD;
            else if (isMouseOver(200, startY + formFieldCount * gapY + 30, 180,
                                 45)) {
              if (pendingAction == ACT_PAT_BOOK_DATE) {
                if (!formValues[0].empty() && !formValues[1].empty()) {
                  Appointment a(getNewId(appointments), patient.getId(),
                                selectedDoctorId, formValues[0], formValues[1],
                                "scheduled");
                  appointments.add(a);
                  messageText = "Appointment Booked Successfully!";
                  currentScreen = SCREEN_MESSAGE;
                } else {
                  showStatus = true;
                  statusMessage = "Please fill all fields.";
                  statusColor = sf::Color::Red;
                }
              }
            }
          }
        }
      }

      // Keyboard Handling for Text inputs
      if (currentScreen == SCREEN_INPUT && inputActive) {
        if (const auto *te = event->getIf<sf::Event::TextEntered>()) {
          if (te->unicode == 8 && !inputText.empty())
            inputText.pop_back();
          else if (te->unicode >= 32 && te->unicode < 127 &&
                   inputText.length() < 15)
            inputText += static_cast<char>(te->unicode);
          showStatus = false;
        }
      }
      if (currentScreen == SCREEN_FORM && activeFormField >= 0) {
        if (const auto *te = event->getIf<sf::Event::TextEntered>()) {
          string &val = formValues[activeFormField];
          if (te->unicode == 8 && !val.empty())
            val.pop_back();
          else if (te->unicode >= 32 && te->unicode < 127 && val.length() < 30)
            val += static_cast<char>(te->unicode);
          showStatus = false;
        }
      }

      // Mouse Scroll Handling
      if (const auto *se = event->getIf<sf::Event::MouseWheelScrolled>()) {
        if (currentScreen == SCREEN_DATA) {
          int maxVis = (int)((520 - 65) / 28);
          if (se->delta < 0)
            scrollOffset =
                min(scrollOffset + 3, max(0, dataLineCount - maxVis));
          else if (se->delta > 0)
            scrollOffset = max(scrollOffset - 3, 0);
        } else if (currentScreen == SCREEN_SELECT) {
          int maxVis = (int)((480 - 65) / 40);
          if (se->delta < 0)
            selectScrollOffset =
                min(selectScrollOffset + 3, max(0, selectItemCount - maxVis));
          else if (se->delta > 0)
            selectScrollOffset = max(selectScrollOffset - 3, 0);
        }
      }
    }

    window.clear(sf::Color(30, 30, 30));
    if (currentScreen == SCREEN_DASHBOARD) {
      drawHeader("Welcome, " + patient.getName(),
                 "Balance: PKR " + formatFloat(patient.getBalance()), accent);
      drawButton(x1, y0, w, h, "Book Appointment", accent);
      drawButton(x2, y0, w, h, "View My Bills", accent);
      drawButton(x1, y1, w, h, "Cancel Appointment", accent);
      drawButton(x2, y1, w, h, "Pay Bill", accent);
      drawButton(x1, y2, w, h, "View My Appointments", accent);
      drawButton(x2, y2, w, h, "Top Up Balance", accent);
      drawButton(x1, y3, w, h, "View Medical Records", accent);
      drawButton(x2, y3, w, h, "Logout", sf::Color(192, 57, 43));
    } else if (currentScreen == SCREEN_DATA) {
      drawDataScreen();
    } else if (currentScreen == SCREEN_INPUT) {
      drawInputScreen(accent);
    } else if (currentScreen == SCREEN_MESSAGE) {
      drawMessageScreen(accent);
    } else if (currentScreen == SCREEN_SELECT) {
      drawSelectScreen(accent);
    } else if (currentScreen == SCREEN_FORM) {
      drawFormScreen(accent);
    }
    window.display();
  }
}

// ==== DOCTOR MENU ====
void MenuUI::runDoctorMenu(Doctor &doctor, Storage<Patient> &patients,
                           Storage<Appointment> &appointments,
                           Storage<Prescription> &prescriptions,
                           Storage<Bill> &bills) {
  resetScreenState();
  sf::Color accent(39, 174, 96);

  float x1 = 40, x2 = 420, w = 340, h = 50, gap = 15;
  float y0 = 100, y1 = y0 + h + gap, y2 = y1 + h + gap;

  int selectedApptId = 0;

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
        return;
      }

      if (const auto *mb = event->getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
          if (currentScreen == SCREEN_DASHBOARD) {
            if (isMouseOver(x1, y0, w, h)) {
              dataTitle = "My Appointments";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDoctorId() == doctor.getId()) {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId()
                     << "  |  Patient: " << appointments[i].getPatientId()
                     << "  |  " << appointments[i].getDate() << "  |  "
                     << appointments[i].getTimeSlot() << "  |  "
                     << appointments[i].getStatus();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                }
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y0, w, h)) {
              selectTitle = "Select Appt to Prescribe";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDoctorId() == doctor.getId() &&
                    appointments[i].getStatus() == "completed") {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId()
                     << " | Pat: " << appointments[i].getPatientId() << " | "
                     << appointments[i].getDate();
                  if (selectItemCount < MAX_SELECT) {
                    selectIds[selectItemCount] = appointments[i].getId();
                    selectTexts[selectItemCount++] = ss.str();
                  }
                }
              }
              pendingAction = ACT_DOC_PRES_APPT;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x1, y1, w, h)) {
              selectTitle = "Mark Appointment Complete";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDoctorId() == doctor.getId() &&
                    appointments[i].getStatus() == "scheduled") {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId()
                     << " | Pat: " << appointments[i].getPatientId() << " | "
                     << appointments[i].getDate();
                  if (selectItemCount < MAX_SELECT) {
                    selectIds[selectItemCount] = appointments[i].getId();
                    selectTexts[selectItemCount++] = ss.str();
                  }
                }
              }
              pendingAction = ACT_DOC_COMP;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x2, y1, w, h)) {
              selectTitle = "Select Patient for History";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < patients.size(); i++) {
                stringstream ss;
                ss << "Pat #" << patients[i].getId() << " | "
                   << patients[i].getName();
                if (selectItemCount < MAX_SELECT) {
                  selectIds[selectItemCount] = patients[i].getId();
                  selectTexts[selectItemCount++] = ss.str();
                }
              }
              pendingAction = ACT_DOC_HIST;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x1, y2, w, h)) {
              selectTitle = "Mark Appointment No-Show";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDoctorId() == doctor.getId() &&
                    appointments[i].getStatus() == "scheduled") {
                  stringstream ss;
                  ss << "Appt #" << appointments[i].getId()
                     << " | Pat: " << appointments[i].getPatientId() << " | "
                     << appointments[i].getDate();
                  if (selectItemCount < MAX_SELECT) {
                    selectIds[selectItemCount] = appointments[i].getId();
                    selectTexts[selectItemCount++] = ss.str();
                  }
                }
              }
              pendingAction = ACT_DOC_NOSHOW;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x2, y2, w, h)) {
              return;
            }
          } else if (currentScreen == SCREEN_DATA ||
                     currentScreen == SCREEN_MESSAGE) {
            if (isMouseOver(300, 550, 200, 40) ||
                isMouseOver(300, 350, 200, 45))
              currentScreen = SCREEN_DASHBOARD;
          } else if (currentScreen == SCREEN_SELECT) {
            if (isMouseOver(300, 550, 200, 40))
              currentScreen = SCREEN_DASHBOARD;
            else {
              float startY = 65;
              float lineH = 40;
              int maxVis = (int)((480 - startY) / lineH);
              for (int i = 0;
                   i < maxVis && (i + selectScrollOffset) < selectItemCount;
                   i++) {
                if (isMouseOver(50, startY + i * lineH, 700, 32)) {
                  int selId = selectIds[i + selectScrollOffset];
                  if (pendingAction == ACT_DOC_COMP) {
                    Appointment *a = appointments.findById(selId);
                    if (a) {
                      a->setStatus("completed");
                      Bill b(getNewId(bills), a->getPatientId(), a->getId(),
                             doctor.getFee(), "unpaid", getCurrentDate());
                      bills.add(b);
                      messageText = "Marked Complete & Bill Generated!";
                    }
                    currentScreen = SCREEN_MESSAGE;
                  } else if (pendingAction == ACT_DOC_NOSHOW) {
                    Appointment *a = appointments.findById(selId);
                    if (a)
                      a->setStatus("no-show");
                    messageText = "Marked as No-Show!";
                    currentScreen = SCREEN_MESSAGE;
                  } else if (pendingAction == ACT_DOC_PRES_APPT) {
                    selectedApptId = selId;
                    formTitle = "Write Prescription";
                    formFieldCount = 2;
                    activeFormField = 0;
                    showStatus = false;
                    formLabels[0] = "Medicines";
                    formValues[0] = "";
                    formLabels[1] = "Notes";
                    formValues[1] = "";
                    pendingAction = ACT_DOC_PRES_FORM;
                    currentScreen = SCREEN_FORM;
                  } else if (pendingAction == ACT_DOC_HIST) {
                    dataTitle = "Patient History (Rx)";
                    dataLineCount = 0;
                    scrollOffset = 0;
                    for (int j = 0; j < prescriptions.size(); j++) {
                      if (prescriptions[j].getPatientId() == selId) {
                        stringstream ss;
                        ss << "Rx #" << prescriptions[j].getId() << " | Dr. "
                           << prescriptions[j].getDoctorId() << " | "
                           << prescriptions[j].getDate();
                        if (dataLineCount < MAX_LINES)
                          dataLines[dataLineCount++] = ss.str();
                        ss.str("");
                        ss << "  Meds: " << prescriptions[j].getMedicines();
                        if (dataLineCount < MAX_LINES)
                          dataLines[dataLineCount++] = ss.str();
                      }
                    }
                    currentScreen = SCREEN_DATA;
                  }
                  break;
                }
              }
            }
          } else if (currentScreen == SCREEN_FORM) {
            float startY = 80;
            float gapY = 55;
            for (int i = 0; i < formFieldCount; i++) {
              if (isMouseOver(300, startY + i * gapY - 5, 400, 35)) {
                activeFormField = i;
                showStatus = false;
              }
            }
            if (isMouseOver(420, startY + formFieldCount * gapY + 30, 180, 45))
              currentScreen = SCREEN_DASHBOARD;
            else if (isMouseOver(200, startY + formFieldCount * gapY + 30, 180,
                                 45)) {
              if (pendingAction == ACT_DOC_PRES_FORM) {
                if (!formValues[0].empty() && !formValues[1].empty()) {
                  Appointment *a = appointments.findById(selectedApptId);
                  if (a) {
                    Prescription p(getNewId(prescriptions), a->getId(),
                                   a->getPatientId(), doctor.getId(),
                                   getCurrentDate(), formValues[0],
                                   formValues[1]);
                    prescriptions.add(p);
                    messageText = "Prescription Saved!";
                    currentScreen = SCREEN_MESSAGE;
                  }
                } else {
                  showStatus = true;
                  statusMessage = "Please fill all fields.";
                  statusColor = sf::Color::Red;
                }
              }
            }
          }
        }
      }

      if (currentScreen == SCREEN_FORM && activeFormField >= 0) {
        if (const auto *te = event->getIf<sf::Event::TextEntered>()) {
          string &val = formValues[activeFormField];
          if (te->unicode == 8 && !val.empty())
            val.pop_back();
          else if (te->unicode >= 32 && te->unicode < 127 && val.length() < 50)
            val += static_cast<char>(te->unicode);
          showStatus = false;
        }
      }
      if (const auto *se = event->getIf<sf::Event::MouseWheelScrolled>()) {
        if (currentScreen == SCREEN_DATA) {
          int maxVis = (int)((520 - 65) / 28);
          if (se->delta < 0)
            scrollOffset =
                min(scrollOffset + 3, max(0, dataLineCount - maxVis));
          else if (se->delta > 0)
            scrollOffset = max(scrollOffset - 3, 0);
        } else if (currentScreen == SCREEN_SELECT) {
          int maxVis = (int)((480 - 65) / 40);
          if (se->delta < 0)
            selectScrollOffset =
                min(selectScrollOffset + 3, max(0, selectItemCount - maxVis));
          else if (se->delta > 0)
            selectScrollOffset = max(selectScrollOffset - 3, 0);
        }
      }
    }

    window.clear(sf::Color(30, 30, 30));
    if (currentScreen == SCREEN_DASHBOARD) {
      drawHeader("Dr. " + doctor.getName(),
                 "Specialization: " + doctor.getSpecialization(), accent);
      drawButton(x1, y0, w, h, "View Appointments", accent);
      drawButton(x2, y0, w, h, "Write Prescription", accent);
      drawButton(x1, y1, w, h, "Mark Complete", accent);
      drawButton(x2, y1, w, h, "View Patient History", accent);
      drawButton(x1, y2, w, h, "Mark No-Show", accent);
      drawButton(x2, y2, w, h, "Logout", sf::Color(192, 57, 43));
    } else if (currentScreen == SCREEN_DATA) {
      drawDataScreen();
    } else if (currentScreen == SCREEN_MESSAGE) {
      drawMessageScreen(accent);
    } else if (currentScreen == SCREEN_SELECT) {
      drawSelectScreen(accent);
    } else if (currentScreen == SCREEN_FORM) {
      drawFormScreen(accent);
    }
    window.display();
  }
}

// ==== ADMIN MENU ====
void MenuUI::runAdminMenu(Storage<Patient> &patients, Storage<Doctor> &doctors,
                          Storage<Appointment> &appointments,
                          Storage<Bill> &bills,
                          Storage<Prescription> &prescriptions) {
  resetScreenState();
  sf::Color accent(142, 68, 173);

  float x1 = 40, x2 = 420, w = 340, h = 50, gap = 15;
  float y0 = 100, y1 = y0 + h + gap, y2 = y1 + h + gap, y3 = y2 + h + gap,
        y4 = y3 + h + gap, y5 = y4 + h + gap;

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
        return;
      }

      if (const auto *mb = event->getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
          if (currentScreen == SCREEN_DASHBOARD) {
            if (isMouseOver(x1, y0, w, h)) {
              formTitle = "Add New Doctor";
              formFieldCount = 5;
              activeFormField = 0;
              showStatus = false;
              formLabels[0] = "Name";
              formValues[0] = "";
              formLabels[1] = "Specialization";
              formValues[1] = "";
              formLabels[2] = "Contact";
              formValues[2] = "";
              formLabels[3] = "Password";
              formValues[3] = "";
              formLabels[4] = "Fee (PKR)";
              formValues[4] = "";
              pendingAction = ACT_ADM_ADD_DOC;
              currentScreen = SCREEN_FORM;
            } else if (isMouseOver(x2, y0, w, h)) {
              formTitle = "Add New Patient";
              formFieldCount = 6;
              activeFormField = 0;
              showStatus = false;
              formLabels[0] = "Name";
              formValues[0] = "";
              formLabels[1] = "Age";
              formValues[1] = "";
              formLabels[2] = "Gender (M/F)";
              formValues[2] = "";
              formLabels[3] = "Contact";
              formValues[3] = "";
              formLabels[4] = "Password";
              formValues[4] = "";
              formLabels[5] = "Balance (PKR)";
              formValues[5] = "";
              pendingAction = ACT_ADM_ADD_PAT;
              currentScreen = SCREEN_FORM;
            } else if (isMouseOver(x1, y1, w, h)) {
              selectTitle = "Remove Doctor";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < doctors.size(); i++) {
                stringstream ss;
                ss << "Dr. " << doctors[i].getName() << " ("
                   << doctors[i].getSpecialization() << ")";
                if (selectItemCount < MAX_SELECT) {
                  selectIds[selectItemCount] = doctors[i].getId();
                  selectTexts[selectItemCount++] = ss.str();
                }
              }
              pendingAction = ACT_ADM_REM_DOC;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x2, y1, w, h)) {
              dataTitle = "All Patients";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < patients.size(); i++) {
                stringstream ss;
                ss << "ID: " << patients[i].getId() << "  |  "
                   << patients[i].getName()
                   << "  |  Age: " << patients[i].getAge() << "  |  "
                   << patients[i].getGender() << "  |  Bal: PKR "
                   << formatFloat(patients[i].getBalance());
                if (dataLineCount < MAX_LINES)
                  dataLines[dataLineCount++] = ss.str();
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x1, y2, w, h)) {
              dataTitle = "All Doctors";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < doctors.size(); i++) {
                stringstream ss;
                ss << "ID: " << doctors[i].getId() << "  |  "
                   << doctors[i].getName() << "  |  "
                   << doctors[i].getSpecialization() << "  |  Fee: PKR "
                   << formatFloat(doctors[i].getFee());
                if (dataLineCount < MAX_LINES)
                  dataLines[dataLineCount++] = ss.str();
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y2, w, h)) {
              dataTitle = "All Appointments";
              dataLineCount = 0;
              scrollOffset = 0;
              for (int i = 0; i < appointments.size(); i++) {
                stringstream ss;
                ss << "Appt #" << appointments[i].getId()
                   << "  |  Patient: " << appointments[i].getPatientId()
                   << "  |  Doctor: " << appointments[i].getDoctorId()
                   << "  |  " << appointments[i].getDate() << "  |  "
                   << appointments[i].getStatus();
                if (dataLineCount < MAX_LINES)
                  dataLines[dataLineCount++] = ss.str();
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x1, y3, w, h)) {
              dataTitle = "All Unpaid Bills";
              dataLineCount = 0;
              scrollOffset = 0;
              float tot = 0;
              for (int i = 0; i < bills.size(); i++) {
                if (bills[i].getStatus() == "unpaid") {
                  stringstream ss;
                  ss << "Bill #" << bills[i].getId()
                     << " | Pat: " << bills[i].getPatientId() << " | PKR "
                     << formatFloat(bills[i].getAmount()) << " | "
                     << bills[i].getDate();
                  if (dataLineCount < MAX_LINES)
                    dataLines[dataLineCount++] = ss.str();
                  tot += bills[i].getAmount();
                }
              }
              if (dataLineCount > 0 && dataLineCount < MAX_LINES) {
                dataLines[dataLineCount++] =
                    "--- Total System Unpaid: PKR " + formatFloat(tot) + " ---";
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y3, w, h)) {
              selectTitle = "Discharge Patient";
              selectItemCount = 0;
              selectScrollOffset = 0;
              for (int i = 0; i < patients.size(); i++) {
                stringstream ss;
                ss << "Pat #" << patients[i].getId() << " | "
                   << patients[i].getName();
                if (selectItemCount < MAX_SELECT) {
                  selectIds[selectItemCount] = patients[i].getId();
                  selectTexts[selectItemCount++] = ss.str();
                }
              }
              pendingAction = ACT_ADM_DISCHARGE;
              currentScreen = SCREEN_SELECT;
            } else if (isMouseOver(x1, y4, w, h)) {
              dataTitle = "Security Log";
              dataLineCount = 0;
              scrollOffset = 0;
              ifstream file("data/security_log.txt");
              if (file.is_open()) {
                string line;
                while (getline(file, line) && dataLineCount < MAX_LINES) {
                  dataLines[dataLineCount++] = line;
                }
                file.close();
              }
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x2, y4, w, h)) {
              dataTitle = "Daily Report";
              dataLineCount = 0;
              scrollOffset = 0;
              string today = getCurrentDate();
              int apptsToday = 0;
              float revenue = 0;
              for (int i = 0; i < appointments.size(); i++) {
                if (appointments[i].getDate() == today)
                  apptsToday++;
              }
              for (int i = 0; i < bills.size(); i++) {
                if (bills[i].getDate() == today &&
                    bills[i].getStatus() == "paid")
                  revenue += bills[i].getAmount();
              }
              dataLines[dataLineCount++] = "Report Date: " + today;
              dataLines[dataLineCount++] =
                  "Total Patients: " + to_string(patients.size());
              dataLines[dataLineCount++] =
                  "Total Doctors: " + to_string(doctors.size());
              dataLines[dataLineCount++] =
                  "Appointments Today: " + to_string(apptsToday);
              dataLines[dataLineCount++] =
                  "Revenue Today: PKR " + formatFloat(revenue);
              currentScreen = SCREEN_DATA;
            } else if (isMouseOver(x1, y5, w, h)) {
              return;
            }
          } else if (currentScreen == SCREEN_DATA ||
                     currentScreen == SCREEN_MESSAGE) {
            if (isMouseOver(300, 550, 200, 40) ||
                isMouseOver(300, 350, 200, 45))
              currentScreen = SCREEN_DASHBOARD;
          } else if (currentScreen == SCREEN_SELECT) {
            if (isMouseOver(300, 550, 200, 40))
              currentScreen = SCREEN_DASHBOARD;
            else {
              float startY = 65;
              float lineH = 40;
              int maxVis = (int)((480 - startY) / lineH);
              for (int i = 0;
                   i < maxVis && (i + selectScrollOffset) < selectItemCount;
                   i++) {
                if (isMouseOver(50, startY + i * lineH, 700, 32)) {
                  int selId = selectIds[i + selectScrollOffset];
                  if (pendingAction == ACT_ADM_REM_DOC) {
                    doctors.removeById(selId);
                    messageText = "Doctor Removed!";
                    currentScreen = SCREEN_MESSAGE;
                  } else if (pendingAction == ACT_ADM_DISCHARGE) {
                    bool hasUnpaid = false;
                    for (int j = 0; j < bills.size(); j++) {
                      if (bills[j].getPatientId() == selId &&
                          bills[j].getStatus() == "unpaid") {
                        hasUnpaid = true;
                        break;
                      }
                    }
                    if (hasUnpaid) {
                      messageText = "Error: Patient has unpaid bills!";
                    } else {
                      patients.removeById(selId);
                      messageText = "Patient Discharged!";
                    }
                    currentScreen = SCREEN_MESSAGE;
                  }
                  break;
                }
              }
            }
          } else if (currentScreen == SCREEN_FORM) {
            float startY = 80;
            float gapY = 55;
            for (int i = 0; i < formFieldCount; i++) {
              if (isMouseOver(300, startY + i * gapY - 5, 400, 35)) {
                activeFormField = i;
                showStatus = false;
              }
            }
            if (isMouseOver(420, startY + formFieldCount * gapY + 30, 180, 45))
              currentScreen = SCREEN_DASHBOARD;
            else if (isMouseOver(200, startY + formFieldCount * gapY + 30, 180,
                                 45)) {
              if (pendingAction == ACT_ADM_ADD_DOC) {
                bool allFilled = true;
                for (int i = 0; i < 5; i++)
                  if (formValues[i].empty())
                    allFilled = false;
                if (allFilled) {
                  try {
                    float fee = stof(formValues[4]);
                    Doctor d(getNewId(doctors), formValues[0], formValues[1],
                             formValues[2], formValues[3], fee);
                    doctors.add(d);
                    messageText = "Doctor Added!";
                    currentScreen = SCREEN_MESSAGE;
                  } catch (...) {
                    showStatus = true;
                    statusMessage = "Fee must be a number.";
                    statusColor = sf::Color::Red;
                  }
                } else {
                  showStatus = true;
                  statusMessage = "Please fill all fields.";
                  statusColor = sf::Color::Red;
                }
              } else if (pendingAction == ACT_ADM_ADD_PAT) {
                bool allFilled = true;
                for (int i = 0; i < 6; i++)
                  if (formValues[i].empty())
                    allFilled = false;
                if (allFilled) {
                  try {
                    int age = stoi(formValues[1]);
                    float balance = stof(formValues[5]);
                    Patient p(getNewId(patients), formValues[0], age,
                              formValues[2], formValues[3], formValues[4],
                              balance);
                    patients.add(p);
                    messageText = "Patient Added Successfully!";
                    currentScreen = SCREEN_MESSAGE;
                  } catch (...) {
                    showStatus = true;
                    statusMessage = "Age and Balance must be numbers.";
                    statusColor = sf::Color::Red;
                  }
                } else {
                  showStatus = true;
                  statusMessage = "Please fill all fields.";
                  statusColor = sf::Color::Red;
                }
              }
            }
          }
        }
      }

      if (currentScreen == SCREEN_FORM && activeFormField >= 0) {
        if (const auto *te = event->getIf<sf::Event::TextEntered>()) {
          string &val = formValues[activeFormField];
          if (te->unicode == 8 && !val.empty())
            val.pop_back();
          else if (te->unicode >= 32 && te->unicode < 127 && val.length() < 30)
            val += static_cast<char>(te->unicode);
          showStatus = false;
        }
      }
      if (const auto *se = event->getIf<sf::Event::MouseWheelScrolled>()) {
        if (currentScreen == SCREEN_DATA) {
          int maxVis = (int)((520 - 65) / 28);
          if (se->delta < 0)
            scrollOffset =
                min(scrollOffset + 3, max(0, dataLineCount - maxVis));
          else if (se->delta > 0)
            scrollOffset = max(scrollOffset - 3, 0);
        } else if (currentScreen == SCREEN_SELECT) {
          int maxVis = (int)((480 - 65) / 40);
          if (se->delta < 0)
            selectScrollOffset =
                min(selectScrollOffset + 3, max(0, selectItemCount - maxVis));
          else if (se->delta > 0)
            selectScrollOffset = max(selectScrollOffset - 3, 0);
        }
      }
    }

    window.clear(sf::Color(30, 30, 30));
    if (currentScreen == SCREEN_DASHBOARD) {
      drawHeader("Admin Panel", "MediCare Hospital Management", accent);
      drawButton(x1, y0, w, h, "Add Doctor", accent);
      drawButton(x2, y0, w, h, "Add Patient", accent);
      drawButton(x1, y1, w, h, "Remove Doctor", accent);
      drawButton(x2, y1, w, h, "View All Patients", accent);
      drawButton(x1, y2, w, h, "View All Doctors", accent);
      drawButton(x2, y2, w, h, "View All Appointments", accent);
      drawButton(x1, y3, w, h, "View Unpaid Bills", accent);
      drawButton(x2, y3, w, h, "Discharge Patient", accent);
      drawButton(x1, y4, w, h, "View Security Log", accent);
      drawButton(x2, y4, w, h, "Generate Daily Report", accent);
      drawButton(x1, y5, w, h, "Logout", sf::Color(192, 57, 43));
    } else if (currentScreen == SCREEN_DATA) {
      drawDataScreen();
    } else if (currentScreen == SCREEN_MESSAGE) {
      drawMessageScreen(accent);
    } else if (currentScreen == SCREEN_SELECT) {
      drawSelectScreen(accent);
    } else if (currentScreen == SCREEN_FORM) {
      drawFormScreen(accent);
    }
    window.display();
  }
}

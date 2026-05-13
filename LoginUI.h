#ifndef LOGINUI_H
#define LOGINUI_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
using namespace std;

const int ROLE_NONE = 0;
const int ROLE_PATIENT = 1;
const int ROLE_DOCTOR = 2;
const int ROLE_ADMIN = 3;
const int ROLE_EXIT = 4;

class LoginResult {
private:
  int role;
  int id;
  string password;
  bool success;

public:
  LoginResult() : role(ROLE_NONE), id(0), password(""), success(false) {}

  int getRole() const { return role; }
  int getId() const { return id; }
  string getPassword() const { return password; }
  bool isSuccess() const { return success; }

  void setRole(int r) { role = r; }
  void setId(int i) { id = i; }
  void setPassword(const string &p) { password = p; }
  void setSuccess(bool s) { success = s; }
};

class LoginUI {
private:
  sf::RenderWindow &window;
  sf::Font font;

  int selectedRole;
  string idText;
  string passwordText;
  bool typingId;
  bool typingPassword;
  bool showError;
  string errorMessage;

  static const int MAX_ATTEMPTS = 3;
  map<int, int> failedAttempts;
  bool locked;
  int lockedRole;

  void drawRoleSelection();
  void drawLoginForm();
  void drawLockedScreen();
  void drawButton(float x, float y, float w, float h, const string &text, sf::Color color);
  bool isMouseOver(float x, float y, float w, float h);

public:
  LoginUI(sf::RenderWindow &window, const string &fontPath);

  LoginResult run();
  void setError(const string &msg);
  void reset();
  void registerFailedAttempt(int role);
  bool isLocked(int role) const;
};

#endif

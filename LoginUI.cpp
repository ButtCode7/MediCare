#include "LoginUI.h"
#include <algorithm>
using namespace std;

LoginUI::LoginUI(sf::RenderWindow& win, const string& fontPath)
    : window(win), selectedRole(ROLE_NONE),
      typingId(false), typingPassword(false),
      showError(false), errorMessage(""),
      locked(false), lockedRole(ROLE_NONE)
{
    if (!font.openFromFile(fontPath)) {
        // Font load failed
    }
}

void LoginUI::reset() {
    selectedRole = ROLE_NONE;
    idText = "";
    passwordText = "";
    typingId = false;
    typingPassword = false;
    showError = false;
    errorMessage = "";
    locked = false;
    lockedRole = ROLE_NONE;
}

void LoginUI::registerFailedAttempt(int role) {
    failedAttempts[role]++;
}

bool LoginUI::isLocked(int role) const {
    auto it = failedAttempts.find(role);
    if (it != failedAttempts.end()) {
        return it->second >= MAX_ATTEMPTS;
    }
    return false;
}

void LoginUI::setError(const string& msg) {
    showError = true;
    errorMessage = msg;
}

bool LoginUI::isMouseOver(float x, float y, float w, float h) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    return (mousePos.x >= x && mousePos.x <= x + w &&
            mousePos.y >= y && mousePos.y <= y + h);
}

void LoginUI::drawButton(float x, float y, float w, float h, const string& text, sf::Color color) {
    sf::RectangleShape btn(sf::Vector2f(w, h));
    btn.setPosition(sf::Vector2f(x, y));
    btn.setFillColor(color);
    btn.setOutlineThickness(2);
    btn.setOutlineColor(sf::Color::White);

    if (isMouseOver(x, y, w, h)) {
        btn.setFillColor(sf::Color(
            static_cast<unsigned char>(min((int)color.r + 30, 255)),
            static_cast<unsigned char>(min((int)color.g + 30, 255)),
            static_cast<unsigned char>(min((int)color.b + 30, 255))
        ));
    }

    window.draw(btn);

    sf::Text label(font, text, 20);
    label.setFillColor(sf::Color::White);
    sf::FloatRect bounds = label.getLocalBounds();
    label.setPosition(sf::Vector2f(x + (w - bounds.size.x) / 2, y + (h - bounds.size.y) / 2 - 5));
    window.draw(label);
}

void LoginUI::drawRoleSelection() {
    sf::Text title(font, "Welcome to MediCare Hospital", 36);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition(sf::Vector2f((800 - titleBounds.size.x) / 2, 40));
    window.draw(title);

    sf::Text subtitle(font, "Management System", 28);
    subtitle.setFillColor(sf::Color(180, 180, 180));
    sf::FloatRect subBounds = subtitle.getLocalBounds();
    subtitle.setPosition(sf::Vector2f((800 - subBounds.size.x) / 2, 90));
    window.draw(subtitle);

    sf::RectangleShape line(sf::Vector2f(600, 2));
    line.setPosition(sf::Vector2f(100, 140));
    line.setFillColor(sf::Color(100, 100, 100));
    window.draw(line);

    sf::Text loginAs(font, "Login as:", 24);
    loginAs.setFillColor(sf::Color(200, 200, 200));
    loginAs.setPosition(sf::Vector2f(320, 170));
    window.draw(loginAs);

    drawButton(250, 220, 300, 60, "Patient", isLocked(ROLE_PATIENT) ? sf::Color(100, 100, 100) : sf::Color(41, 128, 185));
    drawButton(250, 300, 300, 60, "Doctor",  isLocked(ROLE_DOCTOR) ? sf::Color(100, 100, 100) : sf::Color(39, 174, 96));
    drawButton(250, 380, 300, 60, "Admin",   isLocked(ROLE_ADMIN) ? sf::Color(100, 100, 100) : sf::Color(142, 68, 173));
    drawButton(250, 480, 300, 60, "Exit",    sf::Color(192, 57, 43));

    auto drawLockLabel = [&](float y, int role) {
        if (isLocked(role)) {
            sf::Text lockText(font, "LOCKED", 14);
            lockText.setFillColor(sf::Color(255, 80, 80));
            lockText.setStyle(sf::Text::Bold);
            lockText.setPosition(sf::Vector2f(560, y + 20));
            window.draw(lockText);
        }
    };
    drawLockLabel(220, ROLE_PATIENT);
    drawLockLabel(300, ROLE_DOCTOR);
    drawLockLabel(380, ROLE_ADMIN);
}

void LoginUI::drawLoginForm() {
    string roleStr = "";
    sf::Color roleColor = sf::Color::White;

    if (selectedRole == ROLE_PATIENT) {
        roleStr = "Patient";
        roleColor = sf::Color(41, 128, 185);
    } else if (selectedRole == ROLE_DOCTOR) {
        roleStr = "Doctor";
        roleColor = sf::Color(39, 174, 96);
    } else if (selectedRole == ROLE_ADMIN) {
        roleStr = "Admin";
        roleColor = sf::Color(142, 68, 173);
    }

    sf::Text title(font, roleStr + " Login", 32);
    title.setFillColor(roleColor);
    title.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition(sf::Vector2f((800 - titleBounds.size.x) / 2, 50));
    window.draw(title);

    sf::Text idLabel(font, "Enter ID:", 20);
    idLabel.setFillColor(sf::Color::White);
    idLabel.setPosition(sf::Vector2f(200, 150));
    window.draw(idLabel);

    sf::RectangleShape idBox(sf::Vector2f(400, 40));
    idBox.setPosition(sf::Vector2f(200, 180));
    idBox.setFillColor(sf::Color(50, 50, 50));
    idBox.setOutlineThickness(2);
    if (typingId)
        idBox.setOutlineColor(sf::Color::Cyan);
    else
        idBox.setOutlineColor(sf::Color(100, 100, 100));
    window.draw(idBox);

    sf::Text idDisplay(font, idText.empty() ? " " : idText, 20);
    idDisplay.setFillColor(sf::Color::White);
    idDisplay.setPosition(sf::Vector2f(210, 188));
    window.draw(idDisplay);

    sf::Text passLabel(font, "Enter Password:", 20);
    passLabel.setFillColor(sf::Color::White);
    passLabel.setPosition(sf::Vector2f(200, 250));
    window.draw(passLabel);

    sf::RectangleShape passBox(sf::Vector2f(400, 40));
    passBox.setPosition(sf::Vector2f(200, 280));
    passBox.setFillColor(sf::Color(50, 50, 50));
    passBox.setOutlineThickness(2);
    if (typingPassword)
        passBox.setOutlineColor(sf::Color::Cyan);
    else
        passBox.setOutlineColor(sf::Color(100, 100, 100));
    window.draw(passBox);

    string maskedPass = "";
    for (int i = 0; i < (int)passwordText.length(); i++) {
        maskedPass += '*';
    }

    sf::Text passDisplay(font, maskedPass.empty() ? " " : maskedPass, 20);
    passDisplay.setFillColor(sf::Color::White);
    passDisplay.setPosition(sf::Vector2f(210, 288));
    window.draw(passDisplay);

    drawButton(250, 360, 300, 50, "Login", roleColor);
    drawButton(250, 430, 300, 50, "Back", sf::Color(100, 100, 100));

    if (showError) {
        sf::Text errText(font, errorMessage, 18);
        errText.setFillColor(sf::Color::Red);
        sf::FloatRect errBounds = errText.getLocalBounds();
        errText.setPosition(sf::Vector2f((800 - errBounds.size.x) / 2, 500));
        window.draw(errText);
    }
}

void LoginUI::drawLockedScreen() {
    sf::Text title(font, "Account Locked", 36);
    title.setFillColor(sf::Color(255, 80, 80));
    title.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition(sf::Vector2f((800 - titleBounds.size.x) / 2, 100));
    window.draw(title);

    sf::RectangleShape lockIcon(sf::Vector2f(60, 70));
    lockIcon.setPosition(sf::Vector2f(370, 170));
    lockIcon.setFillColor(sf::Color(80, 80, 80));
    lockIcon.setOutlineThickness(3);
    lockIcon.setOutlineColor(sf::Color(255, 80, 80));
    window.draw(lockIcon);

    sf::Text msg1(font, "Too many failed login attempts.", 22);
    msg1.setFillColor(sf::Color(200, 200, 200));
    sf::FloatRect msg1Bounds = msg1.getLocalBounds();
    msg1.setPosition(sf::Vector2f((800 - msg1Bounds.size.x) / 2, 270));
    window.draw(msg1);

    sf::Text msg2(font, "This account has been locked for security.", 18);
    msg2.setFillColor(sf::Color(150, 150, 150));
    sf::FloatRect msg2Bounds = msg2.getLocalBounds();
    msg2.setPosition(sf::Vector2f((800 - msg2Bounds.size.x) / 2, 310));
    window.draw(msg2);

    drawButton(250, 400, 300, 50, "Back to Menu", sf::Color(100, 100, 100));
}

LoginResult LoginUI::run() {
    LoginResult result;

    // If the current role just got locked, switch to locked screen
    if (selectedRole != ROLE_NONE && isLocked(selectedRole)) {
        locked = true;
        lockedRole = selectedRole;
    }

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                result.setRole(ROLE_EXIT);
                result.setSuccess(false);
                return result;
            }

            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Left) {

                    if (selectedRole == ROLE_NONE) {
                        if (isMouseOver(250, 220, 300, 60) && !isLocked(ROLE_PATIENT)) {
                            selectedRole = ROLE_PATIENT;
                            showError = false;
                        }
                        else if (isMouseOver(250, 300, 300, 60) && !isLocked(ROLE_DOCTOR)) {
                            selectedRole = ROLE_DOCTOR;
                            showError = false;
                        }
                        else if (isMouseOver(250, 380, 300, 60) && !isLocked(ROLE_ADMIN)) {
                            selectedRole = ROLE_ADMIN;
                            showError = false;
                        }
                        else if (isMouseOver(250, 480, 300, 60)) {
                            result.setRole(ROLE_EXIT);
                            return result;
                        }
                    }
                    else if (locked) {
                        // Locked screen - only back button
                        if (isMouseOver(250, 400, 300, 50)) {
                            locked = false;
                            lockedRole = ROLE_NONE;
                            selectedRole = ROLE_NONE;
                            idText = "";
                            passwordText = "";
                            typingId = false;
                            typingPassword = false;
                            showError = false;
                        }
                    }
                    else {
                        if (isMouseOver(200, 180, 400, 40)) {
                            typingId = true;
                            typingPassword = false;
                        }
                        else if (isMouseOver(200, 280, 400, 40)) {
                            typingId = false;
                            typingPassword = true;
                        }
                        else if (isMouseOver(250, 360, 300, 50)) {
                            if (!idText.empty() && !passwordText.empty()) {
                                bool validId = true;
                                for (int i = 0; i < (int)idText.length(); i++) {
                                    if (idText[i] < '0' || idText[i] > '9') {
                                        validId = false;
                                        break;
                                    }
                                }

                                if (!validId) {
                                    setError("Invalid ID. Please enter a number.");
                                } else {
                                    result.setRole(selectedRole);
                                    result.setId(stoi(idText));
                                    result.setPassword(passwordText);
                                    result.setSuccess(true);
                                    return result;
                                }
                            } else {
                                setError("Please fill in both fields.");
                            }
                        }
                        else if (isMouseOver(250, 430, 300, 50)) {
                            reset();
                        }
                        else {
                            typingId = false;
                            typingPassword = false;
                        }
                    }
                }
            }

            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (selectedRole != ROLE_NONE) {
                    char c = static_cast<char>(textEvent->unicode);

                    if (typingId) {
                        if (textEvent->unicode == 8 && !idText.empty()) {
                            idText.pop_back();
                        }
                        else if (textEvent->unicode >= 32 && textEvent->unicode < 127 && idText.length() < 10) {
                            idText += c;
                        }
                    }
                    else if (typingPassword) {
                        if (textEvent->unicode == 8 && !passwordText.empty()) {
                            passwordText.pop_back();
                        }
                        else if (textEvent->unicode >= 32 && textEvent->unicode < 127 && passwordText.length() < 30) {
                            passwordText += c;
                        }
                    }

                    showError = false;
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));

        if (selectedRole == ROLE_NONE) {
            drawRoleSelection();
        } else if (locked) {
            drawLockedScreen();
        } else {
            drawLoginForm();
        }

        window.display();
    }

    result.setRole(ROLE_EXIT);
    return result;
}

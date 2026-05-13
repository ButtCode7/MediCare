# MediCore Hospital Management System

A C++ hospital management system built with **SFML 3** for the graphical login interface and console-based menus for day-to-day operations. Supports three user roles: **Patient**, **Doctor**, and **Admin**.

---

## Prerequisites

| Dependency | Version | Purpose |
|---|---|---|
| **C++ Compiler** | C++17 or later | `g++`, `clang++`, or MSVC |
| **CMake** | 3.16+ | Build system |
| **SFML** | 3.x | GUI login window |

### Installing Dependencies

**macOS (Homebrew):**
```bash
brew install cmake sfml
```

**Ubuntu / Debian:**
```bash
sudo apt update
sudo apt install cmake libsfml-dev build-essential
```

**Windows (vcpkg):**
```powershell
vcpkg install sfml
```

---

## Building the Project

1. **Clone or navigate to the project directory:**
   ```bash
   cd "OOP Project"
   ```

2. **Create a build directory and generate build files:**
   ```bash
   mkdir -p build
   cd build
   cmake ..
   ```

3. **Compile:**
   ```bash
   make
   ```
   > On Windows with Visual Studio, use `cmake --build .` instead of `make`.

---

## Running the Application

From the **project root** directory (not the `build/` folder):

```bash
./build/MediCoreHMS
```

> **Important:** The executable must be run from the project root so that it can find the `data/` directory containing patient, doctor, and admin records.

---

## Project Structure

```
OOP Project/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── data/                   # Runtime data files (loaded/saved at runtime)
│   ├── admin.txt           # Admin credentials
│   ├── appointments        # Appointment records
│   ├── bills.txt           # Billing records
│   ├── discharged.txt      # Discharged patient records
│   ├── patients.txt        # Patient records
│   ├── prescriptions.txt   # Prescription records
│   └── security_log.txt    # Failed login attempts log
├── src/                    # Source code
│   ├── main.cpp            # Entry point & console menus
│   ├── LoginUI.cpp/.h      # SFML graphical login interface
│   ├── Person.cpp/.h       # Abstract base class for users
│   ├── Patient.cpp/.h      # Patient model
│   ├── Doctor.cpp/.h       # Doctor model
│   ├── Admin.cpp/.h        # Admin model
│   ├── Appointment.cpp/.h  # Appointment model
│   ├── Bill.cpp/.h         # Billing model
│   ├── Prescription.cpp/.h # Prescription model
│   ├── Storage.h           # Templated in-memory data container
│   ├── FileHandler.cpp/.h  # File I/O for all data types
│   ├── Validator.cpp/.h    # Input validation utilities
│   └── HospitalException.cpp/.h  # Custom exception classes
└── build/                  # Build output (generated)
```

---

## Usage

1. **Launch** the application — an SFML window opens with the login screen.
2. **Select a role** (Patient / Doctor / Admin) and enter your **ID** and **password**.
3. After successful authentication, the GUI window hides and a **console menu** appears with role-specific options.
4. **Logout** from the console menu to return to the graphical login screen.

### Default Admin Credentials

| ID | Password |
|---|---|
| `1` | `admin123` |

### Security

- Accounts are **locked after 3 consecutive failed login attempts** for each role.
- Failed login attempts are recorded in `data/security_log.txt`.

---

## OOP Concepts Demonstrated

- **Inheritance** — `Patient`, `Doctor`, and `Admin` inherit from `Person`
- **Polymorphism** — Pure virtual functions (`displayInfo`, `getRole`)
- **Encapsulation** — Private/protected data members with public accessors
- **Templates** — `Storage<T>` generic container
- **Operator Overloading** — `+=` for patient balance top-up, `<<` for display
- **Exception Handling** — Custom `HospitalException` hierarchy
- **File I/O** — Persistent data storage via `FileHandler`

# Clinic Appointment Scheduling System

A console-based Clinic Appointment Scheduling System developed using the C programming language. This project is designed to manage patient appointments and provide separate functionalities for patients, doctors, receptionists, and administrators.

## Project Overview

The Clinic Appointment Scheduling System simplifies the appointment management process in a clinic. It allows patients to register, log in, book appointments with doctors, and view their appointment history.

It also provides dedicated dashboards for doctors, receptionists, and administrators to manage appointments and clinic-related activities.

## Features

### 1. Patient

- Patient registration and login
- Password confirmation during registration
- Book appointments with available doctors
- Select a doctor for an appointment
- View personal appointment history

### 2. Doctor

- Secure doctor login
- Dedicated doctor dashboard
- View assigned appointments
- Update appointment status

### 3. Receptionist

- Secure receptionist login
- View all patient appointments
- View patient information
- Update appointment status

### 4. Admin

- Initial admin account setup
- Secure admin login
- Create doctor accounts
- Create receptionist accounts
- Access the admin dashboard

## Technologies Used

- **Programming Language:** C
- **Data Storage:** CSV File Handling
- **Password Security:** OpenSSL
- **Password Hashing:** PBKDF2-HMAC-SHA256
- **Development Environment:** Visual Studio Code
- **Version Control:** Git and GitHub

## Project Structure

```text
Clinic_Appointment_System/
│
├── main.c
│
├── patient/
│   ├── patient.c
│   └── patient.h
│
├── doctor/
│   ├── doctor.c
│   └── doctor.h
│
├── receptionist/
│   ├── receptionist.c
│   └── receptionist.h
│
├── admin/
│   ├── admin.c
│   └── admin.h
│
├── common/
│   ├── password.c
│   └── password.h
│
├── database/
│
├── .gitignore
└── README.md
```

## Security Features

- Passwords are not stored as plain text.
- Passwords are protected using salted password hashing.
- OpenSSL is used for secure password hashing.
- Sensitive database files are excluded from Git tracking through `.gitignore`.

## Installation and Setup

### Prerequisites

- macOS
- GCC or Clang compiler
- OpenSSL 3

### Clone the Repository

```bash
git clone https://github.com/USERNAME/Clinic_Appointment_System.git
```

```bash
cd Clinic_Appointment_System
```

### Compile the Project

For macOS with Homebrew OpenSSL:

```bash
gcc main.c patient/*.c admin/*.c receptionist/*.c doctor/*.c common/*.c \
-Icommon \
-I/opt/homebrew/opt/openssl@3/include \
-L/opt/homebrew/opt/openssl@3/lib \
-Wl,-rpath,/opt/homebrew/opt/openssl@3/lib \
-lcrypto -o main
```

### Run the Application

```bash
./main
```

## Data Storage

The system uses CSV files for storing user and appointment information.

Database files are excluded from the Git repository to protect sensitive information. Required database files and the initial admin activation key must be configured locally before running the application.

## Future Improvements

- Improve the console user interface.
- Add appointment search and filtering.
- Improve input validation and error handling.
- Add more advanced appointment management features.
- Introduce a graphical user interface.

## Author

Developed as a C programming capstone project.

---

**Note:** This project is developed for educational purposes.

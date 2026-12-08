# Blood Bank and Donor Management System

## Project 12 – C Programming Mini Project

## 1. Project Overview

The Blood Bank and Donor Management System is a menu-driven application developed using the C programming language.

The system is designed to register blood donors, maintain blood group availability, record blood donations, search for matching blood groups and manage blood stock during emergency requests.

It helps maintain donor information and blood stock records in an organized way.

## 2. Problem Statement

Develop a blood bank application to register donors, maintain blood group availability, record blood donations, search for matching blood groups and manage blood stock during emergency requests.

### Problems Identified

- Manual donor registration takes time.
- Maintaining blood group availability manually can cause errors.
- Searching for donors with a particular blood group is difficult.
- Tracking blood donations and stock is inconvenient.
- Managing emergency blood requests requires updated stock information.

## 3. Objectives

- Register and maintain donor information.
- Maintain blood stock for different blood groups.
- Record blood donations.
- Search donors according to blood group.
- Check blood availability.
- Manage emergency blood requests.
- Store records using file handling.

## 4. Features

1. **Donor Registration:** Register donors with their name, age, phone number, blood group and identification details.
2. **Donor Search:** Search donors using their blood group.
3. **Blood Stock Management:** Add donated units to the appropriate blood group stock.
4. **Blood Availability:** Display the available stock for all eight blood groups.
5. **Emergency Requests:** Check stock and process requests when sufficient units are available.
6. **Donation History:** Store and display donation records.
7. **File Handling:** Maintain donor, stock, donation and request information in text files.
8. **Menu-Driven Interface:** Provide simple menu options to operate the system.

## 5. Technologies Used

- Programming Language: C
- IDE: Visual Studio Code
- Compiler: GCC
- Version Control: Git
- Repository Hosting: GitHub

## 6. Mandatory C Concepts

| C Concept | Implementation |
|---|---|
| Arrays | Store donor records and blood stock |
| Functions | Register, search, update stock and check availability |
| Pointers | Access donor and blood stock records |
| Structures | Donor, BloodUnit and BloodRequest |
| Union | Store donor card number or another identification number |
| File Pointers | Store donor details, donation history and requests |
| Storage Classes | static, register, auto and extern |

## 7. Team Members and Responsibilities

| Team Member | Responsibility | File |
|---|---|---|
| Vishnu S T | Donor Registration and Search | donor.c |
| Vengatesh G | Blood Stock Management | stock.c |
| Anbuchelvan V | Blood Availability and Emergency Requests | requests.c |
| Sowmiya C | Donation History and Main Menu | reports.c |

## 8. Project File Structure

```text
Blood_Bank_Project/
│
├── common.h
├── donor.c
├── stock.c
├── requests.c
├── reports.c
│
└── README.md
```

The following text files are created when the program runs:

- donors.txt
- blood_stock.txt
- donations.txt
- requests.txt

## 9. How to Compile and Run

### Requirements

- Windows computer
- GCC compiler
- Visual Studio Code

### Step 1: Install GCC

Install MSYS2 from:

https://www.msys2.org/

Open the MSYS2 UCRT64 terminal and run:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

### Step 2: Check GCC Installation

Open the VS Code terminal and type:

```bash
gcc --version
```

### Step 3: Open the Project Folder

Open the Blood_Bank_Project folder in Visual Studio Code.

### Step 4: Compile the Program

Run this command in the VS Code terminal:

```bash
gcc -std=c11 -Wall -Wextra donor.c stock.c requests.c reports.c -o blood_bank.exe
```

### Step 5: Run the Program

In Windows PowerShell, type:

```powershell
.\blood_bank.exe
```

## 10. How to Use the Application

1. Select option 1 to register a donor.
2. Select option 2 to search for donors by blood group.
3. Select option 3 to add donated units to blood stock.
4. Select option 4 to check available blood stock.
5. Select option 5 to make an emergency blood request.
6. Select option 6 to view all registered donors.
7. Select option 7 to view donation history.
8. Select option 0 to exit the application.

## 11. Limitations

- This is a basic educational console-based application.
- It does not use a database.
- It does not include user authentication.
- It does not verify medical eligibility or blood compatibility.
- Records are stored in local text files.

## 12. Future Enhancements

- Add a graphical user interface.
- Integrate a database for permanent storage.
- Add administrator login.
- Add donor eligibility verification.
- Generate detailed blood stock reports.
- Add blood expiry date tracking.

## 13. Conclusion

The Blood Bank and Donor Management System demonstrates how C programming concepts can be used to develop a simple application for blood bank management.

It provides basic functions for donor registration, blood stock management, donor searching, blood availability checking and emergency blood requests.

The project also demonstrates arrays, functions, pointers, structures, unions, file handling and storage classes.
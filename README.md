# Smart Parking and Vehicle Management System

## Project Overview

The **Smart Parking and Vehicle Management System** is a C programming mini-project designed to manage vehicle parking in a simple and organized way.

The system helps parking administrators register incoming vehicles, allocate available parking slots, calculate parking fees, manage vehicle exits, and maintain parking records.

This project demonstrates important C programming concepts such as arrays, functions, pointers, structures, unions, file handling, and storage classes.

## Problem Statement

Managing vehicle parking manually can create several problems:

- **Manual record maintenance:** Writing vehicle details in registers takes time and can lead to mistakes.
- **Parking slot confusion:** It can be difficult to identify which parking slots are available or occupied.
- **Time-consuming fee calculation:** Calculating parking charges manually may result in errors.
- **Difficulty tracking vehicles:** Finding details of currently parked vehicles can be inconvenient.
- **Record management:** Maintaining entry and exit records manually makes it difficult to review parking activity.

## Proposed Solution

The Smart Parking and Vehicle Management System provides a simple menu-driven solution using the C programming language.

It maintains vehicle information, allocates parking slots, calculates parking fees, updates slot availability when vehicles exit, and stores parking activity in a file.

## Features

1. **Vehicle Registration** – Register incoming vehicles and store their details.
2. **Automatic Parking Slot Allocation** – Assign an available parking slot to a vehicle.
3. **Parking Slot Management** – Display available and occupied parking slots.
4. **Active Vehicle Details** – View the vehicles currently parked.
5. **Parking Fee Calculation** – Calculate parking charges based on parking duration.
6. **Vehicle Exit Management** – Process vehicle exits and make the parking slot available again.
7. **Parking Records** – Store vehicle entry and exit details in a file.
8. **Menu-Driven Interface** – Provide simple options for users to operate the system.

## Technologies Used

- **Programming Language:** C
- **Editor:** Visual Studio Code
- **Compiler:** GCC (GNU Compiler Collection)
- **Version Control:** Git
- **Repository Hosting:** GitHub

## C Programming Concepts Used

| Concept | Application in the Project |
|---|---|
| Arrays | Store and manage parking slot and vehicle information |
| Functions | Divide the program into smaller operations |
| Pointers | Pass and access data through memory addresses |
| Structures | Store vehicle details together |
| Union | Store alternative vehicle identification information |
| File Handling | Save parking entry and exit records |
| Storage Classes | Demonstrate `auto`, `register`, `static`, and `extern` |

## How to Compile and Run

### Requirements

- A Windows computer
- GCC compiler installed
- Visual Studio Code (or another C editor)

### Step 1: Install GCC

Install GCC using MSYS2 from:

https://www.msys2.org/

Open the **MSYS2 UCRT64** terminal and run:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

### Step 2: Check GCC Installation

Open the VS Code terminal and run:

```bash
gcc --version
```

### Step 3: Open the Project Folder

Open the project folder in Visual Studio Code.

### Step 4: Compile the Program

If the source file is named `smart_parking.c`, run:

```bash
gcc -std=c11 -Wall -Wextra smart_parking.c -o smart_parking.exe
```

### Step 5: Run the Program

On Windows PowerShell, run:

```powershell
.\smart_parking.exe
```

The program will display a menu through which the user can register vehicles, view parking slots, calculate fees, manage vehicle exits, and view records.

## Project Limitations

- The current parking information is maintained in memory and resets when the program is restarted.
- The parking activity log is stored in a local text file.
- The system is designed as a basic console-based application.
- The project does not use a database or graphical user interface.

## Future Enhancements

- Add a graphical user interface.
- Integrate a database for permanent vehicle and parking information.
- Add user login and administrator authentication.
- Support multiple parking areas.
- Generate detailed daily and monthly parking reports.

## Team Members

| Member | Responsibility |
|---|---|
| Member 1 | Vehicle Registration |
| Member 2 | Parking Slot Management |
| Member 3 | Parking Fee Calculation |
| Member 4 | Vehicle Exit and Reports |

*Replace the member labels with your actual team members' names.*

## Conclusion

The Smart Parking and Vehicle Management System demonstrates how C programming can be used to solve a real-world parking management problem. It simplifies vehicle registration, parking slot allocation, fee calculation, and record maintenance while demonstrating fundamental C programming concepts.
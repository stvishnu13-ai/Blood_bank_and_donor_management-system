# How to Run the Blood Bank and Donor Management System

Follow these simple steps to compile and run the program on Windows.

---

## 1. Check GCC Compiler

Open **PowerShell** or **Command Prompt** (or the VS Code terminal) and check if GCC is installed:

```powershell
gcc --version
```

If GCC is not installed, you can install it using `winget` in PowerShell:

```powershell
winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
```

After installation, close and reopen your terminal, then run `gcc --version` again to confirm it works.

---

## 2. Open the Project Folder

Navigate into the project folder:

```powershell
cd Blood_bank_and_donor_management-system
```

---

## 3. Compile the Code

Run this command to compile all C source files into `blood_bank.exe`:

```powershell
gcc -std=c11 -Wall -Wextra donor.c stock.c requests.c reports.c -o blood_bank.exe
```

If there are no errors, `blood_bank.exe` is created in the folder.

---

## 4. Run the Program

Start the application:

```powershell
.\blood_bank.exe
```

You will see the main menu:

```text
====== BLOOD BANK AND DONOR MANAGEMENT SYSTEM ======
1. Register donor
2. Search donor by blood group
3. Update blood stock
4. Check blood availability
5. Make emergency blood request
6. View all donors
7. View donation history
0. Exit
Enter your choice:
```

---

## 5. Using the Menu (Quick Walkthrough)

1. **Register donor (`1`)**: Enter a one-word name, age (18 or older), phone number, blood group (`A+`, `A-`, `B+`, `B-`, `AB+`, `AB-`, `O+`, `O-`), ID type (`C` or `O`), and ID number.
2. **Search donor (`2`)**: Enter a blood group to see matching registered donors.
3. **Update blood stock (`3`)**: Enter the donor ID (or `0` for an anonymous donation) and the number of donated units to add. This updates stock and records the donation history.
4. **Check blood availability (`4`)**: Displays the current unit count for all 8 blood groups.
5. **Make emergency blood request (`5`)**: Enter the hospital/requester name (one word), required blood group, and units needed. If enough stock is available, it deducts the units and saves the request.
6. **View all donors (`6`)**: Lists every registered donor.
7. **View donation history (`7`)**: Shows all recorded donations.
8. **Exit (`0`)**: Closes the program.

---

## 6. Data Files

When you use the program, records are saved automatically in the same folder:

- `donors.txt` — registered donors
- `blood_stock.txt` — current blood unit counts
- `donations.txt` — donation history
- `requests.txt` — approved emergency requests

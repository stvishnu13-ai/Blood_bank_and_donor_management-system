
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SLOTS 10

// UNION: Vehicle identification details
union VehicleID {
    char regNo[20];
    int passID;
};

// STRUCTURE: Vehicle details
struct Vehicle {
    int id;
    char owner[50];
    char type[20];
    int idType;
    union VehicleID identity;
    int slot;
    time_t entryTime;
    int active;
};

// STRUCTURE: Parking slot details
struct ParkingSlot {
    int slotNo;
    int occupied;
};

// STRUCTURE: Parking payment record
struct ParkingRecord {
    int vehicleID;
    int slotNo;
    double fee;
};

// ARRAY: Store vehicle and parking details
struct Vehicle vehicles[MAX_VEHICLES];
struct ParkingSlot slots[MAX_SLOTS];

int vehicleCount = 0;
int nextID = 1;

// EXTERN storage class
extern double hourlyRate;
double hourlyRate = 20.0;

// STATIC storage class
static int totalSlots = MAX_SLOTS;

// FUNCTION: Allocate parking slot
int allocateSlot(struct Vehicle *v) {
    register int i;

    for (i = 0; i < totalSlots; i++) {
        if (slots[i].occupied == 0) {
            slots[i].occupied = 1;
            v->slot = i;
            return i;
        }
    }

    return -1;
}

// MODULE 1: Vehicle Registration
void vehicleEntry() {
    struct Vehicle *v;

    if (vehicleCount >= MAX_VEHICLES) {
        printf("Vehicle limit reached!\n");
        return;
    }

    v = &vehicles[vehicleCount];

    v->id = nextID++;

    printf("Enter owner name (one word): ");
    scanf("%49s", v->owner);

    printf("Enter vehicle type (Car/Bike/Van): ");
    scanf("%19s", v->type);

    printf("1. Registration Number\n");
    printf("2. Parking Pass ID\n");
    printf("Choose identification type: ");
    scanf("%d", &v->idType);

    if (v->idType == 1) {
        printf("Enter registration number: ");
        scanf("%19s", v->identity.regNo);
    }
    else if (v->idType == 2) {
        printf("Enter parking pass ID: ");
        scanf("%d", &v->identity.passID);
    }
    else {
        printf("Invalid identification type!\n");
        return;
    }

    v->entryTime = time(NULL);
    v->active = 1;

    if (allocateSlot(v) == -1) {
        printf("No parking slots available!\n");
        v->active = 0;
        return;
    }

    vehicleCount++;

    // FILE HANDLING: Save vehicle entry
    FILE *fp = fopen("parking.txt", "a");

    if (fp != NULL) {
        fprintf(fp,
                "ENTRY: Vehicle ID=%d Owner=%s Slot=%d\n",
                v->id, v->owner, v->slot + 1);
        fclose(fp);
    }

    printf("\nVehicle registered successfully!\n");
    printf("Vehicle ID: %d\n", v->id);
    printf("Allocated Slot: %d\n", v->slot + 1);
}

// MODULE 2: Display Parking Slots
void displaySlots() {
    int vacant = 0;

    printf("\n--- PARKING SLOT STATUS ---\n");

    for (int i = 0; i < totalSlots; i++) {
        if (slots[i].occupied == 0) {
            printf("Slot %d: VACANT\n", i + 1);
            vacant++;
        }
        else {
            printf("Slot %d: OCCUPIED\n", i + 1);
        }
    }

    printf("\nTotal Slots: %d\n", totalSlots);
    printf("Vacant Slots: %d\n", vacant);
    printf("Occupied Slots: %d\n", totalSlots - vacant);
}

// Display Active Vehicles
void displayVehicles() {
    int found = 0;

    printf("\n--- ACTIVE VEHICLES ---\n");

    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].active) {
            found = 1;

            printf("\nVehicle ID: %d", vehicles[i].id);
            printf("\nOwner: %s", vehicles[i].owner);
            printf("\nType: %s", vehicles[i].type);
            printf("\nParking Slot: %d\n",
                   vehicles[i].slot + 1);

            if (vehicles[i].idType == 1) {
                printf("Registration Number: %s\n",
                       vehicles[i].identity.regNo);
            }
            else {
                printf("Parking Pass ID: %d\n",
                       vehicles[i].identity.passID);
            }
        }
    }

    if (!found) {
        printf("No active vehicles!\n");
    }
}

// MODULE 3: Calculate Parking Fee
double calculateParkingFee(struct Vehicle *v) {

    // AUTO storage class
    auto double seconds =
        difftime(time(NULL), v->entryTime);

    auto int hours = (int)((seconds + 3599) / 3600);

    if (hours < 1) {
        hours = 1;
    }

    return hours * hourlyRate;
}

// MODULE 4: Vehicle Exit and Payment
void vehicleExit() {
    int id, found = -1;

    printf("Enter Vehicle ID: ");
    scanf("%d", &id);

    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].id == id &&
            vehicles[i].active) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    struct Vehicle *v = &vehicles[found];

    double fee = calculateParkingFee(v);

    struct ParkingRecord record;

    record.vehicleID = v->id;
    record.slotNo = v->slot + 1;
    record.fee = fee;

    printf("\n========== PARKING BILL ==========\n");
    printf("Vehicle ID: %d\n", record.vehicleID);
    printf("Owner: %s\n", v->owner);
    printf("Vehicle Type: %s\n", v->type);
    printf("Parking Slot: %d\n", record.slotNo);
    printf("Hourly Rate: Rs. %.2f\n", hourlyRate);
    printf("Total Fee: Rs. %.2f\n", record.fee);
    printf("==================================\n");

    // Save exit and payment details
    FILE *fp = fopen("parking.txt", "a");

    if (fp != NULL) {
        fprintf(fp,
                "EXIT: Vehicle ID=%d Slot=%d Fee=Rs.%.2f\n",
                record.vehicleID,
                record.slotNo,
                record.fee);
        fclose(fp);
    }

    // Release parking slot
    slots[v->slot].occupied = 0;
    v->active = 0;

    printf("Vehicle exited successfully!\n");
    printf("Slot %d is now vacant.\n", record.slotNo);
}

// MODULE 4: Generate Parking Report
void generateReport() {
    char line[200];

    FILE *fp = fopen("parking.txt", "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n===== PARKING ENTRY/EXIT REPORT =====\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }

    fclose(fp);
}

// MAIN FUNCTION
int main() {
    int choice;

    // Initialize all parking slots
    for (int i = 0; i < MAX_SLOTS; i++) {
        slots[i].slotNo = i + 1;
        slots[i].occupied = 0;
    }

    do {
        printf("\n====================================\n");
        printf(" SMART PARKING MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Vehicle Entry\n");
        printf("2. View Parking Slots\n");
        printf("3. View Active Vehicles\n");
        printf("4. Vehicle Exit and Payment\n");
        printf("5. Generate Parking Report\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                vehicleEntry();
                break;

            case 2:
                displaySlots();
                break;

            case 3:
                displayVehicles();
                break;

            case 4:
                vehicleExit();
                break;

            case 5:
                generateReport();
                break;

            case 0:
                printf("Thank you for using Smart Parking!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

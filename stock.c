#include <stdio.h>
#include <string.h>
#include "common.h"

BloodUnit bloodStock[BLOOD_GROUPS] = {
    {"A+", 0},
    {"A-", 0},
    {"B+", 0},
    {"B-", 0},
    {"AB+", 0},
    {"AB-", 0},
    {"O+", 0},
    {"O-", 0}
};

int findBloodGroupIndex(const char *group)
{
    int i;

    for (i = 0; i < BLOOD_GROUPS; i++) {
        if (strcmp(bloodStock[i].group, group) == 0)
            return i;
    }

    return -1;
}

void loadBloodStock(void)
{
    FILE *fp = fopen("blood_stock.txt", "r");

    int i, units;
    char group[4];

    if (fp == NULL)
        return;

    while (fscanf(fp, "%3s %d", group, &units) == 2) {

        i = findBloodGroupIndex(group);

        if (i >= 0 && units >= 0)
            bloodStock[i].units = units;
    }

    fclose(fp);
}

void saveBloodStock(void)
{
    FILE *fp = fopen("blood_stock.txt", "w");

    int i;

    if (fp == NULL) {
        printf("Error saving blood stock.\n");
        return;
    }

    for (i = 0; i < BLOOD_GROUPS; i++) {
        fprintf(fp, "%s %d\n",
                bloodStock[i].group,
                bloodStock[i].units);
    }

    fclose(fp);
}

void updateBloodStock(void)
{
    char group[4];
    int donorId;
    int units;
    int index;
    const Donor *donor = NULL;
    Donor anonDonor;

    BloodUnit *stockPointer = bloodStock;

    printf("Enter donor ID (0 for anonymous donation): ");
    if (scanf("%d", &donorId) != 1) {
        clearInputLine();
        printf("Invalid donor ID.\n");
        return;
    }

    if (donorId > 0) {
        donor = findDonorById(donorId);
        if (donor == NULL) {
            printf("Donor ID %d not found.\n", donorId);
            return;
        }
        strcpy(group, donor->bloodGroup);
        printf("Donor: %s | Blood Group: %s\n", donor->name, group);
    } else {
        printf("Enter donor blood group: ");
        scanf("%3s", group);
        toUpperStr(group);
    }

    index = findBloodGroupIndex(group);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    printf("Enter donated units to add: ");
    if (scanf("%d", &units) != 1) {
        clearInputLine();
        printf("Invalid number of units.\n");
        return;
    }

    if (units <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    (stockPointer + index)->units += units;

    saveBloodStock();

    if (donor != NULL) {
        recordDonation(donor, units);
    } else {
        anonDonor.id = 0;
        strcpy(anonDonor.name, "Anonymous");
        strcpy(anonDonor.bloodGroup, group);
        recordDonation(&anonDonor, units);
    }

    printf("%d unit(s) added to %s stock.\n",
           units, group);

    printf("New stock: %d units\n",
           (stockPointer + index)->units);
}

void checkAvailability(void)
{
    int i;

    BloodUnit *ptr = bloodStock;

    printf("\n------ AVAILABLE BLOOD STOCK ------\n");

    for (i = 0; i < BLOOD_GROUPS; i++) {
        printf("%-4s : %d unit(s)\n",
               (ptr + i)->group,
               (ptr + i)->units);
    }
}
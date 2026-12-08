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

    int units;
    int index;

    BloodUnit *stockPointer = bloodStock;

    printf("Enter donor blood group: ");
    scanf("%3s", group);

    index = findBloodGroupIndex(group);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    printf("Enter donated units to add: ");
    scanf("%d", &units);

    if (units <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    (stockPointer + index)->units += units;

    saveBloodStock();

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
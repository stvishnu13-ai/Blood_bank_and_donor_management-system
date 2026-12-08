#include <stdio.h>
#include <string.h>
#include "common.h"

void makeEmergencyRequest(void)
{
    BloodRequest request;

    int index;

    auto int availableUnits = 0;

    printf("Enter requester/hospital name (one word): ");
    scanf("%49s", request.requester);

    printf("Enter required blood group: ");
    scanf("%3s", request.bloodGroup);
    toUpperStr(request.bloodGroup);

    index = findBloodGroupIndex(request.bloodGroup);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    printf("Enter number of units required: ");
    if (scanf("%d", &request.units) != 1) {
        clearInputLine();
        printf("Invalid number of units.\n");
        return;
    }

    if (request.units <= 0) {
        printf("Requested units must be greater than zero.\n");
        return;
    }

    availableUnits = bloodStock[index].units;

    if (availableUnits < request.units) {

        printf("Insufficient stock.\n");

        printf("Available: %d unit(s)\n",
               availableUnits);

        printf("Requested: %d unit(s)\n",
               request.units);

        return;
    }

    bloodStock[index].units -= request.units;

    saveBloodStock();

    saveRequest(&request);

    printf("Request approved.\n");

    printf("%d unit(s) of %s issued.\n",
           request.units,
           request.bloodGroup);

    printf("Remaining stock: %d unit(s).\n",
           bloodStock[index].units);
}
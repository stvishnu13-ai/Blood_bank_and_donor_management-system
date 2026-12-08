#include <stdio.h>
#include <string.h>
#include "common.h"

static Donor donors[MAX_DONORS];
static int donorCount = 0;

static void loadDonors(void)
{
    FILE *fp = fopen("donors.txt", "r");

    if (fp == NULL)
        return;

    donorCount = 0;

    while (donorCount < MAX_DONORS) {
        Donor d;
        char idValue[30];

        if (fscanf(fp, "%d %49s %d %19s %3s %c %29s",
                   &d.id, d.name, &d.age, d.phone,
                   d.bloodGroup, &d.idType, idValue) != 7)
            break;

        if (d.idType == 'C' || d.idType == 'c')
            strcpy(d.identification.donorCardNumber, idValue);
        else
            strcpy(d.identification.otherID, idValue);

        donors[donorCount++] = d;
    }

    fclose(fp);
}

static void saveDonor(const Donor *d)
{
    FILE *fp = fopen("donors.txt", "a");

    if (fp == NULL) {
        printf("Error opening donor file.\n");
        return;
    }

    if (d->idType == 'C' || d->idType == 'c') {
        fprintf(fp, "%d %s %d %s %s C %s\n",
                d->id, d->name, d->age, d->phone,
                d->bloodGroup,
                d->identification.donorCardNumber);
    }
    else {
        fprintf(fp, "%d %s %d %s %s O %s\n",
                d->id, d->name, d->age, d->phone,
                d->bloodGroup,
                d->identification.otherID);
    }

    fclose(fp);
}

int getDonorCount(void)
{
    return donorCount;
}

const Donor *findDonorById(int id)
{
    int i;

    if (donorCount == 0)
        loadDonors();

    for (i = 0; i < donorCount; i++) {
        if (donors[i].id == id)
            return &donors[i];
    }

    return NULL;
}

void registerDonor(void)
{
    Donor d;
    char idValue[30];

    if (donorCount == 0)
        loadDonors();

    if (donorCount >= MAX_DONORS) {
        printf("Donor list is full.\n");
        return;
    }

    d.id = (donorCount == 0) ? 1 :
           donors[donorCount - 1].id + 1;

    printf("Donor ID: %d\n", d.id);

    printf("Enter donor name (one word): ");
    scanf("%49s", d.name);

    printf("Enter age: ");
    if (scanf("%d", &d.age) != 1) {
        clearInputLine();
        printf("Invalid age.\n");
        return;
    }

    if (d.age < minimumDonorAge) {
        printf("Donor must be at least %d years old.\n",
               minimumDonorAge);
        return;
    }

    printf("Enter phone number: ");
    scanf("%19s", d.phone);

    printf("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    scanf("%3s", d.bloodGroup);
    toUpperStr(d.bloodGroup);

    if (findBloodGroupIndex(d.bloodGroup) < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    printf("Identification type (C = Donor Card, O = Other ID): ");
    scanf(" %c", &d.idType);

    if (d.idType != 'C' && d.idType != 'c' &&
        d.idType != 'O' && d.idType != 'o') {
        printf("Invalid identification type.\n");
        return;
    }

    printf("Enter identification number: ");
    scanf("%29s", idValue);

    if (d.idType == 'C' || d.idType == 'c')
        strcpy(d.identification.donorCardNumber, idValue);
    else
        strcpy(d.identification.otherID, idValue);

    donors[donorCount++] = d;

    saveDonor(&d);

    printf("Donor registered successfully.\n");
}

void searchDonor(void)
{
    char group[4];
    int found = 0;

    register int i;

    if (donorCount == 0)
        loadDonors();

    printf("Enter blood group to search: ");
    scanf("%3s", group);
    toUpperStr(group);

    for (i = 0; i < donorCount; i++) {
        if (strcmp(donors[i].bloodGroup, group) == 0) {

            printf("ID: %d | Name: %s | Age: %d | "
                   "Phone: %s | Group: %s\n",
                   donors[i].id,
                   donors[i].name,
                   donors[i].age,
                   donors[i].phone,
                   donors[i].bloodGroup);

            found = 1;
        }
    }

    if (!found)
        printf("No donor found for blood group %s.\n", group);
}

void showAllDonors(void)
{
    int i;

    if (donorCount == 0)
        loadDonors();

    if (donorCount == 0) {
        printf("No donor records available.\n");
        return;
    }

    for (i = 0; i < donorCount; i++) {
        printf("ID: %d | %s | Age: %d | %s | %s\n",
               donors[i].id,
               donors[i].name,
               donors[i].age,
               donors[i].phone,
               donors[i].bloodGroup);
    }
}
#include <ctype.h>
#include <stdio.h>
#include "common.h"

int minimumDonorAge = 18;
int bloodBankOpen = 1;

void toUpperStr(char *s)
{
    for (; *s != '\0'; s++) {
        *s = (char)toupper((unsigned char)*s);
    }
}

void clearInputLine(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void initializeSystem(void)
{
    loadBloodStock();
}

void recordDonation(const Donor *donor, int units)
{
    FILE *fp = fopen("donations.txt", "a");

    if (fp == NULL) {
        printf("Could not write donation history.\n");
        return;
    }

    fprintf(fp,
            "DonorID:%d Name:%s BloodGroup:%s Units:%d\n",
            donor->id,
            donor->name,
            donor->bloodGroup,
            units);

    fclose(fp);
}

void saveRequest(const BloodRequest *request)
{
    FILE *fp = fopen("requests.txt", "a");

    if (fp == NULL) {
        printf("Could not write request history.\n");
        return;
    }

    fprintf(fp,
            "Requester:%s BloodGroup:%s Units:%d\n",
            request->requester,
            request->bloodGroup,
            request->units);

    fclose(fp);
}

void showDonationHistory(void)
{
    FILE *fp = fopen("donations.txt", "r");

    char line[200];
    int hasRecords = 0;

    if (fp == NULL) {
        printf("No donation history available yet.\n");
        return;
    }

    printf("\n------ DONATION HISTORY ------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
        hasRecords = 1;
    }

    if (!hasRecords)
        printf("No donation history available yet.\n");

    fclose(fp);
}

static void displayMenu(void)
{
    printf("\n====== BLOOD BANK AND DONOR MANAGEMENT SYSTEM ======\n");

    printf("1. Register donor\n");
    printf("2. Search donor by blood group\n");
    printf("3. Update blood stock\n");
    printf("4. Check blood availability\n");
    printf("5. Make emergency blood request\n");
    printf("6. View all donors\n");
    printf("7. View donation history\n");
    printf("0. Exit\n");

    printf("Enter your choice: ");
}

int main(void)
{
    int choice;

    if (!bloodBankOpen) {
        printf("Blood bank is currently closed.\n");
        return 0;
    }

    initializeSystem();

    do {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                printf("\nEnd of input. Exiting.\n");
                break;
            }
            clearInputLine();
            printf("Invalid input. Please enter a number.\n");
            choice = -1;
            continue;
        }

        switch (choice) {

            case 1:
                registerDonor();
                break;

            case 2:
                searchDonor();
                break;

            case 3:
                updateBloodStock();
                break;

            case 4:
                checkAvailability();
                break;

            case 5:
                makeEmergencyRequest();
                break;

            case 6:
                showAllDonors();
                break;

            case 7:
                showDonationHistory();
                break;

            case 0:
                printf("Thank you for using the Blood Bank System.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
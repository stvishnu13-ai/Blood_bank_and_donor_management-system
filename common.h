#ifndef COMMON_H
#define COMMON_H

#define MAX_DONORS 200
#define BLOOD_GROUPS 8

typedef union {
    char donorCardNumber[30];
    char otherID[30];
} DonorID;

typedef struct {
    int id;
    char name[50];
    int age;
    char phone[20];
    char bloodGroup[4];
    char idType;
    DonorID identification;
} Donor;

typedef struct {
    char group[4];
    int units;
} BloodUnit;

typedef struct {
    char requester[50];
    char bloodGroup[4];
    int units;
} BloodRequest;

extern BloodUnit bloodStock[BLOOD_GROUPS];
extern int minimumDonorAge;
extern int bloodBankOpen;

void initializeSystem(void);
void registerDonor(void);
void searchDonor(void);
void updateBloodStock(void);
void checkAvailability(void);
void makeEmergencyRequest(void);
void showDonationHistory(void);
void showAllDonors(void);
int getDonorCount(void);
const Donor *findDonorById(int id);
int findBloodGroupIndex(const char *group);
void saveBloodStock(void);
void loadBloodStock(void);
void recordDonation(const Donor *donor, int units);
void saveRequest(const BloodRequest *request);
void toUpperStr(char *s);
void clearInputLine(void);

#endif
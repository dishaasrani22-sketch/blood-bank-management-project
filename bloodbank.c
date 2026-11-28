#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define GROUPS 8
#define NAME_LEN 50
#define PHONE_LEN 20

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char bloodGroup[5];
    char phone[PHONE_LEN];
} Donor;

typedef struct {
    char group[5];
    int units;
} BloodStock;

Donor* donors = NULL;
int donorCount = 0;
int capacity = 0;

BloodStock stock[GROUPS] = {
    {"A+", 0}, {"A-", 0}, {"B+", 0}, {"B-", 0},
    {"AB+", 0}, {"AB-", 0}, {"O+", 0}, {"O-", 0}
};

void toUpper(char *str) {
    for(int i=0; str[i]; i++) str[i] = toupper(str[i]);
}

void parseGroup(char* grp, char* abo, char* rh){
    int len = strlen(grp);
    *rh = grp[len-1];
    strncpy(abo, grp, len-1);
    abo[len-1] = '\0';
}

int isCompatible(char* donorGrp, char* recipientGrp) {
    char dAbo[4], rAbo[4];
    char dRh, rRh;
    parseGroup(donorGrp, dAbo, &dRh);
    parseGroup(recipientGrp, rAbo, &rRh);
    if(dRh == '+' && rRh == '-') return 0;
    if(strcmp(dAbo, "O") == 0) return 1;
    if(strcmp(dAbo, "A") == 0) return (strcmp(rAbo, "A") == 0 || strcmp(rAbo, "AB") == 0);
    if(strcmp(dAbo, "B") == 0) return (strcmp(rAbo, "B") == 0 || strcmp(rAbo, "AB") == 0);
    if(strcmp(dAbo, "AB") == 0) return (strcmp(rAbo, "AB") == 0);
    return 0;
}

void addDonor() {
    if (donorCount == capacity) {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        donors = (Donor*)realloc(donors, capacity * sizeof(Donor));
        if (!donors) { printf("Memory allocation failed!\n"); exit(1); }
    }
    Donor d;
    printf("\nEnter ID: "); scanf("%d", &d.id);
    printf("Enter Name: "); scanf(" %[^\n]", d.name);
    printf("Enter Age: "); scanf("%d", &d.age);
    printf("Enter Blood Group (A+, B-, AB+, O+ etc): "); scanf("%s", d.bloodGroup);
    toUpper(d.bloodGroup);
    printf("Enter Phone: "); scanf("%s", d.phone);
    donors[donorCount++] = d;
    for(int i=0; i<GROUPS; i++) {
        if(strcmp(stock[i].group, d.bloodGroup) == 0) stock[i].units++;
    }
    printf("Donor Added Successfully!\n");
}

void displayDonors() {
    if(donorCount == 0) { printf("\nNo donors found.\n"); return; }
    printf("\n%-5s %-20s %-5s %-8s %-15s\n", "ID", "Name", "Age", "Group", "Phone");
    printf("------------------------------------------------------------\n");
    for(Donor* ptr = donors; ptr < donors + donorCount; ptr++) {
        printf("%-5d %-20s %-5d %-8s %-15s\n", ptr->id, ptr->name, ptr->age, ptr->bloodGroup, ptr->phone);
    }
}

void searchByGroup() {
    char bg[5];
    printf("\nEnter Blood Group to Search: "); scanf("%s", bg);
    toUpper(bg);
    int found = 0;
    for(int i=0; i<donorCount; i++) {
        if(strcmp(donors[i].bloodGroup, bg) == 0) {
            printf("Found -> ID:%d Name:%s Age:%d Phone:%s\n", donors[i].id, donors[i].name, donors[i].age, donors[i].phone);
            found = 1;
        }
    }
    if(!found) printf("No donor found for %s\n", bg);
}

void checkCompatibility() {
    char recipient[5];
    printf("\nEnter Recipient Blood Group: "); scanf("%s", recipient);
    toUpper(recipient);
    printf("Compatible donors for %s:\n", recipient);
    int found = 0;
    for(int i=0; i<donorCount; i++) {
        if(isCompatible(donors[i].bloodGroup, recipient)) {
            printf("-> %s (%s)\n", donors[i].name, donors[i].bloodGroup);
            found = 1;
        }
    }
    if(!found) printf("No compatible donor available.\n");
}

void showStock() {
    printf("\n--- Blood Stock ---\n");
    for(int i=0; i<GROUPS; i++) {
        printf("%s : %d units\n", stock[i].group, stock[i].units);
    }
}

int main() {
    int choice;
    while(1) {
        printf("\n===== BLOOD BANK MANAGEMENT =====\n");
        printf("1. Add Donor\n2. Display All Donors\n3. Search by Blood Group\n4. Check Compatibility\n5. Show Stock\n6. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addDonor(); break;
            case 2: displayDonors(); break;
            case 3: searchByGroup(); break;
            case 4: checkCompatibility(); break;
            case 5: showStock(); break;
            case 6: free(donors); exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
    return 0;
}

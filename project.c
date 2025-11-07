#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Voter {
    int voterID;
    char name[50];
    int age;
    char gender[10];
    char votedCandidate[50];
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();

int main() {
    int choice;
    while (1) {
        printf("\n========== ONLINE VOTING SYSTEM ==========\n");
        printf("1. Add Voter Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp;
    struct Voter v;
    char ch;
    fp = fopen("voting.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        printf("\nEnter Voter ID: ");
        scanf("%d", &v.voterID);
        printf("Enter Voter Name (no spaces): ");
        scanf("%s", v.name);
        printf("Enter Age: ");
        scanf("%d", &v.age);
        printf("Enter Gender (Male/Female/Other): ");
        scanf("%s", v.gender);
        printf("Enter Candidate Voted For (no spaces): ");
        scanf("%s", v.votedCandidate);
        fprintf(fp, "%d %s %d %s %s\n", v.voterID, v.name, v.age, v.gender, v.votedCandidate);
        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Record(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Voter v;
    fp = fopen("voting.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %-10s %-20s\n", "VoterID", "Name", "Age", "Gender", "Candidate");
    printf("---------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %d %s %s", &v.voterID, v.name, &v.age, v.gender, v.votedCandidate) == 5) {
        printf("%-10d %-20s %-10d %-10s %-20s\n", v.voterID, v.name, v.age, v.gender, v.votedCandidate);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Voter v;
    int id, found = 0;
    fp = fopen("voting.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Voter ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %d %s %s", &v.voterID, v.name, &v.age, v.gender, v.votedCandidate) == 5) {
        if (v.voterID != id)
            fprintf(temp, "%d %s %d %s %s\n", v.voterID, v.name, v.age, v.gender, v.votedCandidate);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("voting.txt");
    rename("temp.txt", "voting.txt");
    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Voter v;
    int id, found = 0;
    fp = fopen("voting.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    printf("Enter Voter ID to search: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %d %s %s", &v.voterID, v.name, &v.age, v.gender, v.votedCandidate) == 5) {
        if (v.voterID == id) {
            printf("\nRecord Found:\n");
            printf("Voter ID: %d\n", v.v…

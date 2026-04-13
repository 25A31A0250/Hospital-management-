#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

// Function to add patient
void addPatient() {
    struct Patient p;
    FILE *fp = fopen("patients.dat", "ab");

    printf("Enter Patient ID: ");
    scanf("%d", &p.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", p.disease);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Patient record added successfully!\n");
}

// Function to display all patients
void viewPatients() {
    struct Patient p;
    FILE *fp = fopen("patients.dat", "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Patient Records ---\n");

    while (fread(&p, sizeof(p), 1, fp)) {
        printf("\nID: %d", p.id);
        printf("\nName: %s", p.name);
        printf("\nAge: %d", p.age);
        printf("\nDisease: %s\n", p.disease);
    }

    fclose(fp);
}

// Function to search patient
void searchPatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("patients.dat", "rb");

    printf("Enter Patient ID to search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("\nRecord Found:");
            printf("\nID: %d", p.id);
            printf("\nName: %s", p.name);
            printf("\nAge: %d", p.age);
            printf("\nDisease: %s\n", p.disease);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found.\n");

    fclose(fp);
}

// Function to delete patient
void deletePatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("patients.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    printf("Enter Patient ID to delete: ");
    scanf

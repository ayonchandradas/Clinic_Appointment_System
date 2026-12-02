#include <stdio.h>
#include <string.h>
#include "../common/password.h"
#include "receptionist.h"

void receptionistLogin()
{
char email[50];
char password[50];
char line[256];
char *token;
char storedSalt[33];
char storedHash[65];
int found = 0;
int attempts = 0;
FILE *file; 

printf("\n");
printf("=====================================\n");
printf("         RECEPTIONIST LOGIN\n");
printf("=====================================\n");

printf("Enter receptionist email: ");
fgets(email, sizeof(email), stdin);
email[strcspn(email, "\n")] = '\0';

file = fopen("database/users.csv", "r");

if (file == NULL)
{
    printf("Error opening user database!\n");
    return;
}

while (fgets(line, sizeof(line), file) != NULL)
{
    token = strtok(line, ",");

    token = strtok(NULL, ",");

    if (token != NULL && strcmp(token, email) == 0)
    {
            token = strtok(NULL, ",");
                if (token == NULL || strlen(token) != 32)
                    break;

                    strcpy(storedSalt, token);

                        token = strtok(NULL, ",");
                if (token == NULL || strlen(token) != 64)
                    break;

            token[strcspn(token, "\r\n")] = '\0';
                    strcpy(storedHash, token);

        token = strtok(NULL, ",");
        if (token != NULL)
        {
            token[strcspn(token, "\r\n")] = '\0';

            if (strcmp(token, "receptionist") == 0)
            {
                found = 1;
            }
        }

        break;
    }
}

fclose(file);

if (found == 0)
{
    printf("Receptionist account not found!\n");
    return;
}

while (attempts < 3)
{
    printf("Enter receptionist password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (verifyPassword(password, storedHash, storedSalt))
    {
        printf("Receptionist login successful!\n");
        receptionistDashboard();
        return;
    }
    else
    {
        attempts++;
        printf("Incorrect password! Attempts left: %d\n", 3 - attempts);
    }
}

if (attempts == 3)
{
    printf("Too many failed attempts! Login blocked.\n");
}

}

void receptionistDashboard()
{
int choice;

do
{
    printf("\n");
printf("=====================================\n");
printf("       RECEPTIONIST DASHBOARD\n");
printf("=====================================\n");

printf("1. View Appointments\n");
printf("2. View Patient Information\n");
printf("3. Update Appointment Status\n");
printf("4. Logout\n");

printf("-------------------------------------\n");
printf("Enter your choice: ");

    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
        case 1:
            viewAppointments();
            break;

        case 2:
            viewPatientInformation();
            break;

        case 3:
            updateAppointmentStatus();
            break;

        case 4:
            printf("Logging out...\n");
            break;

        default:
            printf("Invalid choice!\n");
    }

} while (choice != 4);
}

void viewAppointments()
{
    char line[256];
    char *token;
    FILE *file;

    file = fopen("database/appointments.csv", "r");

    if (file == NULL)
    {
        printf("Error opening appointment database!\n");
        return;
    }

    printf("\n");
    printf("=====================================\n");
    printf("          ALL APPOINTMENTS\n");
    printf("=====================================\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");
        if (token == NULL) continue;

        printf("\n");
        printf("-------------------------------------\n");
        printf("Patient Email     : %s\n", token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        printf("Patient Name      : %s\n", token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        printf("Doctor Email      : %s\n", token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        printf("Appointment Date  : %s\n", token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        printf("Appointment Time  : %s\n", token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        printf("Reason            : %s\n", token);

        token = strtok(NULL, ",");
        if (token != NULL)
        {
            token[strcspn(token, "\r\n")] = '\0';
            printf("Status            : %s\n", token);
        }

        printf("-------------------------------------\n");
    }

    fclose(file);
}

void viewPatientInformation()
{
    char patientName[50];
    char patientEmail[50];
    char line[256];
    char *token;
    FILE *file;
    int found = 0;

    file = fopen("database/users.csv", "r");

    if (file == NULL)
    {
        printf("Error opening user database!\n");
        return;
    }

    printf("\n");
    printf("=====================================\n");
    printf("         PATIENT INFORMATION\n");
    printf("=====================================\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");
        if (token == NULL) continue;
        strcpy(patientName, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(patientEmail, token);

        strtok(NULL, ",");
        strtok(NULL, ",");

        token = strtok(NULL, ",");
        if (token == NULL) continue;

        token[strcspn(token, "\r\n")] = '\0';

        if (strcmp(token, "patient") == 0)
        {
            printf("\n");
            printf("-------------------------------------\n");
            printf("Patient Name  : %s\n", patientName);
            printf("Patient Email : %s\n", patientEmail);
            printf("-------------------------------------\n");

            found = 1;
        }
    }

    fclose(file);

    if (!found)
    {
        printf("No patient information found!\n");
    }
}

void updateAppointmentStatus()
{
    char line[256];
    char email[50];
    char date[20];
    char time[20];
    char newStatus[20];

    char storedEmail[50];
    char patientName[50];
    char storedDoctorEmail[50];
    char reason[100];
    char currentStatus[20];
    char storedDate[20];
    char storedTime[20];

    char *token;

    FILE *file;
    FILE *tempFile;

    int found = 0;

    printf("\n");
    printf("=====================================\n");
    printf("      UPDATE APPOINTMENT STATUS\n");
    printf("=====================================\n");

    printf("Patient Email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    printf("Appointment Date (DD-MM-YYYY): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';

    printf("Appointment Time (HH:MM): ");
    fgets(time, sizeof(time), stdin);
    time[strcspn(time, "\n")] = '\0';

    printf("New Status (Approved/Rejected): ");
    fgets(newStatus, sizeof(newStatus), stdin);
    newStatus[strcspn(newStatus, "\n")] = '\0';

    file = fopen("database/appointments.csv", "r");

    if (file == NULL)
    {
        printf("Error opening appointment database!\n");
        return;
    }

    tempFile = fopen("database/temp.csv", "w");

    if (tempFile == NULL)
    {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");

        if (token == NULL)
            continue;

        strcpy(storedEmail, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(patientName, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(storedDoctorEmail, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(storedDate, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(storedTime, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(reason, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;

        token[strcspn(token, "\r\n")] = '\0';
        strcpy(currentStatus, token);

        if (strcmp(storedEmail, email) == 0 &&
            strcmp(storedDate, date) == 0 &&
            strcmp(storedTime, time) == 0)
        {
            fprintf(tempFile, "%s,%s,%s,%s,%s,%s,%s\n",
                    storedEmail, patientName, storedDoctorEmail,
                    storedDate, storedTime, reason, newStatus);

            found = 1;
        }
        else
        {
            fprintf(tempFile, "%s,%s,%s,%s,%s,%s,%s\n",
                    storedEmail, patientName, storedDoctorEmail,
                    storedDate, storedTime, reason, currentStatus);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (found)
    {
        if (rename("database/temp.csv", "database/appointments.csv") == 0)
        {
            printf("\n");
            printf("-------------------------------------\n");
            printf("  Appointment Status Updated!\n");
            printf("-------------------------------------\n");
        }
        else
        {
            printf("Error updating appointment file!\n");
        }
    }
    else
    {
        remove("database/temp.csv");

        printf("\n");
        printf("-------------------------------------\n");
        printf("       Appointment Not Found!\n");
        printf("-------------------------------------\n");
    }
}
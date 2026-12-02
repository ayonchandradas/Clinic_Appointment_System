#include <stdio.h>
#include <string.h>
#include "doctor.h"
#include "../common/password.h"

void doctorLogin()
{
    char email[50];
    char password[50];
    char line[256];
    char storedSalt[33];
    char storedHash[65];
    char *token;
    int found = 0;
    int attempts = 0;
    FILE *file;

    printf("\n");
printf("=====================================\n");
printf("            DOCTOR LOGIN\n");
printf("=====================================\n");

    printf("Enter doctor email: ");
fgets(email, sizeof(email), stdin);
email[strcspn(email, "\n")] = '\0';

file = fopen("database/users.csv", "r");

if (file == NULL)
{
    printf("Unable to open users file!\n");
    return;
}

while (fgets(line, sizeof(line), file) != NULL)
{
    token = strtok(line, ",");

    token = strtok(NULL, ",");

    if (token != NULL && strcmp(token, email) == 0)
    {
        token = strtok(NULL, ",");
        if (token == NULL) break;
        strcpy(storedSalt, token);

        token = strtok(NULL, ",");
        if (token == NULL) break;

        token[strcspn(token, "\r\n")] = '\0';
        strcpy(storedHash, token);

        token = strtok(NULL, ",");
        if (token == NULL) break;

        token[strcspn(token, "\r\n")] = '\0';

        if (strcmp(token, "doctor") == 0)
        {
            found = 1;
        }

        break;
    }
}

fclose(file);

if (!found)
{
    printf("Doctor account not found!\n");
    return;
}

while (attempts < 3)
{
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (verifyPassword(password, storedHash, storedSalt))
    {
        printf("Doctor Login Successful!\n");
        doctorDashboard(email);
        return;
    }

    attempts++;
    printf("Incorrect password! Attempts left: %d\n", 3 - attempts);
}

printf("Too many failed attempts!\n");


}

void doctorDashboard(const char *doctorEmail)
{
    int choice;

    do
    {
        printf("\n");
printf("=====================================\n");
printf("           DOCTOR DASHBOARD\n");
printf("=====================================\n");

printf("1. View Appointments\n");
printf("2. Update Appointment Status\n");
printf("3. Logout\n");

printf("-------------------------------------\n");
printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                viewAssignedAppointments(doctorEmail);
                break;

            case 2:
                doctorUpdateAppointmentStatus(doctorEmail);
                break;

            case 3:
                printf("Doctor Logged Out!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);
}

void viewAssignedAppointments(const char *doctorEmail)
{
    char line[256];
    char *token;
    char patientEmail[50];
    char patientName[50];
    FILE *file;
    int found = 0;

    file = fopen("database/appointments.csv", "r");

    if (file == NULL)
    {
        printf("Unable to open appointments file!\n");
        return;
    }

    printf("\n");
    printf("=====================================\n");
    printf("       ASSIGNED APPOINTMENTS\n");
    printf("=====================================\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");
        if (token == NULL) continue;

        strcpy(patientEmail, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;

        strcpy(patientName, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;

        token[strcspn(token, "\r\n")] = '\0';

        if (strcmp(token, doctorEmail) != 0)
            continue;

        found = 1;

        printf("\n");
        printf("-------------------------------------\n");
        printf("Patient Email     : %s\n", patientEmail);
        printf("Patient Name      : %s\n", patientName);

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

    if (!found)
    {
        printf("\nNo Appointments Assigned to You!\n");
    }

    fclose(file);
}

void doctorUpdateAppointmentStatus(const char *doctorEmail)
{
    char email[50];
    char date[20];
    char time[20];
    char newStatus[20];
    char line[256];
    char *token;

    char patientName[50];
    char storedDate[20];
    char storedEmail[50];
    char storedDoctorEmail[50];
    char storedTime[20];
    char reason[100];
    char status[20];

    FILE *file;
    FILE *tempFile;
    int found = 0;

    printf("\n");
    printf("=====================================\n");
    printf("    UPDATE APPOINTMENT STATUS\n");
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

    printf("New Status (Completed/Cancelled): ");
    fgets(newStatus, sizeof(newStatus), stdin);
    newStatus[strcspn(newStatus, "\n")] = '\0';

    file = fopen("database/appointments.csv", "r");

    if (file == NULL)
    {
        printf("Unable to open appointments file!\n");
        return;
    }

    tempFile = fopen("database/temp.csv", "w");

    if (tempFile == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");
        if (token == NULL) continue;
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
        strcpy(status, token);

        if (strcmp(storedEmail, email) == 0 &&
            strcmp(storedDoctorEmail, doctorEmail) == 0 &&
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
                    storedDate, storedTime, reason, status);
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
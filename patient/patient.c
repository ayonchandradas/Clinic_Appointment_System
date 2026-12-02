#include <stdio.h>
#include <string.h>
#include "patient.h"
#include "password.h"
#include <time.h>


void registration(){
    char name[50];
    char email[50];
    char storedEmail[50];
    char password[50];
    char confirmPassword[50];
    int duplicate;
    char salt[33];
    char hash[65];
    int hashResult;
    FILE *file;
    
    printf("\n");
printf("=====================================\n");
printf("          PATIENT REGISTRATION\n");
printf("=====================================\n");

    printf("Enter your name:");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

do{
    duplicate = 0;


    printf("Enter your email:");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

        while (strchr(email, '@') == NULL || strchr(email, '.') == NULL)
{
    printf("Invalid email format.\n");
    printf("Please enter a valid email address: ");
    fgets(email, sizeof(email), stdin);
     email[strcspn(email, "\n")] = '\0';
}



char line[256];
char *token;

file = fopen("database/users.csv", "r");

if (file != NULL)
{
    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");  
token = strtok(NULL, ",");

if (token != NULL)
{
    token[strcspn(token, "\r\n")] = '\0';

    if (strcmp(token, email) == 0)
    {
        duplicate = 1;
        break;
    }
        }
    }

    fclose(file);
}

if (duplicate == 1)
{
    printf("\n");
    printf("-------------------------------------\n");
    printf("       Email Already Registered!\n");
    printf("-------------------------------------\n");
}

} while(duplicate == 1);

printf("Enter your password: ");
fgets(password, sizeof(password), stdin);
password[strcspn(password, "\n")] = '\0';

while (strlen(password) < 8)
{
    printf("Password must be at least 8 characters long.\n");
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
}

printf("Confirm your password: ");
fgets(confirmPassword, sizeof(confirmPassword), stdin);
confirmPassword[strcspn(confirmPassword, "\n")] = '\0';

if (strcmp(password, confirmPassword) != 0)
{
    printf("\n");
    printf("-------------------------------------\n");
    printf("       Passwords Do Not Match!\n");
    printf("-------------------------------------\n");
    return;
}

hashResult = hashPassword(password, hash, salt);

if (hashResult == 0)
{
    printf("Password hashing failed!\n");
    return;
}

file = fopen("database/users.csv", "a");

if (file == NULL)
{
    printf("Error opening file!\n");
    return;
}

fprintf(file, "%s,%s,%s,%s,patient\n", name, email, salt, hash);

fclose(file);

printf("\n");
printf("-------------------------------------\n");
printf("       REGISTRATION DETAILS\n");
printf("-------------------------------------\n");
printf("Name  : %s\n", name);
printf("Email : %s\n", email);
printf("-------------------------------------\n");
printf("     Registration Successful!\n");
printf("-------------------------------------\n");


}

void login()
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
printf("            PATIENT LOGIN\n");
printf("=====================================\n");

    printf("Enter your email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    file = fopen("database/users.csv", "r");

    if (file == NULL)
    {
        printf("Error opening user database!\n");
        return;
    }

    // Step 1: Search user in CSV
    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");

        token = strtok(NULL, ",");

        if (token != NULL && strcmp(token, email) == 0)
        {

            token = strtok(NULL, ",");

            if (token == NULL)
                break;

            strcpy(storedSalt, token);

            token = strtok(NULL, ",");

            if (token == NULL)
                break;

            token[strcspn(token, "\r\n")] = '\0';
            strcpy(storedHash, token);

            token = strtok(NULL, ",");
            if (token == NULL)
                break;
            token[strcspn(token, "\r\n")] = '\0';
            if (strcmp(token, "patient") == 0)
            {
                found = 1;
            }

            break;
        }
    }

    // Step 2: Close file
    fclose(file);

    // Step 3: Check user
    if (found == 0)
    {
        printf("\n");
        printf("-------------------------------------\n");
        printf("       User Not Found!\n");
        printf("-------------------------------------\n");
        return;
    }

    

    while (attempts < 3)
{
printf("Enter your password: ");
fgets(password, sizeof(password), stdin);
password[strcspn(password, "\n")] = '\0';

if (verifyPassword(password, storedHash, storedSalt))
{
    
    printf("\n");
printf("-------------------------------------\n");
printf("       Patient Login Successful!\n");
printf("-------------------------------------\n");

patientdashboard(email);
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

void patientdashboard(const char *email)
{
int choice;

do
{
    printf("\n");
printf("=====================================\n");
printf("          PATIENT DASHBOARD\n");
printf("=====================================\n");

printf("1. Book Appointment\n");
printf("2. Appointment History\n");
printf("3. Logout\n");

printf("-------------------------------------\n");
printf("Enter your choice: ");

    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
        case 1:
            bookAppointment(email);
            break;

        case 2:
            appointmentHistory(email);
            break;

        case 3:
            printf("Logging out...\n");
            break;

        default:
            printf("Invalid choice!\n");
    }

} while (choice != 3);
}

void bookAppointment(const char *email)
{
char patientName[50];
char appointmentDate[20];
char appointmentTime[20];
char reason[100];
FILE *file;
char doctorName[50];
char doctorEmail[50];

char doctorNames[50][50];
char doctorEmails[50][50];
char doctorSpecialists[50][50];

char line[256];
char *token;

int doctorCount = 0;
int choice;

FILE *doctorFile;

printf("\n--- Book Appointment ---\n");

doctorFile = fopen("database/users.csv", "r");

if (doctorFile == NULL)
{
    printf("Error opening user database!\n");
    return;
}

while (fgets(line, sizeof(line), doctorFile) != NULL)
{
    token = strtok(line, ",");

    if (token == NULL)
        continue;

    strcpy(doctorNames[doctorCount], token);

    token = strtok(NULL, ",");

    if (token == NULL)
        continue;

    strcpy(doctorEmails[doctorCount], token);

    strtok(NULL, ",");  // Skip salt
    strtok(NULL, ",");  // Skip hash

    token = strtok(NULL, ",");

    
    if (token != NULL)
{
    token[strcspn(token, "\r\n")] = '\0';

    if (strcmp(token, "doctor") == 0)
    {
        token = strtok(NULL, ",");

        if (token != NULL)
        {
            token[strcspn(token, "\r\n")] = '\0';
            strcpy(doctorSpecialists[doctorCount], token);
        }
        else
        {
            strcpy(doctorSpecialists[doctorCount], "Not Specified");
        }

        doctorCount++;

        if (doctorCount >= 50)
            break;
    }
}

}

fclose(doctorFile);

if (doctorCount == 0)
{
    printf("No Doctor Available!\n");
    return;
}

printf("\nAvailable Doctors:\n");

for (int i = 0; i < doctorCount; i++)
{
    printf("%d. %s - %s\n",
            i + 1,
           doctorNames[i],
           doctorSpecialists[i]);
}

printf("\nSelect Doctor: ");
scanf("%d", &choice);
getchar();

if (choice < 1 || choice > doctorCount)
{
    printf("Invalid Doctor Selection!\n");
    return;
}

strcpy(doctorName, doctorNames[choice - 1]);
strcpy(doctorEmail, doctorEmails[choice - 1]);

printf("\nSelected Doctor: %s\n", doctorName);

printf("Enter patient name: ");
fgets(patientName, sizeof(patientName), stdin);
patientName[strcspn(patientName, "\n")] = '\0';

printf("Enter appointment date (DD-MM-YYYY): ");
fgets(appointmentDate, sizeof(appointmentDate), stdin);
appointmentDate[strcspn(appointmentDate, "\n")] = '\0';

printf("Enter appointment time (e.g. 10:30 AM): ");
fgets(appointmentTime, sizeof(appointmentTime), stdin);
appointmentTime[strcspn(appointmentTime, "\n")] = '\0';

printf("Enter reason for appointment: ");
fgets(reason, sizeof(reason), stdin);
reason[strcspn(reason, "\n")] = '\0';

file = fopen("database/appointments.csv", "a");

if (file == NULL)
{
    printf("Error opening appointment database!\n");
    return;
}
fprintf(file, "%s,%s,%s,%s,%s,%s,Pending\n",
        email,
        patientName,
        doctorEmail,
        appointmentDate,
        appointmentTime,
        reason);

fclose(file);

printf("\n");
printf("-------------------------------------\n");
printf("     Appointment Booked Successfully!\n");
printf("-------------------------------------\n");
}

void appointmentHistory(const char *email)
{
    char line[256];
    char *token;
    FILE *file;
    int found = 0;

    printf("\n");
    printf("=====================================\n");
    printf("          APPOINTMENT HISTORY\n");
    printf("=====================================\n");

    file = fopen("database/appointments.csv", "r");

    if (file == NULL)
    {
        printf("Error opening appointment database!\n");
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");

        if (token != NULL && strcmp(token, email) == 0)
        {
            found = 1;

            printf("\n");
            printf("-------------------------------------\n");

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
    }

    fclose(file);

    if (!found)
    {
        printf("No appointment history found for this user.\n");
    }
}
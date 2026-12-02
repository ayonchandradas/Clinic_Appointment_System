#include <stdio.h>
#include <string.h>
#include "admin.h"
#include "../common/password.h"



void adminSetup()
{
char activationKey[50];
char enteredKey[50];
char name[50];
char email[50];
char password[50];
char confirmPassword[50];
char salt[33];
char hash[65];
FILE *file;

char line[256];
char *token;
int adminExists = 0;

file = fopen("database/users.csv", "r");

if (file != NULL)
{
    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");

        for (int i = 0; i < 4; i++)
        {
            token = strtok(NULL, ",");
        }

        if (token != NULL)
        {
            token[strcspn(token, "\r\n")] = '\0';

            if (strcmp(token, "admin") == 0)
            {
                adminExists = 1;
                break;
            }
        }
    }

    fclose(file);
}

if (adminExists)
{
    printf("\n");
    printf("-------------------------------------\n");
    printf("   Admin Account Already Exists!\n");
    printf("-------------------------------------\n");
    return;
}

file = fopen("database/admin_key.txt", "r");

if (file == NULL)
{
    printf("Admin activation key not found!\n");
    return;
}

fgets(activationKey, sizeof(activationKey), file);
activationKey[strcspn(activationKey, "\r\n")] = '\0';

fclose(file);

printf("Enter Admin Activation Key: ");
fgets(enteredKey, sizeof(enteredKey), stdin);
enteredKey[strcspn(enteredKey, "\n")] = '\0';

if (strcmp(enteredKey, activationKey) != 0)
{
    printf("Invalid Activation Key!\n");
    return;
}

printf("Enter Admin Name: ");
fgets(name, sizeof(name), stdin);
name[strcspn(name, "\n")] = '\0';

printf("Enter Admin Email: ");
fgets(email, sizeof(email), stdin);
email[strcspn(email, "\n")] = '\0';

printf("Enter Admin Password: ");
fgets(password, sizeof(password), stdin);
password[strcspn(password, "\n")] = '\0';

printf("Confirm Admin Password: ");
fgets(confirmPassword, sizeof(confirmPassword), stdin);
confirmPassword[strcspn(confirmPassword, "\n")] = '\0';

if (strlen(password) < 8)
{
    printf("Password must be at least 8 characters!\n");
    return;
}

if (strcmp(password, confirmPassword) != 0)
{
    printf("Passwords do not match!\n");
    return;
}

if (!hashPassword(password, hash, salt))
{
    printf("Password hashing failed!\n");
    return;
}

file = fopen("database/users.csv", "a");

if (file == NULL)
{
    printf("Error opening user database!\n");
    return;
}

fprintf(file, "%s,%s,%s,%s,admin\n",
        name, email, salt, hash);

fclose(file);

printf("Initial Admin Account Created Successfully!\n");


}

void adminLogin()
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
printf("             ADMIN LOGIN\n");
printf("=====================================\n");

printf("Admin Email: ");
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
    token = strtok(line, ","); // Name

token = strtok(NULL, ","); // Email

if (token == NULL)
    continue;

if (strcmp(token, email) == 0)
{
    token = strtok(NULL, ","); // Salt
    if (token == NULL) continue;
    strcpy(storedSalt, token);

    token = strtok(NULL, ","); // Hash
    if (token == NULL) continue;
    strcpy(storedHash, token);
    storedHash[strcspn(storedHash, "\r\n")] = '\0';

    token = strtok(NULL, ","); // Role
    if (token == NULL) continue;

    token[strcspn(token, "\r\n")] = '\0';

    if (strcmp(token, "admin") == 0)
    {
        found = 1;
        break;
    }
}
}

fclose(file);

if (!found)
{
    printf("\n");
    printf("-------------------------------------\n");
    printf("       Admin Account Not Found!\n");
    printf("-------------------------------------\n");
    return;
}

while (attempts < 3)
{
    printf("Enter Admin Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (verifyPassword(password, storedHash, storedSalt))
    {
        printf("\n");
printf("-------------------------------------\n");
printf("       Admin Login Successful!\n");
printf("-------------------------------------\n");
        adminDashboard();
        return;
    }

    attempts++;
    printf("Incorrect Password! Attempts left: %d\n", 3 - attempts);
}

printf("\n");
printf("-------------------------------------\n");
printf("       Too Many Failed Attempts!\n");
printf("-------------------------------------\n");

}

void adminDashboard()
{
    int choice;

    do
    {
  printf("\n");
printf("=====================================\n");
printf("            ADMIN DASHBOARD\n");
printf("=====================================\n");

printf("1. Create Receptionist Account\n");
printf("2. Create Doctor Account\n");
printf("3. Logout\n");

printf("-------------------------------------\n");
printf("Enter your choice: ");

        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                createStaffAccount("receptionist");
                break;

            case 2:
                createStaffAccount("doctor");
                break;

            case 3:
                printf("Admin Logged Out!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);
}

void createStaffAccount(const char *role)
{
char name[50];
char email[50];
char password[50];
char confirmPassword[50];
char salt[33];
char hash[65];
FILE *file;
char specialist[50];

printf("\n");
printf("=====================================\n");
printf("          CREATE %s ACCOUNT\n", role);
printf("=====================================\n");

printf("Enter %s Name: ", role);
fgets(name, sizeof(name), stdin);
name[strcspn(name, "\n")] = '\0';

printf("Enter %s Email: ", role);
fgets(email, sizeof(email), stdin);
email[strcspn(email, "\n")] = '\0';

if (strcmp(role, "doctor") == 0)
{
    printf("Enter Medical Specialist: ");
    fgets(specialist, sizeof(specialist), stdin);
    specialist[strcspn(specialist, "\n")] = '\0';
}

printf("Enter Password: ");
fgets(password, sizeof(password), stdin);
password[strcspn(password, "\n")] = '\0';

printf("Confirm Password: ");
fgets(confirmPassword, sizeof(confirmPassword), stdin);
confirmPassword[strcspn(confirmPassword, "\n")] = '\0';

if (strlen(password) < 8)
{
    printf("Password must be at least 8 characters!\n");
    return;
}

if (strcmp(password, confirmPassword) != 0)
{
    printf("Passwords do not match!\n");
    return;
}

if (!hashPassword(password, hash, salt))
{
    printf("Password hashing failed!\n");
    return;
}

char line[256];
char *token;
int emailExists = 0;
FILE *readFile;

readFile = fopen("database/users.csv", "r");

if (readFile != NULL)
{
    while (fgets(line, sizeof(line), readFile) != NULL)
    {
        token = strtok(line, ",");

        token = strtok(NULL, ",");

        if (token != NULL && strcmp(token, email) == 0)
        {
            emailExists = 1;
            break;
        }
    }

    fclose(readFile);
}

if (emailExists)
{
    printf("This email is already registered!\n");
    return;
}

file = fopen("database/users.csv", "a");

if (file == NULL)
{
    printf("Error opening user database!\n");
    return;
}

if (strcmp(role, "doctor") == 0)
{
    fprintf(file, "%s,%s,%s,%s,%s,%s\n",
            name, email, salt, hash, role, specialist);
}
else
{
    fprintf(file, "%s,%s,%s,%s,%s\n",
            name, email, salt, hash, role);
}

fclose(file);

printf("\n");
printf("-------------------------------------\n");
printf("    %s Account Created Successfully!\n", role);
printf("-------------------------------------\n");
}

int isAdminRegistered()
{
    char line[256];
    char *token;
    FILE *file;

    file = fopen("database/users.csv", "r");

    if (file == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        token = strtok(line, ",");

        for (int i = 0; i < 4 && token != NULL; i++)
        {
            token = strtok(NULL, ",");
        }

        if (token != NULL)
        {
            token[strcspn(token, "\r\n")] = '\0';

            if (strcmp(token, "admin") == 0)
            {
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}


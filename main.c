#include<stdio.h>
#include "patient/patient.h"
#include "receptionist/receptionist.h"
#include "admin/admin.h"
#include "doctor/doctor.h"


int main(){

    int choice;


    do
{
    
          printf("\n");
printf("=====================================\n");
printf("      CLINIC APPOINTMENT SYSTEM\n");
printf("=====================================\n");

printf("\n");
printf("------------- MAIN MENU -------------\n");
printf("1. Patient Registration\n");
printf("2. Patient Login\n");
printf("3. Doctor Login\n");
printf("4. Receptionist Login\n");
printf("5. Admin Login\n");
printf("6. Exit\n");

printf("-------------------------------------\n");
printf("Enter your choice: ");
    scanf("%d", &choice);

    getchar();

    switch (choice)
    {
    case 1:
        registration();
        break;
    case 2:
        login();
        break;
    case 3:
     doctorLogin();
        break;
    
    case 4:
        receptionistLogin();
        break;
    case 5:
    if (isAdminRegistered())
    {
        adminLogin();
    }
    else
    {
        adminSetup();

        if (isAdminRegistered())
        {
            adminLogin();
        }
    }
    break;
    case 6:
      printf("\n");
printf("=====================================\n");
printf("  Thank You for Using Our System!\n");
printf("=====================================\n");
        break;
    default:
        printf("Invalid choice!\n");
        break;
    }

} while (choice != 6);
    
    return 0;
}
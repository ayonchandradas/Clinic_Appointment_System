#ifndef ADMIN_H
#define ADMIN_H

void adminSetup();
void adminLogin();
void adminDashboard();
void createStaffAccount(const char *role);
int isAdminRegistered();

#endif
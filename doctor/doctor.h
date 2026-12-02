#ifndef DOCTOR_H
#define DOCTOR_H

void doctorLogin();
void doctorDashboard(const char *doctorEmail);
void viewAssignedAppointments(const char *doctorEmail);
void doctorUpdateAppointmentStatus(const char *doctorEmail);

#endif
#ifndef PASSWORD_H
#define PASSWORD_H

int hashPassword(const char *password, char *hash, char *salt);
int verifyPassword(const char *password, const char *storedHash, const char *storedSalt);
#endif
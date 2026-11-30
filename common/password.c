#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include "password.h"


int hashPassword(const char *password, char *hash, char *salt)
{
    unsigned char saltBytes[16];
    unsigned char hashBytes[32];

    if (RAND_bytes(saltBytes, sizeof(saltBytes)) != 1)
{
    return 0;
}


    for (int i = 0; i < 16; i++)
    {
        sprintf(&salt[i * 2], "%02x", saltBytes[i]);
    }
    salt[32] = '\0';

 if (PKCS5_PBKDF2_HMAC(
        password,
        strlen(password),
        saltBytes,
        sizeof(saltBytes),
        600000,
        EVP_sha256(),
        sizeof(hashBytes),
        hashBytes) != 1)
{
    return 0;
}

   
    for (int i = 0; i < 32; i++)
    {
        sprintf(&hash[i * 2], "%02x", hashBytes[i]);
    }
    hash[64] = '\0';

    return 1;
}

int verifyPassword(const char *password, const char *storedHash, const char *storedSalt)
{
unsigned char saltBytes[16];
unsigned char hashBytes[32];
char computedHash[65];

for (int i = 0; i < 16; i++)
{
    sscanf(&storedSalt[i * 2], "%02hhx", &saltBytes[i]);

}

if (PKCS5_PBKDF2_HMAC(
        password,
        strlen(password),
        saltBytes,
        sizeof(saltBytes),
        600000,
        EVP_sha256(),
        sizeof(hashBytes),
        hashBytes) != 1)
{
    return 0;
}

for (int i = 0; i < 32; i++)
{
    sprintf(&computedHash[i * 2], "%02x", hashBytes[i]);
}
computedHash[64] = '\0';

if (strcmp(computedHash, storedHash) == 0)
{
    return 1;
}
else
{
    return 0;
}

}

#ifndef SECURITY_H
#define SECURITY_H

#include "../../adt/boolean.h"
#include "../../adt/mesin_kata/mesinkata.h"

/* Konfigurasi Global Security */
extern boolean isHashingActive;
extern boolean isEncryptionActive;

/* Key Enkripsi Sederhana */
#define ENCRYPTION_KEY "GRODDIT"

/* Inisialisasi Security State */
void InitSecurity();

/* Mengaktifkan Hashing */
void ActivateHashing();

/* Mengaktifkan/Menonaktifkan Enkripsi */
void SetEncryption(boolean active);

/* Algoritma Hashing- Mengembalikan string Hex */
void HashPassword(const char *input, char *output);

/* Algoritma Enkripsi Karakter */
char EncryptChar(char c, int index);

/* Algoritma Dekripsi Karakter */
char DecryptChar(char c, int index);

#endif
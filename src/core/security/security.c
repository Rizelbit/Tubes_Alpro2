#include "security.h"
#include <stdio.h>

boolean isHashingActive = false;
boolean isEncryptionActive = false;

void InitSecurity() {
    isHashingActive = false;
    isEncryptionActive = false;
}

void ActivateHashing() {
    isHashingActive = true;
}

void SetEncryption(boolean active) {
    isEncryptionActive = active;
}

void HashPassword(const char *input, char *output) {
    unsigned long hash = 5381;
    int c;

    while ((c = *input++)) {
        hash = ((hash << 5) + hash) + c;
    }

    sprintf(output, "%lx", hash);
}

static char ShiftChar(char c, int key, boolean encrypt) {
    if (c < 32 || c > 126) return c;

    int base = 32;
    int range = 95;
    int offset = c - base;
    int shift = key;

    if (!encrypt) shift = - shift;

    int newOffset = (offset + shift) % range;
    if (newOffset < 0) newOffset += range;

    return (char)(base + newOffset);
}

char EncryptChar(char c, int index) {
    int keyLen = StrLen(ENCRYPTION_KEY);
    int shift = ENCRYPTION_KEY[index % keyLen];
    return ShiftChar(c, shift, true);
}

char DecryptChar(char c, int index) {
    int keyLen = StrLen(ENCRYPTION_KEY);
    int shift = ENCRYPTION_KEY[index % keyLen];
    return ShiftChar(c, shift, false);
}
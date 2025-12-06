#include "adt/waktu/waktu.h"
#include "core/user_handler/user_handler.h"
#include "../security/security.h"

static boolean isLoggedIn = false;
static int loggedInUserIndex = -1;

static void CopyWordToCString(char *dest, int max_len) {
    int i = 0;

    while (i < currentWord.Length && i < (max_len - 1)) {
        dest[i] = currentWord.TabWord[i];
        i++;
    }
    dest[i] = '\0';
}

static int FindUserIndexByUsername(ListUser *LU, char *username) {
    int n = ListUserLength(*LU);
    int i;
    for (i = 0; i < n; i++) {
        User u = ListUserGet(*LU, i);
        if (isStrEqual(u.username, username)) {
            return i;
        }
    }
    return -1;
}


boolean IsUserLoggedIn(void) {
    return isLoggedIn;
}

int GetLoggedInUserIndex(void) {
    return loggedInUserIndex;
}

void RegisterUser(ListUser *LU) {
    if (isLoggedIn) {
        printf("Wah, kamu sudah login. Logout dulu sebelum mendaftar akun baru.\n");
        return;
    }

    printf("Masukkan username: ");
    STARTWORD();
    char username_input[MAX_USERNAME_LEN];
    CopyWordToCString(username_input, MAX_USERNAME_LEN);

    if (FindUserIndexByUsername(LU, username_input) != -1) {
        printf("Username sudah digunakan. Silakan pilih username lain.\n");
        return;
    }

    printf("Masukkan password: ");
    STARTWORD();

    if (currentWord.Length < 8 || currentWord.Length > 20) {
        printf("Panjang password harus antara 8 hingga 20 karakter.\n");
        return;
    }

    char password_input[MAX_PASSWORD_STORED];
    CopyWordToCString(password_input, MAX_PASSWORD_STORED);

    char finalPassword[MAX_PASSWORD_STORED];
    
    if (isHashingActive) {
        HashPassword(password_input, finalPassword);
        printf("(Mode Aman: Password Anda telah di-hash)\n");
    } else {
        StrCpy(finalPassword, password_input, MAX_PASSWORD_STORED);
    }

    char user_id[MAX_USER_ID];
    int next_id = ListUserLength(*LU) + 1;
    sprintf(user_id, "USER%03d", next_id);

    Waktu created_at = Now();
    User new_user = CreateUser(user_id, username_input, finalPassword, 0, created_at);

    ListUserPushBack(LU, new_user);

    printf("Halo %s, akunmu berhasil didaftarkan!\n", username_input);
}


void Login(ListUser *LU) {
    if (isLoggedIn) {
        printf("Kamu sudah login sebelumnya. Silakan logout terlebih dahulu.\n");
        return;
    }

    printf("Masukkan username: ");
    STARTWORD();
    char username_input[MAX_USERNAME_LEN];
    CopyWordToCString(username_input, MAX_USERNAME_LEN);

    printf("Masukkan password: ");
    STARTWORD();
    char password_input[MAX_PASSWORD_STORED];
    CopyWordToCString(password_input, MAX_PASSWORD_STORED);

    int idx = FindUserIndexByUsername(LU, username_input);
    if (idx == -1) {
        printf("Username tidak ditemukan. Silakan daftar terlebih dahulu.\n");
        return;
    }

    User u = ListUserGet(*LU, idx);
    char checkPassword[MAX_PASSWORD_STORED];

    if (isHashingActive) {
        HashPassword(password_input, checkPassword);
    } else {
        StrCpy(checkPassword, password_input, MAX_PASSWORD_STORED);
    }

    if (!isStrEqual(u.password, checkPassword)) {
        printf("Password salah. Coba lagi.\n");
        return;
    }

    isLoggedIn = true;
    loggedInUserIndex = idx;

    printf("Selamat datang, %s!\n", u.username);
}


void Logout(void) {
    if (!isLoggedIn) {
        printf("Kamu belum login.\n");
        return;
    }

    isLoggedIn = false;
    loggedInUserIndex = -1;

    printf("Kamu berhasil logout.\n");
}

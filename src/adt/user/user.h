#ifndef USER_H
#define USER_H
#include <stdio.h>
#include "../waktu/waktu.h"
#include "../mesin_kata/mesinkata.h"

#define MAX_USER_ID 8
#define MAX_USERNAME_LEN 256
#define MAX_PASSWORD_STORED 256

typedef struct
{
    char user_id[MAX_USER_ID];
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_STORED];
    int karma;
    Waktu created_at;
    int post_count;
    int comment_count;
    int follower_count;
    int following_count;
} User;

User CreateUser(const char* user_id, const char* username, const char* password, int karma, Waktu created_at);

#endif

#include "user.h"

User CreateUser(const char* user_id, const char* username, const char* password, int karma, Waktu created_at) {
    User u;
    StrCpy(u.user_id, user_id, MAX_USER_ID);
    StrCpy(u.username, username, MAX_USERNAME_LEN);
    StrCpy(u.password, password, MAX_PASSWORD_STORED);
    u.karma = karma;
    u.created_at = created_at;
    u.post_count = 0;
    u.comment_count = 0;
    u.follower_count = 0;
    u.following_count = 0;
    return u;
}
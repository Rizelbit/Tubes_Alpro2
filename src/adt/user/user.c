#include "adt/user/user.h"

User createUser(const char* user_id, const char* username, const char* password, int karma, Waktu created_at) {
    User u;
    snprintf(u.user_id, MAX_USER_ID, "%s", user_id);
    snprintf(u.username, MAX_USERNAME_LEN, "%s", username);
    snprintf(u.password, MAX_PASSWORD_STORED, "%s", password);
    u.karma = karma;
    u.created_at = created_at;
    u.post_count = 0;
    u.comment_count = 0;
    u.follower_count = 0;
    u.following_count = 0;
    return u;
}
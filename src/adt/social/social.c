#include "adt/social/social.h"

Social CreateSocial(const char *follower_id, const char *following_id) {
    Social s;
    StrCpy(s.follower_id, follower_id, MAX_USER_ID);
    StrCpy(s.following_id, following_id, MAX_USER_ID);
    return s;
}
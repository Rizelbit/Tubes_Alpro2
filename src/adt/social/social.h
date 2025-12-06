#ifndef SOCIAL_H
#define SOCIAL_H
#include "adt/user/user.h"
#include "../mesin_kata/mesinkata.h"
#include <stdio.h>

typedef struct {
    char follower_id[MAX_USER_ID];
    char following_id[MAX_USER_ID];
} Social;

Social CreateSocial(const char *follower_id, const char *following_id);

#endif
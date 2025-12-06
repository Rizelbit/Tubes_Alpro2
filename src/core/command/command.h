/* File: perintah.h */

#ifndef COMMAND_H
#define COMMAND_H

#include "core/load.h"
#include "main.h"
#include "../comment_handler/comment_handler.h"

typedef enum {
    REGISTER,
    LOGIN,
    LOGOUT,
    QUIT,
    PROFILE,
    POST,
    VIEW_POST,
    DELETE_POST,
    CREATE_SUBGRODDIT,
    VIEW_SUBGRODDIT,
    COMMENT,
    DELETE_COMMENT,
    UPVOTE_POST,
    DOWNVOTE_POST,
    UNDOVOTE_POST,
    UPVOTE_COMMENT,
    DOWNVOTE_COMMENT,
    UNDOVOTE_COMMENT,
    FOLLOW,
    UNFOLLOW,
    FOLLOWERS,
    FOLLOWING,
    SAVE,
    LOAD,
    INVALID
} command_state;

command_state FindState(Word perintah);

void InputCommand(ListPost *LP, ListKomentar *LK, ListManager *PM, ListUser *LU);

#endif
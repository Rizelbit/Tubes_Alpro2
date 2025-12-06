#ifndef SOCIAL_HANDLER_H
#define SOCIAL_HANDLER_H

#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/graph/graph_social.h"
#include "../../adt/mesin_kata/mesinkata.h"
#include "../user_handler/user_handler.h"

/* FOLLOW <username> */
void HandleFollowCommand(ListUser *users, SocialGraph *G);

/* UNFOLLOW <username> */
void HandleUnfollowCommand(ListUser *users, SocialGraph *G);

/* FOLLOWERS <username> */
void HandleFollowersCommand(ListUser *users, SocialGraph *G);

/* FOLLOWING <username> */
void HandleFollowingCommand(ListUser *users, SocialGraph *G);

#endif
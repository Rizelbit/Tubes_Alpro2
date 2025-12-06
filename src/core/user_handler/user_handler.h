#ifndef USERS_HANDLER_H
#define USERS_HANDLER_H

#include <stdio.h>
#include "adt/user/user.h"
#include "adt/mesin_kata/mesinkata.h"
#include "adt/mesin_karakter/mesinkarakter.h"
#include "adt/list_berkait/linked_list_user.h"
#include "adt/boolean.h"
#include <time.h>

void RegisterUser(ListUser *LU);

void Login(ListUser *LU);

void Logout(void);

boolean IsUserLoggedIn(void);
int GetLoggedInUserIndex(void);

#endif

#ifndef LINKED_LIST_USER_H
#define LINKED_LIST_USER_H

#include "../boolean.h"
#include "../user/user.h"
#include <stdlib.h>

/* *************** STRUCT NODE *************** */
typedef User ElTypeUser;
typedef struct NodeUser {
    ElTypeUser info;
    struct NodeUser *next;
    struct NodeUser *prev;
} NodeUser;

/* *************** STRUCT LIST *************** */
typedef struct ListUser {
    int length;
    NodeUser *front;
    NodeUser *back;
} ListUser;

/* *************** CONSTRUCTOR / DESTRUCTOR *************** */
ListUser ListUserCreate();
void ListUserFree(ListUser *list);

/* *************** MEMORY ALLOCATION *************** */
NodeUser *NewNodeUser(ElTypeUser info);

/* *************** PREDIKAT *************** */
boolean ListUserIsEmpty(ListUser list);

/* *************** GETTER / SETTER *************** */
ElTypeUser ListUserFront(ListUser list);
ElTypeUser ListUserBack(ListUser list);
int ListUserLength(ListUser list);
ElTypeUser ListUserGet(ListUser list, int index);
void ListUserSet(ListUser list, int index, ElTypeUser value);

/* *************** OPERASI DASAR LIST *************** */
void ListUserPushFront(ListUser *list, ElTypeUser value);
void ListUserPopFront(ListUser *list);
void ListUserPushBack(ListUser *list, ElTypeUser value);
void ListUserPopBack(ListUser *list);
void ListUserInsert(ListUser *list, int index, ElTypeUser value);
void ListUserRemove(ListUser *list, int index);

/* *************** OPERASI TAMBAHAN *************** */
/* Mengembalikan indeks elemen dengan USER ID tertentu, -1 jika tidak ada */
int ListUserFind(ListUser list, char* user_id_val);
User* ListUserGetPointer(ListUser *list, char* user_id_val);
NodeUser* ListUserFindNodeByUsername(ListUser list, char* username);

void ListUserPrint(ListUser list);
ListUser ListUserConcat(ListUser l1, ListUser l2);

#endif
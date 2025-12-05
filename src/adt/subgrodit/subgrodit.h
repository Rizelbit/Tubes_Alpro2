#ifndef SUBGRODIT_H
#define SUBGRODIT_H
#include <stdio.h>
#include "../mesin_kata/mesinkata.h"
#include "../list_berkait/linked_list_post.h"
#include "../list_berkait/linked_list_subgroddit.h"
#include "../user/user.h"

#define MAX_SUBGRODDIT_ID 5
#define MAX_SUBGRODDIT_NAME_LEN 256

typedef struct{
    char subgroddit_id[MAX_SUBGRODDIT_ID];
    char name[MAX_SUBGRODDIT_NAME_LEN];
    ListPost posts;
} Subgroddit;

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name, ListPost posts);

void CreateSubgrodditCommand(const char* name);

void ViewSubgrodditCommand(const char* name, const char* mode, const char* order);

Subgroddit* SearchSubgrodditName(const char* name, ListSubgroddit list);

ListPost SortListPost(ListPost posts, const char* mode, const char* order);

boolean IsSubgrodditExist(const char* name, ListSubgroddit list);


#endif
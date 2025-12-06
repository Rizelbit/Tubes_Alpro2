#ifndef SUBGRODIT_H
#define SUBGRODIT_H
#include <stdio.h>
#include "../mesin_kata/mesinkata.h"
#include "../list_berkait/linked_list_post.h"

#define MAX_SUBGRODDIT_ID 5
#define MAX_SUBGRODDIT_NAME_LEN 256

typedef struct{
    char subgroddit_id[MAX_SUBGRODDIT_ID];
    char name[MAX_SUBGRODDIT_NAME_LEN];
    ListPost posts;
} Subgroddit;

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name);

#endif
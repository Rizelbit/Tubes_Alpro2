#ifndef LINKED_LIST_SUBGRODDIT_H
#define LINKED_LIST_SUBGRODDIT_H

#include "../boolean.h"
#include "../subgrodit/subgrodit.h"
#include <stdlib.h>

/* Definisi Elemen dan Node */
typedef Subgroddit ElTypeSubgroddit;
typedef struct nodeSubgroddit* AddressSubgroddit;
typedef struct nodeSubgroddit {
    ElTypeSubgroddit info;
    AddressSubgroddit next;
} NodeSubgroddit;

typedef AddressSubgroddit ListSubgroddit;

/* Selektor */
#define INFO_SUB(p) (p)->info
#define NEXT_SUB(p) (p)->next
#define FIRST_SUB(l) (l)

/* Konstanta */
#define IDX_UNDEF (-1)

/* PROTOTYPE */

AddressSubgroddit newNodeSubgroddit(ElTypeSubgroddit val);
void CreateListSubgroddit(ListSubgroddit *l);
boolean isEmptySubgroddit(ListSubgroddit l);

AddressSubgroddit findSubgroddit(ListSubgroddit l, char* name_val);

void insertLastSubgroddit(ListSubgroddit *l, ElTypeSubgroddit val);
int lengthSubgroddit(ListSubgroddit l);

#endif
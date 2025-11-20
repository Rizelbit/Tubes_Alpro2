#ifndef LINKED_LIST_TREE_H
#define LINKED_LIST_TREE_H

#include "..\boolean.h"
#include "tree.h"
#include <stdlib.h> 
typedef TreeNode ElTypeChild;
typedef struct nodeChild* AddressChild;
typedef struct nodeChild {
    ElType info;
    AddressChild next;
} NodeChild;

#define INFO(p) (p)->info
#define NEXT(p) (p)->next

AddressChild newNodeChild(ElType val);

typedef AddressChild ListChild;

#define IDX_UNDEF (-1)
#define FIRST(l) (l)

void CreateListChild(ListChild *l);

boolean isEmptyChild(ListChild l);

ElType getElmtChild(ListChild l, int idx);

void setElmtChild(ListChild *l, int idx, ElType val);

int indexOfChild(ListChild l, ElType val);

void insertFirstChild(ListChild *l, ElType val);

void insertLastChild(ListChild *l, ElType val);

void insertAtChild(ListChild *l, ElType val, int idx);

void deleteFirstChild(ListChild *l);

void deleteLastChild(ListChild *l);

void deleteAtChild(ListChild *l, int idx);

void displayListChild(ListChild l);

int lengthChild(ListChild l);

ListChild concatChild(ListChild l1, ListChild l2) ;

#endif
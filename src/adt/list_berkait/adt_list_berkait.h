#ifndef adt_list_berkait_H
#define adt_list_berkait_H

#include "..\boolean.h"
#include <stdlib.h>
typedef int ElType;
typedef struct node* Address;
typedef struct node {
    ElType info;
    Address next;
} Node;

#define INFO(p) (p)->info
#define NEXT(p) (p)->next

Address newNode(ElType val);

typedef Address List;

#define IDX_UNDEF (-1)
#define FIRST(l) (l)

void CreateList(List *l);

boolean isEmpty(List l);

ElType getElmt(List l, int idx);

void setElmt(List *l, int idx, ElType val);

int indexOf(List l, ElType val);

void insertFirst(List *l, ElType val);

void insertLast(List *l, ElType val);

void insertAt(List *l, ElType val, int idx);

void deleteFirst(List *l, ElType *val);

void deleteLast(List *l, ElType *val);

void deleteAt(List *l, int idx, ElType *val);

void displayList(List l);

int length(List l);

List concat(List l1, List l2) ;

#endif
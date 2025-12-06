#ifndef LINKED_LIST_SUBGRODDIT_H
#define LINKED_LIST_SUBGRODDIT_H

#include "../boolean.h"
#include "../subgrodit/subgrodit.h"
#include <stdlib.h>

/* *************** STRUCT NODE *************** */
typedef Subgroddit ElTypeSubgroddit;
typedef struct NodeSubgroddit {
    ElTypeSubgroddit info;
    struct NodeSubgroddit *next;
    struct NodeSubgroddit *prev;
} NodeSubgroddit;

/* *************** STRUCT LIST *************** */
typedef struct ListSubgroddit {
    int length;
    NodeSubgroddit *front;
    NodeSubgroddit *back;
} ListSubgroddit;

/* *************** CONSTRUCTOR / DESTRUCTOR *************** */
ListSubgroddit ListSubgrodditCreate();
void ListSubgrodditFree(ListSubgroddit *list);

/* *************** MEMORY ALLOCATION *************** */
NodeSubgroddit *NewNodeSubgroddit(ElTypeSubgroddit info);

/* *************** PREDIKAT *************** */
boolean ListSubgrodditIsEmpty(ListSubgroddit list);

/* *************** GETTER / SETTER *************** */
ElTypeSubgroddit ListSubgrodditFront(ListSubgroddit list);
ElTypeSubgroddit ListSubgrodditBack(ListSubgroddit list);
int ListSubgrodditLength(ListSubgroddit list);
ElTypeSubgroddit ListSubgrodditGet(ListSubgroddit list, int index);
void ListSubgrodditSet(ListSubgroddit list, int index, ElTypeSubgroddit value);

/* *************** OPERASI DASAR LIST *************** */
void ListSubgrodditPushFront(ListSubgroddit *list, ElTypeSubgroddit value);
void ListSubgrodditPopFront(ListSubgroddit *list);
void ListSubgrodditPushBack(ListSubgroddit *list, ElTypeSubgroddit value);
void ListSubgrodditPopBack(ListSubgroddit *list);
void ListSubgrodditInsert(ListSubgroddit *list, int index, ElTypeSubgroddit value);
void ListSubgrodditRemove(ListSubgroddit *list, int index);

/* *************** OPERASI TAMBAHAN *************** */
/* Mengembalikan indeks elemen dengan NAMA Subgroddit tertentu, -1 jika tidak ada */
int ListSubgrodditFind(ListSubgroddit list, char* name_val);

/* Helper Tambahan: Mengembalikan pointer ke struct di dalam list agar bisa dimodifikasi (Post dimasukkan) */
NodeSubgroddit* ListSubgrodditFindNode(ListSubgroddit list, char* name_val);

void ListSubgrodditPrint(ListSubgroddit list);
ListSubgroddit ListSubgrodditConcat(ListSubgroddit l1, ListSubgroddit l2);

#endif
#ifndef LINKED_LIST_POST_H
#define LINKED_LIST_POST_H

#include "../boolean.h"
#include "../post/post.h"
#include <stdlib.h>

/* *************** STRUCT NODE *************** */
typedef Post ElTypePost;
typedef struct NodePost {
    ElTypePost info;
    struct NodePost *next;
    struct NodePost *prev;
} NodePost;

/* *************** STRUCT LIST *************** */
typedef struct ListPost {
    int length;
    NodePost *front;
    NodePost *back;
} ListPost;

/* *************** CONSTRUCTOR / DESTRUCTOR *************** */
ListPost ListPostCreate();
void ListPostFree(ListPost *list);

/* *************** MEMORY ALLOCATION *************** */
NodePost *NewNodePost(ElTypePost info);

/* *************** PREDIKAT *************** */
boolean ListPostIsEmpty(ListPost list);

/* *************** GETTER / SETTER *************** */
ElTypePost ListPostFront(ListPost list);
ElTypePost ListPostBack(ListPost list);
int ListPostLength(ListPost list);

/* Mengembalikan elemen indeks ke-i. Return Post kosong/sembarang jika index invalid */
ElTypePost ListPostGet(ListPost list, int index);

/* Mengubah nilai indeks ke-i jika valid */
void ListPostSet(ListPost list, int index, ElTypePost value);

/* *************** OPERASI DASAR LIST *************** */
void ListPostPushFront(ListPost *list, ElTypePost value);
void ListPostPopFront(ListPost *list);
void ListPostPushBack(ListPost *list, ElTypePost value);
void ListPostPopBack(ListPost *list);
void ListPostInsert(ListPost *list, int index, ElTypePost value);
void ListPostRemove(ListPost *list, int index);

/* *************** OPERASI TAMBAHAN *************** */
/* Mengembalikan indeks elemen dengan POST ID tertentu, -1 jika tidak ada */
int ListPostFind(ListPost list, char* post_id_val);

void ListPostPrint(ListPost list);

ListPost ListPostConcat(ListPost l1, ListPost l2);

#endif
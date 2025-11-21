#ifndef LINKED_LIST_POST_H
#define LINKED_LIST_POST_H

#include "../boolean.h"
#include "../post/post.h"
#include <stdlib.h>

/* Definisi Elemen dan Node */
typedef Post ElTypePost;
typedef struct nodePost* AddressPost;
typedef struct nodePost {
    ElTypePost info;
    AddressPost next;
} NodePost;

typedef AddressPost ListPost;

/* Selektor */
#define INFO_POST(p) (p)->info
#define NEXT_POST(p) (p)->next
#define FIRST_POST(l) (l)

/* Konstanta */
#define IDX_UNDEF (-1)

/* PROTOTYPE */

AddressPost newNodePost(ElTypePost val);

void CreateListPost(ListPost *l);

boolean isEmptyPost(ListPost l);

ElTypePost getElmtPost(ListPost l, int idx);

void setElmtPost(ListPost *l, int idx, ElTypePost val);

/* Mencari index berdasarkan POST ID */
int indexOfPost(ListPost l, char* post_id_val);

void insertFirstPost(ListPost *l, ElTypePost val);

void insertLastPost(ListPost *l, ElTypePost val);

void insertAtPost(ListPost *l, ElTypePost val, int idx);

void deleteFirstPost(ListPost *l, ElTypePost *val);

void deleteLastPost(ListPost *l, ElTypePost *val);

void deleteAtPost(ListPost *l, int idx, ElTypePost *val);

void displayListPost(ListPost l);

int lengthPost(ListPost l);

ListPost concatPost(ListPost l1, ListPost l2);

#endif
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "../boolean.h"
#include <stdlib.h>

/* *************** STRUCT NODE *************** */

typedef struct Node {
    int info;
    struct Node *next;
    struct Node *prev;
} Node;


/* *************** STRUCT LINKED LIST *************** */

typedef struct LinkedList {
    int length;
    Node *front;
    Node *back;
} LinkedList;


/* *************** CONSTRUCTOR / DESTRUCTOR *************** */

/**
 * Mengembalikan list kosong.
 */
LinkedList LinkedListCreate();

/**
 * Menghapus semua node dan mengosongkan list.
 */
void LinkedListFree(LinkedList *list);


/* *************** MEMORY ALLOCATION *************** */

/**
 * Mengalokasikan node baru berisi info.
 * next = NULL, prev = NULL.
 * Return NULL jika gagal alokasi.
 */
Node *NewNode(int info);


/* *************** PREDIKAT *************** */

/**
 * Mengecek apakah list kosong.
 */
boolean LinkedListIsEmpty(LinkedList list);


/* *************** GETTER / SETTER *************** */

int LinkedListFront(LinkedList list);
int LinkedListBack(LinkedList list);
int LinkedListLength(LinkedList list);

/**
 * Mengembalikan elemen indeks ke-i.
 * Return 0 jika index tidak valid.
 */
int LinkedListGet(LinkedList list, int index);

/**
 * Mengembalikan pointer ke elemen indeks ke-i.
 * Return NULL jika index tidak valid.
 */
int *LinkedListGetPtr(LinkedList list, int index);

/**
 * Mengubah nilai indeks ke-i jika valid.
 */
void LinkedListSet(LinkedList list, int index, int value);


/* *************** OPERASI DASAR LIST *************** */

/**
 * Menambah elemen di depan list.
 */
void LinkedListPushFront(LinkedList *list, int value);

/**
 * Menghapus elemen depan list.
 */
void LinkedListPopFront(LinkedList *list);

/**
 * Menambah elemen di belakang list.
 */
void LinkedListPushBack(LinkedList *list, int value);

/**
 * Menghapus elemen belakang list.
 */
void LinkedListPopBack(LinkedList *list);

/**
 * Insert elemen pada index tertentu.
 */
void LinkedListInsert(LinkedList *list, int index, int value);

/**
 * Remove elemen pada index tertentu.
 */
void LinkedListRemove(LinkedList *list, int index);


/* *************** OPERASI TAMBAHAN *************** */

/**
 * Mengembalikan indeks pertama dari value, atau -1 jika tidak ada.
 */
int LinkedListFindFirst(LinkedList list, int value);

/**
 * Mengembalikan indeks terakhir dari value, atau -1 jika tidak ada.
 */
int LinkedListFindLast(LinkedList list, int value);

/**
 * Print semua elemen list.
 */
void LinkedListPrint(LinkedList list);

#endif

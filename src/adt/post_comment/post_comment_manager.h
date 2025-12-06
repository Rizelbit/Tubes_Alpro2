#ifndef POST_COMMENT_MANAGER_H
#define POST_COMMENT_MANAGER_H

#include "../boolean.h"
#include "../comment_tree/comment_tree.h"
#include "../mesin_kata/mesinkata.h"
#include <stdlib.h>

#define MANAGER_ID_LEN 16

typedef struct NodeManager {
    char post_id[MANAGER_ID_LEN];
    CommentTree tree;             
    struct NodeManager *next;
    struct NodeManager *prev;
} NodeManager;

typedef struct ListManager {
    int length;
    NodeManager *front;
    NodeManager *back;
} ListManager;

ListManager ListManagerCreate();
/* Membuat ListManager kosong */

void ListManagerFree(ListManager *list);
/* Mengosongkan list dan membersihkan semua CommentTree di dalamnya */

/* *************** MEMORY ALLOCATION *************** */
NodeManager *NewNodeManager(char *post_id, CommentTree tree);
/* Mengalokasikan NodeManager baru */

/* *************** OPERASI DASAR LIST *************** */
void ListManagerInsert(ListManager *list, char *post_id, CommentTree tree);
/* Memasukkan entri baru ke ListManager (biasanya saat Post baru di-load/dibuat) */

/* *************** OPERASI PENCARIAN *************** */
NodeManager *ListManagerFindNode(ListManager list, char *post_id_val);
/* Mengembalikan pointer NodeManager berdasarkan POST ID, NULL jika tidak ada */

CommentTree *ListManagerGetTreePointer(ListManager *list, char *post_id_val);
/* Mengembalikan pointer ke CommentTree di dalam NodeManager untuk dimodifikasi */

/* *************** OPERASI PENGHAPUSAN *************** */
void ListManagerDelete(ListManager *list, char *post_id_val);
/* Menghapus NodeManager berdasarkan POST ID dan mendealokasi CommentTree di dalamnya */

#endif
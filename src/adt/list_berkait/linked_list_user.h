#ifndef LINKED_LIST_USER_H
#define LINKED_LIST_USER_H

#include "../boolean.h"
#include "../user/user.h"
#include <stdlib.h>

/* Definisi Elemen dan Node */
typedef User ElTypeUser;
typedef struct nodeUser* AddressUser;
typedef struct nodeUser {
    ElTypeUser info;
    AddressUser next;
} NodeUser;

typedef AddressUser ListUser;

/* Selektor */
#define INFO_USER(p) (p)->info
#define NEXT_USER(p) (p)->next
#define FIRST_USER(l) (l)

/* Konstanta */
#define IDX_UNDEF (-1)

/* PROTOTYPE */

AddressUser newNodeUser(ElTypeUser val);
/* Mengembalikan alamat sebuah Node hasil alokasi */

void CreateListUser(ListUser *l);
/* I.S. sembarang */
/* F.S. Terbentuk list kosong */

boolean isEmptyUser(ListUser l);
/* Mengirim true jika list kosong */

ElTypeUser getElmtUser(ListUser l, int idx);
/* Mengirimkan elemen pada index idx */

void setElmtUser(ListUser *l, int idx, ElTypeUser val);
/* Mengubah elemen pada index idx menjadi val */

int indexOfUser(ListUser l, char* user_id_val);
/* Mencari index elemen berdasarkan USER ID. */
/* Mengembalikan IDX_UNDEF jika tidak ditemukan */

void insertFirstUser(ListUser *l, ElTypeUser val);
/* Menambahkan elemen di awal list */

void insertLastUser(ListUser *l, ElTypeUser val);
/* Menambahkan elemen di akhir list */

void insertAtUser(ListUser *l, ElTypeUser val, int idx);
/* Menambahkan elemen pada index tertentu */

void deleteFirstUser(ListUser *l, ElTypeUser *val);
/* Menghapus elemen pertama */

void deleteLastUser(ListUser *l, ElTypeUser *val);
/* Menghapus elemen terakhir */

void deleteAtUser(ListUser *l, int idx, ElTypeUser *val);
/* Menghapus elemen pada index tertentu */

void displayListUser(ListUser l);
/* Menampilkan isi list ke layar */

int lengthUser(ListUser l);
/* Mengirimkan banyaknya elemen list */

ListUser concatUser(ListUser l1, ListUser l2);
/* Menggabungkan dua list */

#endif
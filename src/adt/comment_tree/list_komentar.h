#ifndef LINKED_LIST_KOMENTAR_H
#define LINKED_LIST_KOMENTAR_H

#include "../boolean.h"
#include "../comment/comment.h"
#include <stdlib.h>

/* Definisi Node dan List */
typedef struct nodeKomentar* AddressKomentar;
typedef struct nodeKomentar {
    Comment info;
    AddressKomentar next;
} NodeKomentar;

typedef AddressKomentar ListKomentar;

/* Konstruktor */
void CreateListKomentar(ListKomentar *L);
/* I.S. Sembarang */
/* F.S. Terbentuk List Komentar kosong */

AddressKomentar AllocateKomentar(Comment val);
/* Mengirimkan address hasil alokasi sebuah elemen */
/* Jika alokasi berhasil, maka address tidak NULL, dan misalnya menghasilkan P, */
/* maka INFO(P) = val, NEXT(P) = NULL */
/* Jika alokasi gagal, mengirimkan NULL */

/* Operasi List */
void InsertLastKomentar(ListKomentar *L, Comment val);
/* I.S. L mungkin kosong */
/* F.S. Melakukan alokasi sebuah elemen dan menambahkan elemen list di akhir: */
/* Elemen terakhir yang baru bernilai val jika alokasi berhasil. Jika alokasi gagal: I.S.= F.S. */

/* Operasi Pencarian & Utilitas Fitur */
Comment GetCommentFromList(ListKomentar L, int comment_id);
/* Mencari struct Comment berdasarkan comment_id dalam List L */
/* Mengembalikan Comment kosong (id=0) jika tidak ditemukan */

int GetNewCommentID(ListKomentar L);
/* Mengembalikan ID baru yang unik (Max ID + 1) untuk auto-increment */

int LengthListKomentar(ListKomentar L);
/* Mengirimkan banyaknya elemen list; mengirimkan 0 jika list kosong */

void DeleteKomentarID(ListKomentar *L, int comment_id);
/* Menghapus node komentar berdasarkan ID dari list linear */

void SetListKomentar(ListKomentar L, int idx, Comment val);
/* I.S. L terdefinisi, idx indeks yang valid dalam list */
/* F.S. Elemen list pada indeks ke-idx diupdate nilainya menjadi val */

int GetIdxComment(ListKomentar L, int comment_id);
/* Mencari indeks elemen list yang memiliki comment_id tertentu */
/* Mengembalikan indeks elemen (mulai dari 0) jika ditemukan */
/* Mengembalikan IDX_UNDEF jika tidak ditemukan */

#endif
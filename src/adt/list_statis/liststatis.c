
/* MODUL LIST INTEGER STATIK DENGAN ELEMEN POSITIF */
/* Berisi definisi dan semua primitif pemrosesan list integer statik dengan elemen positif */
/* Penempatan elemen selalu rapat kiri */
/* Banyaknya elemen didefinisikan secara implisit, memori list statik */

#include "liststatis.h"
#include <stdio.h>

/* ********** KONSTRUKTOR ********** */
void liststatis_Create(ListStatis *l){
  int i;

  for (i=0; i<CAPACITY; i++){
    ELMT(*l, i) = MARK;
  }
}


int liststatis_Length(ListStatis l){
  int count = 0;

  while ((ELMT(l,count) != MARK) && (count < CAPACITY)) {
    count++;
  }

  return count;
}

/* *** Selektor INDEKS *** */
IdxType liststatis_getFirstIdx(ListStatis l){
  return 0;
}

IdxType liststatis_getLastIdx(ListStatis l){
  return (liststatis_Length(l) - 1);
}

/* ********** Test Indeks yang valid ********** */
boolean liststatis_isIdxValid(ListStatis l, IdxType i){
  return ((i >= 0) && (i < CAPACITY));
}

boolean liststatis_isIdxEff(ListStatis l, IdxType i){
  return ((i >= 0) && (i < liststatis_Length(l)));
}

/* ********** TEST KOSONG/PENUH ********** */
boolean liststatis_isEmpty(ListStatis l){
  return (liststatis_Length(l) == 0);
}

boolean liststatis_isFull(ListStatis l){
  return (liststatis_Length(l) == CAPACITY);
}

/* ********** BACA dan TULIS dengan INPUT/OUTPUT device ********** */
void liststatis_readList(ListStatis *l){
  int i;
  int n;

  scanf("%d", &n);
  while ((n < 0) || (n > CAPACITY)) {
    scanf("%d", &n);
  }

  liststatis_Create(l);

  for (i=0; i<n; i++){
    scanf("%d", &ELMT(*l,i));
  }
}

void liststatis_printList(ListStatis l){
  printf("[");

  if (!liststatis_isEmpty(l)){
    int i;
    for (i=0; i<(liststatis_Length(l)-1); i++){
      printf("%d,", ELMT(l, i));
    }
    printf("%d", ELMT(l, liststatis_Length(l)-1));
  }

  printf("]");
}

/* ********** OPERATOR ARITMATIKA ********** */
/* *** Aritmatika List : Penjumlahan, pengurangan, perkalian, ... *** */

ListStatis liststatis_plusMinusList(ListStatis l1, ListStatis l2, boolean plus){
  int length = liststatis_Length(l1); /* Sama untuk l1 dan l2*/
  int i;
  ListStatis l3;
  liststatis_Create(&l3);

  if (plus == true) {
    for (i=0; i<length; i++){
      ELMT(l3,i) = ELMT(l1,i) + ELMT(l2,i);
    }
  }
  else {
    for (i=0; i<length; i++){
      ELMT(l3,i) = ELMT(l1,i) - ELMT(l2,i);
    }
  }

  return l3;
}

/* ********** OPERATOR RELASIONAL ********** */
/* *** Operasi pembandingan List: *** */
boolean liststatis_isListEqual(ListStatis l1, ListStatis l2){
  if (liststatis_Length(l1) != liststatis_Length(l2)) {return false;}
  
  int i;
  for (i=0; i<liststatis_Length(l1); i++){
    if (ELMT(l1,i) != ELMT(l2,i)) {return false;}
  }

  return true;
}

/* ********** SEARCHING ********** */
/* ***  Perhatian : List boleh kosong!! *** */
int liststatis_indexOf(ListStatis l, ElType val){
  int i;
  for (i=0; i<liststatis_Length(l); i++){
    if (ELMT(l,i) == val) {
      return i;
    }
  }
  return IDX_UNDEF;
}

/* ********** NILAI EKSTREM ********** */
void liststatis_extremeValues(ListStatis l, ElType *max, ElType *min){
  int i; 

  for (i=0;i<liststatis_Length(l);i++){
    if (i==0){
      *max = ELMT(l,i);
      *min = ELMT(l,i);
    }
    else{
      if (ELMT (l,i) < *min) {
        *min = ELMT(l,i);
      }
      if (ELMT (l,i) > *max) {
        *max = ELMT(l,i);
      }
    }
  }
}

/* ********** MENAMBAH ELEMEN ********** */
void liststatis_insertFirst(ListStatis *l, ElType val){
  liststatis_insertAt(l, val, 0);
}

/* *** Menambahkan elemen pada index tertentu *** */
void liststatis_insertAt(ListStatis *l, ElType val, IdxType idx){
  int i;

  for (i=liststatis_Length(*l); i>idx ; i-- ){
    ELMT(*l,i) = ELMT(*l,i-1);
  }

  ELMT(*l,idx) = val;
}

void liststatis_insertLast(ListStatis *l, ElType val){
  ELMT(*l,liststatis_Length(*l)) = val;
}

/* ********** MENGHAPUS ELEMEN ********** */
void liststatis_deleteFirst(ListStatis *l, ElType *val){
  liststatis_deleteAt(l, val, 0);
}

void liststatis_deleteAt(ListStatis *l, ElType *val, IdxType idx){
  int i;
  *val = ELMT(*l, idx);

  for (i=idx; i<liststatis_getLastIdx(*l); i++){
    ELMT(*l, i) = ELMT(*l, i+1);
  }

  ELMT(*l, liststatis_getLastIdx(*l)) = MARK;

}

void liststatis_deleteLast(ListStatis *l, ElType *val){
  liststatis_deleteAt(l, val, liststatis_Length(*l) - 1);
}

/* ********** SORTING ********** */

void liststatis_swap(int* xp, int* yp)
{
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

boolean liststatis_compare(int x, int y, boolean asc){
  if (asc == true) {
    return (x>y);
  }
  else{
    return (x<y);
  }
}


void liststatis_sortList(ListStatis *l, boolean asc)
  {
  /* Bubble Sort */
  int i,j;
  int n = liststatis_Length(*l);
  boolean swapped;
  for (i=0; i<n; i++) {
    swapped = false;
    for (j=0; j< n-i-1 ; j++) {
      if (liststatis_compare (ELMT(*l,j) , ELMT(*l,j+1), asc)){
        liststatis_swap(&ELMT(*l,j), &ELMT(*l,j+1));
        swapped = true;
      }
    }

    if (swapped == false){
      break;
    }
  }
}



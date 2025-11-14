#include <stdio.h>  // Untuk printf
#include <stdlib.h> // Untuk malloc dan free
#include "queue.h"

/* ********* MANAJEMEN MEMORI Node Tambahan ********* */
AddressQueue newNodeQueue(ElType val) {
    AddressQueue p = (AddressQueue)malloc(sizeof(Node));
    if (p != Q_NIL) {
        p->info = val;
        p->next = Q_NIL;
    }
    return p;
}

/* *** Kreator *** */
void queue_CreateQueue(Queue *q) {
    q->addrHead = Q_NIL;
    q->addrTail = Q_NIL;
}

/* ********* Prototype ********* */
boolean queue_isEmpty(Queue q) {
    return (q.addrHead == Q_NIL);
}

boolean queue_isFull(Queue q) {
    // Untuk implementasi linked list, queue secara teori tidak pernah penuh
    // kecuali jika sistem kehabisan memori.
    // Fungsi ini konsisten dengan deklarasi, tetapi praktisnya selalu false.
    (void)q; // Untuk menghindari warning unused parameter jika tidak ada logika khusus
    return false;
}

int queue_length(Queue q) {
    int count = 0;
    AddressQueue p = q.addrHead;
    while (p != Q_NIL) {
        count++;
        p = p->next;
    }
    return count;
}

/* *** Primitif Add/Delete *** */
void queue_enqueue(Queue *q, ElType val) {
    AddressQueue newNode = newNodeQueue(val);
    if (newNode != Q_NIL) { // Alokasi berhasil
        if (queue_isEmpty(*q)) {
            q->addrHead = newNode;
            q->addrTail = newNode;
        } else {
            q->addrTail->next = newNode;
            q->addrTail = newNode;
        }
    }
    // Penanganan jika alokasi gagal (newNode == Q_NIL) bisa ditambahkan
    // misalnya dengan mengembalikan status atau mencetak error,
    // tapi dalam ADT dasar ini seringkali diserahkan ke pemanggil.
}

void queue_dequeue(Queue *q, ElType *val) {
    if (!queue_isEmpty(*q)) {
        AddressQueue p = q->addrHead;
        *val = p->info;

        q->addrHead = p->next;
        if (q->addrHead == Q_NIL) { // Queue menjadi kosong
            q->addrTail = Q_NIL;
        }
        free(p); // Dealokasi node yang di-dequeue
    }
    // Prekondisi I.S. q tidak kosong, jadi tidak ada else branch di sini.
    // Jika prekondisi bisa dilanggar, perlu ada penanganan error.
}

/* *** Display Queue *** */
void queue_displayQueue(Queue q) {
    printf("[");
    if (!queue_isEmpty(q)) {
        AddressQueue p = q.addrHead;
        while (p != Q_NIL) {
            printf("%d", p->info); // Ubah format jika ElType bukan int
            p = p->next;
            if (p != Q_NIL) {
                printf(",");
            }
        }
    }
    printf("]\n");
}
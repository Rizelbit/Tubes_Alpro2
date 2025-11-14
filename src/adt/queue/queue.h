#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h> // Untuk NULL, malloc, free
#include "../boolean.h" // Asumsi Anda memiliki file boolean.h

/* Untuk linked list, IDX_UNDEF dan CAPACITY tidak relevan secara langsung,
   tetapi kita definisikan agar konsisten dengan header asli jika ada kode
   yang mungkin masih merujuknya (meskipun sebaiknya tidak). */
#define IDX_UNDEF -1       // Ini lebih untuk penanda queue kosong di versi array
#define CAPACITY_LL_QUEUE 0  // Menandakan kapasitas dinamis (bukan nilai yang digunakan seperti array)
#define Q_NIL NULL         // Pointer NULL untuk linked list

/* Definisi elemen */
typedef int ElType; // Sama seperti versi array

/* Definisi Node dalam Linked List Queue */
typedef struct NodeQueue* AddressQueue; // 'Address' di versi array adalah indeks, di sini adalah pointer
typedef struct NodeQueue {
    ElType info;
    AddressQueue next;
} Node;

/* Definisi ADT Queue (Linked List Version) */
// Struktur Queue sekarang menyimpan pointer ke head dan tail, bukan buffer array.
typedef struct {
    AddressQueue addrHead;   // Alamat (pointer) ke elemen pertama (head)
    AddressQueue addrTail;   // Alamat (pointer) ke elemen terakhir (tail)
} Queue; // Nama tipe tetap 'Queue'

/* ********* AKSES (Selektor) ********* */
/* Jika q adalah Queue, maka akses elemen : */
/* Makro IDX_HEAD dan IDX_TAIL tidak relevan untuk linked list dalam arti indeks array.
   Namun, kita bisa mendefinisikan ulang agar merujuk ke pointer head/tail jika ada
   kode yang secara keliru mencoba menggunakannya dalam konteks linked list, atau
   kita bisa menghapusnya. Untuk saat ini, kita fokus pada akses elemen. */

// #define IDX_HEAD(q) (q).addrHead // Bisa ambigu, karena ini pointer bukan int indeks
// #define IDX_TAIL(q) (q).addrTail // Bisa ambigu

/* Untuk linked list, HEAD dan TAIL merujuk ke info dari node head/tail */
#define HEAD(q)     ((q).addrHead != Q_NIL ? (q).addrHead->info : IDX_UNDEF) // Mengembalikan info atau penanda jika kosong
#define TAIL(q)     ((q).addrTail != Q_NIL ? (q).addrTail->info : IDX_UNDEF) // Mengembalikan info atau penanda jika kosong

/* ********* MANAJEMEN MEMORI Node Tambahan (Tidak ada di versi array) ********* */
AddressQueue newNodeQueue(ElType val);
/* Mengembalikan alamat sebuah Node hasil alokasi dengan info = val,
   atau Q_NIL jika alokasi gagal. Field next dari node baru diinisialisasi Q_NIL. */

/* *** Kreator *** */
void queue_CreateQueue(Queue *q);
/* I.S. sembarang */
/* F.S. Sebuah q kosong terbentuk dengan kondisi sbb: */
/* - q.addrHead bernilai Q_NIL */
/* - q.addrTail bernilai Q_NIL */
/* Proses : Membuat sebuah q kosong (tidak ada alokasi buffer seperti array). */

/* ********* Prototype ********* */
boolean queue_isEmpty(Queue q);
/* Mengirim true jika q kosong (addrHead == Q_NIL). */

boolean queue_isFull(Queue q);
/* Mengirim true jika tabel penampung elemen q sudah penuh. */
/* Untuk linked list, secara teori tidak pernah penuh kecuali kehabisan memori.
   Fungsi ini akan selalu mengembalikan false. */

int queue_length(Queue q);
/* Mengirimkan banyaknya elemen queue. Mengirimkan 0 jika q kosong. */

/* *** Primitif Add/Delete *** */
void queue_enqueue(Queue *q, ElType val);
/* Proses: Menambahkan val pada q dengan aturan FIFO. */
/* I.S. q mungkin kosong. */
/* F.S. val menjadi elemen TAIL yang baru. addrTail diperbarui.
        Jika alokasi gagal, q tidak berubah. */

void queue_dequeue(Queue *q, ElType *val);
/* Proses: Menghapus elemen HEAD pada q dengan aturan FIFO. */
/* I.S. q tidak mungkin kosong. */
/* F.S. val = nilai elemen HEAD pd I.S., HEAD lama didealokasi. addrHead "maju".
        q mungkin kosong, jika ya, addrTail juga menjadi Q_NIL. */

/* *** Display Queue *** */
void queue_displayQueue(Queue q);
/* Proses : Menuliskan isi Queue dengan traversal dari HEAD ke TAIL.
   Format: [e1,e2,...,en] atau [] jika kosong. */
/* I.S. q boleh kosong. */
/* F.S. Seperti deskripsi di atas. */

#endif // QUEUE_H
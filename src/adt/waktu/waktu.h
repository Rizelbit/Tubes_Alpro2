#ifndef WAKTU_H
#define WAKTU_H
#include <stdio.h>

typedef struct
{
    int tahun;
    int bulan;
    int tanggal;
    int jam;
    int menit;
    int detik;
} Waktu;

Waktu CreateWaktu(int tahun, int bulan, int tanggal, int jam, int menit, int detik);

Waktu Now();

Waktu ParseWaktuFromString(char *str);

void WaktuToString(Waktu w, char *buffer);


// return -1 jika w1 < w2
// return 0 jika w1 == w2
// return 1 jika w1 > w2
int CompareWaktu(Waktu w1, Waktu w2);

int DiffWaktuInSeconds(Waktu w1, Waktu w2);

#endif
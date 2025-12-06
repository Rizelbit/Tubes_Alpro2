#include "adt/waktu/waktu.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

Waktu CreateWaktu(int tahun, int bulan, int tanggal, int jam, int menit, int detik) {
    Waktu w;
    w.tahun = tahun;
    w.bulan = bulan;
    w.tanggal = tanggal;
    w.jam = jam;
    w.menit = menit;
    w.detik = detik;
    return w;
}

Waktu Now() {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    Waktu w;
    w.tahun = local->tm_year + 1900;
    w.bulan = local->tm_mon + 1;
    w.tanggal = local->tm_mday;
    w.jam = local->tm_hour;
    w.menit = local->tm_min;
    w.detik = local->tm_sec;
    return w;
}

Waktu ParseWaktuFromString(char *str) {
    Waktu w;
    sscanf(str, "%d-%d-%d %d:%d:%d", &w.tahun, &w.bulan, &w.tanggal, &w.jam, &w.menit, &w.detik);
    return w;
}

void WaktuToString(Waktu w, char *buffer) {
    sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d", w.tahun, w.bulan, w.tanggal, w.jam, w.menit, w.detik);
}

int CompareWaktu(Waktu w1, Waktu w2) {
    if (w1.tahun != w2.tahun) return (w1.tahun < w2.tahun) ? -1 : 1;
    if (w1.bulan != w2.bulan) return (w1.bulan < w2.bulan) ? -1 : 1;
    if (w1.tanggal != w2.tanggal) return (w1.tanggal < w2.tanggal) ? -1 : 1;
    if (w1.jam != w2.jam) return (w1.jam < w2.jam) ? -1 : 1;
    if (w1.menit != w2.menit) return (w1.menit < w2.menit) ? -1 : 1;
    if (w1.detik != w2.detik) return (w1.detik < w2.detik) ? -1 : 1;
    return 0;
}

int DiffWaktuInSeconds(Waktu w1, Waktu w2) {
    struct tm t1 = {0};
    t1.tm_year = w1.tahun - 1900;
    t1.tm_mon = w1.bulan - 1;
    t1.tm_mday = w1.tanggal;
    t1.tm_hour = w1.jam;
    t1.tm_min = w1.menit;
    t1.tm_sec = w1.detik;
    t1.tm_isdst = -1;

    struct tm t2 = {0};
    t2.tm_year = w2.tahun - 1900;
    t2.tm_mon = w2.bulan - 1;
    t2.tm_mday = w2.tanggal;
    t2.tm_hour = w2.jam;
    t2.tm_min = w2.menit;
    t2.tm_sec = w2.detik;
    t2.tm_isdst = -1;

    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);

    return difftime(time1, time2);
}
#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "../boolean.h"
#include "../mesin_karakter/mesinkarakter.h"

#define NMax 50
#define BLANK ' '

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD();
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD();
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

void StrCpy(char *dest, const char *src, int max_len);
/**
 * Menyalin string 'src' ke 'dest',
 * menjamin null-termination.
 *
 * @param dest - Pointer ke buffer tujuan.
 * @param src - Pointer ke string sumber.
 * @param max_len - Ukuran total buffer 'dest'.
 * Fungsi akan menulis maksimal (max_len - 1) karakter
 * dan satu null terminator.
 */

int StrLen(const char *str);
/**
 * Menghitung panjang sebuah string (pengganti strlen).
 *
 * @param str - String yang akan dihitung.
 * @return Jumlah karakter sebelum null terminator.
 */

boolean isStrEqual(char *s1, char *s2);

/**
 * Mengecek apakah kata 'w' sama persis dengan string 's'.
 */
boolean isWordStrEqual(Word w, char *s);

/**
 * Mengecek apakah kata 'w1' sama persis dengan kata 'w2'.
 */
boolean isWordEqual(Word w1, Word w2);

void ADVWORD_CSV();
/* Membaca kata selanjutnya dari file CSV.
   Pemisah: Koma (,) atau Newline (\n).
   Menangani string yang diapit tanda kutip ("..."). */

void CopyWordCSV();

int WordToInt(Word w);
char* WordToString(Word w);

/**
 * Membaca input string panjang dari terminal (stdin) sampai bertemu MARK (;).
 * Input akan disimpan ke dalam buffer 'output'.
 * Fungsi ini otomatis melakukan START() di dalamnya untuk memulai pembacaan baris baru.
 * * @param output Buffer tujuan penyimpanan string
 * @param maxLen Kapasitas maksimum buffer
 */
void ReadLongString(char *output, int maxLen);

#endif
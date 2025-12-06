#include <stdio.h>
#include <stdlib.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks(){
    while (currentChar == BLANK || currentChar == '\n' || currentChar == '\r'){
        ADV();
    }
}
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD(){
    START();
    IgnoreBlanks();
    if (currentChar == MARK){
        EndWord = true;
    } else {
        EndWord = false;
        CopyWord();
    }
}
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD(){
    IgnoreBlanks();
    if (currentChar == MARK){
        EndWord = true;
    } else {    
        CopyWord();
        IgnoreBlanks();
    }
}
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord(){
    int i = 0;
    while ((currentChar != MARK) && (currentChar != BLANK) && (currentChar != '\n') && (currentChar != '\r')) {
        if (i < NMax) {
            currentWord.TabWord[i] = currentChar;
            i++;
        }
        ADV();
    }

    currentWord.Length = i;
}
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

void StrCpy(char *dest, const char *src, int max_len){
    int i = 0;

    if (max_len <= 0) return;

    while (src[i] != '\0' && i < (max_len - 1)){
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

int StrLen(const char *str){
    int len = 0;
    while (str[len] != '\0'){
        len++;
    }
    return len;
}

boolean isStrEqual(char *s1, char *s2){
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return false;
        }
        i++;
    }

    return (s1[i] == '\0' && s2[i] == '\0');
}

boolean isWordStrEqual(Word w, char *s) {
    int i;
    
    if (w.Length != StrLen(s)) {
        return false;
    }

    for (i = 0; i < w.Length; i++) {
        if (w.TabWord[i] != s[i]) {
            return false;
        }
    }

    return true;
}

boolean isWordEqual(Word w1, Word w2) {
    int i;

    if (w1.Length != w2.Length) {
        return false;
    }

    for (i = 0; i < w1.Length; i++) {
        if (w1.TabWord[i] != w2.TabWord[i]) {
            return false;
        }
    }

    return true;
}

void CopyWordCSV() {
    int i = 0;
    boolean inQuotes = false;

    if (currentChar == '"') {
        inQuotes = true;
        ADV_FILE();
    }

    while (!EOP) {
        if (inQuotes) {
            if (currentChar == '"') {
                inQuotes = false;
                ADV_FILE();
                break;
            }
        } else {
            if (currentChar == ',' || currentChar == '\n' || currentChar == '\r') {
                break;
            }
        }

        if (i < NMax) {
            currentWord.TabWord[i] = currentChar;
            i++;
        }
        ADV_FILE();
    }
    currentWord.Length = i;
}

void ADVWORD_CSV() {
    while ((currentChar == ',' || currentChar == '\n' || currentChar == '\r') && !EOP) {
        ADV_FILE();
    }

    if (EOP) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWordCSV();
    }
}

int WordToInt(Word w) {
    int val = 0;
    int i;

    for (i = 0; i < w.Length; i++) {
        val = val * 10 + (w.TabWord[i] - '0');
    }
    return val;
}

char* WordToString(Word w) {
    char *str = (char*) malloc ((w.Length + 1) * sizeof(char));
    int i;

    for (i = 0; i < w.Length; i++) {
        str[i] = w.TabWord[i];
    }
    str[i] = '\0';
    return str;
}

void ReadLongString(char *output, int maxLen) {
    int i = 0;

    START();
    IgnoreBlanks();

    while (currentChar != MARK && !EOP) {
        if (i < maxLen - 1) {
            output[i] = currentChar;
            i++;
        }
        ADV();
    }

    output[i] = '\0';
}
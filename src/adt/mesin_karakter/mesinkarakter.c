#include <stdio.h>
#include "adt/mesin_karakter/mesinkarakter.h"
#include "../../core/security/security.h"

char currentChar;
boolean EOP;
FILE *pita;

static boolean isDecryptMode = false;
static int charCounter = 0;

void SetMesinKarakterEncryption(boolean active) {
    isDecryptMode = active;
    charCounter = 0;
}

void START(){
    ADV();
}
/* Mesin siap dioperasikan. Pita disiapkan untuk dibaca.
   Karakter pertama yang ada pada pita posisinya adalah pada jendela.
   I.S. : sembarang
   F.S. : currentChar adalah karakter pertama pada pita
          Jika currentChar != MARK maka EOP akan padam (false)
          Jika currentChar = MARK maka EOP akan menyala (true) */

void ADV(){
    scanf("%c", &currentChar);

    EOP = (currentChar == MARK);
}
/* Pita dimajukan satu karakter.
   I.S. : Karakter pada jendela = currentChar, currentChar != MARK
   F.S. : currentChar adalah karakter berikutnya dari currentChar yang lama,
          currentChar mungkin = MARK
          Jika  currentChar = MARK maka EOP akan menyala (true) */

void START_FILE(char *filename){
    pita = fopen(filename, "r");
    charCounter = 0;
    if (pita != NULL){
        ADV_FILE();
    } else {
        EOP = true;
    }
}

void ADV_FILE(){
    char temp;
    if (fscanf(pita, "%c", &temp) == EOF) {
        EOP = true;
        fclose(pita);
    } else {
        EOP = false;

        if (isDecryptMode) {
            currentChar = DecryptChar(temp, charCounter);
        } else {
            currentChar = temp;
        }
        charCounter++;
    }
}
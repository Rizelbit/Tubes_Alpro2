#include <stdio.h>
#include "list_komentar.h"

void CreateListKomentar(ListKomentar *L) {
    *L = NULL;
}

AddressKomentar AllocateKomentar(Comment val) {
    AddressKomentar P = (AddressKomentar)malloc(sizeof(NodeKomentar));
    if (P != NULL) {
        P->info = val;
        P->next = NULL;
    }
    return P;
}

void InsertLastKomentar(ListKomentar *L, Comment val) {
    AddressKomentar P = AllocateKomentar(val);
    if (P != NULL) {
        if (*L == NULL) {
            *L = P;
        } else {
            AddressKomentar Last = *L;
            while (Last->next != NULL) {
                Last = Last->next;
            }
            Last->next = P;
        }
    }
    else {
        printf("Alokasi gagal\n");
        return;
    }
}

Comment GetCommentFromList(ListKomentar L, int comment_id) {
    AddressKomentar P = L;
    Comment dummy = {0}; 

    while (P != NULL) {
        if (P->info.comment_id == comment_id) {
            return P->info;
        }
        P = P->next;
    }
    return dummy;
}

int GetNewCommentID(ListKomentar L) {
    if (L == NULL) {
        return 1;
    }

    int maxID = 0;
    AddressKomentar P = L;
    while (P != NULL) {
        if (P->info.comment_id > maxID) {
            maxID = P->info.comment_id;
        }
        P = P->next;
    }
    return maxID + 1;
}

int LengthListKomentar(ListKomentar L) {
    int count = 0;
    AddressKomentar P = L;
    while (P != NULL) {
        count++;
        P = P->next;
    }
    return count;
}

void DeleteKomentarID(ListKomentar *L, int comment_id) {
    if (*L == NULL) return;

    AddressKomentar P = *L;
    AddressKomentar Prev = NULL;

    while (P != NULL) {
        if (P->info.comment_id == comment_id) {
            if (Prev == NULL) {
                *L = P->next;
            } else {
                Prev->next = P->next;
            }
            free(P);
            return;
        }
        Prev = P;
        P = P->next;
    }
}

void SetListKomentar(ListKomentar L, int idx, Comment val) {
    AddressKomentar P = L;
    int currentIdx = 0;

    while (P != NULL) {
        if (currentIdx == idx) {
            P->info = val;
            return;
        }
        P = P->next;
        currentIdx++;
    }
}

int GetIdxComment(ListKomentar L, int comment_id) {
    AddressKomentar P = L;
    int idx = 0;

    while (P != NULL) {
        if (P->info.comment_id == comment_id) {
            return idx;
        }
        P = P->next;
        idx++;
    }
    return -1;
}
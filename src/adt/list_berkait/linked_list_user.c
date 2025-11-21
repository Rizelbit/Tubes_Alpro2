#include <stdio.h>
#include "linked_list_user.h"
#include "../mesin_kata/mesinkata.h"

AddressUser newNodeUser(ElTypeUser val){
    AddressUser p = (AddressUser)malloc(sizeof(NodeUser));
    if (p != NULL) {
        INFO_USER(p) = val;
        NEXT_USER(p) = NULL;
    }
    return p;
}

void CreateListUser(ListUser *l){
    FIRST_USER(*l) = NULL;
}

boolean isEmptyUser(ListUser l){
    return (FIRST_USER(l) == NULL);
}

ElTypeUser getElmtUser(ListUser l, int idx){
    int i = 0;
    AddressUser p = FIRST_USER(l);
    while (p != NULL && i < idx){
        p = NEXT_USER(p);
        i++;
    }
    return INFO_USER(p);
}

void setElmtUser(ListUser *l, int idx, ElTypeUser val){
    int i = 0;
    AddressUser p = FIRST_USER(*l);
    while (p != NULL && i < idx){
        p = NEXT_USER(p);
        i++;
    }
    if (p != NULL) {
        INFO_USER(p) = val;
    }
}

/*  Mencari berdasarkan User ID */
int indexOfUser(ListUser l, char* user_id_val){
    int i = 0;
    AddressUser p = FIRST_USER(l);

    while (p != NULL){
        if (isStrEqual(INFO_USER(p).user_id, user_id_val)){ 
            return i;
        }
        p = NEXT_USER(p);
        i++;
    }
    return IDX_UNDEF;
}

void insertFirstUser(ListUser *l, ElTypeUser val){
    AddressUser p = newNodeUser(val);
    if (p != NULL){
        NEXT_USER(p) = FIRST_USER(*l);
        FIRST_USER(*l) = p;
    }
}

void insertLastUser(ListUser *l, ElTypeUser val){
    AddressUser p = newNodeUser(val);
    if (p != NULL) {
        if (isEmptyUser(*l)) {
            FIRST_USER(*l) = p;
        } else {
            AddressUser q = FIRST_USER(*l);
            while (NEXT_USER(q) != NULL){
                q = NEXT_USER(q);
            }
            NEXT_USER(q) = p;
        }
    }
}

void insertAtUser(ListUser *l, ElTypeUser val, int idx){
    if (idx == 0){
        insertFirstUser(l, val);
    } else {
        AddressUser x = FIRST_USER(*l);
        int i = 0;
        while (x != NULL && i < idx - 1){
            x = NEXT_USER(x);
            i++;
        }
        if (x != NULL){
            AddressUser p = newNodeUser(val);
            if (p != NULL){
                NEXT_USER(p) = NEXT_USER(x);
                NEXT_USER(x) = p;
            }
        }
    }
}

void deleteFirstUser(ListUser *l, ElTypeUser *val){
    AddressUser p = FIRST_USER(*l);
    *val = INFO_USER(p);
    FIRST_USER(*l) = NEXT_USER(p);
    free(p);
}

void deleteLastUser(ListUser *l, ElTypeUser *val){
    if (NEXT_USER(FIRST_USER(*l)) == NULL){
        deleteFirstUser(l, val);
    } else {
        AddressUser p = FIRST_USER(*l);
        AddressUser q = NULL;
        while (NEXT_USER(p) != NULL){
            q = p;
            p = NEXT_USER(p);
        }
        *val = INFO_USER(p);
        NEXT_USER(q) = NULL;
        free(p);
    }
}

void deleteAtUser(ListUser *l, int idx, ElTypeUser *val){
    if (idx == 0){
        deleteFirstUser(l, val);
    } else {
        AddressUser q = FIRST_USER(*l);
        int i = 0;
        while (q != NULL && i < idx - 1){
            q = NEXT_USER(q);
            i++;
        }
        AddressUser p = NEXT_USER(q);
        *val = INFO_USER(p);
        NEXT_USER(q) = NEXT_USER(p);
        free(p);
    }
}

/* Menampilkan Username */
void displayListUser(ListUser l){
    printf("[");
    AddressUser p = FIRST_USER(l);
    while (p != NULL){
        printf("%s", INFO_USER(p).username);
        if (NEXT_USER(p) != NULL){
            printf(", ");
        }
        p = NEXT_USER(p);
    }
    printf("]");
}

int lengthUser(ListUser l){
    int count = 0;
    AddressUser p = FIRST_USER(l);
    while (p != NULL){
        count++;
        p = NEXT_USER(p);
    }
    return count;
}

ListUser concatUser(ListUser l1, ListUser l2) {
    ListUser l3;
    CreateListUser(&l3);
    AddressUser p = FIRST_USER(l1);
    while (p != NULL){
        insertLastUser(&l3, INFO_USER(p));
        p = NEXT_USER(p);
    }
    p = FIRST_USER(l2);
    while (p != NULL){
        insertLastUser(&l3, INFO_USER(p));
        p = NEXT_USER(p);
    }
    return l3;
}
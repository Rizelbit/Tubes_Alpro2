#include <stdio.h>
#include "linked_list_post.h"

AddressPost newNodePost(ElTypePost val){
    AddressPost p = (AddressPost)malloc(sizeof(NodePost));
    if (p != NULL) {
        INFO_POST(p) = val;
        NEXT_POST(p) = NULL;
    }
    return p;
}

void CreateListPost(ListPost *l){
    FIRST_POST(*l) = NULL;
}

boolean isEmptyPost(ListPost l){
    return (FIRST_POST(l) == NULL);
}

ElTypePost getElmtPost(ListPost l, int idx){
    int i = 0;
    AddressPost p = FIRST_POST(l);
    while (p != NULL && i < idx){
        p = NEXT_POST(p);
        i++;
    }
    return INFO_POST(p);
}

void setElmtPost(ListPost *l, int idx, ElTypePost val){
    int i = 0;
    AddressPost p = FIRST_POST(*l);
    while (p != NULL && i < idx){
        p = NEXT_POST(p);
        i++;
    }
    if (p != NULL) {
        INFO_POST(p) = val;
    }
}

/* Mencari berdasarkan Post ID */
int indexOfPost(ListPost l, char* post_id_val){
    int i = 0;
    AddressPost p = FIRST_POST(l);
    while (p != NULL){
        if (isStrEqual(INFO_POST(p).post_id, post_id_val)){
            return i;
        }
        p = NEXT_POST(p);
        i++;
    }
    return IDX_UNDEF;
}

void insertFirstPost(ListPost *l, ElTypePost val){
    AddressPost p = newNodePost(val);
    if (p != NULL){
        NEXT_POST(p) = FIRST_POST(*l);
        FIRST_POST(*l) = p;
    }
}

void insertLastPost(ListPost *l, ElTypePost val){
    AddressPost p = newNodePost(val);
    if (p != NULL) {
        if (isEmptyPost(*l)) {
            FIRST_POST(*l) = p;
        } else {
            AddressPost q = FIRST_POST(*l);
            while (NEXT_POST(q) != NULL){
                q = NEXT_POST(q);
            }
            NEXT_POST(q) = p;
        }
    }
}

void insertAtPost(ListPost *l, ElTypePost val, int idx){
    if (idx == 0){
        insertFirstPost(l, val);
    } else {
        AddressPost x = FIRST_POST(*l);
        int i = 0;
        while (x != NULL && i < idx - 1){
            x = NEXT_POST(x);
            i++;
        }
        if (x != NULL){
            AddressPost p = newNodePost(val);
            if (p != NULL){
                NEXT_POST(p) = NEXT_POST(x);
                NEXT_POST(x) = p;
            }
        }
    }
}

void deleteFirstPost(ListPost *l, ElTypePost *val){
    AddressPost p = FIRST_POST(*l);
    *val = INFO_POST(p);
    FIRST_POST(*l) = NEXT_POST(p);
    free(p);
}

void deleteLastPost(ListPost *l, ElTypePost *val){
    if (NEXT_POST(FIRST_POST(*l)) == NULL){
        deleteFirstPost(l, val);
    } else {
        AddressPost p = FIRST_POST(*l);
        AddressPost q = NULL;
        while (NEXT_POST(p) != NULL){
            q = p;
            p = NEXT_POST(p);
        }
        *val = INFO_POST(p);
        NEXT_POST(q) = NULL;
        free(p);
    }
}

void deleteAtPost(ListPost *l, int idx, ElTypePost *val){
    if (idx == 0){
        deleteFirstPost(l, val);
    } else {
        AddressPost q = FIRST_POST(*l);
        int i = 0;
        while (q != NULL && i < idx - 1){
            q = NEXT_POST(q);
            i++;
        }
        AddressPost p = NEXT_POST(q);
        *val = INFO_POST(p);
        NEXT_POST(q) = NEXT_POST(p);
        free(p);
    }
}

/* Menampilkan ID dan Judul Post */
void displayListPost(ListPost l){
    printf("[");
    AddressPost p = FIRST_POST(l);
    while (p != NULL){
        printf("%s: %s", INFO_POST(p).post_id, INFO_POST(p).title);
        if (NEXT_POST(p) != NULL){
            printf(", ");
        }
        p = NEXT_POST(p);
    }
    printf("]");
}

int lengthPost(ListPost l){
    int count = 0;
    AddressPost p = FIRST_POST(l);
    while (p != NULL){
        count++;
        p = NEXT_POST(p);
    }
    return count;
}

ListPost concatPost(ListPost l1, ListPost l2) {
    ListPost l3;
    CreateListPost(&l3);
    AddressPost p = FIRST_POST(l1);
    while (p != NULL){
        insertLastPost(&l3, INFO_POST(p));
        p = NEXT_POST(p);
    }
    p = FIRST_POST(l2);
    while (p != NULL){
        insertLastPost(&l3, INFO_POST(p));
        p = NEXT_POST(p);
    }
    return l3;
}
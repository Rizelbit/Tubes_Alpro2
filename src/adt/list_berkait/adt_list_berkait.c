#include "stdio.h"
#include "adt_list_berkait.h"

Address newNode(ElType val){
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL) {
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
}

void CreateList(List *l){
    FIRST(*l) = NULL;
}

boolean isEmpty(List l){
    return (FIRST(l) == NULL);
}

ElType getElmt(List l, int idx){
    int i=0;
    Address p=FIRST(l);
    while (p != NULL && i<idx){
        p = NEXT(p);
        i++;
    }
    return INFO(p);
}

void setElmt(List *l, int idx, ElType val){
    int i=0;
    Address p=FIRST(*l);
    while (p != NULL && i<idx){
        p = NEXT(p);
        i++;
    }
    INFO(p)=val;
}


int indexOf(List l, ElType val){
    int i=0;
    Address p = FIRST(l);
    while (p != NULL){
        if (INFO(p) == val){
            return i;
        }
        p = NEXT(p);
        i++;
    }
    return IDX_UNDEF;
}


void insertFirst(List *l, ElType val){
    Address p = newNode(val);
    if (p != NULL){
        NEXT(p) = FIRST(*l);
        FIRST(*l) = p;
    }

}


void insertLast(List *l, ElType val){
    Address p = newNode(val);
    if (p != NULL) {
        if (isEmpty(*l)) {
            FIRST(*l) = p;
        }
        else {
            Address q = FIRST(*l);
            while (NEXT(q) != NULL){
                q = NEXT(q);
            }
            NEXT(q) = p;
        }
    }
}


void insertAt(List *l, ElType val, int idx){
    if (idx == 0){
        insertFirst(l, val);
    }
    else{
        Address x = FIRST(*l);
        int i = 0;
        while (x != NULL && i < idx - 1){
            x = NEXT(x);
            i++;
        }
        if (x != NULL){
            Address p = newNode(val);
            if (p != NULL){
                NEXT(p) = NEXT(x);
                NEXT(x) = p;
            }
        }
    }
}

void deleteFirst(List *l, ElType *val){
    Address p = FIRST(*l);
    *val = INFO(p);
    FIRST(*l) = NEXT(p);
    free(p);
}

void deleteLast(List *l, ElType *val){
    if (NEXT(FIRST(*l)) == NULL){
        deleteFirst(l, val);
    }
    else{
        Address p = FIRST(*l);
        Address q = NULL;
        while (NEXT(p) != NULL){
            q = p;
            p = NEXT(p);
        }
        *val = INFO(p);
        NEXT(q) = NULL;
        free(p);
    }
}


void deleteAt(List *l, int idx, ElType *val){
    if (idx == 0){
        deleteFirst(l, val);
    }
    else{
        Address q = FIRST(*l);
        int i = 0;
        while (q != NULL && i < idx - 1){
            q = NEXT(q);
            i++;
        }
        Address p = NEXT(q);
        *val = INFO(p);
        NEXT(q) = NEXT(p);
        free(p);
    }
}

void displayList(List l){
    printf("[");
    Address p = FIRST(l);
    while (p != NULL){
        printf("%d", INFO(p));
        if (NEXT(p) != NULL){
            printf(",");
        }
        p = NEXT(p);
    }
    printf("]");
}

int length(List l){
    int count = 0;
    Address p = FIRST(l);
    while (p != NULL){
        count++;
        p = NEXT(p);
    }
    return count;
}

List concat(List l1, List l2) {
    List l3;
    CreateList(&l3);
    Address p = FIRST(l1);
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    p = FIRST(l2);
    while (p != NULL)
    {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }
    return l3;
}
#include "stdio.h"
#include "linked_list_tree.h"

AddressChild newNodeChild(ElTypeChild val){
    AddressChild p = (AddressChild)malloc(sizeof(NodeChild));
    if (p != NULL) {
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
}

void CreateListChild(ListChild *l){
    FIRST(*l) = NULL;
}

boolean isEmptyChild(ListChild l){
    return (FIRST(l) == NULL);
}

ElTypeChild getElmtChild(ListChild l, int idx){
    int i=0;
    AddressChild p=FIRST(l);
    while (p != NULL && i<idx){
        p = NEXT(p);
        i++;
    }
    return INFO(p);
}

void setElmtChild(ListChild *l, int idx, ElType val){
    int i=0;
    AddressChild p=FIRST(*l);
    while (p != NULL && i<idx){
        p = NEXT(p);
        i++;
    }
    ROOT(INFO(p))=val;
}


int indexOfChild(ListChild l, ElType val){
    int i=0;
    AddressChild p = FIRST(l);
    while (p != NULL){
        if (ROOT(INFO(p)) == val){
            return i;
        }
        p = NEXT(p);
        i++;
    }
    return IDX_UNDEF;
}


void insertFirstChild(ListChild *l, ElTypeChild val){
    AddressChild p = newNodeChild(val);
    if (p != NULL){
        NEXT(p) = FIRST(*l);
        FIRST(*l) = p;
    }

}


void insertLastChild(ListChild *l, ElTypeChild val){
    AddressChild p = newNodeChild(val);
    if (p != NULL) {
        if (isEmptyChild(*l)) {
            FIRST(*l) = p;
        }
        else {
            AddressChild q = FIRST(*l);
            while (NEXT(q) != NULL){
                q = NEXT(q);
            }
            NEXT(q) = p;
        }
    }
}


void insertAtChild(ListChild *l, ElTypeChild val, int idx){
    if (idx == 0){
        insertFirstChild(l, val);
    }
    else{
        AddressChild x = FIRST(*l);
        int i = 0;
        while (x != NULL && i < idx - 1){
            x = NEXT(x);
            i++;
        }
        if (x != NULL){
            AddressChild p = newNodeChild(val);
            if (p != NULL){
                NEXT(p) = NEXT(x);
                NEXT(x) = p;
            }
        }
    }
}

void deleteFirstChild(ListChild *l){
    AddressChild p = FIRST(*l);
    FIRST(*l) = NEXT(p);
    free(p);
}

void deleteLastChild(ListChild *l){
    if (NEXT(FIRST(*l)) == NULL){
        deleteFirstChild(l);
    }
    else{
        AddressChild p = FIRST(*l);
        AddressChild q = NULL;
        while (NEXT(p) != NULL){
            q = p;
            p = NEXT(p);
        }
        NEXT(q) = NULL;
        free(p);
    }
}


void deleteAtChild(ListChild *l, int idx){
    if (idx == 0){
        deleteFirstChild(l);
    }
    else{
        AddressChild q = FIRST(*l);
        int i = 0;
        while (q != NULL && i < idx - 1){
            q = NEXT(q);
            i++;
        }
        AddressChild p = NEXT(q);
        NEXT(q) = NEXT(p);
        free(p);
    }
}

void displayListChild(ListChild l){
    printf("[");
    AddressChild p = FIRST(l);
    while (p != NULL){
        printf("%d", INFO(p));
        if (NEXT(p) != NULL){
            printf(",");
        }
        p = NEXT(p);
    }
    printf("]");
}

int lengthChild(ListChild l){
    int count = 0;
    AddressChild p = FIRST(l);
    while (p != NULL){
        count++;
        p = NEXT(p);
    }
    return count;
}

ListChild concatChild(ListChild l1, ListChild l2) {
    ListChild l3;
    CreateListChild(&l3);
    AddressChild p = FIRST(l1);
    while (p != NULL)
    {
        insertLastChild(&l3, INFO(p));
        p = NEXT(p);
    }
    p = FIRST(l2);
    while (p != NULL)
    {
        insertLastChild(&l3, INFO(p));
        p = NEXT(p);
    }
    return l3;
}
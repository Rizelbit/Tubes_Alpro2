#include <stdio.h>
#include "linked_list_subgroddit.h"
#include "../mesin_kata/mesinkata.h"

AddressSubgroddit newNodeSubgroddit(ElTypeSubgroddit val){
    AddressSubgroddit p = (AddressSubgroddit)malloc(sizeof(NodeSubgroddit));
    if (p != NULL) {
        INFO_SUB(p) = val;
        NEXT_SUB(p) = NULL;
    }
    return p;
}

void CreateListSubgroddit(ListSubgroddit *l){
    FIRST_SUB(*l) = NULL;
}

boolean isEmptySubgroddit(ListSubgroddit l){
    return (FIRST_SUB(l) == NULL);
}

AddressSubgroddit findSubgroddit(ListSubgroddit l, char* name_val){
    AddressSubgroddit p = FIRST_SUB(l);
    while (p != NULL){
        if (isStrEqual(INFO_SUB(p).name, name_val)){
            return p;
        }
        p = NEXT_SUB(p);
    }
    return NULL;
}

void insertLastSubgroddit(ListSubgroddit *l, ElTypeSubgroddit val){
    AddressSubgroddit p = newNodeSubgroddit(val);
    if (p != NULL) {
        if (isEmptySubgroddit(*l)) {
            FIRST_SUB(*l) = p;
        } else {
            AddressSubgroddit q = FIRST_SUB(*l);
            while (NEXT_SUB(q) != NULL){
                q = NEXT_SUB(q);
            }
            NEXT_SUB(q) = p;
        }
    }
}

int lengthSubgroddit(ListSubgroddit l){
    int count = 0;
    AddressSubgroddit p = FIRST_SUB(l);
    while (p != NULL){
        count++;
        p = NEXT_SUB(p);
    }
    return count;
}
#include "subgrodit.h"

int currentSubgrodditID = 0;

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name){
    Subgroddit s;
    StrCpy(s.subgroddit_id, subgroddit_id, MAX_SUBGRODDIT_ID);
    StrCpy(s.name, name, MAX_SUBGRODDIT_NAME_LEN);
    s.posts = ListPostCreate();
    //To do: Tambah subgroddit ke list subgroddit
    return s;
}
#include "adt/subgrodit/subgrodit.h"

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name){
    Subgroddit s;
    StrCpy(s.subgroddit_id, subgroddit_id, MAX_SUBGRODDIT_ID);
    StrCpy(s.name, name, MAX_SUBGRODDIT_NAME_LEN);
    return s;
}
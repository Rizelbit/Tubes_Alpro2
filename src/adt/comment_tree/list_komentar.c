#include "list_komentar.h"
#include <stdio.h>

Comment COMMENT_NOT_FOUND = {0}; 

Comment GetCommentData(int comment_id, ListKomentar *L) {
    for (int i = 0; i < L->count; i++) {
        if (L->data[i].comment_id == comment_id) {
            return L->data[i];
        }
    }
    
    return COMMENT_NOT_FOUND; 
}
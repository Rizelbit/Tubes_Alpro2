#ifndef LIST_KOMENTAR_H
#define LIST_KOMENTAR_H

#include "../comment/comment.h" 

#define MAX_COMMENTS 1000

typedef struct {
    Comment data[MAX_COMMENTS];
    int count;                 
} ListKomentar; 

Comment GetCommentData(int comment_id, ListKomentar *L);

#endif
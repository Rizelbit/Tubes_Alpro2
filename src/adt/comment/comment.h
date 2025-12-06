#ifndef COMMENT_H
#define COMMENT_H
#include <stdio.h>
#include "../boolean.h"
#include "../waktu/waktu.h"
#include "../mesin_kata/mesinkata.h"
#include "../post/post.h"
#include "../user/user.h"

#define POST_ID_MAX_LEN 16
#define COMMENT_AUTHOR_ID_MAX_LEN 16
#define COMMENT_CONTENT_MAX_LEN 1025

typedef struct {
    int comment_id;
    char post_id[POST_ID_MAX_LEN];
    char author_id[COMMENT_AUTHOR_ID_MAX_LEN];
    int parent_comment_id;
    char content[COMMENT_CONTENT_MAX_LEN];
    int upvotes;
    int downvotes;
} Comment;

Comment CreateComment(int comment_id, const char *post_id, const char *author_id, int parent_comment_id, const char *content);

#endif

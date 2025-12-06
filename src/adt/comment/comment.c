#include "adt/comment/comment.h"
#include "stdio.h"

void CommentCreate(
    Comment *c,
    int comment_id,
    char *post_id,
    char *author_id,
    int parent_comment_id,
    char *content,
    int upvotes,
    int downvotes,
    Waktu created_at
) {
    c->comment_id = comment_id;
    c->parent_comment_id = parent_comment_id;

    StrCpy(c->post_id, post_id, POST_ID_MAX_LEN);
    StrCpy(c->author_id, author_id, COMMENT_AUTHOR_ID_MAX_LEN);
    StrCpy(c->content, content, COMMENT_CONTENT_MAX_LEN);

    c->upvotes = upvotes;
    c->downvotes = downvotes;
    c->created_at = created_at;
}

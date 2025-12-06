#include "adt/comment/comment.h"
#include "stdio.h"

Comment CreateComment(int comment_id, const char *post_id, const char *author_id, int parent_comment_id, const char *content)
{
    Comment c;
    c.comment_id = comment_id;
    StrCpy(c.post_id, post_id, POST_ID_MAX_LEN);
    StrCpy(c.author_id, author_id, COMMENT_AUTHOR_ID_MAX_LEN);
    c.parent_comment_id = parent_comment_id;
    StrCpy(c.content, content, COMMENT_CONTENT_MAX_LEN);
    c.upvotes= 0;
    c.downvotes = 0;
    return c;
}

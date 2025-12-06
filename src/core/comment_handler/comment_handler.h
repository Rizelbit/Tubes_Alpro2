#ifndef COMMENT_HANDLER_H
#define COMMENT_HANDLER_H

#include "../../adt/list_berkait/linked_list_post.h"
#include "../../adt/comment_tree/list_komentar.h" 
#include "../../adt/post_comment/post_comment_manager.h"
#include "../../adt/comment_tree/comment_tree.h"

void CommentCommand(ListPost *LP, ListKomentar *LK, ListManager *PM);

void DeleteCommentCommand(ListPost *LP, ListKomentar *LK, ListManager *PM);

void HandleViewPostCommand(ListPost *LP, ListKomentar LK, ListManager *PM);

#endif
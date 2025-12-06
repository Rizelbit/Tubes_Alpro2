#ifndef COMMENT_HANDLER_H
#define COMMENT_HANDLER_H

#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/post_comment/post_comment_manager.h"
#include "../../adt/comment_tree/list_komentar.h" 
#include "../../adt/comment_tree/comment_tree.h"
#include "../../adt/mesin_kata/mesinkata.h"

/**
 * Menangani perintah COMMENT <POST_ID> <PARENT_ID>
 * Mencari Post di seluruh Subgroddit, lalu menambahkan komentar.
 */
void CommentCommand(ListSubgroddit *LS, ListKomentar *LK, ListManager *PM, User *currentUser);

/**
 * Menangani perintah DELETE_COMMENT <POST_ID> <COMMENT_ID>
 * Mencari Post, lalu menghapus komentar jika user adalah pemiliknya.
 */
void DeleteCommentCommand(ListSubgroddit *LS, ListKomentar *LK, ListManager *PM, ListUser *LU, User *currentUser);

#endif
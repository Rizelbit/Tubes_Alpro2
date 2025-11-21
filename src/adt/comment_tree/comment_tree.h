#ifndef COMMENT_TREE_H
#define COMMENT_TREE_H

#include "../boolean.h"
#include "../comment/comment.h" 
#include "../tree/tree.h"
#include "list_komentar.h"      
#include <stdio.h>
#include <stdlib.h>

typedef Tree CommentTree;
typedef Comment ElTypeComment;

#define ID_COMMENT_LEVEL_1 -1 

void CreateCommentTree(CommentTree *T);

CommentTree NewCommentTree(int comment_id);

void DeallocCommentTree(CommentTree *T);

CommentTree SearchComment(CommentTree T, int comment_id);

void AddTopLevelComment(CommentTree *T, ElTypeComment C);

void AddReplyToComment(CommentTree T, int parent_id, ElTypeComment C);

void DeleteComment(CommentTree *T, int comment_id);

void DisplayCommentTree(CommentTree T, ListKomentar *L);

int GetTotalComments(CommentTree T);

#endif
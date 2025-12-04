#ifndef COMMENT_TREE_H
#define COMMENT_TREE_H

#include "../boolean.h"
#include "../comment/comment.h"
#include "list_komentar.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct CommentTreeNode* CommentTree;

typedef struct CommentTreeNode {
    int comment_id;                     // id komentar
    CommentTree first_child;            // anak pertama (reply langsung)
    CommentTree next_sibling;           // saudara berikutnya
} CommentTreeNode;

#define ID_COMMENT_LEVEL_1 -1

/* Konstruktor & Destruktor */
void CreateCommentTree(CommentTree *T);
CommentTree NewCommentTree(int comment_id);
void DeallocCommentTree(CommentTree *T);

/* Pencarian */
CommentTree SearchComment(CommentTree T, int comment_id);
CommentTree FindParentNode(CommentTree T, int child_id);

void AddTopLevelComment(CommentTree *T, Comment C);
void AddReplyToComment(CommentTree T, int parent_id, Comment C);
void DeleteComment(CommentTree *T, int comment_id);

/* Mengumpulkan semua ID dalam subtree ke dalam buffer array */
void CollectSubtreeIDs(CommentTree T, int *buffer, int *count);

/* Display & Statistik */
void DisplayCommentTree(CommentTree T, ListKomentar L);

int GetTotalComments(CommentTree T);

#endif
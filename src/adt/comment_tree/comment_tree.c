#include "comment_tree.h"
#include <stdio.h>

void CreateCommentTree(CommentTree *T) {
    *T = NULL;
}

CommentTree NewCommentTree(int comment_id) {
    CommentTree node = (CommentTree) malloc(sizeof(CommentTreeNode));
    if (node != NULL) {
        node->comment_id = comment_id;
        node->first_child = NULL;
        node->next_sibling = NULL;
    }
    return node;
}

void DeallocCommentTree(CommentTree *T) {
        if (*T == NULL) return;

    DeallocCommentTree(&((*T)->first_child));
    DeallocCommentTree(&((*T)->next_sibling));

    free(*T);
    *T = NULL;
}

CommentTree SearchComment(CommentTree T, int comment_id) {
    if (T == NULL) return NULL;

    if (T->comment_id == comment_id) return T;

    CommentTree childResult = SearchComment(T->first_child, comment_id);
    if (childResult != NULL)
        return childResult;

    return SearchComment(T->next_sibling, comment_id);
}

CommentTree FindParentNode(CommentTree T, int child_id) {
    if (T == NULL) return NULL;

    CommentTree c = T->first_child;

    while (c != NULL) {
        if (c->comment_id == child_id)
            return T;

        CommentTree rec = FindParentNode(c, child_id);
        if (rec != NULL)
            return rec;

        c = c->next_sibling;
    }

    return NULL;
}

void AddTopLevelComment(CommentTree *T, Comment C) {
    if (C.parent_comment_id != ID_COMMENT_LEVEL_1)
        return;

    CommentTree newNode = NewCommentTree(C.comment_id);

    if (*T == NULL) {
        *T = newNode;
    } else {
        CommentTree p = *T;
        while (p->next_sibling != NULL) {
            p = p->next_sibling;
        }
        p->next_sibling = newNode;
    }

    printf("Komentar berhasil ditambahkan ke post %s.\n", C.post_id);
}

void AddReplyToComment(CommentTree T, int parent_id, Comment C){
    CommentTree parent = SearchComment(T, parent_id);

    if (parent == NULL) {
        printf("Komentar #%d tidak ditemukan.\n", parent_id);
        return;
    }

    if (C.parent_comment_id != parent_id)
        return;

    CommentTree newNode = NewCommentTree(C.comment_id);

    if (parent->first_child == NULL) {
        parent->first_child = newNode;
    } else {
        CommentTree p = parent->first_child;
        while (p->next_sibling != NULL) {
            p = p->next_sibling;
        }
        p->next_sibling = newNode;
    }

    printf("Balasan berhasil ditambahkan ke komentar #%d.\n", parent_id);
}

void DeleteComment(CommentTree *T, int comment_id) {
    if (*T == NULL) {
        printf("Komentar #%d tidak ditemukan!\n", comment_id);
        return;
    }

    // Kasus: node target adalah ROOT LEVEL
    if ((*T)->comment_id == comment_id) {
        CommentTree toDelete = *T;
        *T = (*T)->next_sibling;
        toDelete->next_sibling = NULL;
        DeallocCommentTree(&toDelete);
        printf("Komentar #%d beserta seluruh reply-nya dihapus.\n", comment_id);
        return;
    }
    CommentTree parent = FindParentNode(*T, comment_id);

    if (parent == NULL) {
        printf("Komentar #%d tidak ditemukan.\n", comment_id);
        return;
    }

    CommentTree *childPtr = &(parent->first_child);
    while (*childPtr != NULL && (*childPtr)->comment_id != comment_id) {
        childPtr = &((*childPtr)->next_sibling);
    }

    if (*childPtr == NULL) {
        return;
    }

    CommentTree delNode = *childPtr;
    *childPtr = delNode->next_sibling;
    delNode->next_sibling = NULL;

    DeallocCommentTree(&delNode);

    printf("Komentar #%d dan semua reply di dalamnya dihapus.\n", comment_id);
}

void PrintIndentation(int level) {
    for (int i = 0; i < level * 4; i++) {
        printf(" ");
    }
}

void DisplayCommentRecursive(CommentTree T, int level, ListKomentar L) {
    if (T == NULL) return;

    Comment c = GetCommentFromList(L, T->comment_id);

    if (c.comment_id != 0) {
        PrintIndentation(level);
        printf("[%d] (%s) %s\n", c.comment_id, c.author_id, c.content);
        PrintIndentation(level);
        printf("%d upvotes ↑  | %d downvotes ↓\n", c.upvotes, c.downvotes);
    } else {
        PrintIndentation(level);
        printf("[ID:%d] (data tidak ditemukan)\n", T->comment_id);
    }

    DisplayCommentRecursive(T->first_child, level + 1, L);
    DisplayCommentRecursive(T->next_sibling, level, L);
}

void DisplayCommentTree(CommentTree T, ListKomentar L) {
    if (T == NULL) {
        printf("Komentar: Tidak ada komentar.\n");
        return;
    }

    printf("Komentar:\n");
    DisplayCommentRecursive(T, 0, L);
}

int GetTotalComments(CommentTree T) {
 if (T == NULL) return 0;

    return 1 + GetTotalComments(T->first_child) + GetTotalComments(T->next_sibling);
}

static void collectRecursive(CommentTree T, int *buffer, int *count) {
    if (T == NULL) return;

    buffer[*count] = T->comment_id;
    (*count)++;

    collectRecursive(T->first_child, buffer, count);
    collectRecursive(T->next_sibling, buffer, count);
}

void CollectSubtreeIDs(CommentTree T, int *buffer, int *count) {
    if (T == NULL) return;

    buffer[*count] = T->comment_id;
    (*count)++;

    collectRecursive(T->first_child, buffer, count);
}
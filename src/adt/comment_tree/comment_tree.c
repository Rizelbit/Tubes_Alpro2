#include "../boolean.h"
#include "../comment/comment.h" 
#include "../tree/tree.h"  
#include "comment_tree.h"    
#include <stdio.h>
#include <stdlib.h>

void CreateCommentTree(CommentTree *T) {
    *T = NULL;
}

CommentTree NewCommentTree(int comment_id) {
    return newTree(comment_id,NULL);
}

void DeallocCommentTree(CommentTree *T) {
    deallocTree(T);
}

CommentTree SearchComment(CommentTree T, int comment_id) {
    if (isTreeEmpty(T)) return NULL;
    if (ROOT(T) == comment_id) return T;

    AddressChild currentChild = CHILD(T);
    CommentTree result = NULL;
    while (currentChild != NULL) {
        result = SearchComment(INFO(currentChild), comment_id);
        if (result != NULL) {
            return result;
        }
        currentChild = NEXT(currentChild);
    }
    return NULL;
}

void AddTopLevelComment(CommentTree *T, ElTypeComment C) {
    if (C.parent_comment_id != ID_COMMENT_LEVEL_1) {
        return;
    }
    insertTreeLast(*T, C.comment_id);
    printf("Komentar berhasil ditambahkan ke post %s\n", C.post_id);
}

void AddReplyToComment(CommentTree T, int parent_id, ElTypeComment C){
    CommentTree parentNode = SearchComment(T,parent_id);

    if (parentNode == NULL) {
        printf("Komentar #%d tidak ditemukan! Balasan gagal ditambahkan.\n", parent_id);
        return;
    }

    if (C.parent_comment_id != parent_id) {
        return;
    }

    insertTreeLast(parentNode, C.comment_id);
    printf("Balasan berhasil ditambahkan ke komentar #3.\n", parent_id);
}

CommentTree FindParentNode(CommentTree T, int child_id) {
    if (isTreeEmpty(T)) {
        return NULL;
    }

    AddressChild currentChild = CHILD(T);
    while (currentChild != NULL) {
        if (ROOT(INFO(currentChild)) == child_id) {
            return T;
        }
        currentChild = NEXT(currentChild);
    }

    currentChild = CHILD(T);
    CommentTree result = NULL;
    while (currentChild != NULL) {
        result = FindParentNode(INFO(currentChild), child_id);
        if (result != NULL) {
            return result;
        }
        currentChild = NEXT(currentChild);
    }
    return NULL;
}

void DeleteComment(CommentTree *T, int comment_id) {
    if (*T == NULL) {
        printf("Komentar #%d tidak ditemukan! Gagal menghapus komentar.\n", comment_id);
        return;
    }

    CommentTree parentNode = FindParentNode(*T, comment_id);
    if (parentNode == NULL) {
        printf("Komentar #%d tidak ditemukan. Gagal menghapus komentar.\n", comment_id);
        return;
    }

    int idx = indexOfChild(CHILD(parentNode), comment_id);
    if (idx == IDX_UNDEF) {
        return;
    }

    deleteTreeAt(&parentNode, idx);
    printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", comment_id);
}

// Untuk menampilkan komentar masih belum bisa dicoba, menunggu main

// void PrintIndentation(int level) {
//     for (int i = 0; i < level * 4; i++) {
//         printf(" ");
//     }
// }

// void DisplayCommentRecursive(CommentTree T, int level, ListKomentar *L) {
//     if (isTreeEmpty(T)) {
//         return;
//     }

//     Comment currentComment = GetCommentData(ROOT(T), L); 
//     if (currentComment.comment_id == 0 && ROOT(T) != 0) {
//         PrintIndentation(level);
//         printf("Data Komentar Tidak Ditemukan\n", ROOT(T));
//     }
    
//     PrintIndentation(level);
//     printf("[%d] (%s) %s\n", 
//            currentComment.comment_id, 
//            currentComment.author_id, 
//            currentComment.content);
    
//     PrintIndentation(level); 
//     printf(" %d %d\n", currentComment.upvotes, currentComment.downvotes); 
      
//     AddressChild currentChild = CHILD(T);
//     while (currentChild != NULL) {
//         DisplayCommentRecursive(INFO(currentChild), level + 1, L); 
//         currentChild = NEXT(currentChild);
//     }
// }


// void DisplayCommentTree(CommentTree T, ListKomentar *L) {
//     if (isTreeEmpty(T) || isChildEmpty(T)) {
//         printf("Komentar: Tidak ada komentar.\n");
//         return;
//     }

//     printf("Komentar:\n");
    
//     AddressChild currentChild = CHILD(T);
//     int top_level_index = 1;
    
//     while (currentChild != NULL) {
//         printf("%d. ", top_level_index);
//         DisplayCommentRecursive(INFO(currentChild), 0, L);
//         currentChild = NEXT(currentChild);
//         top_level_index++;
//     }
// }

int GetTotalCommentsHelper(CommentTree T) {
    if (isTreeEmpty(T)) {
        return 0;
    }

    int count = 1;
    AddressChild currentChild = CHILD(T);
    while (currentChild != NULL) {
        count += GetTotalCommentsHelper(INFO(currentChild));
        currentChild = NEXT(currentChild);
    }
    
    return count;
}

int GetTotalComments(CommentTree T) {
    if (isTreeEmpty(T) || isChildEmpty(T)) {
        return 0;
    }
    
    int total = 0;
    AddressChild currentChild = CHILD(T);
    
    while (currentChild != NULL) {
        total += GetTotalCommentsHelper(INFO(currentChild));
        currentChild = NEXT(currentChild);
    }
    
    return total;
}
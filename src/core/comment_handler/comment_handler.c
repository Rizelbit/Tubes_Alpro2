#include <stdio.h>
#include <stdlib.h>

#include "comment_handler.h"

#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/comment_tree/comment_tree.h"
#include "../../adt/waktu/waktu.h"
#include "../../adt/post_comment/post_comment_manager.h" 
#include "../../adt/comment_tree/list_komentar.h" 

#define CONTENT_BUFFER_LIMIT 1024 

/* Helper: Mencari Post di seluruh Subgroddit */
static NodePost* FindPostInSubgroddits(ListSubgroddit *LS, char *post_id) {
    NodeSubgroddit *currSub = LS->front;
    while (currSub != NULL) {
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            if (isStrEqual(currPost->info.post_id, post_id)) {
                return currPost;
            }
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    return NULL;
}

void CommentCommand(ListSubgroddit *LS, ListKomentar *LK, ListManager *PM, User *currUser) {
    if (currUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(); 
    char *post_id = WordToString(currentWord);

    ADVWORD(); 
    int parent_id = WordToInt(currentWord);
    
    if (parent_id < -1) parent_id = -1;

    NodePost *P = FindPostInSubgroddits(LS, post_id);
    if (P == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        free(post_id);
        return;
    }

    CommentTree *T = ListManagerGetTreePointer(PM, post_id);
    if (T == NULL) {
        CommentTree newTree;
        CreateCommentTree(&newTree);
        ListManagerInsert(PM, post_id, newTree);
        T = ListManagerGetTreePointer(PM, post_id);
    }

    printf("Masukkan isi komentar: ");
    char content[COMMENT_CONTENT_MAX_LEN];
    ReadLongString(content, COMMENT_CONTENT_MAX_LEN);

    int new_id = GetNewCommentID(*LK);
    Comment C;
    C.comment_id = new_id;
    StrCpy(C.post_id, post_id, POST_ID_MAX_LEN);
    StrCpy(C.content, content, COMMENT_CONTENT_MAX_LEN);
    C.parent_comment_id = parent_id;
    C.upvotes = 0;
    C.downvotes = 0;
    C.created_at = Now();
    
    StrCpy(C.author_id, currUser->user_id, COMMENT_AUTHOR_ID_MAX_LEN);

    InsertLastKomentar(LK, C);

    if (parent_id == -1) {
        AddTopLevelComment(T, C);
    } else {
        if (SearchComment(*T, parent_id) != NULL) {
            AddReplyToComment(*T, parent_id, C);
        } else {
            printf("Gagal: Komentar induk ID %d tidak ditemukan di post ini.\n", parent_id);
        }
    }
    
    currUser->comment_count++;

    free(post_id);
}

void DeleteCommentCommand(ListSubgroddit *LS, ListKomentar *LK, ListManager *PM, ListUser *LU, User *currUser) {
    if (currUser == NULL) {
        printf("Anda harus login untuk menghapus komentar.\n");
        return;
    }

    ADVWORD();
    char *post_id = WordToString(currentWord);

    ADVWORD();
    int comment_id = WordToInt(currentWord);

    NodePost *P = FindPostInSubgroddits(LS, post_id);
    if (P == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        free(post_id);
        return;
    }

    CommentTree *T = ListManagerGetTreePointer(PM, post_id);
    if (T == NULL || *T == NULL) {
        printf("Belum ada komentar di post ini.\n");
        free(post_id);
        return;
    }

    Comment target = GetCommentFromList(*LK, comment_id);
    
    if (target.comment_id == 0) {
        printf("Komentar ID %d tidak ditemukan di database.\n", comment_id);
        free(post_id);
        return;
    }

    if (!isStrEqual(target.author_id, currUser->user_id)) { 
        printf("Anda bukan pemilik komentar ini! Penghapusan dibatalkan.\n");
        free(post_id);
        return;
    }

    CommentTree targetNode = SearchComment(*T, comment_id);

    if (targetNode != NULL) {
        /* 1. Ambil semua ID yang akan terhapus (Cascading) */
        int total_count = GetTotalComments(targetNode);
        int *ids_to_delete = (int*) malloc(total_count * sizeof(int));

        if (ids_to_delete != NULL) {
            int count = 0;
            CollectSubtreeIDs(targetNode, ids_to_delete, &count);
            
            /* 2. Hapus dari Struktur Tree terlebih dahulu (agar pointer putus) */
            DeleteComment(T, comment_id);

            /* 3. Loop setiap ID untuk Update Karma & Hapus dari List Linear */
            for (int i = 0; i < count; i++) {
                int idDel = ids_to_delete[i];
                
                /* Ambil data komentar sebelum dihapus untuk hitung karma */
                Comment cDel = GetCommentFromList(*LK, idDel);
                
                if (cDel.comment_id != 0) {
                    /* Hitung Net Karma komentar tersebut */
                    int karmaImpact = cDel.upvotes - cDel.downvotes;
                    
                    /* Cari Author pemilik komentar/reply tersebut */
                    User *authorPtr = ListUserGetPointer(LU, cDel.author_id);
                    
                    if (authorPtr != NULL) {
                        authorPtr->karma -= karmaImpact;
                        
                        if (authorPtr->comment_count > 0) {
                            authorPtr->comment_count--;
                        }
                    }
                    
                    DeleteKomentarID(LK, idDel);
                }
            }
            free(ids_to_delete);
            printf("Komentar ID %d dan %d balasan di bawahnya berhasil dihapus permanen.\n", comment_id, count - 1);
        }
    } else {
        printf("Komentar tidak ditemukan di struktur Tree.\n");
    }
    
    free(post_id);
}
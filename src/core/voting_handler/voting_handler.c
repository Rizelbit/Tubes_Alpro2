#include "voting_handler.h"
#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/user/user.h"
#include <stdio.h>
#include <stdlib.h>

/* --- HELPERS LOKAL --- */

static void IntToString(int n, char *buf) {
    sprintf(buf, "%d", n);
}

static void UpdateUserKarma(ListUser *LU, char *username, int amount) {
    NodeUser *P = LU->front; 
    while (P != NULL) {
        if (isStrEqual(P->info.username, username)) {
            P->info.karma += amount;
            return;
        }
        P = P->next;
    }
}

static AddressKomentar findNodeKomentar(ListKomentar LK, int id) {
    AddressKomentar P = LK; 
    while (P != NULL) {
        if (P->info.comment_id == id) return P;
        P = P->next;
    }
    return NULL;
}

static NodePost* findNodePostPtr(ListSubgroddit *LS, char *id) {
    NodeSubgroddit *currSub = LS->front;
    while (currSub != NULL) {
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            if (isStrEqual(currPost->info.post_id, id)) {
                return currPost;
            }
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    return NULL;
}

/* ========================================= */
/* LOGIKA UTAMA HANDLER (UPDATED)            */
/* ========================================= */

void HandleUpvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD();
    char *post_id = WordToString(currentWord);

    if (currUser == NULL) {
        printf("Anda harus login untuk melakukan voting.\n");
        free(post_id); return;
    }

    NodePost *target = findNodePostPtr(LS, post_id);
    if (target == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        free(post_id); return;
    }

    AddressVote existing = SearchVote(*LV, currUser->user_id, post_id, VOTE_POST);

    if (existing != NULL) {
        if (existing->vote_type == VOTE_UP) {
            printf("Anda sudah melakukan UPVOTE pada post ini sebelumnya.\n");
        } else {
            /* SWITCHING: DOWN -> UP */
            target->info.downvotes--;       // Hapus Downvote lama
            target->info.upvotes++;         // Tambah Upvote baru
            
            /* Update Karma: Batal -1 (+1), Tambah +1 (+1) => Total +2 */
            UpdateUserKarma(LU, target->info.author_id, 2); 
            
            existing->vote_type = VOTE_UP;  // Update Memory
            printf("Berhasil mengubah vote menjadi UPVOTE pada post %s.\n", post_id);
        }
    } else {
        /* NEW VOTE */
        target->info.upvotes++;
        UpdateUserKarma(LU, target->info.author_id, 1);
        AddVote(LV, currUser->user_id, post_id, VOTE_POST, VOTE_UP);
        printf("Berhasil melakukan UPVOTE pada post %s.\n", post_id);
    }
    free(post_id);
}

void HandleDownvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD();
    char *post_id = WordToString(currentWord);

    if (currUser == NULL) {
        printf("Anda harus login untuk melakukan voting.\n");
        free(post_id); return;
    }

    NodePost *target = findNodePostPtr(LS, post_id);
    if (target == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        free(post_id); return;
    }

    AddressVote existing = SearchVote(*LV, currUser->user_id, post_id, VOTE_POST);

    if (existing != NULL) {
        if (existing->vote_type == VOTE_DOWN) {
            printf("Anda sudah melakukan DOWNVOTE pada post ini sebelumnya.\n");
        } else {
            /* SWITCHING: UP -> DOWN */
            target->info.upvotes--;         // Hapus Upvote lama
            target->info.downvotes++;       // Tambah Downvote baru
            
            /* Update Karma: Batal +1 (-1), Tambah -1 (-1) => Total -2 */
            UpdateUserKarma(LU, target->info.author_id, -2);
            
            existing->vote_type = VOTE_DOWN; // Update Memory
            printf("Berhasil mengubah vote menjadi DOWNVOTE pada post %s.\n", post_id);
        }
    } else {
        /* NEW VOTE */
        target->info.downvotes++;
        UpdateUserKarma(LU, target->info.author_id, -1);
        AddVote(LV, currUser->user_id, post_id, VOTE_POST, VOTE_DOWN);
        printf("Berhasil melakukan DOWNVOTE pada post %s.\n", post_id);
    }
    free(post_id);
}

void HandleUndoVotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD();
    char *post_id = WordToString(currentWord);

    if (currUser == NULL) {
        printf("Anda harus login untuk membatalkan voting.\n");
        free(post_id); return;
    }

    NodePost *target = findNodePostPtr(LS, post_id);
    if (target == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id);
        free(post_id); return;
    }

    AddressVote existing = SearchVote(*LV, currUser->user_id, post_id, VOTE_POST);

    if (existing == NULL) {
        printf("Anda belum pernah melakukan voting pada post ini.\n");
    } else {
        if (existing->vote_type == VOTE_UP) {
            target->info.upvotes--;
            UpdateUserKarma(LU, target->info.author_id, -1);
        } else {
            target->info.downvotes--;
            UpdateUserKarma(LU, target->info.author_id, 1);
        }
        RemoveVote(LV, currUser->user_id, post_id, VOTE_POST);
        printf("Berhasil membatalkan voting pada post %s.\n", post_id);
    }
    free(post_id);
}


void HandleUpvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD(); char *post_id = WordToString(currentWord);
    ADVWORD(); int comment_id = WordToInt(currentWord);
    AddressKomentar target = findNodeKomentar(*LK, comment_id);
    char comment_id_str[20];
    IntToString(comment_id, comment_id_str);

    AddressVote existing = SearchVote(*LV, currUser->user_id, comment_id_str, VOTE_COMMENT);

    if (existing != NULL) {
        if (existing->vote_type == VOTE_UP) {
            printf("Anda sudah melakukan UPVOTE pada komentar ini sebelumnya.\n");
        } else {
            if (target->info.downvotes > 0) {
                target->info.downvotes--;
            }
            
            target->info.upvotes++;
            
            UpdateUserKarma(LU, target->info.author_id, 2);
            
            existing->vote_type = VOTE_UP;
            printf("Berhasil mengubah vote komentar menjadi UPVOTE.\n");
        }
    } else {
        target->info.upvotes++;
        UpdateUserKarma(LU, target->info.author_id, 1);
        AddVote(LV, currUser->user_id, comment_id_str, VOTE_COMMENT, VOTE_UP);
        printf("Berhasil melakukan UPVOTE pada komentar %d.\n", comment_id);
    }
    
    free(post_id);
}

void HandleDownvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD(); char *post_id = WordToString(currentWord);
    ADVWORD(); int comment_id = WordToInt(currentWord);
    char comment_id_str[20];
    IntToString(comment_id, comment_id_str);

    if (currUser == NULL) {
        printf("Login dulu!\n"); free(post_id); return;
    }
    if (findNodePostPtr(LS, post_id) == NULL) {
        printf("Post tidak ditemukan.\n"); free(post_id); return;
    }
    AddressKomentar target = findNodeKomentar(*LK, comment_id);
    if (target == NULL) {
        printf("Komentar tidak ditemukan.\n"); free(post_id); return;
    }

    AddressVote existing = SearchVote(*LV, currUser->user_id, comment_id_str, VOTE_COMMENT);

    if (existing != NULL) {
        if (existing->vote_type == VOTE_DOWN) {
            printf("Anda sudah voting pada komentar ini!\n");
        } else {
            /* SWITCHING: UP -> DOWN */
            target->info.upvotes--;
            target->info.downvotes++;
            UpdateUserKarma(LU, target->info.author_id, -2);
            existing->vote_type = VOTE_DOWN;
            printf("Berhasil mengubah vote komentar menjadi DOWNVOTE.\n");
        }
    } else {
        target->info.downvotes++;
        UpdateUserKarma(LU, target->info.author_id, -1);
        AddVote(LV, currUser->user_id, comment_id_str, VOTE_COMMENT, VOTE_DOWN);
        printf("Berhasil DOWNVOTE komentar %d.\n", comment_id);
    }
    free(post_id);
}

void HandleUndoVoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD(); char *post_id = WordToString(currentWord);
    ADVWORD(); int comment_id = WordToInt(currentWord);
    char comment_id_str[20];
    IntToString(comment_id, comment_id_str);

    if (currUser == NULL) {
        printf("Login dulu!\n"); free(post_id); return;
    }
    if (findNodePostPtr(LS, post_id) == NULL) {
        printf("Post tidak ditemukan.\n"); free(post_id); return;
    }
    AddressKomentar target = findNodeKomentar(*LK, comment_id);
    if (target == NULL) {
        printf("Komentar tidak ditemukan.\n"); free(post_id); return;
    }

    AddressVote existing = SearchVote(*LV, currUser->user_id, comment_id_str, VOTE_COMMENT);

    if (existing == NULL) {
        printf("Anda belum voting pada komentar ini.\n");
    } else {
        if (existing->vote_type == VOTE_UP) {
            target->info.upvotes--;
            UpdateUserKarma(LU, target->info.author_id, -1);
        } else {
            target->info.downvotes--;
            UpdateUserKarma(LU, target->info.author_id, 1);
        }
        RemoveVote(LV, currUser->user_id, comment_id_str, VOTE_COMMENT);
        printf("Berhasil membatalkan vote komentar %d.\n", comment_id);
    }
    free(post_id);
}
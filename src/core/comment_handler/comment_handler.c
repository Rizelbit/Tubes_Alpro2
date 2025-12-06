#include <stdio.h>
#include <stdlib.h>

#include "comment_handler.h"

#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/comment_tree/comment_tree.h"
#include "../../adt/waktu/waktu.h"
#include "../../adt/post_comment/post_comment_manager.h" 
#include "../../adt/comment_tree/list_komentar.h" 

#define CONTENT_BUFFER_LIMIT 1024 


static NodePost* findNodePostPointer(ListPost *L, char *post_id_val) {
    NodePost *curr = L->front;
    while (curr != NULL) {
        if (isStrEqual(curr->info.post_id, post_id_val)) { 
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void CommentCommand(ListPost *LP, ListKomentar *LK, ListManager *PM) {
    ADVWORD(); 
    char *post_id = WordToString(currentWord);

    ADVWORD(); 
    int parent_id = WordToInt(currentWord);
    if (parent_id < 0) {
        parent_id = -1;
    }

    NodePost *P = findNodePostPointer(LP, post_id);
    if (P == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        free(post_id);
        return;
    }

    CommentTree *T = ListManagerGetTreePointer(PM, post_id);
    if (T == NULL) {
        printf("ERROR: Data komentar untuk post %s tidak ditemukan.\n", post_id);
        free(post_id);
        return;
    }

    printf("Masukkan isi komentar: ");

    char content[COMMENT_CONTENT_MAX_LEN];
    int idx = 0;
    char ch;

    scanf("%c", &ch);
    while (scanf("%c", &ch) == 1 && ch != ';' && idx < COMMENT_CONTENT_MAX_LEN - 1) {
        content[idx++] = ch;
    }
    content[idx] = '\0';

    int new_id = GetNewCommentID(*LK);

    Comment C;
    C.comment_id = new_id;
    StrCpy(C.post_id, post_id, POST_ID_MAX_LEN);
    StrCpy(C.content, content, COMMENT_CONTENT_MAX_LEN);
    C.parent_comment_id = parent_id;

    C.upvotes = 0;
    C.downvotes = 0;
    C.created_at = Now();

    char dummyAuthor[] = "USER_LOGIN_A";
    StrCpy(C.author_id, dummyAuthor, COMMENT_AUTHOR_ID_MAX_LEN);

    InsertLastKomentar(LK, C);

    if (parent_id == -1) {
        AddTopLevelComment(T, C);
    } else {
        AddReplyToComment(*T, parent_id, C);
    }

    free(post_id);
    return;
}


void DeleteCommentCommand(ListPost *LP, ListKomentar *LK, ListManager *PM) {
    
    ADVWORD();
    char *post_id = WordToString(currentWord);

    ADVWORD();
    int comment_id = WordToInt(currentWord);

    NodePost *P = findNodePostPointer(LP, post_id);
    if (P == NULL) {
        printf("Post tidak ditemukan!\n");
        free(post_id);
        return;
    }

    CommentTree *T = ListManagerGetTreePointer(PM, post_id);
    if (T == NULL) {
        printf("ERROR: Post %s ditemukan, tetapi Comment Manager tidak melacak pohon komentarnya.\n", post_id);
        free(post_id);
        return;
    }

    Comment target = GetCommentFromList(*LK, comment_id);
    if (target.comment_id == 0) {
        printf("Komentar tidak ditemukan!\n");
        free(post_id);
        return;
    }

    if (!isStrEqual(target.author_id, "USER_LOGIN_A")) { 
        printf("Anda bukan pemilik komentar ini! Penghapusan dibatalkan.\n");
        free(post_id);
        return;
    }

    DeleteComment(T, comment_id);
    
    printf("Komentar ID %d berhasil dihapus dari Post %s.\n", comment_id, post_id);
    free(post_id);
    return;
}


void HandleViewPostCommand(ListPost *LP, ListKomentar LK, ListManager *PM) {
    ADVWORD();
    char *post_id = WordToString(currentWord);

    NodePost *P = findNodePostPointer(LP, post_id);
    if (P == NULL) {
        printf("Post tidak ditemukan!\n");
        free(post_id);
        return;
    }
    
    CommentTree *T = ListManagerGetTreePointer(PM, post_id);
    if (T == NULL) {
        printf("ERROR: Post %s ditemukan, tetapi Comment Manager tidak melacak pohon komentarnya.\n", post_id);
        free(post_id);
        return;
    }

    Post dataPost = P->info;
    printf("--- POST DETAIL ---\n");
    printf("ID      : %s\n", dataPost.post_id);
    printf("Title   : %s\n", dataPost.title);
    printf("Content : %s\n", dataPost.content);
    printf("Author  : %s\n", dataPost.author_id);
    printf("Votes   : %d Up / %d Down\n", dataPost.upvotes, dataPost.downvotes);
    printf("-------------------\n");

    DisplayCommentTree(*T, LK); 
    free(post_id);
    return;
}
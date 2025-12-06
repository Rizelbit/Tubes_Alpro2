#include "post_handler.h"
#include <stdio.h>
#include <stdlib.h>

/* ================= HELPER FUNCTIONS ================= */

/* Menghasilkan ID Post berikutnya (P00X) dengan memindai max ID */
static void GenerateNextPostID(ListSubgroddit listSub, char *buffer) {
    int maxID = 0;
    NodeSubgroddit *currSub = listSub.front;

    while (currSub != NULL) {
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            int currentVal = 0;
            char *ptr = currPost->info.post_id + 1; // Skip 'P'
            while (*ptr != '\0') {
                currentVal = currentVal * 10 + (*ptr - '0');
                ptr++;
            }
            
            if (currentVal > maxID) {
                maxID = currentVal;
            }
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    sprintf(buffer, "P%03d", maxID + 1);
}

/* Struct untuk menampung hasil pencarian Post */
typedef struct {
    NodeSubgroddit *subNode;
    NodePost *postNode;
    int postIdx;
} SearchResult;

static SearchResult FindPostGlobally(ListSubgroddit *listSub, char *postID) {
    SearchResult res = {NULL, NULL, -1};
    NodeSubgroddit *currSub = listSub->front;

    while (currSub != NULL) {
        int idx = 0;
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            if (isStrEqual(currPost->info.post_id, postID)) {
                res.subNode = currSub;
                res.postNode = currPost;
                res.postIdx = idx;
                return res;
            }
            currPost = currPost->next;
            idx++;
        }
        currSub = currSub->next;
    }
    return res;
}

/* ================= MAIN FEATURES ================= */

void HandlePost(ListSubgroddit *listSub, ListManager *listMgr, User *currUser) {
    if (currUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    printf("Masukkan nama Subgroddit:\n>> ");
    STARTWORD();
    char *subName = WordToString(currentWord);


    NodeSubgroddit *targetSub = ListSubgrodditFindNode(*listSub, subName);
    if (targetSub == NULL) {
        printf("Subgroddit %s belum ditemukan! Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu.\n", subName);
        free(subName);
        return;
    }

    printf("Masukkan judul post:\n>> ");
    char title[POST_TITLE_MAX_LEN];
    ReadLongString(title, POST_TITLE_MAX_LEN);

    printf("Masukkan konten post:\n>> ");
    char content[POST_CONTENT_MAX_LEN];
    ReadLongString(content, POST_CONTENT_MAX_LEN);

    char newID[POST_ID_MAX_LEN];
    GenerateNextPostID(*listSub, newID);

    Post newPost;
    CreatePost(&newPost, newID, targetSub->info.subgroddit_id, currUser->user_id, title, content, Now(), 0, 0);

    ListPostPushBack(&targetSub->info.posts, newPost);

    CommentTree newTree;
    CreateCommentTree(&newTree);
    ListManagerInsert(listMgr, newID, newTree);

    printf("Post berhasil dibuat dengan ID: %s di Subgroddit %s!\n", newID, subName);

    currUser->post_count++;
    free(subName);
}

void HandleViewPost(ListSubgroddit listSub, ListManager listMgr, ListKomentar listKom) {
    ADVWORD();
    char *targetID = WordToString(currentWord);

    SearchResult res = FindPostGlobally(&listSub, targetID);

    if (res.postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", targetID);
        free(targetID);
        return;
    }

    Post p = res.postNode->info;
    char timeStr[30];
    WaktuToString(p.created_at, timeStr);

    printf("[%s] %s\n", res.subNode->info.name, p.title);
    printf("oleh: %s (%s)\n", p.author_id, timeStr);
    printf("%s\n", p.content);
    printf("Upvotes: %d | Downvotes: %d\n", p.upvotes, p.downvotes);
    printf("----------------------------------------------------------------\n");

    CommentTree *treePtr = ListManagerGetTreePointer(&listMgr, p.post_id);
    if (treePtr != NULL) {
        DisplayCommentTree(*treePtr, listKom);
    } else {
        printf("Tidak ada data komentar untuk post ini.\n");
    }

    free(targetID);
}

void HandleDeletePost(ListSubgroddit *listSub, ListManager *listMgr, ListKomentar *listKom, ListUser *listUser, User *currUser) {
    if (currUser == NULL) {
        printf("Anda harus login untuk menghapus post.\n");
        return;
    }

    ADVWORD();
    char *targetID = WordToString(currentWord);

    SearchResult res = FindPostGlobally(listSub, targetID);

    if (res.postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", targetID);
        free(targetID);
        return;
    }

    if (!isStrEqual(res.postNode->info.author_id, currUser->user_id)) {
        printf("Anda bukan pemilik post [%s]! Penghapusan ditolak.\n", targetID);
        free(targetID);
        return;
    }

    printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N): ", targetID, res.postNode->info.title);
    
    STARTWORD();
    char *confirm = WordToString(currentWord);

    if (isStrEqual(confirm, "Y") || isStrEqual(confirm, "y")) {
        int postKarma = res.postNode->info.upvotes - res.postNode->info.downvotes;
        currUser->karma -= postKarma;
        if (currUser->post_count > 0) currUser->post_count--;

        AddressKomentar P = *listKom;
        AddressKomentar Prev = NULL;

        while (P != NULL) {
            boolean deleted = false;
            
            if (isStrEqual(P->info.post_id, targetID)) {
                
                User *authorPtr = ListUserGetPointer(listUser, P->info.author_id);
                if (authorPtr != NULL) {
                    int commentKarma = P->info.upvotes - P->info.downvotes;
                    authorPtr->karma -= commentKarma;
                    
                    if (authorPtr->comment_count > 0) {
                        authorPtr->comment_count--;
                    }
                }

                AddressKomentar toDelete = P;
                if (Prev == NULL) {
                    *listKom = P->next;
                    P = *listKom;
                } else {
                    Prev->next = P->next;
                    P = Prev->next;
                }
                free(toDelete);
                deleted = true; 
            }

            if (!deleted) {
                Prev = P;
                P = P->next;
            }
        }

        ListPostRemove(&res.subNode->info.posts, res.postIdx);
        ListManagerDelete(listMgr, targetID);

        printf("Post [%s] dan seluruh komentar terkait berhasil dihapus.\n", targetID);
    } else {
        printf("Penghapusan dibatalkan.\n");
    }

    free(targetID);
    free(confirm);
}
#include <stdio.h>
#include "social_handler.h"

/* Cari user berdasarkan username atau user_id */
static User *FindUserByKey(ListUser *users, char *key) {
    NodeUser *p = users->front;
    while (p != NULL) {
        if (isStrEqual(p->info.username, key) ||
            isStrEqual(p->info.user_id, key)) {
            return &(p->info);
        }
        p = p->next;
    }
    return NULL;
}

/* Ambil User* yang sedang login dari ListUser, berdasarkan indeks global */
static User *GetLoggedInUser(ListUser *users) {
    if (!IsUserLoggedIn()) return NULL;

    int idx = GetLoggedInUserIndex();
    if (idx < 0 || idx >= ListUserLength(*users)) return NULL;

    NodeUser *p = users->front;
    int i = 0;
    while (p != NULL && i < idx) {
        p = p->next;
        i++;
    }
    if (p == NULL) return NULL;
    return &(p->info);
}

/* FOLLOW <username> */
void HandleFollowCommand(ListUser *users, SocialGraph *G) {
    if (!IsUserLoggedIn()) {
        printf("Anda belum login. Silakan LOGIN terlebih dahulu.\n");
        return;
    }

    User *curr = GetLoggedInUser(users);
    if (curr == NULL) {
        printf("Terjadi kesalahan: data pengguna yang login tidak ditemukan.\n");
        return;
    }

    ADVWORD();
    if (EndWord) {
        printf("Perintah FOLLOW membutuhkan nama pengguna.\n");
        return;
    }
    char *targetKey = WordToString(currentWord);

    if (isStrEqual(curr->username, targetKey) ||
        isStrEqual(curr->user_id, targetKey)) {
        printf("Kamu tidak bisa mengikuti dirimu sendiri.\n");
        free(targetKey);
        return;
    }

    User *target = FindUserByKey(users, targetKey);
    if (target == NULL) {
        printf("Pengguna %s tidak ditemukan.\n", targetKey);
        free(targetKey);
        return;
    }

    if (FindUserNode(*G, curr->user_id) == NULL) {
        AddUserNode(G, curr);
    }
    if (FindUserNode(*G, target->user_id) == NULL) {
        AddUserNode(G, target);
    }

    if (IsFollowing(*G, curr->user_id, target->user_id)) {
        printf("Anda sudah mengikuti %s.\n", target->username);
        free(targetKey);
        return;
    }

    FollowUserNode(G, curr->user_id, target->user_id);
    curr->following_count++;
    target->follower_count++;

    printf("Anda berhasil mengikuti %s.\n", target->username);
    free(targetKey);
}

/* UNFOLLOW <username> */
void HandleUnfollowCommand(ListUser *users, SocialGraph *G) {
    if (!IsUserLoggedIn()) {
        printf("Anda belum login. Silakan LOGIN terlebih dahulu.\n");
        return;
    }

    User *curr = GetLoggedInUser(users);
    if (curr == NULL) {
        printf("Terjadi kesalahan: data pengguna yang login tidak ditemukan.\n");
        return;
    }

    ADVWORD();
    if (EndWord) {
        printf("Perintah UNFOLLOW membutuhkan nama pengguna.\n");
        return;
    }
    char *targetKey = WordToString(currentWord);

    User *target = FindUserByKey(users, targetKey);
    if (target == NULL) {
        printf("Pengguna %s tidak ditemukan.\n", targetKey);
        free(targetKey);
        return;
    }

    if (!IsFollowing(*G, curr->user_id, target->user_id)) {
        printf("Anda belum mengikuti %s.\n", target->username);
        free(targetKey);
        return;
    }

    UnfollowUserNode(G, curr->user_id, target->user_id);
    if (curr->following_count > 0)  curr->following_count--;
    if (target->follower_count > 0) target->follower_count--;

    printf("Anda berhasil berhenti mengikuti %s.\n", target->username);
    free(targetKey);
}

/* FOLLOWERS <username> */
void HandleFollowersCommand(ListUser *users, SocialGraph *G) {
    ADVWORD();
    if (EndWord) {
        printf("Perintah FOLLOWERS membutuhkan nama pengguna.\n");
        return;
    }
    char *targetKey = WordToString(currentWord);

    User *target = FindUserByKey(users, targetKey);
    if (target == NULL) {
        printf("Pengguna %s tidak ditemukan.\n", targetKey);
        free(targetKey);
        return;
    }

    PtrSocialNode targetNode = FindUserNode(*G, target->user_id);
    if (targetNode == NULL) {
        printf("Belum ada yang mengikuti %s.\n", target->username);
        free(targetKey);
        return;
    }

    int count = 0;
    PtrSocialNode node = G->first;
    while (node != NULL) {
        PtrSocialEdge e = node->edges;
        while (e != NULL) {
            if (e->target == targetNode) {
                if (count == 0) {
                    printf("Pengikut %s:\n", target->username);
                }
                printf("%d. %s\n", count + 1, node->user->username);
                count++;
                break; 
            }
            e = e->next;
        }
        node = node->next;
    }

    if (count == 0) {
        printf("Belum ada yang mengikuti %s.\n", target->username);
    }

    free(targetKey);
}

/* FOLLOWING <username> */
void HandleFollowingCommand(ListUser *users, SocialGraph *G) {
    ADVWORD();
    if (EndWord) {
        printf("Perintah FOLLOWING membutuhkan nama pengguna.\n");
        return;
    }
    char *targetKey = WordToString(currentWord);

    User *target = FindUserByKey(users, targetKey);
    if (target == NULL) {
        printf("Pengguna %s tidak ditemukan.\n", targetKey);
        free(targetKey);
        return;
    }

    PtrSocialNode node = FindUserNode(*G, target->user_id);
    if (node == NULL || node->edges == NULL) {
        printf("%s belum mengikuti siapa pun.\n", target->username);
        free(targetKey);
        return;
    }

    printf("%s mengikuti:\n", target->username);
    int i = 1;
    PtrSocialEdge e = node->edges;
    while (e != NULL) {
        printf("%d. %s\n", i, e->target->user->username);
        i++;
        e = e->next;
    }

    free(targetKey);
}

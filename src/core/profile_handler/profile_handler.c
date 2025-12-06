#include <stdio.h>
#include <string.h>
#include "profile_handler.h"

#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/waktu/waktu.h"
#include "../../adt/post/post.h"


/* Helper untuk membandingkan waktu */
static boolean IsTimeNewer(Waktu a, Waktu b) {
    if (a.tahun != b.tahun) return a.tahun > b.tahun;
    if (a.bulan != b.bulan) return a.bulan > b.bulan;
    if (a.tanggal != b.tanggal) return a.tanggal > b.tanggal;
    if (a.jam != b.jam) return a.jam > b.jam;
    if (a.menit != b.menit) return a.menit > b.menit;
    return a.detik > b.detik;
}

static int CountUserPosts(ListSubgroddit *LS, char *user_id) {
    int count = 0;
    NodeSubgroddit *ns = LS->front;
    while (ns != NULL) {
        NodePost *p = ns->info.posts.front;
        while (p != NULL) {
            if (isStrEqual(p->info.author_id, user_id)) count++;
            p = p->next;
        }
        ns = ns->next;
    }
    return count;
}

static int CountUserComments(ListKomentar LK, char *user_id) {
    int count = 0;
    AddressKomentar c = LK;

    while (c != NULL) {
        if (isStrEqual(c->info.author_id, user_id)) {
            count++;
        }
        c = c->next;
    }

    return count;
}

static int CountFollowers(SocialGraph *SG, char *user_id) {
    int count = 0;
    PtrSocialNode n = SG->first;
    while (n != NULL) {
        PtrSocialEdge e = n->edges;
        while (e != NULL) {
            if (isStrEqual(e->target->user->user_id, user_id))
                count++;
            e = e->next;
        }
        n = n->next;
    }
    return count;
}

static int CountFollowing(SocialGraph *SG, char *user_id) {
    PtrSocialNode n = SG->first;
    while (n != NULL) {
        if (isStrEqual(n->user->user_id, user_id)) {
            int count = 0;
            PtrSocialEdge e = n->edges;
            while (e != NULL) {
                count++;
                e = e->next;
            }
            return count;
        }
        n = n->next;
    }
    return 0;
}

static char *FindSubgrodditName(ListSubgroddit *LS, char *sid) {
    NodeSubgroddit *cur = LS->front;
    while (cur != NULL) {
        if (isStrEqual(cur->info.subgroddit_id, sid)) {
            return cur->info.name; 
        }
        cur = cur->next;
    }
    return "Unknown";
}

static void GetLatestUserPosts(ListSubgroddit *LS, char *author_id, Post out[3], int *count) {
    *count = 0;
    for (int i = 0; i < 3; i++) {
        out[i].created_at = (Waktu){0};
    }

    NodeSubgroddit *sub = LS->front;
    while (sub != NULL) {
        NodePost *p = sub->info.posts.front;

        while (p != NULL) {
            Post post = p->info;

            if (isStrEqual(post.author_id, author_id)) {
                int pos = -1;

                if (*count == 0 || IsTimeNewer(post.created_at, out[0].created_at)) pos = 0;
                else if (*count < 2 || IsTimeNewer(post.created_at, out[1].created_at)) pos = 1;
                else if (*count < 3 || IsTimeNewer(post.created_at, out[2].created_at)) pos = 2;

                if (pos != -1) {
                    if (*count < 3) (*count)++;

                    for (int k = (*count - 1); k > pos; k--) {
                        out[k] = out[k - 1];
                    }
                    out[pos] = post;
                }
            }

            p = p->next;
        }
        sub = sub->next;
    }
}


/* IMPLEMENTASI PROFILE */
void HandleProfileCommand(ListUser *LU, ListSubgroddit *LS, ListKomentar *LK, SocialGraph *SG, User *currentUser) {
    if (currentUser == NULL){
        printf("Peringatan: Silahkan Login terlebih dahulu\n");
        return;
    }

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan username target. Contoh: PROFILE alice\n");
        return;
    }

    char *targetUsername = WordToString(currentWord);
    NodeUser *targetNode = ListUserFindNodeByUsername(*LU, targetUsername);

    if (targetNode == NULL) {
        printf("Tidak ada pengguna dengan username \"%s\". Harap periksa masukan Anda!\n", targetUsername);
        free(targetUsername);
        return;
    }

    User *target = &targetNode->info;

    int postCount = CountUserPosts(LS, target->user_id);
    int commentCount = CountUserComments(*LK, target->user_id);
    int followerCount = CountFollowers(SG, target->user_id);
    int followingCount = CountFollowing(SG, target->user_id);

    printf("========================================\n");
    printf("USER PROFILE  : %s\n", target->username);
    printf("========================================\n");

    printf("User ID       : %s\n", target->user_id);
    printf("Karma         : %d\n", target->karma);

    char buffer[64];
    WaktuToString(target->created_at, buffer);
    printf("Created At    : %s\n", buffer);

    printf("----------------------------------------\n");
    printf("Total Posts       : %d\n", postCount);
    printf("Total Comments    : %d\n", commentCount);
    printf("Followers         : %d\n", followerCount);
    printf("Following         : %d\n", followingCount);

    if (currentUser == NULL) {
        printf("Follow Status     : (Login untuk melihat)\n");
    } else if (isStrEqual(currentUser->user_id, target->user_id)) {
        printf("Follow Status     : Ini profil Anda sendiri\n");
    } else if (IsFollowing(*SG, currentUser->user_id, target->user_id)) {
        printf("Follow Status     : Anda mengikuti user ini\n");
    } else {
        printf("Follow Status     : Anda belum mengikuti user ini\n");
    }

    printf("----------------------------------------\n");

    Post latest[3];
    int foundCount;
    GetLatestUserPosts(LS, target->user_id, latest, &foundCount);

    printf("Postingan Terbaru:\n");

    if (foundCount == 0) {
        printf("  (Belum pernah membuat post)\n");
    } else {
        for (int i = 0; i < foundCount; i++) {
            Post p = latest[i];

            char dateStr[32];
            WaktuToString(p.created_at, dateStr);

            char *subName = FindSubgrodditName(LS, p.subgroddit_id);

            printf("%d. [%s] %s (%d↑ | %d↓)\n", (i+1), subName, p.title, p.upvotes, p.downvotes);
            printf("posted: %s\n", dateStr);
        }
    }

    printf("========================================\n");

    free(targetUsername);
}

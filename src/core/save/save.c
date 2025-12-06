#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

static void print_csv_string(FILE *f, char *str) {
    if (str == NULL || str[0] == '\0') {
        fprintf(f, "");
        return;
    }

    boolean needQuote = false;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == ',' || str[i] == '\n' || str[i] == '"') {
            needQuote = true;
            break;
        }
        i++;
    }

    if (needQuote) {
        fputc('"', f);
        i = 0;
        while (str[i] != '\0') {
            if (str[i] == '"') {
                fputc('"', f);
            }
            fputc(str[i], f);
            i++;
        }
        fputc('"', f);
    } else {
        fprintf(f, "%s", str);
    }
}

static void SaveUsers(char *path, ListUser l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    fprintf(f, "user_id,username,password,karma,created_at\n");

    NodeUser *curr = l.front;
    char timeStr[50];

    while (curr != NULL) {
        User u = curr->info;
        WaktuToString(u.created_at, timeStr);

        fprintf(f, "%s,%s,%s,%d,%s\n", u.user_id, u.username, u.password, u.karma, timeStr);
        
        curr = curr->next;
    }
    fclose(f);
}

static void SaveSubgroddits(char *path, ListSubgroddit l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    fprintf(f, "subgroddit_id,name\n");

    NodeSubgroddit *curr = l.front;
    while (curr != NULL) {
        Subgroddit s = curr->info;
        fprintf(f, "%s,%s\n", s.subgroddit_id, s.name);
        curr = curr->next;
    }
    fclose(f);
}

static void SavePosts(char *path, ListSubgroddit l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");

    NodeSubgroddit *currSub = l.front;
    char timeStr[50];

    while (currSub != NULL) {
        // Iterasi setiap post di dalam subgroddit
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            Post p = currPost->info;
            WaktuToString(p.created_at, timeStr);

            fprintf(f, "%s,%s,%s,", p.post_id, p.subgroddit_id, p.author_id);
            print_csv_string(f, p.title);
            fprintf(f, ",");
            print_csv_string(f, p.content);
            fprintf(f, ",%s,%d,%d\n", timeStr, p.upvotes, p.downvotes);

            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    fclose(f);
}

static void SaveComments(char *path, ListKomentar l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");

    AddressKomentar curr = l;
    while (curr != NULL) {
        Comment c = curr->info;
        
        fprintf(f, "%d,%s,%s,%d,", c.comment_id, c.post_id, c.author_id, c.parent_comment_id);
        print_csv_string(f, c.content);
        fprintf(f, ",%d,%d\n", c.upvotes, c.downvotes);

        curr = curr->next;
    }
    fclose(f);
}

static void SaveSocial(char *path, SocialGraph G) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    fprintf(f, "user_id,following_id\n");

    PtrSocialNode currNode = G.first;
    while (currNode != NULL) {
        PtrSocialEdge currEdge = currNode->edges;
        while (currEdge != NULL) {
            fprintf(f, "%s,%s\n", currNode->user->user_id, currEdge->target->user->user_id);
            currEdge = currEdge->next;
        }
        currNode = currNode->next;
    }
    fclose(f);
}

void Save(char *folderName, ListUser lUser, ListSubgroddit lSub, ListKomentar lKom, SocialGraph pSocial) {
    struct stat st = {0};

    if (stat(folderName, &st) == -1) {
        printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folderName, folderName);
        #ifdef _WIN32
            mkdir(folderName); // Windows
        #else 
            mkdir(folderName, 0777); // Linux/Mac
        #endif
        printf("%s sudah berhasil dibuat.\n", folderName);
    }

    printf("Anda akan melakukan penyimpanan di %s.\n", folderName);
    printf("Mohon tunggu...\n1...\n2...\n3...\n");

    char path[512];

    sprintf(path, "%s/user.csv", folderName);
    SaveUsers(path, lUser);

    sprintf(path, "%s/subgroddit.csv", folderName);
    SaveSubgroddits(path, lSub);

    sprintf(path, "%s/post.csv", folderName);
    SavePosts(path, lSub);

    sprintf(path, "%s/comment.csv", folderName);
    SaveComments(path, lKom);

    sprintf(path, "%s/social.csv", folderName);
    SaveSocial(path, pSocial);

    /* voting.csv */

    printf("Penyimpanan telah berhasil dilakukan!\n");
}
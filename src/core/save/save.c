#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "../security/security.h"

static void write_char(FILE *f, char c, int *counter) {
    if (isEncryptionActive) {
        c = EncryptChar(c, *counter);
    }
    fputc(c, f);
    (*counter)++;
}

static void write_secure_string(FILE *f, const char *str, int *counter) {
    int i = 0;
    while (str[i] != '\0') {
        write_char(f, str[i], counter);
        i++;
    }
}

static void print_csv_field(FILE *f, char *str, int *counter) {
    if (str == NULL || str[0] == '\0') return;

    boolean needQuote = false;
    int i = 0;
    
    while (str[i] != '\0') {
        if (str[i] == ',' || str[i] == '"') {
            needQuote = true;
            break;
        }
        i++;
    }

    if (needQuote) {
        write_char(f, '"', counter);
        i = 0;
        while (str[i] != '\0') {
            if (str[i] == '"') {
                write_char(f, '"', counter);
            }
            
            if (str[i] == '\n') {
                write_char(f, ' ', counter); 
            } else {
                write_char(f, str[i], counter);
            }
            i++;
        }
        write_char(f, '"', counter);
    } else {
        i = 0;
        while (str[i] != '\0') {
            if (str[i] == '\n') {
                write_char(f, ' ', counter);
            } else {
                write_char(f, str[i], counter);
            }
            i++;
        }
    }
}

static void SaveConfig(char *path) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;
    
    fprintf(f, "key,value\n");
    fprintf(f, "HASHING,%d\n", isHashingActive ? 1 : 0);
    fprintf(f, "ENCRYPTION,%d\n", isEncryptionActive ? 1 : 0);
    fclose(f);
}

static void SaveUsers(char *path, ListUser l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    write_secure_string(f, "user_id,username,password,karma,created_at\n", &ctr);

    NodeUser *curr = l.front;
    char timeStr[64];
    char buffer[32];

    while (curr != NULL) {
        User u = curr->info;
        WaktuToString(u.created_at, timeStr);

        print_csv_field(f, u.user_id, &ctr);
        write_char(f, ',', &ctr);
        print_csv_field(f, u.username, &ctr);
        write_char(f, ',', &ctr);
        print_csv_field(f, u.password, &ctr);
        write_char(f, ',', &ctr);
        
        sprintf(buffer, "%d", u.karma);
        print_csv_field(f, buffer, &ctr);
        write_char(f, ',', &ctr);
        
        print_csv_field(f, timeStr, &ctr);
        write_char(f, '\n', &ctr);
        
        curr = curr->next;
    }
    fclose(f);
}

static void SaveSubgroddits(char *path, ListSubgroddit l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    write_secure_string(f, "subgroddit_id,name\n", &ctr);

    NodeSubgroddit *curr = l.front;
    while (curr != NULL) {
        Subgroddit s = curr->info;
        
        print_csv_field(f, s.subgroddit_id, &ctr);
        write_char(f, ',', &ctr);
        print_csv_field(f, s.name, &ctr);
        write_char(f, '\n', &ctr);

        curr = curr->next;
    }
    fclose(f);
}

static void SavePosts(char *path, ListSubgroddit l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    write_secure_string(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n", &ctr);

    NodeSubgroddit *currSub = l.front;
    char timeStr[64];
    char buffer[32];

    while (currSub != NULL) {
        NodePost *currPost = currSub->info.posts.front;
        while (currPost != NULL) {
            Post p = currPost->info;
            WaktuToString(p.created_at, timeStr);

            print_csv_field(f, p.post_id, &ctr);
            write_char(f, ',', &ctr);
            print_csv_field(f, p.subgroddit_id, &ctr);
            write_char(f, ',', &ctr);
            print_csv_field(f, p.author_id, &ctr);
            write_char(f, ',', &ctr);
            print_csv_field(f, p.title, &ctr);
            write_char(f, ',', &ctr);
            print_csv_field(f, p.content, &ctr);
            write_char(f, ',', &ctr);
            
            print_csv_field(f, timeStr, &ctr);
            write_char(f, ',', &ctr);
            
            sprintf(buffer, "%d", p.upvotes);
            print_csv_field(f, buffer, &ctr);
            write_char(f, ',', &ctr);
            
            sprintf(buffer, "%d", p.downvotes);
            print_csv_field(f, buffer, &ctr);
            write_char(f, '\n', &ctr);

            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    fclose(f);
}

static void SaveComments(char *path, ListKomentar l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    write_secure_string(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n", &ctr);

    AddressKomentar curr = l;
    char buffer[32];

    while (curr != NULL) {
        Comment c = curr->info;
        
        sprintf(buffer, "%d", c.comment_id);
        print_csv_field(f, buffer, &ctr);
        write_char(f, ',', &ctr);
        
        print_csv_field(f, c.post_id, &ctr);
        write_char(f, ',', &ctr);
        
        print_csv_field(f, c.author_id, &ctr);
        write_char(f, ',', &ctr);
        
        sprintf(buffer, "%d", c.parent_comment_id);
        print_csv_field(f, buffer, &ctr);
        write_char(f, ',', &ctr);
        
        print_csv_field(f, c.content, &ctr);
        write_char(f, ',', &ctr);
        
        sprintf(buffer, "%d", c.upvotes);
        print_csv_field(f, buffer, &ctr);
        write_char(f, ',', &ctr);
        
        sprintf(buffer, "%d", c.downvotes);
        print_csv_field(f, buffer, &ctr);
        write_char(f, '\n', &ctr);

        curr = curr->next;
    }
    fclose(f);
}

static void SaveSocial(char *path, SocialGraph G) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    write_secure_string(f, "user_id,following_id\n", &ctr);

    PtrSocialNode currNode = G.first;
    while (currNode != NULL) {
        PtrSocialEdge currEdge = currNode->edges;
        while (currEdge != NULL) {
            print_csv_field(f, currNode->user->user_id, &ctr);
            write_char(f, ',', &ctr);
            print_csv_field(f, currEdge->target->user->user_id, &ctr);
            write_char(f, '\n', &ctr);
            
            currEdge = currEdge->next;
        }
        currNode = currNode->next;
    }
    fclose(f);
}

static void SaveVotes(char *path, ListVote l) {
    FILE *f = fopen(path, "w");
    if (f == NULL) return;

    int ctr = 0;
    /* Header sesuai format CSV Anda */
    write_secure_string(f, "user_id,target_type,target_id,vote_type\n", &ctr);

    AddressVote P = l.First;

    while (P != NULL) {
        print_csv_field(f, P->user_id, &ctr);
        write_char(f, ',', &ctr);

        if (P->target_type == VOTE_POST) {
            print_csv_field(f, "POST", &ctr);
        } else {
            print_csv_field(f, "COMMENT", &ctr);
        }
        write_char(f, ',', &ctr);

        print_csv_field(f, P->target_id, &ctr);
        write_char(f, ',', &ctr);

        if (P->vote_type == VOTE_UP) {
            print_csv_field(f, "UPVOTE", &ctr);
        } else {
            print_csv_field(f, "DOWNVOTE", &ctr);
        }
        write_char(f, '\n', &ctr);

        P = P->next;
    }
    fclose(f);
}

void Save(char *folderName, ListUser lUser, ListSubgroddit lSub, ListKomentar lKom, SocialGraph pSocial, ListVote lVote) {
    struct stat st = {0};

    if (stat(folderName, &st) == -1) {
        printf("Folder %s belum ada. Membuat folder baru...\n", folderName);
        #ifdef _WIN32
            mkdir(folderName);
        #else 
            mkdir(folderName, 0777);
        #endif
        printf("Folder %s berhasil dibuat.\n", folderName);
    }

    printf("Menyimpan data ke %s...\n", folderName);

    char path[512];

    sprintf(path, "%s/config.csv", folderName);
    SaveConfig(path);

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

    sprintf(path, "%s/voting.csv", folderName);
    SaveVotes(path, lVote);

    printf("Penyimpanan selesai! (Security: Hash=%d, Encrypt=%d)\n", isHashingActive, isEncryptionActive);
}
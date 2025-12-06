#include <stdio.h>
#include "load.h"
#include "../../adt/post/post.h"
#include "../security/security.h"

static void LoadConfig(char *path) {
    START_FILE(path);
    if (EOP) return;

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *key = WordToString(currentWord);

        ADVWORD_CSV();
        int val = WordToInt(currentWord);

        if (isStrEqual(key, "HASHING") && val == 1) {
            ActivateHashing();
        }
        if (isStrEqual(key, "ENCRYPTION") && val == 1) {
            SetEncryption(true);
        }
        free(key);
    }
}

static void ConcatPath(char *buffer, char *folder, char *filename) {
    int i = 0, j = 0;
    while (folder[i] != '\0') {
        buffer[i] = folder[i];
        i++;
    }

    if (i > 0 && buffer[i-1] != '/') {
        buffer[i] = '/';
        i++;
    }

    while (filename[j] != '\0') {
        buffer[i] = filename[j];
        i++;
        j++;
    }
    buffer[i] = '\0';
}

static void LoadUsers(char *path, ListUser *l) {
    START_FILE(path);

    if (EOP) {
        printf("File user.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *uid = WordToString(currentWord);

        ADVWORD_CSV();
        char *uname = WordToString(currentWord);

        ADVWORD_CSV();
        char *pwd = WordToString(currentWord);

        ADVWORD_CSV();
        int karma = WordToInt(currentWord);

        ADVWORD_CSV();
        char *timeStr = WordToString(currentWord);
        Waktu t = ParseWaktuFromString(timeStr);

        User u = CreateUser(uid, uname, pwd, karma, t);
        ListUserPushBack(l, u);

        free(uid);
        free(uname);
        free(pwd);
        free(timeStr);
    }
    printf("Berhasil memuat pengguna dari %s\n", path);
}

static void LoadSubgroddits(char *path, ListSubgroddit *l) {
    START_FILE(path);
    if (EOP) return;

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *sid = WordToString(currentWord);

        ADVWORD_CSV();
        char *sname = WordToString(currentWord);

        Subgroddit s = CreateSubgroddit(sid, sname);
        s.posts = ListPostCreate();
        ListSubgrodditPushBack(l, s);

        free(sid);
        free(sname);
    }
    printf("Berhasil memuat subgroddit dari %s\n", path);
}

static void LoadPosts(char *path, ListSubgroddit *subgroddits, ListManager *PM) {
    START_FILE(path);
    if (EOP) return;

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {

        // 1. ID
        ADVWORD_CSV();
        if (EndWord) break;
        char *pid = WordToString(currentWord);

        // 2. Subgroddit Ref
        ADVWORD_CSV();
        char *sid = WordToString(currentWord);

        // 3. Author Ref
        ADVWORD_CSV();
        char *aid = WordToString(currentWord);

        // 4. Title
        ADVWORD_CSV();
        char *title = WordToString(currentWord);

        // 5. Content
        ADVWORD_CSV();
        char *content = WordToString(currentWord);

        // 6. Created At
        ADVWORD_CSV();
        char *timeStr = WordToString(currentWord);
        Waktu t = ParseWaktuFromString(timeStr);

        // 7. Upvotes
        ADVWORD_CSV();
        int up = WordToInt(currentWord);

        // 8. Downvotes
        ADVWORD_CSV();
        int down = WordToInt(currentWord);
        
        Post p;
        CreatePost(&p, pid, sid, aid, title, content, t, up, down);
        
        CommentTree newTree;
        CreateCommentTree(&newTree);
        ListManagerInsert(PM, p.post_id, newTree);

        NodeSubgroddit *targetNode = ListSubgrodditFindNode(*subgroddits, sid);
        
        if (targetNode != NULL) {
            ListPostPushBack(&targetNode->info.posts, p);
        }

        free(pid);
        free(sid);  
        free(aid); 
        free(title);
        free(content);
        free(timeStr);
    }
    printf("Berhasil memuat post dari %s\n", path);
}

static void LoadComments(char *path, ListManager *PM, ListKomentar *LK) {
    START_FILE(path);

    if (EOP) {
        printf("File comment.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int commentsLoaded = 0;
    while (!EOP) {
        ADVWORD_CSV(); 
        if (EndWord) break;
        int cid = WordToInt(currentWord);
        
        ADVWORD_CSV(); 
        char *pid = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        char *aid = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        int parent_id = WordToInt(currentWord);
        if (parent_id < 0) parent_id = -1;

        ADVWORD_CSV(); 
        char *content = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        int up = WordToInt(currentWord);
        
        ADVWORD_CSV(); 
        int down = WordToInt(currentWord);
        
        Comment c;
        CommentCreate(&c, cid, pid, aid, parent_id, content, up, down, Now());
        
        InsertLastKomentar(LK, c); 
        
        CommentTree *targetTreePtr = ListManagerGetTreePointer(PM, c.post_id);
        
        if (targetTreePtr != NULL) {
            if (c.parent_comment_id == -1) {
                AddTopLevelComment(targetTreePtr, c);
            } else {
                AddReplyToComment(*targetTreePtr, c.parent_comment_id, c);
            }
        } else {
            printf("Post ID %s tidak ditemukan untuk komentar ID %d.\n", c.post_id, c.comment_id);
        }
        
        commentsLoaded++;
        
        // Bersihkan memori string sementara
        free(pid); 
        free(aid); 
        free(content);
    }
    printf("Berhasil memuat %d komentar dari %s\n", commentsLoaded, path);
}

static void LoadSocial(char *path, SocialGraph *G, ListUser *users) {
    START_FILE(path);

    if (EOP) {
        printf("File social.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int count = 0;

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;

        char *follower = WordToString(currentWord);

        ADVWORD_CSV();
        char *following = WordToString(currentWord);
        User *uFollower = ListUserGetPointer(users, follower);
        User *uFollowing = ListUserGetPointer(users, following);

        if (uFollower == NULL || uFollowing == NULL) {
            printf("Warning: Relasi follow (%s -> %s) dilewati karena user tidak ditemukan.\n",
                   follower, following);
        } else {
            PtrSocialNode nFollow = FindUserNode(*G, follower);
            if (nFollow == NULL) AddUserNode(G, uFollower);

            PtrSocialNode nFollowing = FindUserNode(*G, following);
            if (nFollowing == NULL) AddUserNode(G, uFollowing);

            FollowUserNode(G, follower, following);
            count++;
        }

        free(follower);
        free(following);
    }

    printf("Berhasil memuat %d hubungan sosial dari %s\n", count, path);
}

static void LoadVotes(char *path, ListVote *L) {
    START_FILE(path);

    if (EOP) {
        printf("File voting.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int count = 0;
    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *uid = WordToString(currentWord);

        ADVWORD_CSV();
        char *typeStr = WordToString(currentWord);
        TargetType t_type;
        if (strcmp(typeStr, "POST") == 0) t_type = VOTE_POST;
        else t_type = VOTE_COMMENT;

        ADVWORD_CSV();
        char *tid = WordToString(currentWord);

        ADVWORD_CSV();
        char *voteStr = WordToString(currentWord);
        VoteType v_type;
        if (strcmp(voteStr, "UPVOTE") == 0) v_type = VOTE_UP;
        else v_type = VOTE_DOWN;

        AddVote(L, uid, tid, t_type, v_type);
        count++;

        free(uid);
        free(typeStr);
        free(tid);
        free(voteStr);
    }
    printf("Berhasil memuat %d data voting dari %s\n", count, path);
}

void Load(char *folderName, ListUser *users, ListSubgroddit *subgroddits, ListKomentar *komentar, ListManager *manager, SocialGraph *social, ListVote *votes) {
    char path[512];

    InitSecurity();

    sprintf(path, "%s/config.csv", folderName);
    LoadConfig(path);

    SetMesinKarakterEncryption(isEncryptionActive);

    ConcatPath(path, folderName, "user.csv");
    LoadUsers(path, users);

    ConcatPath(path, folderName, "subgroddit.csv");
    LoadSubgroddits(path, subgroddits);

    ConcatPath(path, folderName, "post.csv");
    LoadPosts(path, subgroddits, manager);

    ConcatPath(path, folderName, "comment.csv");
    LoadComments(path, manager, komentar);
    
    ConcatPath(path, folderName, "social.csv");
    LoadSocial(path, social, users);

    ConcatPath(path, folderName, "voting.csv");
    LoadVotes(path, votes);

    SetMesinKarakterEncryption(false);

    printf("Load selesai. Security Status -> Hash: %d, Encrypt: %d\n", isHashingActive, isEncryptionActive);
}
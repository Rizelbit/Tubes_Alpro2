#ifndef GRAPH_SOCIAL_H
#define GRAPH_SOCIAL_H

#include "../user/user.h"
#include "../boolean.h"

/*
 * ADT Social Graph
 *
 * Setiap node adalah user.
 * Setiap edge adalah hubungan follow (directed):
 *   follower -> target
 */

typedef struct SocialNode *PtrSocialNode;
typedef struct SocialEdge *PtrSocialEdge;

typedef struct SocialNode {
    User *user;             
    PtrSocialEdge edges;     
    PtrSocialNode next;      
} SocialNode;

typedef struct SocialEdge {
    PtrSocialNode target;   
    PtrSocialEdge next;      
} SocialEdge;

typedef struct {
    PtrSocialNode first;    
} SocialGraph;

void CreateSocialGraph(SocialGraph *G);

// Menambahkan user ke graph
PtrSocialNode AddUserNode(SocialGraph *G, User *user);

// Mencari SocialNode berdasarkan user_id atau username
PtrSocialNode FindUserNode(SocialGraph G, char *userKey);

/**
 * follower_id -> target_id
 * Menambahkan hubungan follow 
 */
void FollowUserNode(SocialGraph *G, char *follower_id, char *target_id);

// Hapus hubungan follow
void UnfollowUserNode(SocialGraph *G, char *follower_id, char *target_id);

//Mengecek apakah follower sudah mengikuti target
boolean IsFollowing(SocialGraph G, char *follower_id, char *target_id);

#endif

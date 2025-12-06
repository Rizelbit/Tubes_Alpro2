#include "adt/graph/graph_social.h"
#include <stdlib.h>
#include <string.h>

static PtrSocialNode NewSocialNode(User *user) {
    PtrSocialNode node = malloc(sizeof(SocialNode));
    if (node != NULL) {
        node->user = user;
        node->edges = NULL;
        node->next = NULL;
    }
    return node;
}

static PtrSocialEdge NewSocialEdge(PtrSocialNode target) {
    PtrSocialEdge e = malloc(sizeof(SocialEdge));
    if (e != NULL) {
        e->target = target;
        e->next = NULL;
    }
    return e;
}

void CreateSocialGraph(SocialGraph *G) {
    G->first = NULL;
}

PtrSocialNode AddUserNode(SocialGraph *G, User *user) {
    PtrSocialNode exists = FindUserNode(*G, user->user_id);
    if (exists != NULL) return exists;

    PtrSocialNode newNode = NewSocialNode(user);

    newNode->next = G->first;
    G->first = newNode;

    return newNode;
}

PtrSocialNode FindUserNode(SocialGraph G, char *userKey) {
    PtrSocialNode p = G.first;

    while (p != NULL) {
        if (strcmp(p->user->user_id, userKey) == 0 ||
            strcmp(p->user->username, userKey) == 0) {
            return p;
        }
        p = p->next;
    }

    return NULL;
}

boolean IsFollowing(SocialGraph G, char *follower_id, char *target_id) {
    PtrSocialNode follower = FindUserNode(G, follower_id);
    PtrSocialNode target   = FindUserNode(G, target_id);

    if (follower == NULL || target == NULL) return false;

    PtrSocialEdge e = follower->edges;
    while (e != NULL) {
        if (e->target == target) return true;
        e = e->next;
    }

    return false;
}


void FollowUserNode(SocialGraph *G, char *follower_id, char *target_id) {
    PtrSocialNode follower = FindUserNode(*G, follower_id);
    PtrSocialNode target   = FindUserNode(*G, target_id);

    if (follower == NULL || target == NULL) return;

    if (IsFollowing(*G, follower_id, target_id)) return;

    PtrSocialEdge newEdge = NewSocialEdge(target);
    newEdge->next = follower->edges;
    follower->edges = newEdge;
}

void UnfollowUserNode(SocialGraph *G, char *follower_id, char *target_id) {
    PtrSocialNode follower = FindUserNode(*G, follower_id);
    PtrSocialNode target   = FindUserNode(*G, target_id);

    if (follower == NULL || target == NULL) return;

    PtrSocialEdge e = follower->edges;
    PtrSocialEdge prev = NULL;

    while (e != NULL) {
        if (e->target == target) {
            if (prev == NULL) {
                follower->edges = e->next;
            } else {
                prev->next = e->next;
            }
            free(e);
            return;
        }
        prev = e;
        e = e->next;
    }
}

#ifndef VOTE_MANAGER_H
#define VOTE_MANAGER_H

#include "../boolean.h"
#include <stdlib.h>
#include "../mesin_kata/mesinkata.h"

#define MAX_ID_LEN 20

typedef enum { VOTE_POST, VOTE_COMMENT } TargetType;
typedef enum { VOTE_UP, VOTE_DOWN } VoteType;

/* Node untuk menyimpan satu record voting */
typedef struct voteNode* AddressVote;
typedef struct voteNode {
    char user_id[MAX_ID_LEN];
    char target_id[MAX_ID_LEN];
    TargetType target_type;
    VoteType vote_type;
    AddressVote next;
} VoteNode;

typedef struct {
    AddressVote First;
} ListVote;

/* Konstruktor */
void CreateListVote(ListVote *L);

/* Operasi */
/* Mencari status vote user terhadap target tertentu. 
   Return NULL jika belum pernah vote. */
AddressVote SearchVote(ListVote L, char *user_id, char *target_id, TargetType type);

/* Menambah record vote baru */
void AddVote(ListVote *L, char *user_id, char *target_id, TargetType type, VoteType vote);

/* Menghapus record vote (Undo) */
void RemoveVote(ListVote *L, char *user_id, char *target_id, TargetType type);

#endif
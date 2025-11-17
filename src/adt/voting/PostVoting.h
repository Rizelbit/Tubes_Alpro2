#ifndef POST_VOTING_H
#define POST_VOTING_H
#include <stdio.h>
#include <string.h>

#define MAX_POST_ID 5

typedef struct
{
    char post_id[MAX_POST_ID];
    int upvote;
    int downvote;
} PostVoting;

//Konstruktor
PostVoting CreateVotePost(char post_id[MAX_POST_ID]);

//Selektor
const char* GetPostIdPost(const PostVoting *vote);

int GetUpvotePost(PostVoting vote);

int GetDownvotePost(PostVoting vote);

//Operasi
void PrintVotePost (PostVoting vote);

void UpvotePost (PostVoting *vote);

void DownvotePost (PostVoting *vote);

#endif
#ifndef POST_VOTING_H
#define POST_VOTING_H
#include <stdio.h>
#include <string.h>
#include "../post/post.h"

typedef struct
{
    Post *post;
    int upvote;
    int downvote;
} PostVoting;

//Konstruktor
PostVoting CreateVotePost(Post *post);

//Selektor
const char* GetPostIdPost(const PostVoting *vote);

int GetUpvotePost(PostVoting vote);

int GetDownvotePost(PostVoting vote);

//Operasi
void PrintVotePost (PostVoting vote);

void UpvotePost (PostVoting *vote);

void DownvotePost (PostVoting *vote);

#endif
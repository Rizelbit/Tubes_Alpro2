#ifndef COMMENT_VOTING_H
#define COMMENT_VOTING_H
#include <stdio.h>
#include <string.h>

#define MAX_POST_ID 5

typedef struct
{
    char post_id[MAX_POST_ID];
    int idx;
    int upvote;
    int downvote;
} CommentVoting;

//Konstruktor
CommentVoting CreateVoteComment(char post_id[MAX_POST_ID], int idx);

//Selektor
const char* GetPostIdComment(const CommentVoting *vote);

int GetUpvoteComment(CommentVoting vote);

int GetDownvoteComment(CommentVoting vote);

//Operasi
void PrintVoteComment (CommentVoting vote);

void UpvoteComment (CommentVoting *vote);

void DownvoteComment (CommentVoting *vote);

#endif
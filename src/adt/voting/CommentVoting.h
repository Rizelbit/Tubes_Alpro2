#ifndef COMMENT_VOTING_H
#define COMMENT_VOTING_H
#include <stdio.h>
#include <string.h>
#include "../post/post.h"

typedef struct
{
    Post *post;
    int idx;
    int upvote;
    int downvote;
} CommentVoting;

//Konstruktor
CommentVoting CreateVoteComment(Post *post, int idx);

//Selektor
const char* GetPostIdComment(const CommentVoting *vote);

int GetUpvoteComment(CommentVoting vote);

int GetDownvoteComment(CommentVoting vote);

//Operasi
void PrintVoteComment (CommentVoting vote);

void UpvoteComment (CommentVoting *vote);

void DownvoteComment (CommentVoting *vote);

#endif
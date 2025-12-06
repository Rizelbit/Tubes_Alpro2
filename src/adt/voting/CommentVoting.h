#ifndef COMMENT_VOTING_H
#define COMMENT_VOTING_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../comment/comment.h"
#include "../user/user.h"
#include "../mesin_kata/mesinkata.h"
#include "../list_berkait/linked_list_user.h"
#include "../comment_tree/comment_tree.h"

typedef struct tUserVoteNodeComment *UserVoteAddressComment;

typedef struct tUserVoteNodeComment {
    User *user;
    int value; //1 upvote, -1 downvote
    UserVoteAddressComment next;
} UserVoteNodeComment;

typedef struct
{
    char author_id[MAX_USER_ID];
    int id_comment;
    UserVoteAddressComment voters;
} CommentVoting;

//Konstruktor
UserVoteAddressComment CreateVotedUserComment(User *user, int value);

CommentVoting CreateVoteComment(char *author_id, int id_comment);

boolean HasUserVotedComment (CommentVoting vote, User *user);

int findUserVoteComment (CommentVoting vote, User *user);

void upvoteComment (CommentVoting *vote, User *user, ListUser L, ListKomentar C);

void downvoteComment (CommentVoting *vote, User *user, ListUser L, ListKomentar C);

void undovoteComment(CommentVoting *vote, User *user, ListUser L, ListKomentar C);

#endif

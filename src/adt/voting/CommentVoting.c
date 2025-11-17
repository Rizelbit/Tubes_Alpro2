#include <stdio.h>
#include "CommentVoting.h"

//Konstruktor
CommentVoting CreateVoteComment (char post_id[MAX_POST_ID], int idx){
    CommentVoting new_vote;
    strcpy(new_vote.post_id,post_id);
    new_vote.post_id[MAX_POST_ID-1] = '\0';
    new_vote.idx=idx;
    new_vote.upvote=0;
    new_vote.downvote=0;
    return new_vote;
}


//Selektor
const char* GetPostIdComment (const CommentVoting *vote){
    return vote->post_id;
}

int GetIDXComment (CommentVoting vote){
    return vote.idx;
}

int GetUpvoteComment (CommentVoting vote){
    return vote.upvote;
}

int GetDownvoteComment (CommentVoting vote){
    return vote.downvote;
}

//Operasi
void PrintVoteComment (CommentVoting vote){
    printf("Post Id:%s\n",GetPostIdComment(&vote));
    printf("Idx: %d\n", GetIDXComment(vote));
    printf("Upvote: %d\n",GetUpvoteComment(vote));
    printf("Downvote: %d\n",GetDownvoteComment(vote));
}

void UpvoteComment (CommentVoting *vote){
    vote->upvote+=1;
    //AddKarma(GetUserIDFromPostID(vote->post_id))
    //operasi karma user dengan pencocokkan post_id terhadap user_id, post_id harus dimiliki hanya 1 user_id 
}

void DownvoteComment (CommentVoting *vote){
    vote->downvote+=1;
    //ReduceKarma(GetUserIDFromPostID(vote->post_id))
    //operasi karma user dengan pencocokkan post_id terhadap user_id, post_id harus dimiliki hanya 1 user_id 
}

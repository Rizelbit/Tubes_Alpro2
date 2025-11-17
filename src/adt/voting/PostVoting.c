#include <stdio.h>
#include "PostVoting.h"

//Konstruktor
PostVoting CreateVotePost (char post_id[MAX_POST_ID]){
    PostVoting new_vote;
    strcpy(new_vote.post_id,post_id);
    new_vote.post_id[MAX_POST_ID-1] = '\0';
    new_vote.upvote=0;
    new_vote.downvote=0;
    return new_vote;
}


//Selektor
const char* GetPostIdPost (const PostVoting *vote){
    return vote->post_id;
}

int GetUpvotePost (PostVoting vote){
    return vote.upvote;
}

int GetDownvotePost (PostVoting vote){
    return vote.downvote;
}

//Operasi
void PrintVotePost (PostVoting vote){
    printf("Post Id:%s\n",GetPostIdPost(&vote));
    printf("Upvote: %d\n",GetUpvotePost(vote));
    printf("Downvote: %d\n",GetDownvotePost(vote));
}

void UpvotePost (PostVoting *vote){
    vote->upvote+=1;
    //AddKarma(GetUserIDFromPostID(vote->post_id))
    //operasi karma user dengan pencocokkan post_id terhadap user_id, post_id harus dimiliki hanya 1 user_id 
}

void DownvotePost (PostVoting *vote){
    vote->downvote+=1;
    //ReduceKarma(GetUserIDFromPostID(vote->post_id))
    //operasi karma user dengan pencocokkan post_id terhadap user_id, post_id harus dimiliki hanya 1 user_id 
}


#include <stdio.h>
#include "adt/voting/PostVoting.h"

//Konstruktor
PostVoting CreateVotePost (Post *post){
    PostVoting new_vote;
    new_vote.post=post;
    new_vote.upvote=0;
    new_vote.downvote=0;
    return new_vote;
}


//Selektor
const char* GetPostIdPost (const PostVoting *vote){
    return vote->post->post_id;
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


#include <stdio.h>
#include "PostVoting.h"
#include <stdlib.h>

//Konstruktor
UserVoteAddressPost CreateVotedUserPost (User *user, int value){
    UserVoteAddressPost node = malloc(sizeof(UserVoteNodePost));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}

PostVoting CreateVotePost (Post *post){
    PostVoting new_vote;

    new_vote.post=post;
    new_vote.voters=NULL;

    return new_vote;
}


//Selektor
const char* GetPostIdPost (const PostVoting *vote){
    return vote->post->post_id;
}


boolean HasUserVotedPost (PostVoting vote, User *user){
    UserVoteAddressPost p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return true;
        }
        p=p->next;
    }
    return false;
}

int findUserVotePost (PostVoting vote, User *user){
    UserVoteAddressPost p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return p->value;
        }
        p=p->next;
    }
    return 0;
}

void upvotePost (PostVoting *vote, User *user){

    if (vote->post->user==user){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    if (!HasUserVotedPost(*vote, user)){
        UserVoteAddressPost voted_user=CreateVotedUser(user,1);
        if (voted_user==NULL) {
            return;
        }


        vote->post->upvotes+=1;
        vote->post->user->karma+=1;

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressPost p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan upvote pada post %s\n",vote->post->post_id);
    }
    else{
        if (findUserVotePost(*vote, user)==1){
            printf("Anda sudah memberi upvote pada post %s\n", vote->post->post_id);
        }
        else{
            vote->post->downvotes-=1;
            vote->post->upvotes+=1;
            vote->post->user->karma+=2;
            UserVoteAddressPost p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=1;
                    break;
                }   
                p=p->next;
            }
            printf("Vote Anda pada post %s berhasil diubah menjadi upvote\n",vote->post->post_id);
        }
    }

}

void downvotePost (PostVoting *vote, User *user){
    
    if (vote->post->user==user){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    if (!HasUserVotedPost(*vote, user)){
        UserVoteAddressPost voted_user=CreateVotedUser(user,-1);
        if (voted_user == NULL) {
            return;
        }

        vote->post->downvotes+=1;
        vote->post->user->karma-=1;

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressPost p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan downvote pada post %s\n",vote->post->post_id);
    }
    else{
        if (findUserVotePost(*vote, user)==-1){
            printf("Anda sudah memberi downvote pada post %s\n", vote->post->post_id);
        }
        else{
            vote->post->downvotes+=1;
            vote->post->upvotes-=1;
            vote->post->user->karma-=2;
            UserVoteAddressPost p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=-1;
                    break;
                }
                p=p->next;
            }
            printf("Vote Anda pada post %s berhasil diubah menjadi downvote\n",vote->post->post_id);
        }
    }

}

void undovotePost(PostVoting *vote, User *user) {
    if (!HasUserVotedPost(*vote, user)) {
        printf("Anda belum memberikan vote pada post %s\n", vote->post->post_id);
        return;
    }

    UserVoteAddressPost prev=NULL;
    UserVoteAddressPost curr=vote->voters;

    while (curr != NULL && curr->user!=user) {
        prev = curr;
        curr = curr->next;
    }

    if(curr==NULL){
        return;
    }

    if (curr->value==1) {
        vote->post->upvotes-=1;
        vote->post->user->karma-=1;
    } 
    else if (curr->value==-1) {
        vote->post->downvotes-=1;
        vote->post->user->karma+=1;
    }

    if (prev == NULL) {
        vote->voters=curr->next;
    } 
    else {
        prev->next=curr->next;
    }

    free(curr);

    printf("Vote Anda pada post %s berhasil dibatalkan.\n", vote->post->post_id);
}

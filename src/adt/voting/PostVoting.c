#include <stdio.h>
#include "PostVoting.h"
#include <stdlib.h>

//Konstruktor
UserVoteAddressPost CreateVotedUser (User *user, int value){
    UserVoteAddressPost node = malloc(sizeof(UserVoteNodePost));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}

PostVoting CreateVotePost (char* author_id, char* id_post){
    PostVoting new_vote;

    StrCpy(author_id,new_vote.author_id,MAX_USER_ID);
    StrCpy(id_post,new_vote.id_post,POST_ID_MAX_LEN);
    new_vote.voters=NULL;

    return new_vote;
}


//Selektor
const char* GetPostIdPost (const PostVoting *vote){
    return vote->id_post;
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

void upvotePost (PostVoting *vote, User *user, ListUser L, ListPost P){

    if (isStrEqual(vote->author_id,user->user_id)){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    if (!HasUserVotedPost(*vote, user)){
        UserVoteAddressPost voted_user=CreateVotedUser(user,1);
        if (voted_user==NULL) {
            return;
        }

        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma+=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
        new_post.upvotes+=1;
        ListPostSet(P,ListPostFind(P,vote->id_post),new_post);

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
        printf("Anda berhasil memberikan upvote pada post %s\n",vote->id_post);
    }
    else{
        if (findUserVotePost(*vote, user)==1){
            printf("Anda sudah memberi upvote pada post %s\n", vote->id_post);
        }
        else{
            User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
            newData.karma+=2;
            ListUserSet(L,ListUserFind(L,vote->author_id),newData);
            Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
            new_post.upvotes+=1;
            new_post.downvotes-=1;
            SetListKomentar(P,ListPostFind(P,vote->id_post),new_post);


            UserVoteAddressPost p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=1;
                    break;
                }   
                p=p->next;
            }
            printf("Vote Anda pada post %s berhasil diubah menjadi upvote\n",vote->id_post);
        }
    }

}

void downvotePost (PostVoting *vote, User *user, ListUser L, ListPost P){
    
    if (isStrEqual(vote->author_id,user->user_id)){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    if (!HasUserVotedPost(*vote, user)){
        UserVoteAddressPost voted_user=CreateVotedUser(user,-1);
        if (voted_user == NULL) {
            return;
        }

        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma-=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
        new_post.downvotes+=1;
        ListPostSet(P,ListPostFind(P,vote->id_post),new_post);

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
        printf("Anda berhasil memberikan downvote pada post %s\n",vote->id_post);
    }
    else{
        if (findUserVotePost(*vote, user)==-1){
            printf("Anda sudah memberi downvote pada post %s\n", vote->id_post);
        }
        else{
            User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
            newData.karma-=2;
            ListUserSet(L,ListUserFind(L,vote->author_id),newData);
            Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
            new_post.upvotes-=1;
            new_post.downvotes+=1;
            ListPostSet(P,ListPostFind(P,vote->id_post),new_post);
            
            UserVoteAddressPost p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=-1;
                    break;
                }
                p=p->next;
            }
            printf("Vote Anda pada post %s berhasil diubah menjadi downvote\n",vote->id_post);
        }
    }

}

void undovotePost(PostVoting *vote, User *user, ListUser L, ListPost P) {
    if (!HasUserVotedPost(*vote, user)) {
        printf("Anda belum memberikan vote pada post %s\n", vote->id_post);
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
        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma-=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
        new_post.upvotes-=1;
        ListPostSet(P,ListPostFind(P,vote->id_post),new_post);
    } 
    else if (curr->value==-1) {
        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma+=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Post new_post=ListPostGet(P,ListPostFind(P,vote->id_post));
        new_post.downvotes-=1;
        ListPostSet(P,ListPostFind(P,vote->id_post),new_post);
    }

    if (prev == NULL) {
        vote->voters=curr->next;
    } 
    else {
        prev->next=curr->next;
    }

    free(curr);

    printf("Vote Anda pada post %s berhasil dibatalkan.\n", vote->id_post);
}

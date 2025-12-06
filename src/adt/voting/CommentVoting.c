#include <stdio.h>
#include "CommentVoting.h"


//Konstruktor
UserVoteAddressComment CreateVotedUserComment (User *user, int value){
    UserVoteAddressComment node = malloc(sizeof(UserVoteNodeComment));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}


CommentVoting CreateVoteComment (char* author_id, int id_comment){
    CommentVoting new_vote;

    StrCpy(new_vote.author_id, author_id, MAX_USERNAME_LEN);
    new_vote.id_comment = id_comment;
    new_vote.voters = NULL;

    return new_vote;
}

boolean HasUserVotedComment (CommentVoting vote, User *user){
    UserVoteAddressComment p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return true;
        }
        p=p->next;
    }
    return false;
}

int findUserVoteComment (CommentVoting vote, User *user){
    UserVoteAddressComment p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return p->value;
        }
        p=p->next;
    }
    return 0;
}

void upvoteComment (CommentVoting *vote, User *user, ListUser L, ListKomentar C){

    if (isStrEqual(vote->author_id,user->user_id)){
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)){
        UserVoteAddressComment voted_user=CreateVotedUserComment(user,1);
        if (voted_user==NULL) {
            return;
        }

        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma+=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Comment new_comment=GetCommentFromList(C,vote->id_comment);
        new_comment.upvotes+=1;
        SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressComment p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan upvote pada comment %d di Post %s",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
    }
    else{
        if (findUserVoteComment(*vote, user)==1){
            printf("Anda sudah memberi upvote pada comment %d di Post %s",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
        }
        else{
            User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
            newData.karma+=2;
            ListUserSet(L,ListUserFind(L,vote->author_id),newData);
            Comment new_comment=GetCommentFromList(C,vote->id_comment);
            new_comment.upvotes+=1;
            new_comment.downvotes-=1;
            SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);

            UserVoteAddressComment p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=1;
                    break;
                }   
                p=p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi upvote",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
        }
    }

}

void downvoteComment (CommentVoting *vote, User *user, ListUser L, ListKomentar C){
    
    if (isStrEqual(vote->author_id,user->user_id)){
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)){
        UserVoteAddressComment voted_user=CreateVotedUserComment(user,-1);
        if (voted_user == NULL) {
            return;
        }

        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma-=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Comment new_comment=GetCommentFromList(C,vote->id_comment);
        new_comment.downvotes+=1;
        SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressComment p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan downvote pada comment %d di Post %s",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
    }
    else{
        if (findUserVoteComment(*vote, user)==-1){
            printf("Anda sudah memberi downvote pada comment %d di Post %s",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
        }
        else{
            User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
            newData.karma-=2;
            ListUserSet(L,ListUserFind(L,vote->author_id),newData);
            Comment new_comment=GetCommentFromList(C,vote->id_comment);
            new_comment.downvotes+=1;
            new_comment.upvotes-=1;
            SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);

            UserVoteAddressComment p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=-1;
                    break;
                }
                p=p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi downvote",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
        }
    }

}

void undovoteComment(CommentVoting *vote, User *user, ListUser L, ListKomentar C) {
    if (!HasUserVotedComment(*vote, user)) {
        printf("Anda belum memberikan vote pada comment %d di Post %s",vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
        return;
    }

    UserVoteAddressComment prev=NULL;
    UserVoteAddressComment curr=vote->voters;

    while (curr != NULL && curr->user != user) {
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
        Comment new_comment=GetCommentFromList(C,vote->id_comment);
        new_comment.upvotes-=1;
        SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);
    } 
    else if (curr->value==-1) {
        User newData=ListUserGet(L,ListUserFind(L,vote->author_id));
        newData.karma+=1;
        ListUserSet(L,ListUserFind(L,vote->author_id),newData);
        Comment new_comment=GetCommentFromList(C,vote->id_comment);
        new_comment.downvotes-=1;
        SetListKomentar(C,GetIdxComment(C,vote->id_comment),new_comment);
    }

    if (prev == NULL) {
        vote->voters=curr->next;
    } 
    else {
        prev->next=curr->next;
    }

    free(curr);

    printf("Vote Anda pada comment %d %s berhasil dibatalkan.\n", vote->id_comment,GetCommentFromList(C,vote->id_comment).post_id);
}

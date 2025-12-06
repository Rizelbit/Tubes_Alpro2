#include "post_comment_manager.h"
#include <stdio.h>

ListManager ListManagerCreate() {
    ListManager list;
    list.length = 0;
    list.front = NULL;
    list.back = NULL;
    return list;
}

void ListManagerFree(ListManager *list) {
    NodeManager *current = list->front;
    while (current != NULL) {
        NodeManager *temp = current;
        
        DeallocCommentTree(&(temp->tree)); 
        
        current = current->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}


NodeManager *NewNodeManager(char *post_id, CommentTree tree) {
    NodeManager *newNode = (NodeManager *)malloc(sizeof(NodeManager));
    if (newNode != NULL) {
        StrCpy(newNode->post_id,post_id,MANAGER_ID_LEN-1);
        newNode->post_id[MANAGER_ID_LEN - 1] = '\0';
        
        newNode->tree = tree;
        newNode->next = NULL;
        newNode->prev = NULL;
    }
    return newNode;
}


void ListManagerInsert(ListManager *list, char *post_id, CommentTree tree) {
    NodeManager *newNode = NewNodeManager(post_id, tree);
    if (newNode != NULL) {
        if (list->front == NULL) {
            list->front = newNode;
            list->back = newNode;
            newNode->prev = NULL;
        } else {
            list->back->next = newNode;
            newNode->prev = list->back;
            list->back = newNode;
        }
        list->length++;
    }
}


NodeManager *ListManagerFindNode(ListManager list, char *post_id_val) {
    NodeManager *current = list.front;
    while (current != NULL) {
        if (isStrEqual(current->post_id,post_id_val)) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

CommentTree *ListManagerGetTreePointer(ListManager *list, char *post_id_val) {
    NodeManager *node = ListManagerFindNode(*list, post_id_val);
    if (node != NULL) {
        return &(node->tree);
    }
    return NULL;
}

void ListManagerDelete(ListManager *list, char *post_id_val) {
    if (list->front == NULL) return;

    NodeManager *curr = list->front;

    while (curr != NULL) {
        if (isStrEqual(curr->post_id, post_id_val)) {
            DeallocCommentTree(&(curr->tree));

            if (curr == list->front) {
                list->front = curr->next;
                if (list->front != NULL) {
                    list->front->prev = NULL;
                } else {
                    list->back = NULL;
                }
            } else if (curr == list->back) {
                list->back = curr->prev;
                list->back->prev = NULL;
            } else {
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
            }

            free(curr);
            list->length--;
            return;
        }
        curr = curr->next;
    }
}
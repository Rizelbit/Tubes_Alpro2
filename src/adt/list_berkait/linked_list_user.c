#include <stdio.h>
#include "linked_list_user.h"
#include "../mesin_kata/mesinkata.h"

ListUser ListUserCreate() {
    ListUser list;
    list.length = 0;
    list.front = NULL;
    list.back = NULL;
    return list;
}

void ListUserFree(ListUser *list) {
    NodeUser *curr = list->front;
    while (curr != NULL) {
        NodeUser *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

NodeUser *NewNodeUser(ElTypeUser info) {
    NodeUser *node = (NodeUser *)malloc(sizeof(NodeUser));
    if (node != NULL) {
        node->info = info;
        node->next = NULL;
        node->prev = NULL;
    }
    return node;
}

boolean ListUserIsEmpty(ListUser list) {
    return list.length == 0;
}

ElTypeUser ListUserFront(ListUser list) {
    if (list.front == NULL) {
        ElTypeUser dummy = {0};
        return dummy;
    }
    return list.front->info;
}

ElTypeUser ListUserBack(ListUser list) {
    if (list.back == NULL) {
        ElTypeUser dummy = {0};
        return dummy;
    }
    return list.back->info;
}

int ListUserLength(ListUser list) {
    return list.length;
}

ElTypeUser ListUserGet(ListUser list, int index) {
    if (index < 0 || index >= list.length) {
        ElTypeUser dummy = {0};
        return dummy;
    }
    NodeUser *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    return curr->info;
}

void ListUserSet(ListUser list, int index, ElTypeUser value) {
    if (index < 0 || index >= list.length) return;
    NodeUser *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    curr->info = value;
}

void ListUserPushFront(ListUser *list, ElTypeUser value) {
    NodeUser *new_node = NewNodeUser(value);
    if (new_node == NULL) return;
    new_node->next = list->front;
    if (list->front != NULL) list->front->prev = new_node;
    else list->back = new_node;
    list->front = new_node;
    list->length++;
}

void ListUserPopFront(ListUser *list) {
    if (list->length == 0) return;
    NodeUser *front_node = list->front;
    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    } else {
        list->front = front_node->next;
        list->front->prev = NULL;
    }
    free(front_node);
    list->length--;
}

void ListUserPushBack(ListUser *list, ElTypeUser value) {
    NodeUser *new_node = NewNodeUser(value);
    if (new_node == NULL) return;
    new_node->prev = list->back;
    if (list->back != NULL) list->back->next = new_node;
    else list->front = new_node;
    list->back = new_node;
    list->length++;
}

void ListUserPopBack(ListUser *list) {
    if (list->length == 0) return;
    NodeUser *back_node = list->back;
    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    } else {
        list->back = back_node->prev;
        list->back->next = NULL;
    }
    free(back_node);
    list->length--;
}

void ListUserInsert(ListUser *list, int index, ElTypeUser value) {
    if (index < 0 || index > list->length) return;
    if (index == 0) {
        ListUserPushFront(list, value);
        return;
    }
    if (index == list->length) {
        ListUserPushBack(list, value);
        return;
    }
    NodeUser *new_node = NewNodeUser(value);
    if (new_node == NULL) return;
    NodeUser *curr;
    if (index < list->length / 2) {
        curr = list->front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list->back;
        while (index++ < list->length - 1) curr = curr->prev;
    }
    new_node->next = curr;
    new_node->prev = curr->prev;
    curr->prev->next = new_node;
    curr->prev = new_node;
    list->length++;
}

void ListUserRemove(ListUser *list, int index) {
    if (index < 0 || index >= list->length) return;
    if (index == 0) {
        ListUserPopFront(list);
        return;
    }
    if (index == list->length - 1) {
        ListUserPopBack(list);
        return;
    }
    NodeUser *curr;
    if (index < list->length / 2) {
        curr = list->front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list->back;
        while (index++ < list->length - 1) curr = curr->prev;
    }
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    free(curr);
    list->length--;
}

int ListUserFind(ListUser list, char* user_id_val) {
    NodeUser *curr = list.front;
    int index = 0;
    while (curr != NULL) {
        if (isStrEqual(curr->info.user_id, user_id_val)) return index;
        curr = curr->next;
        index++;
    }
    return -1;
}

User* ListUserGetPointer(ListUser *list, char *user_id_val) {
    NodeUser *curr = list->front;

    while (curr != NULL) {
        if (isStrEqual(curr->info.user_id, user_id_val)) {
            return &(curr->info);
        }
        curr = curr->next;
    }
    return NULL;
}

NodeUser* ListUserFindNodeByUsername(ListUser list, char* username) {
    NodeUser *curr = list.front;

    while (curr != NULL) {
        if (isStrEqual(curr->info.username, username)) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void ListUserPrint(ListUser list) {
    NodeUser *curr = list.front;
    printf("[");
    while (curr != NULL) {
        printf("%s", curr->info.username);
        curr = curr->next;
        if (curr != NULL) printf(", ");
    }
    printf("]\n");
}

ListUser ListUserConcat(ListUser l1, ListUser l2) {
    ListUser l3 = ListUserCreate();
    NodeUser *p = l1.front;
    while (p != NULL) {
        ListUserPushBack(&l3, p->info);
        p = p->next;
    }
    p = l2.front;
    while (p != NULL) {
        ListUserPushBack(&l3, p->info);
        p = p->next;
    }
    return l3;
}
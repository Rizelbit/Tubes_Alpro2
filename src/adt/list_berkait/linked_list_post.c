#include <stdio.h>
#include "linked_list_post.h"
#include "../mesin_kata/mesinkata.h"

ListPost ListPostCreate() {
    ListPost list;
    list.length = 0;
    list.front = NULL;
    list.back = NULL;
    return list;
}

void ListPostFree(ListPost *list) {
    NodePost *curr = list->front;
    while (curr != NULL) {
        NodePost *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

NodePost *NewNodePost(ElTypePost info) {
    NodePost *node = (NodePost *)malloc(sizeof(NodePost));
    if (node != NULL) {
        node->info = info;
        node->next = NULL;
        node->prev = NULL;
    }
    return node;
}

boolean ListPostIsEmpty(ListPost list) {
    return list.length == 0;
}

ElTypePost ListPostFront(ListPost list) {
    if (list.front == NULL) {
        ElTypePost dummy = {0}; 
        return dummy;
    }
    return list.front->info;
}

ElTypePost ListPostBack(ListPost list) {
    if (list.back == NULL) {
        ElTypePost dummy = {0};
        return dummy;
    }
    return list.back->info;
}

int ListPostLength(ListPost list) {
    return list.length;
}

ElTypePost ListPostGet(ListPost list, int index) {
    if (index < 0 || index >= list.length) {
        ElTypePost dummy = {0};
        return dummy;
    }

    NodePost *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    return curr->info;
}

void ListPostSet(ListPost list, int index, ElTypePost value) {
    if (index < 0 || index >= list.length) return;

    NodePost *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    curr->info = value;
}

void ListPostPushFront(ListPost *list, ElTypePost value) {
    NodePost *new_node = NewNodePost(value);
    if (new_node == NULL) return;

    new_node->next = list->front;
    if (list->front != NULL) list->front->prev = new_node;
    else list->back = new_node;

    list->front = new_node;
    list->length++;
}

void ListPostPopFront(ListPost *list) {
    if (list->length == 0) return;

    NodePost *front_node = list->front;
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

void ListPostPushBack(ListPost *list, ElTypePost value) {
    NodePost *new_node = NewNodePost(value);
    if (new_node == NULL) return;

    new_node->prev = list->back;
    if (list->back != NULL) list->back->next = new_node;
    else list->front = new_node;

    list->back = new_node;
    list->length++;
}

void ListPostPopBack(ListPost *list) {
    if (list->length == 0) return;

    NodePost *back_node = list->back;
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

void ListPostInsert(ListPost *list, int index, ElTypePost value) {
    if (index < 0 || index > list->length) return;

    if (index == 0) {
        ListPostPushFront(list, value);
        return;
    }
    if (index == list->length) {
        ListPostPushBack(list, value);
        return;
    }

    NodePost *new_node = NewNodePost(value);
    if (new_node == NULL) return;

    NodePost *curr;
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

void ListPostRemove(ListPost *list, int index) {
    if (index < 0 || index >= list->length) return;

    if (index == 0) {
        ListPostPopFront(list);
        return;
    }
    if (index == list->length - 1) {
        ListPostPopBack(list);
        return;
    }

    NodePost *curr;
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

int ListPostFind(ListPost list, char* post_id_val) {
    NodePost *curr = list.front;
    int index = 0;
    while (curr != NULL) {
        if (isStrEqual(curr->info.post_id, post_id_val)) return index;
        curr = curr->next;
        index++;
    }
    return -1;
}

void ListPostPrint(ListPost list) {
    NodePost *curr = list.front;
    printf("[");
    while (curr != NULL) {
        printf("%s", curr->info.title);
        curr = curr->next;
        if (curr != NULL) printf(", ");
    }
    printf("]\n");
}

ListPost ListPostConcat(ListPost l1, ListPost l2) {
    ListPost l3 = ListPostCreate();
    NodePost *p = l1.front;
    while (p != NULL) {
        ListPostPushBack(&l3, p->info);
        p = p->next;
    }
    p = l2.front;
    while (p != NULL) {
        ListPostPushBack(&l3, p->info);
        p = p->next;
    }
    return l3;
}
#include "linkedlist.h"
#include <stdio.h>

LinkedList LinkedListCreate() {
    LinkedList list;
    list.length = 0;
    list.front = NULL;
    list.back = NULL;
    return list;
}

void LinkedListFree(LinkedList *list) {
    Node *curr = list->front;
    while (curr != NULL) {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

Node *NewNode(int info) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node != NULL) {
        node->info = info;
        node->next = NULL;
        node->prev = NULL;
    }
    return node;
}

boolean LinkedListIsEmpty(LinkedList list) {
    return list.length == 0;
}

int LinkedListFront(LinkedList list) {
    if (list.front == NULL) return 0;
    return list.front->info;
}

int LinkedListBack(LinkedList list) {
    if (list.back == NULL) return 0;
    return list.back->info;
}

int LinkedListLength(LinkedList list) {
    return list.length;
}

int LinkedListGet(LinkedList list, int index) {
    if (index < 0 || index >= list.length) return 0;

    Node *curr;

    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    }
    else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }

    return curr->info;
}

int *LinkedListGetPtr(LinkedList list, int index) {
    if (index < 0 || index >= list.length) return NULL;

    Node *curr;

    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    }
    else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }

    return &(curr->info);
}

void LinkedListSet(LinkedList list, int index, int value) {
    if (index < 0 || index >= list.length) return;

    Node *curr;

    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    }
    else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }

    curr->info = value;
}

void LinkedListPushFront(LinkedList *list, int value) {
    Node *new_node = NewNode(value);
    if (new_node == NULL) return;

    new_node->next = list->front;

    if (list->front != NULL) list->front->prev = new_node;
    else list->back = new_node;  

    list->front = new_node;
    list->length++;
}

void LinkedListPopFront(LinkedList *list) {
    if (list->length == 0) return;

    Node *front_node = list->front;

    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    }
    else {
        list->front = front_node->next;
        list->front->prev = NULL;
    }

    free(front_node);
    list->length--;
}

void LinkedListPushBack(LinkedList *list, int value) {
    Node *new_node = NewNode(value);
    if (new_node == NULL) return;

    new_node->prev = list->back;

    if (list->back != NULL) list->back->next = new_node;
    else list->front = new_node; 

    list->back = new_node;
    list->length++;
}

void LinkedListPopBack(LinkedList *list) {
    if (list->length == 0) return;

    Node *back_node = list->back;

    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    }
    else {
        list->back = back_node->prev;
        list->back->next = NULL;
    }

    free(back_node);
    list->length--;
}

void LinkedListInsert(LinkedList *list, int index, int value) {
    if (index < 0 || index > list->length) return;

    if (index == 0) {
        LinkedListPushFront(list, value);
        return;
    }

    if (index == list->length) {
        LinkedListPushBack(list, value);
        return;
    }

    Node *new_node = NewNode(value);
    if (new_node == NULL) return;

    Node *curr;

    if (index < list->length / 2) {
        curr = list->front;
        while (index-- > 0) curr = curr->next;
    }
    else {
        curr = list->back;
        while (index++ < list->length - 1) curr = curr->prev;
    }

    new_node->next = curr;
    new_node->prev = curr->prev;

    curr->prev->next = new_node;
    curr->prev = new_node;

    list->length++;
}

void LinkedListRemove(LinkedList *list, int index) {
    if (index < 0 || index >= list->length) return;

    if (index == 0) {
        LinkedListPopFront(list);
        return;
    }

    if (index == list->length - 1) {
        LinkedListPopBack(list);
        return;
    }

    Node *curr;

    if (index < list->length / 2) {
        curr = list->front;
        while (index-- > 0) curr = curr->next;
    }
    else {
        curr = list->back;
        while (index++ < list->length - 1) curr = curr->prev;
    }

    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;

    free(curr);
    list->length--;
}

int LinkedListFindFirst(LinkedList list, int value) {
    Node *curr = list.front;
    int index = 0;

    while (curr != NULL) {
        if (curr->info == value) return index;
        curr = curr->next;
        index++;
    }

    return -1;
}

int LinkedListFindLast(LinkedList list, int value) {
    Node *curr = list.back;
    int index = list.length - 1;

    while (curr != NULL) {
        if (curr->info == value) return index;
        curr = curr->prev;
        index--;
    }

    return -1;
}

void LinkedListPrint(LinkedList list) {
    Node *curr = list.front;
    printf("[");
    while (curr != NULL) {
        printf("%d", curr->info);
        curr = curr->next;
        if (curr != NULL) printf(", ");
    }
    printf("]\n");
}

#include <stdio.h>
#include "linked_list_subgroddit.h"
#include "../mesin_kata/mesinkata.h"

ListSubgroddit ListSubgrodditCreate() {
    ListSubgroddit list;
    list.length = 0;
    list.front = NULL;
    list.back = NULL;
    return list;
}

void ListSubgrodditFree(ListSubgroddit *list) {
    NodeSubgroddit *curr = list->front;
    while (curr != NULL) {
        NodeSubgroddit *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

NodeSubgroddit *NewNodeSubgroddit(ElTypeSubgroddit info) {
    NodeSubgroddit *node = (NodeSubgroddit *)malloc(sizeof(NodeSubgroddit));
    if (node != NULL) {
        node->info = info;
        node->next = NULL;
        node->prev = NULL;
    }
    return node;
}

boolean ListSubgrodditIsEmpty(ListSubgroddit list) {
    return list.length == 0;
}

ElTypeSubgroddit ListSubgrodditFront(ListSubgroddit list) {
    if (list.front == NULL) {
        ElTypeSubgroddit dummy = {0};
        return dummy;
    }
    return list.front->info;
}

ElTypeSubgroddit ListSubgrodditBack(ListSubgroddit list) {
    if (list.back == NULL) {
        ElTypeSubgroddit dummy = {0};
        return dummy;
    }
    return list.back->info;
}

int ListSubgrodditLength(ListSubgroddit list) {
    return list.length;
}

ElTypeSubgroddit ListSubgrodditGet(ListSubgroddit list, int index) {
    if (index < 0 || index >= list.length) {
        ElTypeSubgroddit dummy = {0};
        return dummy;
    }
    NodeSubgroddit *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    return curr->info;
}

void ListSubgrodditSet(ListSubgroddit list, int index, ElTypeSubgroddit value) {
    if (index < 0 || index >= list.length) return;
    NodeSubgroddit *curr;
    if (index < list.length / 2) {
        curr = list.front;
        while (index-- > 0) curr = curr->next;
    } else {
        curr = list.back;
        while (index++ < list.length - 1) curr = curr->prev;
    }
    curr->info = value;
}

void ListSubgrodditPushFront(ListSubgroddit *list, ElTypeSubgroddit value) {
    NodeSubgroddit *new_node = NewNodeSubgroddit(value);
    if (new_node == NULL) return;
    new_node->next = list->front;
    if (list->front != NULL) list->front->prev = new_node;
    else list->back = new_node;
    list->front = new_node;
    list->length++;
}

void ListSubgrodditPopFront(ListSubgroddit *list) {
    if (list->length == 0) return;
    NodeSubgroddit *front_node = list->front;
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

void ListSubgrodditPushBack(ListSubgroddit *list, ElTypeSubgroddit value) {
    NodeSubgroddit *new_node = NewNodeSubgroddit(value);
    if (new_node == NULL) return;
    new_node->prev = list->back;
    if (list->back != NULL) list->back->next = new_node;
    else list->front = new_node;
    list->back = new_node;
    list->length++;
}

void ListSubgrodditPopBack(ListSubgroddit *list) {
    if (list->length == 0) return;
    NodeSubgroddit *back_node = list->back;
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

void ListSubgrodditInsert(ListSubgroddit *list, int index, ElTypeSubgroddit value) {
    if (index < 0 || index > list->length) return;
    if (index == 0) {
        ListSubgrodditPushFront(list, value);
        return;
    }
    if (index == list->length) {
        ListSubgrodditPushBack(list, value);
        return;
    }
    NodeSubgroddit *new_node = NewNodeSubgroddit(value);
    if (new_node == NULL) return;
    NodeSubgroddit *curr;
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

void ListSubgrodditRemove(ListSubgroddit *list, int index) {
    if (index < 0 || index >= list->length) return;
    if (index == 0) {
        ListSubgrodditPopFront(list);
        return;
    }
    if (index == list->length - 1) {
        ListSubgrodditPopBack(list);
        return;
    }
    NodeSubgroddit *curr;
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

int ListSubgrodditFind(ListSubgroddit list, char* name_val) {
    NodeSubgroddit *curr = list.front;
    int index = 0;
    while (curr != NULL) {
        if (isStrEqual(curr->info.name, name_val)) return index;
        curr = curr->next;
        index++;
    }
    return -1;
}

/* Fungsi Helper untuk mengambil pointer Node langsung */
NodeSubgroddit* ListSubgrodditFindNode(ListSubgroddit list, char* name_val) {
    NodeSubgroddit *curr = list.front;
    while (curr != NULL) {
        /* Cek juga ID subgroddit jika Nama tidak unik, tapi spesifikasi bilang Nama Unik */
        if (isStrEqual(curr->info.subgroddit_id, name_val) || isStrEqual(curr->info.name, name_val)) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void ListSubgrodditPrint(ListSubgroddit list) {
    NodeSubgroddit *curr = list.front;
    printf("[");
    while (curr != NULL) {
        printf("%s", curr->info.name);
        curr = curr->next;
        if (curr != NULL) printf(", ");
    }
    printf("]\n");
}

ListSubgroddit ListSubgrodditConcat(ListSubgroddit l1, ListSubgroddit l2) {
    ListSubgroddit l3 = ListSubgrodditCreate();
    NodeSubgroddit *p = l1.front;
    while (p != NULL) {
        ListSubgrodditPushBack(&l3, p->info);
        p = p->next;
    }
    p = l2.front;
    while (p != NULL) {
        ListSubgrodditPushBack(&l3, p->info);
        p = p->next;
    }
    return l3;
}
#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include "../boolean.h"
#include "linked_list_tree.h"

typedef struct nodeChild* AddressChild;
typedef AddressChild ListChild;
typedef int ElType;
typedef struct treeNode* Tree;
typedef struct treeNode{
    ElType root;
    ListChild child;
} TreeNode;

#define ROOT(p) (p)->root
#define CHILD(p) (p)->child

Tree newTree(ElType val, ListChild child);

void CreateTree(ElType val, ListChild child, Tree *t);

void deallocTree(Tree *t);

boolean isTreeEmpty(Tree t);

boolean isChildEmpty(Tree t);

void setTreeElmt(Tree *t, int idx, ElType val);

int indexTreeOf(Tree t, ElType val);

void insertTreeFirst(Tree *t, ElType val);

void insertTreeLast(Tree *t, ElType val);

void insertTreeAt(Tree *t, ElType val, int idx);

void deleteTreeFirst(Tree *t);

void deleteTreeLast(Tree *t);

void deleteTreeAt(Tree *t, int idx);

int lengthTreeChild(Tree t);

#endif
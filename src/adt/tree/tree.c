#include "tree.h"

Tree newTree(ElType x, ListChild child){
    Tree t = malloc(sizeof(TreeNode));
    ROOT(t) = x;
    CHILD(t) = child;
    return t;
}

void CreateTree(ElType x, ListChild child, Tree *t){
    *t = malloc(sizeof(TreeNode));
    ROOT(*t) = x;
    CHILD(*t) = child;
}

void deallocTreeNode(Tree *t){
    if (t == NULL) return NULL;
    ListChild c = CHILD(*t);
    while (!isEmptyChild(c)){
        deleteFirstChild(&c);
    }
    free(*t);
}

boolean isTreeEmpty(Tree t){
    return t == NULL;
}

boolean isChildEmpty(Tree t){
    return CHILD(t) == NULL;
}

void setTreeElmt(Tree *t, int idx, ElType val){
    setElmtChild(CHILD(*t), idx, val);
}

int indexTreeOf(Tree t, ElType val){
    return indexOfChild(CHILD(t), val);
}

void insertTreeFirst(Tree *t, ElType val){
    insertFirstChild(CHILD(*t), val);
}

void insertTreelast(Tree *t, ElType val){
    insertLastChild(CHILD(*t), val);
}

void insertTreeAt(Tree *t, ElType val, int idx){
    insertAtChild(CHILD(*t), val, idx);
}

void deleteTreeFirst(Tree *t){
    deleteFirstChild(CHILD(*t));
}

void deleteTreeLast(Tree *t){
    deleteLastChild(CHILD(*t));
}

void deleteTreeAt(Tree *t, int idx){
    deleteAtChild(CHILD(*t), idx);
}

int lengthTreeChild(Tree t){
    lengthChild(CHILD(t));
}
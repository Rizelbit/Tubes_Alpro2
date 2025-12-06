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

void deallocTree(Tree *t){
    if (t == NULL) return;
    ListChild c = CHILD(*t);
    while (c != NULL){
        AddressChild temp = NEXT(c);
        deallocTree(&INFO(c));
        free(c);
        c = temp;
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
    setElmtChild(&CHILD(*t), idx, val);
}

int indexTreeOf(Tree t, ElType val){
    return indexOfChild(CHILD(t), val);
}

void insertTreeFirst(Tree *t, ElType val){
    Tree c = newTree(val, NULL);
    insertFirstChild(&CHILD(*t), c);
}

void insertTreeLast(Tree *t, ElType val){
    Tree c = newTree(val, NULL);
    insertLastChild(&CHILD(*t), c);
}

void insertTreeAt(Tree *t, ElType val, int idx){
    Tree c = newTree(val, NULL);
    insertAtChild(&CHILD(*t), c, idx);
}

void deleteTreeFirst(Tree *t){
    AddressChild temp = NEXT(CHILD(*t));
    deallocTree(&INFO(CHILD(*t)));
    CHILD(*t) = temp;
}

void deleteTreeLast(Tree *t){
    if (NEXT(CHILD(*t)) == NULL){
        deleteTreeFirst(t);
    }
    else{
        AddressChild prev = CHILD(*t);
        AddressChild p = NULL;
        while (NEXT(p) != NULL){
            prev = p;
            p = NEXT(p);
        }
        NEXT(prev) = NULL;
        deallocTree(&INFO(p));
    }
}

void deleteTreeAt(Tree *t, int idx){
    if (idx == 0){
        deleteTreeFirst(t);
    }
    else{
        AddressChild prev = CHILD(*t);
        int i = 0;
        while (prev != NULL && i < idx - 1){
            prev = NEXT(prev);
            i++;
        }
        AddressChild p = NEXT(prev);
        NEXT(prev) = NEXT(p);
        deallocTree(&INFO(p));
    }
}

int lengthTreeChild(Tree t){
    return lengthChild(CHILD(t));
}
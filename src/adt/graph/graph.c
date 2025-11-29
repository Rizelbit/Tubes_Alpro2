#include "../graph/graph.h"

AdrNode NewGraphNode(int x) {
    AdrNode p = (AdrNode) malloc(sizeof(Node));
    if (p != NIL) {
        p->id = x;
        p->nPred = 0;
        p->trail = NIL;
        p->next = NIL;
    }
    return p;
}

void DeallocGraphNode(AdrNode p) {
    free(p);
}

AdrSuccNode NewSuccNode(AdrNode pn) {
    AdrSuccNode p = (AdrSuccNode) malloc(sizeof(SuccNode));
    if (p != NIL) {
        p->succ = pn;
        p->next = NIL;
    }
    return p;
}

void DeallocSuccNode(AdrSuccNode p) {
    free(p);
}

void CreateGraph(int x, Graph *g) {
    AdrNode p = newGraphNode(x);
    g->first = p;
}

AdrNode SearchNode(Graph g, int x) {
    AdrNode p = g.first;
    while (p != NIL) {
        if (p->id == x) return p;
        p = p->next;
    }
    return NIL;
}

AdrSuccNode SearchEdge(Graph g, int prec, int succ) {
    AdrNode p = SearchNode(g, prec);
    AdrNode q = SearchNode(g, succ);
    if (p == NIL || q == NIL) return NIL;

    AdrSuccNode t = p->trail;
    while (t != NIL) {
        if (t->succ == q) return t;
        t = t->next;
    }
    return NIL;
}

void InsertNode(Graph *g, int x, AdrNode *pn) {
    AdrNode newN = newGraphNode(x);
    *pn = newN;

    if (newN == NIL) return;

    if (g->first == NIL) {
        g->first = newN;
        return;
    }

    AdrNode p = g->first;
    AdrNode prev = NIL;

    while (p != NIL && p->id < x) {
        prev = p;
        p = p->next;
    }

    newN->next = p;

    if (prev == NIL) {
        g->first = newN; 
    }
    else {
        prev->next = newN; 
    }
}

void InsertEdge(Graph *g, int prec, int succ) {
    AdrNode pPrec = SearchNode(*g, prec);
    AdrNode pSucc = SearchNode(*g, succ);

    if (pPrec == NIL) InsertNode(g, prec, &pPrec);
    if (pSucc == NIL) InsertNode(g, succ, &pSucc);

    if (SearchEdge(*g, prec, succ) != NIL) return;

    AdrSuccNode newS = NewSuccNode(pSucc);

    newS->next = pPrec->trail;
    pPrec->trail = newS;

    pSucc->nPred++;
}

void DeleteNode(Graph *g, int x) {
    AdrNode p = g->first;
    AdrNode prev = NIL;

    while (p != NIL && p->id != x) {
        prev = p;
        p = p->next;
    }
    if (p == NIL) return;  

    AdrNode q = g->first;
    while (q != NIL) {
        AdrSuccNode t = q->trail;
        AdrSuccNode tprev = NIL;

        while (t != NIL) {
            if (t->succ == p) {
                if (tprev == NIL) q->trail = t->next;
                else tprev->next = t->next;

                DeallocSuccNode(t);
                p->nPred--; 
                break;
            }
            tprev = t;
            t = t->next;
        }
        q = q->next;
    }

    AdrSuccNode t = p->trail;
    while (t != NIL) {
        AdrSuccNode nextT = t->next;
        t->succ->nPred--;   
        DeallocSuccNode(t);
        t = nextT;
    }

    if (prev == NIL) g->first = p->next;
    else prev->next = p->next;

    DeallocGraphNode(p);
}

#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>

#define NIL NULL

typedef struct GraphNode *AdrNode;
typedef struct SuccNode *AdrSuccNode;

typedef struct GraphNode {
    int id;            
    int nPred;          
    AdrSuccNode trail;  
    AdrNode next;       
} Node;

typedef struct SuccNode {
    AdrNode succ;      
    AdrSuccNode next;   
} SuccNode;

typedef struct {
    AdrNode first;      
} Graph;


AdrNode NewGraphNode(int x);
void DeallocGraphNode(AdrNode p);

AdrSuccNode NewSuccNode(AdrNode pn);
void DeallocSuccNode(AdrSuccNode p);

void CreateGraph(int x, Graph *g);

AdrNode SearchNode(Graph g, int x);
AdrSuccNode SearchEdge(Graph g, int prec, int succ);

void InsertNode(Graph *g, int x, AdrNode *pn);
void InsertEdge(Graph *g, int prec, int succ);
void DeleteNode(Graph *g, int x);

#endif

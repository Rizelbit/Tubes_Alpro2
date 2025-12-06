#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include "../boolean.h"  

#define Nil -1
#define MaxEl 100

typedef int infotype;
typedef int address; 

typedef struct {
    infotype T[MaxEl];  
    address TOP;      
} Stack;

#define Top(S) (S).TOP
#define InfoTop(S) (S).T[(S).TOP]

/* Function  */
void stack_CreateEmpty(Stack *S);
boolean stack_IsEmpty(Stack S);
boolean stack_IsFull(Stack S);
void stack_Push(Stack *S, infotype X);
void stack_Pop(Stack *S, infotype *X);
void stack_displayStack(Stack S);

#endif
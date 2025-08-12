#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 1000

typedef struct {
    int data[MAX];
    int top;
} Stack;

void stackInit(Stack* s) {
    s->top = -1;
}

bool stackIsEmpty(Stack* s) {
    return s->top == -1;
}

void stackPush(Stack* s, int val) {
    s->data[++(s->top)] = val;
}

int stackPop(Stack* s) {
    return s->data[(s->top)--];
}

int stackPeek(Stack* s) {
    return s->data[s->top];
}

typedef struct {
    Stack in;
    Stack out;
} MyQueue;

MyQueue* myQueueCreate() {
    MyQueue* obj = (MyQueue*)malloc(sizeof(MyQueue));
    stackInit(&obj->in);
    stackInit(&obj->out);
    return obj;
}

void myQueuePush(MyQueue* obj, int x) {
    stackPush(&obj->in, x);
}

int myQueuePop(MyQueue* obj) {
    if (stackIsEmpty(&obj->out)) {
        while (!stackIsEmpty(&obj->in)) {
            stackPush(&obj->out, stackPop(&obj->in));
        }
    }
    return stackPop(&obj->out);
}

int myQueuePeek(MyQueue* obj) {
    if (stackIsEmpty(&obj->out)) {
        while (!stackIsEmpty(&obj->in)) {
            stackPush(&obj->out, stackPop(&obj->in));
        }
    }
    return stackPeek(&obj->out);
}

bool myQueueEmpty(MyQueue* obj) {
    return stackIsEmpty(&obj->in) && stackIsEmpty(&obj->out);
}

void myQueueFree(MyQueue* obj) {
    free(obj);
}

int main() {
    MyQueue* q = myQueueCreate();

    myQueuePush(q, 10);
    myQueuePush(q, 20);
    myQueuePush(q, 30);

    printf("Peek: %d\n", myQueuePeek(q));
    printf("Pop: %d\n", myQueuePop(q));
    printf("Pop: %d\n", myQueuePop(q));

    myQueuePush(q, 40);
    printf("Peek: %d\n", myQueuePeek(q));
    printf("Pop: %d\n", myQueuePop(q));
    printf("Pop: %d\n", myQueuePop(q));

    printf("Empty? %s\n", myQueueEmpty(q) ? "Yes" : "No");

    myQueueFree(q);
    return 0;
}

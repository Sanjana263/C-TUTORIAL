#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 10
#define N 3

int stack[SIZE];
int top[N];
int next[SIZE];
int freeIndex;
void initStacks() {
    for (int i = 0; i < N; i++) {
        top[i] = -1;
    }
    for (int i = 0; i < SIZE - 1; i++) {
        next[i] = i + 1;
    }
    next[SIZE - 1] = -1;
    freeIndex = 0;
}

bool isFull() {
    return freeIndex == -1;
}

bool isEmpty(int sn) {
    return top[sn] == -1;
}

void push(int sn, int value) {
    if (isFull()) {
        printf("Stack Overflow!\n");
        return;
    }
    int i = freeIndex;
    freeIndex = next[i];
    stack[i] = value;
    next[i] = top[sn];
    top[sn] = i;
}

int pop(int sn) {
    if (isEmpty(sn)) {
        printf("Stack Underflow!\n");
        return -1;
    }
    int i = top[sn];
    top[sn] = next[i];
    next[i] = freeIndex;
    freeIndex = i;
    return stack[i];
}

int main() {
    initStacks();

    push(0, 10);
    push(0, 20);
    push(1, 30);
    push(2, 40);
    push(1, 50);

    printf("Pop from stack 0: %d\n", pop(0));
    printf("Pop from stack 1: %d\n", pop(1));
    printf("Pop from stack 2: %d\n", pop(2));

    push(2, 60);
    printf("Pop from stack 2: %d\n", pop(2));

    return 0;
}

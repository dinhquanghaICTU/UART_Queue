#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdint.h>
#include <stddef.h>

#define MAX_LIST_SIZE 50
#define MAX_DATA_SIZE 32

typedef struct {
    char data[MAX_DATA_SIZE];
    int used;
} Node;

typedef struct {
    Node nodes[MAX_LIST_SIZE];
    int head;
    int tail;
    int size;
} LinkedList;

static inline void mem_copy(void *dest, void *src, size_t n) {
    char *d = (char *)dest;
    char *s = (char *)src;
    for(size_t i = 0; i < n; i++)
        d[i] = s[i];
}

void initList(LinkedList *list) {
    list->head = 0;
    list->tail = 0;
    list->size = 0;
    for(int i = 0; i < MAX_LIST_SIZE; i++)
        list->nodes[i].used = 0;
}

int addTail(LinkedList *list, void *data, size_t dataSize) {
    if(list->size >= MAX_LIST_SIZE || dataSize > MAX_DATA_SIZE)
        return -1;
    int index = list->tail;
    mem_copy(list->nodes[index].data, data, dataSize);
    list->nodes[index].used = 1;
    list->tail = (list->tail + 1) % MAX_LIST_SIZE;
    list->size++;
    return 0;
}

void printList(LinkedList *list, void (*printFunc)(void *)) {
    int idx = list->head;
    for(int i = 0; i < list->size; i++) {
        printFunc(list->nodes[idx].data);
        idx = (idx + 1) % MAX_LIST_SIZE;
    }
}

void freeList(LinkedList *list) {
    for(int i = 0; i < MAX_LIST_SIZE; i++)
        list->nodes[i].used = 0;
    list->head = 0;
    list->tail = 0;
    list->size = 0;
}

typedef LinkedList Queue;

void initQueue(Queue *q) {
    initList(q);
}

int isEmptyQueue(Queue *q) {
    return (q->size == 0);
}

int enqueue(Queue *q, void *data, size_t dataSize) {
    return addTail(q, data, dataSize);
}

void *dequeue(Queue *q) {
    if(isEmptyQueue(q))
        return NULL;
    Node *node = &q->nodes[q->head];
    q->head = (q->head + 1) % MAX_LIST_SIZE;
    q->size--;
    return node->data;
}

void *peekQueue(Queue *q) {
    if(isEmptyQueue(q))
        return NULL;
    return q->nodes[q->head].data;
}

void freeQueue(Queue *q) {
    freeList(q);
}

#endif

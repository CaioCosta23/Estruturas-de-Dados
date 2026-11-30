#include <stdio.h>
#include <stdlib.h>

#include "../include/node.h"

//typedef int (*fptrCompare)(void*, void*);
typedef void (*fptrFree)(void*);

struct Node {
    void *data, *next;
    fptrFree destroy;
    //fptrCompare compare;
};

Node *nodeConstruct() {
    Node *node = NULL;

    node = (Node*)malloc(sizeof(Node));

    if(node == NULL) {
        printf("Error! Dynamically allocation of memory for node, fail.\n");
        exit(1);
    }

    node->data = NULL;
    node->next = NULL;
    node->destroy = NULL;
    //node->compare = NULL;

    return node;
}

void *nodeGetValue(Node *node) {
    return node->data;
}

int nodeCompare(Node *node1, Node *node2, int (*compare)(void*, void*)) {
    return compare(node1->data, node2->data);
}

void nodeDestroy(Node *node) {
    if (node != NULL) {
        if (node->data != NULL) {
            node->destroy(node->data);
        }
        node->next = NULL;

        free(node);

        node = NULL;
    }
}


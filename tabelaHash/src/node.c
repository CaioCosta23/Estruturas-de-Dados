#include <stdio.h>
#include <stdlib.h>

#include "../include/node.h"

struct Node {
    void *data;
    Node *next;
    fptrFree destroy;
    fptrCompare compare;
};

Node *nodeConstruct(void *data, Node *next, fptrFree freeFunction, fptrCompare compare) {
    Node *node = NULL;

    node = (Node*)malloc(sizeof(Node));

    if(node == NULL) {
        printf("Error! Dynamically allocation of memory for node, fail.\n");
        exit(1);
    }

    node->data = data;
    node->next = next;
    node->destroy = freeFunction;
    node->compare = compare;

    return node;
}

void *nodeGetValue(Node *node) {
    return node->data;
}

Node *nodeGetNext(Node *node) {
    return node->next;
}

void nodeSetNext(Node *node, Node *newNext) {
    node->next = newNext;
}

fptrFree nodeGetFunctionPointerFree(Node *node) {
    return node->destroy;
}

short int nodeCompare(Node *node1, Node *node2) {
    // Qualquer uma das duas linhas poderia ser usada para comparação de valores dos nós;
    return node1->compare(node1->data, node2->data);
    // return node1->compare(node1->data, node2->data);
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


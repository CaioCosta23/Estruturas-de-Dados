#include <stdio.h>
#include <stdlib.h>

#include "../include/node.h"

struct Node {
    void *data;
    Node *previous, *next;
    fptrFree destroy;
    fptrCompare compare;
};

Node *nodeConstruct(void *data, Node *previous, Node *next, fptrFree freeFunction, fptrCompare compare) {
    Node *node = NULL;

    node = (Node*)malloc(sizeof(Node));

    if(node == NULL) {
        printf("Error! Dynamically allocation of memory for node, fail.\n");
        exit(1);
    }

    node->data = data;
    node->previous = previous;
    node->next = next;
    node->destroy = freeFunction;
    node->compare = compare;

    return node;
}

void *nodeGetValue(Node *node) {
    return node->data;
}

Node *nodeGetPrevious(Node *node) {
    return node->previous;
}

Node *nodeGetNext(Node *node) {
    return node->next;
}

void nodeSetPrevious(Node *node, Node *newPreviousNode) {
    node->previous = newPreviousNode;
}

void nodeSetNext(Node *node, Node *newNextNode) {
    node->next = newNextNode;
}

fptrFree nodeGetFunctionPointerFree(Node *node) {
    return node->destroy;
}

int nodeCompare(Node *node1, Node *node2) {
    // Qualquer uma das duas linhas poderia ser usada para comparação de valores dos nós;
    return node1->compare(node1->data, node2->data);
    // return node2->compare(node1->data, node2->data);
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


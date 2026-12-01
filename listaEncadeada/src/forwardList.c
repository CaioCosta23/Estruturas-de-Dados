#include <stdio.h>
#include <stdlib.h>

#include "../include/forwardList.h"

struct ForwardList {
    Node *head;
    unsigned int size;
};

/**
 * @brief Insert an node forward list;
 * 
 * @param currentNode 
 * @param index 
 * @param data 
 * @param nextNode 
 * @param freeFunction 
 * @param compareFunction 
 * @return Node* 
 */
static Node *recursiveInsertForwardList(Node *headNode, unsigned int index, void *data,  Node *nextNode, fptrFree freeFunction, fptrCompare compareFunction) {
    if (index == 0)
        return nodeConstruct(data, nextNode, freeFunction, compareFunction);

    if (headNode == NULL)
        return NULL;
        
    Node *newNextNode;

    newNextNode = recursiveInsertForwardList(nextNode, (index - 1), data, nodeGetNext(nextNode), freeFunction, compareFunction);
    
    nodeDestroy(headNode);

    return nodeConstruct(nodeGetValue(headNode), newNextNode,nodeGetFunctionPointerFree(headNode), nodeGetFunctionPointerCompare(headNode));
}


ForwardList *forwardListConstruct() {
    ForwardList *forwardList = NULL;

    forwardList = (ForwardList*)malloc(sizeof(ForwardList));

    if (forwardList == NULL) {
        printf("Error! Dynamically allocate of memory for forward list fail.\n");
        exit(1);
    }

    forwardList->head = NULL;
    forwardList->size = 0;

    return forwardList;
}

unsigned int getForwardListSize(ForwardList *forwardList) {
    return forwardList->size;
}

unsigned short int forwardListEmpty(ForwardList *forwardList) {
    return forwardList->size == 0;
}

void forwardListPushFront(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
    Node *node = NULL;

    if (!(forwardListEmpty(forwardList))) {
        forwardList->head = nodeConstruct(data, NULL, freeFunction, compareFunction);
    }else {
        node = nodeConstruct(data, forwardList->head, freeFunction, compareFunction);
        forwardList->head = node;
    }
    forwardList->size++;
}

void forwardListPushBack(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
    Node *newNode = NULL;

    newNode = nodeConstruct(data, NULL, freeFunction, compareFunction);

    if (forwardListEmpty(forwardList)) {
        forwardList->head = newNode;
    }else {
        Node *currentNode;

        currentNode = forwardList->head;

        while(currentNode != NULL) {
            currentNode = getNodeNext(currentNode);
        }
        currentNode = newNode;
    }
    forwardList->size++;
}

void forwardListInsert(ForwardList *forwardList, void *data, unsigned int index, fptrFree freeFunction, fptrCompare compareFunction) {
    if (index == 0) {
        forwardListPushFront(forwardList, data, freeFunction, compareFunction);
    }else if (index == (forwardList->size - 1)) {
        forwardListPushBack(forwardList, data, freeFunction, compareFunction);
    } else {

        Node *currentNode;
        unsigned int count = 0;

        currentNode = forwardList->head;
        forwardList->head = recursiveInsertForwardList(currentNode, index, data, nodeGetNext(currentNode), freeFunction, compareFunction);
    }
}

void forwardListPopFront(ForwardList *forwardList) {
    Node *deleteNode;

    deleteNode = forwardList->head;
    forwardList->head = getNextNode(forwardList->head);
    nodeDestroy(deleteNode);
}

void forwardListPopBack(ForwardList *forwardList) {
    Node *currentNode, *nextNode;

    currentNode = forwardList->head;
    nextNode = getNodeNext(currentNode);

    while(nextNode != NULL) {
        currentNode = getNodeNext(currentNode);
    }
    nodeDestroy(currentNode);
}

void forwardListPopFromIndex(ForwardList *forwardList, unsigned int index) {
    Node *currentNode, *nextNode;
    unsigned int count = 0;

    currentNode = forwardList->head;

    while (count < index){
        currentNode = nodeGetNext(currentNode);
    }
    // Ainda precisa terminar;
    nextNode = nodeGetNext(currentNode);
    
}

void forwardListUnique(ForwardList *forwardList) {
    Node *currentNode, *insideLoopNode;
    unsigned int count;

    currentNode = forwardList->head;

    while(currentNode != NULL) {
        insideLoopNode = nodeGetNext(currentNode);
        count = 0;

        while(1) {
            if (nodeCompare(insideLoopNode, currentNode)) {
                forwardListPopFromIndex(forwardList, count);
                break;
            }
            count++;
        }
        currentNode = nodeGetNext(currentNode);
    }
}

Node *forwardListGetNode(ForwardList *forwardList, unsigned int index) {
    unsigned int count = 0;

    Node *currentNode;

    currentNode = forwardList->head;

    while(count <= index) {
        currentNode = getNodeNext(currentNode);
        count++;
    }
    return currentNode;
}

ForwardList *forwardListCopy(ForwardList *forwardList) {
    ForwardList *forwardListCopy;
    Node *currentNode, *auxiliarNode;

    forwardListCopy = forwardListConstruct();
    currentNode = forwardList->head;
    auxiliarNode = nodeConstruct(nodeGetValue(currentNode), nodeGetNext(currentNode), nodeGetFunctionPointerFree(currentNode), nodeGetFunctionPointerCompare);
    forwardListCopy->head = auxiliarNode;
    forwardListCopy->size++;

    while(currentNode != NULL) {
        currentNode = getNextNode(currentNode);
        auxiliarNode = nodeConstruct(nodeGetValue(currentNode), nodeGetNext(currentNode), nodeGetFunctionPointerFree(currentNode), nodeGetFunctionPointerCompare);
        forwardListCopy->size++;
    }
    return forwardListCopy;
}

/**
 * @brief Sort forward list in reverse order;
 * 
 * @param fowardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListReverse(ForwardList *fowardList);

/**
 * @brief Sort an forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListSort(ForwardList *forwardList);

void forwardListDestroy(ForwardList *forwardList) {
    if (forwardList != NULL) {
        if (forwardList->head != NULL) {
            Node *currentNode, *nextNode;

            currentNode = forwardList->head;

            while(currentNode != NULL) {
                nextNode = nodeGetNext(currentNode);
                nodeDestroy(currentNode);
                currentNode = nextNode;
            }
        }
        free(forwardList);

        forwardList = NULL;
    }
}
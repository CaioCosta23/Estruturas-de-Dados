#include <stdio.h>
#include <stdlib.h>

#include "../include/forwardList.h"

struct ForwardList {
    Node *head;
    unsigned int size;
};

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

    if (forwardListEmpty(forwardList)) {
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

        while(nodeGentNext(currentNode) != NULL) {
            currentNode = nodeGetNext(currentNode);
        }
        nodeSetNext(currentNode, newNode);
    }
    forwardList->size++;
}

void forwardListInsert(ForwardList *forwardList, void *data, unsigned int index, fptrFree freeFunction, fptrCompare compareFunction) {
    if (index == 0) {
        forwardListPushFront(forwardList, data, freeFunction, compareFunction);
    }else if (index == (forwardList->size)) {
        forwardListPushBack(forwardList, data, freeFunction, compareFunction);
    }else {
        Node *currentNode, *newNode;
        unsigned int count = 0;

        currentNode = forwardList->head;

        while(count < (index - 1)) {
            currentNode = nodeGetNext(currentNode);
            count++;
        }
        newNode = nodeConstruct(data, nodeGetNext(currentNode), freeFunction, compareFunction);

        nodeSetNext(currentNode, newNode);
    }
    forwardList->size;
}

void forwardListPopFront(ForwardList *forwardList) {
    if (!(forwardListEmpty(forwardList))) {
        Node *deleteNode;

        deleteNode = forwardList->head;
        forwardList->head = nodeGetNext(forwardList->head);
        forwardList->size--;

        nodeDestroy(deleteNode);

        forwardList->size--;
    }
}

void forwardListPopBack(ForwardList *forwardList) {
    if (!(forwardListEmpty(forwardList))) {
        Node *currentNode;

        currentNode = forwardList->head;

        while(nodeGetNext(currentNode) != NULL) {
            currentNode = nodeGetNext(currentNode);
        }
        nodeDestroy(currentNode);

        forwardList->size--;
    }
}

void forwardListPopFromIndex(ForwardList *forwardList, unsigned int index) {
    if ((!forwardListEmpty(forwardList))) {
        Node *currentNode, *newNextNode;
        unsigned int count = 0;

        currentNode = forwardList->head;

        while (count < (index - 1)){
            currentNode = nodeGetNext(currentNode);
            count++;
        }
        newNextNode = nodeGetNext(nodeGetNext(currentNode));
        
        nodeDestroy(nodeGetNext(currentNode));
        nodeSetNext(currentNode, newNextNode);

        forwardList->size--;
    }
}

void forwardListUnique(ForwardList *forwardList) {
    if (!(forwardListEmpty(forwardList))) {
        Node *currentNode, *insideLoopNode;
        unsigned int count;
        const short int EQUALS = 0;

        currentNode = forwardList->head;

        while(nodeGetNext(currentNode) != NULL) {
            insideLoopNode = nodeGetNext(currentNode);
            count = 0;

            while(nodeGetNext(insideLoopNode) != NULL) {
                if (nodeCompare(insideLoopNode, currentNode) == EQUALS) {
                    forwardListPopFromIndex(forwardList, count);
                    break;
                }
                insideLoopNode = nodeGetNext(insideLoopNode);
                count++;
            }
            currentNode = nodeGetNext(currentNode);
        }
    }
}

Node *forwardListGetNode(ForwardList *forwardList, unsigned int index) {
    unsigned int count = 0;

    Node *currentNode;

    currentNode = forwardList->head;

    while(count <= index) {
        currentNode = nodeGetNext(currentNode);
        count++;
    }
    return currentNode;
}

void forwardListSwap(ForwardList *forwardList, unsigned int index1, unsigned int index2) {
    Node *nodeIndex1, *nodeIndex2, *copyNodeIndex1, *copyNodeIndex2;

    nodeIndex1 = forwardListGetNode(forwardList, index1);
    nodeIndex2 = forwardListGetNode(forwardList, index2);

    copyNodeIndex1 = nodeConstruct(nodeGetValue(nodeIndex1), NULL, nodeGetFunctionPointerFree(nodeIndex1), nodeGetFunctionPointerCompare(nodeIndex1));
    copyNodeIndex2 = nodeConstruct(nodeGetValue(nodeIndex2), NULL, nodeGetFunctionPointerFree(nodeIndex2), nodeGetFunctionPointerCompare(nodeIndex2));

    forwardListPopFromIndex(forwardList, index1);
    forwardListInsert(forwardList, nodeGetValue(copyNodeIndex2), index2, nodeGetFunctionPointerFree(copyNodeIndex2), nodeGetFunctionPointerCompare(copyNodeIndex2));
    forwardListPopFromIndex(forwardList, index2);
    forwardListInsert(forwardList, nodeGetValue(copyNodeIndex1), index2, nodeGetFunctionPointerFree(copyNodeIndex1), nodeGetFunctionPointerCompare(copyNodeIndex1));
}

ForwardList *forwardListCopy(ForwardList *forwardList) {
    ForwardList *forwardListCopy;
    Node *nodeCopy, *currentNode;

    forwardListCopy = forwardListConstruct();
    nodeCopy = nodeConstruct(nodeGetValue(forwardList->head), NULL, nodeGetFunctionPointerFree(forwardList->head), nodeGetFunctionPointerCompare(forwardList->head));
    forwardListCopy->head = nodeCopy;
    currentNode = forwardList->head;

    while(nodeGetNext(currentNode) != NULL) {
        currentNode = nodeGetNext(currentNode);
        forwardListPushBack(forwardListCopy, nodeGetValue(currentNode), nodeGetFunctionPointerFree(currentNode), nodeGetFunctionPointerCompare(currentNode));
    }
    return forwardListCopy;
}

void forwardListReverse(ForwardList *forwardList) {
    ForwardList *newForwardList;
    Node *currentNode, *nodeCopy, *nodeSorted, *headNodeSorted;

    newForwardList = forwardListConstruct();
    currentNode = forwardList->head;
    
    forwardListPushFront(newForwardList, nodeGetValue(currentNode), nodeGetFunctionPointerFree(currentNode), nodeGetFunctionPointerCompare(currentNode));
    
    while(nodeGetNext(currentNode) != NULL) {
        forwardListPushFront(newForwardList, nodeGetValue(currentNode), nodeGetFunctionPointerFree(currentNode), nodeGetFunctionPointerCompare(currentNode));
        currentNode = nodeGetNext(currentNode);   
    }
    forwardListDestroy(forwardList);
    forwardList = newForwardList;
}

/**
 * @brief Sort an forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListSort(ForwardList *forwardList) {
    Node *currentNodeLoop1, *currentNodeLoop2;
    unsigned int indexLoop1, indexLoop2;

    currentNodeLoop1 = forwardList->head;

    indexLoop1 = 0;

    while(nodeGetNext(currentNodeLoop1) != NULL) {
        currentNodeLoop2 = nodeGetNext(forwardList->head);
        indexLoop2 = 0;

        while(nodeGetNext(currentNodeLoop2)) {
            if (nodeCompare(forwardListGetNode(forwardList, indexLoop1), forwardListGetNode(forwardList, indexLoop2)) == 1) {
                forwardListSwap(forwardList, indexLoop1, indexLoop2);
            }
            currentNodeLoop2 = nodeGetNext(currentNodeLoop2);
            indexLoop2++;
        }
        currentNodeLoop1 = nodeGetNext(currentNodeLoop1);
        indexLoop1++;
    }
}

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
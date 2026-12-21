#include <stdio.h>
#include <stdlib.h>

#include "linkedList.h"

struct LinkedList {
    Node *head, *last;
    unsigned int size;
};

LinkedList *linkedListConstruct() {
    LinkedList *linkedList = NULL;

    linkedList = malloc(sizeof(LinkedList));

    if (linkedList == NULL) {
        printf("Error! Dynamically allocate of memory for double linked list fail.\n");
        exit(1);
    }

    linkedList->head = NULL;
    linkedList->last = NULL;
    linkedList->size = NULL;

    return linkedList;
}

unsigned int getLinkedListSize(LinkedList *linkedList) {
    return linkedList->size;
}

unsigned short int linkedListEmpty(LinkedList *linkedList) {
    return linkedList->size == 0;
}

void linkedListPushFront(LinkedList *linkedList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
    Node *newNode;
    
    newNode = nodeConstruct(data, NULL, NULL, freeFunction, compareFunction);

    if (!(linkedListEmpty(linkedList))) {
        nodeSetPrevious(linkedList->head, newNode);
        nodeSetNext(newNode, linkedList->head);
    }else {
        linkedList->last = newNode;
    }
    
    linkedList->head = newNode;
    linkedList->size++;
}

void linkedListPushBack(LinkedList *linkedList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
     Node *newNode;

     newNode = nodeConstruct(data, NULL, NULL, freeFunction, compareFunction);

    if (!(linkedListEmpty(linkedList))) {
        nodeSetPrevious(newNode, linkedList->last);
        nodeSetNext(linkedList->last, newNode);
    }else {
        linkedList->head = newNode;
    }
    linkedList->last = newNode;
    linkedList->size++;
}

void linkedListInsert(LinkedList *linkedList, void *data, unsigned int index, fptrFree freeFunction, fptrCompare compareFunction) {
    if (index == 0) {
        linkedListPushFront(linkedList, data, freeFunction, compareFunction);
    }else if (index == (linkedList->size)) {
        linkedListPushBack(linkedList, data, freeFunction, compareFunction);
    }else {
        Node *currentNode, *newNode;
        unsigned int count = 0;

        currentNode = linkedListGetNode(linkedList, (index - 1));
        newNode = nodeConstruct(data, currentNode, nodeGetNext(currentNode), freeFunction, compareFunction);
        
        nodeSetNext(currentNode, newNode);

        // Recupera o antigo nó ao qual estava no índice e altera seu nó anterior para o nó novo que será adicionado;
        currentNode = nodeGetNext(newNode);

        nodeSetPrevious(currentNode, newNode);

        linkedList->size++;
    }
}

void linkedListPopFront(LinkedList *linkedList) {
    Node *deleteNode;

    deleteNode = linkedList->head;
    
    if (linkedList->size == 1) {
        linkedList->head = NULL;
        linkedList->last = NULL;
    }else {
        linkedList->head = nodeGetNext(linkedList->head);
        nodeSetPrevious(linkedList->head, NULL);
    }
    linkedList->size--;

    nodeDestroy(deleteNode);
}

void linkedListPopBack(LinkedList *linkedList) {
    Node *deleteNode;

    deleteNode = linkedList->last;

    if (linkedList->size == 1) {
        linkedList->head = NULL;
        linkedList->last = NULL;
    } else {
        linkedList->last = nodeGetPrevious(linkedList->last);
        nodeSetNext(linkedList->last, NULL);
    }
    linkedList->size--;

    nodeDestroy(deleteNode);
}

void linkedListPopFromIndex(LinkedList *linkedList, unsigned int index) {
    if (index == 0) {
        linkedListPopFront(linkedList);
    }else if (index == (linkedList->size - 1)) {
        linkedListPopBack(linkedList);
    }else {
        Node *deleteNode, *currentNode;

        deleteNode = linkedListGetNode(linkedList, index);

        currentNode = nodeGetPrevious(deleteNode);
        
        nodeSetNext(currentNode, nodeGetNext(deleteNode));

        currentNode = nodeGetNext(deleteNode);

        nodeSetPrevious(currentNode, nodeGetPrevious(deleteNode));
        nodeDestroy(deleteNode);

        linkedList->size--;
    }
}

void linkedListUnique(LinkedList *linkedList) {
    Node *currentNode, *insideLoopNode;
    unsigned int outCount, insideCount;
    const short int EQUALS = 0;

    currentNode = linkedList->head;
    outCount = 0;

    while(nodeGetNext(currentNode) != NULL) {
        insideLoopNode = nodeGetNext(currentNode);
        insideCount = outCount + 1;

        while(insideLoopNode != NULL) {
            if (nodeCompare(insideLoopNode, currentNode) == EQUALS) {
                insideLoopNode = nodeGetNext(insideLoopNode);
            
                linkedListPopFromIndex(linkedList, insideCount);

                continue;
            }
            insideLoopNode = nodeGetNext(insideLoopNode);
            insideCount++;
        }
        currentNode = nodeGetNext(currentNode);
        outCount++;
    }
}

Node *linkedListGetNode(LinkedList *linkedList, unsigned int index) {
    Node *currentNode;
    unsigned int count = 0;

    currentNode = linkedList->head;

    while(count < index) {
        currentNode = nodeGetNext(currentNode);
        count++;
    }
    return currentNode;
}

void linkedListSwap(LinkedList *linkedList, unsigned int index1, unsigned int index2) {
    Node *nodeIndex1, *nodeIndex2, *nodePrevious1, *nodePrevious2, *nodeNext1, *nodeNext2;

    if (index1 > index2) {
        unsigned int auxiliar;

        auxiliar = index1;
        index1 = index2;
        index2 = auxiliar;
    }

    nodeIndex1 = linkedListGetNode(linkedList, index1);
    nodeIndex2 = linkedListGetNode(linkedList, index2);
    nodePrevious1 = nodeGetPrevious(nodeIndex1);
    nodePrevious1 = nodeGetPrevious(nodeIndex2);
    nodeNext1 = nodeGetNext(nodeIndex1);
    nodeNext2 = nodeGetNext(nodeIndex2);

    nodeSetPrevious(nodeIndex1, nodePrevious2);

     if (nodeNext1 == nodeIndex1) {
        nodeSetNext(nodeIndex2, nodeIndex1);
        nodeSetPrevious(nodeIndex1, nodeIndex2);
        nodeSetNext(nodeIndex1, nodeNext2);
     }else {
        nodeSetNext(nodeIndex2, nodeNext1);
        nodeSetPrevious(nodeIndex1, nodePrevious2);
        nodeSetNext(nodeIndex1, nodeNext2);
        nodeSetPrevious(nodeNext1, nodeIndex2);
        nodeSetNext(nodePrevious2, nodeIndex1);
     }

     if (nodePrevious1 != NULL) {
        nodeSetNext(nodePrevious2, nodeIndex1);
     }else {
        linkedList->head = nodeIndex2;
     }

     if (nodeNext2 != NULL) {
        nodeSetPrevious(nodeNext2, nodeIndex1);
     }else {
        linkedList->last = nodeIndex1;
     }
}

void linkedListClear(LinkedList *linkedList) {
    while(linkedList->size > 0) {
        linkedListPopFront(linkedList);
    }
}

void linkedListReverse(LinkedList *linkedList) {
    unsigned int oll = 0, rll = (linkedList->size - 1);

    while(1) {
        if (oll == (linkedList->size / 2))
            break;

        linkedListSwap(linkedList, oll, rll);

        oll++;
        rll--;
    }
}

void linkedListSort(LinkedList *linkedList) {
    unsigned int ll1, ll2;
    const unsigned short int LIST1GREATER = 1;

    for (ll1 = 0; ll1 < (linkedList->size - 1); ll1++) {
        for(ll2 = (ll1 + 1); ll2 < linkedList->size; ll2++) {
            if (nodeCompare(linkedListGetNode(linkedList, ll1), linkedListGetNode(linkedList, ll2)) == LIST1GREATER)
                linkedListSwap(linkedList, ll1, ll2);
        }
    }
}

void linkedListDestroy(LinkedList *linkedList) {
    if (linkedList != NULL) {
        if (linkedList->head != NULL) {
            Node *currentNode, *nextNode;

            currentNode = linkedList->head;

            while(currentNode != NULL) {
                nextNode = nodeGetNext(currentNode);

                nodeDestroy(currentNode);

                currentNode = nextNode;
            }
        }
        free(linkedList);

        linkedList = NULL;
    }
}
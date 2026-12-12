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

unsigned int forwardListGetSize(ForwardList *forwardList) {
    return forwardList->size;
}

unsigned short int forwardListEmpty(ForwardList *forwardList) {
    return forwardList->size == 0;
}

void forwardListPushFront(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
    Node *newNode;

    newNode = nodeConstruct(data, NULL, freeFunction, compareFunction);

    if (!(forwardListEmpty(forwardList)))
        nodeSetNext(newNode, forwardList->head);

    forwardList->head = newNode;
    forwardList->size++;
}

void forwardListPushBack(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction) {
    Node *newNode;

    newNode = nodeConstruct(data, NULL, freeFunction, compareFunction);

    if (forwardListEmpty(forwardList)) {
        forwardList->head = newNode;
    }else {
        Node *currentNode;

        currentNode = forwardList->head;

        while(nodeGetNext(currentNode) != NULL) {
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

        forwardList->size++;
    }
}

void forwardListPopFront(ForwardList *forwardList) {
    Node *deleteNode;

    deleteNode = forwardList->head;
    forwardList->head = nodeGetNext(forwardList->head);
    forwardList->size--;

    nodeDestroy(deleteNode);
}

void forwardListPopBack(ForwardList *forwardList) {
    if (forwardList->size == 1) {
        nodeDestroy(forwardList->head);
        forwardList->head = NULL;
    }else {
        Node *currentNode;
        unsigned int count = 0;

        currentNode = forwardList->head;

        // Para no penúltimo nó da lista para usar-mos como referência o próximo nó dele (que seria o último e "setar" o próximo do novo último nó como NULL)
        while(count < (forwardList->size - 2)) {
            currentNode = nodeGetNext(currentNode);
            count++;
        }
        nodeDestroy(nodeGetNext(currentNode));
        nodeSetNext(currentNode, NULL);
    }
    forwardList->size--;
}

void forwardListPopFromIndex(ForwardList *forwardList, unsigned int index) {
    if (index == 0) {
        forwardListPopFront(forwardList);
    }else if (index == forwardList->size - 1) {
        forwardListPopBack(forwardList);
    }else {
        Node *currentNode, *newNextNode;
        unsigned int count = 0;

        currentNode = forwardList->head;

        // Para no nó anterior ao do indicado para ligar o próximo nó do indicado ao anterior do mesmo;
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
    if (forwardListGetSize(forwardList) >= 2) {
        Node *currentNode, *insideLoopNode;
        unsigned int outCount, insideCount;
        const short int EQUALS = 0;

        currentNode = forwardList->head;

        outCount = 0;

        while(nodeGetNext(currentNode) != NULL) {
            insideLoopNode = nodeGetNext(currentNode);
            insideCount = outCount + 1;

            while(insideLoopNode != NULL) {
                if (nodeCompare(insideLoopNode, currentNode) == EQUALS) {
                    // Registra o próximo nó valido e retif=ra o que é repetido;
                    insideLoopNode = nodeGetNext(insideLoopNode);
                    forwardListPopFromIndex(forwardList, insideCount);

                    // Evita que se pule par um nó depois do próximo nó válido;
                    continue;
                }

                insideLoopNode = nodeGetNext(insideLoopNode);
                insideCount++;
            }
            currentNode = nodeGetNext(currentNode);
            outCount++;
        }
    }
}

Node *forwardListGetNode(ForwardList *forwardList, unsigned int index) {
    Node *currentNode;
    unsigned int count = 0;

    currentNode = forwardList->head;

    while(count < index) {
        currentNode = nodeGetNext(currentNode);
        count++;
    }
    return currentNode;
}

void forwardListSwap(ForwardList *forwardList, unsigned int index1, unsigned int index2) {
    Node *nextNodeIndex1, *nextNodeIndex2, *nodeIndex1, *nodeIndex2, *nodeAuxiliar;
    Node *previousNodeIndex1 = NULL, *previousNodeIndex2 = NULL;

    // Regurlariza qualquer caso de nós que são vizinhos um do outro;
    if (index1 > index2) {
        unsigned int auxiliar;

        auxiliar = index1;
        index1 = index2;
        index2 = auxiliar;
    }

    nodeIndex1 = forwardListGetNode(forwardList, index1);
    nodeIndex2 = forwardListGetNode(forwardList, index2);
    
    previousNodeIndex1 = forwardListGetNode(forwardList, (index1 - 1));
    previousNodeIndex2 = forwardListGetNode(forwardList, (index2 - 1));

    nextNodeIndex1 = nodeGetNext(forwardListGetNode(forwardList, index1));
    nextNodeIndex2 = nodeGetNext(forwardListGetNode(forwardList, index2));

    if (previousNodeIndex1 != NULL)
        nodeSetNext(previousNodeIndex1, nodeIndex2);
    else
        forwardList->head = nodeIndex2;

    // Trata o caso dos nós serem vizinhos (pela implementação opaca dos nós, devemeos manipular os ponteiros e não os valores);
    if (index2 == (index1 + 1)) {
        nodeSetNext(nodeIndex2, nodeIndex1);
    }else {
        nodeSetNext(nodeIndex2, nextNodeIndex1);
        nodeSetNext(previousNodeIndex2, nodeIndex1);
    }
    nodeSetNext(nodeIndex1, nextNodeIndex2);
}

ForwardList *forwardListCopy(ForwardList *forwardList) {
    // Anotação: Devemos copiar o valor do dado e não o ponteiro! Essa função será revista e modificada.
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
    unsigned int l1, l2;
    const unsigned short int LISTA1MAIOR = 1;

    for(l1 = 0; l1 < (forwardList->size - 1); l1++) {
        for(l2 = l1 + 1; l2 < forwardList->size; l2++) {
            if (nodeCompare(forwardListGetNode(forwardList, l1), forwardListGetNode(forwardList, l2)) == LISTA1MAIOR)
                forwardListSwap(forwardList, l1, l2);
        }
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
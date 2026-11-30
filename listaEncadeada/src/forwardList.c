#include <stdio.h>
#include <stdlib.h>

#include "../include/forwardList.h"

//typedef unsigned int (*fptrCompare)(void*, void*);
typedef void (*fptrFree)(void*);

struct ForwardList {
    Node *head;
    unsigned int size;
    //fptrCompare compare;
    fptrFree destroy;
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
    forwardList->destroy = NULL;

    return forwardList;
}

unsigned int getForwardListSize(ForwardList *forwardList) {
    return forwardList->size;
}

unsigned short int forwardListEmpty(ForwardList *forwardList) {
    return forwardList->size == 0;
}

/**
 * @brief Add an element in front of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListPushFront(ForwardList *forwardList);

/**
 * @brief Add an element in last position of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListPushBack(ForwardList *forwardList);

/**
 * @brief Remove an element from first position of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListPopFront(ForwardList *forwardList);

/**
 * @brief Remove an element from last position of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListPopBack(ForwardList *forwardList);

/**
 * @brief Remove an element from position in the index of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param index Index of forward list where the element will be removed;
 */
void forwardListPopFromIndex(ForwardList *forwardList, unsigned int index);

/**
 * @brief Remove duplicated elements in the forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListUnique(ForwardList *forwardList);

/**
 * @brief Get an node of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param index Index of node in forward list;
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
Node *forwardListGetNode(ForwardList *forwardList, unsigned int index);

/**
 * @brief Copy (all elements of) forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @return ForwardList* Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list copied;
 */
ForwardList *forwardListCopy(ForwardList *forwardList);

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

/**
 * @brief Create (dynamically desallocate memory for a) forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListDestroy(ForwardList *forwardList);


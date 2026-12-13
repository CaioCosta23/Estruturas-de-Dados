#ifndef _FORWARD_LIST_H_
#define _FORWARD_LIST_H_

#include "node.h"

typedef struct ForwardList ForwardList;

/**
 * @brief Create (dynamically allocate memory for a) forward list;
 * 
 * @return ForwardList* Pointer to the Abstract Data Type represents sructure that contains (inicialized) information to the forward list;
 */
ForwardList *forwardListConstruct();

/**
 * @brief Get the size of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @return unsigned int Size of forward list;
 */
unsigned int getForwardListSize(ForwardList *forwardList);

/**
 * @brief Verify if forward list is empty;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @return unsigned short int 1 (true) if forward list is empty or 0 (false), everywhere;
 */
unsigned short int forwardListEmpty(ForwardList *forwardList);

/**
 * @brief Add an element in front of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param data Pointer to data will be added in forward list;
 * @param freeFunction pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void forwardListPushFront(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Add an element in last position of forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param data Pointer to data will be added in forward list;
 * @param freeFunction pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void forwardListPushBack(ForwardList *forwardList, void *data, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Insert an data in specific position (by index) in forward list;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param data Pointer to data will be added in forward list;
 * @param index Index of position where data will be added in forward list;
 * @param freeFunction Function pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void forwardListInsert(ForwardList *forwardList, void *data, unsigned int index, fptrFree freeFunction, fptrCompare compareFunction);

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
 * @brief Swap positions of two nodes of differents index;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @param index1 Index of first node will be swapped with other node;
 * @param index2 Index of second node will be swapped with other node;
 */
void forwardListSwap(ForwardList *forwardList, unsigned int index1, unsigned int index2);

/**
 * @brief Clear an forward list (delete all elements);
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 * @return ForwardList* Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list copied;
 */
void forwardListClear(ForwardList *forwardList);

/**
 * @brief Sort forward list in reverse order;
 * 
 * @param forwardList Pointer to the Abstract Data Type represents structure that contains (update) information to the forward list;
 */
void forwardListReverse(ForwardList *forwardList);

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

#endif
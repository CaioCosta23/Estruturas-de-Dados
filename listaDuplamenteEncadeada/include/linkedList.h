#ifndef _LINKED_LIST_H_
#define _LINKED_LIST_H_

#include "node.h"

typedef struct LinkedList LinkedList;

/**
 * @brief Create (dynamically allocate memory for a) linked list;
 * 
 * @return LinkedList* Pointer to the Abstract Data Type represents sructure that contains (inicialized) information to the linked list;
 */
LinkedList *linkedListConstruct();

/**
 * @brief Get the size of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @return unsigned int Size of linked list;
 */
unsigned int getLinkedListSize(LinkedList *linkedList);

/**
 * @brief Verify if linked list is empty;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @return unsigned short int 1 (true) if linked list is empty or 0 (false), everywhere;
 */
unsigned short int linkedListEmpty(LinkedList *linkedList);

/**
 * @brief Add an element in front of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @param data Pointer to data will be added in linked list;
 * @param freeFunction pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void linkedListPushFront(LinkedList *linkedList, void *data, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Add an element in last position of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @param data Pointer to data will be added in linked list;
 * @param freeFunction pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void linkedListPushBack(LinkedList *linkedList, void *data, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Insert an data in specific position (by index) in linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @param data Pointer to data will be added in linked list;
 * @param index Index of position where data will be added in linked list;
 * @param freeFunction Function pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes;
 */
void linkedListInsert(LinkedList *linkedList, void *data, unsigned int index, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Remove an element from first position of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void linkedListPopFront(LinkedList *linkedList);

/**
 * @brief Remove an element from last position of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void linkedListPopBack(LinkedList *linkedList);

/**
 * @brief Remove an element from position in the index of linked list;
 * 
 * @param LinkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @param index Index of linked list where the element will be removed;
 */
void linkedListPopFromIndex(LinkedList *linkedList, unsigned int index);

/**
 * @brief Remove duplicated elements in the linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void LinkedListUnique(LinkedList *LlnkedList);

/**
 * @brief Get an node of linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @param index Index of node in linked list;
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
Node *linkedListGetNode(LinkedList *linkedList, unsigned int index);

/**
 * @brief Copy (all elements of) linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 * @return LinkedList* Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list copied;
 */
LinkedList *linkedListCopy(LinkedList *linkedList);

/**
 * @brief Sort linked list in reverse order;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void linkedListReverse(LinkedList *linkedList);

/**
 * @brief Sort an linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void linkedListSort(LinkedList *linkedList);

/**
 * @brief Create (dynamically desallocate memory for a) linked list;
 * 
 * @param linkedList Pointer to the Abstract Data Type represents structure that contains (update) information to the linked list;
 */
void linkedListDestroy(LinkedList *linkedList);

#endif
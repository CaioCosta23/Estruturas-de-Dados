#ifndef _NODE_H_
#define _NODE_H_

typedef void (*fptrFree)(void*);
typedef unsigned short int (*fptrCompare)(void*, void*);

typedef struct Node Node;

/**
 * @brief Create (dynamically allocated memory for) a node array;
 *
 * @param data Data will be added at node;
 * @param previous Previous (pointer to) node;
 * @param next Next (pointer to) node;
 * @param freeFunction Function pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (inicialized) information to the node;
 */
Node *nodeConstruct(void *data, Node *previous, Node *next, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Get the value of node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return void* Pointer to data of node;
 */
void *nodeGetValue(Node *node);

/**
 * @brief Get the pointer to the previous node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (update) information to the previous node of current node;
 */
Node *nodeGetPrevious(Node *node);

/**
 * @brief Get the pointer to the next node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (update) information to the next node of current node;
 */
Node *nodeGetNext(Node *node);

/**
 * @brief Set de the pointer of previous node of curret node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @param newPreviousNode Pointer to the Abstract Data Type represents structure that contains (update) information to the previous node of current node;
 */
void nodeSetPrevious(Node *node, Node *newPreviousNode);

/**
 * @brief Set de the pointer of next node of curret node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @param newNextNode Pointer to the Abstract Data Type represents structure that contains (update) information to the next node of current node;
 */
void nodeSetNext(Node *node, Node *newNextNode);

/**
 * @brief Get Ponter to function to free dynamically the memory of node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return fptrFree Function Pointer to Function pointer ('callback') to free (dynamically allocated in memory, of) node;
 */
fptrFree nodeGetFunctionPointerFree(Node *node);

/**
 * @brief Get Ponter to function to compare data of two nodes;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return fptrCompare Function Pointer to Function pointer ('callback') to compare two nodes;
 */
fptrCompare nodeGetFunctionPointerCompare(Node *node);

/**
 * @brief Compare (values of) two nodes;
 * 
 * @param node1 Pointer to the Abstract Data Type represents structure that contains (update) information to the first node to be compare with second node;
 * @param node2 Pointer to the Abstract Data Type represents structure that contains (update) information to the second node to be compare with first node;
 * @param compare Pointer function ('callback') to the function to compare (values of) two nodes; 
 * @return int 1 if (the value of) first node is greater then (value of) second node or, -1 if (the value of) second node is greater then (value of) first node or, 0 if (value of) first and second node was equals;
 */
int nodeCompare(Node *node1, Node *node2);

/**
 * @brief Destroy (dynamically free/desalloc memory of) node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 */
void nodeDestroy(Node *node);

#endif
#ifndef _NODE_H_
#define _NODE_H_

typedef void (*fptrFree)(void*);
typedef unsigned short int (*fptrCompare)(void*, void*);

typedef struct Node Node;

/**
 * @brief Create (dynamically allocated memory for) a node array;
 *
 * @param data Data will be added at node; 
 * @param next Next (pointer to) node;
 * @param freeFunction Function pointer ('callback') to free (dynamically allocated in memory, of) node;
 * @param compareFunction Function pointer ('callback') to compare two nodes
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (inicialized) information to the node;
 */
Node *nodeConstruct(void *data, Node *next, fptrFree freeFunction, fptrCompare compareFunction);

/**
 * @brief Get the value of node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return void* Pointer to data of node;
 */
void *nodeGetValue(Node *node);

/**
 * @brief Get the pointer to the next node;
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @return Node* Pointer to the Abstract Data Type represents structure that contains (update) information to the next node of current node;
 */
Node *nodeGetNext(Node *node);

/**
 * @brief Set the next node of current node for a new pointer (to other node);
 * 
 * @param node Pointer to the Abstract Data Type represents structure that contains (update) information to the node;
 * @param newNext Pointer to the Abstract Data Type represents structure that contains (update) information to the new node to represents the next node f current Node;
 */
void nodeSetNext(Node *node, Node *newNext);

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
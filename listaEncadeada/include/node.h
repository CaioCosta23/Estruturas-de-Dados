#ifndef _NODE_H_
#define _NODE_H_

typedef struct Node Node;

/**
 * @brief Create (dynamically allocated memory for) a node array;
 * 
 * @return Node* Pointer to the Abstract Data Type represents sructure that contains (inicialized) information to the node;
 */
Node *nodeConstruct();

/**
 * @brief Get the value of node;
 * 
 * @param node Pointer to the Abstract Data Type represents sructure that contains (update) information to the node;
 * @return void* Pointer to the Abstract Data Type represents sructure that contains (update) information to the node;
 */
void *nodeGetValue(Node *node);

/**
 * @brief Compare (values of) two nodes;
 * 
 * @param node1 Pointer to the Abstract Data Type represents sructure that contains (update) information to the first node to be compare with second node;
 * @param node2 Pointer to the Abstract Data Type represents sructure that contains (update) information to the second node to be compare with first node;
 * @param compare Pointer function ('callback') to the function to compare (values of) two nodes; 
 * @return int 1 if (the value of) first node is greater then (value of) second node or, -1 if (the value of) second node is greater then (value of) first node or, 0 if (value of) first and second node was equals;
 */
int nodeCompare(Node *node1, Node *node2, int (*compare)(void*, void*));

/**
 * @brief Destroy (dynamically free/desalloc memory of) node;
 * 
 * @param node Pointer to the Abstract Data Type represents sructure that contains (update) information to the node;
 */
void nodeDestroy(Node *node);

#endif
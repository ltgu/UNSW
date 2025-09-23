// COMP2521 Assignment 1 - Balanced Binary Search Trees
//
// An implementation of the Balanced Binary Search Tree ADT
//
// Author:
// Louie Gu (z5419487@ad.unsw.edu.au)
//
// Written: 26/03/2023

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "bBST.h"
#include "List.h"

////////////////////////////////////////////////////////////////////////
/* IMPORTANT:
   Do NOT modify the code above this line.
*/
////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////
// Auxiliary function prototypes

static int height(Node n);
static void freeNode(Node n);
static int largest(int a, int b);
static int getBalance(Node n);
static Node rightRotate(Node n);
static Node leftRotate(Node n);
static Node newNode(int key);
static Node insertNode(Node n, int key, bool *duplicate);
static bool searchNodes(Node n, int key);
static Node deleteNode(Node n, int key, bool *deleted);
static void getNodes(Node n, List l);
static int getKthSmallest(Node n, int k, int *count);
static int getKthLargest(Node n, int k, int *count);
static int getCeiling(int celing, Node n, int key);
static int getFloor(int floor, Node n, int key);
static Node getLCA(Node n, int a, int b);
static void searchBetween(Node n, List l, int lower, int upper);

// Write Auxiliary function prototypes here, and declare them as static

////////////////////////////////////////////////////////////////////////

// malloc and initialise new node
// O(1)
static Node newNode(int key) {
	Node new = malloc(sizeof(*new));
    if (new == NULL) {
		fprintf(stderr, "Couldn't allocate new Node.\n");
        exit(1);
	}
	new->key = key;
	new->left = NULL;
	new->right = NULL;
    new->height = 1;
	return new;
}

// returns height of node
// O(1)
static int height(Node n) {
    if (n == NULL) return 0;
    return n->height;
}

// returns largest of 2 values
// O(1)
static int largest(int a, int b) {
    return (a > b) ? a : b;
}

// returns balance factor
// O(1)
static int getBalance(Node n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

// given unbalanced node, right rotates to balance node
// O(1)
static Node rightRotate(Node n) {
    Node new = n->left;
    Node temp = new->right;
    new->right = n;
    n->left = temp;

    n->height = largest(height(n->left), height(n->right)) + 1;
    new->height = largest(height(new->left), height(new->right)) + 1;

    return new;
}

// given unbalanced node, left rotates to balance node
// O(1)
static Node leftRotate(Node n) {
    Node new = n->right;
    Node temp = new->left;
    new->left = n;
    n->right = temp;

    n->height = largest(height(n->left), height(n->right)) + 1;
    new->height = largest(height(new->left), height(new->right)) + 1;

    return new;
}

////////////////////////////////////////////////////////////////////////

/**
 * Creates a new empty tree.
 * The time complexity of this function must be O(1).
 */
Tree TreeNew(void) {
    Tree new = malloc(sizeof(*new));
    if (new == NULL) {
		fprintf(stderr, "Couldn't allocate new Node.\n");
        exit(1);
	}
    new->root = NULL;
    return new;
}

////////////////////////////////////////////////////////////////////////

/*
 * Frees all memory allocated for the given tree.
 * The time complexity of this function must be O(n).
 */

// recursively frees children, then root node
// O(n)
static void freeNode(Node n) {
    if (n == NULL) {
		return;
	}
    freeNode(n->left);
	freeNode(n->right);
	free(n);
}

// free nodes of tree, then free tree
// O(n)
void TreeFree(Tree t) {
    if (t == NULL) {
		return;
	}
	freeNode(t->root);
    free(t);
    return;
}

////////////////////////////////////////////////////////////////////////

/**
 * Searches the tree for a given key and returns true if the key is in
 * the tree or false otherwise.
 * The time complexity of this function must be O(log n).
 */

// Helper to search tree for key. Traverses level by level.
// O(log n)
static bool searchNodes(Node n, int key) {
    Node temp = n;
    while (true) {
        if (temp == NULL) return NULL;

        if (temp->key == key) return temp;
        else {
            if (key > temp->key) temp = temp->right;
            else temp = temp->left;
        }
    }
}

// Search for key in tree
// O(log n)
bool TreeSearch(Tree t, int key) {
    if (t->root == NULL) return false;
    return searchNodes(t->root, key);
}

////////////////////////////////////////////////////////////////////////

/**
 * Inserts the given key into the tree.
 * You must use the proper AVL insertion algorithm.
 * Returns true if the key was inserted successfully, or false if the
 * key was already present in the tree.
 * The time complexity of this function must be O(log n).
 */

// Helper to recursively insert node using AVL algorithm adapted from lecture slides
// O(log n).
static Node insertNode(Node n, int key, bool *duplicate) {
    if (n == NULL) {
        return newNode(key);
    } else if (key == n->key) {
        *duplicate = true;
        return n;
    } else {
        if (key < n->key) n->left = insertNode(n->left, key, duplicate);
        else if (key > n->key) n->right = insertNode(n->right, key, duplicate);

        n->height = 1 + largest(height(n->left), height(n->right));

        int balance = getBalance(n);
        if (balance > 1) {
            if (key > n->left->key) n->left = leftRotate(n->left);
            return rightRotate(n);
        } else if (balance < -1) {
            if (key < n->right->key) n->right = rightRotate(n->right);
            return leftRotate(n);
        }

        return n;
    } 
}

// Insert key into tree
// O(log n)
bool TreeInsert(Tree t, int key) {
    if (t->root == NULL || key == UNDEFINED) {
        t->root = newNode(key);
        return true;
    }
    bool duplicate = false;
    t->root = insertNode(t->root, key, &duplicate);
    if (duplicate) return false;
    return true;
    
}

////////////////////////////////////////////////////////////////////////

/**
 * Deletes the given key from the tree if it is present.
 * You must use the proper AVL deletion algorithm.
 * Returns true if the key was deleted successfully, or false if the key
 * was not present in the tree.
 * The time complexity of this function must be O(log n).
 */

// Delete node containing key. Deletes key node if leaf, else if one
// child deletes child and substitutes contents into key node. If two
// children, deletes in order successor of key node. Rebalances after.
// O(log n)
static Node deleteNode(Node n, int key, bool *deleted) {
    if (n == NULL) return n;

    if (key < n->key) n->left = deleteNode(n->left, key, deleted);
    else if (key > n->key) n->right = deleteNode(n->right, key, deleted);
    else {
        if ((n->left == NULL) || (n->right == NULL)) {
            Node temp = n->left ? n->left : n->right;
            if (temp == NULL) {
                temp = n;
                n = NULL;
            } else *n = *temp;
            free(temp);
        } else {
            Node temp = n->right;
            while (temp->left != NULL) temp = temp->left;
            n->key = temp->key;
            n->right = deleteNode(n->right, temp->key, deleted);
        }
        *deleted = true;
    }
    if (n == NULL) return n;

    n->height = 1 + largest(height(n->left), height(n->right));

    int balance = getBalance(n);
    if (balance > 1) {
        if (getBalance(n->left) < 0) n->left = leftRotate(n->left);
        return rightRotate(n);
    } else if (balance < -1) {
        if (getBalance(n->right) > 0) n->right = rightRotate(n->right);
        return leftRotate(n);
    }

    return n;
}

// Searches for and deletes key if present
// O(log n)
bool TreeDelete(Tree t, int key) {
    bool deleted = false;
    if (t->root == NULL || key == UNDEFINED) return false;
    t->root = deleteNode(t->root, key, &deleted);
    return deleted;
}

////////////////////////////////////////////////////////////////////////

/**
 * Creates a list containing all the keys in the given tree in ascending
 * order.
 * The time complexity of this function must be O(n).
 */

// In order traversal and appends to list
// O(n)
static void getNodes(Node n, List l) {
    if (n->left != NULL) getNodes(n->left, l);
    ListAppend(l, n->key);
    if (n->right != NULL) getNodes(n->right, l);
}

// Get value of every node and put into list
// O(n)
List TreeToList(Tree t) {
    List l = ListNew();
    if (t->root == NULL) return l;
    getNodes(t->root, l);
    return l;
}

////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////

/**
 * Returns the k-th smallest key in the tree.
 * Assumes that k is between 1 and the number of nodes in the tree.
 * k = 1 will return the smallest value in the tree.
 * The time complexity of this function must be O(log n + k).
 */

// finds smallest node and then in order traverse to k
// O(log n + k)
static int getKthSmallest(Node n, int k, int *count) {
    int key = UNDEFINED;
    if (*count < k && n->left != NULL) key = getKthSmallest(n->left, k, count);
    if (*count < k) {
        *count += 1;
        key = n->key;
    }
    if (*count < k && n->right != NULL) key = getKthSmallest(n->right, k, count);
    return key;
}

// find kth smallest
// O(log n + k)
int TreeKthSmallest(Tree t, int k) {
    int count = 0;
    return getKthSmallest(t->root, k, &count);
}

////////////////////////////////////////////////////////////////////////

/**
 * Returns the k-th largest key in the tree.
 * Assumes that k is between 1 and the number of nodes in the tree.
 * k = 1 will return the largest value in the tree.
 * The time complexity of this function must be O(log n + k).
 */

// finds largest node and then reverse in order traverse to k
// O(log n + k)
static int getKthLargest(Node n, int k, int *count) {
    int key = UNDEFINED;
    if (*count < k && n->right != NULL) key = getKthLargest(n->right, k, count);
    if (*count < k) {
        *count += 1;
        key = n->key;
    }
    if (*count < k && n->left != NULL) key = getKthLargest(n->left, k, count);
    return key;
}

// find kth largest
// O(log n + k)
int TreeKthLargest(Tree t, int k) {
    int count = 0;
    return getKthLargest(t->root, k, &count);
}

////////////////////////////////////////////////////////////////////////

/**
 * Returns the lowest common ancestor of two keys, a and b.
 * Returns UNDEFINED if either a or b are not present in the tree.
 * a may be larger than b, or equal to each other.
 * Either a or b may be the LCA in some cases.
 * The time complexity of this function must be O(log n).
 */

// helper to get LCA. Searches left tree if root > a & b, right tree if root < a & b
// O(log n)
static Node getLCA(Node n, int a, int b) {
    while (n != NULL) {
        if (n->key > a && n->key > b) n = n->left;
        else if (n->key < a && n->key < b) n = n->right;
        else break;
    }
    return n;
}

// get LCA of 2 keys if they exist.
// O(log n)
int TreeLCA(Tree t, int a, int b) {
    if (!TreeSearch(t, a) || !TreeSearch(t, b)) return UNDEFINED;
    return getLCA(t->root, a, b)->key;
}

////////////////////////////////////////////////////////////////////////

/**
 * Returns the largest key less than or equal to the given value.
 * Returns UNDEFINED if there is no such key.
 * The time complexity of this function must be O(log n).
 */
// recursively searches for value smaller than key, then finding the largest
// one of those.
// O(log n)
static int getFloor(int floor, Node n, int key) {
    if (n == NULL) return floor;

    if (n->key == key) return key;
    if ((n->key > floor && n->key < key) || (floor == UNDEFINED && n->key < key)) {
        floor = n->key;
    }

    if (n->key < key) return getFloor(floor, n->right, key);
    else return getFloor(floor, n->left, key);
}

// gets largest value smaller or equal to key
// O(log n)
int TreeFloor(Tree t, int key) {
    return getFloor(UNDEFINED, t->root, key);
}

////////////////////////////////////////////////////////////////////////

/**
 * Returns the smallest key greater than or equal to the given value.
 * Returns UNDEFINED if there is no such key.
 * The time complexity of this function must be O(log n).
 */

// recursively searches for value larger than key, then finding the smallest
// one of those.
// O(log n)
static int getCeiling(int ceiling, Node n, int key) {
    if (n == NULL) return ceiling;

    if (n->key == key) return key;
    if ((n->key < ceiling && n->key > key) || (ceiling == UNDEFINED && n->key > key)) {
        ceiling = n->key;
    }

    if (n->key > key) return getCeiling(ceiling, n->left, key);
    else return getCeiling(ceiling, n->right, key);
}

// gets smallest value greater or equal to key
// O(log n)
int TreeCeiling(Tree t, int key) {
    return getCeiling(UNDEFINED, t->root, key);
}

////////////////////////////////////////////////////////////////////////

/**
 * Searches for all keys between the two given keys (inclusive) and
 * returns the keys in a list in ascending order.
 * Assumes that lower is less than or equal to upper.
 * The time complexity of this function must be O(log n + m), where m is
 * the length of the returned list.
 */

// finds lower value, and then in order traverses up to upper bound
// O(log n + m)
static void searchBetween(Node n, List l, int lower, int upper) {
    if (n->key >= lower && n->key <= upper) {
        if (n->left != NULL) searchBetween(n->left, l, lower, upper);
        ListAppend(l, n->key);
        if (n->right != NULL) searchBetween(n->right, l, lower, upper);
    } else if (n->key < lower) {
        if (n->right != NULL) searchBetween(n->right, l, lower, upper);
    } else if (n->left != NULL) searchBetween(n->left, l, lower, upper);
}

// searches for all keys between lower and upper (inclusive).
// O(log n + m)
List TreeSearchBetween(Tree t, int lower, int upper) {
    List l = ListNew();
    if (t->root == NULL) return l;
    searchBetween(t->root, l, lower, upper);
    return l;
}

////////////////////////////////////////////////////////////////////////


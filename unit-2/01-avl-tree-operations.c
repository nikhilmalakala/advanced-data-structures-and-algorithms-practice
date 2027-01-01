/*
 * Aim: Implement AVL tree operations (insert, delete, search, traversals).
 * AVL tree is a self-balancing BST: balance factor of every node stays in
 * {-1, 0, 1} using LL, RR, LR and RL rotations after insert/delete.
 * Time complexity: O(log n) for insert, delete and search.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    int height;
    struct Node *left, *right;
};

int height(struct Node *n) { return n ? n->height : 0; }
int maxInt(int a, int b) { return a > b ? a : b; }
int balanceFactor(struct Node *n) {
    return n ? height(n->left) - height(n->right) : 0;
}
void updateHeight(struct Node *n) {
    n->height = 1 + maxInt(height(n->left), height(n->right));
}

struct Node *newNode(int key) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->key = key;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

struct Node *rightRotate(struct Node *y) { /* LL case */
    struct Node *x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

struct Node *leftRotate(struct Node *x) { /* RR case */
    struct Node *y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

/* Rebalance a node after insert/delete, return new subtree root. */
struct Node *rebalance(struct Node *n) {
    int bf;
    updateHeight(n);
    bf = balanceFactor(n);
    if (bf > 1 && balanceFactor(n->left) >= 0) return rightRotate(n);            /* LL */
    if (bf > 1 && balanceFactor(n->left) < 0) {                                  /* LR */
        n->left = leftRotate(n->left);
        return rightRotate(n);
    }
    if (bf < -1 && balanceFactor(n->right) <= 0) return leftRotate(n);           /* RR */
    if (bf < -1 && balanceFactor(n->right) > 0) {                                /* RL */
        n->right = rightRotate(n->right);
        return leftRotate(n);
    }
    return n;
}

struct Node *insertNode(struct Node *n, int key) {
    if (n == NULL) return newNode(key);
    if (key < n->key) n->left = insertNode(n->left, key);
    else if (key > n->key) n->right = insertNode(n->right, key);
    else return n; /* duplicate keys not allowed */
    return rebalance(n);
}

struct Node *minNode(struct Node *n) {
    while (n->left != NULL) n = n->left;
    return n;
}

struct Node *deleteNode(struct Node *n, int key) {
    if (n == NULL) return NULL;
    if (key < n->key) {
        n->left = deleteNode(n->left, key);
    } else if (key > n->key) {
        n->right = deleteNode(n->right, key);
    } else {
        if (n->left == NULL || n->right == NULL) { /* 0 or 1 child */
            struct Node *child = n->left ? n->left : n->right;
            free(n);
            return child;
        }
        /* 2 children: replace with inorder successor, delete successor */
        struct Node *succ = minNode(n->right);
        n->key = succ->key;
        n->right = deleteNode(n->right, succ->key);
    }
    return rebalance(n);
}

int searchNode(struct Node *n, int key) {
    if (n == NULL) return 0;
    if (key == n->key) return 1;
    return key < n->key ? searchNode(n->left, key) : searchNode(n->right, key);
}

void inorder(struct Node *n) {
    if (n) { inorder(n->left); printf("%d ", n->key); inorder(n->right); }
}
void preorder(struct Node *n) {
    if (n) { printf("%d ", n->key); preorder(n->left); preorder(n->right); }
}

int main(void) {
    struct Node *root = NULL;
    int keys[] = {10, 20, 30, 40, 50, 25}; /* triggers RR and RL rotations */
    int n = sizeof(keys) / sizeof(keys[0]);
    int i;

    printf("Inserting:");
    for (i = 0; i < n; i++) {
        printf(" %d", keys[i]);
        root = insertNode(root, keys[i]);
    }
    printf("\nInorder   : "); inorder(root);
    printf("\nPreorder  : "); preorder(root);
    printf("\nRoot      : %d (height %d, balance factor %d)\n",
           root->key, height(root), balanceFactor(root));

    printf("Search 25 : %s\n", searchNode(root, 25) ? "Found" : "Not found");
    printf("Search 99 : %s\n", searchNode(root, 99) ? "Found" : "Not found");

    printf("Deleting 30 and 10...\n");
    root = deleteNode(root, 30);
    root = deleteNode(root, 10);
    printf("Inorder   : "); inorder(root);
    printf("\nPreorder  : "); preorder(root);
    printf("\nRoot      : %d (height %d, balance factor %d)\n",
           root->key, height(root), balanceFactor(root));
    return 0;
}

/* Sample Output:
Inserting: 10 20 30 40 50 25
Inorder   : 10 20 25 30 40 50
Preorder  : 30 20 10 25 40 50
Root      : 30 (height 3, balance factor 0)
Search 25 : Found
Search 99 : Not found
Deleting 30 and 10...
Inorder   : 20 25 40 50
Preorder  : 40 20 25 50
Root      : 40 (height 3, balance factor 1)
*/

#ifndef BST_H
#define BST_H

#include <stdbool.h>

typedef struct Node {
	int key;
	int height;

	struct Node *left;
	struct Node *right;
} Node;

typedef struct {
	Node *root;
} BST;

/* Public API */

BST *bst_create(void);
void bst_destroy(BST *tree);

bool bst_insert(BST *tree, int key);
Node *bst_search(BST *tree, int key);
bool bst_delete(BST *tree, int key);

void bst_preorder(BST *tree);
void bst_inorder(BST *tree);
void bst_postorder(BST *tree);

#endif

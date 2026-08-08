#include "bst.h"
#include <stdio.h>
#include <stdlib.h>


static Node *create_node(int key)
{
	Node *node = malloc(sizeof(Node));

	if (node == NULL)
		return NULL;

	node->key = key;
	node->height = 1;

	node->left = NULL;
	node->right = NULL;

	return node;
}

static int height(Node *root)
{
	if (root == NULL)
		return 0;

	return root->height;
}

static int max(int a, int b)
{
	return a > b ? a : b;
}

static void update_height(Node *root)
{
	root->height = 1 + max(
		height(root->left),
		height(root->right)
	);
}

static int balance_factor(Node *root)
{
	if (root == NULL)
		return 0;

	return height(root->left) - height(root->right);
}

static Node *rotate_right(Node *root)
{
	Node *child = root->left;

	root->left = child->right;
	child->right = root;

	update_height(root);
	update_height(child);

	return child;
}

static Node *rotate_left(Node *root)
{
	Node *child = root->right;

	root->right = child->left;
	child->left = root;

	update_height(root);
	update_height(child);

	return child;
}

BST *bst_create(void)
{
	BST *tree = malloc(sizeof(BST));

	if (tree == NULL)
		return NULL;

	tree->root = NULL;

	return tree;
}

static Node *search(Node *root, int key)
{
	if (root == NULL)
		return NULL;

	if (key == root->key)
		return root;

	if (key < root->key)
		return search(root->left, key);

	return search(root->right, key);
}

Node *bst_search(BST *tree, int key)
{
	return search(tree->root, key);
}

static Node *insert(Node *root, int key)
{
	if (root == NULL)
		return create_node(key);

	if (key < root->key)
		root->left = insert(root->left, key);

	else if (key > root->key)
		root->right = insert(root->right, key);

	else 
		return root;

	update_height(root);

	int balance = balance_factor(root);

	/* Left-Left */
	if (balance > 1 && key < root->left->key)
		return rotate_right(root);

	/* Right-Right */
	if (balance < -1 && key > root->right->key)
		return rotate_left(root);

	/* Left-Right */
	if (balance > 1 && key > root->left->key)
	{
		root->left = rotate_left(root->left);

		return rotate_right(root);
	}

	/* Right-Left */
	if (balance < -1 && key < root->right->key)
	{
		root->right = rotate_right(root->right);

		return rotate_left(root);
	}

	return root;
}

bool bst_insert(BST *tree, int key)
{
	tree->root = insert(tree->root, key);

	return tree->root != NULL;
}

static void inorder(Node *root)
{
	if (root == NULL)
		return;

	inorder(root->left);
	printf("%d ", root->key);
	inorder(root->right);
}

void bst_inorder(BST *tree)
{
	inorder(tree->root);
	printf("\n");
}

static void preorder(Node *root)
{
	if (root == NULL)
		return;

	printf("%d ", root->key);
	preorder(root->left);
	preorder(root->right);
}

void bst_preorder(BST *tree)
{
	preorder(tree->root);
	printf("\n");
}

static void postorder(Node *root)
{

	if (root == NULL)
		return;

	postorder(root->left);
	postorder(root->right);
	printf("%d ", root->key);
}

void bst_postorder(BST *tree)
{
	postorder(tree->root);
	printf("\n");
}

static void destroy(Node *root)
{
	if (root == NULL)
		return;

	destroy(root->left);
	destroy(root->right);

	free(root);
}

void bst_destroy(BST *tree)
{
	if (tree == NULL)
		return;

	destroy(tree->root);

	free(tree);
}

static Node *delete(Node *root, int key)
{
	if (root == NULL)
		return NULL;

	/*
	*  Find the node.
	*/
	if (key < root->key)
	{
		root->left = delete(root->left, key);
	}
	else if (key > root->key)
	{
		root->right = delete(root->right, key);
	}
	else
	{
		/*
		*   Case 1:
		*   No children.
		*/
		if (root->left == NULL && root->right == NULL)
		{
			free(root);
			return NULL;
		}

		/*
		 *   Case 2:
		 *   only right child.
		*/
		if (root->left == NULL)
		{
			Node *child = root->right;

			free(root);

			return child;
		}

		/*
		 *   Case 3:
		 *   only left child
		*/
		if (root->right == NULL)
		{
			Node *child = root->left;

			free(root);
			
			return child;
		}

		/*
		 *   Case 4:
		 *   Two children.
		 *
		 *   find the smallest node
		 *   in the right subtree
		*/
		Node *successor = root->right;

		while (successor->left != NULL)
			successor = successor->left;

		/*
		 *   Replace this node's key
		 *   with the sucessor's key
		*/
		root->key = successor->key;

		/*
		 *   Delete the original sucessor.
		*/
		root->right = delete(root->right, successor->key);
	}

	update_height(root);

	int balance = balance_factor(root);

	/* left-left */
	if (balance > 1 && balance_factor(root->left) >= 0)
		return rotate_right(root);

	if (balance > 1 && balance_factor(root->left) <0)
	{
		root->left = rotate_left(root->left);
		
		return rotate_right(root);
	}

	if (balance < -1 && balance_factor(root->right) <= 0)
		return rotate_left(root);

	if (balance < -1 && balance_factor(root->right) > 0)
	{
		root->right = rotate_right(root->right);

		return rotate_left(root);
	}

	return root;
}

bool bst_delete(BST *tree, int key)
{
	if (tree == NULL)
		return false;

	if (bst_search(tree, key) == NULL)
		return false;

	tree->root = delete(tree->root, key);

	return true;
}

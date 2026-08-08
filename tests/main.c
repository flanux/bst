#include <stdio.h>
#include "bst.h"

static void test_ll(void)
{
	BST *tree = bst_create();

	bst_insert(tree, 8);
	bst_insert(tree, 6);
	bst_insert(tree, 4);

	printf("LL: \n");
	bst_preorder(tree);
	bst_inorder(tree);
	bst_postorder(tree);

	bst_destroy(tree);
}

static void test_rr(void)
{
	BST *tree = bst_create();

	bst_insert(tree, 4);
	bst_insert(tree, 6);
	bst_insert(tree, 8);

	printf("RR: \n");
	bst_preorder(tree);
	bst_inorder(tree);
	bst_postorder(tree);

	bst_destroy(tree);
}

static void test_lr(void)
{
	BST *tree = bst_create();

	bst_insert(tree, 8);
	bst_insert(tree, 4);
	bst_insert(tree, 6);

	printf("RR: \n");
	bst_preorder(tree);
	bst_inorder(tree);
	bst_postorder(tree);

	bst_destroy(tree);
}

static void test_rl(void)
{
	BST *tree = bst_create();

	bst_insert(tree, 4);
	bst_insert(tree, 8);
	bst_insert(tree, 6);

	printf("RR: \n");
	bst_preorder(tree);
	bst_inorder(tree);
	bst_postorder(tree);

	bst_destroy(tree);
}

static void test_delete_balance(void)
{
    BST *tree = bst_create();

    bst_insert(tree, 8);
    bst_insert(tree, 4);
    bst_insert(tree, 12);
    bst_insert(tree, 2);
    bst_insert(tree, 6);
    bst_insert(tree, 10);
    bst_insert(tree, 14);

    printf("Before deletion:\n");
    bst_preorder(tree);
    bst_inorder(tree);

    bst_delete(tree, 14);
    bst_delete(tree, 12);

    printf("\nAfter deletion:\n");
    bst_preorder(tree);
    bst_inorder(tree);

    bst_destroy(tree);
}

static void test_delete_rotation(void)
{
    BST *tree = bst_create();

    bst_insert(tree, 4);
    bst_insert(tree, 2);
    bst_insert(tree, 6);
    bst_insert(tree, 1);
    bst_insert(tree, 3);
    bst_insert(tree, 0);

    printf("Before deletion:\n");
    bst_preorder(tree);
    bst_inorder(tree);

    bst_delete(tree, 6);

    printf("\nAfter deletion:\n");
    bst_preorder(tree);
    bst_inorder(tree);

    bst_destroy(tree);
}

int main()
{
	test_ll();
	printf("\n");

	test_rr();
	printf("\n");

	test_lr();
	printf("\n");

	test_rl();
	printf("\n");

	test_delete_balance();
	printf("\n");

	test_delete_rotation();

	return 0;
}

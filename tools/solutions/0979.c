//// h
/* The n nodes hold n coins in total. Returns the fewest moves of a coin along an edge until each node has one coin. */
int distribute_coins(const TreeNode *root);
//// v1
/* Coins minus nodes of a subtree. */
static int balance(const TreeNode *node) {
    return node ? node->val - 1 + balance(node->left) + balance(node->right) : 0;
}

int distribute_coins(const TreeNode *root) {
    if (!root) return 0;
    return abs(balance(root)) + distribute_coins(root->left) + distribute_coins(root->right);
}
//// v2
/* Returns the coins minus the nodes of a subtree: so many coins cross the edge above it. */
static int surplus(const TreeNode *node, int *moves) {
    if (!node) return 0;
    int l = surplus(node->left, moves), r = surplus(node->right, moves);
    *moves += abs(l) + abs(r);
    return node->val - 1 + l + r;
}

int distribute_coins(const TreeNode *root) {
    int moves = 0;
    surplus(root, &moves);
    return moves;
}
//// test
static int moves_and_free(TreeNode *root) {
    int result = distribute_coins(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, moves_and_free(TREE(3, 0, 0)));
    CHECK_INT(3, moves_and_free(TREE(0, 3, 0)));
    CHECK_INT(2, moves_and_free(TREE(1, 0, 2)));
    CHECK_INT(0, moves_and_free(TREE(1)));
    CHECK_INT(4, moves_and_free(TREE(1, 0, 0, NIL, 3)));
}

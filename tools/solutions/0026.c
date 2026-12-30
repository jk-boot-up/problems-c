//// h
/* Removes duplicates from the sorted nums in place and returns how many distinct values are left at the front. */
int remove_duplicates(int *nums, int n);
//// v1
/* An unbalanced binary search tree would degrade on sorted input, so the set is a treap: random priorities balance it. */
typedef struct Node {
    int val;
    int priority;
    struct Node *left, *right;
} Node;

static Node *insert(Node *t, int val) {
    if (!t) {
        t = xcalloc(1, sizeof *t);
        t->val = val;
        t->priority = rand();
    } else if (val < t->val) {
        t->left = insert(t->left, val);
        if (t->left->priority > t->priority) { /* rotate right */
            Node *l = t->left;
            t->left = l->right;
            l->right = t;
            return l;
        }
    } else if (val > t->val) {
        t->right = insert(t->right, val);
        if (t->right->priority > t->priority) { /* rotate left */
            Node *r = t->right;
            t->right = r->left;
            r->left = t;
            return r;
        }
    }
    return t; /* an equal value is already in the set */
}

/* Writes the values in order and frees the tree. */
static int drain(Node *t, int *out, int k) {
    if (!t) return k;
    k = drain(t->left, out, k);
    out[k++] = t->val;
    k = drain(t->right, out, k);
    free(t);
    return k;
}

int remove_duplicates(int *nums, int n) {
    Node *unique = NULL;
    for (int i = 0; i < n; i++) unique = insert(unique, nums[i]);
    return drain(unique, nums, 0);
}
//// v2
int remove_duplicates(int *nums, int n) {
    int k = 1;
    for (int i = 1; i < n; i++) {
        if (nums[i] != nums[k - 1]) {
            nums[k++] = nums[i];
        }
    }
    return k;
}
//// sub
A `TreeSet` => A balanced search tree used as a set (here a treap)
//// test
TEST(example1) {
    int nums[] = {1, 1, 2};
    int k = remove_duplicates(nums, 3);
    CHECK_ARR(nums, k, 1, 2);
}

TEST(example2) {
    int nums[] = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = remove_duplicates(nums, 10);
    CHECK_ARR(nums, k, 0, 1, 2, 3, 4);
}

TEST(single_element) {
    CHECK_INT(1, remove_duplicates(INTS(5)));
}

TEST(all_same) {
    CHECK_INT(1, remove_duplicates(INTS(2, 2, 2, 2)));
}

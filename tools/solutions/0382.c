//// h
/* Picks random nodes of a list. Release it with random_node_free, which does not release the list. */
typedef struct RandomNode RandomNode;

/* The list has at least one node and must exist as long as the object. */
RandomNode *random_node_create(const ListNode *head);
/* Returns the value of a random node; all nodes are equally likely. Seed it with srand. */
int random_node_get(const RandomNode *r);
void random_node_free(RandomNode *r);
//// v1
struct RandomNode {
    Vec values;
};

RandomNode *random_node_create(const ListNode *head) {
    RandomNode *r = xcalloc(1, sizeof *r);
    for (; head; head = head->next) vec_push(&r->values, head->val);
    return r;
}

int random_node_get(const RandomNode *r) { return r->values.data[rand() % r->values.len]; }

void random_node_free(RandomNode *r) {
    vec_free(&r->values);
    free(r);
}
//// v2
struct RandomNode {
    const ListNode *head;
};

RandomNode *random_node_create(const ListNode *head) {
    RandomNode *r = xmalloc(sizeof *r);
    r->head = head;
    return r;
}

int random_node_get(const RandomNode *r) {
    int pick = r->head->val, i = 1;
    for (const ListNode *n = r->head->next; n; n = n->next) {
        i++;
        if (rand() % i == 0) pick = n->val;
    }
    return pick;
}

void random_node_free(RandomNode *r) { free(r); }
//// sub
Copy the values into a list in the create function. `getRandom` returns a uniformly random index's value. => `random_node_create` copies the values into an array. `random_node_get` returns the value at a uniformly random index.
//// test
TEST(single_node) {
    ListNode *list = LIST(5);
    RandomNode *r = random_node_create(list);
    CHECK_INT(5, random_node_get(r));
    random_node_free(r);
    list_free(list);
}

TEST(roughly_uniform) {
    srand(42);
    ListNode *list = LIST(1, 2, 3, 4);
    RandomNode *r = random_node_create(list);
    int seen[5] = {0};
    for (int i = 0; i < 40000; i++) seen[random_node_get(r)]++;
    for (int v = 1; v <= 4; v++) CHECK(abs(seen[v] - 10000) < 800);
    random_node_free(r);
    list_free(list);
}

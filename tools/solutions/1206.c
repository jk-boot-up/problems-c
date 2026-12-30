//// h
/* A sorted collection of numbers >= 0 that may contain a number several times. Release it with skiplist_free. */
typedef struct Skiplist Skiplist;

Skiplist *skiplist_create(void);
bool skiplist_search(const Skiplist *list, int target);
void skiplist_add(Skiplist *list, int num);
/* Removes num once; returns false if it is not there. */
bool skiplist_erase(Skiplist *list, int num);
void skiplist_free(Skiplist *list);
//// v1
typedef struct Node {
    int val;
    struct Node *next;
} Node;

struct Skiplist {
    Node *first;
};

Skiplist *skiplist_create(void) { return xcalloc(1, sizeof(Skiplist)); }

/* Returns the link to the first node that is not smaller than num. */
static Node **link_to(const Skiplist *list, int num) {
    Node **link = (Node **)&list->first;
    while (*link && (*link)->val < num) link = &(*link)->next;
    return link;
}

bool skiplist_search(const Skiplist *list, int target) {
    const Node *node = *link_to(list, target);
    return node && node->val == target;
}

void skiplist_add(Skiplist *list, int num) {
    Node **link = link_to(list, num), *node = xmalloc(sizeof *node);
    *node = (Node){num, *link};
    *link = node;
}

bool skiplist_erase(Skiplist *list, int num) {
    Node **link = link_to(list, num), *node = *link;
    if (!node || node->val != num) return false;
    *link = node->next;
    free(node);
    return true;
}

void skiplist_free(Skiplist *list) {
    for (Node *n = list->first, *next; n; n = next) {
        next = n->next;
        free(n);
    }
    free(list);
}
//// v2
#define LEVELS 16

typedef struct Node {
    int val, height;
    struct Node *next[]; /* one pointer per level */
} Node;

struct Skiplist {
    Node *head; /* has all levels and stands in front of all numbers */
};

static Node *create_node(int val, int height) {
    Node *node = xcalloc(1, sizeof *node + (size_t)height * sizeof node->next[0]);
    node->val = val;
    node->height = height;
    return node;
}

Skiplist *skiplist_create(void) {
    Skiplist *list = xmalloc(sizeof *list);
    list->head = create_node(-1, LEVELS);
    return list;
}

/* Finds, on every level, the last node with a value smaller than num. */
static void find_path(const Skiplist *list, int num, Node *path[LEVELS]) {
    Node *at = list->head;
    for (int l = LEVELS - 1; l >= 0; l--) {
        while (at->next[l] && at->next[l]->val < num) at = at->next[l];
        path[l] = at;
    }
}

bool skiplist_search(const Skiplist *list, int target) {
    Node *path[LEVELS];
    find_path(list, target, path);
    const Node *node = path[0]->next[0];
    return node && node->val == target;
}

void skiplist_add(Skiplist *list, int num) {
    Node *path[LEVELS];
    int height = 1;
    find_path(list, num, path);
    while (height < LEVELS && rand() % 2 == 0) height++;
    Node *node = create_node(num, height);
    for (int l = 0; l < height; l++) {
        node->next[l] = path[l]->next[l];
        path[l]->next[l] = node;
    }
}

bool skiplist_erase(Skiplist *list, int num) {
    Node *path[LEVELS];
    find_path(list, num, path);
    Node *node = path[0]->next[0];
    if (!node || node->val != num) return false;
    for (int l = 0; l < node->height; l++) path[l]->next[l] = node->next[l];
    free(node);
    return true;
}

void skiplist_free(Skiplist *list) {
    for (Node *n = list->head, *next; n; n = next) {
        next = n->next[0];
        free(n);
    }
    free(list);
}
//// test
TEST(example) {
    Skiplist *s = skiplist_create();
    for (int x = 1; x <= 3; x++) skiplist_add(s, x);
    CHECK(!skiplist_search(s, 0));
    skiplist_add(s, 4);
    CHECK(skiplist_search(s, 1));
    CHECK(!skiplist_erase(s, 0));
    CHECK(skiplist_erase(s, 1));
    CHECK(!skiplist_search(s, 1));
    skiplist_add(s, 3);
    CHECK(skiplist_erase(s, 3));
    CHECK(skiplist_search(s, 3));
    CHECK(skiplist_erase(s, 3));
    CHECK(!skiplist_search(s, 3));
    skiplist_free(s);
}

TEST(matches_counts) {
    Skiplist *s = skiplist_create();
    int count[50] = {0};
    unsigned seed = 5;
    for (int i = 0; i < 2000; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = (int)(seed / 65536 % 50);
        if (seed / 8388608 % 2 == 0) {
            skiplist_add(s, x);
            count[x]++;
        } else {
            CHECK_INT(count[x] > 0, skiplist_erase(s, x));
            if (count[x] > 0) count[x]--;
        }
    }
    for (int x = 0; x < 50; x++) CHECK_INT(count[x] > 0, skiplist_search(s, x));
    skiplist_free(s);
}

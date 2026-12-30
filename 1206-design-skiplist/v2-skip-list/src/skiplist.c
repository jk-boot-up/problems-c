#include "skiplist.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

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

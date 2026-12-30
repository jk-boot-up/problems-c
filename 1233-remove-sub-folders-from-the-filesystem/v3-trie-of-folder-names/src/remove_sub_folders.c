#include "remove_sub_folders.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

typedef struct {
    StrMap children; /* name -> pointer to the node */
    const char *path; /* set if this is one of the folders */
} Node;

static Node *child_of(Node *node, const char *name) {
    long long *child = smap_at(&node->children, name);
    if (!*child) *child = (intptr_t)xcalloc(1, sizeof(Node));
    return (Node *)(intptr_t)*child;
}

/* Adds the topmost folders to out. */
static void collect(const Node *node, StrVec *out) {
    if (node->path) {
        strvec_push(out, copy_str(node->path));
        return;
    }
    for (MapEntry *e = NULL; (e = smap_next(&node->children, e));) collect((const Node *)(intptr_t)e->value, out);
}

static void free_node(Node *node) {
    for (MapEntry *e = NULL; (e = smap_next(&node->children, e));) free_node((Node *)(intptr_t)e->value);
    smap_free(&node->children);
    free(node);
}

StrVec remove_subfolders(char *const *folders, int n) {
    Node *root = xcalloc(1, sizeof *root);
    for (int i = 0; i < n; i++) {
        Node *at = root;
        char *names = copy_str(folders[i]);
        for (char *name = strtok(names, "/"); name; name = strtok(NULL, "/")) at = child_of(at, name);
        at->path = folders[i];
        free(names);
    }
    StrVec out = {0};
    collect(root, &out);
    free_node(root);
    return out;
}

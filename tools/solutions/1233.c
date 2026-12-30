//// h
/*
 * Each of the n different folders is a path like "/a/b", whose names consist of small letters. Returns the folders that do
 * not lie in another one, in any order.
 */
StrVec remove_subfolders(char *const *folders, int n);
//// v1
StrVec remove_subfolders(char *const *folders, int n) {
    StrMap all = {0};
    StrVec out = {0};
    for (int i = 0; i < n; i++) smap_add(&all, folders[i]);
    for (int i = 0; i < n; i++) {
        char *path = copy_str(folders[i]), *slash;
        bool inside = false;
        while (!inside && (slash = strrchr(path, '/')) != path) {
            *slash = '\0'; /* now the path of the parent */
            inside = smap_has(&all, path);
        }
        if (!inside) strvec_push(&out, copy_str(folders[i]));
        free(path);
    }
    smap_free(&all);
    return out;
}
//// v2
StrVec remove_subfolders(char *const *folders, int n) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, folders, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    StrVec out = {0};
    size_t length = 0; /* of the last folder in out */
    for (int i = 0; i < n; i++) {
        bool inside = i > 0 && strncmp(sorted[i], out.data[out.len - 1], length) == 0 && sorted[i][length] == '/';
        if (inside) continue;
        strvec_push(&out, copy_str(sorted[i]));
        length = strlen(sorted[i]);
    }
    free(sorted);
    return out;
}
//// v3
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
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[/a,/c/d,/c/f]", remove_subfolders(STRS("/a", "/a/b", "/c/d", "/c/d/e", "/c/f")));
    CHECK_STRVEC_ANY("[/a]", remove_subfolders(STRS("/a", "/a/b/c", "/a/b/d")));
    CHECK_STRVEC_ANY("[/a/b/c,/a/b/ca,/a/b/d]", remove_subfolders(STRS("/a/b/c", "/a/b/ca", "/a/b/d")));
}

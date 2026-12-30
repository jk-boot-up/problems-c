//// h
/*
 * Each of the n paths is a list of folder names from the root; the path of every parent folder is also given. Folders that
 * contain the same subfolders (at least one, with the same content) are deleted, all at once. Returns the indices of the
 * paths that are left, in any order. The caller frees them.
 */
Vec delete_duplicate_folder(const StrVec *paths, int n);
//// v1
typedef struct Folder Folder;
struct Folder {
    const char *name;
    int path;                  /* index of its path */
    Folder *first, *last;      /* the subfolders, sorted by name */
    Folder *next;              /* the next one in the same folder */
    char *text;                /* everything inside */
};

/* Compares two paths name by name. */
static int cmp_path(const void *a, const void *b) {
    const StrVec *p = *(const StrVec *const *)a, *q = *(const StrVec *const *)b;
    for (int i = 0; i < p->len && i < q->len; i++) {
        int order = strcmp(p->data[i], q->data[i]);
        if (order != 0) return order;
    }
    return cmp_int(&p->len, &q->len);
}

/* Builds the tree of folders. In sorted order, a known folder is always the last one added to its parent. */
static Folder *build(const StrVec *paths, int n) {
    const StrVec **sorted = xmalloc((size_t)n * sizeof *sorted);
    for (int i = 0; i < n; i++) sorted[i] = &paths[i];
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_path);
    Folder *root = xcalloc(1, sizeof *root);
    for (int i = 0; i < n; i++) {
        Folder *folder = root;
        for (int k = 0; k < sorted[i]->len; k++) {
            const char *name = sorted[i]->data[k];
            if (!folder->last || strcmp(folder->last->name, name) != 0) {
                Folder *added = xcalloc(1, sizeof *added);
                added->name = name;
                if (folder->last) folder->last->next = added; else folder->first = added;
                folder->last = added;
            }
            folder = folder->last;
        }
        folder->path = (int)(sorted[i] - paths);
    }
    free(sorted);
    return root;
}

/* Writes the text of the folder and of all below it, and counts the texts that are not empty. */
static void write_text(Folder *folder, StrMap *count) {
    StrBuf text = {0};
    for (Folder *child = folder->first; child; child = child->next) {
        write_text(child, count);
        sb_str(&text, child->name);
        sb_char(&text, '(');
        sb_str(&text, child->text);
        sb_char(&text, ')');
    }
    folder->text = sb_take(&text);
    if (folder->first) ++*smap_at(count, folder->text);
}

static void collect(const Folder *folder, const StrMap *count, Vec *kept) {
    for (const Folder *child = folder->first; child; child = child->next) {
        if (smap_get(count, child->text, 0) > 1) continue;
        vec_push(kept, child->path);
        collect(child, count, kept);
    }
}

static void folder_free(Folder *folder) {
    for (Folder *child = folder->first, *next; child; child = next) {
        next = child->next;
        folder_free(child);
    }
    free(folder->text);
    free(folder);
}

Vec delete_duplicate_folder(const StrVec *paths, int n) {
    Folder *root = build(paths, n);
    StrMap count = {0};
    Vec kept = {0};
    write_text(root, &count);
    collect(root, &count, &kept);
    folder_free(root);
    smap_free(&count);
    return kept;
}
//// v2
typedef struct Folder Folder;
struct Folder {
    const char *name;
    int path;             /* index of its path */
    Folder *first, *last; /* the subfolders, sorted by name */
    Folder *next;         /* the next one in the same folder */
    int shape;            /* the same number for the same content, 0 if empty */
};

/* Compares two paths name by name. */
static int cmp_path(const void *a, const void *b) {
    const StrVec *p = *(const StrVec *const *)a, *q = *(const StrVec *const *)b;
    for (int i = 0; i < p->len && i < q->len; i++) {
        int order = strcmp(p->data[i], q->data[i]);
        if (order != 0) return order;
    }
    return cmp_int(&p->len, &q->len);
}

/* Builds the tree of folders. In sorted order, a known folder is always the last one added to its parent. */
static Folder *build(const StrVec *paths, int n) {
    const StrVec **sorted = xmalloc((size_t)n * sizeof *sorted);
    for (int i = 0; i < n; i++) sorted[i] = &paths[i];
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_path);
    Folder *root = xcalloc(1, sizeof *root);
    for (int i = 0; i < n; i++) {
        Folder *folder = root;
        for (int k = 0; k < sorted[i]->len; k++) {
            const char *name = sorted[i]->data[k];
            if (!folder->last || strcmp(folder->last->name, name) != 0) {
                Folder *added = xcalloc(1, sizeof *added);
                added->name = name;
                if (folder->last) folder->last->next = added; else folder->first = added;
                folder->last = added;
            }
            folder = folder->last;
        }
        folder->path = (int)(sorted[i] - paths);
    }
    free(sorted);
    return root;
}

/* Numbers the shapes of the folder and of all below it; count is the number of folders with each shape. */
static void number(Folder *folder, StrMap *shapes, HashMap *count) {
    if (!folder->first) return;
    StrBuf text = {0};
    for (Folder *child = folder->first; child; child = child->next) {
        number(child, shapes, count);
        sb_str(&text, child->name);
        sb_int(&text, child->shape);
        sb_char(&text, '/');
    }
    char *key = sb_take(&text);
    if (!smap_has(shapes, key)) smap_put(shapes, key, shapes->map.size + 1);
    folder->shape = (int)smap_get(shapes, key, 0);
    ++*map_at(count, folder->shape);
    free(key);
}

static void collect(const Folder *folder, const HashMap *count, Vec *kept) {
    for (const Folder *child = folder->first; child; child = child->next) {
        if (map_get(count, child->shape, 0) > 1) continue;
        vec_push(kept, child->path);
        collect(child, count, kept);
    }
}

static void folder_free(Folder *folder) {
    for (Folder *child = folder->first, *next; child; child = next) {
        next = child->next;
        folder_free(child);
    }
    free(folder);
}

Vec delete_duplicate_folder(const StrVec *paths, int n) {
    Folder *root = build(paths, n);
    StrMap shapes = {0};
    HashMap count = {0};
    Vec kept = {0};
    number(root, &shapes, &count);
    collect(root, &count, &kept);
    folder_free(root);
    smap_free(&shapes);
    map_free(&count);
    return kept;
}
//// sub
the children are kept sorted. => sorting the paths puts the children in order.
//// test
#define PATH(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

static Vec kept(const StrVec *paths, int n) {
    Vec out = delete_duplicate_folder(paths, n);
    sort_ints(out.data, out.len);
    return out;
}

TEST(examples) {
    StrVec a[] = {PATH("a"), PATH("c"), PATH("d"), PATH("a", "b"), PATH("c", "b"), PATH("d", "a")};
    StrVec b[] = {PATH("a"), PATH("c"), PATH("a", "b"), PATH("c", "b"), PATH("a", "b", "x"), PATH("a", "b", "x", "y"),
                  PATH("w"), PATH("w", "y")};
    StrVec c[] = {PATH("a", "b"), PATH("c", "d"), PATH("c"), PATH("a")};
    CHECK_VEC("[2,5]", kept(a, 6));
    CHECK_VEC("[0,1,2,3]", kept(b, 8));
    CHECK_VEC("[0,1,2,3]", kept(c, 4));
}

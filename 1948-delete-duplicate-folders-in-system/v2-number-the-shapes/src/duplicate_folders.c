#include "duplicate_folders.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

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

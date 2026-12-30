#include "accounts_merge.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int accounts_merge(const StrVec *accounts, int n, StrVec *merged) {
    int *parent = xmalloc((size_t)n * sizeof *parent), count = 0;
    StrMap owner = {0}; /* email -> the first account with it */
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        for (int k = 1; k < accounts[i].len; k++) {
            const long long *first = smap_find(&owner, accounts[i].data[k]);
            if (first) parent[find(parent, i)] = find(parent, (int)*first);
            else smap_put(&owner, accounts[i].data[k], i);
        }
    }
    StrVec *groups = xcalloc((size_t)n, sizeof *groups);
    for (MapEntry *e = smap_next(&owner, NULL); e; e = smap_next(&owner, e)) {
        int root = find(parent, (int)e->value);
        if (groups[root].len == 0) strvec_push(&groups[root], copy_str(accounts[root].data[0]));
        strvec_push(&groups[root], copy_str(e->str));
    }
    for (int i = 0; i < n; i++) {
        if (groups[i].len == 0) continue;
        qsort(groups[i].data + 1, (size_t)groups[i].len - 1, sizeof *groups[i].data, cmp_str);
        merged[count++] = groups[i];
    }
    free(parent);
    free(groups);
    smap_free(&owner);
    return count;
}

#include "accounts_merge.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

int accounts_merge(const StrVec *accounts, int n, StrVec *merged) {
    StrMap id_of = {0}; /* email -> its number */
    Vec2 graph = {0};
    for (int i = 0; i < n; i++) {
        int first = 0;
        for (int k = 1; k < accounts[i].len; k++) {
            const char *email = accounts[i].data[k];
            int id = (int)smap_get(&id_of, email, graph.len);
            if (id == graph.len) {
                smap_put(&id_of, email, id);
                vec2_push(&graph, (Vec){0});
            }
            if (k == 1) first = id;
            vec_push(&graph.data[first], id);
            vec_push(&graph.data[id], first);
        }
    }
    const char **email_of = xmalloc((size_t)graph.len * sizeof *email_of);
    for (MapEntry *e = smap_next(&id_of, NULL); e; e = smap_next(&id_of, e)) email_of[e->value] = e->str;
    bool *seen = xcalloc((size_t)graph.len, sizeof *seen);
    int *stack = xmalloc((size_t)graph.len * sizeof *stack), count = 0;
    for (int i = 0; i < n; i++) {
        int start = (int)smap_get(&id_of, accounts[i].data[1], 0), size = 0;
        if (seen[start]) continue;
        StrVec person = {0};
        strvec_push(&person, copy_str(accounts[i].data[0]));
        seen[start] = true;
        stack[size++] = start;
        while (size > 0) {
            int id = stack[--size];
            strvec_push(&person, copy_str(email_of[id]));
            for (int k = 0; k < graph.data[id].len; k++) {
                int next = graph.data[id].data[k];
                if (seen[next]) continue;
                seen[next] = true;
                stack[size++] = next;
            }
        }
        qsort(person.data + 1, (size_t)person.len - 1, sizeof *person.data, cmp_str);
        merged[count++] = person;
    }
    smap_free(&id_of);
    vec2_free(&graph);
    free(email_of);
    free(seen);
    free(stack);
    return count;
}

#include "tree_infection_time.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"
#include "vec.h"

/* Numbers the nodes in preorder and stores the neighbours of each one. */
static void build(const TreeNode *node, int parent, HashMap *number_of, Vec2 *graph) {
    if (!node) return;
    int number = graph->len;
    map_put(number_of, node->val, number);
    vec2_push(graph, (Vec){0});
    if (parent >= 0) {
        vec_push(&graph->data[number], parent);
        vec_push(&graph->data[parent], number);
    }
    build(node->left, number, number_of, graph);
    build(node->right, number, number_of, graph);
}

int amount_of_time(const TreeNode *root, int start) {
    HashMap number_of = {0}; /* value -> number of its node */
    Vec2 graph = {0};
    build(root, -1, &number_of, &graph);
    bool *sick = xcalloc((size_t)graph.len, sizeof *sick);
    int *queue = xmalloc((size_t)graph.len * sizeof *queue), head = 0, tail = 0, minutes = -1;
    queue[tail++] = (int)map_get(&number_of, start, 0);
    sick[queue[0]] = true;
    while (head < tail) {
        minutes++;
        for (int level_end = tail; head < level_end; head++) {
            const Vec *next = &graph.data[queue[head]];
            for (int i = 0; i < next->len; i++) {
                if (sick[next->data[i]]) continue;
                sick[next->data[i]] = true;
                queue[tail++] = next->data[i];
            }
        }
    }
    map_free(&number_of);
    vec2_free(&graph);
    free(sick);
    free(queue);
    return minutes;
}

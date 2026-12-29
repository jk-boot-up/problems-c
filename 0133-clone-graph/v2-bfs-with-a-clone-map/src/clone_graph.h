#ifndef CLONE_GRAPH_H
#define CLONE_GRAPH_H

/* Node of an undirected graph, with a value from 1 to 100 that no other node has. */
typedef struct Node {
    int val;
    int count; /* number of neighbors */
    struct Node **neighbors;
} Node;

/* Copies the graph reachable from node. The caller frees every copy and its neighbors array. */
Node *clone_graph(const Node *node);

#endif

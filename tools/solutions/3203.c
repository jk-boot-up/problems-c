//// h
/*
 * Two trees with m and n edges have the nodes 0 to m and 0 to n. Joins them by one edge and returns the smallest possible
 * length of the longest path in the new tree.
 */
int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n);
//// v1
static void radius_and_diameter(int (*edges)[2], int edge_count, int *radius, int *diameter) {
    int n = edge_count + 1;
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < edge_count; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int (*queue)[3] = xmalloc((size_t)n * sizeof *queue); /* node, the node before it, distance */
    *radius = n;
    *diameter = 0;
    for (int start = 0; start < n; start++) {
        int tail = 1;
        queue[0][0] = start;
        queue[0][1] = -1;
        queue[0][2] = 0;
        for (int head = 0; head < tail; head++) {
            const Vec *list = &near[queue[head][0]];
            for (int i = 0; i < list->len; i++) {
                if (list->data[i] == queue[head][1]) continue;
                queue[tail][0] = list->data[i];
                queue[tail][1] = queue[head][0];
                queue[tail++][2] = queue[head][2] + 1;
            }
        }
        int far = queue[tail - 1][2];
        *radius = imin(*radius, far);
        *diameter = imax(*diameter, far);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(queue);
}

int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n) {
    int radius1, diameter1, radius2, diameter2;
    radius_and_diameter(edges1, m, &radius1, &diameter1);
    radius_and_diameter(edges2, n, &radius2, &diameter2);
    return imax(imax(diameter1, diameter2), radius1 + 1 + radius2);
}
//// v2
/* Returns a node with the largest distance from start and stores this distance. */
static int farthest(const Vec *near, int n, int start, int *far) {
    int *distance = xmalloc((size_t)n * sizeof *distance), *queue = xmalloc((size_t)n * sizeof *queue), tail = 0;
    for (int i = 0; i < n; i++) distance[i] = -1;
    distance[start] = 0;
    queue[tail++] = start;
    for (int head = 0; head < tail; head++) {
        const Vec *list = &near[queue[head]];
        for (int i = 0; i < list->len; i++) {
            int to = list->data[i];
            if (distance[to] >= 0) continue;
            distance[to] = distance[queue[head]] + 1;
            queue[tail++] = to;
        }
    }
    int node = queue[tail - 1];
    *far = distance[node];
    free(distance);
    free(queue);
    return node;
}

static int diameter(int (*edges)[2], int edge_count) {
    int n = edge_count + 1, length;
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < edge_count; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int end = farthest(near, n, 0, &length);
    farthest(near, n, end, &length);
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    return length;
}

int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n) {
    int a = diameter(edges1, m), b = diameter(edges2, n);
    return imax(imax(a, b), (a + 1) / 2 + (b + 1) / 2 + 1);
}
//// test
TEST(examples) {
    int eight[][2] = {{0, 1}, {0, 2}, {0, 3}, {2, 4}, {2, 5}, {3, 6}, {2, 7}};
    CHECK_INT(3, minimum_diameter_after_merge(ROWS(2, {0, 1}, {0, 2}, {0, 3}), ROWS(2, {0, 1})));
    CHECK_INT(5, minimum_diameter_after_merge(eight, 7, eight, 7));
    CHECK_INT(1, minimum_diameter_after_merge(NULL, 0, NULL, 0));
    CHECK_INT(5, minimum_diameter_after_merge(ROWS(2, {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}), NULL, 0));
}

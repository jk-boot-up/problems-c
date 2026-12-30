//// h
/*
 * Robot i starts at positions[i] (all are different) and moves to the left ('L') or right ('R'). When two meet, the one with
 * less health is removed and the other one loses 1; equal ones are both removed. Returns the healths of the robots that are
 * left, in the order of the input.
 */
Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n);
//// v1
Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n) {
    int (*line)[2] = xmalloc((size_t)n * sizeof *line), size = n; /* {position, index} of the robots that are left */
    int *health = copy_ints(healths, n);
    for (int i = 0; i < n; i++) {
        line[i][0] = positions[i];
        line[i][1] = i;
    }
    qsort(line, (size_t)n, sizeof *line, cmp_first);
    for (int k = 0; k + 1 < size;) {
        int a = line[k][1], b = line[k + 1][1];
        if (directions[a] != 'R' || directions[b] != 'L') {
            k++;
            continue;
        }
        int from = k, gone = 1; /* which places of the line become free */
        if (health[a] == health[b]) {
            health[a] = health[b] = 0;
            gone = 2;
        } else if (health[a] > health[b]) {
            health[a]--;
            health[b] = 0;
            from = k + 1;
        } else {
            health[b]--;
            health[a] = 0;
        }
        size -= gone;
        memmove(line + from, line + from + gone, (size_t)(size - from) * sizeof *line);
        k = 0;
    }
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (health[i] > 0) vec_push(&out, health[i]);
    }
    free(line);
    free(health);
    return out;
}
//// v2
Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), *health = copy_ints(healths, n); /* {position, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = positions[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Vec right = {0}, out = {0}; /* right: stack of robots */
    for (int k = 0; k < n; k++) {
        int i = order[k][1];
        if (directions[i] == 'R') {
            vec_push(&right, i);
            continue;
        }
        while (health[i] > 0 && right.len > 0) {
            int j = vec_top(&right), a = health[i], b = health[j];
            health[i] = a > b ? a - 1 : 0;
            health[j] = b > a ? b - 1 : 0;
            if (health[j] == 0) vec_pop(&right);
        }
    }
    for (int i = 0; i < n; i++) {
        if (health[i] > 0) vec_push(&out, health[i]);
    }
    free(order);
    free(health);
    vec_free(&right);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[2,17,9,15,10]",
              survived_robots_healths((int[]){5, 4, 3, 2, 1}, (int[]){2, 17, 9, 15, 10}, "RRRRR", 5));
    CHECK_VEC("[14]", survived_robots_healths((int[]){3, 5, 2, 6}, (int[]){10, 10, 15, 12}, "RLRL", 4));
    CHECK_VEC("[]", survived_robots_healths((int[]){1, 2, 5, 6}, (int[]){10, 10, 11, 11}, "RLRL", 4));
    CHECK_VEC("[3]", survived_robots_healths((int[]){1, 2, 3}, (int[]){1, 2, 5}, "RRL", 3));
}

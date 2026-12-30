//// h
typedef struct {
    int id, importance;
    const int *subordinates; /* ids of the count direct subordinates */
    int count;
} Employee;

/* Returns the importance of the employee with this id and of everybody below, directly or not, in the list of n people. */
int get_importance(const Employee *employees, int n, int id);
//// v1
int get_importance(const Employee *employees, int n, int id) {
    const Employee *e = employees;
    while (e->id != id) e++;
    int total = e->importance;
    for (int i = 0; i < e->count; i++) total += get_importance(employees, n, e->subordinates[i]);
    return total;
}
//// v2
int get_importance(const Employee *employees, int n, int id) {
    HashMap by_id = {0}; /* id -> index in the list */
    for (int i = 0; i < n; i++) map_put(&by_id, employees[i].id, i);
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, total = 0;
    queue[tail++] = id;
    for (int head = 0; head < tail; head++) {
        const Employee *e = &employees[map_get(&by_id, queue[head], 0)];
        total += e->importance;
        for (int i = 0; i < e->count; i++) queue[tail++] = e->subordinates[i];
    }
    map_free(&by_id);
    free(queue);
    return total;
}
//// test
TEST(examples) {
    Employee a[] = {{1, 5, INTS(2, 3)}, {2, 3, NULL, 0}, {3, 3, NULL, 0}}, b[] = {{1, 2, INTS(5)}, {5, -3, NULL, 0}};
    Employee c[] = {{4, 4, NULL, 0}, {1, 1, INTS(2)}, {3, 3, INTS(4)}, {2, 2, INTS(3)}};
    CHECK_INT(11, get_importance(a, 3, 1));
    CHECK_INT(-3, get_importance(b, 2, 5));
    CHECK_INT(10, get_importance(c, 4, 1));
}

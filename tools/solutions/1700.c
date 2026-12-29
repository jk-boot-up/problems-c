//// h
/*
 * students[i] is the sandwich (0 or 1) student i wants; sandwiches lists the pile from top to bottom, n of each. The first
 * student takes the top sandwich or goes to the end of the queue. Returns how many cannot eat.
 */
int count_students(const int *students, const int *sandwiches, int n);
//// v1
int count_students(const int *students, const int *sandwiches, int n) {
    int *queue = copy_ints(students, n), head = 0, waiting = n, top = 0, refused = 0; /* a ring */
    while (refused < waiting) {
        int student = queue[head];
        head = (head + 1) % n;
        waiting--;
        if (student == sandwiches[top]) {
            top++;
            refused = 0;
        } else {
            queue[(head + waiting++) % n] = student;
            refused++;
        }
    }
    free(queue);
    return waiting;
}
//// v2
int count_students(const int *students, const int *sandwiches, int n) {
    int want[2] = {0};
    for (int i = 0; i < n; i++) want[students[i]]++;
    for (int i = 0; i < n; i++) {
        if (want[sandwiches[i]] == 0) return n - i;
        want[sandwiches[i]]--;
    }
    return 0;
}
//// test
TEST(examples) {
    CHECK_INT(0, count_students((int[]){1, 1, 0, 0}, (int[]){0, 1, 0, 1}, 4));
    CHECK_INT(3, count_students((int[]){1, 1, 1, 0, 0, 1}, (int[]){1, 0, 0, 0, 1, 1}, 6));
    CHECK_INT(1, count_students((int[]){0}, (int[]){1}, 1));
}

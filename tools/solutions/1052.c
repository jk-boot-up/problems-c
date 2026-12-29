//// h
/*
 * customers[i] come in minute i and are content if grumpy[i] is 0. Once, the owner can be friendly for the given number of
 * minutes in a row. Returns the largest possible number of content customers.
 */
int max_satisfied(const int *customers, const int *grumpy, int n, int minutes);
//// v1
int max_satisfied(const int *customers, const int *grumpy, int n, int minutes) {
    int best = 0;
    for (int from = 0; from + minutes <= n; from++) {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            if (grumpy[i] == 0 || (i >= from && i < from + minutes)) sum += customers[i];
        }
        best = imax(best, sum);
    }
    return best;
}
//// v2
int max_satisfied(const int *customers, const int *grumpy, int n, int minutes) {
    int calm = 0, saved = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (grumpy[i] == 0) calm += customers[i];
        else saved += customers[i];
        if (i >= minutes && grumpy[i - minutes] == 1) saved -= customers[i - minutes];
        best = imax(best, saved);
    }
    return calm + best;
}
//// test
TEST(examples) {
    CHECK_INT(16, max_satisfied((int[]){1, 0, 1, 2, 1, 1, 7, 5}, (int[]){0, 1, 0, 1, 0, 1, 0, 1}, 8, 3));
    CHECK_INT(1, max_satisfied((int[]){1}, (int[]){0}, 1, 1));
    CHECK_INT(9, max_satisfied((int[]){4, 5}, (int[]){1, 1}, 2, 2));
    CHECK_INT(5, max_satisfied((int[]){4, 5}, (int[]){1, 1}, 2, 1));
}

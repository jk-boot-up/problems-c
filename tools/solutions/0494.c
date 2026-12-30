//// h
/* Returns in how many ways a + or - before every value (none is negative) gives target. */
int find_target_sum_ways(const int *nums, int n, int target);
//// v1
static int count(const int *nums, int n, int i, int left) {
    if (i == n) return left == 0;
    return count(nums, n, i + 1, left - nums[i]) + count(nums, n, i + 1, left + nums[i]);
}

int find_target_sum_ways(const int *nums, int n, int target) {
    return count(nums, n, 0, target);
}
//// v2
int find_target_sum_ways(const int *nums, int n, int target) {
    HashMap ways = {0}; /* sum -> number of ways to reach it */
    map_put(&ways, 0, 1);
    for (int i = 0; i < n; i++) {
        HashMap next = {0};
        for (MapEntry *e = map_next(&ways, NULL); e; e = map_next(&ways, e)) {
            *map_at(&next, e->key + nums[i]) += e->value;
            *map_at(&next, e->key - nums[i]) += e->value;
        }
        map_free(&ways);
        ways = next;
    }
    int result = (int)map_get(&ways, target, 0);
    map_free(&ways);
    return result;
}
//// v3
int find_target_sum_ways(const int *nums, int n, int target) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (abs(target) > total || (total + target) % 2 != 0) return 0;
    int goal = (total + target) / 2; /* the sum of the values that get a + */
    int *ways = xcalloc((size_t)goal + 1, sizeof *ways);
    ways[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int s = goal; s >= nums[i]; s--) ways[s] += ways[s - nums[i]];
    }
    int result = ways[goal];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(5, find_target_sum_ways(INTS(1, 1, 1, 1, 1), 3));
    CHECK_INT(1, find_target_sum_ways(INTS(1), 1));
}

TEST(zeros) {
    CHECK_INT(4, find_target_sum_ways(INTS(0, 0, 1), 1));
    CHECK_INT(0, find_target_sum_ways(INTS(1), 2));
}

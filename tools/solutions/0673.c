//// h
/* Returns how many of the strictly increasing subsequences have the largest length. */
int find_number_of_lis(const int *nums, int n);
//// v1
typedef struct {
    int longest, count;
} Best;

/* nums[last] is the last number of a subsequence with this length. */
static void extend(const int *nums, int n, int last, int length, Best *best) {
    if (length > best->longest) *best = (Best){length, 0};
    if (length == best->longest) best->count++;
    for (int i = last + 1; i < n; i++) {
        if (nums[i] > nums[last]) extend(nums, n, i, length + 1, best);
    }
}

int find_number_of_lis(const int *nums, int n) {
    Best best = {0, 0};
    for (int i = 0; i < n; i++) extend(nums, n, i, 1, &best);
    return best.count;
}
//// v2
int find_number_of_lis(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *length = xmalloc(size), *count = xmalloc(size), best = 0, total = 0; /* of those that end at i */
    for (int i = 0; i < n; i++) {
        length[i] = count[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] >= nums[i]) continue;
            if (length[j] + 1 > length[i]) {
                length[i] = length[j] + 1;
                count[i] = count[j];
            } else if (length[j] + 1 == length[i]) {
                count[i] += count[j];
            }
        }
        if (length[i] > best) {
            best = length[i];
            total = 0;
        }
        if (length[i] == best) total += count[i];
    }
    free(length);
    free(count);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_number_of_lis(INTS(1, 3, 5, 4, 7)));
    CHECK_INT(5, find_number_of_lis(INTS(2, 2, 2, 2, 2)));
    CHECK_INT(3, find_number_of_lis(INTS(1, 2, 4, 3, 5, 4, 7, 2)));
    CHECK_INT(1, find_number_of_lis(INTS(7)));
}

//// h
/* An array that never changes and answers questions for sums. Release it with num_array_free. */
typedef struct NumArray NumArray;

/* Works with a copy of nums. */
NumArray *num_array_create(const int *nums, int n);
/* Returns the sum of the numbers from index left to index right. */
int num_array_sum_range(const NumArray *a, int left, int right);
void num_array_free(NumArray *a);
//// v1
struct NumArray {
    int *nums;
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->nums = copy_ints(nums, n);
    return a;
}

int num_array_sum_range(const NumArray *a, int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; i++) sum += a->nums[i];
    return sum;
}

void num_array_free(NumArray *a) {
    free(a->nums);
    free(a);
}
//// v2
struct NumArray {
    int *prefix; /* prefix[i] = sum of the first i numbers */
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->prefix = xmalloc(((size_t)n + 1) * sizeof *a->prefix);
    a->prefix[0] = 0;
    for (int i = 0; i < n; i++) a->prefix[i + 1] = a->prefix[i] + nums[i];
    return a;
}

int num_array_sum_range(const NumArray *a, int left, int right) { return a->prefix[right + 1] - a->prefix[left]; }

void num_array_free(NumArray *a) {
    free(a->prefix);
    free(a);
}
//// test
TEST(example) {
    NumArray *a = num_array_create(INTS(-2, 0, 3, -5, 2, -1));
    CHECK_INT(1, num_array_sum_range(a, 0, 2));
    CHECK_INT(-1, num_array_sum_range(a, 2, 5));
    CHECK_INT(-3, num_array_sum_range(a, 0, 5));
    CHECK_INT(3, num_array_sum_range(a, 2, 2));
    num_array_free(a);
}

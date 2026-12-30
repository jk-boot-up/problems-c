//// h
/* An array that answers questions for sums and can be changed. Release it with num_array_free. */
typedef struct NumArray NumArray;

/* Works with a copy of nums. */
NumArray *num_array_create(const int *nums, int n);
void num_array_update(NumArray *a, int index, int val);
/* Returns the sum of the numbers from index left to index right. */
int num_array_sum_range(const NumArray *a, int left, int right);
void num_array_free(NumArray *a);
//// v1
struct NumArray {
    int *values;
};

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    a->values = copy_ints(nums, n);
    return a;
}

void num_array_update(NumArray *a, int index, int val) { a->values[index] = val; }

int num_array_sum_range(const NumArray *a, int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; i++) sum += a->values[i];
    return sum;
}

void num_array_free(NumArray *a) {
    free(a->values);
    free(a);
}
//// v2
struct NumArray {
    int n;
    int *values;
    int *tree; /* tree[i] = sum of the i & -i numbers up to the i-th one */
};

static void add(NumArray *a, int i, int delta) {
    for (; i <= a->n; i += i & -i) a->tree[i] += delta;
}

/* Sum of the first i numbers. */
static int prefix(const NumArray *a, int i) {
    int sum = 0;
    for (; i > 0; i -= i & -i) sum += a->tree[i];
    return sum;
}

NumArray *num_array_create(const int *nums, int n) {
    NumArray *a = xmalloc(sizeof *a);
    *a = (NumArray){n, copy_ints(nums, n), xcalloc((size_t)n + 1, sizeof(int))};
    for (int i = 0; i < n; i++) add(a, i + 1, nums[i]);
    return a;
}

void num_array_update(NumArray *a, int index, int val) {
    add(a, index + 1, val - a->values[index]);
    a->values[index] = val;
}

int num_array_sum_range(const NumArray *a, int left, int right) { return prefix(a, right + 1) - prefix(a, left); }

void num_array_free(NumArray *a) {
    free(a->values);
    free(a->tree);
    free(a);
}
//// test
TEST(example) {
    NumArray *a = num_array_create(INTS(1, 3, 5));
    CHECK_INT(9, num_array_sum_range(a, 0, 2));
    num_array_update(a, 1, 2);
    CHECK_INT(8, num_array_sum_range(a, 0, 2));
    CHECK_INT(2, num_array_sum_range(a, 1, 1));
    num_array_free(a);
}

/* Returns a number from 0 to limit - 1; the same sequence in every run. */
static int random_below(int limit) {
    static unsigned seed = 7;
    seed = seed * 1103515245u + 12345u;
    return (int)(seed / 65536 % (unsigned)limit);
}

TEST(matches_brute_force) {
    int ref[50];
    for (int i = 0; i < 50; i++) ref[i] = random_below(201) - 100;
    NumArray *a = num_array_create(ref, 50);
    for (int step = 0; step < 2000; step++) {
        if (random_below(2) == 0) {
            int i = random_below(50);
            ref[i] = random_below(201) - 100;
            num_array_update(a, i, ref[i]);
        } else {
            int l = random_below(50), r = l + random_below(50 - l), sum = 0;
            for (int i = l; i <= r; i++) sum += ref[i];
            CHECK_INT(sum, num_array_sum_range(a, l, r));
        }
    }
    num_array_free(a);
}

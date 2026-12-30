//// h
/* Picks random indices; an index with twice the weight comes twice as often. Release it with weighted_picker_free. */
typedef struct WeightedPicker WeightedPicker;

/* Copies the n positive weights. */
WeightedPicker *weighted_picker_create(const int *weights, int n);
/* Returns a random index. Seed it with srand. */
int weighted_picker_pick(const WeightedPicker *picker);
void weighted_picker_free(WeightedPicker *picker);
//// v1
struct WeightedPicker {
    int total;
    int *weights;
};

WeightedPicker *weighted_picker_create(const int *weights, int n) {
    WeightedPicker *picker = xmalloc(sizeof *picker);
    picker->total = 0;
    picker->weights = copy_ints(weights, n);
    for (int i = 0; i < n; i++) picker->total += weights[i];
    return picker;
}

int weighted_picker_pick(const WeightedPicker *picker) {
    int r = rand() % picker->total, i = 0;
    while (r >= picker->weights[i]) r -= picker->weights[i++];
    return i;
}

void weighted_picker_free(WeightedPicker *picker) {
    free(picker->weights);
    free(picker);
}
//// v2
struct WeightedPicker {
    int n;
    int prefix[]; /* prefix[i] = sum of the weights 0 to i */
};

WeightedPicker *weighted_picker_create(const int *weights, int n) {
    WeightedPicker *picker = xmalloc(sizeof *picker + (size_t)n * sizeof picker->prefix[0]);
    picker->n = n;
    int sum = 0;
    for (int i = 0; i < n; i++) picker->prefix[i] = sum += weights[i];
    return picker;
}

int weighted_picker_pick(const WeightedPicker *picker) {
    int dart = rand() % picker->prefix[picker->n - 1] + 1, lo = 0, hi = picker->n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (picker->prefix[mid] < dart) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void weighted_picker_free(WeightedPicker *picker) { free(picker); }
//// test
TEST(single_index) {
    WeightedPicker *picker = weighted_picker_create(INTS(1));
    CHECK_INT(0, weighted_picker_pick(picker));
    weighted_picker_free(picker);
}

TEST(frequencies_follow_the_weights) {
    srand(7);
    WeightedPicker *picker = weighted_picker_create(INTS(1, 3, 6));
    int seen[3] = {0};
    for (int i = 0; i < 100000; i++) seen[weighted_picker_pick(picker)]++;
    CHECK(abs(seen[0] - 10000) < 700);
    CHECK(abs(seen[1] - 30000) < 1000);
    CHECK(abs(seen[2] - 60000) < 1000);
    weighted_picker_free(picker);
}

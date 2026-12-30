//// h
/* Returns the largest choice of the n different positive numbers in which one of any two divides the other. */
Vec largest_divisible_subset(const int *nums, int n);
//// v1
static void choose(const int *nums, int n, Vec *chain, Vec *best) {
    if (chain->len > best->len) {
        vec_free(best);
        *best = vec_copy(chain->data, chain->len);
    }
    if (n == 0 || chain->len + n <= best->len) return;
    if (chain->len == 0 || nums[0] % vec_top(chain) == 0) {
        vec_push(chain, nums[0]);
        choose(nums + 1, n - 1, chain, best);
        vec_pop(chain);
    }
    choose(nums + 1, n - 1, chain, best);
}

Vec largest_divisible_subset(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    Vec chain = {0}, best = {0};
    sort_ints(sorted, n);
    choose(sorted, n, &chain, &best);
    vec_free(&chain);
    free(sorted);
    return best;
}
//// v2
Vec largest_divisible_subset(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), last = 0;
    int *size = xcalloc((size_t)n, sizeof *size), *before = xmalloc((size_t)n * sizeof *before); /* the chain up to each number */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        before[i] = -1;
        for (int j = 0; j < i; j++) {
            if (sorted[i] % sorted[j] != 0 || size[j] + 1 <= size[i]) continue;
            size[i] = size[j] + 1;
            before[i] = j;
        }
        if (size[i] > size[last]) last = i;
    }
    Vec out = {0};
    for (int i = last; i >= 0; i = before[i]) vec_push(&out, sorted[i]);
    free(sorted);
    free(size);
    free(before);
    return out;
}
//// test
static void check(int size, const int *nums, int n) {
    Vec out = largest_divisible_subset(nums, n);
    CHECK_INT(size, out.len);
    sort_ints(out.data, out.len);
    for (int i = 0; i < out.len; i++) {
        bool found = false;
        for (int j = 0; j < n; j++) found |= nums[j] == out.data[i];
        CHECK(found);
        for (int j = 0; j < i; j++) CHECK(out.data[i] != out.data[j] && out.data[i] % out.data[j] == 0);
    }
    vec_free(&out);
}

TEST(examples) {
    check(2, INTS(1, 2, 3));
    check(4, INTS(1, 2, 4, 8));
    check(1, INTS(7));
    check(4, INTS(3, 4, 16, 8, 2));
    check(6, INTS(9, 18, 54, 90, 108, 180, 360, 540, 720));
}

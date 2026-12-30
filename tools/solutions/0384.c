//// h
/* Shuffles a copy of an array. Release it with shuffler_free. */
typedef struct Shuffler Shuffler;

Shuffler *shuffler_create(const int *nums, int n);
/* Writes the numbers in their original order to out. */
void shuffler_reset(const Shuffler *s, int *out);
/* Writes the numbers in a random order to out; all orders are equally likely. Seed it with srand. */
void shuffler_shuffle(const Shuffler *s, int *out);
void shuffler_free(Shuffler *s);
//// v1
struct Shuffler {
    int n;
    int original[];
};

Shuffler *shuffler_create(const int *nums, int n) {
    Shuffler *s = xmalloc(sizeof *s + (size_t)n * sizeof *nums);
    s->n = n;
    memcpy(s->original, nums, (size_t)n * sizeof *nums);
    return s;
}

void shuffler_reset(const Shuffler *s, int *out) { memcpy(out, s->original, (size_t)s->n * sizeof *out); }

void shuffler_shuffle(const Shuffler *s, int *out) {
    int *rest = copy_ints(s->original, s->n);
    for (int left = s->n; left > 0; left--) {
        int i = rand() % left;
        *out++ = rest[i];
        memmove(rest + i, rest + i + 1, (size_t)(left - 1 - i) * sizeof *rest);
    }
    free(rest);
}

void shuffler_free(Shuffler *s) { free(s); }
//// v2
struct Shuffler {
    int n;
    int original[];
};

Shuffler *shuffler_create(const int *nums, int n) {
    Shuffler *s = xmalloc(sizeof *s + (size_t)n * sizeof *nums);
    s->n = n;
    memcpy(s->original, nums, (size_t)n * sizeof *nums);
    return s;
}

void shuffler_reset(const Shuffler *s, int *out) { memcpy(out, s->original, (size_t)s->n * sizeof *out); }

void shuffler_shuffle(const Shuffler *s, int *out) {
    shuffler_reset(s, out);
    for (int i = s->n - 1; i > 0; i--) swap_int(&out[i], &out[rand() % (i + 1)]);
}

void shuffler_free(Shuffler *s) { free(s); }
//// test
TEST(reset_and_permutation) {
    Shuffler *s = shuffler_create(INTS(1, 2, 3, 4, 5));
    int out[5];
    shuffler_shuffle(s, out);
    sort_ints(out, 5);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    shuffler_reset(s, out);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    shuffler_free(s);
}

TEST(all_permutations_are_equally_likely) {
    srand(1);
    Shuffler *s = shuffler_create(INTS(1, 2, 3));
    int seen[400] = {0}, out[3], found = 0;
    for (int i = 0; i < 60000; i++) {
        shuffler_shuffle(s, out);
        seen[100 * out[0] + 10 * out[1] + out[2]]++;
    }
    for (int i = 0; i < 400; i++) {
        if (seen[i] == 0) continue;
        found++;
        CHECK(abs(seen[i] - 10000) < 600);
    }
    CHECK_INT(6, found);
    shuffler_free(s);
}

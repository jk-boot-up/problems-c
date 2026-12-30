//// h
/* A set of ints with random access. Release it with randomized_set_free. */
typedef struct RandomizedSet RandomizedSet;

RandomizedSet *randomized_set_create(void);
/* Returns true if val was absent and has been inserted. */
bool randomized_set_insert(RandomizedSet *set, int val);
/* Returns true if val was present and has been removed. */
bool randomized_set_remove(RandomizedSet *set, int val);
/* Returns a random element; the set must not be empty. Seed it with srand. */
int randomized_set_get_random(const RandomizedSet *set);
void randomized_set_free(RandomizedSet *set);
//// v1
struct RandomizedSet {
    Vec values;
};

static int index_of(const RandomizedSet *set, int val) {
    for (int i = 0; i < set->values.len; i++) {
        if (set->values.data[i] == val) return i;
    }
    return -1;
}

RandomizedSet *randomized_set_create(void) {
    return xcalloc(1, sizeof(RandomizedSet));
}

bool randomized_set_insert(RandomizedSet *set, int val) {
    if (index_of(set, val) >= 0) return false;
    vec_push(&set->values, val);
    return true;
}

bool randomized_set_remove(RandomizedSet *set, int val) {
    int i = index_of(set, val);
    if (i < 0) return false;
    int *data = set->values.data;
    memmove(data + i, data + i + 1, (size_t)(--set->values.len - i) * sizeof *data);
    return true;
}

int randomized_set_get_random(const RandomizedSet *set) {
    return set->values.data[rand() % set->values.len];
}

void randomized_set_free(RandomizedSet *set) {
    vec_free(&set->values);
    free(set);
}
//// v2
struct RandomizedSet {
    Vec values;
    HashMap index_of; /* value -> its index in values */
};

RandomizedSet *randomized_set_create(void) {
    return xcalloc(1, sizeof(RandomizedSet));
}

bool randomized_set_insert(RandomizedSet *set, int val) {
    if (map_has(&set->index_of, val)) {
        return false;
    }
    map_put(&set->index_of, val, set->values.len);
    vec_push(&set->values, val);
    return true;
}

bool randomized_set_remove(RandomizedSet *set, int val) {
    int i = (int)map_get(&set->index_of, val, -1);
    if (i < 0) {
        return false;
    }
    map_remove(&set->index_of, val);
    int last = vec_pop(&set->values);
    if (i < set->values.len) {
        set->values.data[i] = last; /* the last value fills the gap */
        map_put(&set->index_of, last, i);
    }
    return true;
}

int randomized_set_get_random(const RandomizedSet *set) {
    return set->values.data[rand() % set->values.len];
}

void randomized_set_free(RandomizedSet *set) {
    vec_free(&set->values);
    map_free(&set->index_of);
    free(set);
}
//// test
TEST(example_sequence) {
    RandomizedSet *set = randomized_set_create();
    CHECK(randomized_set_insert(set, 1));
    CHECK(!randomized_set_remove(set, 2));
    CHECK(randomized_set_insert(set, 2));
    int x = randomized_set_get_random(set);
    CHECK(x == 1 || x == 2);
    CHECK(randomized_set_remove(set, 1));
    CHECK(!randomized_set_insert(set, 2));
    CHECK_INT(2, randomized_set_get_random(set));
    randomized_set_free(set);
}

TEST(remove_middle_keeps_others) {
    RandomizedSet *set = randomized_set_create();
    for (int i = 0; i < 5; i++) randomized_set_insert(set, i);
    CHECK(randomized_set_remove(set, 2));
    int seen[5] = {0};
    for (int i = 0; i < 200; i++) seen[randomized_set_get_random(set)] = 1;
    CHECK_ARR(seen, 5, 1, 1, 0, 1, 1);
    randomized_set_free(set);
}

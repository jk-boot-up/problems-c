//// h
/* A collection of ints that may contain a value several times. Release it with randomized_collection_free. */
typedef struct RandomizedCollection RandomizedCollection;

RandomizedCollection *randomized_collection_create(void);
/* Adds val and returns true if it was not there before. */
bool randomized_collection_insert(RandomizedCollection *c, int val);
/* Removes val once and returns true if it was there. */
bool randomized_collection_remove(RandomizedCollection *c, int val);
/* Returns a random element; the collection must not be empty. Seed it with srand. */
int randomized_collection_get_random(const RandomizedCollection *c);
void randomized_collection_free(RandomizedCollection *c);
//// v1
struct RandomizedCollection {
    Vec values;
};

static int index_of(const RandomizedCollection *c, int val) {
    for (int i = 0; i < c->values.len; i++) {
        if (c->values.data[i] == val) return i;
    }
    return -1;
}

RandomizedCollection *randomized_collection_create(void) { return xcalloc(1, sizeof(RandomizedCollection)); }

bool randomized_collection_insert(RandomizedCollection *c, int val) {
    bool is_new = index_of(c, val) < 0;
    vec_push(&c->values, val);
    return is_new;
}

bool randomized_collection_remove(RandomizedCollection *c, int val) {
    int i = index_of(c, val), *data = c->values.data;
    if (i < 0) return false;
    memmove(data + i, data + i + 1, (size_t)(--c->values.len - i) * sizeof *data);
    return true;
}

int randomized_collection_get_random(const RandomizedCollection *c) { return c->values.data[rand() % c->values.len]; }

void randomized_collection_free(RandomizedCollection *c) {
    vec_free(&c->values);
    free(c);
}
//// v2
struct RandomizedCollection {
    Vec values;
    Vec slots;       /* where the index of each element stands in the list of its value */
    HashMap list_of; /* value -> number of its list */
    Vec2 lists;      /* the indices of all elements with this value */
};

RandomizedCollection *randomized_collection_create(void) { return xcalloc(1, sizeof(RandomizedCollection)); }

bool randomized_collection_insert(RandomizedCollection *c, int val) {
    if (!map_has(&c->list_of, val)) {
        map_put(&c->list_of, val, c->lists.len);
        vec2_push(&c->lists, (Vec){0});
    }
    Vec *list = &c->lists.data[map_get(&c->list_of, val, 0)];
    vec_push(&c->slots, list->len);
    vec_push(list, c->values.len);
    vec_push(&c->values, val);
    return list->len == 1;
}

bool randomized_collection_remove(RandomizedCollection *c, int val) {
    const long long *number = map_find(&c->list_of, val);
    if (!number || c->lists.data[*number].len == 0) return false;
    int hole = vec_pop(&c->lists.data[*number]);
    int last = vec_pop(&c->values), slot = vec_pop(&c->slots);
    if (hole < c->values.len) { /* the last element moves into the hole */
        c->values.data[hole] = last;
        c->slots.data[hole] = slot;
        c->lists.data[map_get(&c->list_of, last, 0)].data[slot] = hole;
    }
    return true;
}

int randomized_collection_get_random(const RandomizedCollection *c) { return c->values.data[rand() % c->values.len]; }

void randomized_collection_free(RandomizedCollection *c) {
    vec_free(&c->values);
    vec_free(&c->slots);
    map_free(&c->list_of);
    vec2_free(&c->lists);
    free(c);
}
//// test
TEST(example) {
    RandomizedCollection *c = randomized_collection_create();
    srand(3);
    CHECK(randomized_collection_insert(c, 1));
    CHECK(!randomized_collection_insert(c, 1));
    CHECK(randomized_collection_insert(c, 2));
    int ones = 0;
    for (int i = 0; i < 3000; i++) ones += randomized_collection_get_random(c) == 1;
    CHECK(ones > 1700 && ones < 2300);
    CHECK(randomized_collection_remove(c, 1));
    CHECK(randomized_collection_remove(c, 1));
    CHECK(!randomized_collection_remove(c, 1));
    CHECK_INT(2, randomized_collection_get_random(c));
    CHECK(randomized_collection_insert(c, 1));
    CHECK(randomized_collection_remove(c, 2));
    CHECK_INT(1, randomized_collection_get_random(c));
    randomized_collection_free(c);
}

TEST(matches_counts) {
    RandomizedCollection *c = randomized_collection_create();
    int count[8] = {0}, size = 0;
    unsigned seed = 9;
    for (int i = 0; i < 5000; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = (int)(seed / 65536 % 8);
        if (seed / 1048576 % 2 == 0) {
            CHECK_INT(count[x] == 0, randomized_collection_insert(c, x));
            count[x]++;
            size++;
        } else {
            CHECK_INT(count[x] > 0, randomized_collection_remove(c, x));
            if (count[x] > 0) {
                count[x]--;
                size--;
            }
        }
        if (size > 0) CHECK(count[randomized_collection_get_random(c)] > 0);
    }
    randomized_collection_free(c);
}
//// sub
List plus sets of positions => List plus lists of positions
keep a set of positions for each value => keep a list of positions for each value
For every value, a set stores all its positions. To remove, take any position of the value, move the last element there, and update that element's position set; then drop the list's end. => For every value, a second list stores all its positions, and every element knows its place in that list. To remove, take the last position of the value, move the last element there, and update its entry among the positions; then drop the end of the list.

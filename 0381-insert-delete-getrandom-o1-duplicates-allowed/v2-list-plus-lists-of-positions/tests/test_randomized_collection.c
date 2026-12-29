#include "randomized_collection.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    RUN(matches_counts);
    return test_failures != 0;
}

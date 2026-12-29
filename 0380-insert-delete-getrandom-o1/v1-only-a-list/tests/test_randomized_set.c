#include "randomized_set.h"
#include "test.h"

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

int main(void) {
    RUN(example_sequence);
    RUN(remove_middle_keeps_others);
    return test_failures != 0;
}

#include "design_hash_set.h"
#include "test.h"

TEST(example) {
    MyHashSet *s = my_hash_set_create();
    my_hash_set_add(s, 1);
    my_hash_set_add(s, 2);
    CHECK(my_hash_set_contains(s, 1));
    CHECK(!my_hash_set_contains(s, 3));
    my_hash_set_add(s, 2);
    CHECK(my_hash_set_contains(s, 2));
    my_hash_set_remove(s, 2);
    CHECK(!my_hash_set_contains(s, 2));
    my_hash_set_remove(s, 42);
    my_hash_set_free(s);
}

TEST(many) {
    MyHashSet *s = my_hash_set_create();
    for (int k = 0; k < 3000; k++) my_hash_set_add(s, k * 32);
    for (int k = 0; k < 3000; k++) CHECK(my_hash_set_contains(s, k * 32));
    CHECK(!my_hash_set_contains(s, 1));
    my_hash_set_free(s);
}

int main(void) {
    RUN(example);
    RUN(many);
    return test_failures != 0;
}

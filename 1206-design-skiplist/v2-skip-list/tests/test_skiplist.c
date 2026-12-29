#include "skiplist.h"
#include "test.h"

TEST(example) {
    Skiplist *s = skiplist_create();
    for (int x = 1; x <= 3; x++) skiplist_add(s, x);
    CHECK(!skiplist_search(s, 0));
    skiplist_add(s, 4);
    CHECK(skiplist_search(s, 1));
    CHECK(!skiplist_erase(s, 0));
    CHECK(skiplist_erase(s, 1));
    CHECK(!skiplist_search(s, 1));
    skiplist_add(s, 3);
    CHECK(skiplist_erase(s, 3));
    CHECK(skiplist_search(s, 3));
    CHECK(skiplist_erase(s, 3));
    CHECK(!skiplist_search(s, 3));
    skiplist_free(s);
}

TEST(matches_counts) {
    Skiplist *s = skiplist_create();
    int count[50] = {0};
    unsigned seed = 5;
    for (int i = 0; i < 2000; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = (int)(seed / 65536 % 50);
        if (seed / 8388608 % 2 == 0) {
            skiplist_add(s, x);
            count[x]++;
        } else {
            CHECK_INT(count[x] > 0, skiplist_erase(s, x));
            if (count[x] > 0) count[x]--;
        }
    }
    for (int x = 0; x < 50; x++) CHECK_INT(count[x] > 0, skiplist_search(s, x));
    skiplist_free(s);
}

int main(void) {
    RUN(example);
    RUN(matches_counts);
    return test_failures != 0;
}

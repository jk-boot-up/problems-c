#include "range_module.h"
#include "test.h"

TEST(example) {
    RangeModule *m = range_module_create();
    range_module_add(m, 10, 20);
    range_module_remove(m, 14, 16);
    CHECK(range_module_query(m, 10, 14));
    CHECK(!range_module_query(m, 13, 15));
    CHECK(range_module_query(m, 16, 17));
    range_module_add(m, 14, 16);
    CHECK(range_module_query(m, 10, 20));
    range_module_add(m, 30, 40);
    range_module_add(m, 15, 35);
    CHECK(range_module_query(m, 10, 40));
    range_module_remove(m, 5, 12);
    CHECK(!range_module_query(m, 11, 13));
    CHECK(range_module_query(m, 12, 40));
    range_module_remove(m, 1, 100);
    CHECK(!range_module_query(m, 20, 21));
    range_module_free(m);
}

TEST(matches_marked_numbers) {
    RangeModule *m = range_module_create();
    bool marked[100] = {false};
    unsigned seed = 8;
    for (int i = 0; i < 4000; i++) {
        seed = seed * 1103515245u + 12345u;
        int left = (int)(seed / 65536 % 90), right = left + 1 + (int)(seed / 8388608 % 10);
        seed = seed * 1103515245u + 12345u;
        int what = (int)(seed / 65536 % 3);
        if (what == 0) range_module_add(m, left, right);
        if (what == 1) range_module_remove(m, left, right);
        bool all = true;
        for (int x = left; x < right; x++) {
            if (what < 2) marked[x] = what == 0;
            all &= marked[x];
        }
        CHECK_INT(all, range_module_query(m, left, right));
    }
    range_module_free(m);
}

int main(void) {
    RUN(example);
    RUN(matches_marked_numbers);
    return test_failures != 0;
}

#include "count_intervals.h"
#include "test.h"

TEST(examples) {
    CountIntervals *c = count_intervals_create();
    CHECK_INT(0, count_intervals_count(c));
    count_intervals_add(c, 2, 3);
    count_intervals_add(c, 7, 10);
    CHECK_INT(6, count_intervals_count(c));
    count_intervals_add(c, 5, 8);
    CHECK_INT(8, count_intervals_count(c));
    count_intervals_add(c, 1, 20);
    CHECK_INT(20, count_intervals_count(c));
    count_intervals_add(c, 4, 5);
    CHECK_INT(20, count_intervals_count(c));
    count_intervals_add(c, 1000000000, 1000000000);
    CHECK_INT(21, count_intervals_count(c));
    count_intervals_free(c);
}

TEST(matches_marks) {
    enum { LIMIT = 3000 };
    static bool marked[LIMIT];
    CountIntervals *c = count_intervals_create();
    unsigned seed = 11;
    int count = 0;
    for (int call = 0; call < 400; call++) {
        seed = seed * 1103515245u + 12345u;
        int left = (int)(seed / 65536 % (LIMIT - 30));
        seed = seed * 1103515245u + 12345u;
        int right = left + (int)(seed / 65536 % 30);
        for (int x = left; x <= right; x++) {
            count += !marked[x];
            marked[x] = true;
        }
        count_intervals_add(c, left, right);
        CHECK_INT(count, count_intervals_count(c));
    }
    count_intervals_free(c);
}

int main(void) {
    RUN(examples);
    RUN(matches_marks);
    return test_failures != 0;
}

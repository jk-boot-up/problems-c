#include "median_finder.h"
#include "test.h"

TEST(example) {
    MedianFinder *m = median_finder_create();
    median_finder_add_num(m, 1);
    median_finder_add_num(m, 2);
    CHECK_NEAR(1.5, median_finder_find_median(m));
    median_finder_add_num(m, 3);
    CHECK_NEAR(2.0, median_finder_find_median(m));
    median_finder_free(m);
}

TEST(unsorted_stream) {
    MedianFinder *m = median_finder_create();
    int stream[] = {5, 15, 1, 3, 8, 7, 9, 10};
    double expected[] = {5, 10, 5, 4, 5, 6, 7, 7.5};
    for (int i = 0; i < 8; i++) {
        median_finder_add_num(m, stream[i]);
        CHECK_NEAR(expected[i], median_finder_find_median(m));
    }
    median_finder_free(m);
}

int main(void) {
    RUN(example);
    RUN(unsorted_stream);
    return test_failures != 0;
}

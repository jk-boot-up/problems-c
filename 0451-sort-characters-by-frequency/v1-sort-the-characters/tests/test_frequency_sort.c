#include "frequency_sort.h"
#include "test.h"

TEST(sorts) {
    CHECK_STR_FREE("eert", frequency_sort("tree"));
    CHECK_STR_FREE("aaaccc", frequency_sort("cccaaa"));
    CHECK_STR_FREE("bbAa", frequency_sort("Aabb"));
    CHECK_STR_FREE("a", frequency_sort("a"));
    CHECK_STR_FREE("4442255a", frequency_sort("2a554442"));
}

int main(void) {
    RUN(sorts);
    return test_failures != 0;
}

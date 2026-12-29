#include "jewels_and_stones.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, num_jewels_in_stones("aA", "aAAbbbb"));
    CHECK_INT(0, num_jewels_in_stones("z", "ZZ"));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}

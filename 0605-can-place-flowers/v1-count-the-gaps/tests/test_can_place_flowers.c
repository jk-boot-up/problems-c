#include "can_place_flowers.h"
#include "test.h"

TEST(examples) {
    CHECK(can_place_flowers(INTS(1, 0, 0, 0, 1), 1));
    CHECK(!can_place_flowers(INTS(1, 0, 0, 0, 1), 2));
    CHECK(can_place_flowers(INTS(0, 0, 1, 0, 0), 2));
    CHECK(can_place_flowers(INTS(0), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

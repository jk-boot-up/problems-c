#include "boats_to_save_people.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, num_rescue_boats(INTS(1, 2), 3));
    CHECK_INT(3, num_rescue_boats(INTS(3, 2, 2, 1), 3));
    CHECK_INT(4, num_rescue_boats(INTS(3, 5, 3, 4), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

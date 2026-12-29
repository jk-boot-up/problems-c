#include "ticket_queue.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, time_required_to_buy(INTS(2, 3, 2), 2));
    CHECK_INT(8, time_required_to_buy(INTS(5, 1, 1, 1), 0));
    CHECK_INT(1, time_required_to_buy(INTS(1, 9), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

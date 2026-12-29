#include "lemonade_change.h"
#include "test.h"

TEST(examples) {
    CHECK(lemonade_change(INTS(5, 5, 5, 10, 20)));
    CHECK(!lemonade_change(INTS(5, 5, 10, 10, 20)));
    CHECK(!lemonade_change(INTS(10)));
    CHECK(lemonade_change(INTS(5, 5, 5, 20)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

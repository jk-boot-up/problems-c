#include "all_binary_codes.h"
#include "test.h"

TEST(examples) {
    CHECK(has_all_codes("00110110", 2));
    CHECK(has_all_codes("0110", 1));
    CHECK(!has_all_codes("0110", 2));
    CHECK(!has_all_codes("0", 20));
    CHECK(!has_all_codes("0000000000", 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

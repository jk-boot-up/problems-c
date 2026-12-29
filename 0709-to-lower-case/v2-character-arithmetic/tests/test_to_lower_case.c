#include "to_lower_case.h"
#include "test.h"

TEST(lowers) {
    CHECK_STR_FREE("hello", to_lower_case("Hello"));
    CHECK_STR_FREE("here", to_lower_case("here"));
    CHECK_STR_FREE("lovely", to_lower_case("LOVELY"));
    CHECK_STR_FREE("a1-z", to_lower_case("A1-Z"));
}

int main(void) {
    RUN(lowers);
    return test_failures != 0;
}

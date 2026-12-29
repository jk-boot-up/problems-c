#include "shortest_beautiful_substring.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("11001", shortest_beautiful_substring("100011001", 3));
    CHECK_STR_FREE("11", shortest_beautiful_substring("1011", 2));
    CHECK_STR_FREE("", shortest_beautiful_substring("000", 1));
    CHECK_STR_FREE("1", shortest_beautiful_substring("0010", 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

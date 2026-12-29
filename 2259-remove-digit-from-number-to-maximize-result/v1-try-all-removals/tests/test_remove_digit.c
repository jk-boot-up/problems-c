#include "remove_digit.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("12", remove_digit("123", '3'));
    CHECK_STR_FREE("231", remove_digit("1231", '1'));
    CHECK_STR_FREE("51", remove_digit("551", '5'));
    CHECK_STR_FREE("7353", remove_digit("73535", '5'));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

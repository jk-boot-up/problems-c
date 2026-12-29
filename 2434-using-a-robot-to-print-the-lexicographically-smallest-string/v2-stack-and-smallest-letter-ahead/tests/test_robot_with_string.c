#include "robot_with_string.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("azz", robot_with_string("zza"));
    CHECK_STR_FREE("abc", robot_with_string("bac"));
    CHECK_STR_FREE("addb", robot_with_string("bdda"));
    CHECK_STR_FREE("a", robot_with_string("a"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

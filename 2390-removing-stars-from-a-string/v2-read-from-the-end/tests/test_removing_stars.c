#include "removing_stars.h"
#include "test.h"

TEST(removes) {
    CHECK_STR_FREE("lecoe", remove_stars("leet**cod*e"));
    CHECK_STR_FREE("", remove_stars("erase*****"));
    CHECK_STR_FREE("abc", remove_stars("abc"));
}

int main(void) {
    RUN(removes);
    return test_failures != 0;
}

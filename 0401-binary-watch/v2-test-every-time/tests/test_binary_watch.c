#include "binary_watch.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[0:01,0:02,0:04,0:08,0:16,0:32,1:00,2:00,4:00,8:00]", read_binary_watch(1));
    CHECK_STRVEC_ANY("[]", read_binary_watch(9));
    CHECK_STRVEC_ANY("[0:00]", read_binary_watch(0));
    StrVec two = read_binary_watch(2);
    CHECK_INT(44, two.len);
    strvec_free(&two);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

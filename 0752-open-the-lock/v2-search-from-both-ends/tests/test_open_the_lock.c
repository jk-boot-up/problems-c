#include "open_the_lock.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, open_lock(STRS("0201", "0101", "0102", "1212", "2002"), "0202"));
    CHECK_INT(1, open_lock(STRS("8888"), "0009"));
    CHECK_INT(-1, open_lock(STRS("8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"), "8888"));
    CHECK_INT(-1, open_lock(STRS("0000"), "8888"));
    CHECK_INT(0, open_lock(STRS("1111"), "0000"));
    CHECK_INT(20, open_lock(NULL, 0, "5555"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

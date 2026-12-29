#include "reverse_words_iii.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("s'teL ekat edoCteeL tsetnoc", reverse_words("Let's take LeetCode contest"));
    CHECK_STR_FREE("rM gniD", reverse_words("Mr Ding"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

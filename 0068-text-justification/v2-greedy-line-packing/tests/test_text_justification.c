#include "text_justification.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_STRVEC("[This    is    an,example  of text,justification.  ]",
                 full_justify(STRS("This", "is", "an", "example", "of", "text", "justification."), 16));
}

TEST(last_line_left_justified) {
    CHECK_STRVEC("[What   must   be,acknowledgment  ,shall be        ]",
                 full_justify(STRS("What", "must", "be", "acknowledgment", "shall", "be"), 16));
}

TEST(single_word) {
    CHECK_STRVEC("[hi   ]", full_justify(STRS("hi"), 5));
}

int main(void) {
    RUN(example1);
    RUN(last_line_left_justified);
    RUN(single_word);
    return test_failures != 0;
}

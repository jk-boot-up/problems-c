#include "split_message.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[short mess<1/2>,age<2/2>]", split_message("short message", 15));
    CHECK_STRVEC("[thi<1/14>,s i<2/14>,s r<3/14>,eal<4/14>,ly <5/14>,a v<6/14>,ery<7/14>, aw<8/14>,eso<9/14>,me<10/14>,"
                 " m<11/14>,es<12/14>,sa<13/14>,ge<14/14>]",
                 split_message("this is really a very awesome message", 9));
    CHECK_STRVEC("[]", split_message("abc", 5));
    CHECK_STRVEC("[hi<1/1>]", split_message("hi", 7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

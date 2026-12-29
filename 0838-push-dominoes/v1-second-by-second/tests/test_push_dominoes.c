#include "push_dominoes.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("RR.L", push_dominoes("RR.L"));
    CHECK_STR_FREE("LL.RR.LLRRLL..", push_dominoes(".L.R...LR..L.."));
    CHECK_STR_FREE("...", push_dominoes("..."));
    CHECK_STR_FREE("RRR", push_dominoes("R.."));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

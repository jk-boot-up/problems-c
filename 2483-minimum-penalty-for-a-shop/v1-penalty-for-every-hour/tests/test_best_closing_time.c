#include "best_closing_time.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, best_closing_time("YYNY"));
    CHECK_INT(0, best_closing_time("NNNNN"));
    CHECK_INT(4, best_closing_time("YYYY"));
    CHECK_INT(5, best_closing_time("NYNYYN"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

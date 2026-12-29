#include "minimum_length_after_removal.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_length("ABFCACDB"));
    CHECK_INT(5, min_length("ACBBD"));
    CHECK_INT(0, min_length("ACDB"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

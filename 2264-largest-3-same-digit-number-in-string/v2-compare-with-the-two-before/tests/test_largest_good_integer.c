#include "largest_good_integer.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("777", largest_good_integer("6777133339"));
    CHECK_STR("000", largest_good_integer("2300019"));
    CHECK_STR("", largest_good_integer("42352338"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

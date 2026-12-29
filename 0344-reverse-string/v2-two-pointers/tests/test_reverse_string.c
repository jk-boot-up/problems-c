#include "reverse_string.h"
#include "test.h"

TEST(hello) {
    char s[] = "hello";
    reverse_string(s, 5);
    CHECK_STR("olleh", s);
}

TEST(even) {
    char s[] = "Hannah";
    reverse_string(s, 6);
    CHECK_STR("hannaH", s);
}

int main(void) {
    RUN(hello);
    RUN(even);
    return test_failures != 0;
}

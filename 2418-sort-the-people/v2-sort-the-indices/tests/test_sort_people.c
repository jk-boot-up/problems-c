#include "sort_people.h"
#include "test.h"

TEST(examples) {
    const char *out[3];
    sort_people((char *[]){"Mary", "John", "Emma"}, INTS(180, 165, 170), out);
    CHECK_STR("Mary", out[0]);
    CHECK_STR("Emma", out[1]);
    CHECK_STR("John", out[2]);
    sort_people((char *[]){"Alice", "Bob", "Bob"}, INTS(155, 185, 150), out);
    CHECK_STR("Bob", out[0]);
    CHECK_STR("Alice", out[1]);
    CHECK_STR("Bob", out[2]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

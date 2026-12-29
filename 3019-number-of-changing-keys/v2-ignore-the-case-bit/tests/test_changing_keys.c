#include "changing_keys.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_key_changes("aAbBcC"));
    CHECK_INT(0, count_key_changes("AaAaAaaA"));
    CHECK_INT(0, count_key_changes("x"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

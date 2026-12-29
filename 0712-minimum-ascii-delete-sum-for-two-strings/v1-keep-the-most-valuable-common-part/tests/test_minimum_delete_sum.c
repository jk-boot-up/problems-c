#include "minimum_delete_sum.h"
#include "test.h"

TEST(cost) {
    CHECK_INT(231, minimum_delete_sum("sea", "eat"));
    CHECK_INT(403, minimum_delete_sum("delete", "leet"));
    CHECK_INT(0, minimum_delete_sum("a", "a"));
    CHECK_INT(195, minimum_delete_sum("a", "b"));
}

int main(void) {
    RUN(cost);
    return test_failures != 0;
}

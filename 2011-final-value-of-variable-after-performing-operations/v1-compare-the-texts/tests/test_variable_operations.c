#include "variable_operations.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, final_value_after_operations(STRS("--X", "X++", "X++")));
    CHECK_INT(3, final_value_after_operations(STRS("++X", "++X", "X++")));
    CHECK_INT(0, final_value_after_operations(STRS("X++", "++X", "--X", "X--")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

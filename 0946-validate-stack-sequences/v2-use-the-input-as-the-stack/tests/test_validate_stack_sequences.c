#include "validate_stack_sequences.h"
#include "test.h"

TEST(examples) {
    CHECK(validate_stack_sequences((int[]){1, 2, 3, 4, 5}, (int[]){4, 5, 3, 2, 1}, 5));
    CHECK(!validate_stack_sequences((int[]){1, 2, 3, 4, 5}, (int[]){4, 3, 5, 1, 2}, 5));
    CHECK(validate_stack_sequences((int[]){1}, (int[]){1}, 1));
    CHECK(validate_stack_sequences((int[]){2, 1, 0}, (int[]){1, 2, 0}, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

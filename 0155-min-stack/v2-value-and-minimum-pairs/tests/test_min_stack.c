#include "min_stack.h"
#include "test.h"

TEST(example) {
    MinStack *s = min_stack_create();
    min_stack_push(s, -2);
    min_stack_push(s, 0);
    min_stack_push(s, -3);
    CHECK_INT(-3, min_stack_get_min(s));
    min_stack_pop(s);
    CHECK_INT(0, min_stack_top(s));
    CHECK_INT(-2, min_stack_get_min(s));
    min_stack_free(s);
}

TEST(duplicates_of_minimum) {
    MinStack *s = min_stack_create();
    min_stack_push(s, 1);
    min_stack_push(s, 1);
    min_stack_pop(s);
    CHECK_INT(1, min_stack_get_min(s));
    min_stack_free(s);
}

int main(void) {
    RUN(example);
    RUN(duplicates_of_minimum);
    return test_failures != 0;
}

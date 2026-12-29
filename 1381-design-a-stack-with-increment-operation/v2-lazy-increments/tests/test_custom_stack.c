#include "custom_stack.h"
#include "test.h"

TEST(example) {
    CustomStack *s = custom_stack_create(3);
    custom_stack_push(s, 1);
    custom_stack_push(s, 2);
    CHECK_INT(2, custom_stack_pop(s));
    for (int x = 2; x <= 4; x++) custom_stack_push(s, x);
    custom_stack_increment(s, 5, 100);
    custom_stack_increment(s, 2, 100);
    CHECK_INT(103, custom_stack_pop(s));
    CHECK_INT(202, custom_stack_pop(s));
    CHECK_INT(201, custom_stack_pop(s));
    CHECK_INT(-1, custom_stack_pop(s));
    custom_stack_free(s);
}

TEST(increment_on_empty_and_reuse) {
    CustomStack *s = custom_stack_create(2);
    custom_stack_increment(s, 3, 5);
    custom_stack_push(s, 1);
    custom_stack_increment(s, 1, 10);
    CHECK_INT(11, custom_stack_pop(s));
    custom_stack_push(s, 7);
    CHECK_INT(7, custom_stack_pop(s));
    custom_stack_free(s);
}

int main(void) {
    RUN(example);
    RUN(increment_on_empty_and_reuse);
    return test_failures != 0;
}

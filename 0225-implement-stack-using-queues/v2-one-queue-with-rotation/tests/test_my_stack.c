#include "my_stack.h"
#include "test.h"

TEST(example) {
    MyStack *s = my_stack_create();
    my_stack_push(s, 1);
    my_stack_push(s, 2);
    CHECK_INT(2, my_stack_top(s));
    CHECK_INT(2, my_stack_pop(s));
    CHECK(!my_stack_empty(s));
    my_stack_push(s, 3);
    CHECK_INT(3, my_stack_pop(s));
    CHECK_INT(1, my_stack_pop(s));
    CHECK(my_stack_empty(s));
    my_stack_free(s);
}

TEST(many) {
    MyStack *s = my_stack_create();
    for (int i = 0; i < 50; i++) my_stack_push(s, i);
    for (int i = 49; i >= 0; i--) CHECK_INT(i, my_stack_pop(s));
    CHECK(my_stack_empty(s));
    my_stack_free(s);
}

int main(void) {
    RUN(example);
    RUN(many);
    return test_failures != 0;
}

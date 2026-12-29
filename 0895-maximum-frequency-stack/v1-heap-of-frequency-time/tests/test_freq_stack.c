#include "freq_stack.h"
#include "test.h"

TEST(example) {
    FreqStack *s = freq_stack_create();
    int values[] = {5, 7, 5, 7, 4, 5};
    for (int i = 0; i < 6; i++) freq_stack_push(s, values[i]);
    CHECK_INT(5, freq_stack_pop(s));
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(5, freq_stack_pop(s));
    CHECK_INT(4, freq_stack_pop(s));
    freq_stack_push(s, 7);
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(5, freq_stack_pop(s));
    freq_stack_free(s);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}

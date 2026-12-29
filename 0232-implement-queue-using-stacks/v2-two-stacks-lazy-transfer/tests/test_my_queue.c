#include "my_queue.h"
#include "test.h"

TEST(example) {
    MyQueue *q = my_queue_create();
    my_queue_push(q, 1);
    my_queue_push(q, 2);
    CHECK_INT(1, my_queue_peek(q));
    CHECK_INT(1, my_queue_pop(q));
    CHECK(!my_queue_empty(q));
    my_queue_push(q, 3);
    CHECK_INT(2, my_queue_pop(q));
    CHECK_INT(3, my_queue_pop(q));
    CHECK(my_queue_empty(q));
    my_queue_free(q);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}

#include "my_circular_queue.h"
#include "test.h"

TEST(example) {
    MyCircularQueue *q = my_circular_queue_create(3);
    for (int i = 1; i <= 3; i++) CHECK(my_circular_queue_enqueue(q, i));
    CHECK(!my_circular_queue_enqueue(q, 4));
    CHECK_INT(3, my_circular_queue_rear(q));
    CHECK(my_circular_queue_is_full(q));
    CHECK(my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_enqueue(q, 4));
    CHECK_INT(4, my_circular_queue_rear(q));
    CHECK_INT(2, my_circular_queue_front(q));
    my_circular_queue_free(q);
}

TEST(empty_queue) {
    MyCircularQueue *q = my_circular_queue_create(1);
    CHECK(my_circular_queue_is_empty(q));
    CHECK_INT(-1, my_circular_queue_front(q));
    CHECK_INT(-1, my_circular_queue_rear(q));
    CHECK(!my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_enqueue(q, 9));
    CHECK(my_circular_queue_is_full(q));
    CHECK(my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_is_empty(q));
    my_circular_queue_free(q);
}

int main(void) {
    RUN(example);
    RUN(empty_queue);
    return test_failures != 0;
}

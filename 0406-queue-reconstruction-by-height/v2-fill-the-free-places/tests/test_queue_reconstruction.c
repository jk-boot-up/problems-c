#include "queue_reconstruction.h"
#include "test.h"

TEST(examples) {
    int queue[6][2];
    reconstruct_queue(ROWS(2, {7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}), queue);
    CHECK_GRID(queue, 5, 0, 7, 0, 5, 2, 6, 1, 4, 4, 7, 1);
    reconstruct_queue(ROWS(2, {6, 0}, {5, 0}, {4, 0}, {3, 2}, {2, 2}, {1, 4}), queue);
    CHECK_GRID(queue, 4, 0, 5, 0, 2, 2, 3, 2, 1, 4, 6, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

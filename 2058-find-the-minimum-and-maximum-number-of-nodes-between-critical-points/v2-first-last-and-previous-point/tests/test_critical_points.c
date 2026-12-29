#include "critical_points.h"
#include "list_node.h"
#include "test.h"

static void check(int smallest, int largest, ListNode *list) {
    int out[2];
    nodes_between_critical_points(list, out);
    CHECK_ARR(out, 2, smallest, largest);
    list_free(list);
}

TEST(examples) {
    check(-1, -1, LIST(3, 1));
    check(1, 3, LIST(5, 3, 1, 2, 5, 1, 2));
    check(3, 3, LIST(1, 3, 2, 2, 3, 2, 2, 2, 7));
    check(-1, -1, LIST(1, 3, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

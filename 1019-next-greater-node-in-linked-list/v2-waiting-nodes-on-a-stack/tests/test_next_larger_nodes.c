#include "next_larger_nodes.h"
#include "list_node.h"
#include "test.h"

static int *run(ListNode *list, int expected) {
    int size, *answer = next_larger_nodes(list, &size);
    CHECK_INT(expected, size);
    list_free(list);
    return answer;
}

TEST(examples) {
    int *a = run(LIST(2, 1, 5), 3), *b = run(LIST(2, 7, 4, 3, 5), 5), *c = run(LIST(3, 3), 2);
    CHECK_ARR(a, 3, 5, 5, 0);
    CHECK_ARR(b, 5, 7, 0, 5, 5, 0);
    CHECK_ARR(c, 2, 0, 0);
    free(a);
    free(b);
    free(c);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

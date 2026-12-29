#include "partition_list.h"
#include "list_node.h"
#include "test.h"

TEST(example1) {
    CHECK_LIST("[1,2,2,4,3,5]", partition(LIST(1, 4, 3, 2, 5, 2), 3));
}

TEST(two_nodes) {
    CHECK_LIST("[1,2]", partition(LIST(2, 1), 2));
}

TEST(empty) {
    CHECK(partition(NULL, 0) == NULL);
}

int main(void) {
    RUN(example1);
    RUN(two_nodes);
    RUN(empty);
    return test_failures != 0;
}

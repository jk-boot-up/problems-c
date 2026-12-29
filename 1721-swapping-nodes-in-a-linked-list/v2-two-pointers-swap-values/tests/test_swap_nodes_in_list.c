#include "swap_nodes_in_list.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,4,3,2,5]", swap_nodes(LIST(1, 2, 3, 4, 5), 2));
    CHECK_LIST("[7,9,6,6,8,7,3,0,9,5]", swap_nodes(LIST(7, 9, 6, 6, 7, 8, 3, 0, 9, 5), 5));
    CHECK_LIST("[1]", swap_nodes(LIST(1), 1));
    CHECK_LIST("[2,1]", swap_nodes(LIST(1, 2), 1));
    CHECK_LIST("[1,2,3]", swap_nodes(LIST(1, 2, 3), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

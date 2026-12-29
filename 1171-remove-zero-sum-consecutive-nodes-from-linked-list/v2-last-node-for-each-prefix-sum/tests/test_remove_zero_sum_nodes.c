#include "remove_zero_sum_nodes.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[3,1]", remove_zero_sum_sublists(LIST(1, 2, -3, 3, 1)));
    CHECK_LIST("[1,2,4]", remove_zero_sum_sublists(LIST(1, 2, 3, -3, 4)));
    CHECK_LIST("[1]", remove_zero_sum_sublists(LIST(1, 2, 3, -3, -2)));
    CHECK(remove_zero_sum_sublists(LIST(1, -1)) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

#include "swap_nodes_in_pairs.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[2,1,4,3]", swap_pairs(LIST(1, 2, 3, 4)));
    CHECK_LIST("[2,1,3]", swap_pairs(LIST(1, 2, 3)));
    CHECK(swap_pairs(NULL) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

#include "delete_nodes_in_array.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[4,5]", modified_list(INTS(1, 2, 3), LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[2,2,2]", modified_list(INTS(1), LIST(1, 2, 1, 2, 1, 2)));
    CHECK_LIST("[1,2,3,4]", modified_list(INTS(5), LIST(1, 2, 3, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

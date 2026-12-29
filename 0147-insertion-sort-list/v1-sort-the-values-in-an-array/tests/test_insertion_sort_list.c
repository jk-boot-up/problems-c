#include "insertion_sort_list.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,2,3,4]", insertion_sort_list(LIST(4, 2, 1, 3)));
    CHECK_LIST("[-1,0,3,4,5]", insertion_sort_list(LIST(-1, 5, 3, 4, 0)));
    CHECK_LIST("[1,1,2,2]", insertion_sort_list(LIST(2, 1, 2, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

#include "merge_in_between.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[10,1,13,1000000,1000001,1000002,5]",
               merge_in_between(LIST(10, 1, 13, 6, 9, 5), 3, 4, LIST(1000000, 1000001, 1000002)));
    CHECK_LIST("[0,1,70,71,72,6]", merge_in_between(LIST(0, 1, 2, 3, 4, 5, 6), 2, 5, LIST(70, 71, 72)));
    CHECK_LIST("[1,9,3]", merge_in_between(LIST(1, 2, 3), 1, 1, LIST(9)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

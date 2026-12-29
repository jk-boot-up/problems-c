#include "split_list_to_parts.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    ListNode *parts[5];
    split_list_to_parts(LIST(1, 2, 3), 5, parts);
    CHECK_LIST("[1]", parts[0]);
    CHECK_LIST("[2]", parts[1]);
    CHECK_LIST("[3]", parts[2]);
    CHECK(!parts[3] && !parts[4]);
    split_list_to_parts(LIST(1, 2, 3, 4, 5, 6, 7, 8, 9, 10), 3, parts);
    CHECK_LIST("[1,2,3,4]", parts[0]);
    CHECK_LIST("[5,6,7]", parts[1]);
    CHECK_LIST("[8,9,10]", parts[2]);
    split_list_to_parts(NULL, 2, parts);
    CHECK(!parts[0] && !parts[1]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

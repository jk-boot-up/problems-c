#include "merge_k_sorted_lists.h"
#include "list_node.h"
#include "test.h"

TEST(three) {
    ListNode *lists[] = {LIST(1, 4, 5), LIST(1, 3, 4), LIST(2, 6)};
    CHECK_LIST("[1,1,2,3,4,4,5,6]", merge_k_lists(lists, 3));
}

TEST(empty) {
    ListNode *lists[] = {NULL};
    CHECK(merge_k_lists(lists, 0) == NULL);
    CHECK(merge_k_lists(lists, 1) == NULL);
}

TEST(many) {
    ListNode *lists[7];
    for (int i = 0; i < 7; i++) lists[i] = LIST(i, i + 7, i + 14);
    CHECK_LIST("[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20]", merge_k_lists(lists, 7));
}

int main(void) {
    RUN(three);
    RUN(empty);
    RUN(many);
    return test_failures != 0;
}

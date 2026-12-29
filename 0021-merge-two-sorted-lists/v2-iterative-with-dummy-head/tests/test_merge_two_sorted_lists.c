#include "merge_two_sorted_lists.h"
#include "list_node.h"
#include "test.h"

TEST(interleaved) {
    CHECK_LIST("[1,1,2,3,4,4]", merge_two_lists(LIST(1, 2, 4), LIST(1, 3, 4)));
}

TEST(both_empty) {
    CHECK(merge_two_lists(NULL, NULL) == NULL);
}

TEST(one_empty) {
    CHECK_LIST("[0]", merge_two_lists(NULL, LIST(0)));
}

int main(void) {
    RUN(interleaved);
    RUN(both_empty);
    RUN(one_empty);
    return test_failures != 0;
}

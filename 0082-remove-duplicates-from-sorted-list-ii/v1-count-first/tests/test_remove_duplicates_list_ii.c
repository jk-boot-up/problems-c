#include "remove_duplicates_list_ii.h"
#include "list_node.h"
#include "test.h"

TEST(middle_runs) {
    CHECK_LIST("[1,2,5]", delete_duplicates(LIST(1, 2, 3, 3, 4, 4, 5)));
}

TEST(run_at_head) {
    CHECK_LIST("[2,3]", delete_duplicates(LIST(1, 1, 1, 2, 3)));
}

TEST(all_duplicates) {
    CHECK(delete_duplicates(LIST(1, 1)) == NULL);
}

int main(void) {
    RUN(middle_runs);
    RUN(run_at_head);
    RUN(all_duplicates);
    return test_failures != 0;
}

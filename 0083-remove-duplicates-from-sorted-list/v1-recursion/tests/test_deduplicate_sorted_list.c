#include "deduplicate_sorted_list.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,2]", delete_duplicates(LIST(1, 1, 2)));
    CHECK_LIST("[1,2,3]", delete_duplicates(LIST(1, 1, 2, 3, 3)));
    CHECK_LIST("[4]", delete_duplicates(LIST(4, 4, 4)));
    CHECK(delete_duplicates(NULL) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

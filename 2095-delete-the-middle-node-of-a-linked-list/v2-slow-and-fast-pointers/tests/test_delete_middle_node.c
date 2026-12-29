#include "delete_middle_node.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,3,4,1,2,6]", delete_middle(LIST(1, 3, 4, 7, 1, 2, 6)));
    CHECK_LIST("[1,2,4]", delete_middle(LIST(1, 2, 3, 4)));
    CHECK_LIST("[2]", delete_middle(LIST(2, 1)));
    CHECK(delete_middle(LIST(1)) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

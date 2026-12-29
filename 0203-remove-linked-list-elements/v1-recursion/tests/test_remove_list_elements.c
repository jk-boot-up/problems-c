#include "remove_list_elements.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,2,3,4,5]", remove_elements(LIST(1, 2, 6, 3, 4, 5, 6), 6));
    CHECK(remove_elements(NULL, 1) == NULL);
    CHECK(remove_elements(LIST(7, 7, 7, 7), 7) == NULL);
    CHECK_LIST("[2]", remove_elements(LIST(1, 2), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

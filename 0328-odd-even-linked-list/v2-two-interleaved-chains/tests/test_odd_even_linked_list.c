#include "odd_even_linked_list.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[1,3,5,2,4]", odd_even_list(LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[2,3,6,7,1,5,4]", odd_even_list(LIST(2, 1, 3, 5, 6, 4, 7)));
    CHECK(odd_even_list(NULL) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

#include "reverse_even_length_groups.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    CHECK_LIST("[5,6,2,3,9,1,4,8,3,7]", reverse_even_length_groups(LIST(5, 2, 6, 3, 9, 1, 7, 3, 8, 4)));
    CHECK_LIST("[1,0,1,6]", reverse_even_length_groups(LIST(1, 1, 0, 6)));
    CHECK_LIST("[1,0,1,5,6]", reverse_even_length_groups(LIST(1, 1, 0, 6, 5)));
    CHECK_LIST("[2,1]", reverse_even_length_groups(LIST(2, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

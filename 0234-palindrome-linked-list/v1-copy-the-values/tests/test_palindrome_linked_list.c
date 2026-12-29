#include "palindrome_linked_list.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    ListNode *even = LIST(1, 2, 2, 1), *two = LIST(1, 2), *odd = LIST(1, 2, 3, 2, 1);
    CHECK(is_palindrome(even));
    CHECK(!is_palindrome(two));
    CHECK(is_palindrome(odd));
    CHECK_LIST("[1,2,2,1]", even);
    CHECK_LIST("[1,2]", two);
    CHECK_LIST("[1,2,3,2,1]", odd);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

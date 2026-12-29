#include "reverse_k_group.h"
#include "list_node.h"
#include "test.h"

TEST(pairs) {
    CHECK_LIST("[2,1,4,3,5]", reverse_k_group(LIST(1, 2, 3, 4, 5), 2));
}

TEST(triples) {
    CHECK_LIST("[3,2,1,4,5]", reverse_k_group(LIST(1, 2, 3, 4, 5), 3));
}

TEST(k_one) {
    CHECK_LIST("[1,2]", reverse_k_group(LIST(1, 2), 1));
}

int main(void) {
    RUN(pairs);
    RUN(triples);
    RUN(k_one);
    return test_failures != 0;
}

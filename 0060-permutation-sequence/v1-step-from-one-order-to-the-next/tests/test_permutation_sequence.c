#include "permutation_sequence.h"
#include "test.h"

TEST(finds) {
    CHECK_STR_FREE("213", get_permutation(3, 3));
    CHECK_STR_FREE("2314", get_permutation(4, 9));
    CHECK_STR_FREE("123", get_permutation(3, 1));
    CHECK_STR_FREE("321", get_permutation(3, 6));
    CHECK_STR_FREE("1", get_permutation(1, 1));
    CHECK_STR_FREE("987654321", get_permutation(9, 362880));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}

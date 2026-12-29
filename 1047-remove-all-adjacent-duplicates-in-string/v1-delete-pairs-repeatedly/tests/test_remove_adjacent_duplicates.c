#include "remove_adjacent_duplicates.h"
#include "test.h"

TEST(removes) {
    CHECK_STR_FREE("ca", remove_duplicates("abbaca"));
    CHECK_STR_FREE("ay", remove_duplicates("azxxzy"));
    CHECK_STR_FREE("", remove_duplicates("aa"));
    CHECK_STR_FREE("abc", remove_duplicates("abc"));
}

int main(void) {
    RUN(removes);
    return test_failures != 0;
}

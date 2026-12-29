#include "min_remove_to_make_valid.h"
#include "test.h"

TEST(removes) {
    CHECK_STR_FREE("lee(t(c)o)de", min_remove_to_make_valid("lee(t(c)o)de)"));
    CHECK_STR_FREE("ab(c)d", min_remove_to_make_valid("a)b(c)d"));
    CHECK_STR_FREE("", min_remove_to_make_valid("))(("));
    CHECK_STR_FREE("a(b(c)d)", min_remove_to_make_valid("(a(b(c)d)"));
    CHECK_STR_FREE("abc", min_remove_to_make_valid("abc"));
    CHECK_STR_FREE("()", min_remove_to_make_valid("())"));
}

int main(void) {
    RUN(removes);
    return test_failures != 0;
}

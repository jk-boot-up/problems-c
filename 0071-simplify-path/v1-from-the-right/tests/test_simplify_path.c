#include "simplify_path.h"
#include "test.h"

TEST(simplifies) {
    CHECK_STR_FREE("/home", simplify_path("/home/"));
    CHECK_STR_FREE("/home/foo", simplify_path("/home//foo/"));
    CHECK_STR_FREE("/home/user/Pictures", simplify_path("/home/user/Documents/../Pictures"));
    CHECK_STR_FREE("/", simplify_path("/../"));
    CHECK_STR_FREE("/.../b/d", simplify_path("/.../a/../b/c/../d/./"));
    CHECK_STR_FREE("/c", simplify_path("/a/./b/../../c/"));
}

int main(void) {
    RUN(simplifies);
    return test_failures != 0;
}

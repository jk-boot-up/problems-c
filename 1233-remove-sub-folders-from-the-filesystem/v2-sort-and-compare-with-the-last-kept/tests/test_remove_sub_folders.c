#include "remove_sub_folders.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[/a,/c/d,/c/f]", remove_subfolders(STRS("/a", "/a/b", "/c/d", "/c/d/e", "/c/f")));
    CHECK_STRVEC_ANY("[/a]", remove_subfolders(STRS("/a", "/a/b/c", "/a/b/d")));
    CHECK_STRVEC_ANY("[/a/b/c,/a/b/ca,/a/b/d]", remove_subfolders(STRS("/a/b/c", "/a/b/ca", "/a/b/d")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

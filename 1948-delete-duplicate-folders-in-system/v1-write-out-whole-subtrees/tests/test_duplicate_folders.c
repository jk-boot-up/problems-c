#include "duplicate_folders.h"
#include "util.h"
#include "vec.h"
#include "test.h"

#define PATH(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

static Vec kept(const StrVec *paths, int n) {
    Vec out = delete_duplicate_folder(paths, n);
    sort_ints(out.data, out.len);
    return out;
}

TEST(examples) {
    StrVec a[] = {PATH("a"), PATH("c"), PATH("d"), PATH("a", "b"), PATH("c", "b"), PATH("d", "a")};
    StrVec b[] = {PATH("a"), PATH("c"), PATH("a", "b"), PATH("c", "b"), PATH("a", "b", "x"), PATH("a", "b", "x", "y"),
                  PATH("w"), PATH("w", "y")};
    StrVec c[] = {PATH("a", "b"), PATH("c", "d"), PATH("c"), PATH("a")};
    CHECK_VEC("[2,5]", kept(a, 6));
    CHECK_VEC("[0,1,2,3]", kept(b, 8));
    CHECK_VEC("[0,1,2,3]", kept(c, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

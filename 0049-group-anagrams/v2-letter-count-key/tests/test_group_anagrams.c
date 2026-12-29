#include "group_anagrams.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    /* eat, tea, ate / tan, nat / bat */
    CHECK_VEC2("[[0,1,3],[2,4],[5]]", group_anagrams(STRS("eat", "tea", "tan", "ate", "nat", "bat")));
}

TEST(empty_string) {
    CHECK_VEC2("[[0]]", group_anagrams(STRS("")));
}

TEST(single) {
    CHECK_VEC2("[[0]]", group_anagrams(STRS("a")));
}

int main(void) {
    RUN(example1);
    RUN(empty_string);
    RUN(single);
    return test_failures != 0;
}

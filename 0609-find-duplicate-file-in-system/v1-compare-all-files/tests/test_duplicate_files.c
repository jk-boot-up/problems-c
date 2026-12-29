#include "duplicate_files.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[root/a/1.txt root/c/3.txt,root/a/2.txt root/c/d/4.txt root/4.txt]",
                     find_duplicate(STRS("root/a 1.txt(abcd) 2.txt(efgh)", "root/c 3.txt(abcd)", "root/c/d 4.txt(efgh)",
                                         "root 4.txt(efgh)")));
    CHECK_STRVEC_ANY("[]", find_duplicate(STRS("root/a 1.txt(x)", "root/b 1.txt(y)")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

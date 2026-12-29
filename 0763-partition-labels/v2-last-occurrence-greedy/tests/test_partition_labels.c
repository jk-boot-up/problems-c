#include "partition_labels.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[9,7,8]", partition_labels("ababcbacadefegdehijhklij"));
    CHECK_VEC("[10]", partition_labels("eccbbbbdec"));
    CHECK_VEC("[1,1,1]", partition_labels("abc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

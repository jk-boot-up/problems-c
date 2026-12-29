#include "reverse_only_letters.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("dc-ba", reverse_only_letters("ab-cd"));
    CHECK_STR_FREE("j-Ih-gfE-dCba", reverse_only_letters("a-bC-dEf-ghIj"));
    CHECK_STR_FREE("Qedo1ct-eeLg=ntse-T!", reverse_only_letters("Test1ng-Leet=code-Q!"));
    CHECK_STR_FREE("7_28]", reverse_only_letters("7_28]"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

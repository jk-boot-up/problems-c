#include "string_compression.h"
#include "util.h"
#include "test.h"

static char *run(const char *s) {
    char *chars = copy_str(s), *shorter = copy_mem(chars, compress(chars, (int)strlen(s)));
    free(chars);
    return shorter;
}

TEST(examples) {
    CHECK_STR_FREE("a2b2c3", run("aabbccc"));
    CHECK_STR_FREE("a", run("a"));
    CHECK_STR_FREE("ab12", run("abbbbbbbbbbbb"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

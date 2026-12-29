#include "defang_ip_address.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("1[.]1[.]1[.]1", defang_ip_addr("1.1.1.1"));
    CHECK_STR_FREE("255[.]100[.]50[.]0", defang_ip_addr("255.100.50.0"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

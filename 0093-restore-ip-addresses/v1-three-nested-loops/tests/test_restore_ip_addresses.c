#include "restore_ip_addresses.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[255.255.11.135,255.255.111.35]", restore_ip_addresses("25525511135"));
    CHECK_STRVEC("[0.0.0.0]", restore_ip_addresses("0000"));
    CHECK_STRVEC("[1.0.10.23,1.0.102.3,10.1.0.23,10.10.2.3,101.0.2.3]", restore_ip_addresses("101023"));
    CHECK_STRVEC("[255.255.255.255]", restore_ip_addresses("255255255255"));
    CHECK_STRVEC("[]", restore_ip_addresses("111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

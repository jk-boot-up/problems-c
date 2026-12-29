#include "validate_ip_address.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("IPv4", valid_ip_address("172.16.254.1"));
    CHECK_STR("IPv6", valid_ip_address("2001:0db8:85a3:0:0:8A2E:0370:7334"));
    CHECK_STR("Neither", valid_ip_address("256.256.256.256"));
    CHECK_STR("Neither", valid_ip_address("192.168.01.1"));
    CHECK_STR("Neither", valid_ip_address("1.1.1.1."));
    CHECK_STR("Neither", valid_ip_address("2001:0db8:85a3::8A2E:037j:7334"));
    CHECK_STR("Neither", valid_ip_address("02001:0db8:85a3:0000:0000:8a2e:0370:7334"));
    CHECK_STR("IPv4", valid_ip_address("0.0.0.0"));
    CHECK_STR("Neither", valid_ip_address("1.1.1"));
    CHECK_STR("Neither", valid_ip_address(""));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

#include "subdomain_visits.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[9001 com,9001 discuss.leetcode.com,9001 leetcode.com]", subdomain_visits(STRS("9001 discuss.leetcode.com")));
    CHECK_STRVEC_ANY("[1 intel.mail.com,5 org,5 wiki.org,50 yahoo.com,900 google.mail.com,901 mail.com,951 com]",
                     subdomain_visits(STRS("900 google.mail.com", "50 yahoo.com", "1 intel.mail.com", "5 wiki.org")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

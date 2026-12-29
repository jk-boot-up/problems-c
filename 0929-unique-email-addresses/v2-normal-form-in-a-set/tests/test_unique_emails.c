#include "unique_emails.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, num_unique_emails(STRS("test.email+alex@leetcode.com", "test.e.mail+bob.cathy@leetcode.com",
                                        "testemail+david@lee.tcode.com")));
    CHECK_INT(3, num_unique_emails(STRS("a@leetcode.com", "b@leetcode.com", "c@leetcode.com")));
    CHECK_INT(1, num_unique_emails(STRS("a.b@x.com", "ab+@x.com", "a.b.+c.d@x.com")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

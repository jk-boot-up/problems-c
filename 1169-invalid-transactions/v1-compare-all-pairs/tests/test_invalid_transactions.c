#include "invalid_transactions.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[alice,20,800,mtv,alice,50,100,beijing]",
                     invalid_transactions(STRS("alice,20,800,mtv", "alice,50,100,beijing")));
    CHECK_STRVEC_ANY("[alice,50,1200,mtv]", invalid_transactions(STRS("alice,20,800,mtv", "alice,50,1200,mtv")));
    CHECK_STRVEC_ANY("[bob,50,1200,mtv]", invalid_transactions(STRS("alice,20,800,mtv", "bob,50,1200,mtv")));
    CHECK_STRVEC_ANY("[]", invalid_transactions(STRS("a,0,10,x", "a,61,10,y")));
    CHECK_STRVEC_ANY("[a,0,10,x,a,0,10,x,a,60,10,y]", invalid_transactions(STRS("a,0,10,x", "a,60,10,y", "a,0,10,x")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}

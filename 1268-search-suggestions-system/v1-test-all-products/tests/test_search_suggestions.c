#include "search_suggestions.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    StrVec out[5];
    suggested_products(STRS("mobile", "mouse", "moneypot", "monitor", "mousepad"), "mouse", out);
    for (int i = 0; i < 2; i++) CHECK_STRVEC("[mobile,moneypot,monitor]", out[i]);
    for (int i = 2; i < 5; i++) CHECK_STRVEC("[mouse,mousepad]", out[i]);
}

TEST(one_product) {
    StrVec out[6];
    suggested_products(STRS("havana"), "havana", out);
    for (int i = 0; i < 6; i++) CHECK_STRVEC("[havana]", out[i]);
}

TEST(no_matches) {
    StrVec out[2];
    suggested_products(STRS("abc"), "xy", out);
    for (int i = 0; i < 2; i++) CHECK_STRVEC("[]", out[i]);
}

int main(void) {
    RUN(example);
    RUN(one_product);
    RUN(no_matches);
    return test_failures != 0;
}

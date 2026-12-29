#include "browser_history.h"
#include "test.h"

TEST(example) {
    BrowserHistory *h = browser_history_create("leetcode.com");
    browser_history_visit(h, "google.com");
    browser_history_visit(h, "facebook.com");
    browser_history_visit(h, "youtube.com");
    CHECK_STR("facebook.com", browser_history_back(h, 1));
    CHECK_STR("google.com", browser_history_back(h, 1));
    CHECK_STR("facebook.com", browser_history_forward(h, 1));
    browser_history_visit(h, "linkedin.com");
    CHECK_STR("linkedin.com", browser_history_forward(h, 2));
    CHECK_STR("google.com", browser_history_back(h, 2));
    CHECK_STR("leetcode.com", browser_history_back(h, 7));
    browser_history_free(h);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}

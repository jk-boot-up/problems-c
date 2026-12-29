#include "tiny_url_codec.h"
#include "test.h"

TEST(decodes_what_it_encoded) {
    TinyUrl *t = tiny_url_create();
    char *codes[200], url[80];
    for (int i = 0; i < 200; i++) {
        snprintf(url, sizeof url, "https://leetcode.com/problems/design-tinyurl/%d", i);
        codes[i] = tiny_url_encode(t, url);
    }
    for (int i = 0; i < 200; i++) {
        snprintf(url, sizeof url, "https://leetcode.com/problems/design-tinyurl/%d", i);
        CHECK_STR(url, tiny_url_decode(t, codes[i]));
        for (int j = 0; j < i; j++) CHECK(strcmp(codes[i], codes[j]) != 0);
    }
    for (int i = 0; i < 200; i++) free(codes[i]);
    tiny_url_free(t);
}

int main(void) {
    RUN(decodes_what_it_encoded);
    return test_failures != 0;
}

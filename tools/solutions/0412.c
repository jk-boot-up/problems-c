//// h
/* Returns the lines for 1 to n: "Fizz" for multiples of 3, "Buzz" for multiples of 5, "FizzBuzz" for both, else the number. */
StrVec fizz_buzz(int n);
//// v1
StrVec fizz_buzz(int n) {
    StrVec out = {0};
    for (int i = 1; i <= n; i++) {
        char text[16];
        if (i % 3 == 0 || i % 5 == 0) snprintf(text, sizeof text, "%s%s", i % 3 == 0 ? "Fizz" : "", i % 5 == 0 ? "Buzz" : "");
        else snprintf(text, sizeof text, "%d", i);
        strvec_push(&out, copy_str(text));
    }
    return out;
}
//// v2
static const struct {
    int divisor;
    const char *word;
} RULES[] = {{3, "Fizz"}, {5, "Buzz"}};

StrVec fizz_buzz(int n) {
    StrVec out = {0};
    for (int i = 1; i <= n; i++) {
        StrBuf text = {0};
        for (size_t k = 0; k < sizeof RULES / sizeof *RULES; k++) {
            if (i % RULES[k].divisor == 0) sb_str(&text, RULES[k].word);
        }
        if (text.len == 0) sb_int(&text, i);
        strvec_push(&out, sb_take(&text));
    }
    return out;
}
//// test
TEST(fifteen) {
    CHECK_STRVEC("[1,2,Fizz,4,Buzz,Fizz,7,8,Fizz,Buzz,11,Fizz,13,14,FizzBuzz]", fizz_buzz(15));
}

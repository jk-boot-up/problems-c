#include "fizz_buzz.h"
#include "vec.h"
#include "test.h"

TEST(fifteen) {
    CHECK_STRVEC("[1,2,Fizz,4,Buzz,Fizz,7,8,Fizz,Buzz,11,Fizz,13,14,FizzBuzz]", fizz_buzz(15));
}

int main(void) {
    RUN(fifteen);
    return test_failures != 0;
}

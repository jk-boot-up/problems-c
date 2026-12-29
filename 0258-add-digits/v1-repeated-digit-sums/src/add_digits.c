#include "add_digits.h"

int add_digits(int num) {
    while (num >= 10) {
        int sum = 0;
        for (int n = num; n > 0; n /= 10) sum += n % 10;
        num = sum;
    }
    return num;
}

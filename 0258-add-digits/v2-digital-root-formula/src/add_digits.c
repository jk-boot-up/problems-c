#include "add_digits.h"

int add_digits(int num) {
    return num == 0 ? 0 : 1 + (num - 1) % 9;
}

#include "height_checker.h"

int height_checker(const int *heights, int n) {
    int count[101] = {0}, wrong = 0, expected = 0;
    for (int i = 0; i < n; i++) count[heights[i]]++;
    for (int i = 0; i < n; i++) {
        while (count[expected] == 0) expected++;
        wrong += heights[i] != expected;
        count[expected]--;
    }
    return wrong;
}

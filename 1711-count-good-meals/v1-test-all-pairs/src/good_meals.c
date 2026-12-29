#include "good_meals.h"

int count_pairs(const int *deliciousness, int n) {
    long long meals = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int sum = deliciousness[i] + deliciousness[j];
            meals += sum > 0 && (sum & (sum - 1)) == 0;
        }
    }
    return (int)(meals % 1000000007);
}

#include "flowers_in_full_bloom.h"

void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    for (int j = 0; j < count; j++) {
        answer[j] = 0;
        for (int i = 0; i < n; i++) answer[j] += flowers[i][0] <= people[j] && people[j] <= flowers[i][1];
    }
}

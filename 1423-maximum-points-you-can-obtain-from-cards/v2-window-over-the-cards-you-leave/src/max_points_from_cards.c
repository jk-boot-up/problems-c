#include "max_points_from_cards.h"

#include "util.h"

int max_score(const int *card_points, int n, int k) {
    int sum = 0;
    for (int i = 0; i < k; i++) sum += card_points[i];
    int best = sum;
    for (int back = 1; back <= k; back++) {
        sum += card_points[n - back] - card_points[k - back];
        best = imax(best, sum);
    }
    return best;
}

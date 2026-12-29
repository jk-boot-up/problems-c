#include "max_points_from_cards.h"

#include "util.h"

int max_score(const int *card_points, int n, int k) {
    if (k == 0) return 0;
    return imax(card_points[0] + max_score(card_points + 1, n - 1, k - 1),
                card_points[n - 1] + max_score(card_points, n - 1, k - 1));
}

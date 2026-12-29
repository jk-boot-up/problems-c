#include "max_points_on_a_line.h"

#include "util.h"

int max_points(int (*points)[2], int n) {
    int best = imin(n, 2);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
            int count = 2;
            for (int k = j + 1; k < n; k++) {
                if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) count++;
            }
            best = imax(best, count);
        }
    }
    return best;
}

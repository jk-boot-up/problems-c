#include "paint_grid.h"

#define MOD 1000000007

typedef struct {
    long long m[2][2];
} Matrix;

static Matrix multiply(Matrix a, Matrix b) {
    Matrix c;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) c.m[i][j] = (a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j]) % MOD;
    }
    return c;
}

int num_of_ways(int n) {
    Matrix power = {{{3, 2}, {2, 2}}}, result = {{{1, 0}, {0, 1}}};
    for (int e = n - 1; e > 0; e >>= 1) {
        if (e & 1) result = multiply(result, power);
        power = multiply(power, power);
    }
    return (int)(6 * (result.m[0][0] + result.m[0][1] + result.m[1][0] + result.m[1][1]) % MOD);
}

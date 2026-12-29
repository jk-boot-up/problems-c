//// h
/*
 * Returns in how many ways a grid with n rows and 3 columns can be painted with three colors so that neighbours differ,
 * modulo 1,000,000,007.
 */
int num_of_ways(int n);
//// v1
int num_of_ways(int n) {
    const int mod = 1000000007;
    long long aba = 6, abc = 6; /* ways whose last row has two or three colors */
    for (int row = 1; row < n; row++) {
        long long next = (3 * aba + 2 * abc) % mod;
        abc = 2 * (aba + abc) % mod;
        aba = next;
    }
    return (int)((aba + abc) % mod);
}
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(12, num_of_ways(1));
    CHECK_INT(54, num_of_ways(2));
    CHECK_INT(246, num_of_ways(3));
    CHECK_INT(30228214, num_of_ways(5000));
}

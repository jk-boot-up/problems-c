//// h
/*
 * Each of the n logs is {birth, death}, years from 1950 to 2050; in the year of death, a person does not count. Returns the
 * earliest year with the most living people.
 */
int maximum_population(int (*logs)[2], int n);
//// v1
int maximum_population(int (*logs)[2], int n) {
    int best = 0, year = 0;
    for (int i = 0; i < n; i++) {
        int alive = 0, y = logs[i][0];
        for (int j = 0; j < n; j++) alive += logs[j][0] <= y && y < logs[j][1];
        if (alive > best || (alive == best && y < year)) {
            best = alive;
            year = y;
        }
    }
    return year;
}
//// v2
enum { FIRST = 1950, YEARS = 101 };

int maximum_population(int (*logs)[2], int n) {
    int change[YEARS] = {0}, best = 0, year = 0, alive = 0;
    for (int i = 0; i < n; i++) {
        change[logs[i][0] - FIRST]++;
        change[logs[i][1] - FIRST]--;
    }
    for (int i = 0; i < YEARS; i++) {
        alive += change[i];
        if (alive > best) {
            best = alive;
            year = FIRST + i;
        }
    }
    return year;
}
//// test
TEST(examples) {
    CHECK_INT(1993, maximum_population(ROWS(2, {1993, 1999}, {2000, 2010})));
    CHECK_INT(1960, maximum_population(ROWS(2, {1950, 1961}, {1960, 1971}, {1970, 1981})));
    CHECK_INT(1950, maximum_population(ROWS(2, {1950, 2050})));
}

#include "block_placement_queries.h"
#include "util.h"
#include "test.h"

TEST(examples) {
    bool out[3];
    CHECK_INT(3, get_results(ROWS(3, {1, 2, 0}, {2, 3, 3}, {2, 3, 1}, {2, 2, 2}), out));
    CHECK(!out[0] && out[1] && out[2]);
    CHECK_INT(3, get_results(ROWS(3, {1, 7, 0}, {2, 7, 6}, {1, 2, 0}, {2, 7, 5}, {2, 7, 6}), out));
    CHECK(out[0] && out[1] && !out[2]);
    CHECK_INT(2, get_results(ROWS(3, {2, 4, 4}, {2, 4, 5}), out));
    CHECK(out[0] && !out[1]);
}

TEST(matches_marks) {
    enum { LIMIT = 200, QUERIES = 300 };
    int queries[QUERIES][3], answers = 0;
    bool out[QUERIES], expected[QUERIES], built[LIMIT] = {false};
    unsigned seed = 7;
    for (int i = 0; i < QUERIES; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = 1 + (int)(seed / 65536 % (LIMIT - 1));
        seed = seed * 1103515245u + 12345u;
        bool build = seed / 65536 % 4 == 0 && !built[x];
        int size = build ? 0 : 1 + (int)(seed / 262144 % 40), run = 0, longest = 0;
        queries[i][0] = build ? 1 : 2;
        queries[i][1] = x;
        queries[i][2] = size;
        if (build) {
            built[x] = true;
            continue;
        }
        for (int p = 1; p <= x; p++) {
            longest = imax(longest, ++run);
            if (built[p]) run = 0;
        }
        expected[answers++] = longest >= size;
    }
    CHECK_INT(answers, get_results(queries, QUERIES, out));
    for (int i = 0; i < answers; i++) CHECK(out[i] == expected[i]);
}

int main(void) {
    RUN(examples);
    RUN(matches_marks);
    return test_failures != 0;
}

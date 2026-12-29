#include "populating_next_right_perfect.h"
#include "test.h"

TEST(perfect_tree) {
    Node n[8] = {{0}};
    for (int i = 1; i < 8; i++) {
        n[i].val = i;
        if (i < 4) {
            n[i].left = &n[2 * i];
            n[i].right = &n[2 * i + 1];
        }
    }
    connect(&n[1]);
    for (int i = 1; i < 8; i++) CHECK(n[i].next == (i == 1 || i == 3 || i == 7 ? NULL : &n[i + 1]));
}

TEST(no_nodes) {
    connect(NULL);
}

int main(void) {
    RUN(perfect_tree);
    RUN(no_nodes);
    return test_failures != 0;
}

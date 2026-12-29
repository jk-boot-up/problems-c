#include "construct_quad_tree.h"
#include "vec.h"
#include "test.h"

/* Writes "0" or "1" for a leaf and "(....)" for a node with its four children, and frees the tree. */
static void write_and_free(Node *n, StrBuf *out) {
    if (n->is_leaf) {
        sb_char(out, n->val ? '1' : '0');
    } else {
        sb_char(out, '(');
        write_and_free(n->top_left, out);
        write_and_free(n->top_right, out);
        write_and_free(n->bottom_left, out);
        write_and_free(n->bottom_right, out);
        sb_char(out, ')');
    }
    free(n);
}

static char *text(Node *root) {
    StrBuf out = {0};
    write_and_free(root, &out);
    return sb_take(&out);
}

TEST(checkerboard) {
    int g[][2] = {{0, 1}, {1, 0}};
    CHECK_STR_FREE("(0110)", text(construct(2, g)));
}

TEST(uniform) {
    int g[][2] = {{1, 1}, {1, 1}};
    CHECK_STR_FREE("1", text(construct(2, g)));
}

TEST(mixed) {
    int g[][4] = {{1, 1, 0, 0}, {1, 1, 0, 0}, {1, 1, 1, 1}, {1, 1, 1, 1}};
    CHECK_STR_FREE("(1011)", text(construct(4, g)));
}

TEST(two_levels) {
    int g[][4] = {{1, 1, 0, 1}, {1, 1, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 1}};
    CHECK_STR_FREE("(1(0100)01)", text(construct(4, g)));
}

int main(void) {
    RUN(checkerboard);
    RUN(uniform);
    RUN(mixed);
    RUN(two_levels);
    return test_failures != 0;
}

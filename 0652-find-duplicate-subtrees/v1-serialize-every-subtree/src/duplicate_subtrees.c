#include "duplicate_subtrees.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"

typedef struct {
    StrMap seen; /* text of a subtree -> how often it occurs */
    const TreeNode **out;
    int size;
} State;

/* Returns the text of a subtree. The caller frees it. */
static char *text_of(const TreeNode *node, State *s) {
    if (!node) return copy_str("#");
    char *left = text_of(node->left, s), *right = text_of(node->right, s);
    StrBuf text = {0};
    sb_int(&text, node->val);
    sb_char(&text, '(');
    sb_str(&text, left);
    sb_char(&text, ',');
    sb_str(&text, right);
    sb_char(&text, ')');
    free(left);
    free(right);
    char *result = sb_take(&text);
    if (++*smap_at(&s->seen, result) == 2) s->out[s->size++] = node;
    return result;
}

const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count) {
    State s = {.out = xmalloc(((size_t)tree_size(root) + 1) * sizeof *s.out)};
    free(text_of(root, &s));
    smap_free(&s.seen);
    *count = s.size;
    return s.out;
}

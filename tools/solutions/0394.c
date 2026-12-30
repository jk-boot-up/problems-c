//// h
/* Replaces every k[text] by k copies of the text, from the inside out. The caller frees the result. */
char *decode_string(const char *s);
//// v1
/* Decodes up to the end or the next ']' and moves s there. */
static char *decode(const char **s) {
    StrBuf out = {0};
    while (**s && **s != ']') {
        if (**s < '0' || **s > '9') {
            sb_char(&out, *(*s)++);
            continue;
        }
        int count = 0;
        while (**s != '[') count = 10 * count + *(*s)++ - '0';
        ++*s; /* [ */
        char *inner = decode(s);
        ++*s; /* ] */
        while (count-- > 0) sb_str(&out, inner);
        free(inner);
    }
    return sb_take(&out);
}

char *decode_string(const char *s) {
    return decode(&s);
}
//// v2
typedef struct {
    int count;    /* how often the text in the brackets is repeated */
    StrBuf outer; /* the text before the brackets */
} Level;

char *decode_string(const char *s) {
    Level *stack = xmalloc((strlen(s) + 1) * sizeof *stack);
    int size = 0, k = 0;
    StrBuf cur = {0};
    for (; *s; s++) {
        if (*s >= '0' && *s <= '9') {
            k = k * 10 + (*s - '0');
        } else if (*s == '[') {
            stack[size++] = (Level){k, cur};
            cur = (StrBuf){0};
            k = 0;
        } else if (*s == ']') {
            Level level = stack[--size];
            while (level.count-- > 0) sb_mem(&level.outer, cur.data, cur.len);
            free(cur.data);
            cur = level.outer;
        } else {
            sb_char(&cur, *s);
        }
    }
    free(stack);
    return sb_take(&cur);
}
//// test
TEST(decodes) {
    CHECK_STR_FREE("aaabcbc", decode_string("3[a]2[bc]"));
    CHECK_STR_FREE("accaccacc", decode_string("3[a2[c]]"));
    CHECK_STR_FREE("abcabccdcdcdef", decode_string("2[abc]3[cd]ef"));
    CHECK_STR_FREE("aaaaaaaaaa", decode_string("10[a]"));
}

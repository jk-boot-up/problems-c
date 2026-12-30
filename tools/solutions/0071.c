//// h
/* Returns the shortest form of an absolute Unix path. The caller frees it. */
char *simplify_path(const char *path);
//// v1
char *simplify_path(const char *path) {
    int end = (int)strlen(path), skip = 0;
    char *out = xmalloc((size_t)end + 2), *front = out + end + 1; /* filled from the right */
    *front = '\0';
    while (end > 0) {
        int start = end;
        while (start > 0 && path[start - 1] != '/') start--;
        const char *part = path + start;
        int len = end - start;
        end = start - 1; /* step over the slash */
        if (len == 0 || (len == 1 && part[0] == '.')) continue;
        if (len == 2 && part[0] == '.' && part[1] == '.') {
            skip++;
        } else if (skip > 0) {
            skip--;
        } else {
            front -= len;
            memcpy(front, part, (size_t)len);
            *--front = '/';
        }
    }
    if (*front == '\0') *--front = '/';
    memmove(out, front, strlen(front) + 1);
    return out;
}
//// v2
char *simplify_path(const char *path) {
    char *copy = copy_str(path); /* strtok writes into its input */
    char **stack = xmalloc((strlen(path) / 2 + 1) * sizeof *stack);
    int top = 0;
    for (char *part = strtok(copy, "/"); part; part = strtok(NULL, "/")) {
        if (strcmp(part, ".") == 0) continue;
        if (strcmp(part, "..") == 0) {
            if (top > 0) top--;
        } else {
            stack[top++] = part;
        }
    }
    StrBuf out = {0};
    if (top == 0) sb_char(&out, '/');
    for (int i = 0; i < top; i++) {
        sb_char(&out, '/');
        sb_str(&out, stack[i]);
    }
    free(stack);
    free(copy);
    return sb_take(&out);
}
//// test
TEST(simplifies) {
    CHECK_STR_FREE("/home", simplify_path("/home/"));
    CHECK_STR_FREE("/home/foo", simplify_path("/home//foo/"));
    CHECK_STR_FREE("/home/user/Pictures", simplify_path("/home/user/Documents/../Pictures"));
    CHECK_STR_FREE("/", simplify_path("/../"));
    CHECK_STR_FREE("/.../b/d", simplify_path("/.../a/../b/c/../d/./"));
    CHECK_STR_FREE("/c", simplify_path("/a/./b/../../c/"));
}

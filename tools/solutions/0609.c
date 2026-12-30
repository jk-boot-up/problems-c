//// h
/*
 * Each of the n lines is a directory with its files, like "root/a 1.txt(content) 2.txt(content)". Returns one text for each
 * group of files with equal contents: their paths, separated by spaces. The groups may come in any order.
 */
StrVec find_duplicate(char *const *lines, int n);
//// v1
typedef struct {
    char *path;
    const char *content;
    size_t length; /* of the content */
} File;

static bool same_content(const File *a, const File *b) {
    return a->length == b->length && memcmp(a->content, b->content, a->length) == 0;
}

/* Adds the files of a line to files and returns their number. */
static int parse(const char *line, File *files) {
    int directory = (int)strcspn(line, " "), count = 0;
    for (const char *at = line + directory; *at == ' ';) {
        const char *name = at + 1, *open = strchr(name, '('), *close = strchr(open, ')');
        StrBuf path = {0};
        sb_mem(&path, line, directory);
        sb_char(&path, '/');
        sb_mem(&path, name, (int)(open - name));
        files[count++] = (File){sb_take(&path), open + 1, (size_t)(close - open - 1)};
        at = close + 1;
    }
    return count;
}

StrVec find_duplicate(char *const *lines, int n) {
    int total = 0, size = 0;
    for (int i = 0; i < n; i++) {
        for (const char *c = lines[i]; *c; c++) total += *c == '(';
    }
    File *files = xmalloc((size_t)total * sizeof *files);
    for (int i = 0; i < n; i++) size += parse(lines[i], files + size);
    bool *done = xcalloc((size_t)total, sizeof *done);
    StrVec groups = {0};
    for (int i = 0; i < total; i++) {
        if (done[i]) continue;
        StrBuf paths = {0};
        sb_str(&paths, files[i].path);
        int count = 1;
        for (int j = i + 1; j < total; j++) {
            if (!same_content(&files[i], &files[j])) continue;
            sb_char(&paths, ' ');
            sb_str(&paths, files[j].path);
            done[j] = true;
            count++;
        }
        if (count > 1) strvec_push(&groups, sb_take(&paths));
        else free(paths.data);
    }
    for (int i = 0; i < total; i++) free(files[i].path);
    free(files);
    free(done);
    return groups;
}
//// v2
typedef struct {
    StrBuf paths;
    int files;
} Group;

StrVec find_duplicate(char *const *lines, int n) {
    StrMap by_content = {0}; /* content -> pointer to its group */
    for (int i = 0; i < n; i++) {
        int directory = (int)strcspn(lines[i], " ");
        for (const char *at = lines[i] + directory; *at == ' ';) {
            const char *name = at + 1, *open = strchr(name, '('), *close = strchr(open, ')');
            char *content = copy_mem(open + 1, (int)(close - open - 1));
            long long *entry = smap_at(&by_content, content);
            if (!*entry) *entry = (intptr_t)xcalloc(1, sizeof(Group));
            Group *group = (Group *)(intptr_t)*entry;
            if (group->files++ > 0) sb_char(&group->paths, ' ');
            sb_mem(&group->paths, lines[i], directory);
            sb_char(&group->paths, '/');
            sb_mem(&group->paths, name, (int)(open - name));
            free(content);
            at = close + 1;
        }
    }
    StrVec groups = {0};
    for (MapEntry *e = NULL; (e = smap_next(&by_content, e));) {
        Group *group = (Group *)(intptr_t)e->value;
        if (group->files > 1) strvec_push(&groups, sb_take(&group->paths));
        else free(group->paths.data);
        free(group);
    }
    smap_free(&by_content);
    return groups;
}
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[root/a/1.txt root/c/3.txt,root/a/2.txt root/c/d/4.txt root/4.txt]",
                     find_duplicate(STRS("root/a 1.txt(abcd) 2.txt(efgh)", "root/c 3.txt(abcd)", "root/c/d 4.txt(efgh)",
                                         "root 4.txt(efgh)")));
    CHECK_STRVEC_ANY("[]", find_duplicate(STRS("root/a 1.txt(x)", "root/b 1.txt(y)")));
}

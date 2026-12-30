#include "duplicate_files.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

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

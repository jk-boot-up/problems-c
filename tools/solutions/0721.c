//// h
/*
 * Each account is a name followed by emails. Accounts with a common email belong to one person. Writes one account per
 * person to merged, which has room for n: the name and all emails, sorted. Returns their number; the caller frees them.
 */
int accounts_merge(const StrVec *accounts, int n, StrVec *merged);
//// v1
int accounts_merge(const StrVec *accounts, int n, StrVec *merged) {
    StrMap id_of = {0}; /* email -> its number */
    Vec2 graph = {0};
    for (int i = 0; i < n; i++) {
        int first = 0;
        for (int k = 1; k < accounts[i].len; k++) {
            const char *email = accounts[i].data[k];
            int id = (int)smap_get(&id_of, email, graph.len);
            if (id == graph.len) {
                smap_put(&id_of, email, id);
                vec2_push(&graph, (Vec){0});
            }
            if (k == 1) first = id;
            vec_push(&graph.data[first], id);
            vec_push(&graph.data[id], first);
        }
    }
    const char **email_of = xmalloc((size_t)graph.len * sizeof *email_of);
    for (MapEntry *e = smap_next(&id_of, NULL); e; e = smap_next(&id_of, e)) email_of[e->value] = e->str;
    bool *seen = xcalloc((size_t)graph.len, sizeof *seen);
    int *stack = xmalloc((size_t)graph.len * sizeof *stack), count = 0;
    for (int i = 0; i < n; i++) {
        int start = (int)smap_get(&id_of, accounts[i].data[1], 0), size = 0;
        if (seen[start]) continue;
        StrVec person = {0};
        strvec_push(&person, copy_str(accounts[i].data[0]));
        seen[start] = true;
        stack[size++] = start;
        while (size > 0) {
            int id = stack[--size];
            strvec_push(&person, copy_str(email_of[id]));
            for (int k = 0; k < graph.data[id].len; k++) {
                int next = graph.data[id].data[k];
                if (seen[next]) continue;
                seen[next] = true;
                stack[size++] = next;
            }
        }
        qsort(person.data + 1, (size_t)person.len - 1, sizeof *person.data, cmp_str);
        merged[count++] = person;
    }
    smap_free(&id_of);
    vec2_free(&graph);
    free(email_of);
    free(seen);
    free(stack);
    return count;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int accounts_merge(const StrVec *accounts, int n, StrVec *merged) {
    int *parent = xmalloc((size_t)n * sizeof *parent), count = 0;
    StrMap owner = {0}; /* email -> the first account with it */
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        for (int k = 1; k < accounts[i].len; k++) {
            const long long *first = smap_find(&owner, accounts[i].data[k]);
            if (first) parent[find(parent, i)] = find(parent, (int)*first);
            else smap_put(&owner, accounts[i].data[k], i);
        }
    }
    StrVec *groups = xcalloc((size_t)n, sizeof *groups);
    for (MapEntry *e = smap_next(&owner, NULL); e; e = smap_next(&owner, e)) {
        int root = find(parent, (int)e->value);
        if (groups[root].len == 0) strvec_push(&groups[root], copy_str(accounts[root].data[0]));
        strvec_push(&groups[root], copy_str(e->str));
    }
    for (int i = 0; i < n; i++) {
        if (groups[i].len == 0) continue;
        qsort(groups[i].data + 1, (size_t)groups[i].len - 1, sizeof *groups[i].data, cmp_str);
        merged[count++] = groups[i];
    }
    free(parent);
    free(groups);
    smap_free(&owner);
    return count;
}
//// test
#define ACCOUNT(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

/* Checks and releases the merged account with this first email. */
static void check_person(StrVec *merged, int count, const char *email, const char *expected) {
    for (int i = 0; i < count; i++) {
        if (merged[i].len == 0 || strcmp(merged[i].data[1], email) != 0) continue;
        CHECK_STRVEC(expected, merged[i]);
        merged[i] = (StrVec){0};
        return;
    }
    CHECK(!"person found");
}

TEST(examples) {
    StrVec merged[4];
    StrVec one[] = {ACCOUNT("John", "johnsmith@m", "john_ny@m"), ACCOUNT("John", "johnsmith@m", "john00@m"),
                    ACCOUNT("Mary", "mary@m"), ACCOUNT("John", "bravo@m")};
    CHECK_INT(3, accounts_merge(one, 4, merged));
    check_person(merged, 3, "john00@m", "[John,john00@m,john_ny@m,johnsmith@m]");
    check_person(merged, 3, "mary@m", "[Mary,mary@m]");
    check_person(merged, 3, "bravo@m", "[John,bravo@m]");
    StrVec two[] = {ACCOUNT("A", "a", "b"), ACCOUNT("A", "c", "d"), ACCOUNT("A", "b", "c")};
    CHECK_INT(1, accounts_merge(two, 3, merged));
    check_person(merged, 1, "a", "[A,a,b,c,d]");
}

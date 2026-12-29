//// h
/* The n equations look like "a==b" or "a!=b". Returns whether numbers for the letters exist that fulfil all of them. */
bool equations_possible(char *const *equations, int n);
//// v1
static void paint(const Vec *near, int *color, int node, int c) {
    if (color[node] != 0) return;
    color[node] = c;
    for (int i = 0; i < near[node].len; i++) paint(near, color, near[node].data[i], c);
}

bool equations_possible(char *const *equations, int n) {
    Vec near[26] = {{0}};
    int color[26] = {0};
    bool possible = true;
    for (int i = 0; i < n; i++) {
        int a = equations[i][0] - 'a', b = equations[i][3] - 'a';
        if (equations[i][1] == '!') continue;
        vec_push(&near[a], b);
        vec_push(&near[b], a);
    }
    for (int i = 0; i < 26; i++) paint(near, color, i, i + 1);
    for (int i = 0; i < n; i++) {
        if (equations[i][1] == '!' && color[equations[i][0] - 'a'] == color[equations[i][3] - 'a']) possible = false;
    }
    for (int i = 0; i < 26; i++) vec_free(&near[i]);
    return possible;
}
//// v2
static int find(int *parent, int x) { return parent[x] == x ? x : (parent[x] = find(parent, parent[x])); }

bool equations_possible(char *const *equations, int n) {
    int parent[26];
    for (int i = 0; i < 26; i++) parent[i] = i;
    for (int i = 0; i < n; i++) {
        const char *e = equations[i];
        if (e[1] == '=') parent[find(parent, e[0] - 'a')] = find(parent, e[3] - 'a');
    }
    for (int i = 0; i < n; i++) {
        const char *e = equations[i];
        if (e[1] == '!' && find(parent, e[0] - 'a') == find(parent, e[3] - 'a')) return false;
    }
    return true;
}
//// test
TEST(examples) {
    CHECK(!equations_possible(STRS("a==b", "b!=a")));
    CHECK(equations_possible(STRS("b==a", "a==b")));
    CHECK(!equations_possible(STRS("a!=a")));
    CHECK(!equations_possible(STRS("a==b", "b!=c", "c==a")));
    CHECK(equations_possible(STRS("a==b", "c!=d", "b==e")));
}
